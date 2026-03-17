#ifndef MAIL_TYPE_H_
#define MAIL_TYPE_H_

// 消息类型枚举
enum class MAIL_T {
    MAIL_LOAD_DATA = 1,
    MAIL_UPDATE_VIEW = 2,
    MAIL_SAVE_DATA = 3,
    MAIL_MODULE1_SPECIFIC = 100,
    MAIL_MODULE2_SPECIFIC = 200
};

#endif // MAIL_TYPE_H_