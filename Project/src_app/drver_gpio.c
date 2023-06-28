
#include "drver_gpio.h"
#include "app_includes.h"


void gpio_init(void)
{
    GPIO_InitType GPIO_InitStructure;
    
    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOA, ENABLE);
    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOB, ENABLE);
    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOC, ENABLE);
    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOD, ENABLE);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = ACC1_ID0_PIN;
    GPIO_InitStructure.GPIO_Current = GPIO_DC_12mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_Pull_Up;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(ACC1_ID0_PORT, &GPIO_InitStructure);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = ACC2_ID1_PIN;
    GPIO_InitStructure.GPIO_Current = GPIO_DC_12mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_Pull_Up;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(ACC2_ID1_PORT, &GPIO_InitStructure);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BOOST_EN_PIN;//5V Boost 使能
    GPIO_InitStructure.GPIO_Current = GPIO_DC_12mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(BOOST_EN_PORT, &GPIO_InitStructure);
    gpio_on(BOOST_EN_PORT,BOOST_EN_PIN);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = DEAD_CASE_L_PIN;//使能 3.3V CRICKET LDO  
    GPIO_InitStructure.GPIO_Current = GPIO_DC_12mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(DEAD_CASE_L_PORT, &GPIO_InitStructure);
    gpio_on(DEAD_CASE_L_PORT,DEAD_CASE_L_PIN);
    
    //BUD LEFT
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BUD_EN_LEFT_PIN;//UART_EN 控制CRICKET 的UART使能
    GPIO_InitStructure.GPIO_Current = GPIO_DC_12mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(BUD_EN_LEFT_PORT, &GPIO_InitStructure);
    gpio_on(BUD_EN_LEFT_PORT,BUD_EN_LEFT_PIN);
    
    GPIO_InitStructure.Pin        = BUD_PRECHG_LEFT_PIN;//PULLUP_EN
    GPIO_InitStructure.GPIO_Current = GPIO_DC_12mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(BUD_PRECHG_LEFT_PORT, &GPIO_InitStructure);
    gpio_on(BUD_PRECHG_LEFT_PORT,BUD_PRECHG_LEFT_PIN);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BUD_DET_RET_LEFT_PIN;//耳机识别
    GPIO_InitStructure.GPIO_Current = GPIO_DC_12mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(BUD_DET_RET_LEFT_PORT, &GPIO_InitStructure);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BOOST_EN_LEFT_PIN;//耳机5V输出使能
    GPIO_InitStructure.GPIO_Current = GPIO_DC_12mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_Pull_Up;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(BOOST_EN_LEFT_PORT, &GPIO_InitStructure);
    gpio_on(BOOST_EN_LEFT_PORT,BOOST_EN_LEFT_PIN);

    //BUD RIGHT
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BUD_EN_RIGHT_PIN;//UART_EN 控制CRICKET 的UART使能
    GPIO_InitStructure.GPIO_Current = GPIO_DC_12mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(BUD_EN_RIGHT_PORT, &GPIO_InitStructure);
    gpio_on(BUD_EN_RIGHT_PORT,BUD_EN_RIGHT_PIN);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BUD_PRECHG_RIGHT_PIN;//PULLUP_EN
    GPIO_InitStructure.GPIO_Current = GPIO_DC_12mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(BUD_PRECHG_RIGHT_PORT, &GPIO_InitStructure);
    gpio_on(BUD_PRECHG_RIGHT_PORT,BUD_PRECHG_RIGHT_PIN);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BUD_DET_RET_RIGHT_PIN;//耳机识别
    GPIO_InitStructure.GPIO_Current = GPIO_DC_12mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(BUD_DET_RET_RIGHT_PORT, &GPIO_InitStructure);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BOOST_EN_RIGHT_PIN;//耳机5V输出使能
    GPIO_InitStructure.GPIO_Current = GPIO_DC_12mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_Pull_Up;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(BOOST_EN_RIGHT_PORT, &GPIO_InitStructure);
    gpio_off(BOOST_EN_RIGHT_PORT,BOOST_EN_RIGHT_PIN);
    
    //LED
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = LED_RED_PIN;
    GPIO_InitStructure.GPIO_Current = GPIO_DC_12mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(LED_RED_PORT, &GPIO_InitStructure);
    gpio_on(LED_RED_PORT,LED_RED_PIN);
    
    GPIO_InitStructure.Pin        = LED_BLUE_PIN;
    GPIO_InitStructure.GPIO_Current = GPIO_DC_12mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(LED_BLUE_PORT, &GPIO_InitStructure);
    gpio_on(LED_BLUE_PORT,LED_BLUE_PIN);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = LED_GREEN_PIN;
    GPIO_InitStructure.GPIO_Current = GPIO_DC_12mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(LED_GREEN_PORT, &GPIO_InitStructure);
    gpio_on(LED_GREEN_PORT,LED_GREEN_PIN);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = LID_DETECT_PIN;//霍尔开关
    GPIO_InitStructure.GPIO_Current = GPIO_DC_12mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(LID_DETECT_PORT, &GPIO_InitStructure);
    gpio_off(LID_DETECT_PORT,LID_DETECT_PIN);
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
//        while(1)
//        {
//            ACC1_ID0_PORT->POD ^= ACC1_ID0_PIN;// 6条指令，200ns+175ns周期 2.667MHz
//        }
//        gpio_toggle(ACC1_ID0_PORT,ACC1_ID0_PIN);
//        if(GPIO_ReadInputDataBit(BUD_DET_RET_LEFT_PORT,BUD_DET_RET_LEFT_PIN))
//        {
//            //gpio_on(ACC1_ID0_PORT,ACC1_ID0_PIN);//B5 LED3 GREEN
//            GPIO_WriteBit(ACC1_ID0_PORT,ACC1_ID0_PIN,1);
//        }
//        else
//        {
//            //gpio_off(ACC1_ID0_PORT,ACC1_ID0_PIN);
//            GPIO_WriteBit(ACC1_ID0_PORT,ACC1_ID0_PIN,0);
//        }
        lightning_en_cmd(ACC1_ID0_PORT,ACC1_ID0_PIN);
        lightning_en_cmd(ACC2_ID1_PORT,ACC2_ID1_PIN);
        delay_ms(10);
    }
}
