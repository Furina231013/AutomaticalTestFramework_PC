#ifndef DISTRIBUTED_TEST_H
#define DISTRIBUTED_TEST_H

#include <gtest/gtest.h>

#include "global_environment.h"

// 需要提前转换进程名的case key是case名称 value是新的进程名
const std::map<std::string, std::string> needChangeProcessNameMap = {
    {"CheckSrcAccessControlServer1", "cast_engine_service"},
    {"CheckSrcAccessControlServer2", "cast_engine_service"},
    {"CheckSrcAccessControlServer1WithWrongUserId", "cast_engine_service"},
    {"CheckSrcAccessControlServer1WithWrongAccountId", "cast_engine_service"},
    {"CheckSrcAccessControlServer1WithWrongTokenId", "cast_engine_service"},
    {"CheckSinkAccessControlServer1", "cast_engine_service"},
    {"CheckSinkAccessControlServer2", "cast_engine_service"},
    {"CheckSinkAccessControlServer1WithWrongUserId", "cast_engine_service"},
    {"CheckSinkAccessControlServer1WithWrongAccountId", "cast_engine_service"},
    {"CheckSinkAccessControlServer1WithWrongTokenId", "cast_engine_service"},
    {"CheckSrcIsSameAccountServer1", "cast_engine_service"},
    {"CheckSrcIsSameAccountServer2", "cast_engine_service"},
    {"CheckSrcIsSameAccountServer1WithWrongUserId", "cast_engine_service"},
    {"CheckSrcIsSameAccountServer1WithWrongAccountId", "cast_engine_service"},
    {"CheckSrcIsSameAccountServer1WithWrongTokenId", "cast_engine_service"},
    {"CheckSinkIsSameAccountServer1", "cast_engine_service"},
    {"CheckSinkIsSameAccountServer2", "cast_engine_service"},
    {"CheckSinkIsSameAccountServer1WithWrongUserId", "cast_engine_service"},
    {"CheckSinkIsSameAccountServer1WithWrongAccountId", "cast_engine_service"},
    {"CheckSinkIsSameAccountServer1WithWrongTokenId", "cast_engine_service"},
    {"CheckAccessControlServer1", "cast_engine_service"},
    {"CheckAccessControlServer2", "cast_engine_service"},
    {"CheckAccessControlServer1WithWrongUserId", "cast_engine_service"},
    {"CheckAccessControlServer1WithWrongAccountId", "cast_engine_service"},
    {"CheckAccessControlServer1WithWrongTokenId", "cast_engine_service"},
    {"IsSameAccountServer1", "cast_engine_service"},
    {"IsSameAccountServer2", "cast_engine_service"},
    {"IsSameAccountServer1WithWrongNetworkId", "cast_engine_service"},
    {"CheckIsSameAccountServer1", "cast_engine_service"},
    {"CheckIsSameAccountServer1WithWrongUserId", "cast_engine_service"},
    {"CheckIsSameAccountServer1WithWrongAccountId", "cast_engine_service"},
    {"CheckIsSameAccountServer1WithWrongTokenId", "cast_engine_service"},
    {"CheckIsSameAccountServer2", "cast_engine_service"},
    {"PutDeviceProfileInfoListServer1", "com.huawei.hmos.ailifesvc"},
    {"PutDeviceProfileInfoListServer2", "com.huawei.hmos.ailifesvc"},
    {"DeviceName", "com.huawei.hmos.settings"},
    {"RemoteDeviceName", "com.ohos.settings"},
    {"SetDnPolicyServer1", "collaboration_service"},
    {"SetDnPolicyServer2", "collaboration_service"},
};

// 定义需要跳过 TearDown 的测试名称列表
const std::unordered_set<std::string> skipTearDownTests = { 
    "Z_StopTestCases",
};

// 测试夹具
class DistributedSystemTest : public ::testing::Test {
protected:
    static void SetUpTestSuite()
    {
        GlobalEnvironment::instance().initialize();
        for (auto clientName : GlobalEnvironment::instance().manager().GetAllClientNames()) {
            std::cout << "[DEBUG] GetUdidHash for client: " << clientName << std::endl;
            GetUdidHash(clientName);
        }
    }

    static void TearDownTestSuite()
    {
        GlobalEnvironment::instance().shutdown();
    }

