#define _DEBUG_DATA_ 1 //串口数据字符串格式
#define DEBUG_STATE 1//调试状态

#define   USE_NEW_BORAD  0//新版子 1：使用

extern unsigned char _debug;
#define DEBUG_LOG_EN(x)    _debug = x;       

#define DEBUG_LOG(s, ...)           \
        if(_debug){printf(s, ##__VA_ARGS__);}