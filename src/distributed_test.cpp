#include "distributed_test.h"

#include "global_environment.h"

// 定义允许的状态集合
const std::unordered_set<BindStatus> expectedTrueStatus = {
    BindStatus::ALWAYS_ALLOW,
    BindStatus::ALLOW_ONCE,
    BindStatus::INPUT_ERROR_PIN_THREE_ONCE_THEN_INPUT_SUCCESS,
    BindStatus::INPUT_ERROR_PIN_THREE_TWICE_THEN_INPUT_SUCCESS,
    BindStatus::IMPORT_AUTH_CODE_ALLOW_ONCE_NORMAL,
    BindStatus::ULTRASONIC_PIN_ALLOW_ONCE_FORWARD,
    BindStatus::ULTRASONIC_PIN_ALLOW_ONCE_REVERSE,
    BindStatus::REGISTER_AUTH_TYPE,
};

const std::map<BindStatus, DmBindFailInfo> expectedFailInfo = {
    {BindStatus::NOT_ALLOW, {-30005, -20021}},
    {BindStatus::WAIT_FOR_CONFIRM_TIMEOUT, {-30005, -20002}},
    {BindStatus::WAIT_FOR_BIND_TIMEOUT, {-30005, -20001}},
    {BindStatus::CANCEL_PIN_INPUT, {-30005, -20042}},
    {BindStatus::CANCEL_PIN_SHOW, {-30005, -20056}},
    {BindStatus::INPUT_ERROR_PIN_THREE_TIMES, {-30005, 96929779}},
    {BindStatus::IMPORT_AUTH_CODE_ALLOW_ONCE_UNNORMAL, {-30005, 96929779}},
    {BindStatus::STOP_AUTHENTICATE_DEVICE, {-30005, 1}},
};

void ExecuteAuthLogic(const std::string& targetUdid, const std::string& localUdid, const std::string& src_client_name,
    const std::string& sink_client_name, BindStatus status, DeviceCallbackWaiter* waiter)
{
    bool callback_received = false;
    callback_received = waiter->wait_for_callback(CallbackType::BIND_SHOW_CONFIRM_DIALOG, 10);
    EXPECT_TRUE(callback_received) << "Not received bind show confirm dialog callback.";

    if (!callback_received) {
        std::cout << "[ExecuteAuthLogic] No bind show confirm dialog callback received, exiting." << std::endl;
        return;
    }

    auto& env = GlobalEnvironment::instance();
    // 延迟8秒执行
    std::this_thread::sleep_for(std::chrono::seconds(8));

    int32_t statusIndex = static_cast<int32_t>(status);
    std::string authCommand;
    switch (statusIndex) {
        case 0: {
            int32_t tabNum = statusIndex + 1;
            std::cout << "[ExecuteAuthLogic] Status: " << tabNum << ", Target UDID: " << targetUdid << std::endl;
            for (int32_t i = 0; i < tabNum; ++i) {
                authCommand = "hdc -t " + targetUdid + " shell uinput -K -d 2049 -u 2049";
                system(authCommand.c_str());
            }
            authCommand = "hdc -t " + targetUdid + " shell uinput -K -d 2054 -u 2054";
            system(authCommand.c_str());
            break;
        }
        case 1:
        case 2: {
            int32_t tabNum = statusIndex + 1;
            std::cout << "[ExecuteAuthLogic] Status: " << tabNum << ", Target UDID: " << targetUdid << std::endl;

            // 执行HDC命令（模拟键盘操作）
            for (int32_t i = 0; i < tabNum; ++i) {
                authCommand = "hdc -t " + targetUdid + " shell uinput -K -d 2049 -u 2049";
                system(authCommand.c_str());
            }

            // 执行第二个HDC命令
            authCommand = "hdc -t " + targetUdid + " shell uinput -K -d 2054 -u 2054";
            system(authCommand.c_str());

            std::this_thread::sleep_for(std::chrono::seconds(5));
            // 获取PIN码并发送
            int32_t pinCode = -1;
            auto& manager = env.manager(); // 假设env和client_name在当前作用域有效
            int32_t res = manager[sink_client_name]->NotifySinkGetPinCode(pinCode);
            if (res != 0) {
                std::cout << "[RunBindTarget] Failed to notify sink get pin code" << std::endl;
                return;
            }
            std::cout << "[RunBindTarget] Received sink pin code: " << pinCode << std::endl;
            std::string pinCodeStr = std::to_string(pinCode);
            for (int32_t i = 0; i < pinCodeStr.size(); ++i) {
                std::string digitStr(1, pinCodeStr[i]);
                std::string keyCode = "200" + digitStr;
                authCommand = "hdc -t " + localUdid + " shell uinput -K -d " + keyCode + " -u " + keyCode;
                system(authCommand.c_str());
            }
            break;
        }
        case 3: {
            std::this_thread::sleep_for(std::chrono::seconds(40));
            break;
        }
        case 4: {
            authCommand = "hdc -t " + targetUdid + " shell uinput -K -d 2049 -u 2049";
            system(authCommand.c_str());
            system(authCommand.c_str());
            authCommand = "hdc -t " + targetUdid + " shell uinput -K -d 2054 -u 2054";
            system(authCommand.c_str());
            std::this_thread::sleep_for(std::chrono::seconds(90));
            break;
        }
        case 5: {
            authCommand = "hdc -t " + targetUdid + " shell uinput -K -d 2049 -u 2049";
            system(authCommand.c_str());
            system(authCommand.c_str());
            authCommand = "hdc -t " + targetUdid + " shell uinput -K -d 2054 -u 2054";
            system(authCommand.c_str());
            std::this_thread::sleep_for(std::chrono::seconds(5));
            authCommand = "hdc -t " + localUdid + " shell uinput -K -d 2049 -u 2049";
            system(authCommand.c_str());
            system(authCommand.c_str());
            authCommand = "hdc -t " + localUdid + " shell uinput -K -d 2054 -u 2054";
            system(authCommand.c_str());
            break;
        }
        case 6: {
            authCommand = "hdc -t " + targetUdid + " shell uinput -K -d 2049 -u 2049";
            system(authCommand.c_str());
            system(authCommand.c_str());
            authCommand = "hdc -t " + targetUdid + " shell uinput -K -d 2054 -u 2054";
            system(authCommand.c_str());
            std::this_thread::sleep_for(std::chrono::seconds(5));
            authCommand = "hdc -t " + targetUdid + " shell uinput -K -d 2049 -u 2049";
            system(authCommand.c_str());
            authCommand = "hdc -t " + targetUdid + " shell uinput -K -d 2054 -u 2054";
            system(authCommand.c_str());
            break;
        }
        case 7: {
            authCommand = "hdc -t " + targetUdid + " shell uinput -K -d 2049 -u 2049";
            system(authCommand.c_str());
            system(authCommand.c_str());
            authCommand = "hdc -t " + targetUdid + " shell uinput -K -d 2054 -u 2054";
            system(authCommand.c_str());
            std::this_thread::sleep_for(std::chrono::seconds(5));
            // 获取PIN码并发送
            int32_t pinCode = -1;
            auto& manager = env.manager(); // 假设env和client_name在当前作用域有效
            int32_t res = manager[sink_client_name]->NotifySinkGetPinCode(pinCode);
            if (res != 0) {
                std::cout << "[RunBindTarget] Failed to notify sink get pin code" << std::endl;
                return;
            }

            // 输入一次错误的
            authCommand = "hdc -t " + localUdid + " shell uinput -K -d 2001 -u 2001";
            system(authCommand.c_str());
            system(authCommand.c_str());
            system(authCommand.c_str());
            system(authCommand.c_str());
            system(authCommand.c_str());
            system(authCommand.c_str());

            std::this_thread::sleep_for(std::chrono::seconds(4));

            std::cout << "[RunBindTarget] Input correct pin code after error" << std::endl;
            std::cout << "[RunBindTarget] Received sink pin code: " << pinCode << std::endl;
            std::string pinCodeStr = std::to_string(pinCode);
            for (int32_t i = 0; i < pinCodeStr.size(); ++i) {
                std::string digitStr(1, pinCodeStr[i]);
                std::string keyCode = "200" + digitStr;
                authCommand = "hdc -t " + localUdid + " shell uinput -K -d " + keyCode + " -u " + keyCode;
                system(authCommand.c_str());
            }
            break;
        }
        case 8: {
            authCommand = "hdc -t " + targetUdid + " shell uinput -K -d 2049 -u 2049";
            system(authCommand.c_str());
            system(authCommand.c_str());
            authCommand = "hdc -t " + targetUdid + " shell uinput -K -d 2054 -u 2054";
            system(authCommand.c_str());
            std::this_thread::sleep_for(std::chrono::seconds(5));
            // 获取PIN码并发送
            int32_t pinCode = -1;
            auto& manager = env.manager(); // 假设env和client_name在当前作用域有效
            int32_t res = manager[sink_client_name]->NotifySinkGetPinCode(pinCode);
            if (res != 0) {
                std::cout << "[RunBindTarget] Failed to notify sink get pin code" << std::endl;
                return;
            }

            // 输入两次错误的
            authCommand = "hdc -t " + localUdid + " shell uinput -K -d 2001 -u 2001";
            system(authCommand.c_str());
            system(authCommand.c_str());
            system(authCommand.c_str());
            system(authCommand.c_str());
            system(authCommand.c_str());
            system(authCommand.c_str());
            std::this_thread::sleep_for(std::chrono::seconds(8));

            system(authCommand.c_str());
            system(authCommand.c_str());
            system(authCommand.c_str());
            system(authCommand.c_str());
            system(authCommand.c_str());
            system(authCommand.c_str());
            std::this_thread::sleep_for(std::chrono::seconds(8));

            std::cout << "[RunBindTarget] Input correct pin code after error" << std::endl;
            std::cout << "[RunBindTarget] Received sink pin code: " << pinCode << std::endl;
            std::string pinCodeStr = std::to_string(pinCode);
            for (int32_t i = 0; i < pinCodeStr.size(); ++i) {
                std::string digitStr(1, pinCodeStr[i]);
                std::string keyCode = "200" + digitStr;
                authCommand = "hdc -t " + localUdid + " shell uinput -K -d " + keyCode + " -u " + keyCode;
                system(authCommand.c_str());
            }
            break;
        }
        case 9: {
            authCommand = "hdc -t " + targetUdid + " shell uinput -K -d 2049 -u 2049";
            system(authCommand.c_str());
            system(authCommand.c_str());
            authCommand = "hdc -t " + targetUdid + " shell uinput -K -d 2054 -u 2054";
            system(authCommand.c_str());
            std::this_thread::sleep_for(std::chrono::seconds(5));

            // 输入三次错误的
            authCommand = "hdc -t " + localUdid + " shell uinput -K -d 2001 -u 2001";
            system(authCommand.c_str());
            system(authCommand.c_str());
            system(authCommand.c_str());
            system(authCommand.c_str());
            system(authCommand.c_str());
            system(authCommand.c_str());

            std::this_thread::sleep_for(std::chrono::seconds(8));
            system(authCommand.c_str());
            system(authCommand.c_str());
            system(authCommand.c_str());
            system(authCommand.c_str());
            system(authCommand.c_str());
            system(authCommand.c_str());

            std::this_thread::sleep_for(std::chrono::seconds(8));
            system(authCommand.c_str());
            system(authCommand.c_str());
            system(authCommand.c_str());
            system(authCommand.c_str());
            system(authCommand.c_str());
            system(authCommand.c_str());

            std::this_thread::sleep_for(std::chrono::seconds(3));
            std::cout << "[RunBindTarget] Input error pin code three numbers" << std::endl;
            break;
        }
        case 12:
        case 13: {
            authCommand = "hdc -t " + targetUdid + " shell uinput -K -d 2049 -u 2049";
            system(authCommand.c_str());
            system(authCommand.c_str());
            system(authCommand.c_str());
            authCommand = "hdc -t " + targetUdid + " shell uinput -K -d 2054 -u 2054";
            system(authCommand.c_str());
            break;
        }
        case 14: {
            std::this_thread::sleep_for(std::chrono::seconds(20));
            break;
        }
        default:
            break;
    }
}

