// #include "app_timer.h"
#include "app_includes.h"



// typedef enum{
//     TIMER_BAT_ADC,
// }timer_id_t;

typedef struct 
{
    // timer_id_t id;
    uint8_t is_run;
    uint8_t is_done;
    uint8_t count;
    // void (*timeout)();    
}cus_timer_t;



void cus_timer_start(cus_timer_t *p_timer, uint8_t count)
{
    p_timer->is_run = 1;
    p_timer->count = count;
}

void cus_timer_update(cus_timer_t *p_timer)
{
    if(p_timer->is_run)
    {
        p_timer->count--;
        if(p_timer->count == 0)
        {
            p_timer->is_run = 0;
            p_timer->is_done = 1;
            // if(p_timer->timeout != 0)
            //     p_timer->timeout();
        }
    }
}

uint8_t cus_timer_is_done(cus_timer_t *p_timer)
{
    if(p_timer->is_done)
    {
        p_timer->is_done = 0;
        return 1;
    }
    return 0;
}

//------------------------------



cus_timer_t set_ad_battery_div_en_timer = {
    // .id = TIMER_BAT_ADC,
    .is_run = 0,
    .is_done = 0,
    .count = 0,
    // .timeout = 0,
};

void timer_clear_bat_adc_prechg(void)
{
    set_ad_battery_div_en_timer.is_run = 0;
    set_ad_battery_div_en_timer.is_done = 0;
    set_ad_battery_div_en_timer.count = 0;
}

// 电池检测预充计时-
//-     注意休眠时候
void timer_start_bat_adc_prechg(void)
{
    // set_ad_battery_div_en(1);
    if(set_ad_battery_div_en_timer.is_run == 0)
    {
        cus_timer_start(&set_ad_battery_div_en_timer, 6);
        set_ad_battery_div_en(1);
    }
}

void timer_delay_check_bat_adc()
{
    cus_timer_start(&set_ad_battery_div_en_timer, 20);//250*10
    set_ad_battery_div_en(1);
}

uint8_t timer_check_bat_adc_prechg(void)
{
    return cus_timer_is_done(&set_ad_battery_div_en_timer);
}

void timer_update_all(void)
{
    cus_timer_update(&set_ad_battery_div_en_timer);
}


//-----------------------

