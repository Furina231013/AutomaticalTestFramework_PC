#ifndef COMMON_H
#define COMMON_H

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <ctime>
#include <fstream>
#include <grpcpp/grpcpp.h>
#include <iomanip>
#include <iostream>
#include <memory>
#include <mutex>
#include <streambuf>
#include <string>
#include <thread>
#include <regex>

#include "AutomaticalTest.grpc.pb.h"
#include "device_manager_client.h"

const int32_t PHONE_SERVER_PORT = 50051;   // API服务器端口
const int32_t PC_CLIENT_BASE_PORT = 50051;
const int32_t PHONE_CALLBACK_PORT = 50053; // 客户端回调服务器端口
const int32_t PC_CALLBACK_SERVER_BASE_PORT = 50053;

std::string generate_log_filename();
std::string generate_report_filename();
std::vector<std::string> getDeviceUdids();
void SetHDCForwardPortTrans(const std::string& udid, const std::string& port1, const std::string& port2);
void SetHDCReversePortTrans(const std::string& udid, const std::string& port1, const std::string& port2);
std::string GetTrueUdid(const std::string& uuid);
int32_t GetTotalMemoryUsed(const std::string& udid);
void SetScreenUnlock(const std::string& udid);

class DeviceCallbackWaiter {
public:
    DeviceCallbackWaiter(int32_t index) : index(index) {}

    // 禁用拷贝
    DeviceCallbackWaiter(const DeviceCallbackWaiter&) = delete;
    DeviceCallbackWaiter& operator=(const DeviceCallbackWaiter&) = delete;

    // 手动实现移动构造函数
    DeviceCallbackWaiter(DeviceCallbackWaiter&& other) noexcept
        : mtx_()  // 初始化新的互斥锁
        , cv_()   // 初始化新的条件变量
        , callback_received(std::move(other.callback_received))
        , index(other.index) {
        // 重置原对象状态
        other.index = 0;
    }

    // 手动实现移动赋值运算符
    DeviceCallbackWaiter& operator=(DeviceCallbackWaiter&& other) noexcept {
        if (this != &other) {
            // 注意：不能移动 mtx_ 和 cv_，需要保持当前对象的实例
            // 清空当前状态
            {
                std::lock_guard<std::mutex> lock(mtx_);
                callback_received.clear();
            }
            
            // 移动其他状态
            {
                std::lock_guard<std::mutex> lock(other.mtx_);
                callback_received = std::move(other.callback_received);
                index = other.index;
                other.index = 0;
            }
        }
        return *this;
    }

    // 重置所有回调状态（测试前调用）
    void reset()
    {
        std::lock_guard<std::mutex> lock(mtx_);
        callback_received.clear();
    }

    // 重置特定类型的回调状态
    void reset(CallbackType type)
    {
        std::lock_guard<std::mutex> lock(mtx_);
        callback_received[type] = false;
    }

    // 处理回调数据（在回调函数中调用）
    void handle_callback(CallbackType type)
    {
        std::cout << "[DEBUG] Callback received - Type: " << static_cast<int>(type) << ", Index: " << index
                  << std::endl;

        std::lock_guard<std::mutex> lock(mtx_);
        callback_received[type] = true;
        cv_.notify_all();
    }

    // 等待特定类型的回调（测试中调用）
    bool wait_for_callback(CallbackType type, int timeout_seconds)
    {
        std::unique_lock<std::mutex> lock(mtx_);

        // 确保该类型的状态存在
        if (callback_received.find(type) == callback_received.end()) {
            callback_received[type] = false;
        }

        return cv_.wait_for(
            lock, std::chrono::seconds(timeout_seconds), [this, type] { return callback_received[type]; });
    }

    // 检查是否收到特定类型的回调
    bool received_callback(CallbackType type) const
    {
        std::unique_lock<std::mutex> lock(mtx_);
        auto it = callback_received.find(type);
        return (it != callback_received.end()) ? it->second : false;
    }

private:
    mutable std::mutex mtx_;
    std::condition_variable cv_;
    std::map<CallbackType, bool> callback_received; // 每种回调类型的状态
    int32_t index = 0;                              // 标识符（可选）
};