void DistributedSystemTest::RunStopDiscovery(const std::string& client_name)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->StopDiscovery();
    EXPECT_EQ(res, 0) << "Failed to stop discovery";
}

void DistributedSystemTest::RunStartDiscovery(const std::string& client_name, DeviceCallbackWaiter& waiter)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    env.context()[env.GetSnByClientName(client_name)].discover_info.clear();

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->StartDiscovery();
    ASSERT_EQ(res, 0) << "Failed to start discovery";

    bool callback_received = waiter.wait_for_callback(CallbackType::DEVICE_FOUND, 10);
    EXPECT_TRUE(callback_received) << "Not received device found callback";
}

BindFailedReason DistributedSystemTest::RunBindTarget(const std::string& src_client_name, const std::string& sink_client_name,
    const std::string& localUdid, const std::string& targetUdid, BindStatus status, AuthType authType, DeviceCallbackWaiter& waiter)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    EXPECT_TRUE(env.manager().FindClient(src_client_name)) << "Client not found: " << src_client_name;

    int32_t bindIndex = -1;
    {
        std::lock_guard<std::mutex> ctx_lock(env.context_mutex());
        auto& udidMap = env.udid_hashes();
        auto& discInfo = env.context()[localUdid].discover_info;
        std::string targetTrueUdidHash = "";

        for (const auto& [udid, udidHash] : udidMap) {
            if (udid == targetUdid) {
                targetTrueUdidHash = udidHash;
                break;
            }
        }

        for (const auto& [index, udid] : discInfo) {
            std::cout << "[RunBindTarget] Discover Info - Index: " << index << ", UDID: " << udid << std::endl;
            if (udid == targetTrueUdidHash) {
                bindIndex = index;
                break;
            }
        }

        EXPECT_NE(bindIndex, -1) << "Target UDID not found: " << targetTrueUdidHash;
    }
    std::cout << "[RunBindTarget] Binding index: " << bindIndex << " for client: " << src_client_name << std::endl;
    if (bindIndex == -1) {
        std::cout << "[RunBindTarget] No device found to bind for client: " << src_client_name << std::endl;
        return BindFailedReason::BIND_FAILED_REASON_NOT_FOUND_DEVICE;
    }

    std::thread authThread(ExecuteAuthLogic, targetUdid, localUdid, src_client_name, sink_client_name, status, &waiter);
    authThread.detach();

    std::string extra;
    if (status == BindStatus::ULTRASONIC_PIN_ALLOW_ONCE_FORWARD) {
        extra = "ultrasonicSide=0;";
    } else if (status == BindStatus::ULTRASONIC_PIN_ALLOW_ONCE_REVERSE) {
        extra = "ultrasonicSide=1;";
    }
    int32_t res = env.manager()[src_client_name]->BindTarget(bindIndex, static_cast<int32_t>(authType), extra);
    std::this_thread::sleep_for(std::chrono::seconds(10)); // 等待绑定结果回调
    if (expectedTrueStatus.find(status) != expectedTrueStatus.end()) {
        EXPECT_EQ(res, 0) << "Failed to bind target";
        // 检查回调结果是否符合预期
        EXPECT_EQ(env.context()[localUdid].lastBindResult, 0) << "Unexpected callback result";
        EXPECT_EQ(env.context()[localUdid].lastBindStatus, 7) << "Unexpected bind status";
        std::cout << "[RunBindTarget] Bind target successfully for client: " << src_client_name << std::endl;
        if (res == 0 && env.context()[localUdid].lastBindResult == 0 && env.context()[localUdid].lastBindStatus == 7) {
            return BindFailedReason::BIND_FAILED_REASON_BIND_SUCCESS;
        }
    } else {
        // 检查错误信息是否符合预期
        EXPECT_NE(res, 0) << "Expected bind to fail, but succeeded";
        auto it = expectedFailInfo.find(status);
        EXPECT_NE(it, expectedFailInfo.end()) << "Failed to find expected fail info";
        EXPECT_EQ(it->second.bindTargetRes, res) << "Unexpected bind target result";
        EXPECT_EQ(it->second.callbackRes, env.context()[localUdid].lastBindResult) << "Unexpected callback result";
        if (res != 0 && it != expectedFailInfo.end() &&
            it->second.bindTargetRes == res && it->second.callbackRes == env.context()[localUdid].lastBindResult) {
            std::cout << "[RunBindTarget] Bind target failed as expected for client: " << src_client_name << std::endl;
            return BindFailedReason::BIND_FAILED_REASON_BIND_SUCCESS;
        }
    }
    return BindFailedReason::BIND_FAILED_REASON_ELSE;
}

