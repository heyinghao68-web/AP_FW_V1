#ifndef __APP_TIMER_H__
#define __APP_COMM_H__

#include "n32l40x.h"



void timer_start_bat_adc_prechg(void);
uint8_t timer_check_bat_adc_prechg(void);
void timer_update_all(void);
void timer_clear_bat_adc_prechg(void);


#endif
