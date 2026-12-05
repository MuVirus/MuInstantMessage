#include "mainwindow.h"
#include "./ui_mainwindow.h"

/******************************************************************************
 *
 * @file       mainwindow.cpp
 * @brief      MainWindows
 *
 * @author     MuVirus
 * @date       2026/04/17
 * @history
 *****************************************************************************/

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    // === 初始化UI
    // 1、MainWindow
    ui->setupUi(this);

    setWindowFlags(Qt::FramelessWindowHint | Qt::WindowSystemMenuHint | Qt::WindowMinMaxButtonsHint);
    // 2、添加登录对话框（默认显示）
    _loginDialog = new LoginDialog(this);
    _loginDialog->setWindowFlags(Qt::Widget | Qt::FramelessWindowHint);
    setCentralWidget(_loginDialog);
    _loginDialog->show();
    // === 连接信号槽
    // 登录界面->注册界面
    connect(_loginDialog, &LoginDialog::switchRegister, this, &MainWindow::SlotSwitchReg);
    // 登录界面->聊天界面
    connect(_loginDialog, &LoginDialog::switchChat, this, &MainWindow::SlotSwitchChat);
}

MainWindow::~MainWindow()
{
    delete ui;
    if(_loginDialog != nullptr) {
        delete _loginDialog;
    }
    if(_registerDialog != nullptr) {
        delete _registerDialog;
    }
}

void MainWindow::SlotSwitchReg()
{
    _registerDialog = new RegisterDialog(this);
    _registerDialog->setWindowFlags(Qt::Widget | Qt::FramelessWindowHint);
    _registerDialog->hide();
    setCentralWidget(_registerDialog);

    _loginDialog->hide();
    _registerDialog->show();

    // 注册界面->登录界面
    connect(_registerDialog, &RegisterDialog::swtichLogin, this, &MainWindow::SlotSwitchLogin);
}

void MainWindow::SlotSwitchLogin()
{
    _loginDialog = new LoginDialog(this);
    _loginDialog->setWindowFlags(Qt::Widget | Qt::FramelessWindowHint);
    _loginDialog->hide();
    setCentralWidget(_loginDialog);

    _registerDialog->hide();
    _loginDialog->show();

    // 登录界面->注册界面
    connect(_loginDialog, &LoginDialog::switchRegister, this, &MainWindow::SlotSwitchReg);
    // 登录界面->聊天界面
    connect(_loginDialog, &LoginDialog::switchChat, this, &MainWindow::SlotSwitchChat);
}

void MainWindow::SlotSwitchChat()
{
    _chatDialog = new ChatDialog();
    this->resize(_chatDialog->size());
    this->setMinimumSize(_chatDialog->minimumSize());
    this->setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
    _chatDialog->setWindowFlags(Qt::Widget | Qt::FramelessWindowHint);
    _chatDialog->hide();
    setCentralWidget(_chatDialog);
    if(_registerDialog)  {
        _registerDialog->hide();
    }
    if(_loginDialog) {
        _loginDialog->hide();
    }
    _chatDialog->show();
}
