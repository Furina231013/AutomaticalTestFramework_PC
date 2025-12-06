#ifndef CALLBACK_SERVER_H
#define CALLBACK_SERVER_H

#include <grpcpp/grpcpp.h>

#include "common.h"
#include "global_environment.h"

class ClientCallbackServiceImpl final : public DmCallbackService::Service {
public:
    ClientCallbackServiceImpl(const std::string& address, DeviceCallbackWaiter* waiter, const std::string& udid);

    grpc::Status OnDeviceFound(
        grpc::ServerContext* context, const OnDeviceFoundVec* request, CommonReply* reply) override;

    grpc::Status OnBindResult(
        grpc::ServerContext* context, const OnBindResultParam* request, CommonReply* reply) override;

    grpc::Status OnSetLocalDeviceNameResult(
        grpc::ServerContext* context, const OnSetLocalDeviceNameResultParam* request, CommonReply* reply) override;
    
    grpc::Status OnSetRemoteDeviceNameResult(
        grpc::ServerContext* context, const OnSetRemoteDeviceNameParam* request, CommonReply* reply) override;

    grpc::Status OnPinHolderEvent(
        grpc::ServerContext* context, const OnPinHolderEventParam* request, CommonReply* reply) override;

    grpc::Status OnCredentialAuthStatus(
        grpc::ServerContext* context, const OnCredentialAuthStatusRequest* request, CommonReply* reply) override;

    grpc::Status OnDeviceScreenStatus(
        grpc::ServerContext* context, const OnDeviceScreenStatusRequest* request, CommonReply* reply) override;

    grpc::Status OnGetDeviceProfileInfoListResult(
        grpc::ServerContext* context, const OnGetDeviceProfileInfoListResultRequest* request, CommonReply* reply) override;

    grpc::Status OnGetDeviceIconInfoResult(
        grpc::ServerContext* context, const OnGetDeviceIconInfoResultRequest* request, CommonReply* reply) override;

    grpc::Status OnPublishResult(
        grpc::ServerContext* context, const OnPublishParam* request, CommonReply* reply) override;

    grpc::Status OnUnbindResult(
        grpc::ServerContext* context, const OnUnbindResultParam* request, CommonReply* reply) override;

    grpc::Status OnDeviceTrustChange(
        grpc::ServerContext* context, const OnDeviceTrustChangeParam* request, CommonReply* reply) override;

    grpc::Status OnDeviceState(
        grpc::ServerContext* context, const OnDeviceStateRequest* request, CommonReply* reply) override;

    grpc::Status OnDeviceStatus(
        grpc::ServerContext* context, const OnDeviceStatusRequest* request, CommonReply* reply) override;

    grpc::Status OnCredentialResult(
        grpc::ServerContext* context, const OnCredentialResultRequest* request, CommonReply* reply) override;

    grpc::Status OnCallDeviceManagerUi(
        grpc::ServerContext* context, const OnDeviceManagerUiRequest* request, CommonReply* reply) override;

private:
    DeviceCallbackWaiter* waiter_; // 回调等待器
    std::string address_;          // 地址
    std::string udid_;             // 设备UDID
};

void RunClientCallbackServer(const std::string& address, DeviceCallbackWaiter* waiter, const std::string& udid);

#endif // CALLBACK_SERVER_H