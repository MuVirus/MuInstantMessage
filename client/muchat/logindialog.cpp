#include "logindialog.h"
#include "ui_logindialog.h"
#include "httpmanager.h"
#include "configManager.h"

LoginDialog::LoginDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::LoginDialog)
{
    // 初始化UI
    ui->setupUi(this);
    ui->err_tip->setProperty("state", "normal");
    repolish(ui->err_tip);
    // 连接http信号槽
    connect(&HttpManager::getInstance(), &HttpManager::sig_log_mod_finish, this, &LoginDialog::slot_log_mod_finish);
    initHttpHandler();
}

LoginDialog::~LoginDialog()
{
    delete ui;
}


void LoginDialog::on_register_button_clicked()
{
    emit switchRegister();
}


void LoginDialog::on_login_button_clicked()
{
    emit switchChat();
    return;

    if(!(checkPasswordValid() &&
         checkNameValid())) {
        return;
    }

    QJsonObject jsonObj;
    jsonObj["name"] = ui->user_edit->text();
    jsonObj["pass"] = ui->pass_edit->text();

    HttpManager::getInstance().PostHttpReq(
        QUrl(Singleton<ConfigManager>::getInstance().getGateHttpAddress() + "/user_login"),
        jsonObj,
        ReqId::ID_LOG_USER, Modules::LOGIN_MOD
        );
}

void LoginDialog::slot_log_mod_finish(ReqId id, QString res, ErrorCodes err)
{
    if(err != ErrorCodes::SUCCESS) {
        showTip("网络请求错误", false);
        return;
    }

    QJsonDocument jsonDoc = QJsonDocument::fromJson(res.toUtf8());
    if(jsonDoc.isEmpty()) {
        showTip("Json为空", false);
        return;
    }

    if(!jsonDoc.isObject()) {
        showTip("不是一个有效的Json对象", false);
        return;
    }

    _handlers[id](jsonDoc.object());
}

void LoginDialog::initHttpHandler()
{
    // 用户登录处理方法
    _handlers.insert(ReqId::ID_LOG_USER, [this](QJsonObject jsonObj)  {
        int error = jsonObj["error"].toInt();
        if(error != ErrorCodes::SUCCESS) {
            showTip(tr("错误: ") + QString::number(error), false);
            return;
        }

        // tips: 还需要获取StateServer地址与token
        QString address = jsonObj["address"].toString();
        QString token = jsonObj["token"].toString();
        qDebug() << "chatserver address: " << address << ", token: " << token;

        showTip(tr("登录成功"), true);

        emit switchChat();
    });
}

void LoginDialog::showTip(QString payload, bool code)
{
    if(code) {
        ui->err_tip->setProperty("state", "normal");
    } else {
        ui->err_tip->setProperty("state", "err");
    }
    ui->err_tip->setText(payload);
    repolish(ui->err_tip);
}

void LoginDialog::addTipErr(TipErr err, QString tips)
{
    _tip_errs[err] = tips;
    showTip(tips, false);
}

void LoginDialog::delTipErr(TipErr err)
{
    _tip_errs.remove(err);
    if(_tip_errs.empty()) {
        ui->err_tip->clear();
        return;
    }
    showTip(_tip_errs.first(), false);
}

/*
* 用户名 / 邮箱是否合法
*/
bool LoginDialog::checkNameValid()
{
    auto text = ui->user_edit->text();
    if(text.isEmpty()) {
        addTipErr(TipErr::TIP_USER_ERR, "用户名/邮箱为空");
        return false;
    }

    delTipErr(TipErr::TIP_USER_ERR);
    return true;
}

bool LoginDialog::checkPasswordValid()
{
    auto pass = ui->pass_edit->text();

    // 判断密码长度
    if(pass.length() < 6 || pass.length() > 15) {
        addTipErr(TipErr::TIP_PWD_ERR, tr("密码长度应该在6~15"));
        return false;
    }

    // 判断密码长度
    if(pass.length() < 6 || pass.length() > 15) {
        addTipErr(TipErr::TIP_PWD_ERR, tr("密码长度应该在6~15"));
        return false;
    }

    // 匹配密码是否符合要求
    QRegularExpression passExp("^[a-zA-Z0-9!@#$&*.]{6,15}$");
    bool match = passExp.match(pass).hasMatch();
    if(!match) {
        addTipErr(TipErr::TIP_PWD_ERR, tr("不能包含非法字符"));
        return false;
    }
    delTipErr(TipErr::TIP_PWD_ERR);

    return true;
}

