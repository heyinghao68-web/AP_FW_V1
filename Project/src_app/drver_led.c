#include "drver_led.h"
#include "app_includes.h"
#include "app_bud.h"

led_action_t led_action = ACT_CLOSE;
led_status_t led_status = {0, 0, 0, LED_CLOSE, IND_CASE_SOC, RGB_CH_RGB, ACT_CLOSE, ACT_CLOSE, {0}};

void led_reset_rgb_ch_val(void)
{
    led_status.pwm.val_r = 0;
    led_status.pwm.val_g = 0;
    led_status.pwm.val_b = 0;
}

void led_reset_rgb_ch_val_beside(led_rgb_ch_t cn)
{
    if (cn != RGB_CH_R)
        led_status.pwm.val_r = 0;
    if (cn != RGB_CH_G)
        led_status.pwm.val_g = 0;
    if (cn != RGB_CH_B)
        led_status.pwm.val_b = 0;
}

void led_timer_on(void)
{
    TIM_Enable(TIM5, ENABLE);
}

void led_timer_off(void)
{
    TIM_Enable(TIM5, DISABLE);
}

void led_light_up(void)
{
    led_status.t_bre = 0;
    led_status.cnt = 0;
    led_status.act = ACT_OPEN;
    led_status.disp = LED_BLINK;
    led_timer_on();
}

void led_shut_down(void)
{
    led_status.t_bre = 0;
    led_status.cnt = 0;
    led_status.act = ACT_CLOSE;
    led_status.disp = LED_CLOSE;
    led_timer_on();
}

void set_rgb_ch_pwm(led_rgb_ch_t ch, uint16_t val);
void led_display_keep_on(led_rgb_ch_t cn)
{
    led_reset_rgb_ch_val();
    led_status.ch = cn;
    led_status.act = ACT_KEEP_ON;
    set_rgb_ch_pwm(led_status.ch, LED_DISPLAY_BRIGHTNESS_MAX);
}

void led_display_on(void)
{
    //update_rgb_ch_val(RGB_CH_RGB, LED_DISPLAY_BRIGHTNESS_MAX);
    led_reset_rgb_ch_val();
    led_status.ch = RGB_CH_B;
    led_light_up();
}

void led_display_off(void)
{
    //led_timer_off();
    //update_rgb_ch_val(RGB_CH_RGB, 0);
    led_reset_rgb_ch_val();
    led_status.ch = RGB_CH_B;
    led_shut_down();

}

void led_display_on_bat_secs(bat_level_t level, uint16_t secs)
{
    switch (level)
     {
     case BAT_FULL:
         led_status.ch = RGB_CH_G;
         break;
     
     case BAT_NORMAL:
         led_status.ch = RGB_CH_G;
         break;
    
     case BAT_LOW:
     case BAT_EMPTY:
         led_status.ch = RGB_CH_R;
         break;
     }
    led_status.cnt_trg = secs;
    led_reset_rgb_ch_val();
    led_light_up();
}

void led_display_on_secs(led_rgb_ch_t ch , uint16_t secs)
{
    led_reset_rgb_ch_val();
    led_status.ch = ch;
    led_status.cnt_trg = secs;
    led_light_up();
}

led_rgb_ch_t last_cn = RGB_CH_RGB;
void led_display_soc(uint16_t secs, uint8_t reset)
{
    led_timer_off();    ///

    if (last_cn != led_status.ch)
    {
        last_cn = led_status.ch;
        led_reset_rgb_ch_val();
        led_status.act = ACT_CLOSE_OPEN;
        led_status.disp = LED_BLINK;
        led_timer_on();
    }
    else
    {
        if(reset)
        {
            // led_reset_rgb_ch_val();
            led_status.act = ACT_CLOSE_OPEN;
            led_status.disp = LED_BLINK;
            led_timer_on();
            return;
        }
        else
        {
            led_reset_rgb_ch_val_beside(led_status.ch);
        }
        led_status.cnt_trg = secs;
        led_light_up();
    }

    // led_timer_on();
    // led_status.act = ACT_CLOSE_OPEN;
    // led_status.disp = LED_BLINK;
    // led_status.cnt_trg = secs;
}



