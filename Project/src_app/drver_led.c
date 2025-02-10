#include "drver_led.h"
#include "app_includes.h"
#include "app_bud.h"
#include "stdio.h"
 uint8_t PWM_BREATH_DIF_COUNT[2]           = {PWM_BREATH_DIF_1,                PWM_BREATH_DIF_2};
 uint8_t PWM_BREATH_UP_COUNT[2]            = {PWM_BREATH_UP_COUNT_1,           PWM_BREATH_UP_COUNT_2};
 uint8_t PWM_BREATH_UP_WAIT_COUNT[2]       = {PWM_BREATH_UP_WAIT_COUNT_1,      PWM_BREATH_UP_WAIT_COUNT_2};
 uint8_t PWM_BREATH_DOWN_COUNT[2]          = {PWM_BREATH_DOWN_COUNT_1,         PWM_BREATH_DOWN_COUNT_2};
 uint8_t PWM_BREATH_DOWN_WAIT_COUNT[2]     = {PWM_BREATH_DOWN_WAIT_COUNT_1,    PWM_BREATH_DOWN_WAIT_COUNT_2};


led_status_t led_status ;

/***********************************红灯呼吸曲线********************************************************************/ 
// const uint16_t red_breath_up[100] = {100,  200,  300,  400,  500,  600,  700,  800,  900,  1000,
// 							         1100, 1200, 1300, 1400, 1500, 1600, 1700, 1800, 1900, 2000,
// 							         2100, 2200, 2300, 2400, 2500, 2600, 2700, 2800, 2900, 3000,
// 							         3100, 3200, 3300, 3400, 3500, 3600, 3700, 3800, 3900, 4000,
// 							         4100, 4200, 4300, 4400, 4500, 4600, 4700, 4800, 4900, 5000,
// 							         5100, 5200, 5300, 5400, 5500, 5600, 5700, 5800
// };

// const uint16_t red_breath_dowm[100] = {5700, 5600, 5500, 5400, 5300, 5200, 5100, 5000, 4900, 4800,
// 							           4700, 4600, 4500, 4400, 4300, 4200, 4100, 4000, 3900, 3800,
// 								       3700, 3600, 3500, 3400, 3300, 3200, 3100, 3000, 2900, 2800,
// 							           2700, 2600, 2500, 2400, 2300, 2200, 2100, 2000, 1900, 1800,
// 								       1700, 1600, 1500, 1400, 1300, 1200, 1100, 1000, 900 , 800 ,
// 								       700 , 600 , 500 , 400 , 300 , 200 , 100 , 
	
// 									   100 , 100 , 100 ,
// 								       100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 ,
// 								       100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 ,
// 								       100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 ,
// 							           100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 
// };

