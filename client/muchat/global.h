#ifndef GLOBAL_H
#define GLOBAL_H

#include <functional>
#include <QWidget>
#include <QStyle>
#include <QRegularExpression>
#include <QDebug>
#include <QByteArray>
#include <QMap>
#include <QTimer>
#include <QDir>
#include <QFile>
#include <QSettings>
#include <QPointer>
#include <QPixmap>
#include <QRandomGenerator>
#include <QListWidgetItem>
#include <QEvent>
#include <QWheelEvent>
#include <QScrollBar>

class global
{
public:
    global();
};

extern std::function<void(QWidget *)> repolish;

// 请求id
enum ReqId {
    ID_GET_VARIFY_CODE = 1001, // 获取验证码
    ID_REG_USER = 1002, // 注册用户
    ID_LOG_USER = 1003, // 登录用户
};

// 请求的模块
enum Modules {
    REGISTER_MOD = 0,   // 注册
    LOGIN_MOD = 1 // 登录
};

// 错误码
enum ErrorCodes {
    SUCCESS = 0,     // 成功
    ERR_JSON = 1,   // json解析失败
    ERR_NETWORK = 2,    // 网络错误
};

// 标签错误码
enum TipErr{
    TIP_SUCCESS = 0,
    TIP_EMAIL_ERR = 1,  // 邮箱
    TIP_PWD_ERR = 2,    // 密码
    TIP_CONFIRM_ERR = 3,    // 确认密码valid
    TIP_PWD_CONFIRM = 4,    // 密码确认
    TIP_VARIFY_ERR = 5, // 验证
    TIP_USER_ERR = 6,    // 用户名
};

// 侧边栏功能/模式
enum class SideBarMode {
    MessageMode,    // 消息模式
    ContactListMode,    // 通讯录模式
    // 收藏
    // 朋友圈
};

// 消息模式下的item模式
enum class MessageItemMode {
    ChatUserItem,   // 聊天用户
    // 公众号
    // 运动
    // 支付...
};

#endif // GLOBAL_H
