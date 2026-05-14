#ifndef __APP_COMM_H__
#define __APP_COMM_H__

#include "n32l40x.h"
#include "app_config.h"

//-----------------------------------
// 中断事件
//-----------------------------------
typedef enum
{
    KEY_INT_EVENT_NONE = 0,
    KEY_INT_EVENT_PRESS,
    KEY_INT_EVENT_RELEASE,
} key_int_event_t;

typedef enum
{
    CHG_INT_EVENT_NONE = 0,
    CHG_INT_EVENT_IN,
    CHG_INT_EVENT_OUT,
} chg_int_event_t;

typedef enum
{
    CON_INT_EVENT_NONE = 0,
    CON_INT_EVENT_IN,
    CON_INT_EVENT_OUT,
} con_int_event_t;

typedef enum
{
    LID_INT_EVENT_NONE = 0,
    LID_INT_EVENT_OPEND,
    LID_INT_EVENT_CLOSE,
} lid_int_event_t;

typedef enum
{
    DET_INT_EVENT_NONE = 0,
    DET_INT_EVENT_EXIST,
} det_int_event_t;

typedef struct
{
    con_int_event_t con;    // 充电口 con-det-mcu
    chg_int_event_t chg;    // 充电口
    key_int_event_t key;    // 按键
    lid_int_event_t lid;    // 盖子
    uint8_t gp0;    // gp0--hi
#if USE_GF_P1
    uint8_t gp1;    // gp1--hi
#endif
    uint8_t recv_debug_uart;    // 
    // det_int_event_t det[2]; // det的中断
} int_event_t;

//-----------------------------------
// 事件
//-----------------------------------
typedef enum
{
    BUD_EVENT_NONE = 0,
    BUD_EVENT_IN_BOX_LEFT,
    BUD_EVENT_OUT_BOX_LEFT,
    BUD_EVENT_IN_BOX_RIGHT,
    BUD_EVENT_OUT_BOX_RIGHT,
} bud_event_t;

typedef enum
{
    BUD_EVENT_CONNECT_NONE = 0,
    BUD_EVENT_CONNECT_LEFT,
    BUD_EVENT_DISCONNECT_LEFT,
    BUD_EVENT_CONNECT_RIGHT,
    BUD_EVENT_DISCONNECT_RIGHT,
} bud_connect_event_t;

typedef enum
{
    LID_EVENT_NONE = 0,
    LID_EVENT_OPEN,
    LID_EVENT_CLOSE,
} lid_event_t;

typedef enum
{
    KEY_EVENT_NONE = 0,
// #if KEY_FIRST_PRESS
//     KEY_EVENT_PRESS,
// #endif
    KEY_EVENT_SHORT_PRESS,
    KEY_EVENT_PAIRE_PREPARE, // 按下1秒左右，进入白灯
    KEY_EVENT_PAIRE,
    KEY_EVENT_RESET,
    KEY_EVENT_RELEASE,
} key_event_t;

typedef enum
{
    CHG_EVENT_NONE = 0,
    CHG_EVENT_IN,
    CHG_EVENT_OUT,
} chg_event_t;

typedef enum
{
    POWER_SUPPLY_EVENT_NONE = 0,
    POWER_SUPPLY_EVENT_IN,
    POWER_SUPPLY_EVENT_OUT,
} power_supply_event_t;

typedef enum
{
    CON_EVENT_NONE = 0,
    CON_EVENT_IN,
    CON_EVENT_OUT,
} con_event_t;

typedef enum
{
    CHARGE_EVENT_NONE = 0,
    CHARGE_EVENT_IDLE,
    CHARGE_EVENT_PRE_CHARGING,
    CHARGE_EVENT_CHARGING,
    CHARGE_EVENT_ERR,
    CHARGE_EVENT_FULL,
} charge_event_t;


typedef enum{
    BUDS_MAC_UNKNOWN,
    BUDS_MAC_DISMATCH,
    BUDS_MAC_MATCH,
}buds_match_t;


typedef enum {
    VER_NONE,
    VER_LEFT_NEW,//升级
    VER_RIGHT_NEW,//升级
    VER_LEFT_RIGHT_NEW,//主版本一样，左右有pending
    FW_VER_SAME,
    FW_VER_WAIT_TRANS,//主版本不一样，左或右有pending
} ver_compare_t;

