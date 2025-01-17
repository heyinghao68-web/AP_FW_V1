#ifndef __DRIVER_INTERRUPT_H__
#define __DRIVER_INTERRUPT_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "app_includes.h"


// #define KEY_INPUT_EXTI_LINE   EXTI_LINE8
// #define KEY_INPUT_PORT_SOURCE GPIOA_PORT_SOURCE
// #define KEY_INPUT_PIN_SOURCE  GPIO_PIN_SOURCE8
// #define KEY_INPUT_IRQn        EXTI9_5_IRQn

// #define KEY_INPUT_EXTI_LINE   EXTI_LINE14
// #define KEY_INPUT_PORT_SOURCE GPIOC_PORT_SOURCE
// #define KEY_INPUT_PIN_SOURCE  GPIO_PIN_SOURCE14
// #define KEY_INPUT_IRQn        EXTI15_10_IRQn

// #define LID_DETECT_EXTI_LINE   EXTI_LINE15
// #define LID_DETECT_PORT_SOURCE GPIOA_PORT_SOURCE
// #define LID_DETECT_PIN_SOURCE  GPIO_PIN_SOURCE15
// #define LID_DETECT_IRQn        EXTI15_10_IRQn


#define KEY_INPUT_EXTI_LINE   EXTI_LINE14
#define KEY_INPUT_PORT_SOURCE GPIOC_PORT_SOURCE
#define KEY_INPUT_PIN_SOURCE  GPIO_PIN_SOURCE14
#define KEY_INPUT_IRQn        EXTI15_10_IRQn

#define LID_DETECT_EXTI_LINE   EXTI_LINE15
#define LID_DETECT_PORT_SOURCE GPIOA_PORT_SOURCE
#define LID_DETECT_PIN_SOURCE  GPIO_PIN_SOURCE15
#define LID_DETECT_IRQn        EXTI15_10_IRQn

#define CHG_PG_EXTI_LINE        EXTI_LINE5
#define CHG_PG_PROT_SOURCE      GPIOA_PORT_SOURCE
#define CHG_PG_PIN_SOURCE       GPIO_PIN_SOURCE5
#define CHG_PG_IRQn             EXTI9_5_IRQn

#define BUDL_DET_EXTI_LINE      EXTI_LINE0
#define BUDL_DET_PORT_SOURCE    GPIOB_PORT_SOURCE
#define BUDL_DET_PIN_SOURCE     GPIO_PIN_SOURCE0
#define BUDL_DET_IRQn           EXTI0_IRQn

#define BUDR_DET_EXTI_LINE      EXTI_LINE1
#define BUDR_DET_PORT_SOURCE    GPIOB_PORT_SOURCE
#define BUDR_DET_PIN_SOURCE     GPIO_PIN_SOURCE1
#define BUDR_DET_IRQn           EXTI1_IRQn


#define CON_DET_MCU_EXTI_LINE      EXTI_LINE3
#define CON_DET_MCU_PORT_SOURCE    GPIOB_PORT_SOURCE
#define CON_DET_MCU_PIN_SOURCE     GPIO_PIN_SOURCE3
#define CON_DET_MCU_IRQn           EXTI3_IRQn


#define GP0_EXTI_LINE      EXTI_LINE9
#define GP0_PORT_SOURCE    GPIOB_PORT_SOURCE
#define GP0_PIN_SOURCE     GPIO_PIN_SOURCE9
#define GP0_IRQn           EXTI9_5_IRQn

#if USE_GF_P1
#define GP1_EXTI_LINE      EXTI_LINE11
#define GP1_PORT_SOURCE    GPIOB_PORT_SOURCE
#define GP1_PIN_SOURCE     GPIO_PIN_SOURCE11
#define GP1_IRQn           EXTI15_10_IRQn
#endif

#if USE_ACC_INPUT
#define ACC1_EXTI_LINE   EXTI_LINE15 //same LID_DETECT_EXTI_LINE 
#define ACC2_EXTI_LINE   EXTI_LINE13
#endif



void KeyInputExtiInit(GPIO_Module* GPIOx, uint16_t Pin);
void IntInit(void);
void int_test(void);

void RTC_init_1(uint32_t _time);
void reset_reason(void);


// void budl_detect_exti_Enable(FunctionalState cmd);
// void budr_detect_exti_Enable(FunctionalState cmd);
// void bud_detect_exti_Enable(uint8_t bud_id, FunctionalState cmd);
void buds_detect_timer_enable(void);
void buds_detect_timer_diable(void);
uint8_t is_lid_event(void);

#ifdef __cplusplus
}
#endif

#endif /* __H__ */

