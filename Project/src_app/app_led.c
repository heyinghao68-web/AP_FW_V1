
#include "app_includes.h"

typedef enum
{
    LED_STATE_NORMAL,
    LED_STATE_PAIR,
    LED_STATE_RESET,
    LED_STATE_VER_ERR,
    LED_STATE_MAC_ERR,
    LED_STATE_MAC_ERR_PAIR,
} led_state_t;


typedef struct
{
    // led_mode_t mode;
    led_state_t state;
}led_t;
led_t led;

uint16_t _timer_250ms;
uint16_t _timer_50ms;
uint16_t _timer_1s;//秒计时
uint16_t led_on_sec;//亮灯时间

uint16_t _pair_timer_1s = 0;





uint8_t is_led_power_on = 1;

void led_power_on_done(void)
{
    // DEBUG_LOG("[led ingore - done]\n");
    is_led_power_on = 0;
}


void set_led_power_on(void)
{
    is_led_power_on = 1;
}



bat_level_t bat_level = BAT_NONE;//显示的红绿灯
bat_level_t level_l = BAT_NONE;
bat_level_t level_r = BAT_NONE;
void update_level()
{
    level_l = BAT_NONE;
    level_r = BAT_NONE;

    if (is_case_charging() || is_chg_in())
    {
        bat_level = get_case_bat_soc() > LED_FULL_SOC_WHEN_CHARGING ? BAT_FULL : BAT_LOW; // 只有两种
    }
    else
    {
        bat_level = get_case_bat_soc() > LED_FULL_SOC_WHEN_DISCHARGE ? BAT_FULL : BAT_LOW; //
    }
#if TEST_LED_BAT_FULL
    bat_level = BAT_FULL;
#endif
    if (bud_uart_is_connect(BUD_ID_LFET))
        level_l = get_bud_bat_level(BUD_ID_LFET);
    if (bud_uart_is_connect(BUD_ID_RIGHT))
        level_r = get_bud_bat_level(BUD_ID_RIGHT);

#if LED_STATE_KEY_WAKEUP

#endif
}




uint8_t is_levels_full()
{
    #if DEBUG_LED_RGB_JUDGE
    {
        const char *_s[] = {
        "BAT_NONE",
        "BAT_EMPTY",
        "BAT_LOW",
        "BAT_NORMAL",
        "BAT_FULL",
        };

        static bat_level_t bat_level_old = BAT_NONE;
        static bat_level_t level_l_old = BAT_NONE;
        static bat_level_t level_r_old = BAT_NONE;
        if (bat_level_old != bat_level || level_l_old != level_l || level_r_old != level_r)
        {
            bat_level_old = bat_level;
            level_l_old = level_l;
            level_r_old = level_r;
            DEBUG_LOG("[led C:%s L:%s R:%s]\n",_s[bat_level],_s[level_l],_s[level_r]);
        }
    }
    #endif

#if USE_GF_P1
    //------------------------------
    // 接电--
    // 	    仓满--放耳机--跟耳机
    // 		    --开关盖--跟耳机
    // 	    仓没电--放耳机--满欠（红）
    // 		    --开关盖-跟仓（红）
    // 不接电--
    //      仓满 --放耳机--跟耳机
    // 	        --开关盖--跟耳机
    //      仓欠 --放耳机--跟耳机
    // 	        --开关盖--跟耳机
    //------------------------------
    if (is_chg_in() || is_case_charging() || is_case_charge_full())
    {
        if (bat_level != BAT_FULL)
        {
            return 0;
        }
    }

    if (level_l != BAT_NONE && level_r != BAT_NONE)
    {
        if (is_level_full(level_l) && is_level_full(level_r))
            return 1;
        else
            return 0;
    }
    else
    {
        if (level_l != BAT_NONE)
        {
            if (is_level_full(level_l))
                return 1;
            else
                return 0;
        }
        else if (level_r != BAT_NONE)
        {
            if (is_level_full(level_r))
                return 1;
            else
                return 0;
        }
        else
        {
            if (BAT_FULL == bat_level)
                return 1;
            else
                return 0;
        }
    }

#else
    if (level_l == BAT_NONE && level_r == BAT_NONE)
    {
        if (BAT_FULL == bat_level)
            return 1;
        else
            return 0;
    }
    else
    {
        if (level_l != BAT_NONE && level_r != BAT_NONE)
        {
            if (is_level_full(level_l) && is_level_full(level_r))
                return 1;
            else
                return 0;
        }
        else
        {
            if (level_l != BAT_NONE)
            {
                if (is_level_full(level_l))
                    return 1;
                else
                    return 0;
            }
            else if (level_r != BAT_NONE)
            {
                if (is_level_full(level_r))
                    return 1;
                else
                    return 0;
            }
        }
    }
#endif
}



// void led_close_handle(void)
// {
//     // app_bud_mac_handle();
//     // if(is_chg_in())
//     // {
//     //     // event.update_when
//     // }
// }

uint8_t check_bud_connect_when_power_once = 1;
void check_bud_connect_when_power_on()
{
    if (is_led_power_on)
    {
        if(is_chg_in() == 0)
        {
            app_uart_update();
            app_uart_update();
            app_uart_update();
            app_uart_update();
            app_uart_update();
            app_uart_update();
            // if (bud_uart_is_connect(BUD_ID_LFET) || bud_uart_is_connect(BUD_ID_RIGHT))
            // {
            //     if (check_bud_connect_when_power_once)
            //     {
            //         check_bud_connect_when_power_once = 0;
            //         event.power_on_bud_led = 1;
            //         led_state_handle(event);
            //         event.power_on_bud_led = 0;
            //     }
            // }
        }
    }
}

