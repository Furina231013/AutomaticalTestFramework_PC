#include "distributed_test.h"

void DistributedSystemTest::BindFunction(const std::string& src_client_name, const std::string& sink_client_name,
    const std::string& localUdid, const std::string& targetUdid, BindStatus status, AuthType authType,
    DeviceCallbackWaiter& waiter)
{
    auto& env = GlobalEnvironment::instance();
    const int maxRetries = 2;
    int retryCount = 0;
    BindFailedReason finalRes = BindFailedReason::BIND_FAILED_REASON_ELSE;

    while (retryCount <= maxRetries) {
        RunStartDiscovery(src_client_name, env.waiter(src_client_name));
        RunStopDiscovery(src_client_name);

        auto res = RunBindTarget(
            src_client_name, sink_client_name, localUdid, targetUdid, status, authType, env.waiter(src_client_name));
        finalRes = res;

        // 检查结果：若成功或非目标错误，退出循环
        if (res == BindFailedReason::BIND_FAILED_REASON_BIND_SUCCESS) {
            break;
        }

        // 若为目标错误且未达最大重试次数，等待后重试
        if (retryCount < maxRetries) {
            std::cout << "[BindTargetFunction] Target device not found, retrying (" << retryCount + 1 << "/"
                      << maxRetries << ")..." << std::endl;
            // 添加重试间隔，避免频繁重试
            std::this_thread::sleep_for(std::chrono::milliseconds(5000));
        }
        retryCount++;
    }

    if (finalRes == BindFailedReason::BIND_FAILED_REASON_NOT_FOUND_DEVICE) {
        std::cout << "[BindTargetFunction] Failed after " << maxRetries + 1 << " attempts: target device not found."
                  << std::endl;
    }
}

TEST_F(DistributedSystemTest, StartDiscoveryServer1)
{
    auto& env = GlobalEnvironment::instance();
    RunStartDiscovery("server1", env.waiter("server1"));
    RunStopDiscovery("server1");
}

TEST_F(DistributedSystemTest, StartDiscoveryServer2)
{
    auto& env = GlobalEnvironment::instance();
    RunStartDiscovery("server2", env.waiter("server2"));
    RunStopDiscovery("server2");
}

TEST_F(DistributedSystemTest, StartDiscoveryAgainServer1)
{
    auto& env = GlobalEnvironment::instance();
    RunStartDiscovery("server1", env.waiter("server1"));
    RunStopDiscovery("server1");
    RunStartDiscovery("server1", env.waiter("server1"));
    RunStopDiscovery("server1");
    RunStartDiscovery("server1", env.waiter("server1"));
    RunStopDiscovery("server1");
}

TEST_F(DistributedSystemTest, StartDiscoveryAgainServer2)
{
    auto& env = GlobalEnvironment::instance();
    RunStartDiscovery("server2", env.waiter("server2"));
    RunStopDiscovery("server2");
    RunStartDiscovery("server2", env.waiter("server2"));
    RunStopDiscovery("server2");
    RunStartDiscovery("server2", env.waiter("server2"));
    RunStopDiscovery("server2");
}

TEST_F(DistributedSystemTest, UnbindCheckLocalServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    BindFunction("server1", "server2", udids[0], udids[1], BindStatus::ALWAYS_ALLOW, AuthType::AUTH_TYPE_PIN, env.waiter("server1"));
    RunGetTrustedDeviceList("server1", 1);
    RunUnbindDevice("server1", udids[0], env.udid_hashes()[udids[1]]);
    RunGetTrustedDeviceList("server1", 0);
}

TEST_F(DistributedSystemTest, UnbindCheckLocalServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    BindFunction("server2", "server1", udids[1], udids[0], BindStatus::ALWAYS_ALLOW, AuthType::AUTH_TYPE_PIN, env.waiter("server2"));
    RunGetTrustedDeviceList("server2", 1);
    RunUnbindDevice("server2", udids[1], env.udid_hashes()[udids[0]]);
    RunGetTrustedDeviceList("server2", 0);
}

TEST_F(DistributedSystemTest, UnbindCheckBroadCastServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    BindFunction("server1", "server2", udids[0], udids[1], BindStatus::ALWAYS_ALLOW, AuthType::AUTH_TYPE_PIN, env.waiter("server1"));
    RunGetTrustedDeviceList("server1", 1);
    RunUnbindDevice("server1", udids[0], env.udid_hashes()[udids[1]]);
    RunGetTrustedDeviceList("server2", 0);
}

TEST_F(DistributedSystemTest, UnbindCheckBroadCastServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    BindFunction("server2", "server1", udids[1], udids[0], BindStatus::ALWAYS_ALLOW, AuthType::AUTH_TYPE_PIN, env.waiter("server2"));
    RunGetTrustedDeviceList("server2", 1);
    RunUnbindDevice("server2", udids[1], env.udid_hashes()[udids[0]]);
    RunGetTrustedDeviceList("server1", 0);
}

TEST_F(DistributedSystemTest, BindTargetAlwaysAllowServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    BindFunction("server1", "server2", udids[0], udids[1], BindStatus::ALWAYS_ALLOW, AuthType::AUTH_TYPE_PIN, env.waiter("server1"));
    RunGetTrustedDeviceList("server1", 1);
    RunUnbindDevice("server1", udids[0], env.udid_hashes()[udids[1]]);
}

TEST_F(DistributedSystemTest, BindTargetAlwaysAllowServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    BindFunction("server2", "server1", udids[1], udids[0], BindStatus::ALWAYS_ALLOW, AuthType::AUTH_TYPE_PIN, env.waiter("server2"));
    RunGetTrustedDeviceList("server2", 1);
    RunUnbindDevice("server2", udids[1], env.udid_hashes()[udids[0]]);
}

TEST_F(DistributedSystemTest, BindTargetAllowOnceServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    BindFunction("server1", "server2", udids[0], udids[1], BindStatus::ALLOW_ONCE, AuthType::AUTH_TYPE_PIN, env.waiter("server1"));
    RunGetTrustedDeviceList("server1", 1);
    RunUnbindDevice("server1", udids[0], env.udid_hashes()[udids[1]]);
}

TEST_F(DistributedSystemTest, BindTargetAllowOnceServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    BindFunction("server2", "server1", udids[1], udids[0], BindStatus::ALLOW_ONCE, AuthType::AUTH_TYPE_PIN, env.waiter("server2"));
    RunGetTrustedDeviceList("server2", 1);
    RunUnbindDevice("server2", udids[1], env.udid_hashes()[udids[0]]);
}

TEST_F(DistributedSystemTest, BindTargetNotAllowServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    BindFunction("server1", "server2", udids[0], udids[1], BindStatus::NOT_ALLOW, AuthType::AUTH_TYPE_PIN, env.waiter("server1"));
}

TEST_F(DistributedSystemTest, BindTargetNotAllowServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    BindFunction("server2", "server1", udids[1], udids[0], BindStatus::NOT_ALLOW, AuthType::AUTH_TYPE_PIN, env.waiter("server2"));
}

TEST_F(DistributedSystemTest, BindTargetConfirmTimeoutServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    BindFunction("server1", "server2", udids[0], udids[1], BindStatus::WAIT_FOR_CONFIRM_TIMEOUT, AuthType::AUTH_TYPE_PIN, env.waiter("server1"));
}

TEST_F(DistributedSystemTest, BindTargetConfirmTimeoutServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    BindFunction("server2", "server1", udids[1], udids[0], BindStatus::WAIT_FOR_CONFIRM_TIMEOUT, AuthType::AUTH_TYPE_PIN, env.waiter("server2"));
}

TEST_F(DistributedSystemTest, BindTargetBindTimeoutServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    BindFunction("server1", "server2", udids[0], udids[1], BindStatus::WAIT_FOR_BIND_TIMEOUT, AuthType::AUTH_TYPE_PIN, env.waiter("server1"));
}

TEST_F(DistributedSystemTest, BindTargetBindTimeoutServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    BindFunction("server2", "server1", udids[1], udids[0], BindStatus::WAIT_FOR_BIND_TIMEOUT, AuthType::AUTH_TYPE_PIN, env.waiter("server2"));
}

TEST_F(DistributedSystemTest, BindTargetCancelPinInputServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    BindFunction("server1", "server2", udids[0], udids[1], BindStatus::CANCEL_PIN_INPUT, AuthType::AUTH_TYPE_PIN, env.waiter("server1"));
}

TEST_F(DistributedSystemTest, BindTargetCancelPinInputServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    BindFunction("server2", "server1", udids[1], udids[0], BindStatus::CANCEL_PIN_INPUT, AuthType::AUTH_TYPE_PIN, env.waiter("server2"));
}

TEST_F(DistributedSystemTest, BindTargetCancelPinShowServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    BindFunction("server1", "server2", udids[0], udids[1], BindStatus::CANCEL_PIN_SHOW, AuthType::AUTH_TYPE_PIN, env.waiter("server1"));
}

TEST_F(DistributedSystemTest, BindTargetCancelPinShowServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    BindFunction("server2", "server1", udids[1], udids[0], BindStatus::CANCEL_PIN_SHOW, AuthType::AUTH_TYPE_PIN, env.waiter("server2"));
}

TEST_F(DistributedSystemTest, BindTargetPinInputErrorOnceServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    BindFunction("server1", "server2", udids[0], udids[1], BindStatus::INPUT_ERROR_PIN_THREE_ONCE_THEN_INPUT_SUCCESS, AuthType::AUTH_TYPE_PIN, env.waiter("server1"));
    RunGetTrustedDeviceList("server1", 1);
    RunUnbindDevice("server1", udids[0], env.udid_hashes()[udids[1]]);
}

TEST_F(DistributedSystemTest, BindTargetPinInputErrorOnceServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    BindFunction("server2", "server1", udids[1], udids[0], BindStatus::INPUT_ERROR_PIN_THREE_ONCE_THEN_INPUT_SUCCESS, AuthType::AUTH_TYPE_PIN, env.waiter("server2"));
    RunGetTrustedDeviceList("server2", 1);
    RunUnbindDevice("server2", udids[1], env.udid_hashes()[udids[0]]);
}