void led_display_charge_err_blink(void)
{
    led_reset_rgb_ch_val();
    led_status.t_bre = 0;
    led_status.cnt = 0;
    led_status.ch = RGB_CH_R;
    led_status.cnt_trg = LED_DISPLAY_TIME_3S;
    led_status.act = ACT_PWM_UP;
    led_status.disp = LED_BREATH;
    led_status.ind = IND_STORE_FACTORY;
    led_timer_on();
}


//bt已连接，退出pairing
void led_breath_shut_down(void)
{
    led_status.cnt_trg = 0;
}

void led_open_box_set()
{
    led_reset_rgb_ch_val();
    led_status.cnt_trg = LED_DISPLAY_TIME_8S;
    led_light_up();
}

void led_close_box_set()
{
    led_reset_rgb_ch_val();
    led_status.cnt_trg = LED_DISPLAY_TIME_2S;
    led_light_up();
}

//白灯长亮
void led_key_press_set(void)
{
    led_reset_rgb_ch_val();
    led_status.ch = RGB_CH_B;
    led_status.t_bre = 0;
    led_status.cnt = 0;
    led_status.act = ACT_OPEN;
    led_status.disp = LED_BLINK;
    led_status.cnt_trg = LED_DISPLAY_TIME_2S;
    led_timer_on();
}



void cp_mode_set(led_rgb_ch_t led_rgb_ch)
{
    led_reset_rgb_ch_val();
    led_status.ch = led_rgb_ch;
    led_status.t_bre = 0;
    led_status.cnt = 0;
    led_status.act = ACT_OPEN;
    led_status.disp = LED_BLINK;
    led_timer_on();
}

// void led_key_press_set_2(void)
// {
//     // led_reset_rgb_ch_val();
//     led_status.ch = RGB_CH_B;
//     led_status.t_bre = 0;
//     led_status.cnt = 0;
//     led_status.act = ACT_CLOSE_OPEN;
//     led_status.disp = LED_BLINK;
//     led_timer_on();
// }


void led_short_press_set(void)
{
    led_reset_rgb_ch_val();
    led_status.cnt_trg = LED_DISPLAY_TIME_2S;
    led_light_up();
}

void led_bt_pairing_set(void)
{
    led_reset_rgb_ch_val();
    led_status.t_bre = 0;
    led_status.cnt = 0;
    led_status.ch = RGB_CH_B;
    led_status.cnt_trg = LED_DISPLAY_TIME_300S; //LED_DISPLAY_TIME_60S;
    led_status.act = ACT_PWM_UP;
    led_status.disp = LED_BREATH;
    led_status.ind = IND_BT_PAIRING;
    led_timer_on();
}


void led_bud_ver_err_set(void)
{
    led_reset_rgb_ch_val();
    led_status.t_bre = 0;
    led_status.cnt = 0;
    led_status.ch = RGB_CH_R;
    led_status.cnt_trg = LED_DISPLAY_TIME_300S; //LED_DISPLAY_TIME_60S;
    led_status.act = ACT_PWM_UP;
    led_status.disp = LED_BREATH;
    led_status.ind = IND_BT_PAIRING;
    led_timer_on();
}

void led_factory_restore_set(void)
{
    led_reset_rgb_ch_val();
    led_status.t_bre = 0;
    led_status.cnt = 0;
    led_status.ch = RGB_CH_R;
    led_status.cnt_trg = LED_DISPLAY_TIME_3S;
    led_status.act = ACT_PWM_UP;
    led_status.disp = LED_BREATH;
    led_status.ind = IND_STORE_FACTORY;
    led_timer_on();
}

//tim5 LED定时20ms刷新pwm
void timer5_Configuration(void)
{
    //Configures the different system clocks.
    /* PCLK1 = HCLK/4 */
    ///RCC_ConfigPclk1(RCC_HCLK_DIV4);
    /* TIM5 clock enable */
    RCC_EnableAPB1PeriphClk(RCC_APB1_PERIPH_TIM5, ENABLE);

    //Configure the nested vectored interrupt controller.
    NVIC_InitType NVIC_InitStructure;
    /* Enable the TIM2 global Interrupt */
    NVIC_InitStructure.NVIC_IRQChannel                   = TIM5_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    uint16_t PrescalerValue = 0;
    TIM_TimeBaseInitType TIM_TimeBaseStructure;

    /* Compute the prescaler value */
    PrescalerValue = 23;    //20ms
    /* Time base configuration */
    TIM_InitTimBaseStruct(&TIM_TimeBaseStructure);
    TIM_TimeBaseStructure.Period    = 20000;    ///32768---10ms,10_PrescalerValue
    TIM_TimeBaseStructure.Prescaler = 0;
    TIM_TimeBaseStructure.ClkDiv    = 0;
    TIM_TimeBaseStructure.CntMode   = TIM_CNT_MODE_UP;

    TIM_InitTimeBase(TIM5, &TIM_TimeBaseStructure);
    /* Prescaler configuration */
    TIM_ConfigPrescaler(TIM5, PrescalerValue, TIM_PSC_RELOAD_MODE_IMMEDIATE);
    /* TIM6 enable update irq */
    TIM_ConfigInt(TIM5, TIM_INT_UPDATE, ENABLE);
    /* TIM2 enable counter */
    TIM_Enable(TIM5, ENABLE);
}


