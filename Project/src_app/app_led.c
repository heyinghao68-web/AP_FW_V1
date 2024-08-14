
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




#if  DEBUG_STATE
void _debug_led_mode(led_mode_t mode, uint8_t _time_sec)
{
    static led_mode_t _mode_old = -1;
    const char *_s[] = {
    "LED_MODE_BLINK",
    "LED_MODE_NOR_ON",
    "LED_MODE_BUD_BAT_ON",
    "LED_MODE_PAIR_PREPARE_ON",
    "LED_MODE_PAIR_BLINK",
    "LED_MODE_CHARGE_ERR_BLINK",
    "LED_MODE_RESET_BLINK",
    "LED_MODE_OFF",
    };
    if(_mode_old != led.mode)
    {
        DEBUG_LOG("\n[led mode:%s sec:%d]\n",  _s[mode], _time_sec);
        _mode_old = led.mode;
    }
}
#else
#define  _debug_led_mode(x,y)
#endif

void _led_set_mode(led_mode_t _mode, uint8_t _time_sec)
{
    led.mode = _mode;
    _timer_50ms = 0;
    _timer_250ms = 0;
    _timer_1s = 0;
    led_on_sec = _time_sec;
}


void led_set(led_color_t _color)
{
    switch (_color)
    {
    case COLOR_R:
        gpio_on(LED_RED_PORT, LED_RED_PIN);
        gpio_off(LED_BLUE_PORT, LED_BLUE_PIN);
        gpio_off(LED_GREEN_PORT, LED_GREEN_PIN);
        break;
    case COLOR_G:
        gpio_off(LED_RED_PORT, LED_RED_PIN);
        gpio_off(LED_BLUE_PORT, LED_BLUE_PIN);
        gpio_on(LED_GREEN_PORT, LED_GREEN_PIN);
        break;
    case COLOR_B:
        gpio_off(LED_RED_PORT, LED_RED_PIN);
        gpio_on(LED_BLUE_PORT, LED_BLUE_PIN);
        gpio_off(LED_GREEN_PORT, LED_GREEN_PIN);
        break;
    case COLOR_WHITE:
        gpio_on(LED_RED_PORT, LED_RED_PIN);
        gpio_on(LED_BLUE_PORT, LED_BLUE_PIN);
        gpio_on(LED_GREEN_PORT, LED_GREEN_PIN);
        break;
    case COLOR_OFF:
        gpio_off(LED_RED_PORT, LED_RED_PIN);
        gpio_off(LED_BLUE_PORT, LED_BLUE_PIN);
        gpio_off(LED_GREEN_PORT, LED_GREEN_PIN);
        break;
    }
}


void led_on_case_bat_level()
{
    switch (get_case_bat_level())
    {
    case BAT_FULL:
        led_set(COLOR_G);          
        break;
    
    case BAT_NORMAL:
        led_set(COLOR_B);          
        break;

    case BAT_LOW:
    case BAT_EMPTY:
        led_set(COLOR_R);          
        break;
    }
}


void led_on_bud_bat_level(uint8_t bud_id)
{
    bat_level_t level = get_bud_bat_level(bud_id);

    switch (level)
    {
    case BAT_FULL:
        led_set(COLOR_G);          
        break;
    
    case BAT_NORMAL:
        led_set(COLOR_B);          
        break;

    case BAT_LOW:
    case BAT_EMPTY:
        led_set(COLOR_R);          
        break;
    }
}

