#include "chatdialog.h"
#include "ui_chatdialog.h"
#include "MessageItem.h"

std::vector<QString>  strs ={"hello world !",
                             "nice to meet u",
                             "New year，new life",
                             "You have to love yourself",
                             "My love is written in the wind ever since the whole world is you"};

std::vector<QString> heads = {
    ":/res/avator/coor.jpeg",
    ":/res/avator/girl.jpeg",
    ":/res/avator/girl2.jpeg",
    ":/res/avator/man.jpeg",
    ":/res/avator/yer.jpeg",
    ":/res/avator/zhongzhi.jpeg"
};

std::vector<QString> names = {
    "llfc",
    "zack",
    "golang",
    "cpp",
    "java",
    "nodejs",
    "python",
    "rust"
};

ChatDialog::ChatDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ChatDialog)
{
    ui->setupUi(this);

    addChatUserList();
}

ChatDialog::~ChatDialog()
{
    delete ui;
}

void ChatDialog::addChatUserList()
{
    // 创建QListWidgetItem，并设置自定义的widget
    for(int i = 0; i < 13; i++){
        int randomValue = QRandomGenerator::global()->bounded(100); // 生成0到99之间的随机整数
        int str_i = randomValue%strs.size();
        int head_i = randomValue%heads.size();
        int name_i = randomValue%names.size();

        auto *messageItem = new MessageItem();
        messageItem->setInfo(names[name_i], strs[str_i], heads[head_i]);
        QListWidgetItem *item = new QListWidgetItem;
        //qDebug()<<"chat_user_wid sizeHint is " << chat_user_wid->sizeHint();
        item->setSizeHint(QSize(300, 48));
        ui->chat_msg_list->addItem(item);
        ui->chat_msg_list->setItemWidget(item, messageItem);
    }
}
