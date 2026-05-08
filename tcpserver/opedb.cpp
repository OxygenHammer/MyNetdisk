#include "opedb.h"
#include<QMessageBox>
#include<QDebug>

//用于存放数据库相关的函数


OpeDB::OpeDB(QObject *parent)
    : QObject{parent}
{
    m_db=QSqlDatabase::addDatabase("QSQLITE");//添加数据库
}

OpeDB &OpeDB::getInstance()
{
    static OpeDB instance;//实例化
    return instance;
}

void OpeDB::init()//数据库初始化
{
    m_db.setHostName("localhost");
    QString dbPath = QCoreApplication::applicationDirPath() + "/cloud.db";
    //m_db.setDatabaseName("C:/Users/21034/Desktop/project/MyNetdisk/tcpserver/cloud.db");绝对寻址
    QDir dir(QCoreApplication::applicationDirPath());

    if (QFile::exists(dbPath)) {
        qDebug() << "cloud.db 已存在，路径：" << dbPath;
    }
    else{
        QStringList arguments;
        arguments << dbPath << ".quit";
        int exitCode = QProcess::execute("sqlite3",arguments);
        if (exitCode != 0) {
            qDebug() << "执行命令失败，退出码：" << exitCode;
        }
    }

    m_db.setDatabaseName(dbPath);//相对寻址
    if(m_db.open())
    {
        QSqlQuery query;
        // 检查用户表是否存在
        QString checkTableQuery = "SELECT name FROM sqlite_master WHERE type='table' AND name='userInfo'";
        if (!query.exec(checkTableQuery))
        {
            QMessageBox::critical(NULL, "错误", "查询用户表失败");
        }
        if (!query.next())
        {// 表不存在，执行建表语句
            QString createTableQuery = R"(
                create table userInfo (
                    id INTEGER PRIMARY KEY AUTOINCREMENT,
                    name varchar(32),
                    pwd varchar(32),
                    online integer
                    ))";
            if (!query.exec(createTableQuery)) {
                QMessageBox::critical(NULL, "错误", "创建用户表失败");
            }
        }
        checkTableQuery = "SELECT name FROM sqlite_master WHERE type='table' AND name='friend'";
        if (!query.exec(checkTableQuery))
        {
            QMessageBox::critical(NULL, "错误", "查询好友表失败");
        }
        if (!query.next())
        {// 表不存在，执行建表语句
            QString createTableQuery = R"(
            create table friend (
                id INTEGER NOT NULL,
                friendId INTEGER NOT NULL,
                primary key(id,friendId)
            ))";
            if (!query.exec(createTableQuery)) {
                QMessageBox::critical(NULL, "错误", "创建好友表失败");
            }
        }
    }
    else
    {
        QMessageBox::critical(NULL,"打开数据库","打开数据库失败");
    }

}

OpeDB::~OpeDB()
{
    m_db.close();
}

bool OpeDB::handleRegist(const char *name, const char *pwd)
{
    //在用户表中插入用户的用户名与密码（注册）
    if(name==NULL || pwd==NULL)
    {
        return false;
    }
    QString data =QString("insert into userInfo(name,pwd,online) values(\'%1\',\'%2\',0)").arg(name).arg(pwd);
    QSqlQuery query;
    return query.exec(data);
}

bool OpeDB::handleLogin(const char *name, const char *pwd)
{
    if(name==NULL || pwd==NULL)
    {
        return false;
    }
    QString data =QString("select * from userInfo where name=\'%1\' and pwd=\'%2\' and online=0").arg(name).arg(pwd);
    //找到用户名与密码均匹配，且在线状态为0（不在线）的一行
    QSqlQuery query;
    query.exec(data);
    if(query.next())
    {
        QString data =QString("update userInfo set online=1 where name=\'%1\' and pwd=\'%2\'").arg(name).arg(pwd);
        //将其在线状态更新为1(已在线)
        QSqlQuery query;
        query.exec(data);
        return true;
    }
    else
    {
        return false;
    }
}

void OpeDB::handleOffline(const char *name)
{
    if(name==NULL)
    {
        qDebug()<<"name is NULL";
        return;
    }
    QString data =QString("update userInfo set online=0 where name=\'%1\'").arg(name);
    QSqlQuery query;
    query.exec(data);

}

