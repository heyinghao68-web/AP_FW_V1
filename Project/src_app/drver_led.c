#include "drver_led.h"
#include "app_includes.h"
#include "app_bud.h"
#include "stdio.h"



led_status_t led_status ;





#if BREATH_MODE_2

//------------------------------------------
#define LED_BREATH_RED_UP_LEN 72//上升
#define LED_BREATH_RED_UP_WAIT_LEN 50+2 //上升等待

#define LED_BREATH_RED_DOWN_LEN 72//下降
#define LED_BREATH_RED_DOWN_WAIT_LEN 58//下降等待

// #if TEST_BREATH_MAP
// #define LED_BREATH_RED_UP_LEN 10//上升
// #define LED_BREATH_RED_UP_WAIT_LEN 10-2 //上升等待

// #define LED_BREATH_RED_DOWN_LEN 10//下降
// #define LED_BREATH_RED_DOWN_WAIT_LEN 10-2//下降等待
// #endif

#define led_breath_red_min red_breath_up[0] //最小值
#define led_breath_red_max red_breath_up[LED_BREATH_RED_UP_LEN-1] //最大值

#define red_breath_up_CNT (LED_BREATH_RED_UP_LEN + LED_BREATH_RED_UP_WAIT_LEN)
#define red_breath_dowm_CNT (LED_BREATH_RED_DOWN_LEN + LED_BREATH_RED_DOWN_WAIT_LEN)

#define LED_BREATH_RED_DIFF 1  //亮度整体调整
//------------------------------------------
//  +2 快--+3慢 252+2 
#define LED_BREATH_WHITE_UP_LEN 72//上升
#define LED_BREATH_WHITE_UP_WAIT_LEN 50+2 //上升等待

#define LED_BREATH_WHITE_DOWN_LEN 72//下降
#define LED_BREATH_WHITE_DOWN_WAIT_LEN 58//下降等待

// #if TEST_BREATH_MAP
// #define LED_BREATH_WHITE_UP_LEN 10//上升
// #define LED_BREATH_WHITE_UP_WAIT_LEN 10-2 //上升等待

// #define LED_BREATH_WHITE_DOWN_LEN 10//下降
// #define LED_BREATH_WHITE_DOWN_WAIT_LEN 10-2//下降等待
// #endif

#define led_breath_white_min white_breath[0] //最小值
#define led_breath_white_max white_breath[LED_BREATH_WHITE_UP_LEN-1] //最大值

#define white_breath_up_CNT (LED_BREATH_WHITE_UP_LEN + LED_BREATH_WHITE_UP_WAIT_LEN)
#define white_breath_dowm_CNT (LED_BREATH_RED_DOWN_LEN + LED_BREATH_WHITE_DOWN_WAIT_LEN)

#define LED_BREATH_WHITE_DIFF 1  //亮度整体调整
//------------------------------------------

 const uint8_t PWM_BREATH_UP_COUNT[2]               = {LED_BREATH_RED_UP_LEN,           LED_BREATH_WHITE_UP_LEN};
 const uint8_t PWM_BREATH_UP_WAIT_COUNT[2]          = {LED_BREATH_RED_UP_WAIT_LEN,      LED_BREATH_WHITE_UP_WAIT_LEN};
 const uint8_t PWM_BREATH_DOWN_COUNT[2]             = {LED_BREATH_RED_DOWN_LEN,         LED_BREATH_WHITE_DOWN_LEN};
 const uint8_t PWM_BREATH_DOWN_WAIT_COUNT[2]        = {LED_BREATH_RED_DOWN_WAIT_LEN,    LED_BREATH_WHITE_DOWN_WAIT_LEN};
 const uint8_t PWM_BREATH_DIF[2]                    = {LED_BREATH_RED_DIFF,             LED_BREATH_WHITE_DIFF};