//-----------------------------------
// 事件集
//-----------------------------------
typedef struct
{
    charge_event_t charge;
    con_event_t con;  // 尾插（插入-低电平）con-det-mcu
    chg_event_t chg;  // 尾插（插入-高电平）chg-pg-l
    power_supply_event_t power_supply;  // 尾插 --用这个判断温差
    lid_event_t lid;  // 盖子
    key_event_t key;  // 按键
    int_event_t intr; // 中断
    // 左/右 --进出
    bud_event_t bud; // 耳机（在不在盒）
    // bud_connect_event_t bud_connect; // 耳机（在不在盒）

    // 定时
    uint8_t rtc_timer_event; // rtc的定时，可能会比较久，30s
    // uint8_t timer_50ms;      // TIMER2 --
    uint8_t timer_50ms;      // TIMER2 
    uint8_t main_timer;      // TIMER2 --250ms或者其他
    uint32_t main_timer_1;
#if SUPPORT_PRO1_CP
    uint32_t main_timer_cp;
#endif
#if SUPPORT_P2_USE_100ms
    uint32_t timer_100ms;
#endif
    uint8_t timer_500ms;     // TIMER2 --
    uint8_t timer_1s;       // TIMER2 --
    uint8_t sleep_wakeup_timer;       // 
    uint8_t dfu_cp_timer;       // 
    uint8_t dfu_cp_intr_timer;       // 
    uint8_t dfu_cp_timeout;       //升级中间断开，超时时间 
    // uint8_t cp_run_timer;    

#if SUPPORT_P2_DELAY_COUPLE_WHEN_CLEAR 
    uint8_t delay_couple_timer;       // 
#endif

    //闭盖-超时
    uint8_t lid_close_timeout;
    uint8_t is_sleep_wakeup;
    uint8_t is_gp0_exist;
    uint8_t dfu_get_vaild;
    uint8_t dfu_done;
    uint8_t dfu_ver_diff;//1版本差异，2版本差异超时
    uint8_t bum_mac_dismatch;
    uint8_t power_on;
    uint8_t soc_change;
#if USE_GF_P1
    uint8_t double_click;
#endif
    uint8_t lid_delay_close;
    uint8_t lid_open_when_delay_close;
    // uint8_t lid_open_pair_when_wakeup;
    uint8_t keep_led_state_timer;       // 
    uint8_t con_in_timer;       // 
    // uint8_t bud_in_timer[2];
    // uint8_t power_on_bud_led;
 #if P2_FIRST_RECV_1D
    uint8_t first_recv_1d[2];
#endif
#if P2_NO_SEND_UNTILL_FIRST_OK 
    uint8_t en_send[2];
#endif

#if P2_USE_200MS
    u8 timer_200ms;
#endif

#if P2_HEAD_BUG
    u8 p2_head_count;
#endif

#if P2_3V_CHECK_INBOX 
    u8 diaconnect_50ms_count[2];
#endif

#if P2_FIRST_CONN
    uint8_t connect_step[2];
#endif

#if TEST_DFU
    uint8_t test;
#endif
    //
    // uint8_t wait_det;
} app_event_t;


// level:高中低
typedef enum
{
    BAT_NONE,
    BAT_EMPTY,//3.1v 只能维持检测和亮灯
    BAT_LOW,
    BAT_NORMAL,
    BAT_FULL,
} bat_level_t;

//------------------------------------
//上面是共用的，需要放在最前
#include "app_includes.h"//TODO 这种包含有点粗暴

bat_level_t convert_case_bat_level(uint8_t soc);




extern app_event_t event;

//-----------------------------------


uint8_t is_key_press(void);
uint8_t is_lid_open(void);
uint8_t is_con_in(void);
uint8_t is_chg_in(void);

void key_int_handle(void);
void key_handle(void);
void lid_int_handle(void);
void lightning_cmd(void);
void lightning_handle_update(void);
void update_power_supply(void);

void gp0_handle(void);
// void factory_mode_handle(void);


void _debug_charger_gp0(void);
void charger_gp0_intr(void);
void charger_gp0_check_power_on(void);

void io_store_before_send(void);
void io_restore_after_send(void);
uint8_t is_boost_en_left_on(void);
uint8_t is_boost_en_right_on(void);
uint8_t is_boost_en_on(void);
uint8_t is_boost_en_x_on(uint8_t bud_id);
void input_scan(void);
void chg_int_handle(void);
void con_int_handle(void);
void bat_adc_check(void);
// extern uint8_t is_get_first_bat_done;

uint8_t is_cp_mode(void);
void set_cp_mode(uint8_t mode);
void cp_mode_handle(app_event_t _event);

void test_io(void);
void app_reset_bud(uint8_t bud);

#endif
