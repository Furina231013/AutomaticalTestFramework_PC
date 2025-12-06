#include "callback_server.h"

#include <iostream>
#include <mutex>

ClientCallbackServiceImpl::ClientCallbackServiceImpl(
    const std::string& address, DeviceCallbackWaiter* waiter, const std::string& udid)
    : address_(address), waiter_(waiter), udid_(udid)
{}

grpc::Status ClientCallbackServiceImpl::OnDeviceFound(
    grpc::ServerContext* context, const OnDeviceFoundVec* request, CommonReply* reply)
{
    auto& env = GlobalEnvironment::instance();

    for (const auto& item : request->items()) {
        std::cout << "\n=== Client Received Device Found Callback ===" << std::endl;
        std::cout << "Device ID: " << item.deviceid() << std::endl;
        std::cout << "Device Index: " << item.index() << std::endl;
        {
            std::lock_guard<std::mutex> lock(env.context_mutex());
            env.context()[udid_].discover_info[item.index()] = item.deviceid();
            env.context()[udid_].disc_info_detail.push_back(item);
        }
    }

    if (waiter_) {
        waiter_->handle_callback(CallbackType::DEVICE_FOUND);
    }

    reply->set_replydata("discover Device info received by client");
    return grpc::Status::OK;
}

grpc::Status ClientCallbackServiceImpl::OnBindResult(
    grpc::ServerContext* context, const OnBindResultParam* request, CommonReply* reply)
{
    std::cout << "\n=== Client Received Bind Result Callback ===" << std::endl;
    std::cout << "Bind Result: " << request->result() << ", Status: " << request->status() << std::endl;

    if (waiter_) {
        if (request->status() == 8 && request->result() == 0) {
            std::cout << "Show Confirm Dialog Success" << std::endl;
            waiter_->handle_callback(CallbackType::BIND_SHOW_CONFIRM_DIALOG);
        }
    }

    {
        auto& env = GlobalEnvironment::instance();
        std::lock_guard<std::mutex> lock(env.context_mutex());
        env.context()[udid_].lastBindResult = request->result();
        env.context()[udid_].lastBindStatus = request->status();
    }

    reply->set_replydata("bind result received by client");
    return grpc::Status::OK;
}

grpc::Status ClientCallbackServiceImpl::OnSetLocalDeviceNameResult(
    grpc::ServerContext* context, const OnSetLocalDeviceNameResultParam* request, CommonReply* reply)
{
    std::cout << "\n=== Client Received Set Local Device Name Result Callback ===" << std::endl;

    if (waiter_) {
        waiter_->handle_callback(CallbackType::SET_LOCAL_DEVICE_NAME_RESULT);
    }

    reply->set_replydata("set local device name result received by client");
    return grpc::Status::OK;
}

grpc::Status ClientCallbackServiceImpl::OnSetRemoteDeviceNameResult(
    grpc::ServerContext* context, const OnSetRemoteDeviceNameParam* request, CommonReply* reply)
{
    std::cout << "\n=== Client Received Set Remote Device Name Result Callback ===" << std::endl;

    if (waiter_) {
        waiter_->handle_callback(CallbackType::SET_REMOTE_DEVICE_NAME_RESULT);
    }

    reply->set_replydata("set remote device name result received by client");
    return grpc::Status::OK;
}

grpc::Status ClientCallbackServiceImpl::OnPinHolderEvent(grpc::ServerContext* context, const OnPinHolderEventParam* request,
    CommonReply* reply)
{
    std::cout << "\n=== Client Received Pin Holder Event Callback ===" << std::endl;

    if (waiter_) {
        waiter_->handle_callback(CallbackType::PIN_HOLDER_EVENT);
    }

    reply->set_replydata("pin holder event received by client");
    return grpc::Status::OK;
}

grpc::Status ClientCallbackServiceImpl::OnCredentialAuthStatus(grpc::ServerContext* context, const OnCredentialAuthStatusRequest* request,
    CommonReply* reply)
{
    std::cout << "\n=== Client Received Credential Auth Status Callback ===" << std::endl;

    if (waiter_) {
        waiter_->handle_callback(CallbackType::CREDENTIAL_AUTH_STATUS);
    }

    reply->set_replydata("credential auth status received by client");
    return grpc::Status::OK;
}

grpc::Status ClientCallbackServiceImpl::OnDeviceScreenStatus(grpc::ServerContext* context, const OnDeviceScreenStatusRequest* request,
    CommonReply* reply)
{
    std::cout << "\n=== Client Received Device Screen Status Callback ===" << std::endl;

    if (waiter_) {
        waiter_->handle_callback(CallbackType::DEVICE_SCREEN_STATUS);
    }

    reply->set_replydata("device screen status received by client");
    return grpc::Status::OK;
}