void DistributedSystemTest::RunUnbindDevice(const std::string& client_name, const std::string& localUdid,
    const std::string& targetUdidHash)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    // int32_t index = -1;
    // {
    //     std::lock_guard<std::mutex> ctx_lock(env.context_mutex());
    //     auto& udidMap = env.udid_hashes();
    //     auto& trustDeviceInfo = env.context()[localUdid].trust_device_info;
    //     std::string targetTrueUdidHash = "";

    //     for (const auto& [udid, udidHash] : udidMap) {
    //         if (udid == targetUdid) {
    //             targetTrueUdidHash = udidHash;
    //             break;
    //         }
    //     }

    //     for (const auto& [idx, udid] : trustDeviceInfo) {
    //         std::cout << "[RunUnbindDevice] trustDeviceInfo Info - Index: " << idx << ", UDID: " << udid << std::endl;
    //         if (udid == targetTrueUdidHash) { // Assuming client_name is the UDID to unbind
    //             index = idx;
    //             break;
    //         }
    //     }

    //     ASSERT_NE(index, -1) << "No device found to unbind for client: " << client_name;
    // }

    int32_t res = env.manager()[client_name]->UnbindDevice(targetUdidHash);
    EXPECT_EQ(res, 0) << "Failed to unbind device";
}

void DistributedSystemTest::RunImportAuthCode(const std::string& client_name, int32_t authCode)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->ImportAuthCode(authCode);
    EXPECT_EQ(res, 0) << "Failed to import auth code";
}

void DistributedSystemTest::RunGetTrustedDeviceList(const std::string& client_name, int32_t expectTrustNum)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    env.context()[env.GetSnByClientName(client_name)].trust_device_info.clear();

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    GetTrustedDeviceListParam deviceMap;
    int32_t res = env.manager()[client_name]->GetTrustedDeviceList(deviceMap);
    std::string sn = env.GetSnByClientName(client_name);
    std::cout << "[RunGetTrustedDeviceList] GetSnByClientName sn is " << sn << std::endl;
    ASSERT_FALSE(sn.empty()) << "Failed to get sn for client: " << client_name;
    std::cout << "[RunGetTrustedDeviceList] deviceMap Size is " << deviceMap.items_size() << std::endl;
    for (const auto& item : deviceMap.items()) {
        std::cout << "\n=== Client Received Trusted Device List ===" << std::endl;
        std::cout << "Device ID: " << item.deviceid() << std::endl;
        std::cout << "Device index: " << item.index() << std::endl;
        {
            std::lock_guard<std::mutex> lock(env.context_mutex());
            env.context()[sn].trust_device_info[item.index()] = item.deviceid();
            std::cout << "[RunGetTrustedDeviceList] context[" << sn << "].trust_device_info[" 
                      << item.index() << "] = " << item.deviceid() << std::endl;
        }
    }
    EXPECT_EQ(deviceMap.items().size(), expectTrustNum) << "Get trusted device list Num is not equal to expected!";
}

void DistributedSystemTest::RunGetDeviceNetworkIdList(const std::string& client_name, const std::string &bundleName, const NetworkIdQueryFilter &filter)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    std::vector<std::string> networkIds;
    int32_t res = env.manager()[client_name]->GetDeviceNetworkIdList(bundleName, filter, networkIds);
    EXPECT_EQ(res, 0) << "Failed to get device network ID list";

    std::cout << "[RunGetDeviceNetworkIdList] Network IDs for bundle " << bundleName << ":" << std::endl;
    for (const auto& networkId : networkIds) {
        std::cout << "Network ID: " << networkId << std::endl;
    }
}

void DistributedSystemTest::RunCheckSrcAccessControl(const std::string& client_name, const DmAccessCallerParam &caller, const DmAccessCalleeParam &callee,
    bool expectRes)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->CheckSrcAccessControl(caller, callee);
    if (!expectRes) {
        EXPECT_NE(res, 0) << "Success to check source access control when it should fail";
        return;
    }
    EXPECT_EQ(res, 0) << "Failed to check source access control";
}

void DistributedSystemTest::RunCheckSinkAccessControl(const std::string& client_name, const DmAccessCallerParam &caller, const DmAccessCalleeParam &callee,
    bool expectRes)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->CheckSinkAccessControl(caller, callee);
    if (!expectRes) {
        EXPECT_NE(res, 0) << "Success to check sink access control when it should fail";
        return;
    }
    EXPECT_EQ(res, 0) << "Failed to check sink access control";
}

void DistributedSystemTest::RunCheckSrcIsSameAccount(const std::string& client_name, const DmAccessCallerParam &caller, const DmAccessCalleeParam &callee,
    bool expectRes)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->CheckSrcIsSameAccount(caller, callee);
    if (!expectRes) {
        EXPECT_NE(res, 0) << "Success to check source is same account when it should fail";
        return;
    }
    EXPECT_EQ(res, 0) << "Failed to check source is same account";
}

void DistributedSystemTest::RunCheckSinkIsSameAccount(const std::string& client_name, const DmAccessCallerParam &caller, const DmAccessCalleeParam &callee,
    bool expectRes)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->CheckSinkIsSameAccount(caller, callee);
    if (!expectRes) {
        EXPECT_NE(res, 0) << "Success to check sink is same account when it should fail";
        return;
    }
    EXPECT_EQ(res, 0) << "Failed to check sink is same account";
}

void DistributedSystemTest::RunRestoreLocalDeviceName(const std::string& client_name, const std::string &pkgName)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->RestoreLocalDeviceName(pkgName);
    EXPECT_EQ(res, 0) << "Failed to restore local device name";
}

void DistributedSystemTest::RunGetLocalServiceInfoByBundleNameAndPinExchangeType(const std::string& client_name, const std::string &pkgName,
    int32_t pinExchangeType, const std::string &expectPinCode, bool expectEmpty)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    DMLocalServiceInfoProto info;
    int32_t res = env.manager()[client_name]->GetLocalServiceInfoByBundleNameAndPinExchangeType(pkgName, pinExchangeType, info);
    if (expectEmpty) {
        EXPECT_NE(res, 0) << "Success to get local service info";
        return;
    } else {
        EXPECT_EQ(res, 0) << "Failed to get local service info";
    }

    std::cout << "[RunGetLocalServiceInfoByBundleNameAndPinExchangeType] Local Service Info for package " << pkgName << ":" << std::endl;
    EXPECT_EQ(info.pincode(), expectPinCode) << "Expected pincode is " << expectPinCode;
}

void DistributedSystemTest::RunSetLocalDeviceName(const std::string& client_name, const std::string &pkgName, const std::string &deviceName,
    DeviceCallbackWaiter& waiter)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->SetLocalDeviceName(pkgName, deviceName);
    EXPECT_EQ(res, 0) << "Failed to set local device name";

    bool callback_received = waiter.wait_for_callback(CallbackType::SET_LOCAL_DEVICE_NAME_RESULT, 10);
    EXPECT_TRUE(callback_received) << "Not received set local device name result callback";
}

void DistributedSystemTest::RunSetRemoteDeviceName(const std::string& client_name, const std::string &pkgName, const std::string &deviceId,
    const std::string &deviceName, DeviceCallbackWaiter& waiter)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->SetRemoteDeviceName(pkgName, deviceId, deviceName);
    EXPECT_EQ(res, 0) << "Failed to set remote device name";

    bool callback_received = waiter.wait_for_callback(CallbackType::SET_REMOTE_DEVICE_NAME_RESULT, 10);
    EXPECT_TRUE(callback_received) << "Not received set remote device name result callback";
}

