#include "common/const.h"
#include "message.pb.h"
#include "message.grpc.pb.h"

using grpc::Status;
using grpc::ServerContext;

using message::StatusService;
using message::GetChatServerReq;
using message::GetChatServerResp;

struct ChatServerInfo {
	std::string host;
	std::string port;
};

class StatusSerivceImpl final : public StatusService::Service {
public:
	StatusSerivceImpl();
	Status GetChatServer(ServerContext* context, const GetChatServerReq* request, GetChatServerResp* response) override;
private:
	std::vector<ChatServerInfo> _server;
	std::size_t _index;
};