///timer9---10k，LED pwm与蜂鸣器
void timer9_init_led_pwm(void)
{
    GPIO_InitType GPIO_InitStructure;
    TIM_TimeBaseInitType TIM_TimeBaseStructure;
    OCInitType TIM_OCInitStructure;
    uint16_t CCR1_Val       = 0;
    uint16_t CCR2_Val       = 0;
    uint16_t CCR3_Val       = 0;
    uint16_t CCR4_Val       = 0;
    uint16_t PrescalerValue = 1;
    /* Compute the prescaler value */
    PrescalerValue = (uint16_t)0;

    GPIO_InitStruct(&GPIO_InitStructure);
    /* GPIOA Configuration:TIM9 Channel1, 2, 3 and 4 as alternate function push-pull */
    GPIO_InitStructure.Pin        = GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Current = GPIO_DC_4mA;
    GPIO_InitStructure.GPIO_Alternate = GPIO_AF1_TIM9; //GPIO_AF2_TIM3;
    GPIO_InitPeripheral(GPIOB, &GPIO_InitStructure);



    RCC_EnableAPB1PeriphClk(RCC_APB1_PERIPH_TIM9, ENABLE);

    /* Time base configuration */
    TIM_InitTimBaseStruct(&TIM_TimeBaseStructure);
    TIM_TimeBaseStructure.Period    = 3150;
    TIM_TimeBaseStructure.Prescaler = PrescalerValue;
    TIM_TimeBaseStructure.ClkDiv    = 0;
    TIM_TimeBaseStructure.CntMode   = TIM_CNT_MODE_UP;
    TIM_InitTimeBase(TIM9, &TIM_TimeBaseStructure);

    /* PWM1 Mode configuration: Channel1 */
    TIM_InitOcStruct(&TIM_OCInitStructure);
    TIM_OCInitStructure.OcMode      = TIM_OCMODE_PWM1;
    TIM_OCInitStructure.OutputState = TIM_OUTPUT_STATE_ENABLE;
    TIM_OCInitStructure.Pulse       = CCR1_Val;
    TIM_OCInitStructure.OcPolarity  = TIM_OC_POLARITY_HIGH;
    TIM_InitOc1(TIM9, &TIM_OCInitStructure);
    TIM_ConfigOc1Preload(TIM9, TIM_OC_PRE_LOAD_ENABLE);


    /* PWM1 Mode configuration: Channel2 */
    TIM_OCInitStructure.OutputState = TIM_OUTPUT_STATE_ENABLE;
    TIM_OCInitStructure.Pulse       = CCR2_Val;
    TIM_OCInitStructure.OcPolarity  = TIM_OC_POLARITY_HIGH; ///TIM_OC_POLARITY_LOW;
    TIM_InitOc2(TIM9, &TIM_OCInitStructure);
    TIM_ConfigOc2Preload(TIM9, TIM_OC_PRE_LOAD_ENABLE);

    /* PWM1 Mode configuration: Channel3 */
    TIM_OCInitStructure.OutputState = TIM_OUTPUT_STATE_ENABLE;
    TIM_OCInitStructure.Pulse       = CCR3_Val;
    TIM_InitOc3(TIM9, &TIM_OCInitStructure);
    TIM_ConfigOc3Preload(TIM9, TIM_OC_PRE_LOAD_ENABLE);

    /* PWM1 Mode configuration: Channel4 */
    TIM_OCInitStructure.OutputState = TIM_OUTPUT_STATE_ENABLE;
    TIM_OCInitStructure.Pulse       = CCR4_Val;
    TIM_InitOc4(TIM9, &TIM_OCInitStructure);
    TIM_ConfigOc4Preload(TIM9, TIM_OC_PRE_LOAD_ENABLE);


    TIM_ConfigArPreload(TIM9, ENABLE);
    /* TIM9 enable counter */
    TIM_Enable(TIM9, ENABLE);
}

