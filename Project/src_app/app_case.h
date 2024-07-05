#ifndef __APP_CASE_H__
#define __APP_CASE_H__
// #include "app_includes.h"
#include "app_comm.h"

typedef enum {
    CHARGE_IDLE,
    CHARGE_CHARGING,
    CHARGE_FULL,
    CHARGE_ERR,
}charger_t;

typedef enum
{
    CASE_STATE_NONE,
    CASE_STATE_OPEN,
    CASE_STATE_CLOSE,
} case_state_t;


typedef enum{
    NO_SUPPLY,
    POWER_SUPPLY,
}power_supply_t;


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
void set_case_power_supply(uint8_t _is_chg_in);
// void app_case_charge_handle();

uint8_t is_case_open();
void set_case_bat_level(uint8_t _percent);
bat_level_t get_case_bat_level();
uint8_t get_case_bat_percent();



uint8_t is_case_charging();
uint8_t is_case_charging_err();

void charger_check_once();
charger_t get_charger_state();
uint8_t is_case_power_supply();

#endif /* __H__ */