TEST_F(DistributedSystemTest, BindTargetPinInputErrorTwiceServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    BindFunction("server1", "server2", udids[0], udids[1], BindStatus::INPUT_ERROR_PIN_THREE_TWICE_THEN_INPUT_SUCCESS, AuthType::AUTH_TYPE_PIN, env.waiter("server1"));
    RunGetTrustedDeviceList("server1", 1);
    RunUnbindDevice("server1", udids[0], env.udid_hashes()[udids[1]]);
}

TEST_F(DistributedSystemTest, BindTargetPinInputErrorTwiceServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    BindFunction("server2", "server1", udids[1], udids[0], BindStatus::INPUT_ERROR_PIN_THREE_TWICE_THEN_INPUT_SUCCESS, AuthType::AUTH_TYPE_PIN, env.waiter("server2"));
    RunGetTrustedDeviceList("server2", 1);
    RunUnbindDevice("server2", udids[1], env.udid_hashes()[udids[0]]);
}

TEST_F(DistributedSystemTest, BindTargetPinInputErrorThreeTimesServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    BindFunction("server1", "server2", udids[0], udids[1], BindStatus::INPUT_ERROR_PIN_THREE_TIMES, AuthType::AUTH_TYPE_PIN, env.waiter("server1"));
}

TEST_F(DistributedSystemTest, BindTargetPinInputErrorThreeTimesServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    BindFunction("server2", "server1", udids[1], udids[0], BindStatus::INPUT_ERROR_PIN_THREE_TIMES, AuthType::AUTH_TYPE_PIN, env.waiter("server2"));
}

TEST_F(DistributedSystemTest, BindTargetAfterKillSoftbusServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    KillSoftbusProcess(udids[0]);
    BindFunction("server1", "server2", udids[0], udids[1], BindStatus::ALLOW_ONCE, AuthType::AUTH_TYPE_PIN, env.waiter("server1"));
    RunGetTrustedDeviceList("server1", 1);
    RunUnbindDevice("server1", udids[0], env.udid_hashes()[udids[1]]);
}

TEST_F(DistributedSystemTest, BindTargetAfterKillSoftbusServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    KillSoftbusProcess(udids[1]);
    BindFunction("server2", "server1", udids[1], udids[0], BindStatus::ALLOW_ONCE, AuthType::AUTH_TYPE_PIN, env.waiter("server2"));
    RunGetTrustedDeviceList("server2", 1);
    RunUnbindDevice("server2", udids[1], env.udid_hashes()[udids[0]]);
}

TEST_F(DistributedSystemTest, BindTargetAfterKillDMServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    KillDMProcess(udids[0]);
    BindFunction("server1", "server2", udids[0], udids[1], BindStatus::ALLOW_ONCE, AuthType::AUTH_TYPE_PIN, env.waiter("server1"));
    RunGetTrustedDeviceList("server1", 1);
    RunUnbindDevice("server1", udids[0], env.udid_hashes()[udids[1]]);
}

TEST_F(DistributedSystemTest, BindTargetAfterKillDMServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    KillDMProcess(udids[1]);
    BindFunction("server2", "server1", udids[1], udids[0], BindStatus::ALLOW_ONCE, AuthType::AUTH_TYPE_PIN, env.waiter("server2"));
    RunGetTrustedDeviceList("server2", 1);
    RunUnbindDevice("server2", udids[1], env.udid_hashes()[udids[0]]);
}

TEST_F(DistributedSystemTest, BindTargetAgainServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    BindFunction("server1", "server2", udids[0], udids[1], BindStatus::ALLOW_ONCE, AuthType::AUTH_TYPE_PIN, env.waiter("server1"));
    RunGetTrustedDeviceList("server1", 1);
    RunUnbindDevice("server1", udids[0], env.udid_hashes()[udids[1]]);

    BindFunction("server1", "server2", udids[0], udids[1], BindStatus::ALLOW_ONCE, AuthType::AUTH_TYPE_PIN, env.waiter("server1"));
    RunGetTrustedDeviceList("server1", 1);
    RunUnbindDevice("server1", udids[0], env.udid_hashes()[udids[1]]);
}

TEST_F(DistributedSystemTest, BindTargetAgainServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    BindFunction("server2", "server1", udids[1], udids[0], BindStatus::ALLOW_ONCE, AuthType::AUTH_TYPE_PIN, env.waiter("server2"));
    RunGetTrustedDeviceList("server2", 1);
    RunUnbindDevice("server2", udids[1], env.udid_hashes()[udids[0]]);

    BindFunction("server2", "server1", udids[1], udids[0], BindStatus::ALLOW_ONCE, AuthType::AUTH_TYPE_PIN, env.waiter("server2"));
    RunGetTrustedDeviceList("server2", 1);
    RunUnbindDevice("server2", udids[1], env.udid_hashes()[udids[0]]);
}

TEST_F(DistributedSystemTest, BindTargetImportAuthCodeNormalServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunImportAuthCode("server1", 223344);
    RunImportAuthCode("server2", 223344);
    BindFunction("server1", "server2", udids[0], udids[1], BindStatus::IMPORT_AUTH_CODE_ALLOW_ONCE_NORMAL, AuthType::AUTH_TYPE_IMPORT_AUTH_CODE, env.waiter("server1"));
    RunGetTrustedDeviceList("server1", 1);
    RunUnbindDevice("server1", udids[0], env.udid_hashes()[udids[1]]);
}

TEST_F(DistributedSystemTest, BindTargetImportAuthCodeNormalServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunImportAuthCode("server1", 223344);
    RunImportAuthCode("server2", 223344);
    BindFunction("server2", "server1", udids[1], udids[0], BindStatus::IMPORT_AUTH_CODE_ALLOW_ONCE_NORMAL, AuthType::AUTH_TYPE_IMPORT_AUTH_CODE, env.waiter("server2"));
    RunGetTrustedDeviceList("server2", 1);
    RunUnbindDevice("server2", udids[1], env.udid_hashes()[udids[0]]);
}

TEST_F(DistributedSystemTest, BindTargetImportAuthCodeUnnormalServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunImportAuthCode("server1", 443322);
    RunImportAuthCode("server2", 223344);
    BindFunction("server1", "server2", udids[0], udids[1], BindStatus::IMPORT_AUTH_CODE_ALLOW_ONCE_UNNORMAL, AuthType::AUTH_TYPE_IMPORT_AUTH_CODE, env.waiter("server1"));
}

TEST_F(DistributedSystemTest, BindTargetImportAuthCodeUnnormalServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunImportAuthCode("server1", 443322);
    RunImportAuthCode("server2", 223344);
    BindFunction("server2", "server1", udids[1], udids[0], BindStatus::IMPORT_AUTH_CODE_ALLOW_ONCE_UNNORMAL, AuthType::AUTH_TYPE_IMPORT_AUTH_CODE, env.waiter("server2"));
}

TEST_F(DistributedSystemTest, BindTargetUltrasonicForwardServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    BindFunction("server1", "server2", udids[0], udids[1], BindStatus::ULTRASONIC_PIN_ALLOW_ONCE_FORWARD, AuthType::AUTH_TYPE_PIN_ULTRASONIC, env.waiter("server1"));
    RunGetTrustedDeviceList("server1", 1);
    RunUnbindDevice("server1", udids[0], env.udid_hashes()[udids[1]]);
}

TEST_F(DistributedSystemTest, BindTargetUltrasonicForwardServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    BindFunction("server2", "server2", udids[1], udids[0], BindStatus::ULTRASONIC_PIN_ALLOW_ONCE_FORWARD, AuthType::AUTH_TYPE_PIN_ULTRASONIC, env.waiter("server2"));
    RunGetTrustedDeviceList("server2", 1);
    RunUnbindDevice("server2", udids[1], env.udid_hashes()[udids[0]]);
}

TEST_F(DistributedSystemTest, BindTargetUltrasonicReverseServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    BindFunction("server1", "server2", udids[0], udids[1], BindStatus::ULTRASONIC_PIN_ALLOW_ONCE_REVERSE, AuthType::AUTH_TYPE_PIN_ULTRASONIC, env.waiter("server1"));
    RunGetTrustedDeviceList("server1", 1);
    RunUnbindDevice("server1", udids[0], env.udid_hashes()[udids[1]]);
}

TEST_F(DistributedSystemTest, BindTargetUltrasonicReverseServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    BindFunction("server2", "server1", udids[1], udids[0], BindStatus::ULTRASONIC_PIN_ALLOW_ONCE_REVERSE, AuthType::AUTH_TYPE_PIN_ULTRASONIC, env.waiter("server2"));
    RunGetTrustedDeviceList("server2", 1);
    RunUnbindDevice("server2", udids[1], env.udid_hashes()[udids[0]]);
}

TEST_F(DistributedSystemTest, GetLocalDeviceInfoServer1)
{
    RunGetLocalDeviceInfo("server1", "com.ohos.dmtest", true);
}

TEST_F(DistributedSystemTest, GetLocalDeviceInfoServer2)
{
    RunGetLocalDeviceInfo("server2", "com.ohos.dmtest", true);
}

TEST_F(DistributedSystemTest, GetLocalDeviceInfoServer1WithEmptyPkgName)
{
    RunGetLocalDeviceInfo("server1", "", false);
}

TEST_F(DistributedSystemTest, GetNetworkIdByUdidLocalServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& trueUdids = env.true_udids();
    const auto& udids = env.udids();
    std::string udid = udids[0];
    BindFunction("server1", "server2", udids[0], udids[1], BindStatus::ALLOW_ONCE, AuthType::AUTH_TYPE_PIN, env.waiter("server1"));
    RunGetNetworkIdByUdid("server1", "com.ohos.dmtest", trueUdids.at(udid), true, env.context()[udids[0]].local_device_info.networkid());
}

TEST_F(DistributedSystemTest, GetNetworkIdByUdidLocalServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& trueUdids = env.true_udids();
    const auto& udids = env.udids();
    std::string udid = udids[1];
    RunGetNetworkIdByUdid("server2", "com.ohos.dmtest", trueUdids.at(udid), true, env.context()[udids[1]].local_device_info.networkid());
}

TEST_F(DistributedSystemTest, GetNetworkIdByUdidRemoteServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& trueUdids = env.true_udids();
    const auto& udids = env.udids();
    std::string udid = udids[1];
    RunGetNetworkIdByUdid("server1", "com.ohos.dmtest", trueUdids.at(udid), true, env.context()[udids[1]].local_device_info.networkid());
}

