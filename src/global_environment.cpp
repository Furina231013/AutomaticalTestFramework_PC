#include "global_environment.h"
#include <gtest/gtest.h>
#include <iostream>
#include "callback_server.h"
#include "common.h"

GlobalEnvironment& GlobalEnvironment::instance()
{
    static GlobalEnvironment env;
    return env;
}

void GlobalEnvironment::initialize()
{
    // 获取设备UUID
    udids_ = getDeviceUdids();
    device_count_ = static_cast<int32_t>(udids_.size());
    
    if (device_count_ == 0) {
        throw std::runtime_error("No devices found. Please connect at least one device.");
    }

    // 查询DM的静态内存
    // QueryDMStaticMemory();

    waiters_.clear();
    for (int32_t i = 0; i < device_count_; ++i) {
        waiters_.emplace_back(i); // 使用带参数的构造函数
    }
    
    std::cout << "[Debug] Found " << device_count_ << " devices" << std::endl;

    // 动态设置端口转发
    for (int32_t i = 0; i < device_count_; ++i) {
        const std::string& udid = udids_[i];
        int client_port = PC_CLIENT_BASE_PORT + i;
        int callback_port = PC_CALLBACK_SERVER_BASE_PORT + i;

        std::cout << "[Debug] Setting up port forwarding for device " << i + 1
                  << " (UDID: " << udid << ")" << std::endl;
        
        // 设置端口转发
        SetHDCForwardPortTrans(udid, std::to_string(client_port), std::to_string(PHONE_SERVER_PORT));
        SetHDCReversePortTrans(udid, std::to_string(PHONE_CALLBACK_PORT), std::to_string(callback_port));

        // 设置屏幕常量
        SetScreenUnlock(udid);

        // 启动客户端回调服务线程
        callback_servers_.emplace_back([this, callback_port, udid, i]() {
            std::string address = "0.0.0.0:" + std::to_string(callback_port);
            RunClientCallbackServer(address, &waiters_[i], udid);
        });
        
        // 创建API客户端
        std::string client_name = "server" + std::to_string(i + 1);
        std::string server_address = "localhost:" + std::to_string(client_port);
        
        auto client = std::make_shared<DeviceManagerClient>(
            grpc::CreateChannel(server_address, grpc::InsecureChannelCredentials()));
        
        // 添加到客户端管理器
        manager_.AddClient(client_name, client);
        
        // 添加到设备上下文映射
        {
            std::lock_guard<std::mutex> lock(context_mutex_);
            context_[udid] = { client_name, std::to_string(client_port), std::to_string(callback_port) };
        }

        // 获得真实udid
        std::string trueUdid = GetTrueUdid(udid);
        if (trueUdid.empty()) {
            throw std::runtime_error("Failed to get true UDID for device " + std::to_string(i + 1));
        }
        true_udids_.insert(std::make_pair(udid, trueUdid));

        int32_t totalMemory = GetTotalMemoryUsed(udid);
        std::cout << "[Debug] Device " << i + 1 << " UDID: " << udid 
                  << ", True UDID: " << trueUdid 
                  << ", Total Memory: " << totalMemory / (1024) << " MB" << std::endl;
    }

    // 确保回调服务已启动
    std::this_thread::sleep_for(std::chrono::seconds(1));
    std::cout << "[Debug] All client callback servers started." << std::endl;

    // 创建日志管理器
    logger_ = std::make_unique<LogManager>(generate_log_filename());
    std::cout << "Automatical Test Framework Start..." << std::endl;

    // 打印设备分配信息
    std::cout << "\n====== Device-Server Assignment ======" << std::endl;
    for (int i = 0; i < device_count_; i++) {
        const auto& udid = udids_[i];
        const auto& ctx = context_[udid];
        std::cout << "Device " << i+1 << " UDID: " << udid 
                  << " -> Server: " << ctx.client_name 
                  << " (localhost:" << ctx.client_port << ")" << std::endl;
        std::cout << "Device " << i+1 << " UDID: " << udid 
                  << " <- Callback: callback" << i+1 
                  << " (localhost:" << ctx.callback_port << ")" << std::endl;
    }
    std::cout << "=====================================\n" << std::endl;
}

void GlobalEnvironment::add_server(std::shared_ptr<grpc::Server> server)
{
    std::lock_guard<std::mutex> lock(servers_mutex_);
    servers_.push_back(server);
}                       

void GlobalEnvironment::shutdown()
{
    shutdown_callback_server_ = true;

    // 先关闭所有服务器
    {
        std::lock_guard<std::mutex> lock(servers_mutex_);
        for (auto& server : servers_) {
            if (server) {
                server->Shutdown();
            }
        }
        servers_.clear();
    }

    // 等待所有回调服务线程结束
    for (auto& thread : callback_servers_) {
        if (thread.joinable()) {
            thread.join();
        }
    }
    callback_servers_.clear();

    // 清理所有客户端
    for (int i = 0; i < device_count_; i++) {
        std::string client_name = "server" + std::to_string(i+1);
        manager_.RemoveClient(client_name);
    }

    // 清理设备上下文
    {
        std::lock_guard<std::mutex> lock(context_mutex_);
        context_.clear();
    }

    // 重置状态
    udids_.clear();
    device_count_ = 0;
    waiters_.clear();
    
    // 重置关闭标志
    shutdown_callback_server_ = false;
}

std::string GlobalEnvironment::GetSnByClientName(const std::string& client_name)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.context_mutex());
    for (const auto& [udid, context] : env.context()) {
        if (context.client_name == client_name) {
            return udid;
        }
    }
    return "";
}