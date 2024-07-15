#ifndef __APP_TIMER_H__
#define __APP_COMM_H__

#include "n32l40x.h"



void timer_start_ad_battery_div_en();
uint8_t timer_check_ad_battery_div_en();
void timer_update_all();
void timer_clear_ad_battery_div_en();


#endif