//处理灯的不同模式下的亮/关灯动作
void _led_mode_update()
{         
    _debug_led_mode(led.mode, led_on_sec);
    switch (led.mode)
    {
    case LED_MODE_NOR_ON:
        led_on_case_bat_level();
        break;
    case LED_MODE_BUD_BAT_ON:
        if(event.bud == BUD_EVENT_IN_BOX_LEFT)
            led_on_bud_bat_level(BUD_ID_LFET);
        else if(event.bud == BUD_EVENT_IN_BOX_RIGHT)
            led_on_bud_bat_level(BUD_ID_RIGHT);
        else
            led_on_case_bat_level();
        break;
    case LED_MODE_PAIR_PREPARE_ON:
        led_set(COLOR_WHITE);
        break;
    case LED_MODE_PAIR_BLINK:
        if(_timer_1s % 2 == 0)
            led_set(COLOR_WHITE);
        else
            led_set(COLOR_OFF);
        break;
    case LED_MODE_CHARGE_ERR_BLINK:
        if (_timer_1s % 2 == 0)
            led_set(COLOR_R);
        else
            led_set(COLOR_OFF);
        break;
    case LED_MODE_RESET_BLINK:
        if(_timer_1s % 2 == 0)
            led_set(COLOR_R);
        else
            led_set(COLOR_OFF);
        break;
    }

    if(_timer_1s >= led_on_sec)
    {
        led.mode = LED_MODE_OFF;

        //这里，可以放在state处理部分
        if (led.state == LED_STATE_RESET)//reset --> pair
        {
            _led_set_mode(LED_MODE_PAIR_BLINK, _pair_timer_1s);
            led.state = LED_STATE_PAIR;
        }
    }

    if(led.mode == LED_MODE_OFF)
    {
        led_set(COLOR_OFF);          
    }
}

uint8_t is_led_power_on = 1;

void led_power_on_done()
{
    is_led_power_on = 0;
}