TEST_F(DistributedSystemTest, GetNetworkIdByUdidRemoteServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& trueUdids = env.true_udids();
    const auto& udids = env.udids();
    std::string udid = udids[0];
    RunGetNetworkIdByUdid("server2", "com.ohos.dmtest", trueUdids.at(udid), true, env.context()[udids[0]].local_device_info.networkid());
}

TEST_F(DistributedSystemTest, GetNetworkIdByUdidServer1WithWrongUdid)
{
    RunGetNetworkIdByUdid("server1", "com.ohos.dmtest", "test_udid", false, "");
}

TEST_F(DistributedSystemTest, GetDeviceScreenStatusLocalServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetDeviceScreenStatus("server1", "com.ohos.dmtest", env.context()[udids[0]].local_device_info.networkid(), true);
}

TEST_F(DistributedSystemTest, GetDeviceScreenStatusLocalServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetDeviceScreenStatus("server2", "com.ohos.dmtest", env.context()[udids[1]].local_device_info.networkid(), true);
}

TEST_F(DistributedSystemTest, GetDeviceScreenStatusRemoteServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetDeviceScreenStatus("server1", "com.ohos.dmtest", env.context()[udids[1]].local_device_info.networkid(), true);
}

TEST_F(DistributedSystemTest, GetDeviceScreenStatusRemoteServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetDeviceScreenStatus("server2", "com.ohos.dmtest", env.context()[udids[0]].local_device_info.networkid(), true);
}

TEST_F(DistributedSystemTest, GetDeviceScreenStatusRemoteServer1WithWrongNetworkId)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetDeviceScreenStatus("server1", "com.ohos.dmtest", "test_network_id", false);
}

TEST_F(DistributedSystemTest, GetDeviceSecurityLevelServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetDeviceSecurityLevel("server1", "com.ohos.dmtest", env.context()[udids[0]].local_device_info.networkid(), true);
}

TEST_F(DistributedSystemTest, GetDeviceSecurityLevelServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetDeviceSecurityLevel("server2", "com.ohos.dmtest", env.context()[udids[1]].local_device_info.networkid(), true);
}

TEST_F(DistributedSystemTest, GetDeviceSecurityLevelServer1WithWrongNetworkId)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetDeviceSecurityLevel("server1", "com.ohos.dmtest", "test_network_id", false);
}

TEST_F(DistributedSystemTest, GetDeviceIconInfoServer1)
{
    // 闭源 开发板调不通
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    DmDeviceIconInfoFilterOptionsProto filter;
    filter.set_productid("dmtest");
    filter.set_imagetype("dmtest");
    filter.set_specname("dmtest");
    RunGetDeviceIconInfo("server1", "com.ohos.dmtest", filter, env.waiter("server1"), true);
}

TEST_F(DistributedSystemTest, GetDeviceIconInfoServer2)
{
    // 闭源 开发板调不通
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    DmDeviceIconInfoFilterOptionsProto filter;
    filter.set_productid("dmtest");
    filter.set_imagetype("dmtest");
    filter.set_specname("dmtest");
    RunGetDeviceIconInfo("server2", "com.ohos.dmtest", filter, env.waiter("server2"), true);
}

TEST_F(DistributedSystemTest, GetDeviceIconInfoServer1WithWrongFilter)
{
    // 闭源 开发板调不通
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    DmDeviceIconInfoFilterOptionsProto filter;
    RunGetDeviceIconInfo("server1", "com.ohos.dmtest", filter, env.waiter("server1"), false);
}

TEST_F(DistributedSystemTest, GetLocalDisplayDeviceNameServer1)
{
    auto& env = GlobalEnvironment::instance();
    RunGetLocalDisplayDeviceName("server1", "com.ohos.dmtest", 50, true, env.context()[env.udids()[0]].local_device_info.devicename());
}

TEST_F(DistributedSystemTest, GetLocalDisplayDeviceNameServer2)
{
    auto& env = GlobalEnvironment::instance();
    RunGetLocalDisplayDeviceName("server2", "com.ohos.dmtest", 50, true, env.context()[env.udids()[1]].local_device_info.devicename());
}

TEST_F(DistributedSystemTest, GetLocalDisplayDeviceNameServer1WithWrongMaxNameLength)
{
    RunGetLocalDisplayDeviceName("server1", "com.ohos.dmtest", -1, false, "");
}

// TEST_F(DistributedSystemTest, GetDeviceNetworkIdList)
// {
//     // 闭源 开发板调不通 不上账号报错
//     NetworkIdQueryFilter filter;
//     RunGetDeviceNetworkIdList("server1", "com.ohos.dmtest", filter);
//     RunGetDeviceNetworkIdList("server2", "com.ohos.dmtest", filter);
// }

TEST_F(DistributedSystemTest, GetDeviceInfoLocalServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetDeviceInfo("server1", "com.ohos.dmtest", env.context()[udids[0]].local_device_info.networkid(), true, env.context()[udids[0]].local_device_info);
}

TEST_F(DistributedSystemTest, GetDeviceInfoLocalServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetDeviceInfo("server2", "com.ohos.dmtest", env.context()[udids[1]].local_device_info.networkid(), true, env.context()[udids[1]].local_device_info);
}

TEST_F(DistributedSystemTest, GetDeviceInfoRemoteServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetDeviceInfo("server1", "com.ohos.dmtest", env.context()[udids[1]].local_device_info.networkid(), true, env.context()[udids[1]].local_device_info);
}

TEST_F(DistributedSystemTest, GetDeviceInfoRemoteServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetDeviceInfo("server2", "com.ohos.dmtest", env.context()[udids[0]].local_device_info.networkid(), true, env.context()[udids[0]].local_device_info);
}

TEST_F(DistributedSystemTest, GetDeviceInfoLocalServer1WithWrongNetworkId)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetDeviceInfo("server1", "com.ohos.dmtest", "wrong_network_id", false, {});
}

TEST_F(DistributedSystemTest, GetDeviceTypeLocalServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetDeviceType("server1", "com.ohos.dmtest", env.context()[udids[0]].local_device_info.networkid(), true, env.context()[udids[0]].local_device_info.devicetypeid());
}

TEST_F(DistributedSystemTest, GetDeviceTypeLocalServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetDeviceType("server2", "com.ohos.dmtest", env.context()[udids[1]].local_device_info.networkid(), true, env.context()[udids[1]].local_device_info.devicetypeid());
}

TEST_F(DistributedSystemTest, GetDeviceNameLocalServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetDeviceName("server1", "com.ohos.dmtest", env.context()[udids[0]].local_device_info.networkid(), true, env.context()[udids[0]].local_device_info.devicename());
}

TEST_F(DistributedSystemTest, GetDeviceNameLocalServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetDeviceName("server2", "com.ohos.dmtest", env.context()[udids[1]].local_device_info.networkid(), true, env.context()[udids[1]].local_device_info.devicename());
}

TEST_F(DistributedSystemTest, GetDeviceTypeRemoteServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetDeviceType("server1", "com.ohos.dmtest", env.context()[udids[1]].local_device_info.networkid(), true, env.context()[udids[1]].local_device_info.devicetypeid());
}

TEST_F(DistributedSystemTest, GetDeviceTypeRemoteServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetDeviceType("server2", "com.ohos.dmtest", env.context()[udids[0]].local_device_info.networkid(), true, env.context()[udids[0]].local_device_info.devicetypeid());
}

TEST_F(DistributedSystemTest, GetDeviceNameRemoteServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetDeviceName("server1", "com.ohos.dmtest", env.context()[udids[1]].local_device_info.networkid(), true, env.context()[udids[1]].local_device_info.devicename());
}

TEST_F(DistributedSystemTest, GetDeviceNameRemoteServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetDeviceName("server2", "com.ohos.dmtest", env.context()[udids[0]].local_device_info.networkid(), true, env.context()[udids[0]].local_device_info.devicename());
}

TEST_F(DistributedSystemTest, GetDeviceNameRemoteServer1WithWrongNetworkId)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetDeviceName("server1", "com.ohos.dmtest", "wrong_networkId", false, "");
}

TEST_F(DistributedSystemTest, GetDeviceTypeRemoteServer1WithWrongNetworkId)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetDeviceType("server1", "com.ohos.dmtest", "wrong_networkId", false, -1);
}

TEST_F(DistributedSystemTest, GetEncryptedUuidByNetworkIdLocalServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetEncryptedUuidByNetworkId("server1", "com.ohos.dmtest", env.context()[udids[0]].local_device_info.networkid(), true);
}

TEST_F(DistributedSystemTest, GetEncryptedUuidByNetworkIdLocalServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetEncryptedUuidByNetworkId("server2", "com.ohos.dmtest", env.context()[udids[1]].local_device_info.networkid(), true);
}

TEST_F(DistributedSystemTest, GetEncryptedUuidByNetworkIdRemoteServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetEncryptedUuidByNetworkId("server1", "com.ohos.dmtest", env.context()[udids[1]].local_device_info.networkid(), true);
}

TEST_F(DistributedSystemTest, GetEncryptedUuidByNetworkIdRemoteServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetEncryptedUuidByNetworkId("server2", "com.ohos.dmtest", env.context()[udids[0]].local_device_info.networkid(), true);
}

TEST_F(DistributedSystemTest, GetEncryptedUuidByNetworkIdRemoteServer1WithWrongNetworkId)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetEncryptedUuidByNetworkId("server1", "com.ohos.dmtest", "wrong_networkId", false);
}

TEST_F(DistributedSystemTest, GetNetworkTypeByNetworkIdLocalServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetNetworkTypeByNetworkId("server1", "com.ohos.dmtest", env.context()[udids[0]].local_device_info.networkid(), true, env.context()[udids[0]].local_device_info.networktype());
}

TEST_F(DistributedSystemTest, GetNetworkTypeByNetworkIdLocalServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetNetworkTypeByNetworkId("server2", "com.ohos.dmtest", env.context()[udids[1]].local_device_info.networkid(), true, env.context()[udids[1]].local_device_info.networktype());
}