#if TEST_BREATH_MAP
// const uint16_t red_breath[] = {
//     1,2,3,4,5,6,7,8,9,10
// };
// const uint16_t white_breath[] = {
//     1,2,3,4,5,6,7,8,9,10
// };
#else
//------------------------------------------
//   呼吸曲线 -- 红色
//------------------------------------------
const uint16_t red_breath[] = {
    // 50,   129,  209,  288,  368,  448,  527,  607,  686,  766,
	// 846,  925,  1005, 1084, 1164, 1244, 1323, 1403, 1482, 1562,
	// 1642, 1721, 1801, 1880, 1960, 2040, 2119, 2199, 2278, 2358,
	// 2438, 2517, 2597, 2676, 2756, 2836, 2915, 2995, 3074, 3154,
	// 3234, 3313, 3393, 3472, 3552, 3632, 3711, 3791, 3870, 3950,
	// 4030, 4109, 4189, 4268, 4348, 4428, 4507, 4587, 4666, 4746,
	// 4826, 4905, 4985, 5064, 5144, 5224, 
    // 5300
// 1,
// 2,3,3,3,3,3,3,4,4,4,
// 4,5,5,6,6,7,7,8,8,9,
// 10,10,11,12,13,14,15,16,17,18,
// 19,20,22,23,24,26,27,28,30,31,
// 33,35,37,39,42,44,46,48,50,52,
// 55,57,60,63,66,68,71,74,76,79,
// 83,86,90,94,97,101,104,108,112,115,
// 118,120,123,126,128,131,133,136,138,141,


1,2,2,2,3,3,3,3,3,
4,4,5,5,5,6,6,7,7,
8,9,10,11,11,12,13,14,15,
17,18,19,20,21,22,24,25,27,
29,31,33,34,36,38,40,42,45,
48,50,52,55,57,60,62,64,69,
72,76,79,82,85,88,91,94,101,
103,105,108,110,112,114,117,119,123,


};
//------------------------------------------
//   呼吸曲线 -- 白色
//------------------------------------------
const uint16_t white_breath[] = {
    // 50,   72,   93,   115,  136,  158,  179,  201,  222,  244,
    // 265,  287,  308,  330,  351,  373,  394,  416,  437,  459,
    // 480,  502,  523,  545,  566,  588,  609,  631,  652,  674,
    // 695,  717,  738,  760,  781,  803,  824,  846,  867,  889,
    // 910,  932,  953,  975,  996,  1018, 1039, 1061, 1082, 1104,
    // 1125, 1147, 1168, 1190, 1211, 1233, 1254, 1276, 1297, 1319,
    // 1340, 1362, 1383, 1405, 1426, 1448, 1469

    // 34,36,38,40,42,44,46,48,50,52,
    // 54,60,66,72,78,84,90,96,102,108,
    // 114,125,136,148,159,170,181,192,204,215,
    // 226,243,260,277,294,311,328,345,362,379,
    // 396,422,448,473,499,525,551,577,602,628,
    // 654,688,722,757,791,825,859,893,928,962,
    // 996,1041,1086,1131,1176,1222,1267,1312,1357,1402,
    // 1447,1479,1511,1544,1576,1608,1640,1672,1705,1737,
    // 1769,


// 13,
// 13,13,14,14,14,14,14,15,15,15,
// 16,16,17,17,18,19,19,20,20,21,
// 22,23,24,25,27,28,29,30,31,32,
// 34,36,37,39,41,42,44,46,47,49,
// 52,54,57,59,62,65,67,70,72,75,
// 78,82,85,89,92,95,99,102,106,109,
// 114,118,123,127,132,136,141,145,150,154,
// 157,161,164,167,170,174,177,180,183,186,


11,12,12,12,12,12,13,13,14,
15,15,16,17,18,19,20,21,23,
24,26,28,29,31,33,34,36,39,
42,45,47,50,52,55,57,60,65,
69,73,77,80,84,88,92,96,104,
109,114,119,124,129,134,140,145,155,
162,168,175,182,189,195,202,209,223,
227,232,237,242,247,252,256,261,271,



};
#endif
const uint16_t *PWM_BREATH_MAP[2] = {red_breath, white_breath};

//color_id 0--red
uint16_t get_up_breath_value(uint8_t color_id,uint8_t count)
{
    uint16_t value = 0;
    uint16_t up_len = PWM_BREATH_UP_COUNT[color_id];
    uint16_t totel_len = PWM_BREATH_UP_COUNT[color_id] + PWM_BREATH_UP_WAIT_COUNT[color_id];
    const uint16_t *p_breath_up = PWM_BREATH_MAP[color_id];
    if(count == 0)
        count = 1;
    if(count > totel_len)
    {
        count = totel_len;
    }
    //
    if(count <= up_len)
    {
        value = p_breath_up[count-1];
    }
    else if(count <= totel_len)
    {
        value = p_breath_up[up_len - 1];;
    }
    return value/PWM_BREATH_DIF[color_id];
}

