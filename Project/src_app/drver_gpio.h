#ifndef __DRVER_GPIO_H__
#define __DRVER_GPIO_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "n32l40x.h"

#include "app_config.h"

#if USE_NEW_BORAD

#define AD_BATTERY_DIV_PORT     GPIOA
#define AD_BATTERY_DIV_PIN      GPIO_PIN_1

#define AD_RIGHT_DET_DIV_PORT       GPIOA
#define AD_RIGHT_DET_DIV_PIN        GPIO_PIN_6
#define AD_LEFT_DET_DIV_PORT        GPIOA
#define AD_LEFT_DET_DIV_PIN         GPIO_PIN_7

#define BUD_EN_LEFT_RIGHT_PORT  GPIOA           //选择左右耳机 0：左
#define BUD_EN_LEFT_RIGHT_PIN   GPIO_PIN_2      //
//#define AD_BOOST_DIV_PORT       GPIOA
//#define AD_BOOST_DIV_PIN        GPIO_PIN_2  //
#define ACC2_ID1_PORT           GPIOA
#define ACC2_ID1_PIN            GPIO_PIN_2

#if 1   

#define TRI_UART1_TX_PORT       GPIOB
#define TRI_UART1_TX_PIN        GPIO_PIN_10
#define TRI_UART1_RX_PORT       GPIOB
#define TRI_UART1_RX_PIN        GPIO_PIN_11

///PA9---tx、PA10---rx
// #define TRI_UART1_TX_PORT       GPIOA
// #define TRI_UART1_TX_PIN        GPIO_PIN_9
// #define TRI_UART1_RX_PORT       GPIOA
// #define TRI_UART1_RX_PIN        GPIO_PIN_10
#else
#define TRI_UART1_TX_PORT       GPIOA
#define TRI_UART1_TX_PIN        GPIO_PIN_4
#define TRI_UART1_RX_PORT       GPIOA
#define TRI_UART1_RX_PIN        GPIO_PIN_5
#endif

#define BUD_PRECHG_RIGHT_PORT   GPIOA
#define BUD_PRECHG_RIGHT_PIN    GPIO_PIN_6
#define BUD_PRECHG_LEFT_PORT    GPIOA
#define BUD_PRECHG_LEFT_PIN     GPIO_PIN_7
// #define CHG_PG_L_PORT           GPIOA
// #define CHG_PG_L_PIN            GPIO_PIN_8 //1    5V plug in, 0 out 
#define CHG_PG_L_PORT           GPIOA
#define CHG_PG_L_PIN            GPIO_PIN_5 //1    5V plug in, 0 out 

//TODO 有冲突，避开
// #define BOOST_EN_LEFT_PORT      GPIOA
// #define BOOST_EN_LEFT_PIN       GPIO_PIN_9//FPF2495 High Enable
// #define BOOST_EN_RIGHT_PORT     GPIOA
// #define BOOST_EN_RIGHT_PIN      GPIO_PIN_10

#define BOOST_EN_LEFT_PORT      GPIOB
#define BOOST_EN_LEFT_PIN       GPIO_PIN_1//FPF2495 High Enable
#define BOOST_EN_RIGHT_PORT     GPIOB
#define BOOST_EN_RIGHT_PIN      GPIO_PIN_2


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

//GPIOB
#define BUD_DET_RET_LEFT_PORT   GPIOB
#define BUD_DET_RET_LEFT_PIN    GPIO_PIN_0
#define BUD_DET_RET_RIGHT_PORT  GPIOB
#define BUD_DET_RET_RIGHT_PIN   GPIO_PIN_1
#define BUD_EN_LEFT_PORT        GPIOB
#define BUD_EN_LEFT_PIN         GPIO_PIN_2

#define CON_DET_MCU_PORT        GPIOB
#define CON_DET_MCU_PIN         GPIO_PIN_3   ///PB3

// #define UART_MCU2BUD_RIGHT_PORT GPIOB
// #define UART_MCU2BUD_RIGHT_PIN  GPIO_PIN_4
// #define UART_BUD2MCU_RIGHT_PORT GPIOB
// #define UART_BUD2MCU_RIGHT_PIN  GPIO_PIN_5

#define FAULT_L_OUT_PORT GPIOB //耳机出错
#define FAULT_L_OUT_PIN  GPIO_PIN_4
#define FAULT_R_OUT_PORT GPIOB //耳机出错
#define FAULT_R_OUT_PIN  GPIO_PIN_5


// #define I2C_AUTH_SCL_PORT       GPIOB
// #define I2C_AUTH_SCL_PIN        GPIO_PIN_6
// #define I2C_AUTH_SDA_PORT       GPIOB
// #define I2C_AUTH_SDA_PIN        GPIO_PIN_7

