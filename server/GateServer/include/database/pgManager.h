#pragma once
#include "common/const.h"
#include "database/pgDao.h"

class PgManager {
public:
	/**
	 * @brief 注册用户
	 * @param name 
	 * @param email 
	 * @param pass 
	 * @return 
	 */
	int regUser(const std::string& name, const std::string& email, const std::string& pass);
	/**
	 * @brief 检查密码，获取用户信息
	 */
	bool checkPwdFromName(const std::string& name, const std::string& pwd, UserInfo& info);
	bool checkPwdFromEmail(const std::string& email, const std::string& pwd, UserInfo& info);
private:

};