const char *_led_state_state_debug[] = {
    "LED_STATE_NORMAL",
    "LED_STATE_PAIR",
    "LED_STATE_RESET",
    "LED_STATE_VER_ERR",
    "LED_STATE_MAC_ERR",
    "LED_STATE_MAC_ERR_PAIR",
};
const char *_led_rgb_ch_debug[] = {
    "RGB_CH_NONE",
    "RGB_CH_R",
    "RGB_CH_G",
    "RGB_CH_B",
};
const char *_ver_debug[] = {
    "VER_NONE",
    "VER_LEFT_NEW",
    "VER_RIGHT_NEW",
    "VER_LEFT_RIGHT_NEW",
    "FW_VER_SAME",
    "FW_VER_WAIT_TRANS",
};


#if SAVE_PAIR_STATE
uint8_t is_led_pair = 0;

void reset_led_save_timer()
{
    event.keep_led_state_timer = 0;
}


void led_save_pair_state()
{
    //关盖后，pair会off，开盖后，会延时pair变on
    static uint8_t is_lid_open_last = 0;
    static uint8_t is_close_save_pair = 0;
    if (is_lid_open()) // 开盖-
    {
        if (led.state == LED_STATE_PAIR)
        {
            is_led_pair = 1;
        }
        else
        {
            is_led_pair = 0;
        }
        if (is_lid_open_last != is_led_pair)
        {
            is_lid_open_last = is_led_pair;
            DEBUG_LOG("[led is_led_pair:%d]\n", is_led_pair);
            save_case_flag(is_led_pair);
            // if (is_led_pair == 0)
            //     save_case_flag(0);
        }
        // is_close_save_pair = 0;
        // if (get_case_flag())
        //     save_case_flag(0);
    }
    // else
    // {
    //     if (is_close_save_pair == 0)
    //     {
    //         is_close_save_pair = 1;
    //         if (is_led_pair == 1)
    //             save_case_flag(is_led_pair);
    //     }
    // }
}

uint8_t led_get_pair_state()
{
    return is_led_pair;
}


void led_get_pair_state_from_flash()
{
    uint32_t case_flag = get_case_flag();
    is_led_pair = case_flag & 1;
}
#endif

#if SAVE_LED_STATE 
led_state_t led_state_last = LED_STATE_NORMAL;
led_rgb_ch_t rgb_last = RGB_CH_NONE;
uint16_t timer_last = 0;
buds_match_t match_last = BUDS_MAC_UNKNOWN;
ver_compare_t ver_last = VER_NONE;
void led_save_last(led_state_t _state, led_rgb_ch_t _rgb, uint16_t _timer)
{
    led_state_last = _state;
    rgb_last = _rgb;
    timer_last = _timer;
    if (led.state == LED_STATE_PAIR || led.state == LED_STATE_MAC_ERR_PAIR)
    {
        rgb_last = RGB_CH_B;
        timer_last = LED_DISPLAY_TIME_ENDLESS;
    }
    else if (led.state == LED_STATE_VER_ERR || led.state == LED_STATE_MAC_ERR)
    {
        rgb_last = RGB_CH_R;
        timer_last = LED_DISPLAY_TIME_ENDLESS;
    }
    DEBUG_LOG("[led save state:%s rgb:%s timer:%d]\n", _led_state_state_debug[led_state_last], _led_rgb_ch_debug[rgb_last], timer_last);
}


void led_restore_last()
{
    led.state = led_state_last;
    led_set_next_smooth(rgb_last, timer_last);
    DEBUG_LOG("[led restore state:%s rgb:%s timer:%d]\n", _led_state_state_debug[led_state_last], _led_rgb_ch_debug[rgb_last], timer_last);
}
#endif




#if FACTORY_MODE_LED
void factory_mode_led()
{
    if (is_case_open())
    {

        static uint8_t count = 0;
        count++;
        count %= 6;
        if (count == 0)
        {
            led_set_next(RGB_CH_R, LED_DISPLAY_TIME_2S);
        }
        else if (count == 2)
        {
            led_set_next(RGB_CH_G, LED_DISPLAY_TIME_2S);
        }
        else if (count == 4)
        {
            led_set_next(RGB_CH_B, LED_DISPLAY_TIME_2S);
        }
        else
        {
            led_display_off();
        }
    }
}
#endif


#if SAVE_LAST_LED_FOR_BUD_IN
led_rgb_ch_t rgb_old;
#endif

#if LED_EVENT_LIMIT_WHEN_CON_IN
uint8_t pre_chg_run_once = 0;
uint8_t check_led_pre_chg_limit()
{
    if(is_con_in())
    {
        static uint8_t debug_pre_chg_run_once = 0;
        if (event.con_in_timer < (2 * 4 * 4)) // 尾插插入时候只处理pre事件--需要维持2秒
        {
            if(pre_chg_run_once)
            {
                DEBUG_LOG("[led pre_chg_run_once]\n");
                return 1;
            }
#if USE_LED_CHG_EVENT_IN
            if (event.chg != CHG_EVENT_IN)
#else
            if (event.charge != CHARGE_EVENT_PRE_CHARGING)
#endif
            {
                if(debug_pre_chg_run_once == 0)
                {
                    debug_pre_chg_run_once = 1;
                    DEBUG_LOG("[led pre_chg_run_once -- no]\n");
                }
                return 1;
            }
            debug_pre_chg_run_once = 0;
            pre_chg_run_once = 1;
            DEBUG_LOG("[led pre_chg_run_once -- y]\n");
        }
        else
        {
            pre_chg_run_once = 0;//TODO--正常清除？
        }
    }
    else
    {
        pre_chg_run_once = 0;//TODO--正常清除？
    }
    return 0;
}

