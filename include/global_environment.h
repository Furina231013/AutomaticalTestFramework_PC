#ifndef GLOBAL_ENVIRONMENT_H
#define GLOBAL_ENVIRONMENT_H

#include <atomic>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include "common.h"

class GlobalEnvironment {
public:
    static GlobalEnvironment& instance();

    // 禁用复制
    GlobalEnvironment(const GlobalEnvironment&) = delete;
    GlobalEnvironment& operator=(const GlobalEnvironment&) = delete;

    // 初始化函数
    void initialize();

    // 清理函数
    void shutdown();

    // 访问器
    const std::vector<std::string>& udids() const { return udids_; }
    std::map<std::string, std::string>& true_udids() { return true_udids_; }
    std::map<std::string, std::string>& udid_hashes() { return udid_hashes_; }
    int device_count() const { return device_count_; }
    
    // 获取等待器（按索引）
    DeviceCallbackWaiter& waiter(int index) {
        if (index < 0 || index >= waiters_.size()) {
            throw std::out_of_range("Invalid waiter index: " + std::to_string(index));
        }
        return waiters_[index];
    }
    
    // 获取等待器（按客户端名称）
    DeviceCallbackWaiter& waiter(const std::string& client_name) {
        // 从 "server1" 中提取索引 "1"
        if (client_name.substr(0, 6) != "server") {
            throw std::invalid_argument("Invalid client name format: " + client_name);
        }
        int index = std::stoi(client_name.substr(6)) - 1;
        return waiter(index);
    }

    // 重置所有等待器
    void reset_all_waiters() {
        for (auto& waiter : waiters_) {
            waiter.reset();
        }
    }

    LogManager& logger() { return *logger_; }

    // 上下文访问
    std::map<std::string, DeviceContext>& context() { return context_; }
    std::mutex& context_mutex() { return context_mutex_; }

    // 客户端管理
    ClientManager& manager() { return manager_; }
    std::mutex& clients_mutex() { return clients_mutex_; }

    // 服务器管理
    void add_server(std::shared_ptr<grpc::Server> server);
    std::string GetSnByClientName(const std::string& client_name);

private:
    GlobalEnvironment() = default;
    ~GlobalEnvironment() = default;

    // 全局资源
    std::vector<std::string> udids_;
    std::map<std::string, std::string> true_udids_;   // key是sn value是udid
    std::map<std::string, std::string> udid_hashes_;   // key是sn value是udidHash
    int32_t device_count_ = 0;
    
    // 动态等待器集合（替换固定 waiter01_/waiter02_）
    std::vector<DeviceCallbackWaiter> waiters_;
    
    // 动态回调线程集合（替换固定 callback_server_thread01_/02_）
    std::vector<std::thread> callback_servers_;
    
    std::unique_ptr<LogManager> logger_;

    // 设备上下文
    std::map<std::string, DeviceContext> context_;
    std::mutex context_mutex_;

    // 客户端管理
    ClientManager manager_;
    std::mutex clients_mutex_;

    // 服务器管理
    std::vector<std::shared_ptr<grpc::Server>> servers_;
    std::mutex servers_mutex_;
    std::atomic<bool> shutdown_callback_server_ { false };
};

#endif // GLOBAL_ENVIRONMENT_H