    // SetUp TearDown 每个用例运行前后执行
    void SetUp() override
    {
        // 重置等待器状态
        GlobalEnvironment::instance().reset_all_waiters();

        // 获取当前测试用例名称
        const std::string testName = ::testing::UnitTest::GetInstance()->current_test_info()->name();

        // 如果当前测试在跳过列表中，则不执行释放
        if (skipTearDownTests.find(testName) != skipTearDownTests.end()) {
            std::cout << "[DEBUG] Skipping init for test: " << testName << std::endl;
            return;
        }

        // 初始化DMdemo
        for (auto clientName : GlobalEnvironment::instance().manager().GetAllClientNames()) {
            std::cout << "[DEBUG] Initializing test demo for client: " << clientName << std::endl;
            if (needChangeProcessNameMap.find(testName) != needChangeProcessNameMap.end()) {
                std::string newProcessName = needChangeProcessNameMap.at(testName);
                ChangeProcessName(clientName, newProcessName);
            } else {
                ChangeProcessName(clientName, "CollaborationFwk");
            }
            InitTestDemo(clientName);
        }
    }

    void TearDown() override
    {
        // 获取当前测试用例名称
        const std::string testName = ::testing::UnitTest::GetInstance()->current_test_info()->name();

        // 如果当前测试在跳过列表中，则不执行释放
        if (skipTearDownTests.find(testName) != skipTearDownTests.end()) {
            std::cout << "[DEBUG] Skipping release for test: " << testName << std::endl;
            return;
        }

        // 释放DMdemo
        for (auto clientName : GlobalEnvironment::instance().manager().GetAllClientNames()) {
            std::cout << "[DEBUG] Releasing test demo for client: " << clientName << std::endl;
            ReleaseTestDemo(clientName);
        }
    }

    // 测试操作封装
    void BindFunction(const std::string& src_client_name, const std::string& sink_client_name,
        const std::string& localUdid, const std::string& targetUdid, BindStatus status, AuthType authType,
        DeviceCallbackWaiter& waiter);