void DistributedSystemTest::RunGetUdidByNetworkId(const std::string& client_name, const std::string &pkgName, const std::string &networkId,
    bool expectRes, const std::string &expectUdid)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    std::string udid;
    int32_t res = env.manager()[client_name]->GetUdidByNetworkId(pkgName, networkId, udid);
    if (!expectRes) {
        EXPECT_NE(res, 0) << "Expected failure to get UDID by network ID";
        return;
    }
    EXPECT_EQ(res, 0) << "Failed to get UDID by network ID";

    std::cout << "[RunGetUdidByNetworkId] UDID: " << udid << std::endl;
    ASSERT_EQ(udid, expectUdid) << "UDID does not match expected value, expected: " << expectUdid;
}

void DistributedSystemTest::RunGetUuidByNetworkId(const std::string& client_name, const std::string &pkgName, const std::string &networkId,
    bool expectRes)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    std::string uuid = "";
    int32_t res = env.manager()[client_name]->GetUuidByNetworkId(pkgName, networkId, uuid);
    if (!expectRes) {
        EXPECT_NE(res, 0) << "Expected failure to get UUID by network ID";
        return;
    }
    EXPECT_EQ(res, 0) << "Failed to get UUID by network ID";

    std::cout << "[RunGetUuidByNetworkId] UUID: " << uuid << std::endl;
    ASSERT_FALSE(uuid.empty()) << "UUID should not be empty";
    env.context()[env.GetSnByClientName(client_name)].uuid = uuid; // Store UUID in context for later use
}

void DistributedSystemTest::RunRegisterPinHolderCallback(const std::string& client_name, const std::string &pkgName, DeviceCallbackWaiter& waiter)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->RegisterPinHolderCallback(pkgName);
    EXPECT_EQ(res, 0) << "Failed to register pin holder callback";

    // bool callback_received = waiter.wait_for_callback(CallbackType::PIN_HOLDER_EVENT, 10);
    // EXPECT_TRUE(callback_received) << "Not received pin holder event callback";
}

void DistributedSystemTest::RunUnRegisterPinHolderCallback(const std::string& client_name, const std::string &pkgName)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->UnRegisterPinHolderCallback(pkgName);
    EXPECT_EQ(res, 0) << "Failed to unregister pin holder callback";
}

void DistributedSystemTest::RunGetLocalDisplayDeviceName(const std::string& client_name, const std::string &pkgName,
    int32_t maxNameLength, bool expectRes, const std::string &expectDisplayName)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    std::string displayName;
    int32_t res = env.manager()[client_name]->GetLocalDisplayDeviceName(pkgName, maxNameLength, displayName);
    if (!expectRes) {
        EXPECT_NE(res, 0) << "Expected failure to get local display device name";
        return;
    }
    EXPECT_EQ(res, 0) << "Failed to get local display device name";

    std::cout << "[RunGetLocalDisplayDeviceName] Display Name: " << displayName << std::endl;
    EXPECT_EQ(displayName, expectDisplayName) << "Display name does not match expected value, expected: " << expectDisplayName;
}

void DistributedSystemTest::RunUnRegisterLocalServiceInfo(const std::string& client_name, const std::string &bundleName,
    int32_t pinExchangeType)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->UnRegisterLocalServiceInfo(bundleName, pinExchangeType);
    EXPECT_EQ(res, 0) << "Failed to unregister local service info";
}

void DistributedSystemTest::RunRegisterLocalServiceInfo(const std::string& client_name, const DMLocalServiceInfoProto &info)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->RegisterLocalServiceInfo(info);
    EXPECT_EQ(res, 0) << "Failed to register local service info";
}

void DistributedSystemTest::RunUpdateLocalServiceInfo(const std::string& client_name, const DMLocalServiceInfoProto &info)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->UpdateLocalServiceInfo(info);
    EXPECT_EQ(res, 0) << "Failed to update local service info";
}

void DistributedSystemTest::RunExportAuthCode(const std::string& client_name)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    std::string authCode = "";
    int32_t res = env.manager()[client_name]->ExportAuthCode(authCode);
    EXPECT_EQ(res, 0) << "Failed to export auth code";
    // 判断authCode是否合理
    std::cout << "[RunExportAuthCode] Auth Code: " << authCode << std::endl;
    ASSERT_EQ(authCode.size(), 6) << "Auth code should be 6 digits";
    for (char c : authCode) {
        ASSERT_TRUE(isdigit(c)) << "Auth code contains non-digit character";
    }
}

void DistributedSystemTest::RunGetNetworkTypeByNetworkId(const std::string& client_name, const std::string &pkgName, const std::string &networkId,
    bool expectRes, int32_t expectType)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t networkType = -1;
    int32_t res = env.manager()[client_name]->GetNetworkTypeByNetworkId(pkgName, networkId, networkType);
    if (!expectRes) {
        EXPECT_NE(res, 0) << "Expected failure to get network type by network ID";
        return;
    }
    EXPECT_EQ(res, 0) << "Failed to get network type by network ID";
    // 判断networkType是否合理
    std::cout << "[RunGetNetworkTypeByNetworkId] Network Type: " << networkType << std::endl;
    ASSERT_EQ(networkType, expectType) << "Network type does not match expected value, expected: " << expectType;
}

void DistributedSystemTest::RunGetDeviceType(const std::string& client_name, const std::string &pkgName, const std::string &networkId,
    bool expectRes, int32_t expectType)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t deviceType = -1;
    int32_t res = env.manager()[client_name]->GetDeviceType(pkgName, networkId, deviceType);
    if (!expectRes) {
        // EXPECT_NE(res, 0) << "Expected failure to get device type";
        ASSERT_EQ(deviceType, -1) << "Device type should be -1";
        return;
    }
    EXPECT_EQ(res, 0) << "Failed to get device type";
    
    std::cout << "[RunGetDeviceType] Device Type: " << deviceType << std::endl;
    ASSERT_EQ(deviceType, expectType) << "Device type does not match expected value, expected: " << expectType;
}

void DistributedSystemTest::RunGetDeviceName(const std::string& client_name, const std::string &pkgName, const std::string &networkId,
    bool expectRes, const std::string &expectDeviceName)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    std::string deviceName = "";
    int32_t res = env.manager()[client_name]->GetDeviceName(pkgName, networkId, deviceName);
    if (!expectRes) {
        // EXPECT_NE(res, 0) << "Expected failure to get device name";
        ASSERT_TRUE(deviceName.empty()) << "Device name should not be empty";
        return;
    }
    EXPECT_EQ(res, 0) << "Failed to get device name";
    
    std::cout << "[RunGetDeviceName] Device Name: " << deviceName << std::endl;
    ASSERT_EQ(deviceName, expectDeviceName) << "Device name does not match expected value, expected: " << expectDeviceName;
}

void DistributedSystemTest::RunGetLocalDeviceName(const std::string& client_name)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    std::string deviceName;
    int32_t res = env.manager()[client_name]->GetLocalDeviceName(deviceName);
    EXPECT_EQ(res, 0) << "Failed to get local device name";
    // 判断deviceName是否合理
}

void DistributedSystemTest::RunGetLocalDeviceInfo(const std::string& client_name, const std::string &pkgName, bool expectRes)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    DmDeviceInfoProto deviceInfo;
    deviceInfo.set_devicetypeid(-1);
    deviceInfo.set_networktype(-1);
    int32_t res = env.manager()[client_name]->GetLocalDeviceInfo(pkgName, deviceInfo);
    if (expectRes) {
        EXPECT_EQ(res, 0) << "Failed to get local device info";
    } else {
        EXPECT_NE(res, 0) << "Expected failure to get local device info";
        return;
    }

    std::cout << "[RunGetLocalDeviceInfo] Device ID: " << deviceInfo.deviceid() << std::endl;
    std::cout << "[RunGetLocalDeviceInfo] Device Name: " << deviceInfo.devicename() << std::endl;
    std::cout << "[RunGetLocalDeviceInfo] Network ID: " << deviceInfo.networkid() << std::endl;
    std::cout << "[RunGetLocalDeviceInfo] Device Type ID: " << deviceInfo.devicetypeid() << std::endl;
    std::cout << "[RunGetLocalDeviceInfo] Network Type: " << deviceInfo.networktype() << std::endl;

    ASSERT_FALSE(deviceInfo.deviceid().empty()) << "UDID should not be empty";
    ASSERT_FALSE(deviceInfo.devicename().empty()) << "Device name should not be empty";
    ASSERT_FALSE(deviceInfo.networkid().empty()) << "Network ID should not be empty";
    ASSERT_FALSE(deviceInfo.devicetypeid() == -1) << "Device type ID should not be -1";
    ASSERT_FALSE(deviceInfo.networktype() == -1) << "Network type should not be -1";

    std::string sn = env.GetSnByClientName(client_name);
    if (!deviceInfo.deviceid().empty() && !deviceInfo.networkid().empty() && !deviceInfo.devicename().empty()) {
        env.context()[sn].local_device_info = deviceInfo;
    }
}

