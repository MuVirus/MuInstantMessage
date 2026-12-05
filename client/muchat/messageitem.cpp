#include "messageitem.h"
#include "ui_messageitem.h"

MessageItem::MessageItem(QWidget *parent)
    : MsgItemBase(parent)
    , ui(new Ui::MessageItem)
{
    ui->setupUi(this);
}

MessageItem::~MessageItem()
{
    delete ui;
}

// 在你的 MessageItem 类中重写 resizeEvent 事件
void MessageItem::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);

    // 每次窗口大小改变，都重新高质量绘制一次图片
    updateIconPixmap();
}

// 封装一个专门用来更新图片的函数
void MessageItem::updateIconPixmap()
{
    if (_msg_icon.isEmpty()) return;

    QPixmap originalPixmap(_msg_icon); // 加载你那张唯一的原图
    if (originalPixmap.isNull()) return;

    QSize labelSize = ui->message_icon->size();
    if (labelSize.isEmpty()) return;

    // 【核心步骤】获取当前屏幕的设备像素比（普通屏是1.0，高分屏/缩放后可能是1.5或2.0）
    qreal dpr = this->devicePixelRatioF();

    // 按照“逻辑尺寸 × 像素比”算出真实的物理画布大小，保证高清图有足够的像素点
    QPixmap scaledPixmap = originalPixmap.scaled(
        labelSize * dpr,               // 目标尺寸乘以像素比
        Qt::KeepAspectRatio,           // 保持宽高比，不变形
        Qt::SmoothTransformation       // 开启高质量平滑过滤
        );

    // 告诉 Qt 这张图的像素密度，这样它在界面上才会以正确的逻辑大小显示，不会被系统二次拉伸
    scaledPixmap.setDevicePixelRatio(dpr);

    ui->message_icon->setPixmap(scaledPixmap);
}

// 修改你的 setInfo 函数，只负责保存路径并触发第一次更新
void MessageItem::setInfo(QString name, QString msg, QString icon)
{
    _msg_name = name;
    _msg_section = msg;
    _msg_icon = icon;

    ui->message_name->setText(_msg_name);
    ui->message_section->setText(_msg_section);

    // 确保关闭 QLabel 自带的低质量自动拉伸
    ui->message_icon->setScaledContents(false);

    // 主动触发一次高清重绘
    updateIconPixmap();
}