    void RunStopDiscovery(const std::string& client_name);
    void RunStartDiscovery(const std::string& client_name, DeviceCallbackWaiter& waiter);
    BindFailedReason RunBindTarget(const std::string& src_client_name, const std::string& sink_client_name,
        const std::string& localUdid, const std::string& targetUdid, BindStatus status, AuthType authType, DeviceCallbackWaiter& waiter);
    void RunUnbindDevice(const std::string& client_name, const std::string& localUdid, const std::string& targetUdidHash);
    void RunImportAuthCode(const std::string& client_name, int32_t authCode);
    void RunGetTrustedDeviceList(const std::string& client_name, int32_t expectTrustNum);
    void RunGetDeviceNetworkIdList(const std::string& client_name, const std::string &bundleName, const NetworkIdQueryFilter &filter);
    void RunCheckSrcAccessControl(const std::string& client_name, const DmAccessCallerParam &caller, const DmAccessCalleeParam &callee, bool expectRes);
    void RunCheckSinkAccessControl(const std::string& client_name, const DmAccessCallerParam &caller, const DmAccessCalleeParam &callee, bool expectRes);
    void RunCheckSinkIsSameAccount(const std::string& client_name, const DmAccessCallerParam &caller, const DmAccessCalleeParam &callee, bool expectRes);
    void RunCheckSrcIsSameAccount(const std::string& client_name, const DmAccessCallerParam &caller, const DmAccessCalleeParam &callee, bool expectRes);
    void RunRestoreLocalDeviceName(const std::string& client_name, const std::string &pkgName);
    void RunGetLocalServiceInfoByBundleNameAndPinExchangeType(const std::string& client_name, const std::string &pkgName, int32_t pinExchangeType, const std::string &expectPinCode, bool expectEmpty);
    void RunSetLocalDeviceName(const std::string& client_name, const std::string &pkgName, const std::string &deviceName,
        DeviceCallbackWaiter& waiter);
    void RunSetRemoteDeviceName(const std::string& client_name, const std::string &pkgName, const std::string &deviceId,
        const std::string &deviceName, DeviceCallbackWaiter& waiter);
    void RunGetUdidByNetworkId(const std::string& client_name, const std::string &pkgName, const std::string &networkId, bool expectRes, const std::string &expectUdid);
    void RunGetUuidByNetworkId(const std::string& client_name, const std::string &pkgName, const std::string &networkId, bool expectRes);
    void RunRegisterPinHolderCallback(const std::string& client_name, const std::string &pkgName, DeviceCallbackWaiter& waiter);
    void RunUnRegisterPinHolderCallback(const std::string& client_name, const std::string &pkgName);
    void RunGetLocalDisplayDeviceName(const std::string& client_name, const std::string &pkgName, int32_t maxNameLength, bool expectRes,
        const std::string &expectDisplayName);
    void RunUnRegisterLocalServiceInfo(const std::string& client_name, const std::string &bundleName, int32_t pinExchangeType);
    void RunRegisterLocalServiceInfo(const std::string& client_name, const DMLocalServiceInfoProto &info);
    void RunUpdateLocalServiceInfo(const std::string& client_name, const DMLocalServiceInfoProto &info);
    void RunExportAuthCode(const std::string& client_name);
    void RunGetNetworkTypeByNetworkId(const std::string& client_name, const std::string &pkgName, const std::string &networkId, bool expectRes, int32_t expectType);
    void RunGetDeviceType(const std::string& client_name, const std::string &pkgName, const std::string &networkId, bool expectRes, int32_t expectType);
    void RunGetDeviceName(const std::string& client_name, const std::string &pkgName, const std::string &networkId, bool expectRes, const std::string &expectDeviceName);
    void RunGetLocalDeviceName(const std::string& client_name);
    void RunGetLocalDeviceInfo(const std::string& client_name, const std::string &pkgName, bool expectRes);
    void RunGetDeviceInfo(const std::string& client_name, const std::string &pkgName, const std::string &networkId, bool expectRes, const DmDeviceInfoProto &expectInfo);
    void RunGetAvailableDeviceList(const std::string& client_name, const std::string &pkgName);
    void RunCreatePinHolder(const std::string& client_name, const std::string& localUdid, const std::string& targetUdid, const std::string &pkgName, int32_t pinType, const std::string &payLoad);
    void RunDestroyPinHolder(const std::string& client_name, const std::string& localUdid, const std::string& targetUdid, const std::string &pkgName, int32_t pinType, const std::string &payLoad);
    void RunNotifyEvent(const std::string& client_name, const std::string &pkgName, int32_t eventId, const std::string &event);
    void RunGetEncryptedUuidByNetworkId(const std::string& client_name, const std::string &pkgName, const std::string &networkId, bool expectRes);
    void RunGenerateEncryptedUuid(const std::string& client_name, const std::string &pkgName, const std::string &uuid, const std::string &appId);
    void RunRegisterAuthenticationType(const std::string& client_name, const std::string &pkgName, const std::map<std::string, std::string> &authParam);
    void RunGetAllTrustedDeviceList(const std::string& client_name, const std::string &pkgName, const std::string &extra, bool expectRes);
    void RunGetDeviceScreenStatus(const std::string& client_name, const std::string &pkgName, const std::string &networkId, bool expectRes);
    void RunStopAuthenticateDevice(const std::string& client_name, const std::string &pkgName);
    void RunGetNetworkIdByUdid(const std::string& client_name, const std::string &pkgName, const std::string &udid, bool expectRes, const std::string &expectNetworkId);
    void RunRegisterCredentialAuthStatusCallback(const std::string& client_name, const std::string &pkgName, DeviceCallbackWaiter& waiter);
    void RunUnRegisterCredentialAuthStatusCallback(const std::string& client_name, const std::string &pkgName);
    void RunRegisterSinkBindCallback(const std::string& client_name, const std::string &pkgName);
    void RunUnRegisterSinkBindCallback(const std::string& client_name, const std::string &pkgName);
    void RunRegisterDeviceScreenStatusCallback(const std::string& client_name, const std::string &pkgName, DeviceCallbackWaiter& waiter);
    void RunUnRegisterDeviceScreenStatusCallback(const std::string& client_name, const std::string &pkgName);
    void RunGetDeviceProfileInfoList(const std::string& client_name, const std::string &pkgName,
        const DmDeviceProfileInfoFilterOptionsProto &filter, DeviceCallbackWaiter& waiter, const std::string &expectDeviceId);
    void RunGetDeviceIconInfo(const std::string& client_name, const std::string &pkgName,
        const DmDeviceIconInfoFilterOptionsProto &filter, DeviceCallbackWaiter& waiter, bool expectRes);
    void RunPutDeviceProfileInfoList(const std::string& client_name, const std::string &pkgName,
        const std::vector<DmDeviceProfileInfoProto> &infoList);
    void RunRegisterDiscoveryCallback(const std::string& client_name, const std::string &pkgName, const std::map<std::string, std::string> &discoverParam,
        const std::map<std::string, std::string> &filterOptions, DeviceCallbackWaiter& waiter);
    void RunUnRegisterDiscoveryCallback(const std::string& client_name, const std::string &pkgName);
    void RunStartAdvertising(const std::string& client_name, const std::string &pkgName, const std::map<std::string, std::string> &advertiseParam, DeviceCallbackWaiter& waiter);
    void RunStopAdvertising(const std::string& client_name, const std::string &pkgName, const std::map<std::string, std::string> &advertiseParam);
    void RunGetDeviceSecurityLevel(const std::string& client_name, const std::string &pkgName, const std::string &networkId, bool expectRes);
    void RunIsSameAccount(const std::string& client_name, const std::string &networkId, bool expectRes);
    void RunCheckAccessControl(const std::string& client_name, const DmAccessCallerParam &caller, const DmAccessCalleeParam &callee, bool expectRes);
    void RunCheckIsSameAccount(const std::string& client_name, const DmAccessCallerParam &caller, const DmAccessCalleeParam &callee, bool expectRes);
    void RunGetErrCode(const std::string& client_name, int32_t errCode, int32_t expectErrCode);
    void RunShiftLNNGear(const std::string& client_name, const std::string &pkgName);
    void RunSetDnPolicy(const std::string& client_name, const std::string &pkgName, const std::map<std::string, std::string> &policy);
    void RunUnbindTarget(const std::string& client_name, const std::string &pkgName, PeerTargetIdProto targetId, std::map<std::string, std::string> &unbindParam, DeviceCallbackWaiter& waiter);
    void RunRegDevTrustChangeCallback(const std::string& client_name, const std::string &pkgName, DeviceCallbackWaiter& waiter);
    void RunDpAclAdd(const std::string& client_name, int64_t accessControlId, const std::string &udid, int32_t bindType, int32_t expectRes);

