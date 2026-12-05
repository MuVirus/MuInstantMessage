#include "msgitembase.h"

MsgItemBase::MsgItemBase(QWidget *parent)
    : QWidget{parent}
{}

void MsgItemBase::setMsgType(MessageItemMode msgType)
{
    _msgType = msgType;
}

MessageItemMode MsgItemBase::getMsgType()
{
    return _msgType;
}