uint16_t get_down_breath_value(uint8_t color_id,uint8_t count)
{
    uint16_t value = 0;
    uint16_t down_len = PWM_BREATH_DOWN_COUNT[color_id];
    uint16_t totel_len = PWM_BREATH_DOWN_COUNT[color_id] + PWM_BREATH_DOWN_WAIT_COUNT[color_id];
    const uint16_t *p_breath_up = PWM_BREATH_MAP[color_id];
    if (count == 0)
        count = 1;
    if(count > totel_len)
    {
        count = totel_len;
    }
    //
    if(count <= down_len)
    {
        value = p_breath_up[down_len-count];
    }
    else if(count <= totel_len)
    {
        value = p_breath_up[0];
    }
    return value/PWM_BREATH_DIF[color_id];
}


#else


#define red_breath_up_CNT      121
#define red_breath_dowm_CNT    131
#define white_breath_up_CNT    81
#define white_breath_dowm_CNT  174

const uint16_t red_breath_up[121] = {
	50,   129,  209,  288,  368,  448,  527,  607,  686,  766,
	846,  925,  1005, 1084, 1164, 1244, 1323, 1403, 1482, 1562,
	1642, 1721, 1801, 1880, 1960, 2040, 2119, 2199, 2278, 2358,
	2438, 2517, 2597, 2676, 2756, 2836, 2915, 2995, 3074, 3154,
	3234, 3313, 3393, 3472, 3552, 3632, 3711, 3791, 3870, 3950,
	4030, 4109, 4189, 4268, 4348, 4428, 4507, 4587, 4666, 4746,
	4826, 4905, 4985, 5064, 5144, 5224,
	5300, 5300, 5300, 5300, 5300, 5300, 5300, 5300, 5300, 5300,
	5300, 5300, 5300, 5300, 5300, 5300, 5300, 5300, 5300, 5300,
	5300, 5300, 5300, 5300, 5300, 5300, 5300, 5300, 5300, 5300,
	5300, 5300, 5300, 5300, 5300, 5300, 5300, 5300, 5300, 5300,
	5300, 5300, 5300, 5300, 5300, 5300, 5300, 5300, 5300, 5300,
	5300, 5300, 5300, 5300, 5300
};
const uint16_t red_breath_dowm[200] = {
	5224, 5144, 5064, 4985, 4905, 4826, 4746, 4666, 4587, 4507,
	4428, 4348, 4268, 4189, 4109, 4030, 3950, 3870, 3791, 3711,
	3632, 3552, 3472, 3393, 3313, 3234, 3154, 3074, 2995, 2915,
	2836, 2756, 2676, 2597, 2517, 2438, 2358, 2278, 2199, 2119,
	2040, 1960, 1880, 1801, 1721, 1642, 1562, 1482, 1403, 1323,
	1244, 1164, 1084, 1005, 925,  846,  766,  686,  607,  527,
	448,  368,  288,  209,  129,  50,
	30,  30,   30,   30,  30,   30,  30,   30,   30,  30, 
	30,  30,   30,   30,  30,   30,  30,   30,   30,  30, 
	30,  30,   30,   30,  30,   30,  30,   30,   30,  30, 
	30,  30,   30,   30,  30,   30,  30,   30,   30,  30,
	30,  30,   30,   30,  30,   30,  30,   30,   30,  30, 
	30,  30,   30,   30,  30,   30,  30,   30,   30,  30,
	30,  30,   30,   30,  30,   30,  30,   30,   30,  30, 
	30,  30,   30,   30,  30,   30,  30,   30,   30,  30,
	30,  30,   30,   30,  30,   30,  30,   30,   30,  30, 
	30,  30,   30,   30,  30,   30,  30,   30,   30

};
#endif
/**********************************************************************************************************************/
/**********************************************************************************************************************/

	
/************************************白灯呼吸曲线***********************************************************************/	

const uint16_t white_breath_up[81] = {
    50,   51,   53,   56,   60,   65,   71,   78,   86,   95,
   106,  117,  130,  144,  159,  175,  192,  210,  229,  249,
   269,  291,  313,  336,  360,  384,  409,  434,  460,  486,
   513,  540,  567,  595,  623,  651,  679,  707,  735,  763,
   791,  819,  847,  874,  901,  927,  953,  978, 1002, 1026,
  1049, 1071, 1092, 1112, 1131, 1149, 1166, 1181, 1195, 1200,
  1201, 1202, 1203, 1204, 1205, 1206, 1207, 1208, 1209, 1210,
  1211, 1212, 1213, 1214, 1215, 1216, 1217, 1218, 1219, 1220,
  1221
};



