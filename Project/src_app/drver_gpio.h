#ifndef __DRVER_GPIO_H__
#define __DRVER_GPIO_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "n32l40x.h"

#include "app_config.h"



//----------- GPIOA
#define COMP_INP_PORT           GPIOA//COMP +
#define COMP_INP_PIN            GPIO_PIN_0
// ADC_CH_2_PA1
#define AD_BATTERY_DIV_PORT     GPIOA
#define AD_BATTERY_DIV_PIN      GPIO_PIN_1
#define AD_BOOST_DIV_PORT       GPIOA
#define AD_BOOST_DIV_PIN        GPIO_PIN_2  

#define COMP_INM_PORT           GPIOA//COMP-
#define COMP_INM_PIN            GPIO_PIN_3
#define COMP_REF_DAC_PORT       GPIOA
#define COMP_REF_DAC_PIN        GPIO_PIN_4

#define CHG_PG_L_PORT           GPIOA
#define CHG_PG_L_PIN            GPIO_PIN_5 //1    5V plug in, 0 out 

#define AD_CHG_PG_L_PORT        GPIOA
#define AD_CHG_PG_L_PIN         GPIO_PIN_5  //测试模式用

#if LR_REVERSE || SUPPORT_P2_TEST_3V_BUG
#define AD_RIGHT_DET_DIV_PORT   GPIOA
#define AD_RIGHT_DET_DIV_PIN    GPIO_PIN_7
#define AD_LEFT_DET_DIV_PORT    GPIOA
#define AD_LEFT_DET_DIV_PIN     GPIO_PIN_6
#else
#define AD_RIGHT_DET_DIV_PORT   GPIOA
#define AD_RIGHT_DET_DIV_PIN    GPIO_PIN_6
#define AD_LEFT_DET_DIV_PORT    GPIOA
#define AD_LEFT_DET_DIV_PIN     GPIO_PIN_7
#endif

#define MCO_OUT_PORT            GPIOA
#define MCO_OUT_PIN             GPIO_PIN_8

#define UART_MCU2BUD_PORT       GPIOA
#define UART_MCU2BUD_PIN        GPIO_PIN_9
#define UART_BUD2MCU_PORT       GPIOA
#define UART_BUD2MCU_PIN        GPIO_PIN_10

#define USB_MCU_N_PORT          GPIOA
#define USB_MCU_N_PIN           GPIO_PIN_11
#define USB_MCU_P_PORT          GPIOA
#define USB_MCU_P_PIN           GPIO_PIN_12
#define SWD_DATA_MCU_PORT       GPIOA
#define SWD_DATA_MCU_PIN        GPIO_PIN_13
#define SWD_CLOCK_MCU_PORT      GPIOA
#define SWD_CLOCK_MCU_PIN       GPIO_PIN_14

#define LID_DETECT_PORT         GPIOA
#define LID_DETECT_PIN          GPIO_PIN_15 //1 open ,0 close

//----------- GPIOB
#define IO_CRICKET_PORT         GPIOB   //耳机检测供电
#define IO_CRICKET_PIN          GPIO_PIN_0

#if LR_REVERSE
#define BOOST_EN_LEFT_PORT      GPIOB
#define BOOST_EN_LEFT_PIN       GPIO_PIN_2//FPF2495 High Enable
#define BOOST_EN_RIGHT_PORT     GPIOB
#define BOOST_EN_RIGHT_PIN      GPIO_PIN_1
#else
#define BOOST_EN_LEFT_PORT      GPIOB
#define BOOST_EN_LEFT_PIN       GPIO_PIN_1//FPF2495 High Enable
#define BOOST_EN_RIGHT_PORT     GPIOB
#define BOOST_EN_RIGHT_PIN      GPIO_PIN_2
#endif

#define CON_DET_MCU_PORT        GPIOB
#define CON_DET_MCU_PIN         GPIO_PIN_3   ///PB3