//led 状态机
void led_state_handle(app_event_t _event)
{
    //重启不用亮灯
    if (is_led_power_on)
        return;


    if(_event.chg == CHG_EVENT_IN || _event.con == CON_EVENT_IN)
    {
        set_led_indication(ENABLE, IND_CASE_SOC, LED_DISPLAY_TIME_3S);
        // led_display_on_bat_secs(get_case_bat_level(), LED_DISPLAY_TIME_3S);
    }
    if(_event.bud)
    {
        if(event.bud == BUD_EVENT_IN_BOX_LEFT)
        {
            set_led_indication(ENABLE, IND_BUDS_SOC, LED_DISPLAY_TIME_3S);
            // led_display_on_bat_secs(get_bud_bat_level(BUD_ID_LFET), LED_DISPLAY_TIME_3S);
        }
        else if (event.bud == BUD_EVENT_IN_BOX_RIGHT)
        {
            set_led_indication(ENABLE, IND_BUDS_SOC, LED_DISPLAY_TIME_3S);
            // led_display_on_bat_secs(get_bud_bat_level(BUD_ID_RIGHT), LED_DISPLAY_TIME_3S);
        }
        // else
        // {
        //     set_led_indication(ENABLE, IND_CASE_SOC, LED_DISPLAY_TIME_3S);
        //     // led_display_on_bat_secs(get_case_bat_level(), LED_DISPLAY_TIME_3S);
        // }
        //_led_set_mode(LED_MODE_BUD_BAT_ON, 3);
        return;
    }
    // static uint16_t _reset_timer_1s = 0;
    if(is_case_open())
    {
        if(led.state != LED_STATE_PAIR)//非配对状态
        {
            if(led.state != LED_STATE_RESET)//非reset状态
            {
                if (_event.key == KEY_EVENT_SHORT_PRESS)
                {
                    if (app_bud_is_inbox(BUD_ID_LFET) || app_bud_is_inbox(BUD_ID_RIGHT))
                    {
                        // if(is_case_charging())
                        // {
                            
                        // }
                        // else if(is_case_charge_full())
                        // {

                        // }
                        // else
                        {
                            set_led_indication(ENABLE, IND_BUDS_SOC, LED_DISPLAY_TIME_3S);
                        }
                    }
                    else
                        set_led_indication(ENABLE, IND_CASE_SOC, LED_DISPLAY_TIME_3S);
                }
                else if (_event.key == KEY_EVENT_PAIRE_PREPARE)
                {
                    set_led_indication(ENABLE, IND_KEY_PRESS, LED_DISPLAY_TIME_60S);
                }
                else if (_event.key == KEY_EVENT_PAIRE)
                {
                    set_led_indication(ENABLE, IND_BT_PAIRING, LED_DISPLAY_TIME_60S);
                    _pair_timer_1s = 60;
                    led.state = LED_STATE_PAIR;
                }
            }
            if (_event.lid == LID_EVENT_CLOSE)
            {
                 if(app_bud_is_inbox(BUD_ID_LFET) || app_bud_is_inbox(BUD_ID_RIGHT))
                 {
                     set_led_indication(ENABLE, IND_BUDS_SOC, LED_DISPLAY_TIME_3S);
                 }
                 else
                 {
                     set_led_indication(ENABLE, IND_CASE_SOC, LED_DISPLAY_TIME_3S);
                 }
                led.state = LED_STATE_NORMAL;
                //_led_set_modse(LED_MODE_NOR_ON, 3);
            }
        }
        else
        {
            //配对时候，可以接收reset
            if (_event.key == KEY_EVENT_RESET)
            {
                //led_factory_restore_set();
                set_led_indication(ENABLE, IND_STORE_FACTORY, LED_DISPLAY_TIME_3S);
                led.state = LED_STATE_RESET;
            }
            else if (_event.lid == LID_EVENT_OPEN)
            {
                if(app_bud_is_inbox(BUD_ID_LFET) || app_bud_is_inbox(BUD_ID_RIGHT))
                   set_led_indication(ENABLE, IND_BUDS_SOC, LED_DISPLAY_TIME_8S);
                else
                   set_led_indication(ENABLE, IND_CASE_SOC, LED_DISPLAY_TIME_8S);
            }
        }
    }
    else
    {
        if (_event.lid == LID_EVENT_OPEN)
        {
            if(app_bud_is_inbox(BUD_ID_LFET) || app_bud_is_inbox(BUD_ID_RIGHT))
            {
                set_led_indication(ENABLE, IND_BUDS_SOC, LED_DISPLAY_TIME_8S);
            }
            else
            {
                set_led_indication(ENABLE, IND_CASE_SOC, LED_DISPLAY_TIME_8S);
            }
        }
        else if(_event.key == KEY_EVENT_SHORT_PRESS)
        {
            if(app_bud_is_inbox(BUD_ID_LFET) || app_bud_is_inbox(BUD_ID_RIGHT))
                set_led_indication(ENABLE, IND_BUDS_SOC, LED_DISPLAY_TIME_3S);
            else
                set_led_indication(ENABLE, IND_CASE_SOC, LED_DISPLAY_TIME_3S);
            // _led_set_mode(LED_MODE_NOR_ON, 3);
        }
//        else
//            led_set(COLOR_OFF);          
    }

    // static uint8_t event_charge = 0;
    // if(_event.is_gp0_exist)
    if(_event.charge == CHARGE_EVENT_PRE_CHARGING)
    // if(is_case_charging() )
    {
        // if( event_charge == 0)
        // {
        //     event_charge = 1;
            set_led_indication(ENABLE, IND_CASE_SOC, LED_DISPLAY_TIME_3S);
            // led_display_on_bat_secs(get_case_bat_level(), LED_DISPLAY_TIME_3S);
            //_led_set_mode(LED_MODE_NOR_ON, 3);
        // }
    }
    // else
    // {
    //     event_charge = 0;
    // }
    //    else if(is_case_charging_err())//充电出错
    //    {
    //        led_display_charge_err_blink();
    //        //_led_set_mode(LED_MODE_CHARGE_ERR_BLINK, 3);
    //    }

    //配对状态维持60秒，其他动作不能影响它
    // if (led.state == LED_STATE_RESET)
    // {
    //     if(_reset_timer_1s == 0)
    //     {
    //         led.state = LED_STATE_PAIR;
    //     }
    // }
    if (led.state == LED_STATE_PAIR)
    {
        if(_pair_timer_1s == 0)
        {
            led.state = LED_STATE_NORMAL;
        }
    }

    if(_event.main_timer)
    {
        _timer_250ms ++;
        if(_timer_250ms >= 2)
        {
            _timer_250ms = 0;
            _timer_1s++;
            if (_pair_timer_1s)
            {
                _pair_timer_1s--;
            }
        }
    }
}