const uint16_t white_breath_dowm[200] = {    
    1221, 1220, 1219, 1218, 1217, 1216, 1215, 1214, 1213, 1212, 
    1211, 1210, 1209, 1208, 1207, 1206, 1205, 1204, 1203, 1202, 
    1201, 1200, 1195, 1191, 1181, 1166, 1149, 1131, 1112, 1092, 
    1071, 1049, 1026, 1002, 978,  953,  927,  901,  874,  847, 
    819,  791,  763,  735,  707,  679,  651,  623,  595,  567, 
    540,  513,  486,  460,  434,  409,  384,  360,  336,  313, 
    291,  269,  249,  229,  210,  192,  175,  159,  144,  130, 
    117,  106,  95,   86,   78,   71,   65,   60,   56,   53, 
    51,   
	 50,  50,   50,   50,  50,   50,  50,  50,   50,   50,  50, 
	50,  50,   50,   50,  50,   50,  50,  50,   50,   50,  50, 
	 50,  50,   50,   50,  50,   50,  50,  50,   50,   50,  50, 	
		 50,  50,   50,   50,  50,   50,  50,  50,   50,   50,  50, 
	 50,  50,   50,   50,  50,   50,  50,  50,   50,   50,  50, 
	50,  50,   50,   50,  50,   50,  50,  50,   50,   50,  50, 
	 50,  50,   50,   50,  50,   50,  50,  50,   50,   50,  50, 
	 50,  50,   50,   50,  50,   50,  50,  50,   50,   50,  50, 
	 50,  50,   50,   50,  50,   50,  50,  50,   50,   50,  50, 
		 50,  50,   50,   50,  50,   50,  50,  50,   50,   50,  50, 
	 50,  50,   50,   50,  50,   50,  50,  50,  

};




/**********************************************************************************************************************/	
/**********************************************************************************************************************/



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
    led_status.next.en = 0;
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
    DEBUG_LOG("[led state: %15s]", _s[_value]);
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


#if KEY_FIRST_PRESS
void led_set_next_smooth_1(led_rgb_ch_t ch, uint16_t sec)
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
    led_status.cnt_up_dowm = LED_DOWN_WAIT_COUNT/2;
    led_status.state = LED_CLOSE;
    led_set_common();
}
#endif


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
    

