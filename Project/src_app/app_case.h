#ifndef __APP_CASE_H__
#define __APP_CASE_H__
// #include "app_includes.h"
#include "app_comm.h"


typedef enum{
    POWER_MODE_NORAL = 0,
    POWER_MODE_SLEEP,
    POWER_MODE_TIMER_WAKEUP,
    // POWER_MODE_LONG_SLEEP,
    // POWER_MODE_LONG_TIMER_WAKEUP,
}power_mode_t;
void set_power_mode(power_mode_t _power_mode);
power_mode_t get_power_mode();

// void app_case_set_event(lid_event_t _event);
// void app_case_handle();
// void app_case_update_timer();
void app_case_handle(app_event_t _event);
void update_usb_power_state(uint8_t _is_chg_in);
void app_case_charge_handle();

uint8_t is_case_open();
void set_case_bat_level(uint8_t _percent);
bat_level_t get_case_bat_level();

#endif /* __H__ */

