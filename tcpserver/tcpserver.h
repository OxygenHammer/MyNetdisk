#ifndef TCPSERVER_H
#define TCPSERVER_H

#include <QMainWindow>
#include<QFile>
#include "mytcpserver.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class tcpserver;
}
QT_END_NAMESPACE

class tcpserver : public QMainWindow
{
    Q_OBJECT

public:
    tcpserver(QWidget *parent = nullptr);
    ~tcpserver();

    void loadconfig();

private:
    Ui::tcpserver *ui;
    QString m_strIP;
    quint16 m_usPort;
};
#endif // TCPSERVER_H