void reset_led_pre_chg_limit()
{
    pre_chg_run_once = 0;
}
#endif

//led 状态机
void led_state_handle(app_event_t _event)
{    
#if USE_LED_CHG_EVENT_IN
#else
    if(_event.chg == CHG_EVENT_IN)
        return;
#endif

    update_level();
    uint8_t is_full = is_levels_full();
    led_rgb_ch_t rgb = is_full ? RGB_CH_G : RGB_CH_R;

    // uint16_t timer = is_full ? LED_DISPLAY_TIME_10S : LED_DISPLAY_TIME_3S;
    uint16_t timer =  LED_DISPLAY_TIME_10S ;
    buds_match_t match = get_bud_mac_match();
    ver_compare_t ver = get_ver_compare();
    #define IS_LID_CLOSE()  (_event.lid_delay_close)
#if KEY_FIRST_PRESS
    if (_event.key == KEY_EVENT_RELEASE)
    {
        timer = LED_DISPLAY_TIME_2S;
    }
#endif
    if (_event.key == KEY_EVENT_SHORT_PRESS || _event.key == KEY_EVENT_PAIRE_PREPARE)
    {
        timer = LED_DISPLAY_TIME_2S;
    }
    else if (_event.lid == LID_EVENT_OPEN)
    {
        timer = LED_DISPLAY_TIME_10_5S;
    }
    else if (_event.lid == LID_EVENT_CLOSE)
    {
        timer = LED_DISPLAY_TIME_2_5S;
    }
    else if (_event.bud)
    {
        timer = LED_DISPLAY_TIME_4S;
    }
    else if (_event.charge == CHARGE_EVENT_PRE_CHARGING || _event.chg == CHG_EVENT_IN)
    {
        // DEBUG_LOG("[led event.con_in_timer:%d]\n", event.con_in_timer);
        timer = LED_DISPLAY_TIME_8S;
    }



    if (is_led_power_on)
    {
        if(_event.power_on)
        {
            timer =  LED_DISPLAY_TIME_10S ;
            led_set_next(rgb, timer);

            if (ver != FW_VER_SAME && ver != VER_NONE)
            {
                //----------------------------
                // 版本差异
                //----------------------------
                led.state = LED_STATE_VER_ERR;
                led_set_next_breath(RGB_CH_R, LED_DISPLAY_TIME_ENDLESS);
            }
            else if (match == BUDS_MAC_DISMATCH)
            {
                //----------------------------
                // mac差异
                //----------------------------
                led.state = LED_STATE_MAC_ERR;
                led_set_next_breath(RGB_CH_R, LED_DISPLAY_TIME_ENDLESS);
            }

#if DEBUG_LED_DATA
            DEBUG_LOG("[led power_on]\n");
#endif

#if SAVE_PAIR_STATE
            if (is_lid_open() == 0)//？
            {
                led_get_pair_state_from_flash();
                if (led_get_pair_state() == 1)
                {
                    reset_led_save_timer();
                    DEBUG_LOG("[led - pair - power on]\n");
                    led.state = LED_STATE_PAIR;
                    led_set_next_breath(RGB_CH_B, LED_DISPLAY_TIME_ENDLESS, 0);
                }
            }
#endif

#if UPDATE_PAIR_STATE
            if (is_lid_open() )
            {
                if (is_pairing(BUD_ID_LFET) || is_pairing(BUD_ID_RIGHT))
                {
                    DEBUG_LOG("[led - pair - power on]\n");
                    led.state = LED_STATE_PAIR;
                    led_set_next_breath(RGB_CH_B, LED_DISPLAY_TIME_ENDLESS, 0);
                }
            }
#endif
        }
#if USE_LED_CHG_EVENT_IN
        else if(_event.chg == CHG_EVENT_IN)
        {

#if DEBUG_LED_DATA
            DEBUG_LOG("[led chg-in -power-on]\n");
#endif
            // led_set_next_smooth(rgb, LED_DISPLAY_TIME_ENDLESS);

            if (is_led_off())
            {
                led_set_next_smooth(rgb, timer);
            }
            else
            {
                led_reset_timer();
            }
        }
#else
        else if(_event.charge == CHARGE_EVENT_PRE_CHARGING)
        {
            if (is_led_off())
            {
                led_set_next_smooth(rgb, timer);
            }
            else
            {
                led_reset_timer();
            }
        }
#endif
        else if (_event.lid == LID_EVENT_OPEN)
        {
            if(is_led_off())
            {
                led_set_next_smooth(rgb, timer);
            }
            else
            {
                led_reset_timer();
            }
        }
        // else if(_event.power_on_bud_led)
        // {
        //     led_set_next(rgb, timer);
        // }
        else
        {
#if DEBUG_LED_DATA
            DEBUG_LOG("[led ingore]\n");
#endif
        }
        return;
    }

#if LED_EVENT_LIMIT_WHEN_CON_IN
    if(check_led_pre_chg_limit())
    {
        return;
    }
#endif

#if DEBUG_LED_DATA
#if USE_GF_P1
    uint8_t _event_debug = 0;
    if (_event.chg || _event.bud || _event.key || _event.dfu_ver_diff || _event.bum_mac_dismatch || _event.lid ||
     _event.lid_open_when_delay_close || IS_LID_CLOSE() || _event.double_click || _event.charge)
    {
        _event_debug = 1;
        DEBUG_LOG("[led -chg:%d bud:%d key:%d dfu:%d mac-dismacth:%d lid:%d lid(open):%d lid(close):%d d_click:%d charge:%d]\n",
                  _event.chg, _event.bud, _event.key, _event.dfu_ver_diff, _event.bum_mac_dismatch, _event.lid, 
                  _event.lid_open_when_delay_close, IS_LID_CLOSE(), _event.double_click, _event.charge);
    }
#else
    uint8_t _event_debug = 0;
    if(_event.chg || _event.bud || _event.key || _event.dfu_ver_diff || _event.bum_mac_dismatch || _event.lid || _event.lid_open_when_delay_close || IS_LID_CLOSE())
    {
        _event_debug = 1;
        DEBUG_LOG("[led -chg:%d bud:%d key:%d dfu:%d mac-dismacth:%d lid:%d lid(open):%d lid(close):%d]\n",
                  _event.chg, _event.bud, _event.key, _event.dfu_ver_diff, _event.bum_mac_dismatch, _event.lid, _event.lid_open_when_delay_close, IS_LID_CLOSE());
    }
#endif

    static led_state_t led_state_old = LED_STATE_NORMAL;
    static buds_match_t match_old;
    static ver_compare_t ver_old;

    if(match_old!=match || ver_old!=ver || _event_debug)
    {
        match_old = match;
        ver_old = ver;
        DEBUG_LOG("[led state:%s rgb:%s timer:%d match:%d ver:%s]\n", 
        _led_state_state_debug[led.state], _led_rgb_ch_debug[rgb], (timer/(uint16_t)LED_DISPLAY_TIME_BASE), match == BUDS_MAC_MATCH, _ver_debug[ver]);
    }
#endif



#if USE_LED_CHG_EVENT_IN
    if (led.state != LED_STATE_VER_ERR && led.state != LED_STATE_MAC_ERR && led.state != LED_STATE_PAIR)
    {
        if (_event.chg == CHG_EVENT_IN)
        {
#if DEBUG_LED_DATA
            DEBUG_LOG("[led chg-in]\n");
#endif
#if USE_GF_P1
            if (is_led_off())
            {
                led_set_next_smooth(rgb, timer);
            }
            else
            {
                led_reset_timer();
            }
#else
            if (is_led_off())
                led_set_next(rgb, LED_DISPLAY_TIME_ENDLESS);
            else
                led_set_next_smooth(rgb, LED_DISPLAY_TIME_ENDLESS);
#endif
            led.state = LED_STATE_NORMAL;
        }
    }
#endif


#if SAVE_PAIR_STATE
    if (event.keep_led_state_timer > 5)
    {
        led_save_pair_state();
    }
#endif

    uint8_t delay_close_mode = lid_delay_close_runing_mode();
    //开盖事件比开盖状态更快，待优化
    if(is_case_open() 
    || (delay_close_mode && is_case_open()==0))//关盖但是未灭灯
    {
        if(delay_close_mode == 2)
        {
            stop_lid_delay_close_timer();
        }
#if USE_GF_P1
#else
        // if (IS_LID_CLOSE())
        // // if (_event.lid == LID_EVENT_CLOSE)
        // {
        //     led.state = LED_STATE_NORMAL;
        //     led_display_off();
        // }
#endif

        if(led.state == LED_STATE_NORMAL 
        || led.state == LED_STATE_PAIR)
        {
            if(is_key_press()==0)
            {
                if (_event.dfu_ver_diff == 1)
                {
                    //----------------------------
                    // 版本差异
                    //----------------------------
                    led.state = LED_STATE_VER_ERR;
                    led_set_next_breath(RGB_CH_R, LED_DISPLAY_TIME_ENDLESS);
                }
                else if(_event.bum_mac_dismatch)
                {
                    //----------------------------
                    // mac差异
                    //----------------------------
                    led.state = LED_STATE_MAC_ERR;
                    led_set_next_breath(RGB_CH_R, LED_DISPLAY_TIME_ENDLESS);
                }
                
            }
        }
        switch (led.state)
        {
        case LED_STATE_NORMAL:
           

            if (bud_uart_is_connect(BUD_ID_LFET) == 0 && bud_uart_is_connect(BUD_ID_RIGHT) == 0)
            {
                if (_event.soc_change)
                {
#if USE_GF_P1
                        led_set_next_smooth(rgb, timer);
#else
                    if (is_chg_in())
                        led_set_next_smooth(rgb, LED_DISPLAY_TIME_ENDLESS);
                    else
                        led_set_next_smooth(rgb, timer);
#endif
                }
            }

            if (is_pairing(BUD_ID_LFET) || is_pairing(BUD_ID_RIGHT))
            {
                DEBUG_LOG("[led - pair]\n");
                led.state = LED_STATE_PAIR;
                led_set_next_breath(RGB_CH_B, LED_DISPLAY_TIME_ENDLESS, 0);
                break;
            }

            if (_event.bud)//后面要配对判断//配对时候拿出再放入耳机，需要判断一次配对
            {
#if USE_GF_P1

#if SAVE_LAST_LED_FOR_BUD_IN
                if(rgb_old == RGB_CH_R || rgb_old == RGB_CH_G)
                {
                    led_set_next_smooth(rgb_old, timer);
                }
                else
                {
                    led_set_next_smooth(rgb, timer);
                }
                if(_event.bud == BUD_EVENT_IN_BOX_LEFT || _event.bud == BUD_EVENT_IN_BOX_RIGHT)
                    rgb_old = rgb;
#else
                led_set_next_smooth(rgb, timer);
#endif

#else
                if (is_chg_in())
                    led_set_next_smooth(rgb, LED_DISPLAY_TIME_ENDLESS);
                else
                    led_set_next_smooth(rgb, timer);
                // return;
#endif
            }

            //----------------------------
            // 快速开盖
            //----------------------------
            if (_event.lid_open_when_delay_close)
            {
                if (is_chg_in()) // 插线
                {
                   
                }
                else // 没插线
                {
                    // 灯没亮
                    if (is_led_off())
                    {
                        led_set_next_smooth(rgb, timer);
                    }
                    else
                    {
                        // // 接入耳机
                        // if (bud_uart_is_connect(BUD_ID_LFET) || (bud_uart_is_connect(BUD_ID_RIGHT)))
                        // {
                        //     led_set_next_smooth(rgb, timer);
                        // }
                        // else
                            led_reset_timer();
                    }
                }
            }
            //----------------------------
            // 短按
            //----------------------------


#if KEY_FIRST_PRESS
            if (_event.key == KEY_EVENT_SHORT_PRESS)
            {
                DEBUG_LOG("[led - press]\n");
                if (bud_uart_is_connect(BUD_ID_LFET) || (bud_uart_is_connect(BUD_ID_RIGHT)))
                {
                    if (is_led_off() == 0)
                    {
                        // led_set_next_smooth(rgb, timer);
                        // led_close_cur_smooth();
                        led_set_next_smooth(RGB_CH_B, LED_DISPLAY_TIME_ENDLESS);
                    }
                }
                else
                {
                    if (is_led_off())
                    {
                        led_reset_timer();
                    }
                }
            }
#else
            if (_event.key == KEY_EVENT_SHORT_PRESS)
            {
                DEBUG_LOG("[led - press]\n");

                // 灯没亮
                if (is_led_off())
                {
                    led_set_next_smooth(rgb, timer);
                }
                else
                {
                    // 接入耳机
                    if (bud_uart_is_connect(BUD_ID_LFET) || (bud_uart_is_connect(BUD_ID_RIGHT)))
                    {
                        led_set_next_smooth(rgb, timer);
                    }
                    else
                        led_reset_timer();
                }
            }
#endif

            //非升级中
            if(is_in_dfu() == 0)
            {
                if (bud_uart_is_connect(BUD_ID_LFET) || (bud_uart_is_connect(BUD_ID_RIGHT)))
                {
                    //----------------------------
                    // 预-配对
                    //----------------------------
                    if (_event.key == KEY_EVENT_PAIRE_PREPARE)
                    {
                        DEBUG_LOG("[led - pre-pres]\n");
#if KEY_FIRST_PRESS
                        //只有press
#else
                        led_set_next_smooth(RGB_CH_B, LED_DISPLAY_TIME_ENDLESS);
#endif
                    }
                    //----------------------------
                    // 松开
                    //----------------------------
                    else if (_event.key == KEY_EVENT_RELEASE)
                    {
                        DEBUG_LOG("[led - release]\n");
#if KEY_FIRST_PRESS
                        if (check_if_cur_ch(RGB_CH_B) == 0)
                        {
                            // led_display_off();
                            led_set_next_smooth_1(rgb, timer);
                        }
                        else
                        {
                            led_set_next_smooth(rgb, timer);
                        }
#else
                        led_set_next_smooth(rgb, timer);
                        // led_set_next(rgb, timer);
#endif
                        // led_close_cur_smooth();
                    }
                    if (bud_uart_is_connect(BUD_ID_LFET) && (bud_uart_is_connect(BUD_ID_RIGHT)))
                    {
                        //----------------------------
                        // 重置
                        //----------------------------
                        if (_event.key == KEY_EVENT_RESET)
                        {
                            DEBUG_LOG("[led - reset-0]\n");
                            led_set_next_breath(RGB_CH_R, LED_DISPLAY_TIME_ENDLESS, 1);
                            led.state = LED_STATE_RESET;
                        }
                    }
                }
                else
                {
                    if (_event.key == KEY_EVENT_PAIRE_PREPARE)
                    {
                        DEBUG_LOG("[led - pre-pres(no buds) open]\n");
                        if (is_led_off())
                            led_set_next_smooth(rgb, timer);
                        else
                            led_reset_timer();
                    }
#if KEY_FIRST_PRESS
                    if (_event.key == KEY_EVENT_RELEASE)
                    {
                        DEBUG_LOG("[led - release]\n");
                        if (is_led_off())
                            led_set_next_smooth(rgb, timer);
                        else
                            led_reset_timer();
                    }
#endif
                }
            }
            break;

        case LED_STATE_PAIR:
            // if (bud_uart_is_connect(BUD_ID_LFET) == 0 && (bud_uart_is_connect(BUD_ID_RIGHT) == 0))
            // {
            //     led.state = LED_STATE_NORMAL;
            //     led_set_next_smooth(rgb, timer);
            // }

            // if (_event.bud == BUD_EVENT_OUT_BOX_LEFT || _event.bud == BUD_EVENT_OUT_BOX_RIGHT)
            // {
            //     led_clear();
            //     led.state = LED_STATE_NORMAL;
            //     led_set_next_smooth(rgb, timer);
            //     if(is_cmd_state())
            //     {
            //         // 延时对导致cp通讯断开，影响效果
            //         for (uint8_t i = 0; i < 20; i++)
            //         {
            //             factory_mode_handle();
            //             delay_ms(50); //
            //         }
            //     }
            //     else
            //         delay_ms(1000);//TODO
            // }

            if (_event.key == KEY_EVENT_RESET)
            {
                DEBUG_LOG("[led - reset]\n");
                led_set_next_breath(RGB_CH_R, LED_DISPLAY_TIME_ENDLESS, 1);
                led.state = LED_STATE_RESET;
            }
            // if(IS_LID_CLOSE())
            // // if (_event.lid == LID_EVENT_CLOSE)
            // {
            //     led.state = LED_STATE_NORMAL;
            //     led_display_off();
            // }

            uint8_t _is_pair_done[2] = {0,0};
            if (app_bud_is_inbox(BUD_ID_LFET))
            {
                if (bud_uart_is_connect(BUD_ID_LFET))
                {
                    if (bud_update_get_ver_flag(BUD_ID_LFET))
                    {
                        if (is_pairing(BUD_ID_LFET) == 0)
                            _is_pair_done[BUD_ID_LFET] = 1;
                    }
                }
            }
            else
            {
                _is_pair_done[BUD_ID_LFET] = 1;
            }

            if (app_bud_is_inbox(BUD_ID_RIGHT))
            {
                if (bud_uart_is_connect(BUD_ID_RIGHT))
                {
                    if (bud_update_get_ver_flag(BUD_ID_RIGHT))
                    {
                        if (is_pairing(BUD_ID_RIGHT) == 0)
                            _is_pair_done[BUD_ID_RIGHT] = 1;
                    }
                }
            }
            else
            {
                _is_pair_done[BUD_ID_RIGHT] = 1;
            }

#if SAVE_PAIR_STATE
            if(led_get_pair_state())
            {
                if (event.keep_led_state_timer < 12)
                {
                    break;//刚刚开盖/上电时，配对状态没有出来
                }
            }
#endif

#if PAIR_ONLY_WHEN_KEY_RELEASE
            if(is_key_press() )
                break;
#endif

            if(_is_pair_done[BUD_ID_LFET] && _is_pair_done[BUD_ID_RIGHT])
            {
                DEBUG_LOG("[led - pair done]\n");
                led.state = LED_STATE_NORMAL;
#if USE_GF_P1
                led_set_next_smooth(rgb, timer);
#else
                if (is_chg_in())
                    led_set_next_smooth(rgb, LED_DISPLAY_TIME_ENDLESS);
                else
                    led_set_next_smooth(rgb, timer);
#endif
            }

            // if (bud_uart_is_connect(BUD_ID_LFET) && (bud_uart_is_connect(BUD_ID_RIGHT)))
            // {
            //     if(bud_update_get_ver_flag(BUD_ID_LFET) && bud_update_get_ver_flag(BUD_ID_RIGHT))
            //     {
            //         if (is_pairing(BUD_ID_LFET) == 0 && is_pairing(BUD_ID_RIGHT) == 0)
            //         {
            //             DEBUG_LOG("[led - pair done]\n");
            //             led.state = LED_STATE_NORMAL;
            //             if (is_chg_in())
            //                 led_set_next_smooth(rgb, LED_DISPLAY_TIME_ENDLESS);
            //             else
            //                 led_set_next_smooth(rgb, timer);
            //         }
            //     }
            // }
            break;

        case LED_STATE_RESET:
            if (is_pairing(BUD_ID_LFET) || is_pairing(BUD_ID_RIGHT))
            {
                DEBUG_LOG("[led - pair 1]\n");
                led_set_next_breath(RGB_CH_B, LED_DISPLAY_TIME_ENDLESS, 0);
                led.state = LED_STATE_PAIR;
            }

            //如果还是不匹配退出
            // match = get_bud_mac_match();
            if (match == BUDS_MAC_DISMATCH)
            {
                if (_event.key == KEY_EVENT_SHORT_PRESS)
                {
#if USE_GF_P1
                    led_set_next_smooth(rgb, timer);
#else
                    if (is_chg_in())
                        led_set_next_smooth(rgb, LED_DISPLAY_TIME_ENDLESS);
                    else
                        led_set_next_smooth(rgb, timer);
#endif
                    led.state = LED_STATE_NORMAL;
                }
            }
            break;

        case LED_STATE_VER_ERR:
            if ((_event.dfu_ver_diff == 2)//超时
            || (ver == FW_VER_SAME))//主版本相同
            {
                // buds_match_t match = get_bud_mac_match();//升级完成-直接闪
                if (match == BUDS_MAC_DISMATCH)
                {
                    if (is_key_press() == 0)//没按下
                    {
                        led.state = LED_STATE_MAC_ERR;
                        led_set_next_breath(RGB_CH_R, LED_DISPLAY_TIME_ENDLESS);
                    }
                    else
                    {
                        led.state = LED_STATE_MAC_ERR_PAIR;
                        led_set_next_breath(RGB_CH_R, LED_DISPLAY_TIME_ENDLESS);
                    }
                }        
                else
                {
                    if (is_key_press() == 0)//没按下
                    {
                        led.state = LED_STATE_NORMAL;
#if USE_GF_P1
                        led_set_next_smooth(rgb, timer);
#else
                        if (is_chg_in())
                            led_set_next_smooth(rgb, LED_DISPLAY_TIME_ENDLESS);
                        else
                            led_set_next_smooth(rgb, timer);
#endif
                    }
                    else
                    {
                        #if TEST_VER
                            break;//pair未到
                        #endif
                        if (is_pairing(BUD_ID_LFET) || is_pairing(BUD_ID_RIGHT))
                        {
                            DEBUG_LOG("led - pair-1(mac)\n");
                            led.state = LED_STATE_PAIR;
                            led_set_next_breath(RGB_CH_B, LED_DISPLAY_TIME_ENDLESS, 0);
                        }
                    }
                }           
            }

#if USE_GF_P1
            if (_event.lid == LID_EVENT_CLOSE)
            {
                if (is_led_off())
                {
                    led_set_next_smooth(rgb, LED_DISPLAY_TIME_3S);
                }
                else
                {
                    if (led.state == LED_STATE_NORMAL)
                    {
                        led_reset_timer_1(LED_DISPLAY_TIME_3S);
                    }
                    else
                        led_set_next_smooth(rgb, LED_DISPLAY_TIME_3S);
                }
            }

#else
            // if(IS_LID_CLOSE())
            // // if (_event.lid == LID_EVENT_CLOSE)
            // {
            //     led.state = LED_STATE_NORMAL;
            //     led_display_off();
            // }
#endif
            // if (_event.key == KEY_EVENT_PAIRE_PREPARE)
            // {
            //     DEBUG_LOG("led - pre-press 1\n");
            //     led_set_next_smooth(RGB_CH_B, LED_DISPLAY_TIME_60S);
            // }


            // if (_event.bud == BUD_EVENT_OUT_BOX_LEFT || _event.bud == BUD_EVENT_OUT_BOX_RIGHT)
            // {
            //     led.state = LED_STATE_NORMAL;
            //     led_set_next_smooth(rgb, timer);
            // }

            // if (is_pairing(BUD_ID_LFET) || is_pairing(BUD_ID_RIGHT))
            // {
            //     DEBUG_LOG("[led - pair-1]\n");
            //     led.state = LED_STATE_PAIR;
            //     led_set_next_breath(RGB_CH_B, LED_DISPLAY_TIME_ENDLESS, 0);
            //     break;
            // }
            break;

        case LED_STATE_MAC_ERR:
            if (_event.dfu_ver_diff == 1 || (ver == VER_LEFT_NEW || ver == VER_RIGHT_NEW || ver == FW_VER_WAIT_TRANS))
            {
                //----------------------------
                // 版本差异
                //----------------------------
                led.state = LED_STATE_VER_ERR;
                led_set_next_breath(RGB_CH_R, LED_DISPLAY_TIME_ENDLESS);
            }
            // if(IS_LID_CLOSE())
            // // if (_event.lid == LID_EVENT_CLOSE)
            // {
            //     led.state = LED_STATE_NORMAL;
            //     led_display_off();
            // }
            if (_event.key == KEY_EVENT_PAIRE_PREPARE)
            {
                DEBUG_LOG("led - pre-press 1\n");
                // led_set_next_smooth(RGB_CH_B, LED_DISPLAY_TIME_60S);
                led.state = LED_STATE_MAC_ERR_PAIR;
            }
            if (_event.bud == BUD_EVENT_OUT_BOX_LEFT || _event.bud == BUD_EVENT_OUT_BOX_RIGHT)
            {
                // led_clear();
                led.state = LED_STATE_NORMAL;
                if (is_chg_in())
                    led_set_next_smooth(rgb, LED_DISPLAY_TIME_ENDLESS);
                else
                    led_set_next_smooth(rgb, timer);
            }

            // match = get_bud_mac_match();
            if (match == BUDS_MAC_MATCH)
            {
                DEBUG_LOG("led - match \n");
                led.state = LED_STATE_NORMAL;
#if USE_GF_P1
                led_set_next_smooth(rgb, timer);
#else
                if (is_chg_in())
                    led_set_next_smooth(rgb, LED_DISPLAY_TIME_ENDLESS);
                else
                    led_set_next_smooth(rgb, timer);
#endif
            }
            break;

        case LED_STATE_MAC_ERR_PAIR:
            if (_event.key == KEY_EVENT_RELEASE ||
                _event.key == KEY_EVENT_SHORT_PRESS)
            {
                DEBUG_LOG("[led - release(mac)]\n");
                led_set_next_breath(RGB_CH_R, LED_DISPLAY_TIME_ENDLESS);
                led.state = LED_STATE_MAC_ERR;
            }
            // match = get_bud_mac_match();
            if (match == BUDS_MAC_MATCH)
            {
                if (is_pairing(BUD_ID_LFET) || is_pairing(BUD_ID_RIGHT))
                {
                    DEBUG_LOG("led - pair(mac)\n");
                    led.state = LED_STATE_PAIR;
                    led_set_next_breath(RGB_CH_B, LED_DISPLAY_TIME_ENDLESS, 0);
                }
            }
            if (_event.key == KEY_EVENT_RESET)
            {
                DEBUG_LOG("[led - reset]\n");
                led_set_next_breath(RGB_CH_R, LED_DISPLAY_TIME_ENDLESS, 1);
                led.state = LED_STATE_RESET;
            }
            break;
        }
// #if SAVE_LED_STATE
//         led_save_last(led.state, rgb, timer);
// #endif


#if USE_GF_P1
        if (IS_LID_CLOSE())
        // if (_event.lid == LID_EVENT_CLOSE)
        {
// #if SAVE_LED_STATE && LED_STATE_KEY_WAKEUP
//             led_save_last_for_key_sleep(led.state, rgb, timer);
// #endif
            // if (is_led_off())
            // {
            //     led_set_next_smooth(rgb, LED_DISPLAY_TIME_3S);
            // }
            // else
            {
                if (led.state == LED_STATE_NORMAL)
                {
                    if (is_led_off())
                    {
                        led_set_next_smooth(rgb, LED_DISPLAY_TIME_2p47S);
                    }
                    else
                    {
                        if(check_if_cur_ch(rgb))
                        {
                            led_reset_timer_1(LED_DISPLAY_TIME_2p47S);
                        }
                        else
                        {
                            led_set_next(rgb, LED_DISPLAY_TIME_2p47S);
                        }
                    }
                }
                else
                {
                    led_display_off();
                }
                // else
                //     led_set_next_smooth(rgb, LED_DISPLAY_TIME_3S);
            }
        }
        // if (_event.lid == LID_EVENT_CLOSE) //会导致开盖较慢
        // {
        //     if (led.state == LED_STATE_MAC_ERR || led.state == LED_STATE_PAIR)
        //     {
        //         led_display_off();
        //     }
        // }

        if (led.state != LED_STATE_VER_ERR && led.state != LED_STATE_MAC_ERR && led.state != LED_STATE_PAIR)
        {
#if LED_CHECK_CHARGE_EVENT
            if (_event.charge == CHARGE_EVENT_CHARGING || _event.charge == CHARGE_EVENT_FULL)
#else
            if (_event.charge == CHARGE_EVENT_PRE_CHARGING || _event.chg == CHG_EVENT_IN)
#endif
            {
                // if (is_led_off())
                led_set_next_smooth(rgb, timer);
                // else
                //     led_reset_timer();
            }
        }
#endif
    }//开盖----
    else
    {
        //------------------------------------------------
        //  盖子关闭时
        //------------------------------------------------

        led.state = LED_STATE_NORMAL;
        if (_event.lid == LID_EVENT_OPEN)
        {
            // buds_match_t match = get_bud_mac_match();
#if SAVE_LAST_LED_FOR_BUD_IN
            rgb_old = rgb;
#endif
            if (is_in_dfu())
            {
                //----------------------------
                // 版本差异
                //----------------------------
                led.state = LED_STATE_VER_ERR;
                led_set_next_breath(RGB_CH_R, LED_DISPLAY_TIME_ENDLESS);
            }
            else if (ver == VER_LEFT_NEW || ver == VER_RIGHT_NEW || ver == FW_VER_WAIT_TRANS)
            {
                led.state = LED_STATE_VER_ERR;
                led_set_next_breath(RGB_CH_R, LED_DISPLAY_TIME_ENDLESS);
            }
            else if (match == BUDS_MAC_DISMATCH)
            {
                led.state = LED_STATE_MAC_ERR;
                led_set_next_breath(RGB_CH_R, LED_DISPLAY_TIME_ENDLESS);
            }
            else
            {

#if USE_GF_P1
                led_set_next(rgb, timer);
#else
                if (is_chg_in())
                    led_set_next(rgb, LED_DISPLAY_TIME_ENDLESS);
                else
                    led_set_next(rgb, timer);
#endif

#if UPDATE_PAIR_STATE
                if(is_pairing(BUD_ID_LFET) || is_pairing(BUD_ID_RIGHT))
                {
                    DEBUG_LOG("[led - pair - open]\n");
                    led.state = LED_STATE_PAIR;
                    led_set_next_breath(RGB_CH_B, LED_DISPLAY_TIME_ENDLESS, 0);                   
                }
#endif
#if SAVE_PAIR_STATE
                //开盖
                if (led_get_pair_state() == 1)
                {
                    reset_led_save_timer();
                    // update_case_open_state();
                    DEBUG_LOG("[led - pair - open]\n");
                    led.state = LED_STATE_PAIR;
                    led_set_next_breath(RGB_CH_B, LED_DISPLAY_TIME_ENDLESS, 0);
                }
#endif
            }

            //优先级--版本不同时候--但是
            if (match == BUDS_MAC_MATCH && (ver == FW_VER_SAME|| ver == VER_NONE ||  ver == FW_VER_WAIT_TRANS))
            {
                if (is_pairing(BUD_ID_LFET) || is_pairing(BUD_ID_RIGHT))
                {
                    DEBUG_LOG("[led - pair(mac)-2]\n");
                    led.state = LED_STATE_PAIR;
                    led_set_next_breath(RGB_CH_B, LED_DISPLAY_TIME_ENDLESS, 0);
                }
            }
        }
        else
        {



#if SAVE_PAIR_STATE
            reset_led_save_timer();
#endif


            //led_shut_down();
#if USE_GF_P1
            if (_event.key == KEY_EVENT_SHORT_PRESS || (_event.key == KEY_EVENT_PAIRE_PREPARE))
            {
                if (is_led_off())
                {
                    led_set_next_smooth(rgb, timer);
                }
                else
                {
                    led_reset_timer();
                }
            }
    
#if LED_CHECK_CHARGE_EVENT
            if (_event.charge == CHARGE_EVENT_CHARGING || _event.charge == CHARGE_EVENT_FULL)
#else
            if (_event.charge == CHARGE_EVENT_PRE_CHARGING || _event.chg == CHG_EVENT_IN)
#endif
            {
                // if (is_led_off())
                    led_set_next_smooth(rgb, timer);
                // else
                //     led_reset_timer();
            }
            if (_event.charge == CHARGE_EVENT_IDLE)
            {
                if (is_led_off() == 0)
                    led_shut_down();
            }

            if (_event.double_click)
            {
                if (is_led_off())
                    led_set_next_smooth(rgb, LED_DISPLAY_TIME_2S);
                else
                {
                    if(get_cur_timer() == LED_DISPLAY_TIME_2S)//时间长度不同时候，先显示完
                    {
                        led_reset_timer(rgb, LED_DISPLAY_TIME_2S);
                    }
                }
                    // led_reset_timer();
            }
#endif
        }

        // if (_event.lid_open_pair_when_wakeup)
        // {
        //     DEBUG_LOG("[led - pair - wakeup]\n");
        //     led.state = LED_STATE_PAIR;
        //     led_set_next_breath(RGB_CH_B, LED_DISPLAY_TIME_ENDLESS, 0);
        // }
    }

#if TEST_SC7A20_CLICK
    if (_event.double_click)
        led_set_next_smooth(rgb, LED_DISPLAY_TIME_2S);
#endif



}