const uint16_t red_breath_up[100] = {
    100,  111,  123,  136,  150,  164,  179,  194,  210,  227,
    244,  262,  281,  300,  320,  341,  362,  384,  406,  429,
    452,  476,  501,  526,  552,  578,  604,  631,  658,  686,
    714,  742,  771,  801,  831,  861,  892,  923,  954,  985,
    1017, 1050, 1083, 1116, 1150, 1184, 1218, 1253, 1287, 1322,
    1357, 1392, 1427, 1462, 1497, 1532, 1567, 1602, 1637, 1672,
    1707, 1742, 1777, 1812, 1847, 1882, 1917, 1952, 1987, 2022,
    2056, 2091, 2125, 2160, 2194, 2228, 2263, 2297, 2331, 2365,
    2399, 2433, 2467, 2501, 2535, 2569, 2602, 2635, 2668, 2701,
    2733, 2765, 2797, 2828, 2859, 2890, 2920, 2950, 2980, 3000
};
const uint16_t red_breath_dowm[200] = {
    3000, 2980, 2950, 2920, 2890, 2859, 2828, 2797, 2765, 2733,
    2701, 2668, 2635, 2602, 2569, 2535, 2501, 2467, 2433, 2399,
    2365, 2331, 2297, 2263, 2228, 2194, 2160, 2125, 2091, 2056,
    2022, 1987, 1952, 1917, 1882, 1847, 1812, 1777, 1742, 1707,
    1672, 1637, 1602, 1567, 1532, 1497, 1462, 1427, 1392, 1357,
    1322, 1287, 1253, 1218, 1184, 1150, 1116, 1083, 1050, 1017,
    985,  954,  923,  892,  861,  831,  801,  771,  742,  714,
    686,  658,  631,  604,  578,  552,  526,  501,  476,  452,
    429,  406,  384,  362,  341,  320,  300,  281,  262,  244,
    227,  210,  194,  179,  164,  150,  136,  123,  111,  100,
	80 ,  60 ,  30 ,  10 ,  10 ,  10 ,  10 ,  10 ,  10 ,  10 ,
	10 ,  10 ,  10 ,  10 ,  10 ,  10 ,  10 ,   10 ,  10 ,   10 ,
	10 ,  10 ,  10 ,  10 ,  10 ,  10 ,  10 ,   10 ,  10 ,   10 ,
	10 ,  10 ,  10 ,  10 ,  10 ,  10 ,  10 ,   10 ,  10 ,   10 ,
	10 ,  10 ,  10 ,  10 ,  10 ,  10 ,  10 ,   10 ,  10 ,   10 ,
	10 ,  10 ,  10 ,  10 ,  10 ,  10 ,  10 ,   10 ,  10 ,   10 ,
	10 ,  10 ,  10 ,  10 ,  10 ,  10 ,  10 ,   10 ,  10 ,   10 ,
	10 ,  10 ,  10 ,  10 ,  10 ,  10 ,  10 ,   10 ,  10 ,   10 ,
	10 ,  10 ,  10 ,  10 ,  10 ,  10 ,  10 ,   10 ,  10 ,   10 ,
	10 ,  10 ,  10 ,  10 ,  10 ,  10 ,  10 ,   10 ,  10 ,   10 
};

/**********************************************************************************************************************/
/**********************************************************************************************************************/

	
/************************************白灯呼吸曲线***********************************************************************/	

const uint16_t white_breath_up[100] = {100,  110,  121,  133,  146,  160,  175,  191,  208,  226,
									   245,  265,  286,  308,  331,  355,  380,  406,  433,  461, 
									   490,  520,  551,  583,  616,  650,  685,  721,  758,  796,
									   835,  875,  916,  958,  1001, 1045, 1090, 1136, 1183, 1231,
									   1280, 1330, 1381, 1433, 1486, 1540, 1595, 1651, 1708, 1766,
									   1825, 1885, 1946, 2008, 2071, 2135, 2200, 2266, 2333, 2401, 
									   2470, 2540, 2611, 2683, 2756, 2830, 2905, 2981, 3058, 3136,
									   3215, 3295, 3376, 3458, 3541, 3625, 3710, 3796, 3883, 3971,
									   4060
};


const uint16_t white_breath_dowm[200] = {3971,3883,3796,3710,3526,3541,3458,3376,3295,3215,
										 3136,3058,2981,2905,2830,2756,2683,2611,2540,2470,
										 2401,2333,2266,2200,2135,2071,2008,1946,1885,1825,
										 1766,1708,1651,1595,1540,1486,1433,1381,1330,1280,
										 1231,1183,1136,1090,1045,1001,958,916,875,835,
										 796,758,721,685,650,616,583,551,520,490,
										 461,433,406,380,355,331,308,286,265,245,
										 226,208,171,175,160,146,133,121,110,
	
										 100 , 100 , 100 , 100 , 100 , 
								         100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 ,
								         100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 ,
								         100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 ,
								         100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 ,
								         100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 ,
								         100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 ,
								         100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 ,
										 100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 ,
										 100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 , 100 ,
										  

};




/**********************************************************************************************************************/	
/**********************************************************************************************************************/
											   
//uint8_t red_breath_up_CNT          =   (sizeof(red_breath_up)/sizeof(red_breath_up[0]));							
//uint8_t red_breath_dowm_CNT        =   (sizeof(red_breath_dowm)/sizeof(red_breath_dowm[0])); 										
//									
//uint8_t white_breath_up_CNT        =   (sizeof(white_breath_up)/sizeof(white_breath_up[0]));
//uint8_t white_breath_dowm_CNT      =   (sizeof(white_breath_dowm)/sizeof(white_breath_dowm[0]));		
//										
//