#if  BREATH_LED_ADJUST
uint8_t _cur = 0;
uint8_t _state = 0;
uint16_t _count = 0;
uint8_t led_breath_adjust(void)
{
    if(led_status.state == LED_BREATH_UP || led_status.state == LED_BREATH_DOWN)
    {
        if(led_status.state != _state)
        {
            if(led_status.state == LED_BREATH_UP)
            {
                _count ++;
                if(_count > 10)
                {
                    _count = 0;
                    return 1;
                }
            }
        }
    }
    else 
    {
        _count = 0;
    }
    _state = led_status.state;
    return 0;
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
        // uint8_t breath_run_again = 0;

#if DEBUG_LED_DATA_DRIVER
    uint16_t _cnt = led_status.cnt;
    uint16_t _cnt_up_dowm = led_status.cnt_up_dowm;
    led_state_1_t _state = led_status.state;
#endif  

// RE_RUN:             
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
#if KEY_FIRST_PRESS
                    led_reset_rgb_ch_val();
#endif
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
						if(led_status.cnt_up_dowm <= red_breath_up_CNT)
						{
#if BREATH_MODE_2
					        pwm_tmp = get_up_breath_value(0,led_status.cnt_up_dowm);
#else
					        pwm_tmp = red_breath_up[led_status.cnt_up_dowm-1]/LED_DIV;
#endif
                            // set_rgb_ch_pwm(led_status.cur.ch, red_breath_up[led_status.cnt_up_dowm]);
						}
                        if(led_status.cnt_up_dowm >= red_breath_up_CNT)
						{
							led_status.cnt_up_dowm = 0;
							led_status.state = LED_BREATH_DOWN;
                            // breath_run_again = 1;
						}
						break;
					
					case RGB_CH_B :
						if(led_status.cnt_up_dowm < white_breath_up_CNT)
						{
#if BREATH_MODE_2
					        pwm_tmp = get_up_breath_value(1,led_status.cnt_up_dowm);
#else
					        pwm_tmp = white_breath_up[led_status.cnt_up_dowm]/LED_DIV;
#endif
							// set_rgb_ch_pwm(led_status.cur.ch, white_breath_up[led_status.cnt_up_dowm]);
						}
                        if(led_status.cnt_up_dowm >= white_breath_up_CNT)
						{
							led_status.cnt_up_dowm = 0;
							led_status.state = LED_BREATH_DOWN;
                            // breath_run_again = 1;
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
						
						if(led_status.cnt_up_dowm <= red_breath_dowm_CNT)
						{
#if BREATH_MODE_2
					        pwm_tmp = get_down_breath_value(0,led_status.cnt_up_dowm);
#else
					        pwm_tmp = red_breath_dowm[led_status.cnt_up_dowm-1]/LED_DIV;
#endif
							// set_rgb_ch_pwm(led_status.cur.ch, red_breath_dowm[led_status.cnt_up_dowm]);
						}
                        if(led_status.cnt_up_dowm >= red_breath_dowm_CNT)
						{
							led_status.cnt_up_dowm = 0;
							led_status.state = LED_BREATH_DOWN;
                            if (led_status.cnt_trg == LED_DISPLAY_TIME_ENDLESS)
                            {
#if  BREATH_LED_ADJUST
                                if(led_breath_adjust())
                                {
                                    break;
                                }
#endif
                                led_status.cnt = 0;
								led_status.state = LED_BREATH_UP;
                                // breath_run_again = 1;
                                break;
                            }
                            if(led_status.cnt >= led_status.cnt_trg)
							{
								led_status.cnt = 0;
								led_timer_off();
							}
							else
                            {
								led_status.state = LED_BREATH_UP;
                                // breath_run_again = 1;
                            }
						}
						break;
					
					case RGB_CH_B :
						
						if(led_status.cnt_up_dowm < white_breath_dowm_CNT)
						{
#if BREATH_MODE_2
                            pwm_tmp = get_down_breath_value(1, led_status.cnt_up_dowm);
#else
					        pwm_tmp = white_breath_dowm[led_status.cnt_up_dowm]/LED_DIV;
#endif
							// set_rgb_ch_pwm(led_status.cur.ch, white_breath_dowm[led_status.cnt_up_dowm]);
						}
                        if(led_status.cnt_up_dowm >= white_breath_dowm_CNT)
						{
							led_status.cnt_up_dowm = 0;
							led_status.state = LED_BREATH_DOWN;
                            if (led_status.cnt_trg == LED_DISPLAY_TIME_ENDLESS)
                            {
								led_status.cnt = 0;
								led_status.state = LED_BREATH_UP;
                                // breath_run_again = 1;
                                break;
                            }
							if(led_status.cnt >= led_status.cnt_trg)
							{
								led_status.cnt = 0;
								led_timer_off();
							}
							else
                            {
                                // breath_run_again = 1;
                                led_status.state = LED_BREATH_UP;
                            }
						}
						break;
					
					default :
						break;
				
				}

                break;
            default:
                break;
        }
        // if(breath_run_again)
        // {
        //     breath_run_again = 0;
        //     goto RE_RUN;
        // }

#if DEBUG_LED_DATA_DRIVER
        const char *_s[] = {
        "RGB_CH_NONE",
        "RGB_CH_R",
        "RGB_CH_G",
        "RGB_CH_B",   
        // "RGB_CH_RGB",
        };
        _debug_led_state(_state);
        // DEBUG_LOG("[led -pwm:%d -cnt:%03d -cnt-up-dwn:%03d rgb:%s]\n", pwm_tmp,led_status.cnt,led_status.cnt_up_dowm,_s[led_status.cur.ch]);
        DEBUG_LOG("[led -pwm:%4d -cnt:%03d -cnt-up-dwn:%03d rgb:%s]\n", pwm_tmp,_cnt,_cnt_up_dowm,_s[led_status.cur.ch]);
#endif  

//        if(pwm_tmp >= get_rgb_ch_pwmMAX(led_status.cur.ch))
//            pwm_tmp = get_rgb_ch_pwmMAX(led_status.cur.ch);
       set_rgb_ch_pwm(led_status.cur.ch, pwm_tmp);
       if (pwm_tmp)
           set_boost(1);
    }
}