void DistributedSystemTest::RunGetDeviceInfo(const std::string& client_name, const std::string &pkgName, const std::string &networkId,
    bool expectRes, const DmDeviceInfoProto &expectInfo)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    DmDeviceInfoProto deviceInfo;
    deviceInfo.set_devicetypeid(-1);
    int32_t res = env.manager()[client_name]->GetDeviceInfo(pkgName, networkId, deviceInfo);
    if (!expectRes) {
        // EXPECT_NE(res, 0) << "Expected failure to get device info";
        ASSERT_TRUE(deviceInfo.deviceid().empty()) << "UDID should not be empty";
        ASSERT_TRUE(deviceInfo.devicename().empty()) << "Device name should not be empty";
        ASSERT_TRUE(deviceInfo.networkid().empty()) << "Network ID should not be empty";
        ASSERT_TRUE(deviceInfo.devicetypeid() == -1) << "Device type ID should not be -1";
        return;
    }
    EXPECT_EQ(res, 0) << "Failed to get device info";
    // 判断deviceInfo是否合理
    std::cout << "[RunGetDeviceInfo] Device ID: " << deviceInfo.deviceid() << std::endl;
    std::cout << "[RunGetDeviceInfo] Device Name: " << deviceInfo.devicename() << std::endl;
    std::cout << "[RunGetDeviceInfo] Network ID: " << deviceInfo.networkid() << std::endl;
    std::cout << "[RunGetDeviceInfo] Device Type ID: " << deviceInfo.devicetypeid() << std::endl;

    // Compare with expected values
    EXPECT_EQ(deviceInfo.deviceid(), expectInfo.deviceid()) << "Device ID does not match expected value, expected: " << expectInfo.deviceid();
    EXPECT_EQ(deviceInfo.devicename(), expectInfo.devicename()) << "Device name does not match expected value, expected: " << expectInfo.devicename();
    EXPECT_EQ(deviceInfo.networkid(), expectInfo.networkid()) << "Network ID does not match expected value, expected: " << expectInfo.networkid();
    EXPECT_EQ(deviceInfo.devicetypeid(), expectInfo.devicetypeid()) << "Device type ID does not match expected value, expected: " << expectInfo.devicetypeid();
}

void DistributedSystemTest::RunGetAvailableDeviceList(const std::string& client_name, const std::string &pkgName)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    std::vector<DmDeviceBasicInfoProto> deviceList;
    int32_t res = env.manager()[client_name]->GetAvailableDeviceList(pkgName, deviceList);
    EXPECT_EQ(res, 0) << "Failed to get available device list";
    // 判断deviceList是否合理
}

void DistributedSystemTest::RunCreatePinHolder(const std::string& client_name, const std::string& localUdid,
    const std::string& targetUdid, const std::string &pkgName, int32_t pinType, const std::string &payLoad)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t bindIndex = -1;
    {
        std::lock_guard<std::mutex> ctx_lock(env.context_mutex());
        auto& udidMap = env.udid_hashes();
        auto& discInfo = env.context()[localUdid].discover_info;
        std::string targetTrueUdidHash = "";

        for (const auto& [udid, udidHash] : udidMap) {
            if (udid == targetUdid) {
                targetTrueUdidHash = udidHash;
                break;
            }
        }

        for (const auto& [index, udid] : discInfo) {
            std::cout << "[RunCreatePinHolder] Discover Info - Index: " << index << ", UDID: " << udid << std::endl;
            if (udid == targetTrueUdidHash) {
                bindIndex = index;
                break;
            }
        }

        EXPECT_NE(bindIndex, -1) << "Target UDID not found: " << targetTrueUdidHash;
    }
    std::cout << "[RunCreatePinHolder] Binding index: " << bindIndex << " for client: " << client_name << std::endl;
    if (bindIndex == -1) {
        std::cout << "[RunCreatePinHolder] No device found to bind for client: " << client_name << std::endl;
        return;
    }

    int32_t res = env.manager()[client_name]->CreatePinHolder(pkgName, bindIndex, static_cast<DmPinTypeProto>(pinType),
        payLoad);
    EXPECT_EQ(res, 0) << "Failed to create pin holder";
}

void DistributedSystemTest::RunDestroyPinHolder(const std::string& client_name, const std::string& localUdid,
    const std::string& targetUdid, const std::string &pkgName, int32_t pinType, const std::string &payLoad)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t bindIndex = -1;
    {
        std::lock_guard<std::mutex> ctx_lock(env.context_mutex());
        auto& udidMap = env.udid_hashes();
        auto& discInfo = env.context()[localUdid].discover_info;
        std::string targetTrueUdidHash = "";

        for (const auto& [udid, udidHash] : udidMap) {
            if (udid == targetUdid) {
                targetTrueUdidHash = udidHash;
                break;
            }
        }

        for (const auto& [index, udid] : discInfo) {
            std::cout << "[RunDestroyPinHolder] Discover Info - Index: " << index << ", UDID: " << udid << std::endl;
            if (udid == targetTrueUdidHash) {
                bindIndex = index;
                break;
            }
        }

        EXPECT_NE(bindIndex, -1) << "Target UDID not found: " << targetTrueUdidHash;
    }
    std::cout << "[RunDestroyPinHolder] Binding index: " << bindIndex << " for client: " << client_name << std::endl;
    if (bindIndex == -1) {
        std::cout << "[RunDestroyPinHolder] No device found to bind for client: " << client_name << std::endl;
        return;
    }

    int32_t res = env.manager()[client_name]->DestroyPinHolder(pkgName, bindIndex, static_cast<DmPinTypeProto>(pinType),
        payLoad);
    EXPECT_EQ(res, 0) << "Failed to destroy pin holder";
}

void DistributedSystemTest::RunNotifyEvent(const std::string& client_name, const std::string &pkgName,
    int32_t eventId, const std::string &event)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->NotifyEvent(pkgName, eventId, event);
    EXPECT_EQ(res, 0) << "Failed to notify event";
}

void DistributedSystemTest::RunGetEncryptedUuidByNetworkId(const std::string& client_name, const std::string &pkgName, const std::string &networkId,
    bool expectRes)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    std::string encryptedUuid = "";
    int32_t res = env.manager()[client_name]->GetEncryptedUuidByNetworkId(pkgName, networkId, encryptedUuid);
    if (!expectRes) {
        EXPECT_NE(res, 0) << "Expected failure to get encrypted UUID";
        return;
    }
    EXPECT_EQ(res, 0) << "Failed to get encrypted UUID";
    // 判断encryptedUuid是否合理
    std::cout << "[RunGetEncryptedUuidByNetworkId] Encrypted UUID: " << encryptedUuid << std::endl;
    ASSERT_FALSE(encryptedUuid.empty()) << "Encrypted UUID should not be empty";
}

void DistributedSystemTest::RunGenerateEncryptedUuid(const std::string& client_name, const std::string &pkgName, const std::string &uuid, const std::string &appId)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    std::string encryptedUuid = "";
    int32_t res = env.manager()[client_name]->GenerateEncryptedUuid(pkgName, uuid, appId, encryptedUuid);
    EXPECT_EQ(res, 0) << "Failed to generate encrypted UUID";
    // 判断encryptedUuid是否合理
    std::cout << "[RunGenerateEncryptedUuid] Encrypted UUID: " << encryptedUuid << std::endl;
    ASSERT_FALSE(encryptedUuid.empty()) << "Encrypted UUID should not be empty";
}