// #define red_breath_up_CNT      58
// #define red_breath_dowm_CNT    99
// #define white_breath_up_CNT    81
// #define white_breath_dowm_CNT  174

#define red_breath_up_CNT      100
#define red_breath_dowm_CNT    165
#define white_breath_up_CNT    81
#define white_breath_dowm_CNT  174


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

void _led_timer_off(void)
{
    TIM_Enable(TIM5, DISABLE);
}

void led_timer_off(void)
{
    DEBUG_LOG("[led timer off]\n");
    _led_timer_off();
}


// void led_close_handle();

void led_init(void)
{
    // led_data_t data_empty;
    led_status.state = LED_CLOSE;
    // led_status.ch = RGB_CH_RGB;
    led_status.cnt_trg = 0;
    led_status.cnt = 0;
    led_status.cur.en = 0;
    led_status.last.en = 0;
    led_status.next.en = 0;
    // led_status.func = led_close_handle;
    // led_status.ind = IND_NONE;
    _led_timer_off();
}


void led_light_up(void)
{
    led_status.cnt_up_dowm = 0;
    led_status.cnt = 0;
    led_status.state = LED_OPEN;
    // led_status.disp = LED_BLINK;
    led_timer_on();
}

void led_shut_down(void)
{
    led_status.cnt_up_dowm = 0;
    led_status.cnt = 0;
    led_status.state = LED_CLOSE;
    // led_status.disp = LED_CLOSE;
    led_timer_on();
}

void set_rgb_ch_pwm(led_rgb_ch_t ch, uint16_t val);

void led_display_on(void)
{
    //update_rgb_ch_val(RGB_CH_RGB, LED_DISPLAY_BRIGHTNESS_MAX);
    led_reset_rgb_ch_val();
    // led_status.ch = RGB_CH_B;
    led_light_up();
}

void led_display_off(void)
{
    //led_timer_off();
    //update_rgb_ch_val(RGB_CH_RGB, 0);
    led_reset_rgb_ch_val();
    // led_status.ch = RGB_CH_B;
    led_shut_down();
}





void cp_mode_set(led_rgb_ch_t led_rgb_ch)
{
    led_reset_rgb_ch_val();
    // led_status.ch = led_rgb_ch;
    led_status.cur.ch = led_rgb_ch;
    led_status.cnt_up_dowm = 0;
    led_status.cnt = 0;
    led_status.state = LED_OPEN;
    // led_status.disp = LED_BLINK;
    led_timer_on();
}

// }





//tim5 LED定时5ms刷新pwm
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
    TIM_TimeBaseStructure.Period    = 5001;    ///32768---10ms,10_PrescalerValue
    TIM_TimeBaseStructure.Prescaler = 0;
    TIM_TimeBaseStructure.ClkDiv    = 0;
    TIM_TimeBaseStructure.CntMode   = TIM_CNT_MODE_UP;

    TIM_InitTimeBase(TIM5, &TIM_TimeBaseStructure);
    /* Prescaler configuration */
    TIM_ConfigPrescaler(TIM5, PrescalerValue, TIM_PSC_RELOAD_MODE_IMMEDIATE);
    /* TIM6 enable update irq */
    TIM_ConfigInt(TIM5, TIM_INT_UPDATE, ENABLE);
    /* TIM2 enable counter */
    // TIM_Enable(TIM5, ENABLE);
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
    TIM_TimeBaseStructure.Period    = 5999;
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

void set_rgb_green_pwm(uint16_t val)
{
#if D1_GF
    TIM9->CCDAT2 = val;//2-PB13
#else
    TIM9->CCDAT3 = val;
#endif
}

void set_rgb_blue_pwm(uint16_t val)
{
#if PRO1_VER
    TIM9->CCDAT3 = val;//3-PB14
    // TIM9->CCDAT4 = val;
#elif V3_VER
    TIM9->CCDAT4 = val;
#elif D1_GF
    TIM9->CCDAT3 = val;//3-PB14
#else
    TIM9->CCDAT2 = val;
#endif
}

void set_rgb_red_pwm(uint16_t val)
{
#if PRO1_VER
    TIM9->CCDAT4 = val;//4-PB15
    // TIM9->CCDAT2 = val;
#elif V3_VER
    TIM9->CCDAT2 = val;
#else
    TIM9->CCDAT4 = val;//4-PB15
#endif
}

