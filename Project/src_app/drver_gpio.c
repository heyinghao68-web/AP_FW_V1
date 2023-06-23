
#include "drver_gpio.h"
#include "app_includes.h"


void gpio_init(void)
{
    GPIO_InitType GPIO_InitStructure;
    
    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOB, ENABLE);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = ACC1_ID0_PIN;
    GPIO_InitStructure.GPIO_Current = GPIO_DC_12mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(ACC1_ID0_PORT, &GPIO_InitStructure);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BOOST_EN_PIN;
    GPIO_InitStructure.GPIO_Current = GPIO_DC_12mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(BOOST_EN_PORT, &GPIO_InitStructure);
    gpio_on(BOOST_EN_PORT,BOOST_EN_PIN);
}
void gpio_on(GPIO_Module* GPIOx, uint16_t Pin)
{
    GPIOx->PBSC = Pin;
}

void gpio_off(GPIO_Module* GPIOx, uint16_t Pin)
{
    GPIOx->PBC = Pin;
}

void gpio_toggle(GPIO_Module* GPIOx, uint16_t Pin)
{
    GPIOx->POD ^= Pin;
}

void gpio_test(void)
{
    while(1)
    {
        gpio_toggle(ACC1_ID0_PORT,ACC1_ID0_PIN);
        delay_10us(100000);
    }
}
