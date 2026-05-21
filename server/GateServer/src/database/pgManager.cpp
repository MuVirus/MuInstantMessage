#include "database/pgManager.h"
#include "common/singleton.h"

int PgManager::regUser(const std::string& name, const std::string& email, const std::string& pass) {
	// tips: 可以加一个参数校验

	// === 业务逻辑
	// tips: 可加密码加密

	return Singleton<PgDao>::getInstance().regUserTransaction(name, email, pass);
}

bool PgManager::checkPwdFromName(const std::string& name, const std::string& pwd, UserInfo& info) {
	return Singleton<PgDao>::getInstance().checkPwdFromName(name, pwd, info);
}

bool PgManager::checkPwdFromEmail(const std::string& email, const std::string& pwd, UserInfo& info) {
	return Singleton<PgDao>::getInstance().checkPwdFromEmail(email, pwd, info);
}
