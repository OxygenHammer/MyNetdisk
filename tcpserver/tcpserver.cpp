#include "tcpserver.h"
#include "ui_tcpserver.h"
#include<QByteArray>
#include<QDebug>
#include<QMessageBox>
#include<QHostAddress>

tcpserver::tcpserver(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::tcpserver)
{
    ui->setupUi(this);

    loadconfig();
    MyTcpServer::getInstance().listen(QHostAddress(m_strIP),m_usPort);//启动服务器监听，等待客户端的连接请求
}

tcpserver::~tcpserver()
{
    delete ui;
}

//读取配置文件
void tcpserver::loadconfig()
{
    QFile file(":/server.config");
    if(file.open(QIODevice::ReadOnly))
    {
        QByteArray baData= file.readAll();
        QString strData=baData.toStdString().c_str();
        file.close();
        strData.replace("\r\n"," ");
        QStringList strList =strData.split(" ");
        m_strIP = strList.at(0);
        m_usPort=strList.at(1).toUShort();
        qDebug() <<"IP"<<m_strIP<<"Port"<<m_usPort;
    }
    else
    {
        QMessageBox::critical(this,"open config","open config failed");
    }
}
