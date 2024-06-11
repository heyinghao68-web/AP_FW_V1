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

#define KEY_INPUT_EXTI_LINE   EXTI_LINE14
#define KEY_INPUT_PORT_SOURCE GPIOC_PORT_SOURCE
#define KEY_INPUT_PIN_SOURCE  GPIO_PIN_SOURCE14
#define KEY_INPUT_IRQn        EXTI15_10_IRQn

#define LID_DETECT_EXTI_LINE   EXTI_LINE15
#define LID_DETECT_PORT_SOURCE GPIOA_PORT_SOURCE
#define LID_DETECT_PIN_SOURCE  GPIO_PIN_SOURCE15
#define LID_DETECT_IRQn        EXTI15_10_IRQn

void KeyInputExtiInit(GPIO_Module* GPIOx, uint16_t Pin);
void IntInit(void);
void int_test(void);
#ifdef __cplusplus
}
#endif

#endif /* __H__ */

