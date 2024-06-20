#define _DEBUG_DATA_ 1 // 串口数据字符串格式
#define DEBUG_STATE 1  // 调试状态

#define USE_NEW_BORAD 0 // 新版子 1：使用

#define DEBUG_UART_SHORT 0 // 通讯debug数据缩短
#define DEBUG_BUD_BAT 1    // 调试耳机电量

#define DEBUG_IN_SLEEP 0 // 休眠模式下调试

extern unsigned char _debug;
#define DEBUG_LOG_EN(x) _debug = x;

#define DEBUG_LOG(s, ...)         \
    if (_debug)                   \
    {                             \
        printf(s, ##__VA_ARGS__); \
    }