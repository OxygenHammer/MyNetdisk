#include "tcpclient.h"
#include "./ui_tcpclient.h"
#include<QByteArray>
#include<QDebug>
#include<QMessageBox>
#include<QHostAddress>
#include "privatechat.h"

tcpclient::tcpclient(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::tcpclient)
{
    ui->setupUi(this);

    //resize(500,250);

    loadconfig();

    connect(&m_tcpSocket,SIGNAL(connected())
            ,this,SLOT(showConnect()));//检测客户端是否连接至服务器
    connect(&m_tcpSocket,SIGNAL(readyRead())
            ,this,SLOT(resvMsg()));//检测客户端是否接收到数据

    m_tcpSocket.connectToHost(QHostAddress(m_strIP),m_usPort);//命令客户端的Socket对象，根据配置的IP和端口，去尝试连接远端的服务器


}

tcpclient::~tcpclient()
{
    delete ui;
}

//读取配置文件
//潜在问题：与服务器部分的代码存在重复，可以创建一个独立的配置工具类来对其进行修改，可以消除重复
void tcpclient::loadconfig()
{
    QFile file(":/client.config");
    if(file.open(QIODevice::ReadOnly))
    {
        QByteArray baData= file.readAll();
        QString strData=baData.toStdString().c_str();
        qDebug() << strData;
        file.close();

        strData.replace("\r\n"," ");
        qDebug() << strData;

        QStringList strList =strData.split(" ");
        //for(int i=0;i < strList.size();i++)
        //{
        //qDebug()<<"--->"<<strList[i];
        //}
        m_strIP = strList.at(0);
        m_usPort=strList.at(1).toUShort();
        qDebug() <<"IP"<<m_strIP<<"Port"<<m_usPort;
    }
    else
    {
        QMessageBox::critical(this,"open config","open config failed");
    }
}

tcpclient &tcpclient::getinstance()
{
    static tcpclient instance;
    return instance;
}

QTcpSocket &tcpclient::getTcpSocket()
{
    return m_tcpSocket;
}

QString tcpclient::loginName()
{
    return m_strLoginName;
}

QString tcpclient::curPath()
{
    return m_strCurPath;
}

void tcpclient::setCurPath(QString strCurPath)
{
    m_strCurPath = strCurPath;
}

void tcpclient::showConnect()
{
    QMessageBox::information(this,"连接服务器","连接服务器成功");
}