TEST_F(DistributedSystemTest, GetNetworkTypeByNetworkIdRemoteServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetNetworkTypeByNetworkId("server1", "com.ohos.dmtest", env.context()[udids[1]].local_device_info.networkid(), true, env.context()[udids[1]].local_device_info.networktype());
}

TEST_F(DistributedSystemTest, GetNetworkTypeByNetworkIdRemoteServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetNetworkTypeByNetworkId("server2", "com.ohos.dmtest", env.context()[udids[0]].local_device_info.networkid(), true, env.context()[udids[0]].local_device_info.networktype());
}

TEST_F(DistributedSystemTest, GetNetworkTypeByNetworkIdRemoteServer1WithWrongNetworkId)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetNetworkTypeByNetworkId("server1", "com.ohos.dmtest", "wrong_networkId", false, -1);
}

TEST_F(DistributedSystemTest, GetUdidByNetworkIdLocalServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetUdidByNetworkId("server1", "com.ohos.dmtest", env.context()[udids[0]].local_device_info.networkid(), true, env.true_udids()[udids[0]]);
}

TEST_F(DistributedSystemTest, GetUdidByNetworkIdLocalServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetUdidByNetworkId("server2", "com.ohos.dmtest", env.context()[udids[1]].local_device_info.networkid(), true, env.true_udids()[udids[1]]);
}

TEST_F(DistributedSystemTest, GetUdidByNetworkIdRemoteServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetUdidByNetworkId("server1", "com.ohos.dmtest", env.context()[udids[1]].local_device_info.networkid(), true, env.true_udids()[udids[1]]);
}

TEST_F(DistributedSystemTest, GetUdidByNetworkIdRemoteServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetUdidByNetworkId("server2", "com.ohos.dmtest", env.context()[udids[0]].local_device_info.networkid(), true, env.true_udids()[udids[0]]);
}

TEST_F(DistributedSystemTest, GetUdidByNetworkIdRemoteServer1WithWrongNetworkId)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetUdidByNetworkId("server1", "com.ohos.dmtest", "wrong_networkId", false, "");
}

TEST_F(DistributedSystemTest, GetUuidByNetworkIdLocalServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetUuidByNetworkId("server1", "com.ohos.dmtest", env.context()[udids[0]].local_device_info.networkid(), true);
}

TEST_F(DistributedSystemTest, GetUuidByNetworkIdLocalServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetUuidByNetworkId("server2", "com.ohos.dmtest", env.context()[udids[1]].local_device_info.networkid(), true);
}

TEST_F(DistributedSystemTest, GetUuidByNetworkIdRemoteServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetUuidByNetworkId("server1", "com.ohos.dmtest", env.context()[udids[1]].local_device_info.networkid(), true);
}

TEST_F(DistributedSystemTest, GetUuidByNetworkIdRemoteServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetUuidByNetworkId("server2", "com.ohos.dmtest", env.context()[udids[0]].local_device_info.networkid(), true);
}

TEST_F(DistributedSystemTest, GetUuidByNetworkIdRemoteServer1WithWrongNetworkID)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetUuidByNetworkId("server1", "com.ohos.dmtest", "wrong_networkId", false);
}

TEST_F(DistributedSystemTest, GetAllTrustedDeviceListServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetAllTrustedDeviceList("server1", "com.ohos.dmtest", "", true);
}

TEST_F(DistributedSystemTest, GetAllTrustedDeviceListServer1WithEmptyPkgName)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetAllTrustedDeviceList("server1", "", "", false);
}

TEST_F(DistributedSystemTest, GetAllTrustedDeviceListServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetTrustedDeviceList("server2", 1);
    RunGetAllTrustedDeviceList("server2", "com.ohos.dmtest", "", true);
    RunUnbindDevice("server2", udids[1], env.udid_hashes()[udids[0]]);
}

TEST_F(DistributedSystemTest, CheckSrcAccessControlServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    GetCurrentUserIdAndAccountIdAndTokenId("server1", "cast_engine_service");
    GetCurrentUserIdAndAccountIdAndTokenId("server2", "cast_engine_service");

    DmAccessCallerParam caller;
    DmAccessCalleeParam callee;

    caller.set_accountid(env.context()[udids[0]].accountId);
    caller.set_userid(env.context()[udids[0]].userId);
    caller.set_tokenid(env.context()[udids[0]].tokenId);
    caller.set_pkgname("com.ohos.dmtest");
    caller.set_networkid(env.context()[udids[0]].local_device_info.networkid());

    callee.set_accountid(env.context()[udids[1]].accountId);
    callee.set_userid(env.context()[udids[1]].userId);
    callee.set_tokenid(env.context()[udids[1]].tokenId);
    callee.set_pkgname("com.ohos.dmtest");
    callee.set_networkid(env.context()[udids[1]].local_device_info.networkid());

    BindFunction("server1", "server2", udids[0], udids[1], BindStatus::STOP_AUTHENTICATE_DEVICE, AuthType::AUTH_TYPE_PIN, env.waiter("server1"));

    RunCheckSrcAccessControl("server1", caller, callee, true);
}

TEST_F(DistributedSystemTest, CheckSrcAccessControlServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    DmAccessCallerParam caller;
    DmAccessCalleeParam callee;

    caller.set_accountid(env.context()[udids[0]].accountId);
    caller.set_userid(env.context()[udids[0]].userId);
    caller.set_tokenid(env.context()[udids[0]].tokenId);
    caller.set_pkgname("com.ohos.dmtest");
    caller.set_networkid(env.context()[udids[0]].local_device_info.networkid());

    callee.set_accountid(env.context()[udids[1]].accountId);
    callee.set_userid(env.context()[udids[1]].userId);
    callee.set_tokenid(env.context()[udids[1]].tokenId);
    callee.set_pkgname("com.ohos.dmtest");
    callee.set_networkid(env.context()[udids[1]].local_device_info.networkid());

    RunCheckSrcAccessControl("server2", caller, callee, true);
}

TEST_F(DistributedSystemTest, CheckSrcAccessControlServer1WithWrongUserId)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    DmAccessCallerParam caller;
    DmAccessCalleeParam callee;

    caller.set_accountid(env.context()[udids[0]].accountId);
    caller.set_userid(66666);
    caller.set_tokenid(env.context()[udids[0]].tokenId);
    caller.set_pkgname("com.ohos.dmtest");
    caller.set_networkid(env.context()[udids[0]].local_device_info.networkid());

    callee.set_accountid(env.context()[udids[1]].accountId);
    callee.set_userid(66666);
    callee.set_tokenid(env.context()[udids[1]].tokenId);
    callee.set_pkgname("com.ohos.dmtest");
    callee.set_networkid(env.context()[udids[1]].local_device_info.networkid());

    RunCheckSrcAccessControl("server1", caller, callee, false);
}

TEST_F(DistributedSystemTest, CheckSrcAccessControlServer1WithWrongTokenId)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    DmAccessCallerParam caller;
    DmAccessCalleeParam callee;

    caller.set_accountid(env.context()[udids[0]].accountId);
    caller.set_userid(env.context()[udids[0]].userId);
    caller.set_tokenid(66666);
    caller.set_pkgname("com.ohos.dmtest");
    caller.set_networkid(env.context()[udids[0]].local_device_info.networkid());

    callee.set_accountid(env.context()[udids[1]].accountId);
    callee.set_userid(env.context()[udids[1]].userId);
    callee.set_tokenid(66666);
    callee.set_pkgname("com.ohos.dmtest");
    callee.set_networkid(env.context()[udids[1]].local_device_info.networkid());

    RunCheckSrcAccessControl("server1", caller, callee, false);
}

TEST_F(DistributedSystemTest, CheckSinkAccessControlServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    DmAccessCallerParam caller;
    DmAccessCalleeParam callee;

    caller.set_accountid(env.context()[udids[0]].accountId);
    caller.set_userid(env.context()[udids[0]].userId);
    caller.set_tokenid(env.context()[udids[0]].tokenId);
    caller.set_pkgname("com.ohos.dmtest");
    caller.set_networkid(env.context()[udids[0]].local_device_info.networkid());

    callee.set_accountid(env.context()[udids[1]].accountId);
    callee.set_userid(env.context()[udids[1]].userId);
    callee.set_tokenid(env.context()[udids[1]].tokenId);
    callee.set_pkgname("com.ohos.dmtest");
    callee.set_networkid(env.context()[udids[1]].local_device_info.networkid());

    RunCheckSinkAccessControl("server1", caller, callee, true);
}

TEST_F(DistributedSystemTest, CheckSinkAccessControlServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    DmAccessCallerParam caller;
    DmAccessCalleeParam callee;

    caller.set_accountid(env.context()[udids[0]].accountId);
    caller.set_userid(env.context()[udids[0]].userId);
    caller.set_tokenid(env.context()[udids[0]].tokenId);
    caller.set_pkgname("com.ohos.dmtest");
    caller.set_networkid(env.context()[udids[0]].local_device_info.networkid());

    callee.set_accountid(env.context()[udids[1]].accountId);
    callee.set_userid(env.context()[udids[1]].userId);
    callee.set_tokenid(env.context()[udids[1]].tokenId);
    callee.set_pkgname("com.ohos.dmtest");
    callee.set_networkid(env.context()[udids[1]].local_device_info.networkid());

    RunCheckSinkAccessControl("server2", caller, callee, true);
}

TEST_F(DistributedSystemTest, CheckSinkAccessControlServer1WithWrongUserId)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    DmAccessCallerParam caller;
    DmAccessCalleeParam callee;

    caller.set_accountid(env.context()[udids[0]].accountId);
    caller.set_userid(66666);
    caller.set_tokenid(env.context()[udids[0]].tokenId);
    caller.set_pkgname("com.ohos.dmtest");
    caller.set_networkid(env.context()[udids[0]].local_device_info.networkid());

    callee.set_accountid(env.context()[udids[1]].accountId);
    callee.set_userid(66666);
    callee.set_tokenid(env.context()[udids[1]].tokenId);
    callee.set_pkgname("com.ohos.dmtest");
    callee.set_networkid(env.context()[udids[1]].local_device_info.networkid());

    RunCheckSinkAccessControl("server1", caller, callee, false);
}

