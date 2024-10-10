
#include "app_includes.h"

typedef enum
{
    LED_MODE_BLINK,
    LED_MODE_NOR_ON,
    LED_MODE_BUD_BAT_ON,
    LED_MODE_PAIR_PREPARE_ON,
    LED_MODE_PAIR_BLINK,
    LED_MODE_RESET_BLINK,
    LED_MODE_CHARGE_ERR_BLINK,
    LED_MODE_OFF,
} led_mode_t;

typedef enum
{
    LED_STATE_NORMAL,
    LED_STATE_PAIR,
    LED_STATE_RESET,
    LED_STATE_VER_ERR,
} led_state_t;


typedef struct
{
    led_mode_t mode;
    led_state_t state;
}led_t;
led_t led;

uint16_t _timer_250ms;
uint16_t _timer_50ms;
uint16_t _timer_1s;//秒计时
uint16_t led_on_sec;//亮灯时间

uint16_t _pair_timer_1s = 0;




// #if  DEBUG_STATE
// void _debug_led_mode(led_mode_t mode, uint8_t _time_sec)
// {
//     static led_mode_t _mode_old = -1;
//     const char *_s[] = {
//     "LED_MODE_BLINK",
//     "LED_MODE_NOR_ON",
//     "LED_MODE_BUD_BAT_ON",
//     "LED_MODE_PAIR_PREPARE_ON",
//     "LED_MODE_PAIR_BLINK",
//     "LED_MODE_CHARGE_ERR_BLINK",
//     "LED_MODE_RESET_BLINK",
//     "LED_MODE_OFF",
//     };
//     if(_mode_old != led.mode)
//     {
//         DEBUG_LOG("\n[led mode:%s sec:%d]\n",  _s[mode], _time_sec);
//         _mode_old = led.mode;
//     }
// }
// #else
// #define  _debug_led_mode(x,y)
// #endif



uint8_t is_led_power_on = 1;

void led_power_on_done(void)
{
    is_led_power_on = 0;
}


