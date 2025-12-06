#ifndef DEVICE_MANAGER_CLIENT_H
#define DEVICE_MANAGER_CLIENT_H

#include <memory>
#include <string>
#include <grpcpp/grpcpp.h>
#include "AutomaticalTest.grpc.pb.h"

using grpc::Channel;
using grpc::ClientContext;
using grpc::Server;
using grpc::ServerBuilder;
using grpc::ServerContext;
using grpc::Status;

using AutomaticalTest::BindTargetParam;
using AutomaticalTest::CommonReply;
using AutomaticalTest::CommonRequest;
using AutomaticalTest::DmAPIService;
using AutomaticalTest::DmCallbackService;
using AutomaticalTest::OnBindResultParam;
using AutomaticalTest::OnDeviceFoundParam;
using AutomaticalTest::OnDeviceFoundVec;
using AutomaticalTest::PeerTargetIdProto;
using AutomaticalTest::StartDiscoveringParam;
using AutomaticalTest::StopDiscoveringParam;
using AutomaticalTest::UnBindDeviceParam;
using AutomaticalTest::ImportAuthCodeParam;
using AutomaticalTest::GetTrustedDeviceListParam;
using AutomaticalTest::GetUdidHashRequest;
using AutomaticalTest::GetUdidHashReply;
using AutomaticalTest::SinkPinCode;
using AutomaticalTest::DmAccessParam;
using AutomaticalTest::DmAccessCalleeParam;
using AutomaticalTest::DmAccessCallerParam;
using AutomaticalTest::GetDeviceNetworkIdListRequest;
using AutomaticalTest::GetDeviceNetworkIdListReply;
using AutomaticalTest::NetworkIdQueryFilter;
using AutomaticalTest::RestoreLocalDeviceNameParam;
using AutomaticalTest::LocalServiceInfoRequest;
using AutomaticalTest::LocalServiceInfoReply;
using AutomaticalTest::DMLocalServiceInfoProto;
using AutomaticalTest::SetLocalDeviceNameParam;
using AutomaticalTest::SetRemoteDeviceNameParam;
using AutomaticalTest::OnSetLocalDeviceNameResultParam;
using AutomaticalTest::OnSetRemoteDeviceNameParam;
using AutomaticalTest::GetUdidByNetworkIdRequest;
using AutomaticalTest::GetUdidByNetworkIdReply;
using AutomaticalTest::GetUuidByNetworkIdRequest;
using AutomaticalTest::GetUuidByNetworkIdReply;
using AutomaticalTest::RegisterPinHolderCallbackParam;
using AutomaticalTest::RegisterPinHolderCallbackParam;
using AutomaticalTest::OnPinHolderEventParam;
using AutomaticalTest::GetLocalDisplayDeviceNameRequest;
using AutomaticalTest::GetLocalDisplayDeviceNameReply;
using AutomaticalTest::ExportAuthCodeReply;
using AutomaticalTest::GetNetworkTypeByNetworkIdRequest;
using AutomaticalTest::GetNetworkTypeByNetworkIdReply;
using AutomaticalTest::GetDeviceTypeRequest;
using AutomaticalTest::GetDeviceTypeReply;
using AutomaticalTest::GetDeviceNameRequest;
using AutomaticalTest::GetDeviceNameReply;
using AutomaticalTest::GetLocalDeviceNameReply;
using AutomaticalTest::DmDeviceInfoProto;
using AutomaticalTest::GetLocalDeviceInfoRequest;
using AutomaticalTest::GetLocalDeviceInfoReply;
using AutomaticalTest::GetDeviceInfoRequest;
using AutomaticalTest::GetDeviceInfoReply;
using AutomaticalTest::DmDeviceBasicInfoProto;
using AutomaticalTest::GetAvailableDeviceListRequest;
using AutomaticalTest::GetAvailableDeviceListReply;
using AutomaticalTest::DmPinTypeProto;
using AutomaticalTest::PinHolderRequest;
using AutomaticalTest::NotifyEventRequest;
using AutomaticalTest::GetEncryptedUuidByNetworkIdRequest;
using AutomaticalTest::GenerateEncryptedUuidRequest;
using AutomaticalTest::GetEncryptedUuidByNetworkIdReply;
using AutomaticalTest::GenerateEncryptedUuidReply;
using AutomaticalTest::GetAllTrustedDeviceListReply;
using AutomaticalTest::RegisterAuthenticationTypeRequest;
using AutomaticalTest::GetAllTrustedDeviceListRequest;
using AutomaticalTest::GetDeviceScreenStatusRequest;
using AutomaticalTest::GetDeviceScreenStatusReply;
using AutomaticalTest::StopAuthenticateDeviceRequest;
using AutomaticalTest::GetNetworkIdByUdidRequest;
using AutomaticalTest::GetNetworkIdByUdidReply;
using AutomaticalTest::RegisterCallbackRequest;
using AutomaticalTest::OnCredentialAuthStatusRequest;
using AutomaticalTest::OnDeviceScreenStatusRequest;
using AutomaticalTest::GetDeviceProfileInfoListRequest;
using AutomaticalTest::GetDeviceIconInfoRequest;
using AutomaticalTest::PutDeviceProfileInfoListRequest;
using AutomaticalTest::OnGetDeviceProfileInfoListResultRequest;
using AutomaticalTest::OnGetDeviceIconInfoResultRequest;
using AutomaticalTest::DmDeviceProfileInfoProto;
using AutomaticalTest::DmDeviceIconInfoProto;
using AutomaticalTest::DmServiceProfileInfoProto;
using AutomaticalTest::DmDeviceProfileInfoFilterOptionsProto;
using AutomaticalTest::DmDeviceIconInfoFilterOptionsProto;
using AutomaticalTest::UnRegisterDiscoveryCallbackRequest;
using AutomaticalTest::IsSameAccountRequest;
using AutomaticalTest::ShiftLNNGearRequest;
using AutomaticalTest::SetDnPolicyParam;
using AutomaticalTest::GetErrCodeParam;
using AutomaticalTest::GetDeviceSecurityLevelReply;
using AutomaticalTest::StopAdvertisingParam;
using AutomaticalTest::StartAdvertisingParam;
using AutomaticalTest::OnPublishParam;
using AutomaticalTest::GetDeviceSecurityLevelRequest;
using AutomaticalTest::DmAuthFormProto;
using AutomaticalTest::OnDeviceTrustChangeParam;
using AutomaticalTest::OnUnbindResultParam;
using AutomaticalTest::RegDevTrustChangeCallbackRequest;
using AutomaticalTest::UnbindTargetRequest;
using AutomaticalTest::GetCurrentUserIdAndAccountIdAndTokenIdReply;
using AutomaticalTest::GetCurrentUserIdAndAccountIdAndTokenIdRequest;
using AutomaticalTest::DpAclAddRequest;
using AutomaticalTest::ChangeProcessNameRequest;
using AutomaticalTest::RegisterDevCallbackRequest;
using AutomaticalTest::UnRegisterDevCallbackRequest;
using AutomaticalTest::OnDeviceStateRequest;
using AutomaticalTest::OnDeviceStatusRequest;
using AutomaticalTest::DeleteCredentialRequest;
using AutomaticalTest::OnCredentialResultRequest;
using AutomaticalTest::ImportCredentialRequest;
using AutomaticalTest::RequestCredentialRequest;
using AutomaticalTest::RequestCredentialReply;
using AutomaticalTest::SetUserOperationRequest;
using AutomaticalTest::OnDeviceManagerUiRequest;
using AutomaticalTest::RequestCredentialRequest;
using AutomaticalTest::ImportCredentialSecRequest;
using AutomaticalTest::ReplyCredentialReply;

