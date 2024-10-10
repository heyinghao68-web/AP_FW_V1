#ifndef __DRVER_LED_H__
#define __DRVER_LED_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "n32l40x.h"


#define LED_DISPLAY_BRIGHTNESS_MAX      1000
#define PWM_BLINK_DIF                   50

// #define LED_DISPLAY_BRIGHTNESS_MAX      300
// // #define PWM_BLINK_DIF                   20
// #define PWM_BLINK_DIF                   20

// #define PWM_BLINK_DIF                   120
#define PWM_BLINK_DONW_COUNT01          15
#define PWM_BLINK_DOWN_COUNT02          25
#define PWM_BLINK_UP_COUNT01            15
#define PWM_BLINK_UP_COUNT02            25

// #define PWM_BREATH_DIF                  20    //50
#define PWM_BREATH_DIF                  50    //50
#define PWM_BRIGHT_DOWN_COUNT01         25    //21
#define PWM_BRIGHT_DOWN_COUNT02         43    //25
#define PWM_BRIGHT_UP_COUNT01           21    //21 //
#define PWM_BRIGHT_UP_COUNT02           25    //25 //PWM 上升计数




#define LED_DISPLAY_TIME_1S             50      //20ms*N
#define LED_DISPLAY_TIME_2S             50*2      //20ms*N
#define LED_DISPLAY_TIME_3S             50*3
#define LED_DISPLAY_TIME_8S             50*8
#define LED_DISPLAY_TIME_60S            50*60
#define LED_DISPLAY_TIME_300S           50*300


typedef enum{
    LED_CLOSE,
    LED_BREATH,
    LED_BLINK,
    LED_INDICATE,
}led_disp_t;

typedef enum{
    IND_NULL,
    IND_CASE_SOC,
    IND_BUDS_SOC,
    IND_KEY_PRESS,
    IND_BT_PAIRING,
    IND_STORE_FACTORY,
    IND_VER_ERR,
    IND_BUDS_SOC_KEEP_ON,
}led_indicate_t;

typedef enum{
    RGB_CH_R,
    RGB_CH_G,
    RGB_CH_B,   //white or blue
    RGB_CH_RGB,
}led_rgb_ch_t;

typedef enum{
    ACT_CLOSE,
    ACT_OPEN,
    ACT_CLOSE_OPEN,
    ACT_PWM_UP,
    ACT_PWM_DOWN,
    ACT_KEEP_ON,
}led_action_t;

typedef struct{
    uint16_t val_r;
    uint16_t val_g;
    uint16_t val_b;
}led_pwm_t;

typedef struct{
    uint16_t t_bre;
    uint16_t cnt;       //显示时间计算
    uint16_t cnt_trg;   //显示目标时间
    led_disp_t disp;
    led_indicate_t ind; 
    led_rgb_ch_t ch;    //RGB产色配置
    led_action_t act;
    led_action_t next_act;
    led_pwm_t pwm;
    uint8_t cnt_endless;   
}led_status_t;


extern led_status_t led_status;

void timer5_Configuration(void);
void timer9_init_led_pwm(void);
void set_rgb_green_ch2_val(uint16_t val);
void set_rgb_blue_ch3_val(uint16_t val);
void set_rgb_red_ch4_val(uint16_t val);
void led_display_on(void);
void led_display_off(void);
void update_rgb_ch_val(led_rgb_ch_t ch);
void led_rgb_test(void);
void led_key_press_set(void);
void led_short_press_set(void);
void led_bt_pairing_set(void);
void led_factory_restore_set(void);
void led_display_on_secs(led_rgb_ch_t ch , uint16_t secs);

void set_led_indication(FunctionalState cmd, led_indicate_t ind, uint16_t secs);




#ifdef __cplusplus
}
#endif

#endif  // __DRVER_LED_H__