void _debug_led_rgb(uint8_t _value)
{
    const char *_s[] = {
    "RGB_CH_NONE",
    "RGB_CH_R",
    "RGB_CH_G",
    "RGB_CH_B",   
    // "RGB_CH_RGB",
    };

    DEBUG_LOG("[led rgb: %s]\n", _s[_value]);
}

    
    
#if DEBUG_LED_DATA
void _debug_led_state(uint8_t _value)
{
    const char *_s[] = {
        "LED_CLOSE",
        "LED_OPEN",
        "LED_BREATH_UP",
        "LED_BREATH_DOWN",
    };
    DEBUG_LOG("[led state: %s]", _s[_value]);
}
#endif

uint8_t is_level_low(bat_level_t level)
{
    return (level == BAT_LOW || level == BAT_EMPTY);
}

uint8_t is_level_full(bat_level_t level)
{
    return (level == BAT_FULL);
}



// void update_rgb_ch_val(led_rgb_ch_t ch )
// {
//     switch(ch)
//     {
//         case RGB_CH_R:
//             set_rgb_red_pwm(led_status.pwm.val_r);
//             break;
//         case RGB_CH_G:
//             set_rgb_green_pwm(led_status.pwm.val_g);
//             break;
//         case RGB_CH_B:
//             set_rgb_blue_pwm(led_status.pwm.val_b);
//             break;
//     }
// }




uint16_t get_rgb_ch_pwm(led_rgb_ch_t ch)
{
    uint16_t pwm_tmp = 0;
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
    }
    return pwm_tmp;
}

uint16_t get_rgb_ch_pwmMAX(led_rgb_ch_t ch)
{
	switch(ch)
    {
        case RGB_CH_R:
            return LED_DISPLAY_BRIGHTNESS_MAX_r;
            break;
        case RGB_CH_G:
            return LED_DISPLAY_BRIGHTNESS_MAX;
            break;
        case RGB_CH_B:
             return LED_DISPLAY_BRIGHTNESS_MAX_b;
            break;
    }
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
    }
    set_rgb_red_pwm(led_status.pwm.val_r);
    set_rgb_green_pwm(led_status.pwm.val_g);
    set_rgb_blue_pwm(led_status.pwm.val_b);
}


void led_set_cur(led_data_t led_data)
{
    led_status.cur.sec = led_data.sec;
    led_status.cur.ch = led_data.ch;
    led_status.cur.is_smooth = led_data.is_smooth;
    led_status.cur.is_breath = led_data.is_breath;
}

void led_set_common()
{
    if (led_status.cur.en == 0)
    {
        led_set_cur(led_status.next);
        led_status.next.en = 0;
        led_status.cnt_trg = led_status.cur.sec;
        if (led_status.next.is_breath)
            led_status.state = LED_BREATH_UP;
        else
            led_status.state = LED_OPEN;
    }
    led_timer_on();
}

void led_set_next(led_rgb_ch_t ch, uint16_t sec)
{
    led_status.next.en = 1;
    led_status.next.ch = ch;
    led_status.next.sec = sec;
    led_status.next.is_smooth = 0;
    led_status.next.is_breath = 0;
    //
    led_status.cur.is_breath = 0;
    led_status.cnt = 0;
    led_status.cnt_up_dowm = 0;
    led_status.state =LED_CLOSE;
    led_status.cur.is_smooth = 0;
    led_set_common();
}


void led_reset_timer( )
{
    DEBUG_LOG("[led reset timer]\n");
    led_status.cnt = 0;
    led_status.cnt_up_dowm = 0;
}

uint16_t get_cur_timer()
{
    return led_status.cur.sec;
}

#if USE_GF_P1
void led_reset_timer_1(uint16_t sec)
{
    led_status.cnt = 0;
    led_status.cnt_up_dowm = 0;
    led_status.cur.sec = sec;
    led_status.cnt_trg = sec;
}
#endif


void led_close_cur_smooth( )
{
    led_status.cnt = 0;
    led_status.cnt_up_dowm = 0;
    led_status.state =LED_CLOSE;
    led_status.cur.is_smooth = 1;
    led_status.cur.is_breath = 0;
    led_set_common();
}


