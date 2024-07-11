#ifndef __APP_CASE_BAT_H__
#define __APP_CASE_BAT_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "n32l40x.h"

extern uint8_t case_cnt;

typedef struct{
    uint16_t t_total;   //恒流
    uint16_t t_cv;   //恒压
}case_charger_t;


#define CASE_SOC_ARRAY_SIZE         100
#define CASE_CHARGE_ARRAY_SIZE      93
#define CASE_CHARGE_TIME_TOTAL      30*120  //2h
#define CASE_CHARGER_TIME_CV        30*20   //20min

void case_charger_clear_param(void);
void case_charger_clear_param(void);
// void case_bat_management(void);



#ifdef __cplusplus
}
#endif

#endif