void tcpclient::resvMsg()
{
    if(!OpeWidget::getInstance().getBook()->getDownloadStatus())
    {
        qDebug()<<m_tcpSocket.bytesAvailable();
        uint uiPDULen = 0;
        m_tcpSocket.read((char*)&uiPDULen,sizeof(uint));
        uint uiMsgLen = uiPDULen-sizeof(PDU);
        PDU *pdu=mkPDU(uiMsgLen);
        m_tcpSocket.read((char*)pdu+sizeof(uint),uiPDULen-sizeof(uint));
        switch(pdu->uiMsgType)
        {
        case ENUM_MSG_TYPE_REGIST_RESPOND:
        {
            if(0==strcmp(pdu->caData,REGIST_OK))
            {
                QMessageBox::information(this,"注册",REGIST_OK);
            }
            else if(0==strcmp(pdu->caData,REGIST_FAILED))
            {
                QMessageBox::warning(this,"注册",REGIST_FAILED);
            }
            break;
        }
        case ENUM_MSG_TYPE_LOGIN_RESPOND:
        {
            if(0==strcmp(pdu->caData,LOGIN_OK))
            {
                m_strCurPath = QString("./%1").arg(m_strLoginName);
                QMessageBox::information(this,"登录",LOGIN_OK);
                OpeWidget::getInstance().show();
                this->hide();
            }
            else if(0==strcmp(pdu->caData,LOGIN_FAILED))
            {
                QMessageBox::warning(this,"登录",LOGIN_FAILED);
            }
            break;
        }
        case ENUM_MSG_TYPE_ALL_ONLINE_RESPOND:
        {
            OpeWidget::getInstance().getFriend()->showAllOnlineUser(pdu);
            break;
        }
        case ENUM_MSG_TYPE_SEARCH_USER_RESPOND:
        {
            if(0==strcmp(SEARCH_USER_NO,pdu->caData))
            {
                QMessageBox::information(this,"搜索",QString("%1: not exist").arg(OpeWidget::getInstance().getFriend()->m_strSearchName));
            }
            else if(0==strcmp(SEARCH_USER_ONLINE,pdu->caData))
            {
                QMessageBox::information(this,"搜索",QString("%1: online").arg(OpeWidget::getInstance().getFriend()->m_strSearchName));
            }
            else if(0==strcmp(SEARCH_USER_OFFLINE,pdu->caData))
            {
                QMessageBox::information(this,"搜索",QString("%1: offline").arg(OpeWidget::getInstance().getFriend()->m_strSearchName));
            }
            break;
        }
        case ENUM_MSG_TYPE_ADD_FRIEND_REQUEST:
        {
            char caName[32] = {'\0'};
            strncpy(caName,pdu->caData+32,32);
            int ret = QMessageBox::information(this,"添加好友",QString("%1 want to add you as friend?").arg(caName)
                                               ,QMessageBox::Yes,QMessageBox::No);
            PDU *respdu = mkPDU(0);
            strncpy(respdu->caData, pdu->caData, 32); // 被加好友者用户名
            strncpy(respdu->caData + 32, pdu->caData + 32, 32); // 加好友者用户名
            if(ret == QMessageBox::Yes)
            {
                respdu->uiMsgType = ENUM_MSG_TYPE_ADD_FRIEND_AGREE;
            }
            else
            {
                respdu->uiMsgType = ENUM_MSG_TYPE_ADD_FRIEND_REFUSE;
            }
            m_tcpSocket.write((char*)respdu,respdu->uiPDULen);
            free(respdu);
            respdu = NULL;
            break;
        }
        case ENUM_MSG_TYPE_ADD_FRIEND_RESPOND:
        {
            QMessageBox::information(this,"添加好友",pdu->caData);
            break;
        }
        case ENUM_MSG_TYPE_ADD_FRIEND_AGREE: // 对方同意加好友
        {
            QMessageBox::information(this, "添加好友", QString("%1 已同意您的好友申请！").arg(pdu->caData));
            break;
        }
        case ENUM_MSG_TYPE_ADD_FRIEND_REFUSE: // 对方拒绝加好友
        {
            QMessageBox::information(this, "添加好友", QString("%1 已拒绝您的好友申请！").arg(pdu->caData));
            break;
        }
        case ENUM_MSG_TYPE_FLUSH_FRIEND_RESPOND:
        {
            OpeWidget::getInstance().getFriend()->updateFriendList(pdu);
            break;
        }
        case ENUM_MSG_TYPE_DELETE_FRIEND_RESPOND:
        {
            QMessageBox::information(this,"删除好友",DEL_FRIEND_OK);
            break;
        }
        case ENUM_MSG_TYPE_PRIVATE_CHAT_REQUEST:
        {
            if(PrivateChat::getinstance().isHidden())
            {
                PrivateChat::getinstance().show();
            }
            char caSendName[32]={'\0'};
            memcpy(caSendName,pdu->caData,32);
            QString strSendName=caSendName;
            PrivateChat::getinstance().setChatName(strSendName);
            PrivateChat::getinstance().updateMsg(pdu);
            break;
        }
        case ENUM_MSG_TYPE_GROUP_CHAT_REQUEST:
        {
            OpeWidget::getInstance().getFriend()->updateGroupMsg(pdu);
            break;
        }
        case ENUM_MSG_TYPE_CREATE_DIR_RESPOND:
        {
            QMessageBox::information(this,"创建文件",pdu->caData);
            break;
        }
        case ENUM_MSG_TYPE_FLUSH_FILE_RESPOND:
        {
            OpeWidget::getInstance().getBook()->updateFileList(pdu);
            QString strEnterDir =OpeWidget::getInstance().getBook()->enterDir();
            if(!strEnterDir.isEmpty())
            {
                m_strCurPath =  m_strCurPath+"/"+strEnterDir;
                qDebug()<<"enter dir:"<<m_strCurPath;
            }
            break;
        }
        case ENUM_MSG_TYPE_DEL_DIR_RESPOND:
        {
            QMessageBox::information(this,"删除文件夹",pdu->caData);
            break;
        }
        case ENUM_MSG_TYPE_RENAME_FILE_RESPOND:
        {
            QMessageBox::information(this,"重命名文件夹",pdu->caData);
            break;
        }
        case ENUM_MSG_TYPE_ENTER_DIR_RESPOND:
        {
            OpeWidget::getInstance().getBook()->ClearEnterDir();
            QMessageBox::information(this,"进入文件夹",pdu->caData);
            break;
        }
        case ENUM_MSG_TYPE_DEL_FILE_RESPOND:
        {
            QMessageBox::information(this,"删除文件",pdu->caData);
            break;
        }
        case ENUM_MSG_TYPE_UPLOAD_FILE_RESPOND:
        {
            QMessageBox::information(this,"上传文件",pdu->caData);
            break;
        }
        case ENUM_MSG_TYPE_DOWNLOAD_FILE_RESPOND:
        {
            qDebug()<<"pdu->caData:"<<pdu->caData;
            char caFileName[32] = {'\0'};
            sscanf(pdu->caData,"%s %lld",caFileName,&(OpeWidget::getInstance().getBook()->m_iTotal));
            if(strlen(caFileName) > 0 && OpeWidget::getInstance().getBook()->m_iTotal > 0)
            {
                OpeWidget::getInstance().getBook()->setDownloadStatus(true);
                //qDebug()<<":)"<<OpeWidget::getInstance().getBook()->getDownloadStatus();
                m_file.setFileName(OpeWidget::getInstance().getBook()->getSaveFilePath());
                if(!m_file.open(QIODevice::WriteOnly))
                {
                    QMessageBox::warning(this,"下载文件","获得保存文件的路径失败");
                }

            }
            break;
        }
        case ENUM_MSG_TYPE_SHARE_FILE_RESPOND:
        {
            QMessageBox::information(this,"分享文件",pdu->caData);
            break;
        }
        case ENUM_MSG_TYPE_SHARE_FILE_NOTE:
        {
            char *pPath = new char[pdu->uiMsgLen];
            mempcpy(pPath,pdu->caMsg,pdu->uiMsgLen);
            qDebug() << "pPath:" << pPath;
            char *pos = strrchr(pPath,'/');
            if(NULL != pos)
            {
                pos++;
                QString strNote = QString("%1 share file->%2 \n Do you accept?").arg(pdu->caData).arg(pos);
                int ret = QMessageBox::question(this,"分享文件",strNote);
                if (ret == QMessageBox::Yes)
                {
                    PDU *respdu = mkPDU(pdu->uiMsgLen);
                    respdu->uiMsgType = ENUM_MSG_TYPE_SHARE_FILE_NOTE_RESPOND;
                    memcpy(respdu->caMsg,pdu->caMsg,pdu->uiMsgLen);
                    QString strName = tcpclient::getinstance().loginName();
                    strcpy(respdu->caData,strName.toStdString().c_str());
                    m_tcpSocket.write((char*)respdu,respdu->uiPDULen);
                    free(respdu);
                    respdu = NULL;
                }
            }
            break;
        }
        case ENUM_MSG_TYPE_MOVE_FILE_RESPOND:
        {
            QMessageBox::information(this,"移动文件",pdu->caData);
            break;
        }

        default:
            break;
        }
        free(pdu);
        pdu=NULL;
    }
    else
    {
        Book *pBook = OpeWidget::getInstance().getBook();
        QByteArray buffer = m_tcpSocket.readAll();
        m_file.write(buffer);
        pBook->m_iRecved += buffer.size();
        qDebug()<<"buffer.size()="<<buffer.size();
        if(pBook->m_iRecved == pBook->m_iTotal)
        {
            m_file.close();
            pBook->m_iRecved = 0;
            pBook->m_iTotal = 0;
            pBook->setDownloadStatus(false);
            QMessageBox::information(this,"下载文件","下载文件成功");
        }
        else if(pBook->m_iRecved > pBook->m_iTotal)
        {
            m_file.close();
            pBook->m_iRecved = 0;
            pBook->m_iTotal = 0;
            pBook->setDownloadStatus(false);
            QMessageBox::critical(this,"下载文件","下载文件失败");
        }
    }
}
/*
void tcpclient::on_send_pd_clicked()
{
    QString strMsg=ui->lineEdit->text();
    if(!strMsg.isEmpty())
    {
        PDU *pdu=mkPDU(strMsg.size());
        pdu->uiMsgType=6666;
        memcpy(pdu->caMsg,strMsg.toStdString().c_str(),strMsg.size());
        m_tcpSocket.write((char*)pdu,pdu->uiPDULen);
        free(pdu);
        pdu=NULL;
    }
    else
    {
        QMessageBox::warning(this,"信息发送","发送的信息不能为空");
    }
}
*/

