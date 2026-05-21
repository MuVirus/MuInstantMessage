#include "logic/logicSystem.h"

#include "common/singleton.h"
#include "network/httpConnection.h"
#include "network/varifyGrpcClient.h"
#include "network/statusGrpcClient.h"
#include "database/pgManager.h"
#include "config/configManager.h"

/**
 * @brief Json通用响应
 * @param conn
 * @param root
 */
void LogicSystem::jsonResponse(std::shared_ptr<HttpConnection> conn, Json::Value& root) {
	std::string jsonStr = root.toStyledString();
	beast::ostream(conn->_response.body()) << jsonStr;
}
/**
 * @brief Json错误响应
 * @param conn http连接
 * @param code 错误码
 */
void LogicSystem::errorResponse(std::shared_ptr<HttpConnection> conn, ErrorCodes code) {
	Json::Value root;
	root["error"] = code;
	jsonResponse(conn, root);
}
/**
 * @brief 解析Json数据请求
 * @param conn
 * @param out
 */
bool LogicSystem::parseRequest(std::shared_ptr<HttpConnection> conn, Json::Value& out) {
	std::string bodyStr = beast::buffers_to_string(conn->_request.body().data());
	Json::Reader reader;
	bool parse_success = reader.parse(bodyStr, out);
	if (!parse_success) {
		errorResponse(conn, ErrorCodes::Error_Json);
		return false;
	}
	return true;
}