void set_bee_ch1_val(uint16_t val)
{
    TIM9->CCDAT1 = val;
}

void set_rgb_green_ch2_val(uint16_t val)
{
#if D1_GF
    TIM9->CCDAT2 = val;
#else
    TIM9->CCDAT3 = val;
#endif
}

void set_rgb_blue_ch3_val(uint16_t val)
{
#if PRO1_VER
    TIM9->CCDAT4 = val;
#elif V3_VER
    TIM9->CCDAT4 = val;
#elif D1_GF
    TIM9->CCDAT3 = val;
#else
    TIM9->CCDAT2 = val;
#endif
}

void set_rgb_red_ch4_val(uint16_t val)
{
#if PRO1_VER
    TIM9->CCDAT2 = val;
#elif V3_VER
    TIM9->CCDAT2 = val;
#else
    TIM9->CCDAT4 = val;
#endif
}


void _debug_led(uint8_t _value)
{
    const char *_s[] = {
    "IND_NULL",
    "IND_CASE_SOC",
    "IND_BUDS_SOC",
    "IND_KEY_PRESS",
    "IND_BT_PAIRING",
    "IND_STORE_FACTORY",
    "IND_VER_ERR",
    "IND_BUDS_SOC_KEEP_ON",
    };

    DEBUG_LOG("[led: %s]\n", _s[_value]);
}

uint8_t is_level_low(bat_level_t level)
{
    return (level == BAT_LOW || level == BAT_EMPTY);
}

uint8_t is_level_full(bat_level_t level)
{
    return (level == BAT_FULL   );
}

void set_led_keep_on(uint8_t onoff)
{
    led_status.cnt_endless = onoff;
}

void set_led_indication(FunctionalState cmd, led_indicate_t ind, uint16_t secs)
{
    bat_level_t bat_level = BAT_NONE;
    bat_level_t level_l = BAT_NONE;
    bat_level_t level_r = BAT_NONE;
    bat_level_t level;
    
    if(ENABLE == cmd)
    {
        led_status.cnt = 0;
        led_status.disp = LED_INDICATE;
        led_status.ind = ind;
        _debug_led(ind);

        bat_level = get_case_bat_level();
        if (bud_uart_is_connect(BUD_ID_LFET))
            level_l = get_bud_bat_level(BUD_ID_LFET);
        if (bud_uart_is_connect(BUD_ID_RIGHT))
            level_r = get_bud_bat_level(BUD_ID_RIGHT);
        switch(ind)
        {
        case IND_BUDS_SOC_KEEP_ON:
            if (level_l == BAT_NONE && level_r == BAT_NONE)
            {
                if (BAT_FULL == get_case_bat_level())
                    led_status.ch = RGB_CH_G;
                else
                    led_status.ch = RGB_CH_R;
            }
            else
            {
                if (is_level_full(level_l) == 0 || is_level_full(level_r) == 0)
                    led_status.ch = RGB_CH_R;
                else
                    led_status.ch = RGB_CH_G;
            }
            led_display_keep_on(led_status.ch);
            break;
            
        case IND_CASE_SOC:
            if (is_level_low(bat_level) ||
                is_level_low(level_l) ||
                is_level_low(level_r))
            {
                led_status.ch = RGB_CH_R;
            }
            else 
            {
                led_status.ch = RGB_CH_G;
            }
            // if(BAT_FULL == get_case_bat_level())   //g
            // {
            //     led_status.ch = RGB_CH_G;
            // }
            // else if(BAT_NORMAL == get_case_bat_level()) //
            // {
            //     led_status.ch = RGB_CH_G;
            // }
            // else                                        //r
            // {
            //     led_status.ch = RGB_CH_R;
            // }
            led_display_soc(secs,0);
            break;
        case IND_BUDS_SOC:

            if (event.bud == BUD_EVENT_IN_BOX_LEFT)
            {
                if (is_level_full(level_l))
                    led_status.ch = RGB_CH_G;
                else
                    led_status.ch = RGB_CH_R;
            }
            else if (event.bud == BUD_EVENT_IN_BOX_RIGHT)
            {
                if (is_level_full(level_r))
                    led_status.ch = RGB_CH_G;
                else
                    led_status.ch = RGB_CH_R;
            }

            // if ((app_bud_is_inbox(BUD_ID_LFET)) && (app_bud_is_inbox(BUD_ID_RIGHT)))
            // {
            //     level = (get_bud_bat_level(BUD_ID_LFET) >= get_bud_bat_level(BUD_ID_RIGHT)) ? get_bud_bat_level(BUD_ID_RIGHT) : get_bud_bat_level(BUD_ID_LFET);
            // }
            // else if ((app_bud_is_inbox(BUD_ID_LFET)))
            // {
            //     level = get_bud_bat_level(BUD_ID_LFET);
            // }
            // else if ((app_bud_is_inbox(BUD_ID_RIGHT)))
            // {
            //     level = get_bud_bat_level(BUD_ID_RIGHT);
            // }
            // else
            // {
            //     return;
            // }

            // if (BAT_FULL == level) // g
            // {
            //     led_status.ch = RGB_CH_G;
            // }
            // else if (BAT_NORMAL == level) //
            // {
            //     led_status.ch = RGB_CH_G;
            // }
            // else // r
            // {
            //     led_status.ch = RGB_CH_R;
            // }

            // if (is_level_low(level_l) ||
            //     is_level_low(level_r))
            // {
            //     led_status.ch = RGB_CH_R;
            // }
            // else
            // {
            //     led_status.ch = RGB_CH_G;
            // }
            led_display_soc(secs,1);
            break;
        case IND_KEY_PRESS:
            led_key_press_set();
            led_status.cnt_trg = secs;
            break;
        case IND_BT_PAIRING:
            led_bt_pairing_set();
            break;
        case IND_STORE_FACTORY:
            led_factory_restore_set();
            break;
        case IND_VER_ERR:
            led_bud_ver_err_set();
            break;
        default:
            led_status.disp = LED_CLOSE;
            break;
        }
    }
    else
    {
        led_status.cnt = 0;
        led_status.disp = LED_CLOSE;
        led_status.ind = IND_NULL;
        led_shut_down();
    }
}

