/********************************************************************************
** Form generated from reading UI file 'online.ui'
**
** Created by: Qt User Interface Compiler version 6.9.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ONLINE_H
#define UI_ONLINE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Online
{
public:
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout;
    QListWidget *online_lw;
    QVBoxLayout *verticalLayout;
    QPushButton *addFriend_pb;
    QPushButton *pushButton;
    QPushButton *pushButton_4;
    QPushButton *pushButton_3;

    void setupUi(QWidget *Online)
    {
        if (Online->objectName().isEmpty())
            Online->setObjectName("Online");
        Online->resize(724, 467);
        verticalLayout_2 = new QVBoxLayout(Online);
        verticalLayout_2->setObjectName("verticalLayout_2");
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        online_lw = new QListWidget(Online);
        new QListWidgetItem(online_lw);
        online_lw->setObjectName("online_lw");
        QFont font;
        font.setPointSize(16);
        online_lw->setFont(font);

        horizontalLayout->addWidget(online_lw);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName("verticalLayout");
        addFriend_pb = new QPushButton(Online);
        addFriend_pb->setObjectName("addFriend_pb");
        QFont font1;
        font1.setPointSize(24);
        addFriend_pb->setFont(font1);

        verticalLayout->addWidget(addFriend_pb);

        pushButton = new QPushButton(Online);
        pushButton->setObjectName("pushButton");
        pushButton->setFont(font1);

        verticalLayout->addWidget(pushButton);

        pushButton_4 = new QPushButton(Online);
        pushButton_4->setObjectName("pushButton_4");
        pushButton_4->setFont(font1);

        verticalLayout->addWidget(pushButton_4);

        pushButton_3 = new QPushButton(Online);
        pushButton_3->setObjectName("pushButton_3");
        pushButton_3->setFont(font1);

        verticalLayout->addWidget(pushButton_3);


        horizontalLayout->addLayout(verticalLayout);


        verticalLayout_2->addLayout(horizontalLayout);


        retranslateUi(Online);

        QMetaObject::connectSlotsByName(Online);
    } // setupUi

    void retranslateUi(QWidget *Online)
    {
        Online->setWindowTitle(QCoreApplication::translate("Online", "Form", nullptr));

        const bool __sortingEnabled = online_lw->isSortingEnabled();
        online_lw->setSortingEnabled(false);
        QListWidgetItem *___qlistwidgetitem = online_lw->item(0);
        ___qlistwidgetitem->setText(QCoreApplication::translate("Online", "NULL", nullptr));
        online_lw->setSortingEnabled(__sortingEnabled);

        addFriend_pb->setText(QCoreApplication::translate("Online", "\346\267\273\345\212\240\345\245\275\345\217\213", nullptr));
        pushButton->setText(QCoreApplication::translate("Online", "0", nullptr));
        pushButton_4->setText(QCoreApplication::translate("Online", "PushButton", nullptr));
        pushButton_3->setText(QCoreApplication::translate("Online", "PushButton", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Online: public Ui_Online {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ONLINE_H
