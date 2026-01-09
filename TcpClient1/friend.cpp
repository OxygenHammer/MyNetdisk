#include "friend.h"
#include "protocol.h"
#include "tcpclient.h"
#include <QInputDialog.h>
#include <QDebug>
#include <QMessageBox>
#include "privatechat.h"

Friend::Friend(QWidget *parent)
    : QWidget{parent}
{

    m_pShowMsgTE = new QTextEdit;
    m_pFriendListWidget = new QListWidget;
    m_pInputMsgLE = new QLineEdit;

    m_pDelFriendPB = new QPushButton("删除");
    m_pFlushFriendPB = new QPushButton("刷新");
    m_pShowOnlineUserPB = new QPushButton("显示在线用户");
    m_pSearchUserPB = new QPushButton("查找用户");
    m_pMsgSendPB = new QPushButton("发送");
    m_pPrivatChatPB = new QPushButton("私聊");

    QVBoxLayout *pRightPBVBL = new QVBoxLayout;
    pRightPBVBL->addWidget(m_pDelFriendPB);
    pRightPBVBL->addWidget(m_pFlushFriendPB);
    pRightPBVBL->addWidget(m_pShowOnlineUserPB);
    pRightPBVBL->addWidget(m_pSearchUserPB);
    pRightPBVBL->addWidget(m_pPrivatChatPB);

    QHBoxLayout *pTopHBL = new QHBoxLayout;
    pTopHBL->addWidget(m_pShowMsgTE);
    pTopHBL->addWidget(m_pFriendListWidget);
    pTopHBL->addLayout(pRightPBVBL);

    QHBoxLayout *pMsgHBL = new QHBoxLayout;
    pMsgHBL->addWidget(m_pInputMsgLE);
    pMsgHBL->addWidget(m_pMsgSendPB);

    m_pOnline = new Online;
    m_pOnline->hide();

    QVBoxLayout *pMain = new QVBoxLayout;
    pMain->addLayout(pTopHBL);
    pMain->addLayout(pMsgHBL);
    pMain->addWidget(m_pOnline,1);


    connect(m_pShowOnlineUserPB,SIGNAL(clicked(bool)),
            this,SLOT(showOnline()));
    connect(m_pSearchUserPB,SIGNAL(clicked(bool)),
            this,SLOT(searchUser()));
    connect(m_pFlushFriendPB,SIGNAL(clicked(bool)),
            this,SLOT(flushFriend()));
    connect(m_pDelFriendPB,SIGNAL(clicked(bool)),
            this,SLOT(delFriend()));
    connect(m_pPrivatChatPB,SIGNAL(clicked(bool)),
            this,SLOT(privateChat()));
    connect(m_pMsgSendPB,SIGNAL(clicked(bool)),
            this,SLOT(groupChat()));
    setLayout(pMain);

}

void Friend::showAllOnlineUser(PDU *pdu)
{
    if(NULL == pdu)
    {
        return;
    }
    m_pOnline->showUser(pdu);
}

void Friend::updateFriendList(PDU *pdu)
{
    if(NULL == pdu)
    {
        return;
    }
    m_pFriendListWidget->clear();
    uint uiSize = pdu->uiMsgLen/32;
    char caName[32] = {'\0'};
    for (uint i=0;i<uiSize;i++)
    {
        memcpy(caName,(char*)(pdu->caMsg)+i*32,32);
        m_pFriendListWidget->addItem(caName);
    }
}

void Friend::updateGroupMsg(PDU *pdu)
{
    QString strMsg = QString("%1: %2").arg(pdu->caData).arg((char*)pdu->caMsg);
    m_pShowMsgTE->append(strMsg);
}

QListWidget *Friend::getFriendList()
{
    return m_pFriendListWidget;
}

void Friend::showOnline()
{
    if(m_pOnline->isHidden())
    {
        m_pOnline->show();

        PDU *pdu = mkPDU(0);
        pdu->uiMsgType = ENUM_MSG_TYPE_ALL_ONLINE_REQUEST;
        tcpclient::getinstance().getTcpSocket().write((char*)pdu,pdu->uiPDULen);
        free(pdu);
        pdu=NULL;
    }
    else
    {
        m_pOnline->hide();
    }
}

void Friend::searchUser()
{
    m_strSearchName = QInputDialog::getText(this,"搜索","用户名：");
    if(!m_strSearchName.isEmpty())
    {
        qDebug() << m_strSearchName;
        PDU *pdu=mkPDU(0);
        memcpy(pdu->caData,m_strSearchName.toStdString().c_str(),m_strSearchName.size());
        pdu->uiMsgType = ENUM_MSG_TYPE_SEARCH_USER_REQUEST;
        tcpclient::getinstance().getTcpSocket().write((char*)pdu,pdu->uiPDULen);
        free(pdu);
        pdu=NULL;
    }
}

void Friend::flushFriend()
{
    QString strName = tcpclient::getinstance().loginName();
    PDU *pdu = mkPDU(0);
    pdu->uiMsgType = ENUM_MSG_TYPE_FLUSH_FRIEND_REQUEST;
    memcpy(pdu->caData,strName.toStdString().c_str(),strName.size());
    tcpclient::getinstance().getTcpSocket().write((char*)pdu,pdu->uiPDULen);
    free(pdu);
    pdu=NULL;
}

void Friend::delFriend()
{
    QListWidgetItem *deleteItem = m_pFriendListWidget->currentItem();
    if(NULL == deleteItem)
    {
        QMessageBox::warning(this, "删除好友", "请选择要删除的好友");
        return;
    }
    //qDebug()<<strName;
    PDU *pdu = mkPDU(0);
    pdu->uiMsgType=ENUM_MSG_TYPE_DELETE_FRIEND_REQUEST;
    QString strSelfName = tcpclient::getinstance().loginName();
    QString strFriendName =deleteItem->text().split("\t")[0];
    memcpy(pdu->caData,strSelfName.toStdString().c_str(),32);
    memcpy(pdu->caData+32,strFriendName.toStdString().c_str(),32);
    tcpclient::getinstance().getTcpSocket().write((char*)pdu,pdu->uiPDULen);
    free(pdu);
    pdu=NULL;

}

void Friend::privateChat()
{
    QListWidgetItem *privatechatItem = m_pFriendListWidget->currentItem();
    if(NULL == privatechatItem)
    {
        QMessageBox::warning(this, "私聊好友", "请选择要私聊的好友");
        return;
    }
    QString strChatName =privatechatItem->text().split("\t")[0];
    PrivateChat::getinstance().setChatName(strChatName);
    if(PrivateChat::getinstance().isHidden())
    {
        PrivateChat::getinstance().show();
    }
}

void Friend::groupChat()
{
    QString strMsg = m_pInputMsgLE->text();
    if(!strMsg.isEmpty())
    {
        PDU *pdu = mkPDU(strMsg.size()+1);
        pdu->uiMsgType=ENUM_MSG_TYPE_GROUP_CHAT_REQUEST;
        QString strName=tcpclient::getinstance().loginName();
        strncpy(pdu->caData,strName.toStdString().c_str(),strName.size());
        strncpy((char*)(pdu->caMsg),strMsg.toStdString().c_str(),strName.size());
        tcpclient::getinstance().getTcpSocket().write((char*)pdu,pdu->uiPDULen);
    }
    else
    {
        QMessageBox::warning(this,"群聊","发送的内容不能为空");
    }
    m_pInputMsgLE->clear();
}