#define LED_IND_COUNTER             40  //250ms*n
void display_led_indication(void)
{
    if(LED_INDICATE == led_status.disp)
    {
        if(led_status.cnt < LED_IND_COUNTER)
        {
            if(IND_BT_PAIRING == led_status.ind)
            {
            
            }
            else if(IND_STORE_FACTORY == led_status.ind)
            {
            
            }
        }
        else
        {
            led_status.disp = LED_CLOSE;
            gpio_off(LED_RED_PORT,LED_RED_PIN);
            gpio_off(LED_GREEN_PORT,LED_GREEN_PIN);
            gpio_off(LED_BLUE_PORT,LED_BLUE_PIN);
        }
        
    }
}


void update_rgb_ch_val(led_rgb_ch_t ch )
{
    switch(ch)
    {
        case RGB_CH_R:
            set_rgb_red_ch4_val(led_status.pwm.val_r);
            break;
        case RGB_CH_G:
            set_rgb_green_ch2_val(led_status.pwm.val_g);
            break;
        case RGB_CH_B:
            set_rgb_blue_ch3_val(led_status.pwm.val_b);
            break;
        case RGB_CH_RGB:
            set_rgb_red_ch4_val(led_status.pwm.val_r);
            set_rgb_green_ch2_val(led_status.pwm.val_g);
            set_rgb_blue_ch3_val(led_status.pwm.val_b);
            break;
        default:
            break;
    }
}




uint16_t get_rgb_ch_pwm(led_rgb_ch_t ch)
{
    uint16_t pwm_tmp;
    switch(ch)
    {
        case RGB_CH_R:
            pwm_tmp = led_status.pwm.val_r;
            break;
        case RGB_CH_G:
            pwm_tmp = led_status.pwm.val_g;
            break;
        case RGB_CH_B:
            pwm_tmp = led_status.pwm.val_b;
            break;
        case RGB_CH_RGB:
            pwm_tmp = led_status.pwm.val_r;
            break;
        default:
            pwm_tmp = 0;
            break;
    }
    return pwm_tmp;
}

uint16_t check_rgb_cn_pwm()
{
    return get_rgb_ch_pwm(led_status.ch);
}