#define GP0_PORT                GPIOB//充电器反馈
#define GP0_PIN                 GPIO_PIN_9

// #define CHG_DISABLE_PORT        GPIOB
// #define CHG_DISABLE_PIN         GPIO_PIN_9//高电平使能充电，低电平不使能充电



// #define UART_MCU2BUD_LEFT_PORT  GPIOB
// #define UART_MCU2BUD_LEFT_PIN   GPIO_PIN_10
// #define UART_BUD2MCU_LEFT_PORT  GPIOB
// #define UART_BUD2MCU_LEFT_PIN   GPIO_PIN_11

#define CHG_CHARGING_L_PORT     GPIOB
#define CHG_CHARGING_L_PIN      GPIO_PIN_12
// #define TEST_LED_GREEN_PORT     GPIOB
// #define TEST_LED_GREEN_PIN      GPIO_PIN_13
#define LED_GREEN_PORT          GPIOB
#define LED_GREEN_PIN           GPIO_PIN_13 ///PB13
#define LED_BLUE_PORT           GPIOB
#define LED_BLUE_PIN            GPIO_PIN_14 ///PB14
#define LED_RED_PORT            GPIOB
#define LED_RED_PIN             GPIO_PIN_15  ///PB15

//GPIOC
#define BUD_EN_RIGHT_PORT       GPIOC
#define BUD_EN_RIGHT_PIN        GPIO_PIN_13
#define BUTTON_PORT             GPIOC
#define BUTTON_PIN              GPIO_PIN_14 //1 idle ,0 down
#define ACC1_ID0_PORT           GPIOC
#define ACC1_ID0_PIN            GPIO_PIN_15     ///PC15



//GPIOD
#define BOOT0_PORT              GPIOD
#define BOOT0_PIN               GPIO_PIN_0
#define DEAD_CASE_L_PORT        GPIOD//
#define DEAD_CASE_L_PIN         GPIO_PIN_14// LDO en
#define BOOST_EN_PORT           GPIOD
#define BOOST_EN_PIN            GPIO_PIN_15     /// low = shutdown, high = active.


#define I2C_AUTH_PWR_PORT       GPIOD
#define I2C_AUTH_PWR_PIN        NULL //GPIO_PIN_14



#define charg_status_no_charging    0
#define charg_status_charging       1
#define charg_status_charge_full    2
#define lid_open                    1
#define lid_close                   0


#else


//GPIOA
#define DEAD_CASE_L_PORT        GPIOA//
#define DEAD_CASE_L_PIN         GPIO_PIN_0// LDO en
#define AD_BATTERY_DIV_PORT     GPIOA//
#define AD_BATTERY_DIV_PIN      GPIO_PIN_1
#define AD_BOOST_DIV_PORT       GPIOA
#define AD_BOOST_DIV_PIN        GPIO_PIN_2
#define ACC2_ID1_PORT           GPIOA
#define ACC2_ID1_PIN            GPIO_PIN_3
#define TRI_UART1_TX_PORT       GPIOA
#define TRI_UART1_TX_PIN        GPIO_PIN_4
#define TRI_UART1_RX_PORT       GPIOA
#define TRI_UART1_RX_PIN        GPIO_PIN_5
#define BUD_PRECHG_RIGHT_PORT   GPIOA
#define BUD_PRECHG_RIGHT_PIN    GPIO_PIN_6
#define BUD_PRECHG_LEFT_PORT    GPIOA
#define BUD_PRECHG_LEFT_PIN     GPIO_PIN_7
#define CHG_PG_L_PORT           GPIOA
#define CHG_PG_L_PIN            GPIO_PIN_8
#define BOOST_EN_LEFT_PORT      GPIOA
#define BOOST_EN_LEFT_PIN       GPIO_PIN_9//FPF2495 High Enable
#define BOOST_EN_RIGHT_PORT     GPIOA
#define BOOST_EN_RIGHT_PIN      GPIO_PIN_10
#define USB_MCU_N_PORT          GPIOA
#define USB_MCU_N_PIN           GPIO_PIN_11
#define USB_MCU_P_PORT          GPIOA
#define USB_MCU_P_PIN           GPIO_PIN_12
#define SWD_DATA_MCU_PORT       GPIOA
#define SWD_DATA_MCU_PIN        GPIO_PIN_13
#define SWD_CLOCK_MCU_PORT      GPIOA
#define SWD_CLOCK_MCU_PIN       GPIO_PIN_14
#define LID_DETECT_PORT         GPIOA
#define LID_DETECT_PIN          GPIO_PIN_15

