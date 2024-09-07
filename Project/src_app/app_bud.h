#ifndef __APP_BUD_H__
#define __APP_BUD_H__

#include "app_includes.h"


void app_bud_is_in_box_handle(uint8_t bud_id);
void app_bud_set_in_box(uint8_t bud_id, uint8_t is_in);
void app_bud_init(void);
void app_bud_set_bat_state(uint8_t bud_id, uint8_t is_full);
uint8_t is_bud_bat_full(uint8_t bud_id);

void app_bud_charge_handle(uint8_t bud_id,app_event_t _event);
uint8_t app_bud_is_inbox(uint8_t bud_id);
void app_buds_charge_handle(app_event_t _event);
uint8_t get_bud_en_charge(uint8_t bud_id);
void set_bud_bat_percent(uint8_t bud_id, uint8_t soc);


void app_buds_in_box_check_start(void);
void app_buds_in_box_handle(void);
void _debug_all_boost_io(void);
uint8_t get_bud_bat_percent(uint8_t bud_id);
uint16_t get_bud_adc(uint8_t bud_id);

#endif
