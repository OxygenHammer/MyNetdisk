#include "tcpclient.h"
//#include "opewidget.h"

#include <QApplication>
#include <QLocale>
#include <QTranslator>



int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QTranslator translator;
    const QStringList uiLanguages = QLocale::system().uiLanguages();
    for (const QString &locale : uiLanguages) {
        const QString baseName = "TcpClient1_" + QLocale(locale).name();
        if (translator.load(":/i18n/" + baseName)) {
            a.installTranslator(&translator);
            break;
        }
    }

    //Friend w;
    //w.show();

    //Online w;
    //w.show();

   // OpeWidget w;
    //w.show();

    //tcpclient w;
    //w.show();

    tcpclient::getinstance().show();

    return a.exec();
}
