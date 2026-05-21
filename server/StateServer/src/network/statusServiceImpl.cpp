#include "network/statusServiceImpl.h"
#include "common/singleton.h"
#include "config/configManager.h"

std::string generateToken() {
	boost::uuids::uuid uuid = boost::uuids::random_generator()();
	return boost::uuids::to_string(uuid);
}

StatusSerivceImpl::StatusSerivceImpl() : _index(0) {
	auto& conf = Singleton<ConfigManager>::getInstance();
	_server.emplace_back(conf["ChatServer1"]["Host"], conf["ChatServer1"]["Port"]);
	_server.emplace_back(conf["ChatServer2"]["Host"], conf["ChatServer2"]["Port"]);
}

Status StatusSerivceImpl::GetChatServer(ServerContext* context, const GetChatServerReq* request, GetChatServerResp* response) {
	response->set_token(generateToken());
	response->set_host(_server.at(_index).host);
	response->set_port(_server.at(_index).port);
	response->set_error(ErrorCodes::Success);

	_index = (_index + 1) % _server.size();
	
	return Status::OK;
}