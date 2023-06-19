#ifndef __DRVER_GPIO_H__
#define __DRVER_GPIO_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "n32l40x.h"

//GPIOA
#define AD_ISET_DIV_PORT        GPIOA//
#define AD_ISET_DIV_PIN         0
#define AD_BATTERY_DIV_PORT     GPIOA//
#define AD_BATTERY_DIV_PIN      1
#define AD_BOOST_DIV_PORT       GPIOA
#define AD_BOOST_DIV_PIN        2
#define UART_BUD2MCU_RIGHT_PORT GPIOA
#define UART_BUD2MCU_RIGHT_PIN  3
#define TRI_UART1_TX_PORT       GPIOA
#define TRI_UART1_TX_PIN        4
#define TRI_UART1_RX_PORT       GPIOA
#define TRI_UART1_RX_PIN        5
#define BUD_PRECHG_RIGHT_PORT   GPIOA
#define BUD_PRECHG_RIGHT_PIN    6
#define BUD_PRECHG_LEFT_PORT    GPIOA
#define BUD_PRECHG_LEFT_PIN     7
#define SW_BUTTON_FILT_PORT     GPIOA
#define SW_BUTTON_FILT_PIN      8
#define BOOST_EN_LEFT_PORT      GPIOA
#define BOOST_EN_LEFT_PIN       9
#define BOOST_EN_RIGHT_PORT     GPIOA
#define BOOST_EN_RIGHT_PIN      10
#define USB_MCU_N_PORT          GPIOA
#define USB_MCU_N_PIN           11
#define USB_MCU_P_PORT          GPIOA
#define USB_MCU_P_PIN           12
#define SWD_DATA_MCU_PORT       GPIOA
#define SWD_DATA_MCU_PIN        13
#define SWD_CLOCK_MCU_PORT      GPIOA
#define SWD_CLOCK_MCU_PIN       14
#define DEAD_CASE_L_PORT        GPIOA
#define DEAD_CASE_L_PIN         15

//GPIOB
#define BUD_DET_RET_LEFT_PORT   GPIOB
#define BUD_DET_RET_LEFT_PIN    0
#define BUD_DET_RET_RIGHT_PORT  GPIOB
#define BUD_DET_RET_RIGHT_PIN   1
#define BUD_EN_LEFT_PORT        GPIOB
#define BUD_EN_LEFT_PIN         2
#define LID_DETECT_PORT         GPIOB
#define LID_DETECT_PIN          3
#define ACC2_ID1_PORT           GPIOB
#define ACC2_ID1_PIN            4
#define ACC1_ID0_PORT           GPIOB
#define ACC1_ID0_PIN            5
#define CON_DET_MCU_PORT        GPIOB
#define CON_DET_MCU_PIN         6
#define UART_MCU2BUD_RIGHT_PORT GPIOB
#define UART_MCU2BUD_RIGHT_PIN  7
#define LED_RED_PORT            GPIOB
#define LED_RED_PIN             8
#define CHG_RANGE3_PORT         GPIOB
#define CHG_RANGE3_PIN          9
#define UART_MCU2BUD_LEFT_PORT  GPIOB
#define UART_MCU2BUD_LEFT_PIN   10
#define UART_BUD2MCU_LEFT_PORT  GPIOB
#define UART_BUD2MCU_LEFT_PIN   11
#define CHG_CHARGING_L_PORT     GPIOB
#define CHG_CHARGING_L_PIN      12
#define I2C_AUTH_SCL_PORT       GPIOB
#define I2C_AUTH_SCL_PIN        13
#define I2C_AUTH_SDA_PORT       GPIOB
#define I2C_AUTH_SDA_PIN        14
#define BOOST_EN_PORT           GPIOB
#define BOOST_EN_PIN            15

//GPIOC
#define BUD_EN_RIGHT_PORT       GPIOC
#define BUD_EN_RIGHT_PIN        13
#define CHG_PG_L_PORT           GPIOC
#define CHG_PG_L_PIN            14
#define LED_BLUE_PORT           GPIOC
#define LED_BLUE_PIN            15

//GPIOD
#define BOOT0_PORT              GPIOD
#define BOOT0_PIN               0
#define I2C_AUTH_PWR_PORT       GPIOD
#define I2C_AUTH_PWR_PIN        14
#define LED_GREEN_PORT          GPIOD
#define LED_GREEN_PIN           15


void gpio_init(void);
void LedOn(GPIO_Module* GPIOx, uint16_t Pin);

#ifdef __cplusplus
}
#endif

#endif /* __H__ */

