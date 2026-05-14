#ifndef __APP_CASE_H__
#define __APP_CASE_H__
// #include "app_includes.h"
#include "app_comm.h"

typedef enum {
    CHARGE_IDLE,
    CHARGE_PRE_CHARGING,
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
    POWER_MODE_LOW_POWER,//低功耗-休眠-快速唤醒
    POWER_MODE_SLEEP,//深休眠-慢唤醒
    POWER_MODE_TIMER_WAKEUP,//深休眠-唤醒处理
}power_mode_t;

#if P2_FIRST_CONN_NO_BLOCK
typedef enum 
{
    CONNECT_STEP_NONE = 0,
    CONNECT_STEP_90 ,
    CONNECT_STEP_90_1 ,
    CONNECT_STEP_90_1_1D_01 ,
    CONNECT_STEP_90_1_1D_41 ,
    CONNECT_STEP_90_2 ,
    CONNECT_STEP_00,//连续10次，200ms（修改时间基值）
    CONNECT_STEP_RESET,
    CONNECT_STEP_00_OK,
    CONNECT_STEP_OK,
}CONNECT_STEP_T;
#endif


void set_power_mode(power_mode_t _power_mode);
power_mode_t get_power_mode(void);

// void app_case_set_event(lid_event_t _event);
// void app_case_handle();
// void app_case_update_timer();
void app_case_handle(app_event_t _event);
void set_case_power_supply(uint8_t _is_chg_in);
// void app_case_charge_handle();

uint8_t is_case_open(void);
void set_boost_vol(uint16_t vol);
// uint8_t is_boost_level_ok(void);
void set_case_bat_soc(uint8_t _percent);
bat_level_t get_case_bat_level(void);
uint8_t get_case_bat_soc(void);



uint8_t is_case_charging(void);
uint8_t is_case_charging_err(void);

void charger_check_once(void);
charger_t get_charger_state(void);
uint8_t is_case_power_supply(void);
void app_case_bud_err_check_update(void);
void set_case_vol(uint16_t vol);
uint16_t get_case_vol(void);
const char* _debug_get_bat_level(uint8_t _value);
uint8_t is_case_charge_full(void);
uint8_t is_case_discharge(void);

#endif /* __H__ */