void led_open_smooth(led_rgb_ch_t ch, uint16_t sec)
{
    DEBUG_LOG("[led open smooth]\n");

    led_status.cur.sec = sec;
    led_status.cur.is_breath = 0;
    led_status.cur.is_smooth = 1;
    led_status.cnt = 0;
    led_status.cnt_up_dowm = 0;
    led_status.state = LED_OPEN;
}


void led_set_next_smooth(led_rgb_ch_t ch, uint16_t sec)
{
    DEBUG_LOG("[led set next smooth]\n");
    led_status.next.en = 1;
    led_status.next.ch = ch;
    led_status.next.sec = sec;
    led_status.next.is_smooth = 1;
    led_status.next.is_breath = 0;
    //
    led_status.cur.is_breath = 0;
    led_status.cur.is_smooth = 1;
    led_status.cnt = 0;
    led_status.cnt_up_dowm = 0;
    led_status.state = LED_CLOSE;
    led_set_common();
}

void led_set_up_down_max()
{
    DEBUG_LOG("[led set up-down-count max]\n");
    led_status.cnt_up_dowm = LED_DOWN_WAIT_COUNT;
}


void led_set_last(led_rgb_ch_t ch, uint16_t sec)
{
    // led_set_next_smooth(ch,sec);
    led_status.last.en = 1;
    led_status.last.ch = ch;
    led_status.last.sec = sec;
    led_status.last.is_smooth = 1;
    // led_set_common();
}


void led_clear_last()
{
    led_status.last.en = 0;
}


void led_set_next_breath(led_rgb_ch_t ch, uint16_t sec, uint8_t fast)
{
    DEBUG_LOG("[led set breath]\n");
    led_status.next.en = 1;
    led_status.next.ch = ch;
    led_status.next.sec = sec;
    led_status.next.is_smooth = 1;
    led_status.next.is_breath = 1;
    //
    led_status.cur.is_smooth = 1;
    led_status.cnt = 0;
    led_status.cnt_up_dowm = 0;
    led_status.state = LED_CLOSE;
    led_status.breath_type = fast?1:0;
    led_set_common();
}


void led_clear(void)
{
    led_reset_rgb_ch_val();
    set_rgb_red_pwm(led_status.pwm.val_r);
    set_rgb_green_pwm(led_status.pwm.val_g);
    set_rgb_blue_pwm(led_status.pwm.val_b);
}

uint8_t is_led_off(void)
{
    return get_rgb_ch_pwm(led_status.cur.ch)==0;
}

#if USE_GF_P1
uint8_t check_if_cur_ch(led_rgb_ch_t ch)
{
    return led_status.cur.ch == ch;
}
#endif
    