static std::unordered_map<std::string, std::string> ParseExtra(const std::string& extra)
{
    std::unordered_map<std::string, std::string> result;
    std::istringstream iss(extra);
    std::string pair;

    // 按分号分割键值对
    while (std::getline(iss, pair, ';')) {
        std::size_t pos = pair.find('=');
        if (pos != std::string::npos) {
            std::string key = pair.substr(0, pos);
            std::string value = pair.substr(pos + 1);
            result[key] = value;
        }
    }
    return result;
}

static int32_t ParseErrorMessage(const std::string& error_msg)
{
    int32_t ret_value = -1;
    std::string prefix = "ret = ";
    size_t pos = error_msg.find(prefix);

    if (pos != std::string::npos) {
        std::string ret_str = error_msg.substr(pos + prefix.length());
        // 移除可能存在的换行符或空格
        ret_str.erase(ret_str.find_last_not_of(" \t\n\r") + 1);
        ret_value = std::stoi(ret_str);
    }
    return ret_value;
}

// 定义回调类型枚举
enum class CallbackType {
    DEVICE_FOUND = 0,
    BIND_RESULT = 1,
    SET_LOCAL_DEVICE_NAME_RESULT = 2,
    SET_REMOTE_DEVICE_NAME_RESULT = 3,
    PIN_HOLDER_EVENT = 4,
    BIND_SHOW_CONFIRM_DIALOG = 5,
    CREDENTIAL_AUTH_STATUS = 6,
    DEVICE_SCREEN_STATUS = 7,
    GET_DEVICE_PROFILE_INFO_LIST_RESULT = 8,
    GET_DEVICE_ICON_INFO_RESULT = 9,
    PUBLISH_RESULT = 10,
    UNBIND_RESULT = 11,
    DEVICE_TRUST_CHANGE = 12,
    INIT_DEVICE_MANAGER = 13,
    DEVICE_STATE = 14,
    DEVICE_STATUS = 15,
    CREDENTIAL_RESULT = 16,
    CALL_DEVICE_MANAGER_UI = 17,
};

enum class BindStatus {
    NOT_ALLOW = 0,
    ALWAYS_ALLOW = 1,
    ALLOW_ONCE = 2,
    WAIT_FOR_CONFIRM_TIMEOUT = 3,
    WAIT_FOR_BIND_TIMEOUT = 4,
    CANCEL_PIN_INPUT = 5,
    CANCEL_PIN_SHOW = 6,
    INPUT_ERROR_PIN_THREE_ONCE_THEN_INPUT_SUCCESS = 7, // 输入一次错误pin，然后输入正确的pin
    INPUT_ERROR_PIN_THREE_TWICE_THEN_INPUT_SUCCESS = 8, // 输入两次错误pin，然后输入正确的pin
    INPUT_ERROR_PIN_THREE_TIMES = 9, // 输入三次错误pin
    IMPORT_AUTH_CODE_ALLOW_ONCE_NORMAL = 10,
    IMPORT_AUTH_CODE_ALLOW_ONCE_UNNORMAL = 11,
    ULTRASONIC_PIN_ALLOW_ONCE_FORWARD = 12,
    ULTRASONIC_PIN_ALLOW_ONCE_REVERSE = 13,
    STOP_AUTHENTICATE_DEVICE = 14,
    REGISTER_AUTH_TYPE = 15,
};

enum class BindFailedReason {
    BIND_FAILED_REASON_BIND_SUCCESS = 0,
    BIND_FAILED_REASON_NOT_FOUND_DEVICE = 1,
    BIND_FAILED_REASON_CANNOT_OPEN_SESSION = 2,
    BIND_FAILED_REASON_ELSE = 3,
};

enum class AuthType {
    AUTH_TYPE_CRE = 0,
    AUTH_TYPE_PIN,              // Input PIN code
    AUTH_TYPE_QR_CODE,          // Not used in the new protocol
    AUTH_TYPE_NFC,
    AUTH_TYPE_NO_INTER_ACTION,  // Not used in the new protocol
    AUTH_TYPE_IMPORT_AUTH_CODE, // Import PIN code
    AUTH_TYPE_PIN_ULTRASONIC,   // Ultrasonic PIN code
    AUTH_TYPE_UNKNOW,           // Not used in the new protocol
};

typedef struct DmBindFailInfo {
    int32_t bindTargetRes;
    int32_t callbackRes;
} DmBindFailInfo;

typedef struct DeviceContext {
    std::string client_name;
    std::string client_port;
    std::string callback_port;
    std::map<int32_t, std::string> discover_info; // key为index，value为udid
    std::vector<OnDeviceFoundParam> disc_info_detail;
    std::string bind_info;
    int32_t lastBindResult;
    int32_t lastBindStatus;
    std::vector<DmDeviceProfileInfoProto> device_profile_info;
    std::map<int32_t, std::string> trust_device_info; // key为index，value为udid
    DmDeviceInfoProto local_device_info;
    std::string uuid;
    int32_t userId;
    std::string accountId;
    int64_t tokenId;

    DeviceContext(const std::string& client_name, const std::string& client_port, const std::string& callback_port)
        : client_name(client_name), client_port(client_port), callback_port(callback_port)
    {}
    DeviceContext() = default;
} DeviceContext;

class DeviceManagerClient {
public:
    DeviceManagerClient(std::shared_ptr<Channel> channel) : api_stub_(DmAPIService::NewStub(channel)) {}

    int32_t SetPermission()
    {
        CommonRequest request;
        request.set_requestdata("{'permission': 'full'}");

        CommonReply reply;
        ClientContext context;

        Status status = api_stub_->SetDMAccessPermissionAndInitDM(&context, request, &reply);

        if (status.ok()) {
            std::cout << "SetPermission success: " << reply.replydata() << std::endl;
        } else {
            std::cout << "SetPermission failed: " << status.error_message() << ", reply: " << reply.replydata()
                      << std::endl;
        }
        return status.ok() ? 0 : -1;
    }