void DistributedSystemTest::InitTestDemo(const std::string& client_name)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->InitTestDemo();
    EXPECT_EQ(res, 0) << "Failed to initialize test demo";
}

void DistributedSystemTest::ReleaseTestDemo(const std::string& client_name)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->ReleaseTestDemo();
    EXPECT_EQ(res, 0) << "Failed to release test demo";
}

void DistributedSystemTest::StopPhoneServer(const std::string& client_name)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->StopTest();
    EXPECT_EQ(res, 0) << "Failed to stop test";
}

void DistributedSystemTest::KillSoftbusProcess(const std::string& localUdid)
{
    std::string command = "hdc -t " + localUdid + " shell ps -A|grep softbus_server";
    FILE* pipe = popen(command.c_str(), "r");
    if (!pipe) {
        std::cerr << "[DEBUG]KillSoftbusProcess cannot run command" << std::endl;
        return;
    }

    char buffer[128];
    std::string result;
    while (fgets(buffer, sizeof(buffer), pipe) != nullptr) {
        result += buffer;
    }
    pclose(pipe);

    if (!result.empty()) {
        std::istringstream iss(result);
        std::string line;
        std::getline(iss, line); // 获取第一行

        std::istringstream lineStream(line);
        std::string pid;
        lineStream >> pid; // 读取第一个单词

        if (!pid.empty()) {
            std::cout << "KillSoftbusProcess Get softbus_server PID is: " << pid << std::endl;
            command = "hdc -t " + localUdid + " shell kill " + pid;
        } else {
            std::cerr << "KillSoftbusProcess output format error" << std::endl;
        }
    } else {
        std::cerr << "KillSoftbusProcess command has no output" << std::endl;
    }
}

void DistributedSystemTest::KillDMProcess(const std::string& localUdid)
{
    std::string command = "hdc -t " + localUdid + " shell ps -A|grep device_manager";
    FILE* pipe = popen(command.c_str(), "r");
    if (!pipe) {
        std::cerr << "[DEBUG]KillSoftbusProcess cannot run command" << std::endl;
        return;
    }

    char buffer[128];
    std::string result;
    while (fgets(buffer, sizeof(buffer), pipe) != nullptr) {
        result += buffer;
    }
    pclose(pipe);

    if (!result.empty()) {
        std::istringstream iss(result);
        std::string line;
        std::getline(iss, line); // 获取第一行

        std::istringstream lineStream(line);
        std::string pid;
        lineStream >> pid; // 读取第一个单词

        if (!pid.empty()) {
            std::cout << "KillSoftbusProcess Get softbus_server PID is: " << pid << std::endl;
            command = "hdc -t " + localUdid + " shell kill " + pid;
        } else {
            std::cerr << "KillSoftbusProcess output format error" << std::endl;
        }
    } else {
        std::cerr << "KillSoftbusProcess command has no output" << std::endl;
    }
}

void DistributedSystemTest::GetUdidHash(const std::string& client_name)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    std::string sn = env.GetSnByClientName(client_name);
    std::string udid = env.true_udids().at(sn);
    std::string udidHash;
    int32_t res = env.manager()[client_name]->GetUdidHash(udid, udidHash);
    std::cout << "[GetUdidHash] UDID Hash for " << udid << " is " << udidHash << std::endl;
    env.udid_hashes().insert(std::make_pair(sn, udidHash));
}

void DistributedSystemTest::RunRegisterAuthenticationType(const std::string& client_name, const std::string &pkgName,
    const std::map<std::string, std::string> &authParam)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->RegisterAuthenticationType(pkgName, authParam);
    EXPECT_EQ(res, 0) << "Failed to register authentication type";
}

void DistributedSystemTest::RunGetAllTrustedDeviceList(const std::string& client_name, const std::string &pkgName,
    const std::string &extra, bool expectRes)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    std::vector<DmDeviceInfoProto> deviceMap;
    int32_t res = env.manager()[client_name]->GetAllTrustedDeviceList(pkgName, extra, deviceMap);
    if (!expectRes) {
        EXPECT_NE(res, 0) << "Expected failure to get all trusted device list";
        return;
    }
    EXPECT_EQ(res, 0) << "Failed to get all trusted device list";

    for (const auto &device : deviceMap) {
        std::cout << "Device UDID: " << device.deviceid() << ", Name: " << device.devicename() << std::endl;
    }
}

void DistributedSystemTest::RunGetDeviceScreenStatus(const std::string& client_name, const std::string &pkgName,
    const std::string &networkId, bool expectRes)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t screenStatus;
    int32_t res = env.manager()[client_name]->GetDeviceScreenStatus(pkgName, networkId, screenStatus);
    if (!expectRes) {
        EXPECT_NE(res, 0) << "Expected failure to get device screen status";
        return;
    }
    EXPECT_EQ(res, 0) << "Failed to get device screen status";

    // 亮屏状态下是1
    std::cout << "[RunGetDeviceScreenStatus] Screen Status for Network ID " << networkId << " is " << screenStatus << std::endl;
    ASSERT_TRUE(screenStatus == 1);
}

void DistributedSystemTest::RunStopAuthenticateDevice(const std::string& client_name, const std::string &pkgName)
{
    auto& env = GlobalEnvironment::instance();
    // std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->StopAuthenticateDevice(pkgName);
    EXPECT_EQ(res, 0) << "Failed to stop authenticate device";
}

void DistributedSystemTest::RunGetNetworkIdByUdid(const std::string& client_name, const std::string &pkgName, const std::string &udid, bool expectRes,
    const std::string &expectNetworkId)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    std::string networkId = "";
    int32_t res = env.manager()[client_name]->GetNetworkIdByUdid(pkgName, udid, networkId);
    if (expectRes) {
        EXPECT_EQ(res, 0) << "Failed to get network ID by UDID";
    } else {
        EXPECT_NE(res, 0) << "Unexpected success in getting network ID by UDID";
        return;
    }
    // 判断networkId是否合理
    std::cout << "[RunGetNetworkIdByUdid] Network ID for UDID " << udid << " is " << networkId << std::endl;
    ASSERT_EQ(networkId, expectNetworkId) << "Network ID does not match expected value for UDID: " << udid;
}

void DistributedSystemTest::RunRegisterCredentialAuthStatusCallback(const std::string& client_name, const std::string &pkgName, DeviceCallbackWaiter& waiter)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->RegisterCredentialAuthStatusCallback(pkgName);
    EXPECT_EQ(res, 0) << "Failed to register credential auth status callback";
}

void DistributedSystemTest::RunUnRegisterCredentialAuthStatusCallback(const std::string& client_name, const std::string &pkgName)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->UnRegisterCredentialAuthStatusCallback(pkgName);
    EXPECT_EQ(res, 0) << "Failed to unregister credential auth status callback";
}

void DistributedSystemTest::RunRegisterSinkBindCallback(const std::string& client_name, const std::string &pkgName)
{
    auto& env = GlobalEnvironment::instance();
    // std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->RegisterSinkBindCallback(pkgName);
    EXPECT_EQ(res, 0) << "Failed to register sink bind callback";
}

void DistributedSystemTest::RunUnRegisterSinkBindCallback(const std::string& client_name, const std::string &pkgName)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->UnRegisterSinkBindCallback(pkgName);
    EXPECT_EQ(res, 0) << "Failed to unregister sink bind callback";
}

void DistributedSystemTest::RunRegisterDeviceScreenStatusCallback(const std::string& client_name, const std::string &pkgName, DeviceCallbackWaiter& waiter)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->RegisterDeviceScreenStatusCallback(pkgName);
    EXPECT_EQ(res, 0) << "Failed to register device screen status callback";

    bool callback_received = waiter.wait_for_callback(CallbackType::DEVICE_SCREEN_STATUS, 20);
    EXPECT_TRUE(callback_received) << "Not received device screen status callback";
}

void DistributedSystemTest::RunUnRegisterDeviceScreenStatusCallback(const std::string& client_name, const std::string &pkgName)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->UnRegisterDeviceScreenStatusCallback(pkgName);
    EXPECT_EQ(res, 0) << "Failed to unregister device screen status callback";
}

