/********************************************************************************
** Form generated from reading UI file 'tcpserver.ui'
**
** Created by: Qt User Interface Compiler version 6.9.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_TCPSERVER_H
#define UI_TCPSERVER_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_tcpserver
{
public:
    QWidget *centralwidget;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *tcpserver)
    {
        if (tcpserver->objectName().isEmpty())
            tcpserver->setObjectName("tcpserver");
        tcpserver->resize(800, 600);
        centralwidget = new QWidget(tcpserver);
        centralwidget->setObjectName("centralwidget");
        tcpserver->setCentralWidget(centralwidget);
        menubar = new QMenuBar(tcpserver);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 18));
        tcpserver->setMenuBar(menubar);
        statusbar = new QStatusBar(tcpserver);
        statusbar->setObjectName("statusbar");
        tcpserver->setStatusBar(statusbar);

        retranslateUi(tcpserver);

        QMetaObject::connectSlotsByName(tcpserver);
    } // setupUi

    void retranslateUi(QMainWindow *tcpserver)
    {
        tcpserver->setWindowTitle(QCoreApplication::translate("tcpserver", "tcpserver", nullptr));
    } // retranslateUi

};

namespace Ui {
    class tcpserver: public Ui_tcpserver {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_TCPSERVER_H
