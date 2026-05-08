#ifndef OPEDB_H
#define OPEDB_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QDir>
#include <QProcess>
#include <QStringList>
#include <QCoreApplication>

class OpeDB : public QObject
{
    Q_OBJECT
public:
    explicit OpeDB(QObject *parent = nullptr);
    static OpeDB& getInstance();
    void init();
    ~OpeDB();

    bool handleRegist(const char *name,const char *pwd);
    bool handleLogin(const char *name,const char *pwd);
    void handleOffline(const char *name);
    QStringList handleAllOnline();
    int handleSearchUser(const char *name);
    int handleAddFriend(const char *pername,const char *name);
    void handleAddFriendAgree(const char *addedName, const char *sourceName); // 处理同意好友申请
    int getIdByUserName(const char *name);                // 根据用户名获取用户id
    QStringList handleFlushFriend(const char *name);
    bool handleDelFriend(const char *name,const char *friendname);

signals:
public slots:
private:
    QSqlDatabase m_db;  //连接数据库


};

#endif // OPEDB_H
