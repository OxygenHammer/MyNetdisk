#ifndef TCPCLIENT_H
#define TCPCLIENT_H

#include <QMainWindow>
#include <QFile>
#include <QFileInfo>
#include <QTcpSocket>
#include "protocol.h"
#include "opewidget.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class tcpclient;
}
QT_END_NAMESPACE

class tcpclient : public QMainWindow
{
    Q_OBJECT

public:
    tcpclient(QWidget *parent = nullptr);
    ~tcpclient();
    void loadconfig();

    static tcpclient &getinstance();
    QTcpSocket &getTcpSocket();
    QString loginName();
    QString curPath();
    void setCurPath(QString strCurPath);


public slots:
    void showConnect();
    void resvMsg();
private slots:
    //void on_send_pd_clicked();

    void on_login_pb_clicked();

    void on_regist_pb_clicked();

    void on_logout_lb_clicked();

private:
    Ui::tcpclient *ui;
    QString m_strIP;
    quint16 m_usPort;
    QString m_strLoginName;
    QString m_strCurPath;
    QFile m_file;

    //连接服务器，和服务器进行数据交互
    QTcpSocket m_tcpSocket;


};
#endif // TCPCLIENT_H
