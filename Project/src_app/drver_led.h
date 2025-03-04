#ifndef __DRVER_LED_H__
#define __DRVER_LED_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "n32l40x.h"

#define LED_DIV 10

#define LED_DISPLAY_BRIGHTNESS_MAX      1500/LED_DIV
#define LED_DISPLAY_BRIGHTNESS_MAX_r    1500/LED_DIV
#define LED_DISPLAY_BRIGHTNESS_MAX_b    1500/LED_DIV

#define PWM_VALUE_DIF                   40/LED_DIV  //(50*20=1000) 每次变化的pwm值

#define LED_DOWN_COUNT                  100  //下降
#define LED_DOWN_WAIT_COUNT             110  //下降+延时
#define LED_UP_COUNT                    100  //上升
#define LED_UP_WAIT_COUNT               110  //上升+延时

#define PWM_BREATH_DIF_1                150  //每次变化的pwm值
#define PWM_BREATH_UP_COUNT_1           30  //上升 
#define PWM_BREATH_UP_WAIT_COUNT_1      25  //上升+延时
#define PWM_BREATH_DOWN_COUNT_1         20  //下降
#define PWM_BREATH_DOWN_WAIT_COUNT_1    38  //下降+延时

#define PWM_BREATH_DIF_2                50    //每次变化的pwm值
#define PWM_BREATH_UP_COUNT_2           60    //上升 
#define PWM_BREATH_UP_WAIT_COUNT_2      19    //上升+延时
#define PWM_BREATH_DOWN_COUNT_2         34    //下降
#define PWM_BREATH_DOWN_WAIT_COUNT_2    20    //下降+延时

// const uint8_t PWM_BREATH_DIF_COUNT[2]   ;
// const uint8_t PWM_BREATH_UP_COUNT[2]    ;
// const uint8_t PWM_BREATH_UP_WAIT_COUNT[2]   ;
// const uint8_t PWM_BREATH_DOWN_COUNT[2]      ;
// const uint8_t PWM_BREATH_DOWN_WAIT_COUNT[2] ;


// #define LED_DISPLAY_TIME_BASE           (200)//4.13? 浮点
// #define LED_DISPLAY_TIME_1S             1*LED_DISPLAY_TIME_BASE        //20ms*N
// #define LED_DISPLAY_TIME_2S             2*LED_DISPLAY_TIME_BASE      //20ms*N
// #define LED_DISPLAY_TIME_3S             3*LED_DISPLAY_TIME_BASE
// #define LED_DISPLAY_TIME_8S             8*LED_DISPLAY_TIME_BASE
// #define LED_DISPLAY_TIME_10S            10*LED_DISPLAY_TIME_BASE
// #define LED_DISPLAY_TIME_60S            60*LED_DISPLAY_TIME_BASE
// #define LED_DISPLAY_TIME_300S           300*LED_DISPLAY_TIME_BASE
// #define LED_DISPLAY_TIME_ENDLESS        0xFFFF//(-1)

#define LED_DISPLAY_TIME_BASE           (200)//4.13? 浮点
#define LED_DISPLAY_TIME_1S             1*LED_DISPLAY_TIME_BASE      //20ms*N
#define LED_DISPLAY_TIME_2S             373      					//2.05
#define LED_DISPLAY_TIME_2_5S         	475							//2.575
#define LED_DISPLAY_TIME_2p47S          427//3*LED_DISPLAY_TIME_BASE
#define LED_DISPLAY_TIME_3S             3*LED_DISPLAY_TIME_BASE
#define LED_DISPLAY_TIME_4S             753							//3.95
#define LED_DISPLAY_TIME_8S             1573						//8.05
#define LED_DISPLAY_TIME_10S            10*LED_DISPLAY_TIME_BASE
#define LED_DISPLAY_TIME_10_5S          2100						//10.5
#define LED_DISPLAY_TIME_60S            60*LED_DISPLAY_TIME_BASE
#define LED_DISPLAY_TIME_300S           300*LED_DISPLAY_TIME_BASE
#define LED_DISPLAY_TIME_ENDLESS        0xFFFF//(-1)

// typedef enum{
//     LED_CLOSE,
//     LED_BREATH,
//     LED_BLINK,
//     LED_INDICATE,
// }led_disp_t;

typedef enum{
    IND_NULL,
    IND_CASE_SOC,
    IND_BUDS_SOC,
    IND_KEY_PRESS,
    IND_BT_PAIRING,
    IND_STORE_FACTORY,
    IND_VER_ERR,
}led_indicate_t;

typedef enum{
    RGB_CH_NONE,
    RGB_CH_R,
    RGB_CH_G,
    RGB_CH_B,   //white or blue
}led_rgb_ch_t;

typedef enum{
    LED_CLOSE,
    LED_OPEN,
    LED_BREATH_UP,
    LED_BREATH_DOWN,
}led_state_1_t;

typedef struct{
    uint16_t val_r;
    uint16_t val_g;
    uint16_t val_b;
}led_pwm_t;


typedef struct{
    uint8_t en; 
    led_rgb_ch_t ch; 
    uint16_t sec;  
    uint8_t is_smooth;      //灯的模式 1：渐变
    uint8_t is_breath;      //1：呼吸
}led_data_t;

// typedef void (*func_t)();
typedef struct{
    uint16_t cnt_up_dowm;   //渐变计数
    uint16_t cnt;           //显示时间计算
    uint16_t cnt_trg;       //显示目标时间
    
    uint8_t breath_type;       //0:慢 1:快

    led_state_1_t state;
    led_pwm_t pwm;
    
    led_data_t last;
    led_data_t cur;
    led_data_t next;
    // func_t func;
}led_status_t;

extern led_status_t led_status;

void timer5_Configuration(void);
void timer9_init_led_pwm(void);
void set_rgb_green_pwm(uint16_t val);
void set_rgb_blue_pwm(uint16_t val);
void set_rgb_red_pwm(uint16_t val);
void led_display_on(void);
void led_display_off(void);
// void update_rgb_ch_val(led_rgb_ch_t ch);
void led_rgb_test(void);
void led_key_press_set(void);
void led_short_press_set(void);
void led_bt_pairing_set(void);
void led_factory_restore_set(void);
void led_display_on_secs(led_rgb_ch_t ch , uint16_t secs);

// void set_led_indication(FunctionalState cmd, led_indicate_t ind, uint16_t secs);
void led_set_next(led_rgb_ch_t ch, uint16_t sec);

uint8_t is_led_off(void);
void led_set_next_smooth(led_rgb_ch_t ch, uint16_t sec);



#ifdef __cplusplus
}
#endif

#endif  // __DRVER_LED_H__
