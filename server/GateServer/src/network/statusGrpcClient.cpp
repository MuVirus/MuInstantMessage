#include "network/statusGrpcClient.h"
#include "config/configManager.h"
#include "common/singleton.h"

StatusGrpcClient::StatusGrpcClient() {
	auto& conf = Singleton<ConfigManager>::getInstance();
	std::string host = conf["StatusServer"]["Host"];
	std::string port = conf["StatusServer"]["Port"];
	_conn = std::make_unique<StatusGrpcConPool>(host, port, 5);
}

StatusGrpcClient::~StatusGrpcClient() {

}

GetChatServerResp StatusGrpcClient::GetChatServer(int uid) {
	ClientContext context;
	GetChatServerReq request;
	GetChatServerResp reply;

	request.set_uid(uid);

	_stub = _conn->getConn();
	if (_stub == nullptr) {
		reply.set_error(ErrorCodes::RPCConPoolClosed);
		return reply;
	}

	Status status = _stub->GetChatServer(&context, request, &reply);

	_conn->returnConn(std::move(_stub));

	if (status.ok()) {
		return reply;
	}
	else {
		reply.set_error(ErrorCodes::RPCFailed);
		return reply;
	}
}