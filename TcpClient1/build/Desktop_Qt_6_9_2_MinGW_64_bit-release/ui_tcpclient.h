/********************************************************************************
** Form generated from reading UI file 'tcpclient.ui'
**
** Created by: Qt User Interface Compiler version 6.9.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_TCPCLIENT_H
#define UI_TCPCLIENT_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_tcpclient
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout_2;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout_2;
    QLabel *name_lab;
    QLineEdit *name_le;
    QHBoxLayout *horizontalLayout_3;
    QLabel *pwd_lab;
    QLineEdit *pwd_le;
    QPushButton *login_pb;
    QHBoxLayout *horizontalLayout;
    QPushButton *regist_pb;
    QSpacerItem *horizontalSpacer;
    QPushButton *logout_lb;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *tcpclient)
    {
        if (tcpclient->objectName().isEmpty())
            tcpclient->setObjectName("tcpclient");
        tcpclient->resize(748, 421);
        centralwidget = new QWidget(tcpclient);
        centralwidget->setObjectName("centralwidget");
        verticalLayout_2 = new QVBoxLayout(centralwidget);
        verticalLayout_2->setObjectName("verticalLayout_2");
        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName("verticalLayout");
        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        name_lab = new QLabel(centralwidget);
        name_lab->setObjectName("name_lab");
        QFont font;
        font.setPointSize(20);
        name_lab->setFont(font);

        horizontalLayout_2->addWidget(name_lab);

        name_le = new QLineEdit(centralwidget);
        name_le->setObjectName("name_le");
        name_le->setFont(font);

        horizontalLayout_2->addWidget(name_le);


        verticalLayout->addLayout(horizontalLayout_2);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        pwd_lab = new QLabel(centralwidget);
        pwd_lab->setObjectName("pwd_lab");
        pwd_lab->setFont(font);

        horizontalLayout_3->addWidget(pwd_lab);

        pwd_le = new QLineEdit(centralwidget);
        pwd_le->setObjectName("pwd_le");
        pwd_le->setFont(font);
        pwd_le->setEchoMode(QLineEdit::EchoMode::Password);

        horizontalLayout_3->addWidget(pwd_le);


        verticalLayout->addLayout(horizontalLayout_3);

        login_pb = new QPushButton(centralwidget);
        login_pb->setObjectName("login_pb");
        login_pb->setFont(font);

        verticalLayout->addWidget(login_pb);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        regist_pb = new QPushButton(centralwidget);
        regist_pb->setObjectName("regist_pb");
        regist_pb->setFont(font);

        horizontalLayout->addWidget(regist_pb);

        horizontalSpacer = new QSpacerItem(28, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        logout_lb = new QPushButton(centralwidget);
        logout_lb->setObjectName("logout_lb");
        logout_lb->setFont(font);

        horizontalLayout->addWidget(logout_lb);


        verticalLayout->addLayout(horizontalLayout);


        verticalLayout_2->addLayout(verticalLayout);

        tcpclient->setCentralWidget(centralwidget);
        menubar = new QMenuBar(tcpclient);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 748, 18));
        tcpclient->setMenuBar(menubar);
        statusbar = new QStatusBar(tcpclient);
        statusbar->setObjectName("statusbar");
        tcpclient->setStatusBar(statusbar);

        retranslateUi(tcpclient);

        QMetaObject::connectSlotsByName(tcpclient);
    } // setupUi

    void retranslateUi(QMainWindow *tcpclient)
    {
        tcpclient->setWindowTitle(QCoreApplication::translate("tcpclient", "tcpclient", nullptr));
        name_lab->setText(QCoreApplication::translate("tcpclient", "\347\224\250\346\210\267\345\220\215:", nullptr));
        pwd_lab->setText(QCoreApplication::translate("tcpclient", "\345\257\206   \347\240\201:", nullptr));
        login_pb->setText(QCoreApplication::translate("tcpclient", "\347\231\273\345\275\225", nullptr));
        regist_pb->setText(QCoreApplication::translate("tcpclient", "\346\263\250\345\206\214", nullptr));
        logout_lb->setText(QCoreApplication::translate("tcpclient", "\346\263\250\351\224\200", nullptr));
    } // retranslateUi

};

namespace Ui {
    class tcpclient: public Ui_tcpclient {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_TCPCLIENT_H
