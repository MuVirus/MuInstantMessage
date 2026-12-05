#ifndef MESSAGEITEM_H
#define MESSAGEITEM_H

#include "global.h"
#include "msgitembase.h"

namespace Ui {
class MessageItem;
}

class MessageItem : public MsgItemBase
{
    Q_OBJECT

public:
    explicit MessageItem(QWidget *parent = nullptr);
    ~MessageItem();

    void resizeEvent(QResizeEvent *event);
    void setInfo(QString name, QString msg, QString icon);
    void updateIconPixmap();

private:
    Ui::MessageItem *ui;
    QString _msg_icon;
    QString _msg_name;
    QString _msg_section;
};

#endif // MESSAGEITEM_H