//GPIOB
#define BUD_DET_RET_LEFT_PORT   GPIOB
#define BUD_DET_RET_LEFT_PIN    GPIO_PIN_0
#define BUD_DET_RET_RIGHT_PORT  GPIOB
#define BUD_DET_RET_RIGHT_PIN   GPIO_PIN_1
#define BUD_EN_LEFT_PORT        GPIOB
#define BUD_EN_LEFT_PIN         GPIO_PIN_2
#define LED_RED_PORT            GPIOB
#define LED_RED_PIN             GPIO_PIN_3
#define UART_MCU2BUD_RIGHT_PORT GPIOB
#define UART_MCU2BUD_RIGHT_PIN  GPIO_PIN_4
#define UART_BUD2MCU_RIGHT_PORT GPIOB
#define UART_BUD2MCU_RIGHT_PIN  GPIO_PIN_5
// #define I2C_AUTH_SCL_PORT       GPIOB
// #define I2C_AUTH_SCL_PIN        GPIO_PIN_6
// #define I2C_AUTH_SDA_PORT       GPIOB
// #define I2C_AUTH_SDA_PIN        GPIO_PIN_7
#define CHG_DISABLE_PORT        GPIOB
#define CHG_DISABLE_PIN         GPIO_PIN_9//高电平使能充电，低电平不使能充电
#define UART_MCU2BUD_LEFT_PORT  GPIOB
#define UART_MCU2BUD_LEFT_PIN   GPIO_PIN_10
#define UART_BUD2MCU_LEFT_PORT  GPIOB
#define UART_BUD2MCU_LEFT_PIN   GPIO_PIN_11
#define CHG_CHARGING_L_PORT     GPIOB
#define CHG_CHARGING_L_PIN      GPIO_PIN_12
#define CON_DET_MCU_PORT        GPIOB
#define CON_DET_MCU_PIN         GPIO_PIN_13
#define ACC1_ID0_PORT           GPIOB
#define ACC1_ID0_PIN            GPIO_PIN_14
#define BOOST_EN_PORT           GPIOB
#define BOOST_EN_PIN            GPIO_PIN_15// low = shutdown, high = active.

//GPIOC
#define BUD_EN_RIGHT_PORT       GPIOC
#define BUD_EN_RIGHT_PIN        GPIO_PIN_13
#define TEST_LED_GREEN_PORT     GPIOC
#define TEST_LED_GREEN_PIN      GPIO_PIN_13
#define BUTTON_PORT             GPIOC
#define BUTTON_PIN              GPIO_PIN_14
#define LED_BLUE_PORT           GPIOC
#define LED_BLUE_PIN            GPIO_PIN_15

//GPIOD
#define BOOT0_PORT              GPIOD
#define BOOT0_PIN               GPIO_PIN_0
#define I2C_AUTH_PWR_PORT       GPIOD
#define I2C_AUTH_PWR_PIN        GPIO_PIN_14
#define LED_GREEN_PORT          GPIOD
#define LED_GREEN_PIN           GPIO_PIN_15
#define charg_status_no_charging    0
#define charg_status_charging       1
#define charg_status_charge_full    2
#define lid_open                    1
#define lid_close                   0


#endif

void gpio_init(void);
void gpio_test(void);
void gpio_sleep(void);
void gpio_wake_up(void);
void gpio_on(GPIO_Module* GPIOx, uint16_t Pin);
void gpio_off(GPIO_Module* GPIOx, uint16_t Pin);
void gpio_toggle(GPIO_Module* GPIOx, uint16_t Pin);
uint8_t gpio_read(GPIO_Module* GPIOx, uint16_t Pin);
uint8_t get_key(void);
uint8_t get_lid(void);
void led_blink(void);
void bat_charge_en(void);
// void bat_charge_dis(void);
uint8_t get_charging(void);
void boost_en(void);
void boost_dis(void);
void ldo_en(void);
void ldo_dis(void);
void bud_uart_left_en(void);
void bud_uart_left_dis(void);
void bud_uart_right_en(void);
void bud_uart_right_dis(void);
void bud_prechg_left_en(void);
void bud_prechg_left_dis(void);
void bud_prechg_right_en(void);
void bud_prechg_right_dis(void);
void bud_boost_left_en(void);
void bud_boost_left_dis(void);   
void bud_boost_right_en(void);
void bud_boost_right_dis(void);
void COM_GPIO_Configuration(void);
void COM_GPIO_ENABLE(uint8_t is_on);


uint8_t get_con_0v(void);
uint8_t get_charger_gp0();

#ifdef __cplusplus
}
#endif

#endif /* __H__ */

