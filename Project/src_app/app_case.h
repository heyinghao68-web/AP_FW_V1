#ifndef __APP_CASE_H__
#define __APP_CASE_H__
// #include "app_includes.h"
#include "app_comm.h"



// void app_case_set_event(lid_event_t _event);
// void app_case_handle();
// void app_case_update_timer();
void app_case_handle(app_event_t _event);
void get_power_state(void);

uint8_t is_case_open();
void set_case_bat_level(uint8_t _percent);
bat_level_t get_case_bat_level();

#endif /* __H__ */

