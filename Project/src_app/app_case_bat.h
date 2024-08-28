#ifndef __APP_CASE_BAT_H__
#define __APP_CASE_BAT_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "n32l40x.h"
#include "app_config.h"

extern uint8_t case_cnt;

typedef struct{
    uint16_t t_total;   //恒流
    uint16_t t_cv;   //恒压
}case_charger_t;


// #define CASE_SOC_ARRAY_SIZE         100
// #define CASE_CHARGE_ARRAY_SIZE      93
// #define CASE_CHARGE_TIME_TOTAL      30*120  //2h
// #define CASE_CHARGER_TIME_CV        30*20   //20min

void case_charger_clear_param(void);
void case_charger_clear_param(void);
// void case_bat_management(void);

#define CASE_SOC_ARRAY_SIZE         100
#define CASE_CHARGE_ARRAY_SIZE      93
#define CASE_CHARGE_TIME_TOTAL      30*120  //2h
#define CASE_CHARGER_TIME_CV        30*20   //20min
#define CASE_CHARGER_TIME_CV94      30      //1min
#define CASE_CHARGER_TIME_CV95      60
#define CASE_CHARGER_TIME_CV96      90
#define CASE_CHARGER_TIME_CV97      120
#define CASE_CHARGER_TIME_CV98      180
#define CASE_CHARGER_TIME_CV99      240
#define CASE_CHARGER_TIME_CV100     600

#if USE_400MAH_HI
#define DEFAULT_FULL_VALUE 4349
#else
#define DEFAULT_FULL_VALUE 4197//4101//4300//4197
#endif

void bat_soc_update(void);
void get_soc_power_on(uint8_t _soc);
void update_case_soc(void);
void bat_need_wait_adc(void);
#ifdef __cplusplus
}
#endif

#endif
