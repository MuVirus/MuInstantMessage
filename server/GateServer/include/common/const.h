#pragma once
// 标准库
#include <iostream>
#include <map>
#include <unordered_map>
#include <queue>
#include <memory>
#include <chrono>
#include <functional>
#include <filesystem>
// Boost Asio and Beast
#include <boost/beast.hpp>
#include <boost/asio.hpp>
// Boost 配置文件
#include <boost/property_tree/ptree.hpp>
#include <boost/property_tree/ini_parser.hpp>
#include <boost/preprocessor.hpp>
// Boost Regex
// tips: 之后可以替换成CTRE
#include <boost/regex.hpp>
// json
#include <json/json.h>
#include <json/value.h>
#include <json/reader.h>
// grpc
#include <grpcpp/grpcpp.h>
// redis++
#include <sw/redis++/redis++.h>
// libpqxx
#include <pqxx/pqxx>

namespace beast = boost::beast;
namespace http = beast::http;
namespace asio = boost::asio;
using tcp = boost::asio::ip::tcp;

namespace redis =  sw::redis;

enum ErrorCodes {
	Success = 0,
	Error_Json = 1001,  //Json解析错误
	RPCFailed = 1002,  //RPC请求错误
	VarifyExpired = 1003, //验证码过期
	VarifyCodeErr = 1004, //验证码错误
	UserExist = 1005,       //用户已经存在
	PasswdErr = 1006,    //密码错误
	EmailNotMatch = 1007,  //邮箱不匹配
	PasswdUpFailed = 1008,  //更新密码失败
	PasswdInvalid = 1009,   //密码更新失败
	TokenInvalid = 1010,   //Token失效
	UidInvalid = 1011,  //uid无效
	RPCConPoolClosed = 1012,	// RPC连接池关闭
	RedisError = 1013,	// Redis错误
	DBError = 1014,	// 数据库错误
	UserNameValid = 1015,	// 用户名非法
};