    void ChangeProcessName(const std::string& client_name, const std::string &processName);
    void GetCurrentUserIdAndAccountIdAndTokenId(const std::string& client_name, const std::string &pkgName);
    void InitTestDemo(const std::string& client_name);
    void ReleaseTestDemo(const std::string& client_name);
    void StopPhoneServer(const std::string& client_name);
    void KillSoftbusProcess(const std::string& localUdid);
    void KillDMProcess(const std::string& localUdid);
    static void GetUdidHash(const std::string& client_name);
    void RunInitDeviceManager(const std::string& client_name, const std::string &pkgName, DeviceCallbackWaiter& waiter);
    void RunUnInitDeviceManager(const std::string& client_name, const std::string &pkgName);
    void RunRegisterDevStateCallback(const std::string& client_name, const std::string &pkgName, const std::string &extra,
        DeviceCallbackWaiter& waiter);
    void RunUnRegisterDevStateCallback(const std::string& client_name, const std::string &pkgName);
    void RunRegisterDevStatusCallback(const std::string& client_name, const std::string &pkgName, const std::string &extra,
        DeviceCallbackWaiter& waiter);
    void RunUnRegisterDevStatusCallback(const std::string& client_name, const std::string &pkgName);
    void RunRegisterDeviceManagerFaCallback(const std::string& client_name, const std::string &pkgName, DeviceCallbackWaiter& waiter);
    void RunUnRegisterDeviceManagerFaCallback(const std::string& client_name, const std::string &pkgName);
    void RunSetUserOperation(const std::string& client_name, const std::string &pkgName, int32_t action, const std::string &params);
    void RunRequestCredential(const std::string& client_name, const std::string &pkgName, const std::string &reqJsonStr, bool expectRes);
    void RunImportCredential(const std::string& client_name, const std::string &pkgName, const std::string &credentialInfo);
    void RunDeleteCredential(const std::string& client_name, const std::string &pkgName, const std::string &deleteInfo);
    void RunRegisterCredentialCallback(const std::string& client_name, const std::string &pkgName, DeviceCallbackWaiter& waiter);
    void RunUnRegisterCredentialCallback(const std::string& client_name, const std::string &pkgName);
	void RunRequestCredentialret(const std::string& client_name, const std::string &pkgName, std::string &returnJsonStr);
    void RunCheckCredential(const std::string& client_name, const std::string &pkgName, const std::string &reqJsonStr, std::string &returnJsonStr);
    void RunImportCredentialret(const std::string& client_name, const std::string &pkgName, const std::string &reqJsonStr, std::string &returnJsonStr);
    void RunDeleteCredentialret(const std::string& client_name, const std::string &pkgName, const std::string &reqJsonStr, std::string &returnJsonStr);
    void RunCheckAPIAccessPermission(const std::string& client_name);
    void RunCheckNewAPIAccessPermission(const std::string& client_name);
};

#endif // DISTRIBUTED_TEST_H