// #define FAULT_L_OUT_PORT        GPIOB //耳机出错  --下拉
// #define FAULT_L_OUT_PIN         GPIO_PIN_5

#define CHG_DISABLE_PORT        GPIOB //充电开关
#define CHG_DISABLE_PIN         GPIO_PIN_5


// #define FAULT_R_OUT_PORT        GPIOB //耳机出错
// #define FAULT_R_OUT_PIN         GPIO_PIN_4

// #define BUD_EN_LEFT_RIGHT_PORT  GPIOB           //选择左右耳机 0：左
// #define BUD_EN_LEFT_RIGHT_PIN   GPIO_PIN_6      //

#if USE_GF_P1
#define BUD_EN_LEFT_RIGHT_PORT  GPIOB           //选择左右耳机 0：左
#define BUD_EN_LEFT_RIGHT_PIN   GPIO_PIN_10      //
#else
#define BUD_EN_LEFT_RIGHT_PORT  GPIOB           //选择左右耳机 0：左
#define BUD_EN_LEFT_RIGHT_PIN   GPIO_PIN_4      //
#endif

// #define AD_BATTERY_DIV_EN_PORT  GPIOB
// #define AD_BATTERY_DIV_EN_PIN   GPIO_PIN_7

#if USE_AD_BAT_DIV_EN   //使用DOUBLE_CLICK_PORT
#define AD_BATTERY_DIV_EN_PORT  GPIOD
#define AD_BATTERY_DIV_EN_PIN   GPIO_PIN_0
#endif

#define COMP_OUT_PORT           GPIOB
#define COMP_OUT_PIN            GPIO_PIN_8


// CHGLED 引脚 充电中拉低常亮，充满高阻灭灯，充电异常闪烁
#if USE_GF_P1
#define GP0_PORT                GPIOB//充电器反馈
#define GP0_PIN                 GPIO_PIN_9
#define GP1_PORT                GPIOB//充电器反馈
#define GP1_PIN                 GPIO_PIN_11
#else
#define CHG_CHARGING_L_PORT     GPIOB//充电器反馈
#define CHG_CHARGING_L_PIN      GPIO_PIN_9
#endif
// #define GP0_PORT                GPIOB//充电器反馈
// #define GP0_PIN                 GPIO_PIN_9

#if USE_GF_P1
#define TRI_UART1_TX_PORT       GPIOB
#define TRI_UART1_TX_PIN        GPIO_PIN_4
#define TRI_UART1_RX_PORT       GPIOB
#define TRI_UART1_RX_PIN        GPIO_PIN_5
#else
#define TRI_UART1_TX_PORT       GPIOB
#define TRI_UART1_TX_PIN        GPIO_PIN_10
#define TRI_UART1_RX_PORT       GPIOB
#define TRI_UART1_RX_PIN        GPIO_PIN_11
#endif


#define SC7A_IIC_SCL_PIN        GPIO_PIN_6
#define SC7A_IIC_SDA_PIN        GPIO_PIN_7
#define SC7A_IIC_PORT           GPIOB

#define BEE_PWM_PORT            GPIOB
#define BEE_PWM_PIN             GPIO_PIN_12

#define LED_GREEN_PORT          GPIOB
#define LED_GREEN_PIN           GPIO_PIN_13 
#define LED_BLUE_PORT           GPIOB
#define LED_BLUE_PIN            GPIO_PIN_14 
#define LED_RED_PORT            GPIOB
#define LED_RED_PIN             GPIO_PIN_15  

//-------------GPIOC
#define ACC2_ID1_PORT           GPIOC
#define ACC2_ID1_PIN            GPIO_PIN_13

#define BUTTON_PORT             GPIOC
#define BUTTON_PIN              GPIO_PIN_14 //1 idle ,0 down
#define ACC1_ID0_PORT           GPIOC
#define ACC1_ID0_PIN            GPIO_PIN_15     

