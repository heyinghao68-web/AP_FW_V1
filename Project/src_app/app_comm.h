#ifndef __APP_COMM_H__
#define __APP_COMM_H__

#include "app_includes.h"


#define DEBUG_LOG(s, ...)           \
        printf(s, ##__VA_ARGS__);

//-----------------------------------
typedef enum
{
    BUD_EVENT_IN_BOX_LEFT = 0x01,
    BUD_EVENT_OUT_BOX_LEFT = 0x02,
    BUD_EVENT_IN_BOX_RIGHT = 0x04,
    BUD_EVENT_OUT_BOX_RIGHT = 0x08,
}bud_event_t;

typedef struct 
{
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



void app_wakeup_update_timer(uint8_t bud_id);
void app_wakeup_handle(uint8_t bud_id);
uint8_t app_wakeup_is_running();
void app_wakeup_start(uint8_t bud_id);

extern   uint8_t rtc_timer_event;//temp


#endif
