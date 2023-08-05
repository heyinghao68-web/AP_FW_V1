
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
    GPIO_InitStructure.Pin        = TRI_UART1_TX_PIN;//串口TRI
    GPIO_InitPeripheral(TRI_UART1_TX_PORT, &GPIO_InitStructure);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = TRI_UART1_RX_PIN;//串口TRI
    GPIO_InitPeripheral(TRI_UART1_RX_PORT, &GPIO_InitStructure);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = UART_MCU2BUD_LEFT_PIN;//串口 LEFT
    GPIO_InitPeripheral(UART_MCU2BUD_LEFT_PORT, &GPIO_InitStructure);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = UART_BUD2MCU_LEFT_PIN;//串口LEFT
    GPIO_InitPeripheral(UART_BUD2MCU_LEFT_PORT, &GPIO_InitStructure);
    
    GPIO_InitStruct(&GPIO_InitStructure);    
    GPIO_InitStructure.Pin        = UART_MCU2BUD_RIGHT_PIN;//串口 RIGHT
    GPIO_InitPeripheral(UART_MCU2BUD_RIGHT_PORT, &GPIO_InitStructure);
    
    GPIO_InitStruct(&GPIO_InitStructure);    
    GPIO_InitStructure.Pin        = UART_BUD2MCU_RIGHT_PIN;//串口RIGHT
    GPIO_InitPeripheral(UART_BUD2MCU_RIGHT_PORT, &GPIO_InitStructure);

    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = CHG_DISABLE_PIN;
    GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(CHG_DISABLE_PORT, &GPIO_InitStructure);
    gpio_off(CHG_DISABLE_PORT,CHG_DISABLE_PIN);

    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = ACC1_ID0_PIN;
    GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_OD;
    GPIO_InitPeripheral(ACC1_ID0_PORT, &GPIO_InitStructure);
    gpio_on(ACC1_ID0_PORT,ACC1_ID0_PIN);

    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = ACC2_ID1_PIN;
    GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_OD;
    GPIO_InitPeripheral(ACC2_ID1_PORT, &GPIO_InitStructure);
    gpio_on(ACC2_ID1_PORT,ACC2_ID1_PIN);

    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BOOST_EN_PIN;//5V Boost 使能
    GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_Pull_Up;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(BOOST_EN_PORT, &GPIO_InitStructure);
    gpio_off(BOOST_EN_PORT,BOOST_EN_PIN);

    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = DEAD_CASE_L_PIN;//使能 3.3V CRICKET LDO  
    GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(DEAD_CASE_L_PORT, &GPIO_InitStructure);
    gpio_off(DEAD_CASE_L_PORT,DEAD_CASE_L_PIN);
    
    //BUD LEFT
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BUD_EN_LEFT_PIN;//UART_EN 控制CRICKET 的UART使能
    GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_Pull_Up;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(BUD_EN_LEFT_PORT, &GPIO_InitStructure);
    gpio_off(BUD_EN_LEFT_PORT,BUD_EN_LEFT_PIN);
    
    GPIO_InitStructure.Pin        = BUD_PRECHG_LEFT_PIN;//PULLUP_EN
    GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(BUD_PRECHG_LEFT_PORT, &GPIO_InitStructure);
    gpio_off(BUD_PRECHG_LEFT_PORT,BUD_PRECHG_LEFT_PIN);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BUD_DET_RET_LEFT_PIN;//耳机识别
    GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(BUD_DET_RET_LEFT_PORT, &GPIO_InitStructure);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BOOST_EN_LEFT_PIN;//耳机5V输出使能
    GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_Pull_Up;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(BOOST_EN_LEFT_PORT, &GPIO_InitStructure);
    gpio_off(BOOST_EN_LEFT_PORT,BOOST_EN_LEFT_PIN);

    //BUD RIGHT
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BUD_EN_RIGHT_PIN;//UART_EN 控制CRICKET 的UART使能
    GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(BUD_EN_RIGHT_PORT, &GPIO_InitStructure);
    gpio_off(BUD_EN_RIGHT_PORT,BUD_EN_RIGHT_PIN);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BUD_PRECHG_RIGHT_PIN;//PULLUP_EN
    GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(BUD_PRECHG_RIGHT_PORT, &GPIO_InitStructure);
    gpio_off(BUD_PRECHG_RIGHT_PORT,BUD_PRECHG_RIGHT_PIN);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BUD_DET_RET_RIGHT_PIN;//耳机识别
    GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(BUD_DET_RET_RIGHT_PORT, &GPIO_InitStructure);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BOOST_EN_RIGHT_PIN;//耳机5V输出使能
    GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_Pull_Up;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(BOOST_EN_RIGHT_PORT, &GPIO_InitStructure);
    gpio_off(BOOST_EN_RIGHT_PORT,BOOST_EN_RIGHT_PIN);
    
    //LED
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = LED_RED_PIN;
    GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(LED_RED_PORT, &GPIO_InitStructure);
    gpio_off(LED_RED_PORT,LED_RED_PIN);
    
    GPIO_InitStructure.Pin        = LED_BLUE_PIN;
    GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(LED_BLUE_PORT, &GPIO_InitStructure);
    gpio_off(LED_BLUE_PORT,LED_BLUE_PIN);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = LED_GREEN_PIN;
    GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(LED_GREEN_PORT, &GPIO_InitStructure);
    gpio_off(LED_GREEN_PORT,LED_GREEN_PIN);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = LID_DETECT_PIN;//霍尔开关
    GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(LID_DETECT_PORT, &GPIO_InitStructure);
        
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = UART_BUD2MCU_RIGHT_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(UART_BUD2MCU_RIGHT_PORT, &GPIO_InitStructure);
            
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = TRI_UART1_TX_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(TRI_UART1_TX_PORT, &GPIO_InitStructure);
           
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = TRI_UART1_RX_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(TRI_UART1_RX_PORT, &GPIO_InitStructure);
           
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BUTTON_PIN;
    GPIO_InitStructure.GPIO_Pull  = GPIO_Pull_Up;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(BUTTON_PORT, &GPIO_InitStructure);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = CON_DET_MCU_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(CON_DET_MCU_PORT, &GPIO_InitStructure);
  
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = UART_MCU2BUD_LEFT_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(UART_MCU2BUD_LEFT_PORT, &GPIO_InitStructure);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = UART_BUD2MCU_LEFT_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(UART_BUD2MCU_LEFT_PORT, &GPIO_InitStructure);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = CHG_CHARGING_L_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(CHG_CHARGING_L_PORT, &GPIO_InitStructure);
  
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = I2C_AUTH_SCL_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(I2C_AUTH_SCL_PORT, &GPIO_InitStructure);
  
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = I2C_AUTH_SDA_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(I2C_AUTH_SDA_PORT, &GPIO_InitStructure);
 
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = CHG_PG_L_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(CHG_PG_L_PORT, &GPIO_InitStructure);

    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BOOT0_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(BOOT0_PORT, &GPIO_InitStructure);

    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = I2C_AUTH_PWR_PIN;
    GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(I2C_AUTH_PWR_PORT, &GPIO_InitStructure);
    gpio_off(I2C_AUTH_PWR_PORT,I2C_AUTH_PWR_PIN);
    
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
        PWR_EnterSTOP2Mode(PWR_STOPENTRY_WFI,PWR_CTRL3_RAM1RET|PWR_CTRL3_RAM2RET);
        lightning_en_cmd(ACC1_ID0_PORT,ACC1_ID0_PIN);
        lightning_en_cmd(ACC2_ID1_PORT,ACC2_ID1_PIN);
        delay_ms(10);
    }
}
