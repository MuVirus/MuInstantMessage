#ifndef MSGITEMBASE_H
#define MSGITEMBASE_H

#include <QWidget>
#include "global.h"

class MsgItemBase : public QWidget
{
    Q_OBJECT
public:
    explicit MsgItemBase(QWidget *parent = nullptr);

    void setMsgType(MessageItemMode msgType);
    MessageItemMode getMsgType();
private:
    MessageItemMode _msgType;

signals:
};

#endif // MSGITEMBASE_H