void set_rgb_ch_pwm(led_rgb_ch_t ch, uint16_t val)
{
    switch(ch)
    {
        case RGB_CH_R:
            led_status.pwm.val_r = val;
            break;
        case RGB_CH_G:
            led_status.pwm.val_g = val;
            break;
        case RGB_CH_B:
            led_status.pwm.val_b = val;
            break;
        case RGB_CH_RGB:
            led_status.pwm.val_r = val;
            led_status.pwm.val_g = val;
            led_status.pwm.val_b = val;
            break;
        default:
            break;
    }
    set_rgb_red_ch4_val(led_status.pwm.val_r);
    set_rgb_green_ch2_val(led_status.pwm.val_g);
    set_rgb_blue_ch3_val(led_status.pwm.val_b);
}

void TIM5_IRQHandler(void)
{
    if (TIM_GetIntStatus(TIM5, TIM_INT_UPDATE) != RESET)
    {
        TIM_ClrIntPendingBit(TIM5, TIM_INT_UPDATE);
        
        led_status.cnt++;
        led_status.t_bre +=1;

        uint16_t pwm_tmp = get_rgb_ch_pwm(led_status.ch);
        switch(led_status.act)
        {
            case ACT_KEEP_ON:
                break;
            case ACT_CLOSE:
                if(led_status.t_bre >= PWM_BLINK_DOWN_COUNT02)
                {
                    //printf("t_bre:%d, pwm_tmp:%d.\n", led_status.t_bre, pwm_tmp);
                    led_status.t_bre = 0;
                    led_status.cnt = 0;
                    led_timer_off();
                }
                else
                {
                    if(pwm_tmp >= PWM_BLINK_DIF)
                        pwm_tmp -= PWM_BLINK_DIF;
                    else
                        pwm_tmp = 0;
                }
                break;
            case ACT_CLOSE_OPEN:
                if (pwm_tmp > PWM_BLINK_DIF)
                {
                    pwm_tmp -= PWM_BLINK_DIF;
                    led_status.t_bre = 0;
                }
                else
                {
                    pwm_tmp = 0;
                    if(led_status.t_bre >= 20)
                    {
                        led_status.t_bre = 0;
                        led_light_up();
                    }
                }
                break;
            case ACT_OPEN:
                if(led_status.t_bre >= PWM_BLINK_UP_COUNT02)
                {
                    led_status.t_bre = 0;
                    //led_timer_off();
                    if(led_status.cnt_endless)
                        break;
                    if(led_status.cnt >= led_status.cnt_trg)
                    {
                        led_status.cnt = 0;
                        led_status.act =ACT_CLOSE;
                        //led_timer_off();
                    }
                }
                else if(led_status.t_bre < PWM_BLINK_UP_COUNT01)
                {
                    pwm_tmp += PWM_BLINK_DIF;
                }
                break;
            case ACT_PWM_UP:
                if(led_status.t_bre >= PWM_BRIGHT_UP_COUNT02)
                {
                    led_status.t_bre = 0;
                    led_status.act = ACT_PWM_DOWN;
                }
                else if(led_status.t_bre < PWM_BRIGHT_UP_COUNT01)
                {
                    pwm_tmp += PWM_BREATH_DIF;
                }
                break;
            case ACT_PWM_DOWN:
                if(led_status.t_bre >= PWM_BRIGHT_DOWN_COUNT02)
                {
                    pwm_tmp = 0;
                    led_status.t_bre = 0;
                    if(led_status.cnt >= led_status.cnt_trg)
                    {
                        led_status.cnt = 0;
                        led_timer_off();
                    }
                    else
                        led_status.act = ACT_PWM_UP;
                }
                else if(led_status.t_bre < PWM_BRIGHT_DOWN_COUNT01)
                {
                    if(pwm_tmp >= PWM_BREATH_DIF)
                        pwm_tmp -= PWM_BREATH_DIF;
                    else
                        pwm_tmp = 0;
                    //pwm_tmp -= PWM_BRIGHT_DIF;
                }
                break;
            default:
                break;
        }

        if(pwm_tmp >= LED_DISPLAY_BRIGHTNESS_MAX)
            pwm_tmp = LED_DISPLAY_BRIGHTNESS_MAX;
        set_rgb_ch_pwm(led_status.ch, pwm_tmp);
    }
}