TEST_F(DistributedSystemTest, CheckSinkAccessControlServer1WithWrongTokenId)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    DmAccessCallerParam caller;
    DmAccessCalleeParam callee;

    caller.set_accountid(env.context()[udids[0]].accountId);
    caller.set_userid(env.context()[udids[0]].userId);
    caller.set_tokenid(66666);
    caller.set_pkgname("com.ohos.dmtest");
    caller.set_networkid(env.context()[udids[0]].local_device_info.networkid());

    callee.set_accountid(env.context()[udids[1]].accountId);
    callee.set_userid(env.context()[udids[1]].userId);
    callee.set_tokenid(66666);
    callee.set_pkgname("com.ohos.dmtest");
    callee.set_networkid(env.context()[udids[1]].local_device_info.networkid());

    RunCheckSinkAccessControl("server1", caller, callee, false);
}

TEST_F(DistributedSystemTest, CheckSrcIsSameAccountServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    DmAccessCallerParam caller;
    DmAccessCalleeParam callee;

    caller.set_accountid(env.context()[udids[0]].accountId);
    caller.set_userid(env.context()[udids[0]].userId);
    caller.set_tokenid(env.context()[udids[0]].tokenId);
    caller.set_pkgname("com.ohos.dmtest");
    caller.set_networkid(env.context()[udids[0]].local_device_info.networkid());

    callee.set_accountid(env.context()[udids[1]].accountId);
    callee.set_userid(env.context()[udids[1]].userId);
    callee.set_tokenid(env.context()[udids[1]].tokenId);
    callee.set_pkgname("com.ohos.dmtest");
    callee.set_networkid(env.context()[udids[1]].local_device_info.networkid());

    RunCheckSrcIsSameAccount("server1", caller, callee, false);
}

TEST_F(DistributedSystemTest, CheckSrcIsSameAccountServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    DmAccessCallerParam caller;
    DmAccessCalleeParam callee;

    caller.set_accountid(env.context()[udids[0]].accountId);
    caller.set_userid(env.context()[udids[0]].userId);
    caller.set_tokenid(env.context()[udids[0]].tokenId);
    caller.set_pkgname("com.ohos.dmtest");
    caller.set_networkid(env.context()[udids[0]].local_device_info.networkid());

    callee.set_accountid(env.context()[udids[1]].accountId);
    callee.set_userid(env.context()[udids[1]].userId);
    callee.set_tokenid(env.context()[udids[1]].tokenId);
    callee.set_pkgname("com.ohos.dmtest");
    callee.set_networkid(env.context()[udids[1]].local_device_info.networkid());

    RunCheckSrcIsSameAccount("server2", caller, callee, false);
}

// TEST_F(DistributedSystemTest, CheckSrcIsSameAccountServer1WithWrongUserId)
// {
//     auto& env = GlobalEnvironment::instance();
//     const auto& udids = env.udids();

//     DmAccessCallerParam caller;
//     DmAccessCalleeParam callee;

//     caller.set_accountid(env.context()[udids[0]].accountId);
//     caller.set_userid(66666);
//     caller.set_tokenid(env.context()[udids[0]].tokenId);
//     caller.set_pkgname("com.ohos.dmtest");
//     caller.set_networkid(env.context()[udids[0]].local_device_info.networkid());

//     callee.set_accountid(env.context()[udids[1]].accountId);
//     callee.set_userid(66666);
//     callee.set_tokenid(env.context()[udids[1]].tokenId);
//     callee.set_pkgname("com.ohos.dmtest");
//     callee.set_networkid(env.context()[udids[1]].local_device_info.networkid());

//     RunCheckSrcIsSameAccount("server1", caller, callee, false);
// }

TEST_F(DistributedSystemTest, CheckSrcIsSameAccountServer1WithWrongAccountId)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    DmAccessCallerParam caller;
    DmAccessCalleeParam callee;

    caller.set_accountid("wrong_account_id");
    caller.set_userid(env.context()[udids[0]].userId);
    caller.set_tokenid(env.context()[udids[0]].tokenId);
    caller.set_pkgname("com.ohos.dmtest");
    caller.set_networkid(env.context()[udids[0]].local_device_info.networkid());

    callee.set_accountid("wrong_account_id");
    callee.set_userid(env.context()[udids[1]].userId);
    callee.set_tokenid(env.context()[udids[1]].tokenId);
    callee.set_pkgname("com.ohos.dmtest");
    callee.set_networkid(env.context()[udids[1]].local_device_info.networkid());

    RunCheckSrcIsSameAccount("server1", caller, callee, false);
}

TEST_F(DistributedSystemTest, CheckSrcIsSameAccountServer1WithWrongTokenId)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    DmAccessCallerParam caller;
    DmAccessCalleeParam callee;

    caller.set_accountid(env.context()[udids[0]].accountId);
    caller.set_userid(env.context()[udids[0]].userId);
    caller.set_tokenid(66666);
    caller.set_pkgname("com.ohos.dmtest");
    caller.set_networkid(env.context()[udids[0]].local_device_info.networkid());

    callee.set_accountid(env.context()[udids[1]].accountId);
    callee.set_userid(env.context()[udids[1]].userId);
    callee.set_tokenid(66666);
    callee.set_pkgname("com.ohos.dmtest");
    callee.set_networkid(env.context()[udids[1]].local_device_info.networkid());

    RunCheckSrcIsSameAccount("server1", caller, callee, false);
}

TEST_F(DistributedSystemTest, CheckSinkIsSameAccountServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    DmAccessCallerParam caller;
    DmAccessCalleeParam callee;

    caller.set_accountid(env.context()[udids[0]].accountId);
    caller.set_userid(env.context()[udids[0]].userId);
    caller.set_tokenid(env.context()[udids[0]].tokenId);
    caller.set_pkgname("com.ohos.dmtest");
    caller.set_networkid(env.context()[udids[0]].local_device_info.networkid());

    callee.set_accountid(env.context()[udids[1]].accountId);
    callee.set_userid(env.context()[udids[1]].userId);
    callee.set_tokenid(env.context()[udids[1]].tokenId);
    callee.set_pkgname("com.ohos.dmtest");
    callee.set_networkid(env.context()[udids[1]].local_device_info.networkid());

    RunCheckSinkIsSameAccount("server1", caller, callee, false);
}

TEST_F(DistributedSystemTest, CheckSinkIsSameAccountServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    DmAccessCallerParam caller;
    DmAccessCalleeParam callee;

    caller.set_accountid(env.context()[udids[0]].accountId);
    caller.set_userid(env.context()[udids[0]].userId);
    caller.set_tokenid(env.context()[udids[0]].tokenId);
    caller.set_pkgname("com.ohos.dmtest");
    caller.set_networkid(env.context()[udids[0]].local_device_info.networkid());

    callee.set_accountid(env.context()[udids[1]].accountId);
    callee.set_userid(env.context()[udids[1]].userId);
    callee.set_tokenid(env.context()[udids[1]].tokenId);
    callee.set_pkgname("com.ohos.dmtest");
    callee.set_networkid(env.context()[udids[1]].local_device_info.networkid());

    RunCheckSinkIsSameAccount("server2", caller, callee, false);
}

TEST_F(DistributedSystemTest, CheckSinkIsSameAccountServer1WithWrongUserId)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    DmAccessCallerParam caller;
    DmAccessCalleeParam callee;

    caller.set_accountid(env.context()[udids[0]].accountId);
    caller.set_userid(66666);
    caller.set_tokenid(env.context()[udids[0]].tokenId);
    caller.set_pkgname("com.ohos.dmtest");
    caller.set_networkid(env.context()[udids[0]].local_device_info.networkid());

    callee.set_accountid(env.context()[udids[1]].accountId);
    callee.set_userid(66666);
    callee.set_tokenid(env.context()[udids[1]].tokenId);
    callee.set_pkgname("com.ohos.dmtest");
    callee.set_networkid(env.context()[udids[1]].local_device_info.networkid());

    RunCheckSinkIsSameAccount("server1", caller, callee, false);
}

// TEST_F(DistributedSystemTest, CheckSinkIsSameAccountServer1WithWrongAccountId)
// {
//     auto& env = GlobalEnvironment::instance();
//     const auto& udids = env.udids();

//     DmAccessCallerParam caller;
//     DmAccessCalleeParam callee;

//     caller.set_accountid("wrong_account_id");
//     caller.set_userid(env.context()[udids[0]].userId);
//     caller.set_tokenid(env.context()[udids[0]].tokenId);
//     caller.set_pkgname("com.ohos.dmtest");
//     caller.set_networkid(env.context()[udids[0]].local_device_info.networkid());

//     callee.set_accountid("wrong_account_id");
//     callee.set_userid(env.context()[udids[1]].userId);
//     callee.set_tokenid(env.context()[udids[1]].tokenId);
//     callee.set_pkgname("com.ohos.dmtest");
//     callee.set_networkid(env.context()[udids[1]].local_device_info.networkid());

//     RunCheckSinkIsSameAccount("server1", caller, callee, false);
// }

TEST_F(DistributedSystemTest, CheckSinkIsSameAccountServer1WithWrongTokenId)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    DmAccessCallerParam caller;
    DmAccessCalleeParam callee;

    caller.set_accountid(env.context()[udids[0]].accountId);
    caller.set_userid(env.context()[udids[0]].userId);
    caller.set_tokenid(66666);
    caller.set_pkgname("com.ohos.dmtest");
    caller.set_networkid(env.context()[udids[0]].local_device_info.networkid());

    callee.set_accountid(env.context()[udids[1]].accountId);
    callee.set_userid(env.context()[udids[1]].userId);
    callee.set_tokenid(66666);
    callee.set_pkgname("com.ohos.dmtest");
    callee.set_networkid(env.context()[udids[1]].local_device_info.networkid());

    RunCheckSinkIsSameAccount("server1", caller, callee, false);
}

TEST_F(DistributedSystemTest, CheckAccessControlServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    DmAccessCallerParam caller;
    DmAccessCalleeParam callee;

    caller.set_accountid(env.context()[udids[0]].accountId);
    caller.set_userid(env.context()[udids[0]].userId);
    caller.set_tokenid(env.context()[udids[0]].tokenId);
    caller.set_pkgname("com.ohos.dmtest");
    caller.set_networkid(env.context()[udids[0]].local_device_info.networkid());

    callee.set_accountid(env.context()[udids[1]].accountId);
    callee.set_userid(env.context()[udids[1]].userId);
    callee.set_tokenid(env.context()[udids[1]].tokenId);
    callee.set_pkgname("com.ohos.dmtest");
    callee.set_networkid(env.context()[udids[1]].local_device_info.networkid());

    RunCheckAccessControl("server1", caller, callee, true);
}