LogicSystem::LogicSystem() {
	// 注册Http Get请求路由
	registerGet("/get_test", [](std::shared_ptr<HttpConnection> connection) {
		beast::ostream(connection->_response.body())
			<< "receive /get_test req" << std::endl;
		int i = 0;
		for (auto& param : connection->_get_params) {
			i++;
			beast::ostream(connection->_response.body())
				<< "param" << i << " key is " << param.first;
			beast::ostream(connection->_response.body())
				<< ", value is " << param.second << std::endl;
		}
	});
	// 注册Post请求路由(json)
	registerPost("/get_varifycode", [this](std::shared_ptr<HttpConnection> connection) {
		Json::Value src_root;
		Json::Value root;
		// 获取请求体body，转换成字符串
		if (!parseRequest(connection, src_root)) {
			return;
		}

		// get email
		auto email = src_root["email"].asString();

		//// 调用grpc服务
		GetVarifyResp resp = Singleton<VarifyGrpcClient>::getInstance().GetVarifyCode(email);

		root["error"] = resp.error();
		root["email"] = src_root["email"];

		jsonResponse(connection, root);
		});
	// 用户注册
	registerPost("/user_register", [](std::shared_ptr<HttpConnection> httpConnection) {
		// 解析请求体Json数据：获取请求体body, 转换成字符串, 判断是不是json数据
		auto boost_str = beast::buffers_to_string(httpConnection->_request.body().data());

		Json::Value src_root;
		Json::Value root;
		Json::Reader reader;

		bool parse_success = reader.parse(boost_str, src_root);
		if (!parse_success) {
			root["error"] = ErrorCodes::Error_Json;
			std::string jsonStr = root.toStyledString();
			beast::ostream(httpConnection->_response.body()) << jsonStr;
			return;
		}

		// 获取值
		auto name = src_root["name"].asString();
		auto email = src_root["email"].asString();
		auto pass = src_root["pass"].asString();
		auto confirm = src_root["confirm"].asString();
		auto code = src_root["code"].asString();

		// 空值判断
		if (name.empty()) {
			root["error"] = ErrorCodes::UserNameValid;
			std::string jsonStr = root.toStyledString();
			beast::ostream(httpConnection->_response.body()) << jsonStr;
			return;
		}

		// === 密码部分
		// 判断密码与确认密码是否相等
		if (pass != confirm) {
			root["error"] = ErrorCodes::PasswdErr;
			std::string jsonStr = root.toStyledString();
			beast::ostream(httpConnection->_response.body()) << jsonStr;
			return;
		}
		// tips: 也可以加一个格式的正确(安全)

		// === 验证码部分
		try {
			auto& redis = Singleton<redis::Redis>::getInstance("tcp://" + Singleton<ConfigManager>::getInstance()["Redis"]["Host"] + ":" + Singleton<ConfigManager>::getInstance()["Redis"]["Port"]);
			auto redisCode = redis.get(email);
			// 判断当前验证码是否过期/压根没有发送验证码
			if (!redisCode) {
				root["error"] = ErrorCodes::VarifyExpired;
				std::string jsonStr = root.toStyledString();
				beast::ostream(httpConnection->_response.body()) << jsonStr;
				return;
			}

			// 判断当前验证码(Json)与Redis中验证码是否一致
			if (code != *redisCode) {
				root["error"] = ErrorCodes::VarifyCodeErr;
				std::string jsonStr = root.toStyledString();
				beast::ostream(httpConnection->_response.body()) << jsonStr;
				return;
			}

			// tips: 可以先从Redis中判断是否有该用户

		}
		catch (const redis::Error& error) {
			root["error"] = ErrorCodes::RedisError;
			std::string jsonStr = root.toStyledString();
			beast::ostream(httpConnection->_response.body()) << jsonStr;
			return;
		} 

		// PgSQL创建用户(管理类: 逻辑)
		int uid = Singleton<PgManager>::getInstance().regUser(name, email, pass);
		std::cout << "uid: " << uid << std::endl;
		if (uid == 0) {
			std::cerr << "user or email exist" << std::endl;
			root["error"] = ErrorCodes::UserExist;
			std::string jsonStr = root.toStyledString();
			beast::ostream(httpConnection->_response.body()) << jsonStr;
			return;
		}
		else if (uid == -1) {
			std::cerr << "PgSQL error" << std::endl;
			root["error"] = ErrorCodes::DBError;
			std::string jsonStr = root.toStyledString();
			beast::ostream(httpConnection->_response.body()) << jsonStr;
			return;
		}

		root["error"] = ErrorCodes::Success;
		root["uid"] = uid;
		std::string jsonStr = root.toStyledString();
		beast::ostream(httpConnection->_response.body())
			<< jsonStr;
		});
	// 用户登录
	registerPost("/user_login", [this](std::shared_ptr<HttpConnection> httpConnection) {
		Json::Value root;
		Json::Value src_root;
		// 解析请求体Json数据：获取请求体body, 转换成字符串, 判断是不是json数据
		if (!parseRequest(httpConnection, src_root)) {
			return;
		}
		// 获取值
		auto name = src_root["name"].asString();
		auto pass = src_root["pass"].asString();
		// 判断控制
		if (name.empty()) {
			errorResponse(httpConnection, ErrorCodes::UserNameValid);
			return;
		}
		if (pass.empty()) {
			errorResponse(httpConnection, ErrorCodes::PasswdErr);
			return;
		}

		// tips: 判断是否符合要求
		 
		// tips: 可以先通过缓存判断用户名密码无误
		
		
		// 判断是用户名还是邮箱
		boost::regex emailExpr(R"((\w+)(\.|_)?(\w*)@(\w+)(\.(\w+))+)");
		bool emailMatch = boost::regex_match(name, emailExpr);
		// 查询数据库用户名/邮箱与密码是否匹配(直接通知"用户名/邮箱或者密码"错误即可)
		// tips: 可以让password加密与数据库密码进行匹配
		UserInfo userInfo{};
		bool is_success{ false };
		if (emailMatch) {	// 邮箱
			is_success = Singleton<PgManager>::getInstance().checkPwdFromEmail(name, pass, userInfo);
		}
		else {
			is_success = Singleton<PgManager>::getInstance().checkPwdFromName(name, pass, userInfo);
		}
		if (!is_success) {
			errorResponse(httpConnection, ErrorCodes::PasswdErr);
			return;
		}
		
		// 通过StateServer获取ChatServer的address与token
		GetChatServerResp resp = Singleton<StatusGrpcClient>::getInstance().GetChatServer(userInfo.uid);
		if (resp.error()) {
			errorResponse(httpConnection, static_cast<ErrorCodes>(resp.error()));
			return;
		}
		
		// 返回json响应体
		root["address"] = resp.host() + ":" + resp.port();
		root["token"] = resp.token();
		root["error"] = ErrorCodes::Success;
		std::string jsonStr = root.toStyledString();
		beast::ostream(httpConnection->_response.body())
			<< jsonStr;
		});
}

LogicSystem::~LogicSystem() {

}

bool LogicSystem::handlerGet(std::string path, std::shared_ptr<HttpConnection> con) {
	if (_get_handlers.find(path) == _get_handlers.end()) {
		return false;
	}

	_get_handlers[path](con);
	return true;
}

void LogicSystem::registerGet(std::string url, HttpHandler handler) {
	_get_handlers[url] = handler;
}


void LogicSystem::registerPost(std::string url, HttpHandler handler) {
	_post_handlers[url] = handler;
}

bool LogicSystem::handlerPost(std::string path, std::shared_ptr<HttpConnection> con) {
	if (_post_handlers.find(path) == _post_handlers.end()) {
		return false;
	}

	_post_handlers[path](con);
	return true;
}
