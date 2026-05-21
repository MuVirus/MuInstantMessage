#include "common/const.h"
#include "common/singleton.h"
#include "config/configManager.h"
#include "network/statusServiceImpl.h"

void RunServer() {
    // 获取配置
    auto& conf = Singleton<ConfigManager>::getInstance();
    std::string serverAddress = conf["StatusServer"]["Host"] + ":" + conf["StatusServer"]["Port"];

    // 启动grpc服务端
    StatusSerivceImpl service;
    grpc::ServerBuilder builder;
    builder.AddListeningPort(serverAddress, grpc::InsecureServerCredentials());
    builder.RegisterService(&service);
    std::unique_ptr<grpc::Server> server(builder.BuildAndStart());
    std::cout << "Server listening on " << serverAddress << std::endl;

    // 创建事件循环
    asio::io_context context;

    // 异步捕获信号
    asio::signal_set signals(context, SIGINT, SIGTERM);
    signals.async_wait([&server](boost::system::error_code ec, size_t sig_num) {
        std::cout << "Shuting down server..." << std::endl;
        server->Shutdown();
    });

    std::thread([&context]{ context.run(); }).detach();

    // 等待服务端关闭
    server->Wait();
    context.stop();
}

int main() {
    try {
        RunServer();
    }
    catch (const std::exception& error) {
        std::cerr << "[main] error: " << error.what() << std::endl;
    }

    return 0;
}