    int32_t StartDiscovery()
    {
        StartDiscoveringParam request;
        request.set_pkgname("com.ohos.dmtest");

        // 添加回调地址参数
        auto& params = *request.mutable_discoverparam();
        params["1"] = "2";

        // 添加过滤选项
        auto& filters = *request.mutable_filteroptions();
        // filters["type"] = "smart_home";
        // filters["version"] = "2.0+";

        CommonReply reply;
        ClientContext context;

        Status status = api_stub_->StartDiscovering(&context, request, &reply);

        if (status.ok()) {
            std::cout << "StartDiscovery success: " << reply.replydata() << std::endl;
            return 0;
        } else {
            std::cout << "StartDiscovery failed: " << status.error_message() << ", reply: " << reply.replydata()
                      << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t StopDiscovery()
    {
        StopDiscoveringParam request;
        request.set_pkgname("com.ohos.dmtest");

        CommonReply reply;
        ClientContext context;

        Status status = api_stub_->StopDiscovering(&context, request, &reply);

        if (status.ok()) {
            std::cout << "StopDiscovery success: " << reply.replydata() << std::endl;
            return 0;
        } else {
            std::cout << "StopDiscovery failed: " << status.error_message() << ", reply: " << reply.replydata()
                      << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t BindTarget(int32_t index, int32_t authType, const std::string &extra)
    {
        BindTargetParam request;
        request.set_pkgname("DM_AUTOMATICAL_TEST");
        auto& params = *request.mutable_bindparam();
        params["bindLevel"] = "3";
        params["AUTH_TYPE"] = std::to_string(authType);

        std::unordered_map<std::string, std::string> map = ParseExtra(extra);
        if (map.count("ultrasonicSide")) {
            int32_t direction = std::stoi(map["ultrasonicSide"]);
            params["ultrasonicSide"] = direction;
        }

        request.set_bindindex(index);

        CommonReply reply;
        ClientContext context;

        Status status = api_stub_->BindTarget(&context, request, &reply);

        if (status.ok()) {
            std::cout << "BindTarget success: " << reply.replydata() << std::endl;
            return 0;
        }
        std::cout << "BindTarget failed: " << status.error_message() << ", reply: " << reply.replydata()
                      << std::endl;
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t UnbindDevice(const std::string &udidhash)
    {
        UnBindDeviceParam request;
        request.set_deviceid(udidhash);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->UnBindDevice(&context, request, &reply);
        if (status.ok()) {
            std::cout << "UnbindDevice success: " << reply.replydata() << std::endl;
            return 0;
        } else {
            std::cout << "UnbindDevice failed: " << status.error_message() << ", reply: " << reply.replydata()
                      << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t ImportAuthCode(int32_t authCode)
    {
        ImportAuthCodeParam request;
        CommonReply reply;
        request.set_authcode(authCode);
        ClientContext context;
        Status status = api_stub_->ImportAuthCode(&context, request, &reply);
        if (status.ok()) {
            std::cout << "ImportAuthCode success: " << reply.replydata() << std::endl;
            return 0;
        } else {
            std::cout << "ImportAuthCode failed: " << status.error_message() << ", reply: " << reply.replydata()
                      << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t GetTrustedDeviceList(GetTrustedDeviceListParam &deviceMap)
    {
        CommonRequest request;
        GetTrustedDeviceListParam reply;
        ClientContext context;
        Status status = api_stub_->GetTrustedDeviceList(&context, request, &reply);
        if (status.ok()) {
            std::cout << "GetTrustedDeviceList success." << std::endl;
            deviceMap = reply;
            return 0;
        } else {
            std::cout << "GetTrustedDeviceList failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t GetUdidByNetworkId(const std::string &pkgName, const std::string &networkId, std::string &udid)
    {
        GetUdidByNetworkIdRequest request;
        request.set_pkgname(pkgName);
        request.set_networkid(networkId);
        GetUdidByNetworkIdReply reply;
        ClientContext context;
        Status status = api_stub_->GetUdidByNetworkId(&context, request, &reply);
        if (status.ok()) {
            std::cout << "GetUdidByNetworkId success." << std::endl;
            udid = reply.udid();
            return 0;
        } else {
            std::cout << "GetUdidByNetworkId failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t GetUuidByNetworkId(const std::string &pkgName, const std::string &networkId, std::string &uuid)
    {
        GetUuidByNetworkIdRequest request;
        request.set_pkgname(pkgName);
        request.set_networkid(networkId);
        GetUuidByNetworkIdReply reply;
        ClientContext context;
        Status status = api_stub_->GetUuidByNetworkId(&context, request, &reply);
        if (status.ok()) {
            std::cout << "GetUuidByNetworkId success." << std::endl;
            uuid = reply.uuid();
            return 0;
        } else {
            std::cout << "GetUuidByNetworkId failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t CheckSrcAccessControl(const DmAccessCallerParam &caller, const DmAccessCalleeParam &callee)
    {
        DmAccessParam request;
        auto callertmp = request.mutable_callerparam();
        *callertmp = caller;
        auto calleetmp = request.mutable_calleeparam();
        *calleetmp = callee;
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->CheckSrcAccessControl(&context, request, &reply);
        if (status.ok()) {
            std::cout << "CheckSrcAccessControl success." << std::endl;
        } else {
            std::cout << "CheckSrcAccessControl failed: " << status.error_message() << std::endl;
        }
        return status.ok() ? 0 : -1;
    }

    int32_t CheckSinkAccessControl(const DmAccessCallerParam &caller, const DmAccessCalleeParam &callee)
    {
        DmAccessParam request;
        auto callertmp = request.mutable_callerparam();
        *callertmp = caller;
        auto calleetmp = request.mutable_calleeparam();
        *calleetmp = callee;
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->CheckSinkAccessControl(&context, request, &reply);
        if (status.ok()) {
            std::cout << "CheckSinkAccessControl success." << std::endl;
        } else {
            std::cout << "CheckSinkAccessControl failed: " << status.error_message() << std::endl;
        }
        return status.ok() ? 0 : -1;
    }

    int32_t CheckSrcIsSameAccount(const DmAccessCallerParam &caller, const DmAccessCalleeParam &callee)
    {
        DmAccessParam request;
        auto callertmp = request.mutable_callerparam();
        *callertmp = caller;
        auto calleetmp = request.mutable_calleeparam();
        *calleetmp = callee;
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->CheckSrcIsSameAccount(&context, request, &reply);
        if (status.ok()) {
            std::cout << "CheckSrcIsSameAccount success." << std::endl;
        } else {
            std::cout << "CheckSrcIsSameAccount failed: " << status.error_message() << std::endl;
        }
        return status.ok() ? 0 : -1;
    }

    int32_t CheckSinkIsSameAccount(const DmAccessCallerParam &caller, const DmAccessCalleeParam &callee)
    {
        DmAccessParam request;
        auto callertmp = request.mutable_callerparam();
        *callertmp = caller;
        auto calleetmp = request.mutable_calleeparam();
        *calleetmp = callee;
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->CheckSinkIsSameAccount(&context, request, &reply);
        if (status.ok()) {
            std::cout << "CheckSinkIsSameAccount success." << std::endl;
        } else {
            std::cout << "CheckSinkIsSameAccount failed: " << status.error_message() << std::endl;
        }
        return status.ok() ? 0 : -1;
    }

    int32_t GetDeviceNetworkIdList(const std::string &bundleName, const NetworkIdQueryFilter &filter,
        std::vector<std::string> &networkIds)
    {
        GetDeviceNetworkIdListRequest request;
        request.set_bundlename(bundleName);
        *request.mutable_filter() = filter;
        GetDeviceNetworkIdListReply reply;
        ClientContext context;
        Status status = api_stub_->GetDeviceNetworkIdList(&context, request, &reply);
        if (status.ok()) {
            std::cout << "GetDeviceNetworkIdList success." << std::endl;
            for (const auto &id : reply.networkids()) {
                networkIds.push_back(id);
            }
            return 0;
        } else {
            std::cout << "GetDeviceNetworkIdList failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t RestoreLocalDeviceName(const std::string &pkgName)
    {
        RestoreLocalDeviceNameParam request;
        request.set_pkgname(pkgName);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->RestoreLocalDeviceName(&context, request, &reply);
        if (status.ok()) {
            std::cout << "RestoreLocalDeviceName success." << std::endl;
            return 0;
        } else {
            std::cout << "RestoreLocalDeviceName failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t GetLocalServiceInfoByBundleNameAndPinExchangeType(const std::string &bundleName, int32_t pinExchangeType,
        DMLocalServiceInfoProto &info)
    {
        LocalServiceInfoRequest request;
        request.set_bundlename(bundleName);
        request.set_pinexchangetype(pinExchangeType);
        LocalServiceInfoReply reply;
        ClientContext context;
        Status status = api_stub_->GetLocalServiceInfoByBundleNameAndPinExchangeType(&context, request, &reply);
        if (status.ok()) {
            std::cout << "GetLocalServiceInfoByBundleNameAndPinExchangeType success." << std::endl;
            info = reply.info();
            return 0;
        } else {
            std::cout << "GetLocalServiceInfoByBundleNameAndPinExchangeType failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t SetLocalDeviceName(const std::string &pkgName, const std::string &deviceName)
    {
        SetLocalDeviceNameParam request;
        request.set_pkgname(pkgName);
        request.set_devicename(deviceName);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->SetLocalDeviceName(&context, request, &reply);
        if (status.ok()) {
            std::cout << "SetLocalDeviceName success." << std::endl;
            return 0;
        } else {
            std::cout << "SetLocalDeviceName failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t SetRemoteDeviceName(const std::string &pkgName, const std::string &deviceId, const std::string &deviceName)
    {
        SetRemoteDeviceNameParam request;
        request.set_pkgname(pkgName);
        request.set_deviceid(deviceId);
        request.set_devicename(deviceName);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->SetRemoteDeviceName(&context, request, &reply);
        if (status.ok()) {
            std::cout << "SetRemoteDeviceName success." << std::endl;
            return 0;
        } else {
            std::cout << "SetRemoteDeviceName failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t RegisterPinHolderCallback(const std::string &pkgName)
    {
        RegisterPinHolderCallbackParam request;
        request.set_pkgname(pkgName);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->RegisterPinHolderCallback(&context, request, &reply);
        if (status.ok()) {
            std::cout << "RegisterPinHolderCallback success." << std::endl;
            return 0;
        } else {
            std::cout << "RegisterPinHolderCallback failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t UnRegisterPinHolderCallback(const std::string &pkgName)
    {
        RegisterPinHolderCallbackParam request;
        request.set_pkgname(pkgName);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->UnRegisterPinHolderCallback(&context, request, &reply);
        if (status.ok()) {
            std::cout << "UnRegisterPinHolderCallback success." << std::endl;
            return 0;
        } else {
            std::cout << "UnRegisterPinHolderCallback failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t GetLocalDisplayDeviceName(const std::string &pkgName, int32_t maxNameLength, std::string &displayName)
    {
        GetLocalDisplayDeviceNameRequest request;
        request.set_pkgname(pkgName);
        request.set_maxnamelength(maxNameLength);
        GetLocalDisplayDeviceNameReply reply;
        ClientContext context;
        Status status = api_stub_->GetLocalDisplayDeviceName(&context, request, &reply);
        if (status.ok()) {
            std::cout << "GetLocalDisplayDeviceName success." << std::endl;
            displayName = reply.displayname();
            return 0;
        } else {
            std::cout << "GetLocalDisplayDeviceName failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t RegisterLocalServiceInfo(const DMLocalServiceInfoProto &info)
    {
        LocalServiceInfoReply request;
        auto infotmp = request.mutable_info();
        *infotmp = info;
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->RegisterLocalServiceInfo(&context, request, &reply);
        if (status.ok()) {
            std::cout << "RegisterLocalServiceInfo success." << std::endl;
            return 0;
        } else {
            std::cout << "RegisterLocalServiceInfo failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t UpdateLocalServiceInfo(const DMLocalServiceInfoProto &info)
    {
        LocalServiceInfoReply request;
        auto infotmp = request.mutable_info();
        *infotmp = info;
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->UpdateLocalServiceInfo(&context, request, &reply);
        if (status.ok()) {
            std::cout << "UpdateLocalServiceInfo success." << std::endl;
            return 0;
        } else {
            std::cout << "UpdateLocalServiceInfo failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t UnRegisterLocalServiceInfo(const std::string &bundleName, int32_t pinExchangeType)
    {
        LocalServiceInfoRequest request;
        request.set_bundlename(bundleName);
        request.set_pinexchangetype(pinExchangeType);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->UnRegisterLocalServiceInfo(&context, request, &reply);
        if (status.ok()) {
            std::cout << "UpdateLocalServiceInfo success." << std::endl;
            return 0;
        } else {
            std::cout << "UpdateLocalServiceInfo failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t ExportAuthCode(std::string &authCode)
    {
        CommonRequest request;
        ExportAuthCodeReply reply;
        ClientContext context;
        Status status = api_stub_->ExportAuthCode(&context, request, &reply);
        if (status.ok()) {
            std::cout << "ExportAuthCode success." << std::endl;
            authCode = reply.authcode();
            return 0;
        } else {
            std::cout << "ExportAuthCode failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t GetNetworkTypeByNetworkId(const std::string &pkgName, const std::string &networkId, int32_t &networkType)
    {
        GetNetworkTypeByNetworkIdRequest request;
        request.set_pkgname(pkgName);
        request.set_networkid(networkId);
        GetNetworkTypeByNetworkIdReply reply;
        ClientContext context;
        Status status = api_stub_->GetNetworkTypeByNetworkId(&context, request, &reply);
        if (status.ok()) {
            std::cout << "GetNetworkTypeByNetworkId success." << std::endl;
            networkType = reply.networktype();
            return 0;
        } else {
            std::cout << "GetNetworkTypeByNetworkId failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t GetDeviceType(const std::string &pkgName, const std::string &networkId, int32_t &deviceType)
    {
        GetDeviceTypeRequest request;
        request.set_pkgname(pkgName);
        request.set_networkid(networkId);
        GetDeviceTypeReply reply;
        ClientContext context;
        Status status = api_stub_->GetDeviceType(&context, request, &reply);
        if (status.ok()) {
            std::cout << "GetDeviceType success." << std::endl;
            deviceType = reply.devicetype();
            return 0;
        } else {
            std::cout << "GetDeviceType failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t GetDeviceName(const std::string &pkgName, const std::string &networkId, std::string &deviceName)
    {
        GetDeviceNameRequest request;
        request.set_pkgname(pkgName);
        request.set_networkid(networkId);
        GetDeviceNameReply reply;
        ClientContext context;
        Status status = api_stub_->GetDeviceName(&context, request, &reply);
        if (status.ok()) {
            std::cout << "GetDeviceName success." << std::endl;
            deviceName = reply.devicename();
            return 0;
        } else {
            std::cout << "GetDeviceName failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t GetLocalDeviceName(std::string &deviceName)
    {
        CommonRequest request;
        GetLocalDeviceNameReply reply;
        ClientContext context;
        Status status = api_stub_->GetLocalDeviceName(&context, request, &reply);
        if (status.ok()) {
            std::cout << "GetLocalDeviceName success." << std::endl;
            deviceName = reply.devicename();
            return 0;
        } else {
            std::cout << "GetLocalDeviceName failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t GetLocalDeviceInfo(const std::string &pkgName, DmDeviceInfoProto &infoProto)
    {
        GetLocalDeviceInfoRequest request;
        request.set_pkgname(pkgName);
        GetLocalDeviceInfoReply reply;
        ClientContext context;
        Status status = api_stub_->GetLocalDeviceInfo(&context, request, &reply);
        if (status.ok()) {
            std::cout << "GetLocalDeviceInfo success." << std::endl;
            infoProto = reply.info();
            return 0;
        } else {
            std::cout << "GetLocalDeviceInfo failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t GetDeviceInfo(const std::string &pkgName, const std::string &networkId, DmDeviceInfoProto &infoProto)
    {
        GetDeviceInfoRequest request;
        request.set_pkgname(pkgName);
        request.set_networkid(networkId);
        GetDeviceInfoReply reply;
        ClientContext context;
        Status status = api_stub_->GetDeviceInfo(&context, request, &reply);
        if (status.ok()) {
            std::cout << "GetDeviceInfo success." << std::endl;
            infoProto = reply.info();
            return 0;
        } else {
            std::cout << "GetDeviceInfo failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t GetAvailableDeviceList(const std::string &pkgName, std::vector<DmDeviceBasicInfoProto> &deviceList)
    {
        GetAvailableDeviceListRequest request;
        request.set_pkgname(pkgName);
        GetAvailableDeviceListReply reply;
        ClientContext context;
        Status status = api_stub_->GetAvailableDeviceList(&context, request, &reply);
        if (status.ok()) {
            std::cout << "GetAvailableDeviceList success." << std::endl;
            for (int i = 0; i < reply.infos_size(); ++i) {
                deviceList.push_back(reply.infos(i));
            }
            return 0;
        } else {
            std::cout << "GetAvailableDeviceList failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t CreatePinHolder(const std::string &pkgName, int32_t index, DmPinTypeProto pinType,
        const std::string &payLoad)
    {
        PinHolderRequest request;
        request.set_pkgname(pkgName);
        request.set_index(index);
        request.set_pintype(pinType);
        request.set_payload(payLoad);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->CreatePinHolder(&context, request, &reply);
        if (status.ok()) {
            std::cout << "CreatePinHolder success." << std::endl;
            return 0;
        } else {
            std::cout << "CreatePinHolder failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t DestroyPinHolder(const std::string &pkgName, int32_t index, DmPinTypeProto pinType,
        const std::string &payLoad)
    {
        PinHolderRequest request;
        request.set_pkgname(pkgName);
        request.set_index(index);
        request.set_pintype(pinType);
        request.set_payload(payLoad);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->DestroyPinHolder(&context, request, &reply);
        if (status.ok()) {
            std::cout << "DestroyPinHolder success." << std::endl;
            return 0;
        } else {
            std::cout << "DestroyPinHolder failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t NotifyEvent(const std::string &pkgName, int32_t eventId, const std::string &event)
    {
        NotifyEventRequest request;
        request.set_pkgname(pkgName);
        request.set_eventid(eventId);
        request.set_event(event);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->NotifyEvent(&context, request, &reply);
        if (status.ok()) {
            std::cout << "NotifyEvent success." << std::endl;
            return 0;
        } else {
            std::cout << "NotifyEvent failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t GetEncryptedUuidByNetworkId(const std::string &pkgName, const std::string &networkId, std::string &uuid)
    {
        GetEncryptedUuidByNetworkIdRequest request;
        request.set_pkgname(pkgName);
        request.set_networkid(networkId);
        GetEncryptedUuidByNetworkIdReply reply;
        ClientContext context;
        Status status = api_stub_->GetEncryptedUuidByNetworkId(&context, request, &reply);
        if (status.ok()) {
            std::cout << "GetEncryptedUuidByNetworkId success." << std::endl;
            uuid = reply.uuid();
            return 0;
        } else {
            std::cout << "GetEncryptedUuidByNetworkId failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t GenerateEncryptedUuid(const std::string &pkgName, const std::string &uuid, const std::string &appId,
        std::string &encryptedUuid)
    {
        GenerateEncryptedUuidRequest request;
        request.set_pkgname(pkgName);
        request.set_uuid(uuid);
        request.set_appid(appId);
        GenerateEncryptedUuidReply reply;
        ClientContext context;
        Status status = api_stub_->GenerateEncryptedUuid(&context, request, &reply);
        if (status.ok()) {
            std::cout << "GenerateEncryptedUuid success." << std::endl;
            encryptedUuid = reply.encrypteduuid();
            return 0;
        } else {
            std::cout << "GenerateEncryptedUuid failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t RegisterAuthenticationType(const std::string &pkgName, const std::map<std::string, std::string> &authParam)
    {
        RegisterAuthenticationTypeRequest request;
        request.set_pkgname(pkgName);
        for (const auto &[key, value] : authParam) {
            (*request.mutable_authparam())[key] = value;
        }
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->RegisterAuthenticationType(&context, request, &reply);
        if (status.ok()) {
            std::cout << "RegisterAuthenticationType success." << std::endl;
            return 0;
        } else {
            std::cout << "RegisterAuthenticationType failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t GetAllTrustedDeviceList(const std::string &pkgName, const std::string &extra, std::vector<DmDeviceInfoProto> &deviceMap)
    {
        GetAllTrustedDeviceListRequest request;
        request.set_pkgname(pkgName);
        request.set_extra(extra);
        GetAllTrustedDeviceListReply reply;
        ClientContext context;
        Status status = api_stub_->GetAllTrustedDeviceList(&context, request, &reply);
        if (status.ok()) {
            std::cout << "GetAllTrustedDeviceList success." << std::endl;
            auto deviceInfos = reply.infos();
            for (const auto &device : deviceInfos) {
                deviceMap.push_back(device);
            }
            return 0;
        } else {
            std::cout << "GetAllTrustedDeviceList failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t GetDeviceScreenStatus(const std::string &pkgName, const std::string &networkId, int32_t &screenStatus)
    {
        GetDeviceScreenStatusRequest request;
        request.set_pkgname(pkgName);
        request.set_networkid(networkId);
        GetDeviceScreenStatusReply reply;
        ClientContext context;
        Status status = api_stub_->GetDeviceScreenStatus(&context, request, &reply);
        if (status.ok()) {
            std::cout << "GetDeviceScreenStatus success." << std::endl;
            screenStatus = reply.screenstatus();
            return 0;
        } else {
            std::cout << "GetDeviceScreenStatus failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t StopAuthenticateDevice(const std::string &pkgName)
    {
        StopAuthenticateDeviceRequest request;
        request.set_pkgname(pkgName);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->StopAuthenticateDevice(&context, request, &reply);
        if (status.ok()) {
            std::cout << "StopAuthenticateDevice success." << std::endl;
            return 0;
        } else {
            std::cout << "StopAuthenticateDevice failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t GetNetworkIdByUdid(const std::string &pkgName, const std::string &udid, std::string &networkId)
    {
        GetNetworkIdByUdidRequest request;
        request.set_pkgname(pkgName);
        request.set_udid(udid);
        GetNetworkIdByUdidReply reply;
        ClientContext context;
        Status status = api_stub_->GetNetworkIdByUdid(&context, request, &reply);
        if (status.ok()) {
            std::cout << "GetNetworkIdByUdid success." << std::endl;
            networkId = reply.networkid();
            return 0;
        } else {
            std::cout << "GetNetworkIdByUdid failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t RegisterCredentialAuthStatusCallback(const std::string &pkgName)
    {
        RegisterCallbackRequest request;
        request.set_pkgname(pkgName);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->RegisterCredentialAuthStatusCallback(&context, request, &reply);
        if (status.ok()) {
            std::cout << "RegisterCredentialAuthStatusCallback success." << std::endl;
            return 0;
        } else {
            std::cout << "RegisterCredentialAuthStatusCallback failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t UnRegisterCredentialAuthStatusCallback(const std::string &pkgName)
    {
        RegisterCallbackRequest request;
        request.set_pkgname(pkgName);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->UnRegisterCredentialAuthStatusCallback(&context, request, &reply);
        if (status.ok()) {
            std::cout << "UnRegisterCredentialAuthStatusCallback success." << std::endl;
            return 0;
        } else {
            std::cout << "UnRegisterCredentialAuthStatusCallback failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t RegisterSinkBindCallback(const std::string &pkgName)
    {
        RegisterCallbackRequest request;
        request.set_pkgname(pkgName);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->RegisterSinkBindCallback(&context, request, &reply);
        if (status.ok()) {
            std::cout << "RegisterSinkBindCallback success." << std::endl;
            return 0;
        } else {
            std::cout << "RegisterSinkBindCallback failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t UnRegisterSinkBindCallback(const std::string &pkgName)
    {
        RegisterCallbackRequest request;
        request.set_pkgname(pkgName);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->UnRegisterSinkBindCallback(&context, request, &reply);
        if (status.ok()) {
            std::cout << "UnRegisterSinkBindCallback success." << std::endl;
            return 0;
        } else {
            std::cout << "UnRegisterSinkBindCallback failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t RegisterDeviceScreenStatusCallback(const std::string &pkgName)
    {
        RegisterCallbackRequest request;
        request.set_pkgname(pkgName);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->RegisterDeviceScreenStatusCallback(&context, request, &reply);
        if (status.ok()) {
            std::cout << "RegisterDeviceScreenStatusCallback success." << std::endl;
            return 0;
        } else {
            std::cout << "RegisterDeviceScreenStatusCallback failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t UnRegisterDeviceScreenStatusCallback(const std::string &pkgName)
    {
        RegisterCallbackRequest request;
        request.set_pkgname(pkgName);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->UnRegisterDeviceScreenStatusCallback(&context, request, &reply);
        if (status.ok()) {
            std::cout << "UnRegisterDeviceScreenStatusCallback success." << std::endl;
            return 0;
        } else {
            std::cout << "UnRegisterDeviceScreenStatusCallback failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t GetDeviceProfileInfoList(const std::string &pkgName, const DmDeviceProfileInfoFilterOptionsProto &filter)
    {
        GetDeviceProfileInfoListRequest request;
        request.set_pkgname(pkgName);
        *request.mutable_filter() = filter;
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->GetDeviceProfileInfoList(&context, request, &reply);
        if (status.ok()) {
            std::cout << "GetDeviceProfileInfoList success." << std::endl;
            return 0;
        } else {
            std::cout << "GetDeviceProfileInfoList failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t GetDeviceIconInfo(const std::string &pkgName, const DmDeviceIconInfoFilterOptionsProto &filter)
    {
        GetDeviceIconInfoRequest request;
        request.set_pkgname(pkgName);
        *request.mutable_filter() = filter;
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->GetDeviceIconInfo(&context, request, &reply);
        if (status.ok()) {
            std::cout << "GetDeviceIconInfo success." << std::endl;
            return 0;
        } else {
            std::cout << "GetDeviceIconInfo failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t PutDeviceProfileInfoList(const std::string &pkgName, const std::vector<DmDeviceProfileInfoProto> &filter)
    {
        PutDeviceProfileInfoListRequest request;
        request.set_pkgname(pkgName);
        *request.mutable_infos() = {filter.begin(), filter.end()};
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->PutDeviceProfileInfoList(&context, request, &reply);
        if (status.ok()) {
            std::cout << "PutDeviceProfileInfoList success." << std::endl;
            return 0;
        } else {
            std::cout << "PutDeviceProfileInfoList failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t RegisterDiscoveryCallback(const std::string &pkgName, const std::map<std::string, std::string> &discoverParam,
        const std::map<std::string, std::string> &filterOptions)
    {
        StartDiscoveringParam request;
        request.set_pkgname(pkgName);

        for (const auto &param : discoverParam) {
            (*request.mutable_discoverparam())[param.first] = param.second;
        }

        for (const auto &option : filterOptions) {
            (*request.mutable_filteroptions())[option.first] = option.second;
        }

        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->RegisterDiscoveryCallback(&context, request, &reply);
        if (status.ok()) {
            std::cout << "RegisterDiscoveryCallback success." << std::endl;
            return 0;
        } else {
            std::cout << "RegisterDiscoveryCallback failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t UnRegisterDiscoveryCallback(const std::string &pkgName)
    {
        UnRegisterDiscoveryCallbackRequest request;
        request.set_pkgname(pkgName);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->UnRegisterDiscoveryCallback(&context, request, &reply);
        if (status.ok()) {
            std::cout << "UnRegisterDiscoveryCallback success." << std::endl;
            return 0;
        } else {
            std::cout << "UnRegisterDiscoveryCallback failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t StartAdvertising(const std::string &pkgName, const std::map<std::string, std::string> &advertiseParam)
    {
        StartAdvertisingParam request;
        request.set_pkgname(pkgName);
        for (const auto &option : advertiseParam) {
            (*request.mutable_advertiseparam())[option.first] = option.second;
        }
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->StartAdvertising(&context, request, &reply);
        if (status.ok()) {
            std::cout << "StartAdvertising success." << std::endl;
            return 0;
        } else {
            std::cout << "StartAdvertising failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t StopAdvertising(const std::string &pkgName, const std::map<std::string, std::string> &advertiseParam)
    {
        StopAdvertisingParam request;
        request.set_pkgname(pkgName);
        for (const auto &option : advertiseParam) {
            (*request.mutable_advertiseparam())[option.first] = option.second;
        }
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->StopAdvertising(&context, request, &reply);
        if (status.ok()) {
            std::cout << "StopAdvertising success." << std::endl;
            return 0;
        } else {
            std::cout << "StopAdvertising failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t GetDeviceSecurityLevel(const std::string &pkgName, const std::string &networkId, int32_t &securityLevel)
    {
        GetDeviceSecurityLevelRequest request;
        request.set_pkgname(pkgName);
        request.set_networkid(networkId);
        GetDeviceSecurityLevelReply reply;
        ClientContext context;
        Status status = api_stub_->GetDeviceSecurityLevel(&context, request, &reply);
        if (status.ok()) {
            std::cout << "GetDeviceSecurityLevel success." << std::endl;
            securityLevel = reply.securitylevel();
            return 0;
        } else {
            std::cout << "GetDeviceSecurityLevel failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t IsSameAccount(const std::string &networkId)
    {
        IsSameAccountRequest request;
        request.set_networkid(networkId);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->IsSameAccount(&context, request, &reply);
        if (status.ok()) {
            std::cout << "IsSameAccount success." << std::endl;
        } else {
            std::cout << "IsSameAccount failed: " << status.error_message() << std::endl;
        }
        return status.ok() ? 0 : -1;
    }

    int32_t CheckAccessControl(const DmAccessCallerParam &caller, const DmAccessCalleeParam &callee)
    {
        DmAccessParam request;
        auto callertmp = request.mutable_callerparam();
        *callertmp = caller;
        auto calleetmp = request.mutable_calleeparam();
        *calleetmp = callee;
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->CheckAccessControl(&context, request, &reply);
        if (status.ok()) {
            std::cout << "CheckAccessControl success." << std::endl;
        } else {
            std::cout << "CheckAccessControl failed: " << status.error_message() << std::endl;
        }
        return status.ok() ? 0 : -1;
    }

    int32_t CheckIsSameAccount(const DmAccessCallerParam &caller, const DmAccessCalleeParam &callee)
    {
        DmAccessParam request;
        auto callertmp = request.mutable_callerparam();
        *callertmp = caller;
        auto calleetmp = request.mutable_calleeparam();
        *calleetmp = callee;
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->CheckIsSameAccount(&context, request, &reply);
        if (status.ok()) {
            std::cout << "CheckIsSameAccount success." << std::endl;
        } else {
            std::cout << "CheckIsSameAccount failed: " << status.error_message() << std::endl;
        }
        return status.ok() ? 0 : -1;
    }

    int32_t GetErrCode(int32_t errCode)
    {
        GetErrCodeParam request;
        request.set_errcode(errCode);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->GetErrCode(&context, request, &reply);
        if (status.ok()) {
            std::cout << "GetErrCode success." << std::endl;
            return 0;
        } else {
            std::cout << "GetErrCode failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t ShiftLNNGear(const std::string &pkgName)
    {
        ShiftLNNGearRequest request;
        request.set_pkgname(pkgName);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->ShiftLNNGear(&context, request, &reply);
        if (status.ok()) {
            std::cout << "ShiftLNNGear success." << std::endl;
            return 0;
        } else {
            std::cout << "ShiftLNNGear failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t SetDnPolicy(const std::string &pkgName, const std::map<std::string, std::string> &policy)
    {
        SetDnPolicyParam request;
        request.set_pkgname(pkgName);
        for (const auto &item : policy) {
            (*request.mutable_policy())[item.first] = item.second;
        }
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->SetDnPolicy(&context, request, &reply);
        if (status.ok()) {
            std::cout << "SetDnPolicy success." << std::endl;
            return 0;
        } else {
            std::cout << "SetDnPolicy failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t UnbindTarget(const std::string &pkgName, PeerTargetIdProto targetId, std::map<std::string, std::string> &unbindParam)
    {
        UnbindTargetRequest request;
        request.set_pkgname(pkgName);
        *request.mutable_targetid() = targetId;
        for (const auto &item : unbindParam) {
            (*request.mutable_unbindparam())[item.first] = item.second;
        }
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->UnbindTarget(&context, request, &reply);
        if (status.ok()) {
            std::cout << "UnbindTarget success." << std::endl;
            return 0;
        } else {
            std::cout << "UnbindTarget failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t RegDevTrustChangeCallback(const std::string &pkgName)
    {
        RegDevTrustChangeCallbackRequest request;
        request.set_pkgname(pkgName);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->RegDevTrustChangeCallback(&context, request, &reply);
        if (status.ok()) {
            std::cout << "RegDevTrustChangeCallback success." << std::endl;
            return 0;
        } else {
            std::cout << "RegDevTrustChangeCallback failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t DpAclAdd(int64_t accessControlId, const std::string &udid, int32_t bindType)
    {
        DpAclAddRequest request;
        request.set_accesscontrolid(accessControlId);
        request.set_udid(udid);
        request.set_bindtype(bindType);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->DpAclAdd(&context, request, &reply);
        if (status.ok()) {
            std::cout << "DpAclAdd success." << std::endl;
            return 0;
        } else {
            std::cout << "DpAclAdd failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t ChangeProcessName(const std::string &processName)
    {
        ChangeProcessNameRequest request;
        request.set_processname(processName);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->ChangeProcessName(&context, request, &reply);
        if (status.ok()) {
            std::cout << "ChangeProcessName success." << std::endl;
            return 0;
        } else {
            std::cout << "ChangeProcessName failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t NotifySinkGetPinCode(int32_t &pinCode)
    {
        CommonRequest request;
        SinkPinCode reply;
        ClientContext context;
        Status status = api_stub_->NotifySinkGetPinCode(&context, request, &reply);
        if (status.ok()) {
            std::cout << "NotifySinkGetPinCode success." << std::endl;
            std::cout << "Received PIN code: " << reply.pincode() << std::endl;
            pinCode = reply.pincode();
            return 0;
        } else {
            std::cout << "NotifySinkGetPinCode failed: " << status.error_message() << std::endl;
            pinCode = -1;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t GetCurrentUserIdAndAccountIdAndTokenId(const std::string &pkgName, int32_t &userId, std::string &accountId,
        int64_t &tokenId)
    {
        GetCurrentUserIdAndAccountIdAndTokenIdRequest request;
        request.set_pkgname(pkgName);
        GetCurrentUserIdAndAccountIdAndTokenIdReply reply;
        ClientContext context;
        Status status = api_stub_->GetCurrentUserIdAndAccountIdAndTokenId(&context, request, &reply);
        if (status.ok()) {
            std::cout << "GetCurrentUserIdAndAccountIdAndTokenId success." << std::endl;
            userId = reply.userid();
            accountId = reply.accountid();
            tokenId = reply.tokenid();
            return 0;
        } else {
            std::cout << "GetCurrentUserIdAndAccountIdAndTokenId failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

     int32_t RequestCredentialret(const std::string &pkgName, std::string &returnJsonStr)
     {
        RequestCredentialRequest request;
        request.set_pkgname(pkgName);
        request.set_reqjsonstr(returnJsonStr);
        ReplyCredentialReply reply;
        ClientContext context;
        Status status = api_stub_->RequestCredentialret(&context, request, &reply);
        if (status.ok()) {
            std::cout << "RequestCredential success." << std::endl;
            returnJsonStr = reply.returnjsonstr();
            return 0;
        } else {
            std::cout << "RequestCredential failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
     }
     int32_t CheckCredentialret(const std::string &pkgName, const std::string &reqJsonStr, std::string &returnJsonStr)
        {
            ImportCredentialSecRequest request;
            request.set_pkgname(pkgName);
            request.set_reqjsonstr(reqJsonStr);
            request.set_returnjsonstr(returnJsonStr);
            ReplyCredentialReply reply;
            ClientContext context;
            Status status = api_stub_->CheckCredential(&context, request, &reply);
            if (status.ok()) {
                std::cout << "CheckCredential success." << std::endl;
                returnJsonStr = reply.returnjsonstr();
                return 0;
            } else {
                std::cout << "CheckCredential failed: " << status.error_message() << std::endl;
            }
            int32_t ret_value = ParseErrorMessage(status.error_message());
            return ret_value;
        }
     int32_t ImportCredentialret(const std::string &pkgName, const std::string &reqJsonStr, std::string &returnJsonStr)
     {
        ImportCredentialSecRequest request;
        request.set_pkgname(pkgName);
        request.set_reqjsonstr(reqJsonStr);
        request.set_returnjsonstr(returnJsonStr);
        ReplyCredentialReply reply;
        ClientContext context;
        Status status = api_stub_->ImportCredentialret(&context, request, &reply);
        if (status.ok()) {
            std::cout << "ImportCredential success." << std::endl;
            returnJsonStr = reply.returnjsonstr();
            return 0;
        } else {
            std::cout << "ImportCredential failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
     }
     int32_t DeleteCredentialret(const std::string &pkgName, const std::string &reqJsonStr, std::string &returnJsonStr)
     {
        ImportCredentialSecRequest request;
        request.set_pkgname(pkgName);
        request.set_reqjsonstr(reqJsonStr);
        request.set_returnjsonstr(returnJsonStr);
        ReplyCredentialReply reply;
        ClientContext context;
        Status status = api_stub_->DeleteCredentialret(&context, request, &reply);
        if (status.ok()) {
            std::cout << "DeleteCredential success." << std::endl;
            returnJsonStr = reply.returnjsonstr();
            return 0;
        } else {
            std::cout << "DeleteCredential failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
     }
     int32_t CheckAPIAccessPermission()
     {
        CommonRequest request;
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->CheckAPIAccessPermission(&context, request, &reply);
        if (status.ok()) {
            std::cout << "CheckAPIAccessPermission success: " << reply.replydata() << std::endl;
            return 0;
        } else {
            std::cout << "CheckAPIAccessPermission failed: " << status.error_message() << ", reply: " << reply.replydata()
                      << std::endl;
        }
        return status.ok() ? 0 : -1;
     }
     int32_t CheckNewAPIAccessPermission()
     {
         CommonRequest request;
         CommonReply reply;
         ClientContext context;
         Status status = api_stub_->CheckNewAPIAccessPermission(&context, request, &reply);
         if (status.ok()) {
             std::cout << "CheckNewAPIAccessPermission success: " << reply.replydata() << std::endl;
             return 0;
         } else {
             std::cout << "CheckNewAPIAccessPermission failed: " << status.error_message() << ", reply: " << reply.replydata()
                       << std::endl;
         }
         return status.ok() ? 0 : -1;
     }

    int32_t InitTestDemo()
    {
        CommonRequest request;
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->InitTestDemo(&context, request, &reply);
        if (status.ok()) {
            std::cout << "InitTestDemo success: " << reply.replydata() << std::endl;
        } else {
            std::cout << "InitTestDemo failed: " << status.error_message() << ", reply: " << reply.replydata()
                      << std::endl;
        }
        return status.ok() ? 0 : -1;
    }

    int32_t ReleaseTestDemo()
    {
        CommonRequest request;
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->ReleaseTestDemo(&context, request, &reply);
        if (status.ok()) {
            std::cout << "ReleaseTestDemo success: " << reply.replydata() << std::endl;
        } else {
            std::cout << "ReleaseTestDemo failed: " << status.error_message() << ", reply: " << reply.replydata()
                      << std::endl;
        }
        return status.ok() ? 0 : -1;
    }

    int32_t GetUdidHash(const std::string &udid, std::string &udidHash)
    {
        GetUdidHashRequest request;
        request.set_udid(udid);
        GetUdidHashReply reply;
        ClientContext context;
        Status status = api_stub_->GetUdidHash(&context, request, &reply);
        if (status.ok()) {
            std::cout << "GetUdidHash success." << std::endl;
            udidHash = reply.udidhash();
        } else {
            std::cout << "GetUdidHash failed: " << status.error_message() << std::endl;
        }
        return status.ok() ? 0 : -1;
    }

    int32_t StopTest()
    {
        CommonRequest request;
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->TestStop(&context, request, &reply);
        if (status.ok()) {
            std::cout << "StopTest success: " << reply.replydata() << std::endl;
        } else {
            std::cout << "StopTest failed: " << status.error_message() << ", reply: " << reply.replydata() << std::endl;
        }
        return status.ok() ? 0 : -1;
    }

    int32_t InitDeviceManager(const std::string &pkgName)
    {
        CommonRequest request;
        request.set_requestdata(pkgName);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->InitDeviceManager(&context, request, &reply);
        if (status.ok()) {
            std::cout << "InitDeviceManager success." << std::endl;
            return 0;
        } else {
            std::cout << "InitDeviceManager failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t UnInitDeviceManager(const std::string &pkgName)
    {
        CommonRequest request;
        request.set_requestdata(pkgName);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->UnInitDeviceManager(&context, request, &reply);
        if (status.ok()) {
            std::cout << "UnInitDeviceManager success." << std::endl;
            return 0;
        } else {
            std::cout << "UnInitDeviceManager failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t RegisterDevStateCallback(const std::string &pkgName, const std::string &extra)
    {
        RegisterDevCallbackRequest request;
        request.set_pkgname(pkgName);
        request.set_extra(extra);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->RegisterDevStateCallback(&context, request, &reply);
        if (status.ok()) {
            std::cout << "RegisterDevStateCallback success." << std::endl;
            return 0;
        } else {
            std::cout << "RegisterDevStateCallback failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t UnRegisterDevStateCallback(const std::string &pkgName)
    {
        UnRegisterDevCallbackRequest request;
        request.set_pkgname(pkgName);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->UnRegisterDevStateCallback(&context, request, &reply);
        if (status.ok()) {
            std::cout << "UnRegisterDevStateCallback success." << std::endl;
            return 0;
        } else {
            std::cout << "UnRegisterDevStateCallback failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t RegisterDevStatusCallback(const std::string &pkgName, const std::string &extra)
    {
        RegisterDevCallbackRequest request;
        request.set_pkgname(pkgName);
        request.set_extra(extra);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->RegisterDevStatusCallback(&context, request, &reply);
        if (status.ok()) {
            std::cout << "RegisterDevStatusCallback success." << std::endl;
            return 0;
        } else {
            std::cout << "RegisterDevStatusCallback failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t UnRegisterDevStatusCallback(const std::string &pkgName)
    {
        UnRegisterDevCallbackRequest request;
        request.set_pkgname(pkgName);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->UnRegisterDevStatusCallback(&context, request, &reply);
        if (status.ok()) {
            std::cout << "UnRegisterDevStatusCallback success." << std::endl;
            return 0;
        } else {
            std::cout << "UnRegisterDevStatusCallback failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t RegisterDeviceManagerFaCallback(const std::string &pkgName)
    {
        CommonRequest request;
        request.set_requestdata(pkgName);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->RegisterDeviceManagerFaCallback(&context, request, &reply);
        if (status.ok()) {
            std::cout << "RegisterDeviceManagerFaCallback success." << std::endl;
            return 0;
        } else {
            std::cout << "RegisterDeviceManagerFaCallback failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t UnRegisterDeviceManagerFaCallback(const std::string &pkgName)
    {
        CommonRequest request;
        request.set_requestdata(pkgName);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->UnRegisterDeviceManagerFaCallback(&context, request, &reply);
        if (status.ok()) {
            std::cout << "UnRegisterDeviceManagerFaCallback success." << std::endl;
            return 0;
        } else {
            std::cout << "UnRegisterDeviceManagerFaCallback failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t SetUserOperation(const std::string &pkgName, int32_t action, const std::string &params)
    {
        SetUserOperationRequest request;
        request.set_pkgname(pkgName);
        request.set_action(action);
        request.set_params(params);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->SetUserOperation(&context, request, &reply);
        if (status.ok()) {
            std::cout << "SetUserOperation success." << std::endl;
            return 0;
        } else {
            std::cout << "SetUserOperation failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t RequestCredential(const std::string &pkgName, const std::string &reqJsonStr, std::string &returnJsonStr)
    {
        RequestCredentialRequest request;
        request.set_pkgname(pkgName);
        request.set_reqjsonstr(reqJsonStr);
        RequestCredentialReply reply;
        ClientContext context;
        Status status = api_stub_->RequestCredential(&context, request, &reply);
        if (status.ok()) {
            std::cout << "RequestCredential success." << std::endl;
            returnJsonStr = reply.returnjsonstr();
            return 0;
        } else {
            std::cout << "RequestCredential failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t ImportCredential(const std::string &pkgName, const std::string &credentialInfo)
    {
        ImportCredentialRequest request;
        request.set_pkgname(pkgName);
        request.set_credentialinfo(credentialInfo);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->ImportCredential(&context, request, &reply);
        if (status.ok()) {
            std::cout << "ImportCredential success." << std::endl;
            return 0;
        } else {
            std::cout << "ImportCredential failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }
    
    int32_t DeleteCredential(const std::string &pkgName, const std::string &deleteInfo)
    {
        DeleteCredentialRequest request;
        request.set_pkgname(pkgName);
        request.set_deleteinfo(deleteInfo);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->DeleteCredential(&context, request, &reply);
        if (status.ok()) {
            std::cout << "DeleteCredential success." << std::endl;
            return 0;
        } else {
            std::cout << "DeleteCredential failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t RegisterCredentialCallback(const std::string &pkgName)
    {
        CommonRequest request;
        request.set_requestdata(pkgName);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->RegisterCredentialCallback(&context, request, &reply);
        if (status.ok()) {
            std::cout << "RegisterCredentialCallback success." << std::endl;
            return 0;
        } else {
            std::cout << "RegisterCredentialCallback failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

    int32_t UnRegisterCredentialCallback(const std::string &pkgName)
    {
        CommonRequest request;
        request.set_requestdata(pkgName);
        CommonReply reply;
        ClientContext context;
        Status status = api_stub_->UnRegisterCredentialCallback(&context, request, &reply);
        if (status.ok()) {
            std::cout << "UnRegisterCredentialCallback success." << std::endl;
            return 0;
        } else {
            std::cout << "UnRegisterCredentialCallback failed: " << status.error_message() << std::endl;
        }
        int32_t ret_value = ParseErrorMessage(status.error_message());
        return ret_value;
    }

private:
    std::unique_ptr<DmAPIService::Stub> api_stub_;
    std::shared_ptr<Channel> channel_;
};

#endif // DEVICE_MANAGER_CLIENT_H