// 自定义流缓冲区类 - 同时输出到两个流
class DualStreamBuffer : public std::streambuf {
public:
    DualStreamBuffer(std::streambuf* buf1, std::streambuf* buf2) : main_buf(buf1), log_buf(buf2) {}

    // 处理字符输出
    virtual int overflow(int c) override
    {
        if (c == EOF)
            return !EOF;
        else {
            int r1 = main_buf->sputc(c);
            int r2 = log_buf->sputc(c);
            return (r1 == EOF || r2 == EOF) ? EOF : c;
        }
    }

    // 处理缓冲区刷新
    virtual int sync() override
    {
        int r1 = main_buf->pubsync();
        int r2 = log_buf->pubsync();
        return (r1 == 0 && r2 == 0) ? 0 : -1;
    }

private:
    std::streambuf* main_buf; // 主输出（控制台）
    std::streambuf* log_buf;  // 日志输出
};

// 日志管理器类 - RAII 实现
class LogManager {
public:
    LogManager(const std::string& filename) : log_stream(filename, std::ios::app)
    {
        if (!log_stream) {
            throw std::runtime_error("Cannot create log file: " + filename);
        }

        // 保存原始cout缓冲区
        original_cout_buf = std::cout.rdbuf();

        // 创建双重输出缓冲区
        dual_buffer = std::make_unique<DualStreamBuffer>(original_cout_buf, log_stream.rdbuf());

        // 重定向cout
        std::cout.rdbuf(dual_buffer.get());

        // 记录启动时间
        auto now = std::chrono::system_clock::now();
        std::time_t now_time = std::chrono::system_clock::to_time_t(now);
        std::cout << "\n===== Log Begin: " << std::ctime(&now_time);
    }

    ~LogManager()
    {
        // 记录结束时间
        auto now = std::chrono::system_clock::now();
        std::time_t now_time = std::chrono::system_clock::to_time_t(now);
        std::cout << "===== Log End: " << std::ctime(&now_time) << std::endl;

        // 恢复原始cout缓冲区
        std::cout.rdbuf(original_cout_buf);
    }

private:
    std::ofstream log_stream;
    std::streambuf* original_cout_buf;
    std::unique_ptr<DualStreamBuffer> dual_buffer;
};

class ClientManager {
public:
    void AddClient(const std::string& name, std::shared_ptr<DeviceManagerClient> client)
    {
        std::lock_guard<std::mutex> lock(clients_mutex_);
        std::cout << "[DEBUG] Adding client: " << name << std::endl;
        clients_[name] = client;
    }

    void RemoveClient(const std::string& name)
    {
        std::lock_guard<std::mutex> lock(clients_mutex_);
        std::cout << "[DEBUG] Removing client: " << name << std::endl;
        clients_.erase(name);
    }

    bool FindClient(const std::string& name)
    {
        std::lock_guard<std::mutex> lock(clients_mutex_);
        auto it = clients_.find(name);
        if (it == clients_.end()) {
            return false;
        }
        return true;
    }

    DeviceManagerClient* operator[](const std::string& name)
    {
        std::lock_guard<std::mutex> lock(clients_mutex_);
        auto it = clients_.find(name);
        if (it != clients_.end()) {
            return it->second.get();
        }
        return nullptr;
    }

    std::vector<DeviceManagerClient*> GetAllClients()
    {
        std::lock_guard<std::mutex> lock(clients_mutex_);
        std::vector<DeviceManagerClient*> client_list;
        for (const auto& pair : clients_) {
            client_list.push_back(pair.second.get());
        }
        return client_list;
    }

    std::vector<std::string> GetAllClientNames()
    {
        std::lock_guard<std::mutex> lock(clients_mutex_);
        std::vector<std::string> names;
        for (const auto& pair : clients_) {
            names.push_back(pair.first);
        }
        return names;
    }

    void Reset()
    {
        clients_.clear();
    }

private:
    std::unordered_map<std::string, std::shared_ptr<DeviceManagerClient>> clients_;
    std::mutex clients_mutex_;
};
#endif // COMMON_H