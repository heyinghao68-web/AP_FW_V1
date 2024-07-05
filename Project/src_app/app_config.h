
#ifndef __APP_CONFIG_H__
#define __APP_CONFIG_H__

#define DEBUG_NOR_BAT 1//测试，电池正常电量
#define USE_48MHZ_SYSCLK 1   // 1：使用48Mhz 0:64Mhz
#define KEEP_SEND_WHEN_ERR 1 // 1：就算发送失败，仍继续发送
#define USE_LPUART 0         // 使用lpuasrt
#define DEBUG_MASTER 0       // 显示耳机主从
#define DEBUG_54_CMD 1       // 显示54命令

#define DEBUG_NO_USE_BUD_DET 1 // 禁止bud det部分，（硬件不稳定，影响调试）

#define DEBUG_UART_DATA 0 // 串口数据字符串格式
#define DEBUG_STATE 1     // 调试-显示灯状态

#define USE_NEW_BORAD 1 // 新版子 1：使用

#define DEBUG_UART_SHORT 0 // 1：通讯debug数据缩短
#define DEBUG_BUD_BAT 1    // 1：调试耳机电量

#define DEBUG_IN_SLEEP 1 // 休眠模式下jlnk调试

extern unsigned char _debug;
#define DEBUG_LOG_EN(x) _debug = x;

#define DEBUG_LOG(s, ...)         \
    if (_debug)                   \
    {                             \
        printf(s, ##__VA_ARGS__); \
    }

#endif