void DistributedSystemTest::RunGetDeviceProfileInfoList(const std::string& client_name, const std::string &pkgName,
    const DmDeviceProfileInfoFilterOptionsProto &filter, DeviceCallbackWaiter& waiter, const std::string &expectDeviceId)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->GetDeviceProfileInfoList(pkgName, filter);
    EXPECT_EQ(res, 0) << "Failed to get device profile info list";

    bool callback_received = waiter.wait_for_callback(CallbackType::GET_DEVICE_PROFILE_INFO_LIST_RESULT, 20);
    EXPECT_TRUE(callback_received) << "Not received get device profile info list result callback";
    const auto& infoList = env.context()[env.GetSnByClientName(client_name)].device_profile_info;
    EXPECT_FALSE(infoList.empty()) << "Device profile info list is empty";
    for (const auto &info : infoList) {
        std::cout << "Device Profile Info - Device ID: " << info.deviceid() << ", Sn: " << info.devicesn() << std::endl;
        EXPECT_EQ(info.deviceid(), expectDeviceId) << "Device ID do not match";
    }
}

void DistributedSystemTest::RunGetDeviceIconInfo(const std::string& client_name, const std::string &pkgName,
    const DmDeviceIconInfoFilterOptionsProto &filter, DeviceCallbackWaiter& waiter, bool expectRes)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->GetDeviceIconInfo(pkgName, filter);
    if (!expectRes) {
        EXPECT_NE(res, 0) << "Expected failure to get device icon info";
        return;
    }
    EXPECT_EQ(res, 0) << "Failed to get device icon info";

    bool callback_received = waiter.wait_for_callback(CallbackType::GET_DEVICE_ICON_INFO_RESULT, 20);
    EXPECT_TRUE(callback_received) << "Not received get device icon info result callback or icon info is empty";
}

void DistributedSystemTest::RunPutDeviceProfileInfoList(const std::string& client_name, const std::string &pkgName,
    const std::vector<DmDeviceProfileInfoProto> &infoList)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->PutDeviceProfileInfoList(pkgName, infoList);
    EXPECT_EQ(res, 0) << "Failed to put device profile info list";
}

void DistributedSystemTest::RunRegisterDiscoveryCallback(const std::string& client_name, const std::string &pkgName, const std::map<std::string, std::string> &discoverParam,
        const std::map<std::string, std::string> &filterOptions, DeviceCallbackWaiter& waiter)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->RegisterDiscoveryCallback(pkgName, discoverParam, filterOptions);
    EXPECT_EQ(res, 0) << "Failed to register discovery callback";

    bool callback_received = waiter.wait_for_callback(CallbackType::DEVICE_FOUND, 20);
    EXPECT_TRUE(callback_received) << "Not received discovery result callback";
}

void DistributedSystemTest::RunUnRegisterDiscoveryCallback(const std::string& client_name, const std::string &pkgName)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->UnRegisterDiscoveryCallback(pkgName);
    EXPECT_EQ(res, 0) << "Failed to unregister discovery callback";
}

void DistributedSystemTest::RunStartAdvertising(const std::string& client_name, const std::string &pkgName, const std::map<std::string, std::string> &advertiseParam,
    DeviceCallbackWaiter& waiter)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->StartAdvertising(pkgName, advertiseParam);
    EXPECT_EQ(res, 0) << "Failed to start advertising";

    // bool callback_received = waiter.wait_for_callback(CallbackType::PUBLISH_RESULT, 20);
    // EXPECT_TRUE(callback_received) << "Not received advertising result callback";
}

void DistributedSystemTest::RunStopAdvertising(const std::string& client_name, const std::string &pkgName, const std::map<std::string, std::string> &advertiseParam)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->StopAdvertising(pkgName, advertiseParam);
    EXPECT_EQ(res, 0) << "Failed to stop advertising";
}

void DistributedSystemTest::RunGetDeviceSecurityLevel(const std::string& client_name, const std::string &pkgName, const std::string &networkId,
    bool expectRes)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t securityLevel = -1;
    int32_t res = env.manager()[client_name]->GetDeviceSecurityLevel(pkgName, networkId, securityLevel);
    if (!expectRes) {
        EXPECT_NE(res, 0) << "Expected failure to get device security level";
        return;
    }
    EXPECT_EQ(res, 0) << "Failed to get device security level";
    // 判断securityLevel是否合理
    std::cout << "[RunGetDeviceSecurityLevel] Security Level for Network ID " << networkId << " is " << securityLevel << std::endl;
    EXPECT_NE(securityLevel, -1) << "Invalid security level";
}

void DistributedSystemTest::RunIsSameAccount(const std::string& client_name, const std::string &networkId, bool expectRes)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t isSameAccount = env.manager()[client_name]->IsSameAccount(networkId);
    if (!expectRes) {
        EXPECT_NE(isSameAccount, 0) << "Expected failure to check if same account";
        return;
    }
    EXPECT_EQ(isSameAccount, 0) << "Failed to check if same account";
}

void DistributedSystemTest::RunCheckAccessControl(const std::string& client_name, const DmAccessCallerParam &caller, const DmAccessCalleeParam &callee,
    bool expectRes)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->CheckAccessControl(caller, callee);
    if (!expectRes) {
        EXPECT_NE(res, 0) << "Expected failure to check access control";
        return;
    }
    EXPECT_EQ(res, 0) << "Failed to check access control";
}

void DistributedSystemTest::RunCheckIsSameAccount(const std::string& client_name, const DmAccessCallerParam &caller, const DmAccessCalleeParam &callee,
    bool expectRes)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->CheckIsSameAccount(caller, callee);
    if (!expectRes) {
        EXPECT_NE(res, 0) << "Expected failure to check if same account";
        return;
    }
    EXPECT_NE(res, 0) << "Failed to check sink is same account";
}

void DistributedSystemTest::RunGetErrCode(const std::string& client_name, int32_t errCode, int32_t expectErrCode)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->GetErrCode(errCode);
    EXPECT_EQ(res, expectErrCode) << "Error code mismatch";
}

void DistributedSystemTest::RunShiftLNNGear(const std::string& client_name, const std::string &pkgName)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->ShiftLNNGear(pkgName);
    EXPECT_EQ(res, 0) << "Failed to shift LNN gear";
}

void DistributedSystemTest::RunSetDnPolicy(const std::string& client_name, const std::string &pkgName, const std::map<std::string, std::string> &policy)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->SetDnPolicy(pkgName, policy);
    EXPECT_EQ(res, 0) << "Failed to set DN policy";
}

void DistributedSystemTest::RunUnbindTarget(const std::string& client_name, const std::string &pkgName, PeerTargetIdProto targetId,
    std::map<std::string, std::string> &unbindParam, DeviceCallbackWaiter& waiter)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->UnbindTarget(pkgName, targetId, unbindParam);
    EXPECT_EQ(res, 0) << "Failed to unbind target";

    bool callback_received = waiter.wait_for_callback(CallbackType::UNBIND_RESULT, 20);
    EXPECT_TRUE(callback_received) << "Not received unbind result callback";
}

void DistributedSystemTest::RunRegDevTrustChangeCallback(const std::string& client_name, const std::string &pkgName, DeviceCallbackWaiter& waiter)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->RegDevTrustChangeCallback(pkgName);
    EXPECT_EQ(res, 0) << "Failed to register device trust change callback";

    // bool callback_received = waiter.wait_for_callback(CallbackType::DEVICE_TRUST_CHANGE, 20);
    // EXPECT_TRUE(callback_received) << "Not received device trust change callback";
}

void DistributedSystemTest::RunDpAclAdd(const std::string& client_name, int64_t accessControlId, const std::string &udid, int32_t bindType, int32_t expectRes)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->DpAclAdd(accessControlId, udid, bindType);
    if (expectRes != 0) {
        EXPECT_NE(res, 0) << "Expected failure to add DP ACL";
        return;
    }
    EXPECT_EQ(res, 0) << "Failed to add DP ACL";
}

