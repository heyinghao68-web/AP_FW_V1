#ifndef __APP_COMM_H__
#define __APP_COMM_H__

#include "app_includes.h"

#define _DEBUG_DATA_ 1 //串口数据字符串格式


#define DEBUG_LOG(s, ...)           \
        printf(s, ##__VA_ARGS__);

//-----------------------------------
typedef enum
{
    BUD_EVENT_NONE = 0,
    BUD_EVENT_IN_BOX_LEFT ,
    BUD_EVENT_OUT_BOX_LEFT ,
    BUD_EVENT_IN_BOX_RIGHT ,
    BUD_EVENT_OUT_BOX_RIGHT,
}bud_event_t;


typedef enum
{
    KEY_INT_EVENT_NONE = 0,
    KEY_INT_EVENT_PRESS ,
    KEY_INT_EVENT_RELEASE,
}key_int_event_t;

typedef enum
{
    LID_INT_EVENT_NONE = 0,
    LID_INT_EVENT_OPEND ,
    LID_INT_EVENT_CLOSE,
}lid_int_event_t;

typedef enum
{
    LID_EVENT_NONE = 0,
    LID_EVENT_OPEN ,
    LID_EVENT_CLOSE,
}lid_event_t;


typedef struct
{
    key_int_event_t key;
    lid_int_event_t lid;
}int_event_t;

typedef enum
{
    KEY_EVENT_NONE = 0,
    KEY_EVENT_SHORT_PRESS ,
    KEY_EVENT_PAIRE,
    KEY_EVENT_RESET,
}key_event_t;

typedef struct 
{
    lid_event_t lid;
    key_event_t key;
    int_event_t intr;
    //左/右 --进出
    bud_event_t bud;
    uint8_t rtc_timer_event;
}app_comm_event_t;


extern app_comm_event_t event;

//-----------------------------------

void set_gpio(GPIO_Module *GPIOx, uint16_t Pin, uint8_t on_off);
void set_boost(uint8_t on_off);
void set_boost_en(uint8_t bud_id, uint8_t on_off);
void set_prechg(uint8_t bud_id, uint8_t on_off);
void set_bud_en(uint8_t bud_id, uint8_t on_off);
uint8_t get_det(uint8_t bud_id);
void set_ldo(uint8_t on_off);

uint8_t is_key_press();
uint8_t is_lid_open();

void app_wakeup_update_timer(uint8_t bud_id);
void app_wakeup_handle(uint8_t bud_id);
uint8_t app_wakeup_is_running();
void app_wakeup_start(uint8_t bud_id);

extern   uint8_t rtc_timer_event;//temp


#endif
