#ifndef __APP_COMM_H__
#define __APP_COMM_H__

#include "n32l40x.h"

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
    det_int_event_t det[2]; // det的中断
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
    LID_EVENT_NONE = 0,
    LID_EVENT_OPEN,
    LID_EVENT_CLOSE,
} lid_event_t;

typedef enum
{
    KEY_EVENT_NONE = 0,
    KEY_EVENT_SHORT_PRESS,
    KEY_EVENT_PAIRE_PREPARE, // 按下1秒左右，进入白灯
    KEY_EVENT_PAIRE,
    KEY_EVENT_RESET,
} key_event_t;

typedef enum
{
    CHG_EVENT_NONE = 0,
    CHG_EVENT_IN,
    CHG_EVENT_OUT,
} chg_event_t;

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
    CHARGE_EVENT_CHARGING,
    CHARGE_EVENT_ERR,
    CHARGE_EVENT_FULL,
} charge_event_t;

//-----------------------------------
// 事件集
//-----------------------------------
typedef struct
{
    charge_event_t charge;
    con_event_t con;  // 尾插（插入-低电平）con-det-mcu
    chg_event_t chg;  // 尾插（插入-高电平）chg-pg-l
    lid_event_t lid;  // 盖子
    key_event_t key;  // 按键
    int_event_t intr; // 中断
    // 左/右 --进出
    bud_event_t bud; // 耳机（在不在盒）

    // 定时
    uint8_t rtc_timer_event; // rtc的定时，可能会比较久，30s
    // uint8_t timer_50ms;      // TIMER2 --
    uint8_t main_timer;      // TIMER2 --250ms或者其他
    uint8_t timer_500ms;     // TIMER2 --
    uint8_t timer_1s;       // TIMER2 --

    //
    // uint8_t wait_det;
} app_event_t;


// level:高中低
typedef enum
{
    BAT_NONE,
    BAT_EMPTY,
    BAT_LOW,
    BAT_NORMAL,
    BAT_FULL,
} bat_level_t;

//------------------------------------
//上面是共用的，需要放在最前
#include "app_includes.h"//TODO 这种包含有点粗暴

bat_level_t convert_case_bat_level(uint8_t percent);




extern app_event_t event;

//-----------------------------------
void set_chg_disable(uint8_t on_off);
void set_gpio(GPIO_Module *GPIOx, uint16_t Pin, uint8_t on_off);
void set_boost(uint8_t on_off);
void set_boost_en(uint8_t bud_id, uint8_t on_off);
void set_prechg(uint8_t bud_id, uint8_t on_off);
void set_bud_en(uint8_t bud_id, uint8_t on_off);
uint8_t get_det(uint8_t bud_id);
void set_ldo(uint8_t on_off);
#if USE_NEW_BORAD
void set_left_right_en(uint8_t on_off);
#endif

uint8_t is_key_press();
uint8_t is_lid_open();
void key_int_handle();
void key_handle();
void lid_int_handle();
void lightning_cmd();
void lightning_handle_1s();


void gp0_handle();
void factory_mode_handle();


void _debug_charger_gp0();
void charger_gp0_intr();
#endif