void DistributedSystemTest::GetCurrentUserIdAndAccountIdAndTokenId(const std::string& client_name, const std::string &pkgName)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t userId;
    std::string accountId;
    int64_t tokenId;
    int32_t res = env.manager()[client_name]->GetCurrentUserIdAndAccountIdAndTokenId(pkgName, userId, accountId, tokenId);
    EXPECT_EQ(res, 0) << "Failed to get current user ID, account ID and token ID";

    std::cout << "[GetCurrentUserIdAndAccountIdAndTokenId] User ID: " << userId << ", Account ID: " << accountId
              << ", Token ID: " << tokenId << std::endl;
    env.context()[env.GetSnByClientName(client_name)].userId = userId;
    env.context()[env.GetSnByClientName(client_name)].accountId = accountId;
    env.context()[env.GetSnByClientName(client_name)].tokenId = tokenId;
}

void DistributedSystemTest::ChangeProcessName(const std::string& client_name, const std::string &processName)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->ChangeProcessName(processName);
    EXPECT_EQ(res, 0) << "Failed to change process name";
}

void DistributedSystemTest::RunInitDeviceManager(const std::string& client_name, const std::string &pkgName, DeviceCallbackWaiter& waiter)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->InitDeviceManager(pkgName);
    EXPECT_EQ(res, 0) << "Failed to initialize device manager";

    bool callback_received = waiter.wait_for_callback(CallbackType::INIT_DEVICE_MANAGER, 10);
    EXPECT_TRUE(callback_received) << "Not received initialize device manager result callback";
}

void DistributedSystemTest::RunUnInitDeviceManager(const std::string& client_name, const std::string &pkgName)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->UnInitDeviceManager(pkgName);
    EXPECT_EQ(res, 0) << "Failed to unregister init device manager";
}

void DistributedSystemTest::RunRegisterDevStateCallback(const std::string& client_name, const std::string &pkgName, const std::string &extra,
    DeviceCallbackWaiter& waiter)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->RegisterDevStateCallback(pkgName, extra);
    EXPECT_EQ(res, 0) << "Failed to register device state callback";

    bool callback_received = waiter.wait_for_callback(CallbackType::DEVICE_STATE, 10);
    EXPECT_TRUE(callback_received) << "Not received register device state callback result callback";
}

void DistributedSystemTest::RunUnRegisterDevStateCallback(const std::string& client_name, const std::string &pkgName)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->UnRegisterDevStateCallback(pkgName);
    EXPECT_EQ(res, 0) << "Failed to unregister device state callback";
}

void DistributedSystemTest::RunRegisterDevStatusCallback(const std::string& client_name, const std::string &pkgName, const std::string &extra,
    DeviceCallbackWaiter& waiter)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->RegisterDevStatusCallback(pkgName, extra);
    EXPECT_EQ(res, 0) << "Failed to register device status callback";

    bool callback_received = waiter.wait_for_callback(CallbackType::DEVICE_STATUS, 10);
    EXPECT_TRUE(callback_received) << "Not received register device status callback result callback";
}

void DistributedSystemTest::RunUnRegisterDevStatusCallback(const std::string& client_name, const std::string &pkgName)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->UnRegisterDevStatusCallback(pkgName);
    EXPECT_EQ(res, 0) << "Failed to unregister device status callback";
}

void DistributedSystemTest::RunRegisterDeviceManagerFaCallback(const std::string& client_name, const std::string &pkgName, DeviceCallbackWaiter& waiter)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->RegisterDeviceManagerFaCallback(pkgName);
    EXPECT_EQ(res, 0) << "Failed to register device manager FA callback";

    bool callback_received = waiter.wait_for_callback(CallbackType::CALL_DEVICE_MANAGER_UI, 10);
    EXPECT_TRUE(callback_received) << "Not received register device manager FA callback result callback";
}

void DistributedSystemTest::RunUnRegisterDeviceManagerFaCallback(const std::string& client_name, const std::string &pkgName)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->UnRegisterDeviceManagerFaCallback(pkgName);
    EXPECT_EQ(res, 0) << "Failed to unregister device manager FA callback";
}

void DistributedSystemTest::RunSetUserOperation(const std::string& client_name, const std::string &pkgName,
    int32_t action, const std::string &params)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->SetUserOperation(pkgName, action, params);
    EXPECT_EQ(res, 0) << "Failed to set user operation";
}

void DistributedSystemTest::RunRequestCredential(const std::string& client_name, const std::string &pkgName,
    const std::string &reqJsonStr, bool expectRes)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    std::string returnJsonStr;
    int32_t res = env.manager()[client_name]->RequestCredential(pkgName, reqJsonStr, returnJsonStr);
    if (!expectRes) {
        EXPECT_NE(res, 0) << "Expected failure to request credential";
        return;
    }
    EXPECT_EQ(res, 0) << "Failed to request credential";

    // 判断returnJsonStr是否合理
    std::cout << "[RunRequestCredential] Return JSON String: " << returnJsonStr << std::endl;
    ASSERT_FALSE(returnJsonStr.empty()) << "Return JSON String should not be empty";
}

void DistributedSystemTest::RunImportCredential(const std::string& client_name, const std::string &pkgName, const std::string &credentialInfo)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->ImportCredential(pkgName, credentialInfo);
    EXPECT_EQ(res, 0) << "Failed to import credential";
}

void DistributedSystemTest::RunDeleteCredential(const std::string& client_name, const std::string &pkgName, const std::string &deleteInfo)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->DeleteCredential(pkgName, deleteInfo);
    EXPECT_EQ(res, 0) << "Failed to delete credential";
}

void DistributedSystemTest::RunRegisterCredentialCallback(const std::string& client_name, const std::string &pkgName, DeviceCallbackWaiter& waiter)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->RegisterCredentialCallback(pkgName);
    EXPECT_EQ(res, 0) << "Failed to register credential callback";

    bool callback_received = waiter.wait_for_callback(CallbackType::CREDENTIAL_RESULT, 10);
    EXPECT_TRUE(callback_received) << "Not received register device state callback result callback";
}

void DistributedSystemTest::RunUnRegisterCredentialCallback(const std::string& client_name, const std::string &pkgName)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->UnRegisterCredentialCallback(pkgName);
    EXPECT_EQ(res, 0) << "Failed to unregister credential callback";
}

void DistributedSystemTest::RunRequestCredentialret(const std::string& client_name, const std::string &pkgName, std::string &returnJsonStr)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->RequestCredentialret(pkgName, returnJsonStr);
    EXPECT_EQ(res, 0) << "Failed to request credential";
}
void DistributedSystemTest::RunCheckCredential(const std::string& client_name, const std::string &pkgName, const std::string &reqJsonStr, std::string &returnJsonStr)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->CheckCredentialret(pkgName, reqJsonStr, returnJsonStr);
    EXPECT_EQ(res, 0) << "Failed to check credential";
}
void DistributedSystemTest::RunImportCredentialret(const std::string& client_name,const std::string &pkgName, const std::string &reqJsonStr, std::string &returnJsonStr)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->ImportCredentialret(pkgName, reqJsonStr, returnJsonStr);
    EXPECT_EQ(res, 0) << "Failed to import credential";
}
void DistributedSystemTest::RunDeleteCredentialret(const std::string& client_name, const std::string &pkgName, const std::string &reqJsonStr, std::string &returnJsonStr)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->DeleteCredentialret(pkgName, reqJsonStr, returnJsonStr);
    EXPECT_EQ(res, 0) << "Failed to delete credential";
}
void DistributedSystemTest::RunCheckAPIAccessPermission(const std::string& client_name)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->CheckAPIAccessPermission();
    EXPECT_EQ(res, 0) << "Failed to check API access permission";
}
void DistributedSystemTest::RunCheckNewAPIAccessPermission(const std::string& client_name)
{
    auto& env = GlobalEnvironment::instance();
    std::lock_guard<std::mutex> lock(env.clients_mutex());

    ASSERT_TRUE(env.manager().FindClient(client_name)) << "Client not found: " << client_name;

    int32_t res = env.manager()[client_name]->CheckNewAPIAccessPermission();
    EXPECT_EQ(res, 0) << "Failed to check new API access permission";
}