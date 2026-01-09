#ifndef PROTOCOL_H
#define PROTOCOL_H


#include<stdlib.h>
#include<unistd.h>
#include<string.h>

typedef unsigned int uint;

#define REGIST_OK "regist ok"
#define REGIST_FAILED "regist failed : name exited"
#define LOGIN_OK "login ok"
#define LOGIN_FAILED "login failed : name or pwd error or relogin"
#define SEARCH_USER_NO "no search the people"
#define SEARCH_USER_ONLINE "online"
#define SEARCH_USER_OFFLINE "offline"
#define UNKNOW_ERROR "unknow error"
#define EXISTED_FRIEND "friend existed"
#define ADD_FRIEND_OFFLINE "add friend offline"
#define ADD_FRIEND_OFFLINE "add friend offline"
#define ADD_FRIEND_NO_EXIST "user no exist"
#define DEL_FRIEND_OK "delete friend ok"
#define DIR_NO_EXIST "cur dir not exist"
#define FILE_NAME_EXIST "file no exist"
#define CREATE_DIR_OK "create dir ok"
#define DEL_DIR_OK "delete dir ok"
#define DEL_DIR_FAILURED "delete dir failured:is regular file"
#define RENAME_FILE_OK "rename file ok"
#define RENAME_FILE_FAILURED "rename file failured"
#define ENTER_DIR_FAILURED "enter dir failured:is reluger file"
#define DEL_FILE_OK "delete file ok"
#define DEL_FILE_FAILURED "delete file failured:is dir"
#define UPLOAD_FILE_OK "upload file ok"
#define UPLOAD_FILE_FAILURED "upload file failured"
#define MOVE_FILE_OK "move file ok"
#define MOVE_FILE_FAILURED "move file failured:is regular file"
#define COMMON_ERR "operate failed:system is busy"


enum ENUM_MSG_TYPE
{
    ENUM_MSG_TYPE_min=0,
    ENUM_MSG_TYPE_REGIST_REQUEST,//注册请求
    ENUM_MSG_TYPE_REGIST_RESPOND,//注册回复
    ENUM_MSG_TYPE_LOGIN_REQUEST,//登录请求
    ENUM_MSG_TYPE_LOGIN_RESPOND,//登录回复
    ENUM_MSG_TYPE_ALL_ONLINE_REQUEST,//查看在线用户请求
    ENUM_MSG_TYPE_ALL_ONLINE_RESPOND,//查看在线用户回复
    ENUM_MSG_TYPE_SEARCH_USER_REQUEST,//搜索用户请求
    ENUM_MSG_TYPE_SEARCH_USER_RESPOND,//搜索用户回复
    ENUM_MSG_TYPE_ADD_FRIEND_REQUEST,//添加好友请求
    ENUM_MSG_TYPE_ADD_FRIEND_RESPOND,//添加好友回复
    ENUM_MSG_TYPE_ADD_FRIEND_AGREE,//添加好友接受
    ENUM_MSG_TYPE_ADD_FRIEND_REFUSE,//添加好友拒绝
    ENUM_MSG_TYPE_FLUSH_FRIEND_REQUEST,//刷新好友请求
    ENUM_MSG_TYPE_FLUSH_FRIEND_RESPOND,//刷新好友回复
    ENUM_MSG_TYPE_DELETE_FRIEND_REQUEST,//删除好友请求
    ENUM_MSG_TYPE_DELETE_FRIEND_RESPOND,//删除好友回复
    ENUM_MSG_TYPE_PRIVATE_CHAT_REQUEST,//私聊请求
    ENUM_MSG_TYPE_PRIVATE_CHAT_RESPOND,//私聊回复
    ENUM_MSG_TYPE_GROUP_CHAT_REQUEST,//群聊请求
    ENUM_MSG_TYPE_GROUP_CHAT_RESPOND,//群聊回复
    ENUM_MSG_TYPE_CREATE_DIR_REQUEST,//创建文件夹请求
    ENUM_MSG_TYPE_CREATE_DIR_RESPOND,//创建文件夹回复
    ENUM_MSG_TYPE_FLUSH_FILE_REQUEST,//刷新文件请求
    ENUM_MSG_TYPE_FLUSH_FILE_RESPOND,//刷新文件回复
    ENUM_MSG_TYPE_DEL_DIR_REQUEST,//删除目录请求
    ENUM_MSG_TYPE_DEL_DIR_RESPOND,//删除目录回复
    ENUM_MSG_TYPE_RENAME_FILE_REQUEST,//重命名文件请求
    ENUM_MSG_TYPE_RENAME_FILE_RESPOND,//重命名文件回复
    ENUM_MSG_TYPE_ENTER_DIR_REQUEST,//进入文件夹请求
    ENUM_MSG_TYPE_ENTER_DIR_RESPOND,//进入文件夹回复
    ENUM_MSG_TYPE_DEL_FILE_REQUEST,//删除文件请求
    ENUM_MSG_TYPE_DEL_FILE_RESPOND,//删除文件回复
    ENUM_MSG_TYPE_UPLOAD_FILE_REQUEST,//上传文件请求
    ENUM_MSG_TYPE_UPLOAD_FILE_RESPOND,//上传文件回复
    ENUM_MSG_TYPE_DOWNLOAD_FILE_REQUEST,//下载文件请求
    ENUM_MSG_TYPE_DOWNLOAD_FILE_RESPOND,//下载文件回复
    ENUM_MSG_TYPE_MOVE_FILE_REQUEST,//移动文件请求
    ENUM_MSG_TYPE_MOVE_FILE_RESPOND,//移动文件回复
    ENUM_MSG_TYPE_SHARE_FILE_REQUEST,//分享文件请求
    ENUM_MSG_TYPE_SHARE_FILE_RESPOND,//分享文件回复
    ENUM_MSG_TYPE_SHARE_FILE_NOTE,//分享文件通知
    ENUM_MSG_TYPE_SHARE_FILE_NOTE_RESPOND,//接收分享的文件回复

    /*
    ENUM_MSG_TYPE_REQUEST,
    ENUM_MSG_TYPE_RESPOND,
    */

    ENUM_MSG_TYPE_max=0x00ffffffff,
};

struct FileInfo
{
    char caFileName[32];//文件名
    int iFileType;//文件类型

};

struct PDU
{
    uint uiPDULen;//总的协议数据单元大小
    uint uiMsgType;//消息类型，用于给服务器和客户端判断该如何处理信息
    char caData[64];//固定的信息数组，用于存放大小固定的用户名等
    uint uiMsgLen;//实际消息长度
    int caMsg[];//实际消息
    //这是一个柔性数组，可以用于存放不知具体大小的文件或聊天内容
};

PDU *mkPDU(uint uiMsgLen);

#endif // PROTOCOL_H