void tcpclient::on_login_pb_clicked()
{
    QString strName=ui->name_le->text();
    QString strPwd=ui->pwd_le->text();

    if(!strName.isEmpty() && !strPwd.isEmpty())
    {
        m_strLoginName = strName;
        PDU *pdu=mkPDU(0);
        pdu->uiMsgType=ENUM_MSG_TYPE_LOGIN_REQUEST;
        strncpy(pdu->caData,strName.toStdString().c_str(),32);
        strncpy(pdu->caData+32,strPwd.toStdString().c_str(),32);
        m_tcpSocket.write((char*)pdu,pdu->uiPDULen);
        free(pdu);
        pdu=NULL;
    }
    else
    {
        QMessageBox::critical(this,"登录","登录失败:用户名和密码均不能为空");
    }
}


void tcpclient::on_regist_pb_clicked()
{
    QString strName=ui->name_le->text();
    QString strPwd=ui->pwd_le->text();

    if(!strName.isEmpty() && !strPwd.isEmpty())
    {
        PDU *pdu=mkPDU(0);
        pdu->uiMsgType=ENUM_MSG_TYPE_REGIST_REQUEST;
        strncpy(pdu->caData,strName.toStdString().c_str(),32);
        strncpy(pdu->caData+32,strPwd.toStdString().c_str(),32);
        m_tcpSocket.write((char*)pdu,pdu->uiPDULen);
        free(pdu);
        pdu=NULL;
    }
    else
    {
        QMessageBox::critical(this,"注册","注册失败:用户名和密码均不能为空");
    }
}


void tcpclient::on_logout_lb_clicked()
{

}