//-------------GPIOD
#define BOOT0_PORT              GPIOD
#define BOOT0_PIN               GPIO_PIN_0

#if USE_GF_P1
#define DOUBLE_CLICK_PORT              GPIOD
#define DOUBLE_CLICK_PIN               GPIO_PIN_0
#endif

#define DEAD_CASE_L_PORT        GPIOD
#define DEAD_CASE_L_PIN         GPIO_PIN_14 // LDO en
#define BOOST_EN_PORT           GPIOD
#define BOOST_EN_PIN            GPIO_PIN_15 /// low = shutdown, high = active.



// #define charg_status_no_charging    0
// #define charg_status_charging       1
// #define charg_status_charge_full    2
// #define lid_open                    1
// #define lid_close                   0



#if USE_COMP_DAC_6bit
//0--27 -- 1.4
//1--28 -- 1.5
//2--30 -- 1.6
//3--32 -- 1.7
//4--34 -- 1.8
void COMP_set_vol(uint16_t vol);
#endif

void gpio_init(void);
void gpio_test(void);
void gpio_wake_up(void);
void gpio_on(GPIO_Module* GPIOx, uint16_t Pin);
void gpio_off(GPIO_Module* GPIOx, uint16_t Pin);
void gpio_toggle(GPIO_Module* GPIOx, uint16_t Pin);
uint8_t gpio_read(GPIO_Module* GPIOx, uint16_t Pin);
uint8_t get_key(void);
uint8_t get_lid(void);
// uint8_t get_fault(uint8_t bud_id);


void led_blink(void);
void bat_charge_en(void);
// void bat_charge_dis(void);
// uint8_t get_charging(void);
void boost_en(void);
void boost_dis(void);
void ldo_en(void);
void ldo_dis(void);

// void bud_uart_left_en(void);
// void bud_uart_left_dis(void);
// void bud_uart_right_en(void);
// void bud_uart_right_dis(void);
// void bud_prechg_left_en(void);
// void bud_prechg_left_dis(void);
// void bud_prechg_right_en(void);
// void bud_prechg_right_dis(void);

void bud_boost_left_en(void);
void bud_boost_left_dis(void);   
void bud_boost_right_en(void);
void bud_boost_right_dis(void);
void COM_GPIO_Configuration(void);
void COM_GPIO_ENABLE(uint8_t is_on);

void RCC_MCO_output_init(void);
void MCO_set(uint8_t on_off);


// void set_chg_disable(uint8_t on_off);
void _set_gpio(GPIO_Module *GPIOx, uint16_t Pin, uint8_t on_off);
void set_boost(uint8_t on_off);
void set_boost_en(uint8_t bud_id, uint8_t on_off);
// void set_prechg(uint8_t bud_id, uint8_t on_off);
// void set_bud_en(uint8_t bud_id, uint8_t on_off);
uint8_t get_det(uint8_t bud_id);
void set_ldo(uint8_t on_off);
void set_io_cricket(uint8_t on_off);
// #if USE_NEW_BORAD
void set_bud_en_left_right(uint8_t on_off);
// #endif

void ad_battery_div_en(void);
void ad_battery_div_dis(void);
void set_ad_battery_div_en( uint8_t on_off);

uint8_t get_con_0v(void);
#if USE_GF_P1
uint8_t get_charger_gp0(void);
#endif
// uint8_t get_charger_gp0(void);

void acc1_acc2_en(void);
// void acc1_acc2_dis(void);

void acc1_dis(void);
void acc2_dis(void);

void io_cricket_en(void);
void io_cricket_dis(void);
void bud_en_left_right_en(void);
void bud_en_left_right_dis(void);
void led_en(void);
void led_dis(void);
void debug_uart_dis(void);
void mcu2bud_uart_dis(void);

void gpio_all_pin_analog(void);
#if USE_GF_P1
#else
void set_chg_disable_en( uint8_t on_off);
#endif

#ifdef __cplusplus
}
#endif

#endif /* __H__ */