grpc::Status ClientCallbackServiceImpl::OnGetDeviceProfileInfoListResult(
        grpc::ServerContext* context, const OnGetDeviceProfileInfoListResultRequest* request, CommonReply* reply)
{
    std::cout << "\n=== Client Received Get Device Profile Info List Result Callback ===" << std::endl;

    if (waiter_) {
        waiter_->handle_callback(CallbackType::GET_DEVICE_PROFILE_INFO_LIST_RESULT);
    }

    {
        auto& env = GlobalEnvironment::instance();
        std::lock_guard<std::mutex> lock(env.context_mutex());
        for (const auto &item : request->infos()) {
            std::cout << "Device Profile Info: " << item.deviceid() << ", " << item.devicesn() << std::endl;
            env.context()[udid_].device_profile_info.push_back(item);
        }
    }

    reply->set_replydata("get device profile info list result received by client");
    return grpc::Status::OK;
}

grpc::Status ClientCallbackServiceImpl::OnGetDeviceIconInfoResult(
        grpc::ServerContext* context, const OnGetDeviceIconInfoResultRequest* request, CommonReply* reply)
{
    std::cout << "\n=== Client Received Get Device Icon Info Result Callback ===" << std::endl;
    
    std::cout << "Device Icon Info : " << request->info().imagetype() << ", "
              << request->info().specname() << ", "
              << request->info().productid() << std::endl;
    
    auto iconInfo = request->info();

    if (waiter_ && !iconInfo.imagetype().empty() && !iconInfo.specname().empty() && !iconInfo.productid().empty()) {
        waiter_->handle_callback(CallbackType::GET_DEVICE_ICON_INFO_RESULT);
    }

    reply->set_replydata("get device icon info result received by client");
    return grpc::Status::OK;
}

grpc::Status ClientCallbackServiceImpl::OnPublishResult(
        grpc::ServerContext* context, const OnPublishParam* request, CommonReply* reply)
{
    std::cout << "\n=== Client Received Publish Result Callback ===" << std::endl;

    if (waiter_) {
        waiter_->handle_callback(CallbackType::PUBLISH_RESULT);
    }

    reply->set_replydata("publish result received by client");
    return grpc::Status::OK;
}

grpc::Status ClientCallbackServiceImpl::OnUnbindResult(
        grpc::ServerContext* context, const OnUnbindResultParam* request, CommonReply* reply)
{
    std::cout << "\n=== Client Received Unbind Result Callback ===" << std::endl;

    if (waiter_) {
        waiter_->handle_callback(CallbackType::UNBIND_RESULT);
    }

    reply->set_replydata("unbind result received by client");
    return grpc::Status::OK;
}

grpc::Status ClientCallbackServiceImpl::OnDeviceTrustChange(
        grpc::ServerContext* context, const OnDeviceTrustChangeParam* request, CommonReply* reply)
{
    std::cout << "\n=== Client Received Device Trust Change Callback ===" << std::endl;

    if (waiter_) {
        waiter_->handle_callback(CallbackType::DEVICE_TRUST_CHANGE);
    }

    reply->set_replydata("device trust change received by client");
    return grpc::Status::OK;
}

grpc::Status ClientCallbackServiceImpl::OnDeviceState(
        grpc::ServerContext* context, const OnDeviceStateRequest* request, CommonReply* reply)
{
    std::cout << "\n=== Client Received Device State Callback ===" << std::endl;

    if (waiter_) {
        waiter_->handle_callback(CallbackType::DEVICE_STATE);
    }

    reply->set_replydata("device state received by client");
    return grpc::Status::OK;
}

grpc::Status ClientCallbackServiceImpl::OnDeviceStatus(
        grpc::ServerContext* context, const OnDeviceStatusRequest* request, CommonReply* reply)
{
    std::cout << "\n=== Client Received Device Status Callback ===" << std::endl;

    if (waiter_) {
        waiter_->handle_callback(CallbackType::DEVICE_STATUS);
    }

    reply->set_replydata("device status received by client");
    return grpc::Status::OK;
}

grpc::Status ClientCallbackServiceImpl::OnCredentialResult(
        grpc::ServerContext* context, const OnCredentialResultRequest* request, CommonReply* reply)
{
    std::cout << "\n=== Client Received Credential Result Callback ===" << std::endl;

    if (waiter_) {
        waiter_->handle_callback(CallbackType::CREDENTIAL_RESULT);
    }

    reply->set_replydata("credential result received by client");
    return grpc::Status::OK;
}

grpc::Status ClientCallbackServiceImpl::OnCallDeviceManagerUi(
        grpc::ServerContext* context, const OnDeviceManagerUiRequest* request, CommonReply* reply)
{
    std::cout << "\n=== Client Received Call Device Manager UI Callback ===" << std::endl;

    if (waiter_) {
        waiter_->handle_callback(CallbackType::CALL_DEVICE_MANAGER_UI);
    }

    reply->set_replydata("call device manager UI received by client");
    return grpc::Status::OK;
}

void RunClientCallbackServer(const std::string& address, DeviceCallbackWaiter* waiter, const std::string& udid)
{
    grpc::ServerBuilder builder;
    ClientCallbackServiceImpl service(address, waiter, udid);

    builder.AddListeningPort(address, grpc::InsecureServerCredentials());
    builder.RegisterService(&service);

    std::shared_ptr<grpc::Server> server(builder.BuildAndStart());
    std::cout << "Client callback server listening on " << address << std::endl;

    // 添加到全局环境的服务器列表
    GlobalEnvironment::instance().add_server(server);

    server->Wait();
}