TEST_F(DistributedSystemTest, CheckAccessControlServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    DmAccessCallerParam caller;
    DmAccessCalleeParam callee;

    caller.set_accountid(env.context()[udids[0]].accountId);
    caller.set_userid(env.context()[udids[0]].userId);
    caller.set_tokenid(env.context()[udids[0]].tokenId);
    caller.set_pkgname("com.ohos.dmtest");
    caller.set_networkid(env.context()[udids[0]].local_device_info.networkid());

    callee.set_accountid(env.context()[udids[1]].accountId);
    callee.set_userid(env.context()[udids[1]].userId);
    callee.set_tokenid(env.context()[udids[1]].tokenId);
    callee.set_pkgname("com.ohos.dmtest");
    callee.set_networkid(env.context()[udids[1]].local_device_info.networkid());

    RunCheckAccessControl("server2", caller, callee, true);
}

TEST_F(DistributedSystemTest, CheckAccessControlServer1WithWrongUserId)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    DmAccessCallerParam caller;
    DmAccessCalleeParam callee;

    caller.set_accountid(env.context()[udids[0]].accountId);
    caller.set_userid(66666);
    caller.set_tokenid(env.context()[udids[0]].tokenId);
    caller.set_pkgname("com.ohos.dmtest");
    caller.set_networkid(env.context()[udids[0]].local_device_info.networkid());

    callee.set_accountid(env.context()[udids[1]].accountId);
    callee.set_userid(66666);
    callee.set_tokenid(env.context()[udids[1]].tokenId);
    callee.set_pkgname("com.ohos.dmtest");
    callee.set_networkid(env.context()[udids[1]].local_device_info.networkid());

    RunCheckAccessControl("server1", caller, callee, false);
}

TEST_F(DistributedSystemTest, CheckAccessControlServer1WithWrongTokenId)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    DmAccessCallerParam caller;
    DmAccessCalleeParam callee;

    caller.set_accountid(env.context()[udids[0]].accountId);
    caller.set_userid(env.context()[udids[0]].userId);
    caller.set_tokenid(66666);
    caller.set_pkgname("com.ohos.dmtest");
    caller.set_networkid(env.context()[udids[0]].local_device_info.networkid());

    callee.set_accountid(env.context()[udids[1]].accountId);
    callee.set_userid(env.context()[udids[1]].userId);
    callee.set_tokenid(66666);
    callee.set_pkgname("com.ohos.dmtest");
    callee.set_networkid(env.context()[udids[1]].local_device_info.networkid());

    RunCheckAccessControl("server1", caller, callee, false);
}

TEST_F(DistributedSystemTest, IsSameAccountServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunIsSameAccount("server1", env.context()[udids[0]].local_device_info.networkid(), false);
}

TEST_F(DistributedSystemTest, IsSameAccountServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunIsSameAccount("server2", env.context()[udids[1]].local_device_info.networkid(), false);
}

TEST_F(DistributedSystemTest, IsSameAccountServer1WithWrongNetworkId)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunIsSameAccount("server1", "wrong_network_id", false);
}

TEST_F(DistributedSystemTest, CheckIsSameAccountServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    DmAccessCallerParam caller;
    DmAccessCalleeParam callee;

    caller.set_accountid(env.context()[udids[0]].accountId);
    caller.set_userid(env.context()[udids[0]].userId);
    caller.set_tokenid(env.context()[udids[0]].tokenId);
    caller.set_pkgname("com.ohos.dmtest");
    caller.set_networkid(env.context()[udids[0]].local_device_info.networkid());

    callee.set_accountid(env.context()[udids[1]].accountId);
    callee.set_userid(env.context()[udids[1]].userId);
    callee.set_tokenid(env.context()[udids[1]].tokenId);
    callee.set_pkgname("com.ohos.dmtest");
    callee.set_networkid(env.context()[udids[1]].local_device_info.networkid());

    RunCheckIsSameAccount("server1", caller, callee, false);
}

TEST_F(DistributedSystemTest, CheckIsSameAccountServer1WithWrongUserId)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    DmAccessCallerParam caller;
    DmAccessCalleeParam callee;

    caller.set_accountid(env.context()[udids[0]].accountId);
    caller.set_userid(66666);
    caller.set_tokenid(env.context()[udids[0]].tokenId);
    caller.set_pkgname("com.ohos.dmtest");
    caller.set_networkid(env.context()[udids[0]].local_device_info.networkid());

    callee.set_accountid(env.context()[udids[1]].accountId);
    callee.set_userid(66666);
    callee.set_tokenid(env.context()[udids[1]].tokenId);
    callee.set_pkgname("com.ohos.dmtest");
    callee.set_networkid(env.context()[udids[1]].local_device_info.networkid());

    RunCheckIsSameAccount("server1", caller, callee, false);
}

// TEST_F(DistributedSystemTest, CheckIsSameAccountServer1WithWrongAccountId)
// {
//     auto& env = GlobalEnvironment::instance();
//     const auto& udids = env.udids();

//     DmAccessCallerParam caller;
//     DmAccessCalleeParam callee;

//     caller.set_accountid("wrong_account_id");
//     caller.set_userid(env.context()[udids[0]].userId);
//     caller.set_tokenid(env.context()[udids[0]].tokenId);
//     caller.set_pkgname("com.ohos.dmtest");
//     caller.set_networkid(env.context()[udids[0]].local_device_info.networkid());

//     callee.set_accountid("wrong_account_id");
//     callee.set_userid(env.context()[udids[1]].userId);
//     callee.set_tokenid(env.context()[udids[1]].tokenId);
//     callee.set_pkgname("com.ohos.dmtest");
//     callee.set_networkid(env.context()[udids[1]].local_device_info.networkid());

//     RunCheckIsSameAccount("server1", caller, callee, false);
// }

TEST_F(DistributedSystemTest, CheckIsSameAccountServer1WithWrongTokenId)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    DmAccessCallerParam caller;
    DmAccessCalleeParam callee;

    caller.set_accountid(env.context()[udids[0]].accountId);
    caller.set_userid(env.context()[udids[0]].userId);
    caller.set_tokenid(66666);
    caller.set_pkgname("com.ohos.dmtest");
    caller.set_networkid(env.context()[udids[0]].local_device_info.networkid());

    callee.set_accountid(env.context()[udids[1]].accountId);
    callee.set_userid(env.context()[udids[1]].userId);
    callee.set_tokenid(66666);
    callee.set_pkgname("com.ohos.dmtest");
    callee.set_networkid(env.context()[udids[1]].local_device_info.networkid());

    RunCheckIsSameAccount("server1", caller, callee, false);
}

TEST_F(DistributedSystemTest, CheckIsSameAccountServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    DmAccessCallerParam caller;
    DmAccessCalleeParam callee;

    caller.set_accountid(env.context()[udids[0]].accountId);
    caller.set_userid(env.context()[udids[0]].userId);
    caller.set_tokenid(env.context()[udids[0]].tokenId);
    caller.set_pkgname("com.ohos.dmtest");
    caller.set_networkid(env.context()[udids[0]].local_device_info.networkid());

    callee.set_accountid(env.context()[udids[1]].accountId);
    callee.set_userid(env.context()[udids[1]].userId);
    callee.set_tokenid(env.context()[udids[1]].tokenId);
    callee.set_pkgname("com.ohos.dmtest");
    callee.set_networkid(env.context()[udids[1]].local_device_info.networkid());

    RunCheckIsSameAccount("server2", caller, callee, false);

    RunGetTrustedDeviceList("server2", 1);
    RunUnbindDevice("server2", udids[1], env.udid_hashes()[udids[0]]);
}

TEST_F(DistributedSystemTest, RegisterLocalServiceInfoServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    DMLocalServiceInfoProto info;
    info.set_bundlename("com.ohos.dmtest");
    info.set_authboxtype(1);
    info.set_authtype(1);
    info.set_pinexchangetype(1);
    info.set_pincode("123456");
    info.set_description("test service");
    info.set_extrainfo("extra info");
    RunRegisterLocalServiceInfo("server1", info);
    RunGetLocalServiceInfoByBundleNameAndPinExchangeType("server1", "com.ohos.dmtest", 1, "123456", false);
}

TEST_F(DistributedSystemTest, RegisterLocalServiceInfoServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    DMLocalServiceInfoProto info;
    info.set_bundlename("com.ohos.dmtest");
    info.set_authboxtype(1);
    info.set_authtype(1);
    info.set_pinexchangetype(1);
    info.set_pincode("123456");
    info.set_description("test service");
    info.set_extrainfo("extra info");
    RunRegisterLocalServiceInfo("server2", info);
    RunGetLocalServiceInfoByBundleNameAndPinExchangeType("server2", "com.ohos.dmtest", 1, "123456", false);
}

TEST_F(DistributedSystemTest, UpdateLocalServiceInfoServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    DMLocalServiceInfoProto info;
    info.set_bundlename("com.ohos.dmtest");
    info.set_authboxtype(1);
    info.set_authtype(1);
    info.set_pinexchangetype(1);
    info.set_pincode("654321");
    info.set_description("test service");
    info.set_extrainfo("extra info");
    RunUpdateLocalServiceInfo("server1", info);
    RunGetLocalServiceInfoByBundleNameAndPinExchangeType("server1", "com.ohos.dmtest", 1, "654321", false);
}

TEST_F(DistributedSystemTest, UpdateLocalServiceInfoServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    DMLocalServiceInfoProto info;
    info.set_bundlename("com.ohos.dmtest");
    info.set_authboxtype(1);
    info.set_authtype(1);
    info.set_pinexchangetype(1);
    info.set_pincode("654321");
    info.set_description("test service");
    info.set_extrainfo("extra info");
    RunUpdateLocalServiceInfo("server2", info);
    RunGetLocalServiceInfoByBundleNameAndPinExchangeType("server2", "com.ohos.dmtest", 1, "654321", false);
}

