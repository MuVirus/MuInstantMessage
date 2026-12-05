#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>
#include "global.h"


/******************************************************************************
 *
 * @file       logindialog.h
 * @brief      登录对话框
 *
 * @author     MuVirus
 * @date       2026/04/17
 * @history
 *****************************************************************************/

namespace Ui {
class LoginDialog;
}

class LoginDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LoginDialog(QWidget *parent = nullptr);
    ~LoginDialog();

signals:
    void switchRegister();
    void switchChat();

private slots:
    void on_register_button_clicked();
    void on_login_button_clicked();
    void slot_log_mod_finish(ReqId id, QString res, ErrorCodes err);

private:
    void initHttpHandler();
    void showTip(QString payload, bool code);
    void addTipErr(TipErr err, QString tips);
    void delTipErr(TipErr err);
    bool checkNameValid();
    bool checkPasswordValid();

private:
    Ui::LoginDialog *ui;
    QMap<TipErr, QString> _tip_errs;
    QMap<ReqId, std::function<void(QJsonObject)>> _handlers;
};

#endif // LOGINDIALOG_H