//led 状态机
void led_state_handle(app_event_t _event)
{
    // if (_event.lid || _event.key)
    // {
    //     led_power_on_done();
    // }

    // if (get_case_vol() < 3200)
    //     return;


    //重启不用亮灯
    if (is_led_power_on)
    {
        DEBUG_LOG("[led off power on]\n");   
        return;
    }

    if(is_chg_in())
        set_led_keep_on(1);
    else
        set_led_keep_on(0);
    
    // if(_event.chg == CHG_EVENT_IN || _event.con == CON_EVENT_IN)
    if(_event.chg == CHG_EVENT_IN )
    {
        set_led_indication(ENABLE, IND_CASE_SOC, LED_DISPLAY_TIME_3S);
        // led_display_on_bat_secs(get_case_bat_level(), LED_DISPLAY_TIME_3S);
    }
    if(_event.bud)
    {
        if (is_case_open())
        {
            if (event.bud == BUD_EVENT_IN_BOX_LEFT)
            {
                set_led_indication(ENABLE, IND_BUDS_SOC, LED_DISPLAY_TIME_3S);
                // led_display_on_bat_secs(get_bud_bat_level(BUD_ID_LFET), LED_DISPLAY_TIME_3S);
            }
            else if (event.bud == BUD_EVENT_IN_BOX_RIGHT)
            {
                set_led_indication(ENABLE, IND_BUDS_SOC, LED_DISPLAY_TIME_3S);
                // led_display_on_bat_secs(get_bud_bat_level(BUD_ID_RIGHT), LED_DISPLAY_TIME_3S);
            }
            else
            {
                set_led_indication(ENABLE, IND_BUDS_SOC, LED_DISPLAY_TIME_3S);
                // led_display_on_bat_secs(get_case_bat_level(), LED_DISPLAY_TIME_3S);
            }
            //_led_set_mode(LED_MODE_BUD_BAT_ON, 3);
        }
        return;
    }
    // static uint16_t _reset_timer_1s = 0;

    //开盖事件比开盖状态更快，待优化
    if(is_case_open())
    {

        switch (led.state)
        {
        case LED_STATE_NORMAL:
            // if(is_chg_in())
            // {
            //     if(check_rgb_cn_pwm() == 0)
            //         set_led_indication(ENABLE, IND_BUDS_SOC_KEEP_ON, LED_DISPLAY_TIME_60S);
            //     // led_display_keep_on();
            // }
            if (is_pairing(BUD_ID_LFET) || is_pairing(BUD_ID_RIGHT))
            {
                DEBUG_LOG("led - pair\n");
                led.state = LED_STATE_PAIR;
                set_led_indication(ENABLE, IND_BT_PAIRING, LED_DISPLAY_TIME_60S);
                break;
            }

            if (_event.key == KEY_EVENT_SHORT_PRESS)
            {
                DEBUG_LOG("led - press\n");
                if (app_bud_is_inbox(BUD_ID_LFET) || app_bud_is_inbox(BUD_ID_RIGHT))
                {
                    set_led_indication(ENABLE, IND_BUDS_SOC, LED_DISPLAY_TIME_3S);
                }
                else
                    set_led_indication(ENABLE, IND_CASE_SOC, LED_DISPLAY_TIME_3S);
            }
            else if (_event.key == KEY_EVENT_PAIRE_PREPARE)
            {
                DEBUG_LOG("led - pre-press\n");
                set_led_indication(ENABLE, IND_KEY_PRESS, LED_DISPLAY_TIME_60S);
            }
            // else if (_event.key == KEY_EVENT_PAIRE)
            // {
            //     DEBUG_LOG("led - pair\n");
            //     set_led_indication(ENABLE, IND_BT_PAIRING, LED_DISPLAY_TIME_60S);
            //     led.state = LED_STATE_PAIR;
            //     break;
            // }

            // if (_event.lid == LID_EVENT_CLOSE)
            // {
            //     //  if(app_bud_is_inbox(BUD_ID_LFET) || app_bud_is_inbox(BUD_ID_RIGHT))
            //     //  {
            //     //      set_led_indication(ENABLE, IND_BUDS_SOC, LED_DISPLAY_TIME_3S);
            //     //  }
            //     //  else
            //     //  {
            //     if (is_vol_low_in_charge())
            //         set_led_indication(ENABLE, IND_CASE_SOC, LED_DISPLAY_TIME_1S);
            //     else
            //         set_led_indication(ENABLE, IND_CASE_SOC, LED_DISPLAY_TIME_3S);
            //     //  }
            //     // led.state = LED_STATE_NORMAL;
            // }

            if (_event.dfu_ver_diff)
            {
                led.state = LED_STATE_VER_ERR;
                set_led_indication(ENABLE, IND_VER_ERR, LED_DISPLAY_TIME_300S);
            }
            break;

        case LED_STATE_PAIR:
            if (_event.key == KEY_EVENT_RESET)
            {
                //led_factory_restore_set();
                DEBUG_LOG("led - reset\n");
                set_led_indication(ENABLE, IND_STORE_FACTORY, LED_DISPLAY_TIME_60S);
                led.state = LED_STATE_RESET;
            }
            if (_event.lid == LID_EVENT_CLOSE)
            {
                led.state = LED_STATE_NORMAL;
                led_display_off();
            }

            if (is_pairing(BUD_ID_LFET) == 0 && is_pairing(BUD_ID_RIGHT) == 0)
            {
                DEBUG_LOG("led - pair done\n");
                led.state = LED_STATE_NORMAL;
                set_led_indication(ENABLE, IND_CASE_SOC, LED_DISPLAY_TIME_3S);
            }
            break;

        case LED_STATE_RESET:
            if (is_pairing(BUD_ID_LFET) || is_pairing(BUD_ID_RIGHT))
            {
                led.state = LED_STATE_PAIR;
                set_led_indication(ENABLE, IND_BT_PAIRING, LED_DISPLAY_TIME_60S);
            }
            break;

        case LED_STATE_VER_ERR:
            if (_event.lid == LID_EVENT_CLOSE)
            {
                led.state = LED_STATE_NORMAL;
                led_display_off();
            }
            if (_event.key == KEY_EVENT_PAIRE_PREPARE)
            {
                DEBUG_LOG("led - pre-press 1\n");
                set_led_indication(ENABLE, IND_KEY_PRESS, LED_DISPLAY_TIME_60S);
            }
            if (is_pairing(BUD_ID_LFET) || is_pairing(BUD_ID_RIGHT))
            {
                DEBUG_LOG("led - pair-1\n");
                led.state = LED_STATE_PAIR;
                set_led_indication(ENABLE, IND_BT_PAIRING, LED_DISPLAY_TIME_60S);
                break;
            }
            break;
        }
    }
    else
    {
        led.state = LED_STATE_NORMAL;
        if (_event.lid == LID_EVENT_OPEN)
        {
            // if (is_pairing(BUD_ID_LFET)==0 && is_pairing(BUD_ID_RIGHT) ==0)
            // {
            //     if(app_bud_is_inbox(BUD_ID_LFET) || app_bud_is_inbox(BUD_ID_RIGHT))
            //     {
            //         set_led_indication(ENABLE, IND_BUDS_SOC, LED_DISPLAY_TIME_8S);
            //     }
            //     else
            //     {
            if (get_case_bat_level() == BAT_EMPTY)
            {
                if(is_vol_low_in_charge())
                {
                    set_led_indication(ENABLE, IND_CASE_SOC, LED_DISPLAY_TIME_1S);
                }
                else
                {
                    set_led_indication(ENABLE, IND_CASE_SOC, LED_DISPLAY_TIME_3S);
                }
            }
            else
            {
                set_led_indication(ENABLE, IND_CASE_SOC, LED_DISPLAY_TIME_8S);
            }
            //     }
            // }
        }
        else
        {
            led_shut_down();
        }
        // else if(_event.key == KEY_EVENT_SHORT_PRESS)
        // {
        //     // if(app_bud_is_inbox(BUD_ID_LFET) || app_bud_is_inbox(BUD_ID_RIGHT))
        //     //     set_led_indication(ENABLE, IND_BUDS_SOC, LED_DISPLAY_TIME_3S);
        //     // else
        //         if(is_vol_low_in_charge())
        //             set_led_indication(ENABLE, IND_CASE_SOC, LED_DISPLAY_TIME_1S);
        //         else
        //             set_led_indication(ENABLE, IND_CASE_SOC, LED_DISPLAY_TIME_3S);
        // }
    }


    // if(_event.charge == CHARGE_EVENT_PRE_CHARGING)
    // {
    //     set_led_indication(ENABLE, IND_CASE_SOC, LED_DISPLAY_TIME_3S);
    // }


    // if(_event.main_timer)
    // {
    //     _timer_250ms ++;
    //     if(_timer_250ms >= 2)
    //     {
    //         _timer_250ms = 0;
    //         _timer_1s++;
    //         // if (_pair_timer_1s)
    //         // {
    //         //     _pair_timer_1s--;
    //         // }
    //     }
    // }
}