QStringList OpeDB::handleAllOnline()
{
    QString data =QString("select name from userInfo where online = 1");
    QSqlQuery query;
    query.exec(data);
    QStringList result;
    result.clear();

    while(query.next())
    {
        result.append(query.value(0).toString());
    }
    return result;
}

int OpeDB::handleSearchUser(const char *name)
{
    if(NULL == name)
    {
        return -1;
    }
    QString data =QString("select online from userInfo where name=\'%1\'").arg(name);
    QSqlQuery query;
    query.exec(data);
    if(query.next())
    {
        int ret = query.value(0).toInt();
        if(ret == 1)
        {
            return 1;
        }
        else if(ret == 0)
        {
            return 0;
        }
    }
    else
    {
        return -1;
    }
}

int OpeDB::handleAddFriend(const char *pername, const char *name)
{
    if(NULL == pername || NULL == name)
    {
        return -1;
    }
    QString data = QString("select * from friend where (id=(select id from userInfo where name=\'%1\') "
                           "and friendId = (select id from userInfo where name=\'%2\')) "
                           "or (id=(select id from userInfo where name=\'%3\')"
                           "and friendId = (select id from userInfo where name=\'%4\'))").arg(pername).arg(name).arg(name).arg(pername);
    QSqlQuery query;
    query.exec(data);
    if(query.next())
    {
        return 0;//双方已是好友
    }
    else
    {
        QString data =QString("select online from userInfo where name=\'%1\'").arg(pername);
        QSqlQuery query;
        query.exec(data);
        if(query.next())
        {
            int ret = query.value(0).toInt();
            if(ret == 1)
            {
                return 1;//在线
            }
            else if(ret == 0)
            {
                return 2;//不在线
            }
        }
        else
        {
            return 3;//不存在
        }
    }
}

void OpeDB::handleAddFriendAgree(const char *addedName, const char *sourceName)
{
    if(NULL == addedName || NULL == sourceName)
    {
        return;
    }
    int sourceUserId = -1;
    int addedUserId = -1;
    sourceUserId = getIdByUserName(sourceName);
    addedUserId = getIdByUserName(addedName);
    qDebug() << sourceUserId << " " << addedUserId;
    QString strQuery = QString("insert into friend values(%1, %2) ").arg(sourceUserId).arg(addedUserId);
    QSqlQuery query;
    query.exec(strQuery);
    return;
}

int OpeDB::getIdByUserName(const char *name)
{
    if(NULL == name)
    {
        return -1;
    }
    QString data = QString("select id from userInfo where name=\'%1\'").arg(name);
    QSqlQuery query;
    query.exec(data);
    qDebug() << data;
    if(query.next())
    {
        return query.value(0).toInt();
    }
    else
    {
        return -1; // 不存在该用户
    }
}

QStringList OpeDB::handleFlushFriend(const char *name)
{
    QStringList strFriendList;
    strFriendList.clear();
    if(NULL == name)
    {
        return strFriendList;
    }
    QString data =QString("select name from userInfo where online = 1 "
                           "and id=(select id from friend where friendId=(select id from userInfo where name=\'%1\'))"
                           ).arg(name);
    QSqlQuery query;
    query.exec(data);
    while(query.next())
    {
        strFriendList.append(query.value(0).toString());
        qDebug()<<query.value(0).toString();
    }

    data =QString("select name from userInfo where online = 1 "
                           "and id=(select friendId from friend where id=(select id from userInfo where name=\'%1\'))"
                           ).arg(name);
    query.exec(data);
    while(query.next())
    {
        strFriendList.append(query.value(0).toString());
        qDebug()<<query.value(0).toString();
    }
    return strFriendList;
}

bool OpeDB::handleDelFriend(const char *name, const char *friendname)
{
    if(NULL==name || friendname==NULL)
    {
        return false;
    }
    QString data =QString("delete from friend where id=(select id from userInfo where name = \'%1\') "
                           "and friendId = (select id from userInfo where name=\'%2\')").arg(name).arg(friendname);
    QSqlQuery query;
    qDebug()<<data;
    query.exec(data);
    data =QString("delete from friend where id=(select id from userInfo where name = \'%1\') "
                           "and friendId = (select id from userInfo where name=\'%2\')").arg(friendname).arg(name);
    query.exec(data);
    return true;

}