void TIM5_IRQHandler(void)
{
    if (TIM_GetIntStatus(TIM5, TIM_INT_UPDATE) != RESET)
    {
        TIM_ClrIntPendingBit(TIM5, TIM_INT_UPDATE);

        led_status.cnt++;
        led_status.cnt_up_dowm++;

        uint16_t pwm_tmp = get_rgb_ch_pwm(led_status.cur.ch);
        uint8_t breath_index = led_status.breath_type;

#if DEBUG_LED_DATA_DRIVER
        const char *_s[] = {
        "RGB_CH_NONE",
        "RGB_CH_R",
        "RGB_CH_G",
        "RGB_CH_B",   
        // "RGB_CH_RGB",
        };
        _debug_led_state(led_status.state);
        DEBUG_LOG("[led -pwm:%d -cnt:%03d -cnt-up-dwn:%03d rgb:%s]\n", pwm_tmp,led_status.cnt,led_status.cnt_up_dowm,_s[led_status.cur.ch]);
#endif  
                     
        switch(led_status.state)
        {
            case LED_CLOSE:
                if(led_status.cur.is_smooth == 0)
                {
                    led_status.cnt_up_dowm = LED_DOWN_WAIT_COUNT;
                    pwm_tmp = 0;
                    set_rgb_ch_pwm(led_status.cur.ch, pwm_tmp);
                }
                if(led_status.cnt_up_dowm >= LED_DOWN_WAIT_COUNT)
                {
                    led_status.cnt_up_dowm = 0;
                    led_status.cnt = 0;
                    led_timer_off();
                    led_status.cur.en = 0;

                    if(led_status.next.en)
                    {
                        DEBUG_LOG("[led -next bre:%d,sec:%d]", led_status.next.is_breath, (led_status.next.sec / (uint16_t)LED_DISPLAY_TIME_BASE));
                        _debug_led_rgb(led_status.next.ch);
                        led_status.next.en = 0;
                        led_set_cur(led_status.next);
                        if (led_status.cur.is_breath)
                        {
                            led_status.state = LED_BREATH_UP;
                        }
                        else
                            led_status.state = LED_OPEN;
                        led_status.cnt_trg = led_status.cur.sec;
                        led_timer_on();
                    }
                    else if (led_status.last.en)
                    {
                        DEBUG_LOG("[led -last]");
                        _debug_led_rgb(led_status.last.ch);
                        led_set_cur(led_status.last);
                        led_status.state = LED_OPEN;
                        led_status.cnt_trg = led_status.cur.sec;
                        led_timer_on();
                    }
                    // else 
                    // {
                    //     if(led_status.func != 0)
                    //         led_status.func();
                    // }
                }
                else if(led_status.cnt_up_dowm < LED_DOWN_COUNT)
                {
                    if(pwm_tmp >= PWM_VALUE_DIF)
                        pwm_tmp -= PWM_VALUE_DIF;
                    else
                        pwm_tmp = 0;
                }  

                if(pwm_tmp == 0)
                {
                    led_clear();
				} 
				if(pwm_tmp >= get_rgb_ch_pwmMAX(led_status.cur.ch))
					pwm_tmp = get_rgb_ch_pwmMAX(led_status.cur.ch);
				// set_rgb_ch_pwm(led_status.cur.ch, pwm_tmp);
				// if (pwm_tmp)
				// 	set_boost(1);				
                break;

            case LED_OPEN:
                if(pwm_tmp == 0)
                {
                    DEBUG_LOG("[led -cur bre:%d,sec:%d]",led_status.cur.is_breath,led_status.cur.sec/50);
                    _debug_led_rgb(led_status.cur.ch);
                }

                led_status.cur.en = 1;
                if(led_status.cur.is_smooth == 0)
                {
                    led_status.cnt_up_dowm = LED_UP_WAIT_COUNT;
                    pwm_tmp = get_rgb_ch_pwmMAX(led_status.cur.ch);
                }
                if(led_status.cnt_up_dowm >= LED_UP_WAIT_COUNT)
                {
                    led_status.cnt_up_dowm = 0;
                    if(led_status.cnt_trg == LED_DISPLAY_TIME_ENDLESS)
                    {
                        break;
                    }
                    if(led_status.cnt >= led_status.cnt_trg)
                    {
                        led_status.cnt = 0;
                        led_status.state = LED_CLOSE;
                    }
                }
                else if(led_status.cnt_up_dowm < LED_UP_COUNT)
                {
                    pwm_tmp += PWM_VALUE_DIF;
                }
				if(pwm_tmp >= get_rgb_ch_pwmMAX(led_status.cur.ch))
					pwm_tmp = get_rgb_ch_pwmMAX(led_status.cur.ch);
				// set_rgb_ch_pwm(led_status.cur.ch, pwm_tmp);
				// if (pwm_tmp)
				// 	set_boost(1);
                break;
                
            case LED_BREATH_UP:
                led_status.cur.en = 1;
				switch(led_status.cur.ch)
				{
					case RGB_CH_R : 
						if(led_status.cnt_up_dowm >= red_breath_up_CNT)
						{
							led_status.cnt_up_dowm = 0;
							led_status.state = LED_BREATH_DOWN;
						}
						else if(led_status.cnt_up_dowm < red_breath_up_CNT)
						{
					        pwm_tmp = red_breath_up[led_status.cnt_up_dowm]/LED_DIV;
							// set_rgb_ch_pwm(led_status.cur.ch, red_breath_up[led_status.cnt_up_dowm]);
						}
						break;
					
					case RGB_CH_B :
						if(led_status.cnt_up_dowm >= white_breath_up_CNT)
						{
							led_status.cnt_up_dowm = 0;
							led_status.state = LED_BREATH_DOWN;
						}
						else if(led_status.cnt_up_dowm < white_breath_up_CNT)
						{
					        pwm_tmp = white_breath_up[led_status.cnt_up_dowm]/LED_DIV;
							// set_rgb_ch_pwm(led_status.cur.ch, white_breath_up[led_status.cnt_up_dowm]);
						}
						break;
					
					default :
						break;
				
				}
//				}
//                if(led_status.cnt_up_dowm >= PWM_BREATH_UP_WAIT_COUNT[breath_index])
//                {
//                    led_status.cnt_up_dowm = 0;
//                    led_status.state = LED_BREATH_DOWN;
//                }
//                else if(led_status.cnt_up_dowm < PWM_BREATH_UP_COUNT[breath_index])
//                {
//                    pwm_tmp += PWM_BREATH_DIF_COUNT[breath_index];
//                }
                break;
                
            case LED_BREATH_DOWN:
				switch(led_status.cur.ch)
				{
					case RGB_CH_R : 
						if(led_status.cnt_up_dowm >= red_breath_dowm_CNT)
						{
							led_status.cnt_up_dowm = 0;
							led_status.state = LED_BREATH_DOWN;
                            if (led_status.cnt_trg == LED_DISPLAY_TIME_ENDLESS)
                            {
								led_status.cnt = 0;
								led_status.state = LED_BREATH_UP;
                                break;
                            }
                            if(led_status.cnt >= led_status.cnt_trg)
							{
								led_status.cnt = 0;
								led_timer_off();
							}
							else
								led_status.state = LED_BREATH_UP;
						}
						else if(led_status.cnt_up_dowm < red_breath_dowm_CNT)
						{
					        pwm_tmp = red_breath_dowm[led_status.cnt_up_dowm]/LED_DIV;
							// set_rgb_ch_pwm(led_status.cur.ch, red_breath_dowm[led_status.cnt_up_dowm]);
						}
						break;
					
					case RGB_CH_B :
						if(led_status.cnt_up_dowm >= white_breath_dowm_CNT)
						{
							led_status.cnt_up_dowm = 0;
							led_status.state = LED_BREATH_DOWN;
                            if (led_status.cnt_trg == LED_DISPLAY_TIME_ENDLESS)
                            {
								led_status.cnt = 0;
								led_status.state = LED_BREATH_UP;
                                break;
                            }
							if(led_status.cnt >= led_status.cnt_trg)
							{
								led_status.cnt = 0;
								led_timer_off();
							}
							else
								led_status.state = LED_BREATH_UP;
						}
						else if(led_status.cnt_up_dowm < white_breath_dowm_CNT)
						{
					        pwm_tmp = white_breath_dowm[led_status.cnt_up_dowm]/LED_DIV;
							// set_rgb_ch_pwm(led_status.cur.ch, white_breath_dowm[led_status.cnt_up_dowm]);
						}
						break;
					
					default :
						break;
				
				}
//                if(led_status.cnt_up_dowm >= PWM_BREATH_DOWN_WAIT_COUNT[breath_index])
//                {
//                    // pwm_tmp = 0;
//                    led_status.cnt_up_dowm = 0;
//                    if(led_status.cnt >= led_status.cnt_trg)
//                    {
//                        led_status.cnt = 0;
//                        led_timer_off();
//                    }
//                    else
//                        led_status.state = LED_BREATH_UP;
//                }
//                else if(led_status.cnt_up_dowm < PWM_BREATH_DOWN_COUNT[breath_index])
//                {
//                    if(pwm_tmp >= PWM_BREATH_DIF_COUNT[breath_index])
//                        pwm_tmp -= PWM_BREATH_DIF_COUNT[breath_index];
//                    else
//                        pwm_tmp = 0;
//                    //pwm_tmp -= PWM_BRIGHT_DIF;
//                }
                break;
            default:
                break;
        }

//        if(pwm_tmp >= get_rgb_ch_pwmMAX(led_status.cur.ch))
//            pwm_tmp = get_rgb_ch_pwmMAX(led_status.cur.ch);
       set_rgb_ch_pwm(led_status.cur.ch, pwm_tmp);
       if (pwm_tmp)
           set_boost(1);
    }
}





