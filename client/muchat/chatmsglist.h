#ifndef CHATMSGLIST_H
#define CHATMSGLIST_H
#include <QListWidget>

class ChatMsgList : public QListWidget
{
    Q_OBJECT
public:
    explicit ChatMsgList(QWidget *parent = nullptr);
protected:
    bool eventFilter(QObject *watched, QEvent *event) override;
signals:
};

#endif // CHATMSGLIST_H