TEST_F(DistributedSystemTest, UnRegisterLocalServiceInfoServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    DMLocalServiceInfoProto info;
    info.set_bundlename("com.ohos.dmtest");
    info.set_authboxtype(1);
    info.set_authtype(1);
    info.set_pinexchangetype(1);
    info.set_pincode("654321");
    info.set_description("test service");
    info.set_extrainfo("extra info");
    RunUnRegisterLocalServiceInfo("server1", "com.ohos.dmtest", 1);
    RunGetLocalServiceInfoByBundleNameAndPinExchangeType("server1", "com.ohos.dmtest", 1, "", true);
}

TEST_F(DistributedSystemTest, UnRegisterLocalServiceInfoServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    DMLocalServiceInfoProto info;
    info.set_bundlename("com.ohos.dmtest");
    info.set_authboxtype(1);
    info.set_authtype(1);
    info.set_pinexchangetype(1);
    info.set_pincode("654321");
    info.set_description("test service");
    info.set_extrainfo("extra info");
    RunUnRegisterLocalServiceInfo("server2", "com.ohos.dmtest", 1);
    RunGetLocalServiceInfoByBundleNameAndPinExchangeType("server2", "com.ohos.dmtest", 1, "", true);
}

TEST_F(DistributedSystemTest, GetErrorCodeServer1)
{
    RunGetErrCode("server1", -20001, 96929745);
    RunGetErrCode("server1", -20018, 96929760);
    RunGetErrCode("server1", -20019, 96929761);
    RunGetErrCode("server1", -20021, 96929763);
    RunGetErrCode("server1", -20022, 96929764);
    RunGetErrCode("server1", -20026, 96929768);
    RunGetErrCode("server1", -20037, 96929780);
    RunGetErrCode("server1", -20042, 96929785);
    RunGetErrCode("server1", -20053, 96929796);
    RunGetErrCode("server1", -20056, 96929799);
    RunGetErrCode("server1", -20058, 96929801);
}

TEST_F(DistributedSystemTest, GetErrorCodeServer2)
{
    RunGetErrCode("server2", -20001, 96929745);
    RunGetErrCode("server2", -20018, 96929760);
    RunGetErrCode("server2", -20019, 96929761);
    RunGetErrCode("server2", -20021, 96929763);
    RunGetErrCode("server2", -20022, 96929764);
    RunGetErrCode("server2", -20026, 96929768);
    RunGetErrCode("server2", -20037, 96929780);
    RunGetErrCode("server2", -20042, 96929785);
    RunGetErrCode("server2", -20053, 96929796);
    RunGetErrCode("server2", -20056, 96929799);
    RunGetErrCode("server2", -20058, 96929801);
}

TEST_F(DistributedSystemTest, DpAclAddServer1Normal)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunDpAclAdd("server1", 123456, env.true_udids().at(udids[1]), 1, 0);
}

TEST_F(DistributedSystemTest, DpAclAddServer1Unnormal)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunDpAclAdd("server1", 123456, env.true_udids().at(udids[1]), 99, -30006);
}

TEST_F(DistributedSystemTest, DpAclAddServer2Normal)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunDpAclAdd("server2", 123456, env.true_udids().at(udids[0]), 1, 0);
}

TEST_F(DistributedSystemTest, DpAclAddServer2Unnormal)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunDpAclAdd("server2", 123456, env.true_udids().at(udids[0]), 99, -30006);
}

TEST_F(DistributedSystemTest, PutDeviceProfileInfoListServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    std::vector<DmDeviceProfileInfoProto> deviceProfileInfoList;
    DmDeviceProfileInfoProto deviceProfileInfo;
    deviceProfileInfo.set_deviceid(env.true_udids().at(udids[1]));
    deviceProfileInfo.set_devicesn(udids[1]);
    deviceProfileInfo.set_mac("AA:BB:CC:DD:EE:FF");
    deviceProfileInfo.set_model("SmartDevice-Model-X1");
    deviceProfileInfo.set_internalmodel("X1-2023-V1.0");
    deviceProfileInfo.set_devicetype("smart_speaker");
    deviceProfileInfo.set_manufacturer("Huawei");
    deviceProfileInfo.set_devicename("Living Room Speaker");
    deviceProfileInfo.set_productname("Smart Speaker Pro");
    deviceProfileInfo.set_productid("PRO-2023-001");
    deviceProfileInfo.set_subproductid("SUB-PRO-001");
    deviceProfileInfo.set_sdkversion("SDK-6.0.0");
    deviceProfileInfo.set_blemac("FF:EE:DD:CC:BB:AA");
    deviceProfileInfo.set_brmac("AA:BB:CC:11:22:33");
    deviceProfileInfo.set_slemac("33:22:11:CC:BB:AA");
    deviceProfileInfo.set_firmwareversion("FW-V2.5.0");
    deviceProfileInfo.set_hardwareversion("HW-V1.2");
    deviceProfileInfo.set_softwareversion("SW-V3.1.0");
    deviceProfileInfo.set_protocoltype(2);
    deviceProfileInfo.set_setuptype(1);
    deviceProfileInfo.set_wisedeviceid("WiseID-987654321");
    deviceProfileInfo.set_wiseuserid("User-5678");
    deviceProfileInfo.set_registertime("2024-07-28 10:00:00");
    deviceProfileInfo.set_modifytime("2024-07-28 10:30:00");
    deviceProfileInfo.set_sharetime("2024-07-28 11:00:00");
    deviceProfileInfo.set_islocaldevice(false);

    auto* audioService = deviceProfileInfo.add_services();
    audioService->set_deviceid(env.true_udids().at(udids[1]));
    audioService->set_serviceid("service_audio_001");
    audioService->set_servicetype("audio");

    (*audioService->mutable_data())["volume"] = "80";
    (*audioService->mutable_data())["mute"] = "false";
    (*audioService->mutable_data())["codec"] = "AAC";

    deviceProfileInfoList.push_back(deviceProfileInfo);
    RunPutDeviceProfileInfoList("server1", "com.ohos.dmtest", deviceProfileInfoList);
    DmDeviceProfileInfoFilterOptionsProto filterOptions;
    filterOptions.set_iscloud(false);
    filterOptions.add_deviceidlist(env.true_udids().at(udids[1]));
    RunGetDeviceProfileInfoList("server1", "com.ohos.dmtest", filterOptions, env.waiter("server1"), env.true_udids().at(udids[1]));
}

TEST_F(DistributedSystemTest, PutDeviceProfileInfoListServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    std::vector<DmDeviceProfileInfoProto> deviceProfileInfoList;
    DmDeviceProfileInfoProto deviceProfileInfo;
    deviceProfileInfo.set_deviceid(env.true_udids().at(udids[0]));
    deviceProfileInfo.set_devicesn(udids[0]);
    deviceProfileInfo.set_mac("AA:BB:CC:DD:EE:FF");
    deviceProfileInfo.set_model("SmartDevice-Model-X1");
    deviceProfileInfo.set_internalmodel("X1-2023-V1.0");
    deviceProfileInfo.set_devicetype("smart_speaker");
    deviceProfileInfo.set_manufacturer("Huawei");
    deviceProfileInfo.set_devicename("Living Room Speaker");
    deviceProfileInfo.set_productname("Smart Speaker Pro");
    deviceProfileInfo.set_productid("PRO-2023-001");
    deviceProfileInfo.set_subproductid("SUB-PRO-001");
    deviceProfileInfo.set_sdkversion("SDK-6.0.0");
    deviceProfileInfo.set_blemac("FF:EE:DD:CC:BB:AA");
    deviceProfileInfo.set_brmac("AA:BB:CC:11:22:33");
    deviceProfileInfo.set_slemac("33:22:11:CC:BB:AA");
    deviceProfileInfo.set_firmwareversion("FW-V2.5.0");
    deviceProfileInfo.set_hardwareversion("HW-V1.2");
    deviceProfileInfo.set_softwareversion("SW-V3.1.0");
    deviceProfileInfo.set_protocoltype(2);
    deviceProfileInfo.set_setuptype(1);
    deviceProfileInfo.set_wisedeviceid("WiseID-987654321");
    deviceProfileInfo.set_wiseuserid("User-5678");
    deviceProfileInfo.set_registertime("2024-07-28 10:00:00");
    deviceProfileInfo.set_modifytime("2024-07-28 10:30:00");
    deviceProfileInfo.set_sharetime("2024-07-28 11:00:00");
    deviceProfileInfo.set_islocaldevice(false);

    auto* audioService = deviceProfileInfo.add_services();
    audioService->set_deviceid(env.true_udids().at(udids[1]));
    audioService->set_serviceid("service_audio_001");
    audioService->set_servicetype("audio");

    (*audioService->mutable_data())["volume"] = "80";
    (*audioService->mutable_data())["mute"] = "false";
    (*audioService->mutable_data())["codec"] = "AAC";

    deviceProfileInfoList.push_back(deviceProfileInfo);
    RunPutDeviceProfileInfoList("server1", "com.ohos.dmtest", deviceProfileInfoList);
    DmDeviceProfileInfoFilterOptionsProto filterOptions;
    filterOptions.set_iscloud(false);
    filterOptions.add_deviceidlist(env.true_udids().at(udids[0]));
    RunGetDeviceProfileInfoList("server1", "com.ohos.dmtest", filterOptions, env.waiter("server2"), env.true_udids().at(udids[0]));
}

TEST_F(DistributedSystemTest, StopAuthenticateDeviceServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    std::thread authThread([&]() {
        std::this_thread::sleep_for(std::chrono::seconds(15));
        RunStopAuthenticateDevice("server2", "com.ohos.dmtest");
    });
    BindFunction("server1", "server2", udids[0], udids[1], BindStatus::STOP_AUTHENTICATE_DEVICE, AuthType::AUTH_TYPE_PIN, env.waiter("server1"));
    authThread.detach();
}

TEST_F(DistributedSystemTest, StopAuthenticateDeviceServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    std::thread authThread([&]() {
        std::this_thread::sleep_for(std::chrono::seconds(15));
        RunStopAuthenticateDevice("server1", "com.ohos.dmtest");
    });
    BindFunction("server2", "server1", udids[1], udids[0], BindStatus::STOP_AUTHENTICATE_DEVICE, AuthType::AUTH_TYPE_PIN, env.waiter("server2"));
    authThread.detach();
}

TEST_F(DistributedSystemTest, ExportAuthCodeServer1)
{
    RunExportAuthCode("server1");
}

TEST_F(DistributedSystemTest, ExportAuthCodeServer2)
{
    RunExportAuthCode("server2");
}

TEST_F(DistributedSystemTest, GenerateEncryptedUuidServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetUuidByNetworkId("server1", "com.ohos.dmtest", env.context()[udids[0]].local_device_info.networkid(), true);
    std::string uuid = env.context()[udids[0]].uuid;
    RunGenerateEncryptedUuid("server1", "com.ohos.dmtest", uuid, "12345678");
}

TEST_F(DistributedSystemTest, GenerateEncryptedUuidServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunGetUuidByNetworkId("server2", "com.ohos.dmtest", env.context()[udids[1]].local_device_info.networkid(), true);
    std::string uuid = env.context()[udids[1]].uuid;
    RunGenerateEncryptedUuid("server2", "com.ohos.dmtest", uuid, "12345678");
}

TEST_F(DistributedSystemTest, ShiftLNNGearServer1)
{
    RunShiftLNNGear("server1", "com.ohos.dmtest");
}

TEST_F(DistributedSystemTest, ShiftLNNGearServer2)
{
    RunShiftLNNGear("server2", "com.ohos.dmtest");
}

TEST_F(DistributedSystemTest, RegisterDevDiscoverServer1)
{
    auto& env = GlobalEnvironment::instance();
    std::map<std::string, std::string> advertiseParam;
    // 发布castPlus
    advertiseParam["DISC_CAPABILITY"] = "castPlus";
    advertiseParam["PUBLISH_ID"] = "123456";
    advertiseParam["CUSTOM_DATA"] = R"({"castPlus":"C060"})";
    advertiseParam["DISC_MODE"] = std::to_string(0xAA);
    RunStartAdvertising("server2", "com.ohos.dmtest", advertiseParam, env.waiter("server2"));
    std::map<std::string, std::string> discoverParam;
    std::map<std::string, std::string> filterOptions;
    // 靠近发现
    discoverParam["DISC_CAPABILITY"] = "castPlus";
    // discoverParam["SUBSCRIBE_ID"] = "123456";
    RunRegisterDiscoveryCallback("server1", "com.ohos.dmtest", discoverParam, filterOptions, env.waiter("server1"));
    // 停止发布castPlus
    RunStopAdvertising("server2", "com.ohos.dmtest", advertiseParam);
    // 去注册靠近发现
    RunUnRegisterDiscoveryCallback("server1", "com.ohos.dmtest");
}

TEST_F(DistributedSystemTest, RegisterDevDiscoverServer2)
{
    auto& env = GlobalEnvironment::instance();
    std::map<std::string, std::string> advertiseParam;
    // 发布castPlus
    advertiseParam["DISC_CAPABILITY"] = "castPlus";
    advertiseParam["PUBLISH_ID"] = "123456";
    advertiseParam["CUSTOM_DATA"] = R"({"castPlus":"C060"})";
    advertiseParam["DISC_MODE"] = std::to_string(0xAA);
    RunStartAdvertising("server1", "com.ohos.dmtest", advertiseParam, env.waiter("server1"));
    std::map<std::string, std::string> discoverParam;
    std::map<std::string, std::string> filterOptions;
    // 靠近发现
    discoverParam["DISC_CAPABILITY"] = "castPlus";
    // discoverParam["SUBSCRIBE_ID"] = "123456";
    RunRegisterDiscoveryCallback("server2", "com.ohos.dmtest", discoverParam, filterOptions, env.waiter("server2"));
    // 停止发布castPlus
    RunStopAdvertising("server1", "com.ohos.dmtest", advertiseParam);
    // 去注册靠近发现
    RunUnRegisterDiscoveryCallback("server2", "com.ohos.dmtest");
}

TEST_F(DistributedSystemTest, RegisterSinkBindCallbackServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    std::thread authThread([&]() {
        std::this_thread::sleep_for(std::chrono::seconds(15));
        RunRegisterSinkBindCallback("server2", "com.ohos.dmtest");
    });
    BindFunction("server1", "server2", udids[0], udids[1], BindStatus::ALWAYS_ALLOW, AuthType::AUTH_TYPE_PIN, env.waiter("server1"));

    RunGetTrustedDeviceList("server1", 1);
    RunUnbindDevice("server1", udids[0], env.udid_hashes()[udids[1]]);
    RunUnRegisterSinkBindCallback("server2", "com.ohos.dmtest");
    authThread.detach();
}

TEST_F(DistributedSystemTest, RegisterSinkBindCallbackServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    std::thread authThread([&]() {
        std::this_thread::sleep_for(std::chrono::seconds(15));
        RunRegisterSinkBindCallback("server1", "com.ohos.dmtest");
    });
    BindFunction("server2", "server1", udids[1], udids[0], BindStatus::ALWAYS_ALLOW, AuthType::AUTH_TYPE_PIN, env.waiter("server2"));

    RunGetTrustedDeviceList("server2", 1);
    RunUnbindDevice("server2", udids[1], env.udid_hashes()[udids[0]]);
    RunUnRegisterSinkBindCallback("server1", "com.ohos.dmtest");
    authThread.detach();
}

TEST_F(DistributedSystemTest, PinHolderServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunStartDiscovery("server1", env.waiter("server1"));
    RunStopDiscovery("server1");

    RunRegisterPinHolderCallback("server1", "com.ohos.dmtest", env.waiter("server1"));
    RunRegisterPinHolderCallback("server2", "com.ohos.dmtest", env.waiter("server2"));

    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    RunCreatePinHolder("server1", udids[0], udids[1], "com.ohos.dmtest", 1, "payload");
    std::string event = R"(
    {
        "PIN_TYPE": 1
    }
    )";
    RunNotifyEvent("server1", "com.ohos.dmtest", 2, event);

    RunDestroyPinHolder("server1", udids[0], udids[1], "com.ohos.dmtest", 1, "payload");
    RunUnRegisterPinHolderCallback("server1", "com.ohos.dmtest");
    RunUnRegisterPinHolderCallback("server2", "com.ohos.dmtest");
}

TEST_F(DistributedSystemTest, PinHolderServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();
    RunStartDiscovery("server2", env.waiter("server2"));
    RunStopDiscovery("server2");

    RunRegisterPinHolderCallback("server2", "com.ohos.dmtest", env.waiter("server2"));
    RunRegisterPinHolderCallback("server1", "com.ohos.dmtest", env.waiter("server1"));

    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    RunCreatePinHolder("server2", udids[1], udids[0], "com.ohos.dmtest", 1, "payload");
    std::string event = R"(
    {
        "PIN_TYPE": 1
    }
    )";
    RunNotifyEvent("server2", "com.ohos.dmtest", 2, event);

    RunDestroyPinHolder("server2", udids[1], udids[0], "com.ohos.dmtest", 1, "payload");
    RunUnRegisterPinHolderCallback("server2", "com.ohos.dmtest");
    RunUnRegisterPinHolderCallback("server1", "com.ohos.dmtest");
}

TEST_F(DistributedSystemTest, SetDnPolicyServer1)
{
    std::map<std::string, std::string> policy;
    policy["DM_POLICY_STRATEGY_FOR_BLE"] = "101";
    policy["DM_POLICY_TIMEOUT"] = "0";
    RunSetDnPolicy("server1", "com.ohos.dmtest", policy);
}

TEST_F(DistributedSystemTest, SetDnPolicyServer2)
{
    std::map<std::string, std::string> policy;
    policy["DM_POLICY_STRATEGY_FOR_BLE"] = "101";
    policy["DM_POLICY_TIMEOUT"] = "0";
    RunSetDnPolicy("server2", "com.ohos.dmtest", policy);
}

TEST_F(DistributedSystemTest, RegDevTrustChangeCallbackServer1)
{
    auto& env = GlobalEnvironment::instance();
    RunRegDevTrustChangeCallback("server1", "com.ohos.dmtest", env.waiter("server1"));
}

TEST_F(DistributedSystemTest, RegDevTrustChangeCallbackServer2)
{
    auto& env = GlobalEnvironment::instance();
    RunRegDevTrustChangeCallback("server2", "com.ohos.dmtest", env.waiter("server2"));
}

TEST_F(DistributedSystemTest, RequestCredentialServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    std::string pkgName = "com.ohos.dmtest";
    std::string reqJsonStr = R"({"key": "value"})";
    bool expectRes = true;
    RunRequestCredential("server1", pkgName, reqJsonStr, expectRes);
}

TEST_F(DistributedSystemTest, RequestCredentialServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    std::string pkgName = "com.ohos.dmtest";
    std::string reqJsonStr = R"({"key": "value"})";
    bool expectRes = true;
    RunRequestCredential("server2", pkgName, reqJsonStr, expectRes);
}

TEST_F(DistributedSystemTest, ImportCredentialServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    std::string pkgName = "com.ohos.dmtest";
    std::string credentialInfo = R"({"credentialKey": "credentialValue"})";
    bool expectRes = true;
    RunImportCredential("server1", pkgName, credentialInfo);
}

TEST_F(DistributedSystemTest, ImportCredentialServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    std::string pkgName = "com.ohos.dmtest";
    std::string credentialInfo = R"({"credentialKey": "credentialValue"})";
    bool expectRes = true;
    RunImportCredential("server2", pkgName, credentialInfo);
}

TEST_F(DistributedSystemTest, DeleteCredentialServer1)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    std::string pkgName = "com.ohos.dmtest";
    std::string deleteInfo = R"({"credentialId": "12345"})";
    bool expectRes = true;
    RunDeleteCredential("server1", pkgName, deleteInfo);
}

TEST_F(DistributedSystemTest, DeleteCredentialServer2)
{
    auto& env = GlobalEnvironment::instance();
    const auto& udids = env.udids();

    std::string pkgName = "com.ohos.dmtest";
    std::string deleteInfo = R"({"credentialId": "12345"})";
    bool expectRes = true;
    RunDeleteCredential("server2", pkgName, deleteInfo);
}

TEST_F(DistributedSystemTest, Z_StopTestCases)
{
    StopPhoneServer("server1");
    StopPhoneServer("server2");
}