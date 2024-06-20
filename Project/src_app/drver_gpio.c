
#include "drver_gpio.h"
#include "app_includes.h"


void gpio_init(void)
{
    GPIO_InitType GPIO_InitStructure;
    
    RCC_ConfigLse(RCC_LSE_DISABLE,0x28);//disable LSI, PC14 PC15 as GPIO
    RCC_ConfigHse(RCC_HSE_DISABLE);//disable LSI, PD14 PD15 as GPIO
    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOA, ENABLE);
    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOB, ENABLE);
    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOC, ENABLE);
    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOD, ENABLE);

    bat_charge_dis();
    boost_dis();
    ldo_dis();
    bud_uart_left_dis();
    bud_uart_right_dis();
    bud_prechg_left_dis();
    bud_prechg_right_dis();
    bud_boost_left_dis();
    bud_boost_right_dis();
    //串口IO
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = TRI_UART1_TX_PIN;//串口TRI
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    GPIO_InitPeripheral(TRI_UART1_TX_PORT, &GPIO_InitStructure);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = TRI_UART1_RX_PIN;//串口TRI
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    GPIO_InitPeripheral(TRI_UART1_RX_PORT, &GPIO_InitStructure);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = UART_MCU2BUD_LEFT_PIN;//串口 LEFT
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    GPIO_InitPeripheral(UART_MCU2BUD_LEFT_PORT, &GPIO_InitStructure);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = UART_BUD2MCU_LEFT_PIN;//串口LEFT
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    GPIO_InitPeripheral(UART_BUD2MCU_LEFT_PORT, &GPIO_InitStructure);
    
    GPIO_InitStruct(&GPIO_InitStructure);    
    GPIO_InitStructure.Pin        = UART_MCU2BUD_RIGHT_PIN;//串口 RIGHT
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    GPIO_InitPeripheral(UART_MCU2BUD_RIGHT_PORT, &GPIO_InitStructure);
    
    GPIO_InitStruct(&GPIO_InitStructure);    
    GPIO_InitStructure.Pin        = UART_BUD2MCU_RIGHT_PIN;//串口RIGHT
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    GPIO_InitPeripheral(UART_BUD2MCU_RIGHT_PORT, &GPIO_InitStructure);

    //电池要等MCU初始化，打开MOS再开启
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = CHG_DISABLE_PIN;
    GPIO_InitStructure.GPIO_Pull    = GPIO_Mode_Analog;
    GPIO_InitPeripheral(CHG_DISABLE_PORT, &GPIO_InitStructure);

    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = ACC1_ID0_PIN;
    GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_OD;
    GPIO_InitPeripheral(ACC1_ID0_PORT, &GPIO_InitStructure);

    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = ACC2_ID1_PIN;
    GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_OD;
    GPIO_InitPeripheral(ACC2_ID1_PORT, &GPIO_InitStructure);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BUD_DET_RET_LEFT_PIN;//耳机识别
    GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(BUD_DET_RET_LEFT_PORT, &GPIO_InitStructure);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BUD_DET_RET_RIGHT_PIN;//耳机识别
    GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(BUD_DET_RET_RIGHT_PORT, &GPIO_InitStructure);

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
    GPIO_InitStructure.Pin        = BUTTON_PIN;
    GPIO_InitStructure.GPIO_Pull  = GPIO_Pull_Up;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(BUTTON_PORT, &GPIO_InitStructure);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = CON_DET_MCU_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(CON_DET_MCU_PORT, &GPIO_InitStructure);

    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = CHG_CHARGING_L_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(CHG_CHARGING_L_PORT, &GPIO_InitStructure);
  
    // GPIO_InitStruct(&GPIO_InitStructure);
    // GPIO_InitStructure.Pin        = I2C_AUTH_SCL_PIN;
    // GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    // GPIO_InitPeripheral(I2C_AUTH_SCL_PORT, &GPIO_InitStructure);
  
    // GPIO_InitStruct(&GPIO_InitStructure);
    // GPIO_InitStructure.Pin        = I2C_AUTH_SDA_PIN;
    // GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    // GPIO_InitPeripheral(I2C_AUTH_SDA_PORT, &GPIO_InitStructure);

    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = CHG_PG_L_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(CHG_PG_L_PORT, &GPIO_InitStructure);

    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BOOT0_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    GPIO_InitPeripheral(BOOT0_PORT, &GPIO_InitStructure);

    //不用了
    // GPIO_InitStruct(&GPIO_InitStructure);
    // GPIO_InitStructure.Pin        = I2C_AUTH_PWR_PIN;
    // GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    // GPIO_InitPeripheral(I2C_AUTH_PWR_PORT, &GPIO_InitStructure);
    
    // led_blink();
}

void gpio_all_pin_analog(void)
{
    GPIO_InitType GPIO_InitStructure;
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    GPIO_InitPeripheral(GPIOA, &GPIO_InitStructure);
    GPIO_InitPeripheral(GPIOB, &GPIO_InitStructure);
    GPIO_InitPeripheral(GPIOC, &GPIO_InitStructure);
    GPIO_InitPeripheral(GPIOD, &GPIO_InitStructure);
    GPIO_InitPeripheral(GPIOA, &GPIO_InitStructure);
    GPIO_InitPeripheral(GPIOB, &GPIO_InitStructure);
    GPIO_InitPeripheral(GPIOC, &GPIO_InitStructure);
    GPIO_InitPeripheral(GPIOD, &GPIO_InitStructure);
}

void gpio_sleep(void)
{
    GPIO_InitType GPIO_InitStructure;//SWD要设置好
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Analog;
    GPIO_InitStructure.Pin &= ~LID_DETECT_PIN;  // 排除 LID
    GPIO_InitStructure.Pin &= ~DEAD_CASE_L_PIN; // 排除 LDO
    GPIO_InitStructure.Pin &= ~CHG_PG_L_PIN;    // 排除 CHG_PG_L
    GPIO_InitStructure.Pin &= ~CON_DET_MCU_PIN;    // 排除 CHG_PG_L

#if DEBUG_IN_SLEEP
    GPIO_InitStructure.Pin &= ~SWD_DATA_MCU_PIN; //排除 LDO
    GPIO_InitStructure.Pin &= ~SWD_CLOCK_MCU_PIN; //排除 
#endif

    GPIO_InitPeripheral(GPIOA, &GPIO_InitStructure);
    GPIO_InitPeripheral(GPIOB, &GPIO_InitStructure);
    GPIO_InitStructure.Pin &= ~BUTTON_PIN; //排除 KEY
    GPIO_InitPeripheral(GPIOC, &GPIO_InitStructure);
    GPIO_InitPeripheral(GPIOD, &GPIO_InitStructure);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = TRI_UART1_TX_PIN;//串口TRI
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    GPIO_InitPeripheral(TRI_UART1_TX_PORT, &GPIO_InitStructure);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = TRI_UART1_RX_PIN;//串口TRI
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    GPIO_InitPeripheral(TRI_UART1_RX_PORT, &GPIO_InitStructure);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = UART_MCU2BUD_RIGHT_PIN;//串口
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    GPIO_InitPeripheral(UART_BUD2MCU_RIGHT_PORT, &GPIO_InitStructure);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = UART_BUD2MCU_RIGHT_PIN;//串口
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    GPIO_InitPeripheral(UART_BUD2MCU_RIGHT_PORT, &GPIO_InitStructure);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = UART_MCU2BUD_LEFT_PIN;//串口
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    GPIO_InitPeripheral(UART_BUD2MCU_LEFT_PORT, &GPIO_InitStructure);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = UART_BUD2MCU_LEFT_PIN;//串口
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    GPIO_InitPeripheral(UART_BUD2MCU_LEFT_PORT, &GPIO_InitStructure);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = ACC1_ID0_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    GPIO_InitPeripheral(ACC1_ID0_PORT, &GPIO_InitStructure);

    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = ACC2_ID1_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    GPIO_InitPeripheral(ACC2_ID1_PORT, &GPIO_InitStructure);
    
#if DEBUG_IN_SLEEP

#else
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = SWD_DATA_MCU_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    GPIO_InitPeripheral(SWD_DATA_MCU_PORT, &GPIO_InitStructure);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = SWD_CLOCK_MCU_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    GPIO_InitPeripheral(SWD_CLOCK_MCU_PORT, &GPIO_InitStructure);
#endif
}


#if USE_NEW_BORAD
void COM_GPIO_Configuration(void)
{
    GPIO_InitType GPIO_InitStructure;

    /* Enable COMPE clocks */
    RCC_EnableAPB1PeriphClk(RCC_APB1_PERIPH_COMP | RCC_APB1_PERIPH_COMP_FILT, ENABLE);


    GPIO_InitStruct(&GPIO_InitStructure);
    // INP
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    GPIO_InitStructure.GPIO_Current = GPIO_DC_4mA;
    GPIO_InitStructure.Pin        = GPIO_PIN_0;     //COMP+:PA0
    GPIO_InitPeripheral(GPIOA, &GPIO_InitStructure);
    // INM
    GPIO_InitStructure.Pin = GPIO_PIN_3;            //COMP-:PA2
    GPIO_InitPeripheral(GPIOA, &GPIO_InitStructure);


    //comp1 out PB8
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.Pin       = GPIO_PIN_8;
    GPIO_InitStructure.GPIO_Alternate = GPIO_AF7_COMP1;
    GPIO_InitPeripheral(GPIOB, &GPIO_InitStructure);

    COMP_InitType COMP_Initial;
    /*Set dac2,dac1. because dac1/PA4 is share pin line,so only PB0 puls 0/1, can find out puls*/
    COMP_SetRefScl(16, true, 32, true);
    /*Initial comp*/
    COMP_StructInit(&COMP_Initial);
    COMP_Initial.InpSel     = COMP1_CTRL_INPSEL_PA2;
    COMP_Initial.InmSel     = COMP1_CTRL_INMSEL_PA0;
    COMP_Initial.SampWindow = 18;           //(0~31)
    COMP_Initial.Thresh     = 12;           //Thresh should be greater than half of SampWindow and should be less than SampWindow at the same time.
    COMP_Initial.PolRev     = COMP_POL_MASK;///反转输出极性
    COMP_Init(COMP1, &COMP_Initial);
    COMP_Enable(COMP1, ENABLE);
}


#endif


//开启探测中断
void budl_detect_exti_Enable(FunctionalState cmd)
{
    EXTI_InitType EXTI_InitStructure;

    EXTI_InitStructure.EXTI_Line    = BUDL_DET_EXTI_LINE;
    EXTI_InitStructure.EXTI_Mode    = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
    EXTI_InitStructure.EXTI_LineCmd = cmd;
    EXTI_InitPeripheral(&EXTI_InitStructure);
}

void budr_detect_exti_Enable(FunctionalState cmd)
{
    EXTI_InitType EXTI_InitStructure;

    EXTI_InitStructure.EXTI_Line    = BUDR_DET_EXTI_LINE;
    EXTI_InitStructure.EXTI_Mode    = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
    EXTI_InitStructure.EXTI_LineCmd = cmd;
    EXTI_InitPeripheral(&EXTI_InitStructure);
}

void bud_detect_exti_Enable(uint8_t bud_id, FunctionalState cmd)
{
    if (bud_id == BUD_ID_LFET)
        budl_detect_exti_Enable(cmd);
    else
        budr_detect_exti_Enable(cmd);
}

void EXTI0_IRQHandler(void)
{
	if (EXTI_GetITStatus(EXTI_LINE0) != RESET)
    {
		EXTI_ClrITPendBit(EXTI_LINE0);

        event.intr.det[BUD_ID_LFET] = DET_INT_EVENT_EXIST;
        budl_detect_exti_Enable(DISABLE);
		//printf("EXTI_LINE0\r\n");
    }
}



void EXTI1_IRQHandler(void)
{
    if (RESET != EXTI_GetITStatus(BUDR_DET_EXTI_LINE))
    {
        EXTI_ClrITPendBit(BUDR_DET_EXTI_LINE);
        event.intr.det[BUD_ID_RIGHT] = DET_INT_EVENT_EXIST;
        budr_detect_exti_Enable(DISABLE);
        //printf("budR int.\n");
    }
}
 
// void EXTI9_5_IRQHandler(void)
// {
// 	if (EXTI_GetITStatus(EXTI_LINE7) != RESET)
//     {
// 		EXTI_ClrITPendBit(EXTI_LINE7);
// 		//printf("EXTI_LINE7\r\n");
//     }
//     else if (EXTI_GetITStatus(EXTI_LINE8) != RESET)
//     {
// 		EXTI_ClrITPendBit(EXTI_LINE8);
// 		//printf("EXTI_LINE8\r\n");
//     }
// }
 
// void EXTI15_10_IRQHandler(void)
// {
//     if (EXTI_GetITStatus(EXTI_LINE14) != RESET)
//     {
// 		EXTI_ClrITPendBit(EXTI_LINE14);
// 		//printf("EXTI_LINE11\r\n");
//     }
// 	else if (EXTI_GetITStatus(EXTI_LINE13) != RESET)
// 	{
// 		EXTI_ClrITPendBit(EXTI_LINE13);
// 		//printf("EXTI_LINE13\r\n");
// 	}
// }

void Exti_Pin_Config(void)//测试 -- 电平唤醒
{
    EXTI_InitType EXTI_InitStructure;
    NVIC_InitType NVIC_InitStructure;
	GPIO_InitType GPIO_InitStructure;
	GPIO_InitStruct(&GPIO_InitStructure);
	
	RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOC | RCC_APB2_PERIPH_AFIO, ENABLE);
	
	GPIO_InitStructure.Pin        = GPIO_PIN_14;
	GPIO_InitStructure.GPIO_Pull    = GPIO_Pull_Up;
	GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
	GPIO_InitPeripheral(GPIOC, &GPIO_InitStructure);
 
	GPIO_ConfigEXTILine(GPIOC_PORT_SOURCE, GPIO_PIN_SOURCE14);
 
    // EXTI_InitStructure.EXTI_Line = EXTI_LINE0 | EXTI_LINE7 | EXTI_LINE8 | EXTI_LINE11 | EXTI_LINE14;
    EXTI_InitStructure.EXTI_Line =  EXTI_LINE14;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising_Falling;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_InitPeripheral(&EXTI_InitStructure);
 
	NVIC_InitStructure.NVIC_IRQChannel                   = EXTI15_10_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x03;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 0x0D;
	NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
	EXTI_ClrStatusFlag(EXTI_LINE14);
}

void gpio_wake_up(void)
{
//    GPIO_InitType GPIO_InitStructure;
//    GPIO_InitStruct(&GPIO_InitStructure);
//    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
//    GPIO_InitPeripheral(GPIOA, &GPIO_InitStructure);
//    GPIO_InitPeripheral(GPIOB, &GPIO_InitStructure);
//    GPIO_InitPeripheral(GPIOC, &GPIO_InitStructure);
//    GPIO_InitPeripheral(GPIOD, &GPIO_InitStructure);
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

uint8_t gpio_read(GPIO_Module* GPIOx, uint16_t Pin)
{
    return GPIO_ReadInputDataBit(GPIOx,Pin);
}

uint8_t get_key(void)//1 idle ,0 down
{
    return gpio_read(BUTTON_PORT,BUTTON_PIN);
}

uint8_t get_lid(void)//1 open ,0 close
{
    // return 1;//测试
    return gpio_read(LID_DETECT_PORT,LID_DETECT_PIN);
}

uint8_t get_5V(void)//1    5V plug in, 0 out 
{
    return gpio_read(CHG_PG_L_PORT,CHG_PG_L_PIN);
}


uint8_t get_con_0v(void)//0    plug in (拉低), 1 out（ldo上拉） 
{
    return gpio_read(CON_DET_MCU_PORT,CON_DET_MCU_PIN)==0?1:0;
}

void bat_charge_en(void)
{
    GPIO_InitType GPIO_InitStructure;
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = CHG_DISABLE_PIN;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(CHG_DISABLE_PORT, &GPIO_InitStructure);
    gpio_on(CHG_DISABLE_PORT,CHG_DISABLE_PIN);
}

void bat_charge_dis(void)
{
    GPIO_InitType GPIO_InitStructure;
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = CHG_DISABLE_PIN;
    GPIO_InitStructure.GPIO_Mode    = GPIO_Mode_Analog;//外部有下拉电阻，默认下拉
    GPIO_InitPeripheral(CHG_DISABLE_PORT, &GPIO_InitStructure);
}
void ldo_en(void)
{
    GPIO_InitType GPIO_InitStructure;
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = DEAD_CASE_L_PIN;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(DEAD_CASE_L_PORT, &GPIO_InitStructure);

#if USE_NEW_BORAD
    gpio_off(DEAD_CASE_L_PORT, DEAD_CASE_L_PIN);
#else
    gpio_on(DEAD_CASE_L_PORT, DEAD_CASE_L_PIN);
#endif
}

void ldo_dis(void)
{
    GPIO_InitType GPIO_InitStructure;
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = DEAD_CASE_L_PIN;
    GPIO_InitStructure.GPIO_Mode    = GPIO_Mode_Analog;//外部有下拉电阻，默认下拉
    GPIO_InitPeripheral(DEAD_CASE_L_PORT, &GPIO_InitStructure);
}

void boost_en(void)
{
    GPIO_InitType GPIO_InitStructure;
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BOOST_EN_PIN;
    GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(BOOST_EN_PORT, &GPIO_InitStructure);
    gpio_on(BOOST_EN_PORT,BOOST_EN_PIN);
}

void boost_dis(void)
{
    GPIO_InitType GPIO_InitStructure;
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BOOST_EN_PIN;
    GPIO_InitStructure.GPIO_Mode    = GPIO_Mode_Analog;//外部有下拉电阻，默认下拉
    GPIO_InitPeripheral(BOOST_EN_PORT, &GPIO_InitStructure);
}

void bud_uart_left_en(void)
{
#if 0
    GPIO_InitType GPIO_InitStructure;
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BUD_EN_LEFT_PIN;
    GPIO_InitStructure.GPIO_Mode    = GPIO_Mode_Analog;//外部无下拉，上拉输出高
    GPIO_InitStructure.GPIO_Pull    = GPIO_Pull_Up;
    GPIO_InitPeripheral(BUD_EN_LEFT_PORT, &GPIO_InitStructure);
#else
    GPIO_InitType GPIO_InitStructure;

    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BUD_EN_LEFT_PIN;
    GPIO_InitStructure.GPIO_Pull    = GPIO_Pull_Up;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(BUD_EN_LEFT_PORT, &GPIO_InitStructure);
    gpio_on(BUD_EN_LEFT_PORT,   BUD_EN_LEFT_PIN);
#endif  
}

void bud_uart_left_dis(void)
{
    GPIO_InitType GPIO_InitStructure;
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BUD_EN_LEFT_PIN;
    GPIO_InitStructure.GPIO_Mode    = GPIO_Mode_Analog;//外部无下拉，下拉输出低
    GPIO_InitStructure.GPIO_Pull    = GPIO_Pull_Down;
    GPIO_InitPeripheral(BUD_EN_LEFT_PORT, &GPIO_InitStructure);
}

void bud_uart_right_en(void)
{    
#if 0
    GPIO_InitType GPIO_InitStructure;
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BUD_EN_RIGHT_PIN;
    GPIO_InitStructure.GPIO_Mode    = GPIO_Mode_Analog;//外部无下拉，上拉输出高
    GPIO_InitStructure.GPIO_Pull    = GPIO_Pull_Up;
    GPIO_InitPeripheral(BUD_EN_RIGHT_PORT, &GPIO_InitStructure);
#else
    GPIO_InitType GPIO_InitStructure;

    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BUD_EN_RIGHT_PIN;
    GPIO_InitStructure.GPIO_Pull    = GPIO_Pull_Up;
    GPIO_InitStructure.GPIO_Mode    = GPIO_Mode_Out_PP;//外部无下拉，上拉输出高
    GPIO_InitPeripheral(BUD_EN_RIGHT_PORT, &GPIO_InitStructure);    
    gpio_on(BUD_EN_RIGHT_PORT,  BUD_EN_RIGHT_PIN);
#endif  
}
void bud_uart_right_dis(void)
{    
    GPIO_InitType GPIO_InitStructure;
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BUD_EN_RIGHT_PIN;
    GPIO_InitStructure.GPIO_Mode    = GPIO_Mode_Analog;//外部无下拉，下拉输出低
    GPIO_InitStructure.GPIO_Pull    = GPIO_Pull_Down;
    GPIO_InitPeripheral(BUD_EN_RIGHT_PORT, &GPIO_InitStructure);
}


void bud_prechg_left_en(void)
{    
    GPIO_InitType GPIO_InitStructure;
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BUD_PRECHG_LEFT_PIN;
    GPIO_InitStructure.GPIO_Pull    = GPIO_Pull_Up;         ///GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(BUD_PRECHG_LEFT_PORT, &GPIO_InitStructure);
    gpio_on(BUD_PRECHG_LEFT_PORT,BUD_PRECHG_LEFT_PIN);
}

void bud_prechg_left_dis(void)
{    
    GPIO_InitType GPIO_InitStructure;
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BUD_PRECHG_LEFT_PIN;
    GPIO_InitStructure.GPIO_Mode    = GPIO_Mode_Analog;
    GPIO_InitStructure.GPIO_Pull    = GPIO_Pull_Down;
    GPIO_InitPeripheral(BUD_PRECHG_LEFT_PORT, &GPIO_InitStructure);
}

void bud_prechg_right_en(void)
{    
    GPIO_InitType GPIO_InitStructure;
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BUD_PRECHG_RIGHT_PIN;
    GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_Pull_Up;         ///GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(BUD_PRECHG_RIGHT_PORT, &GPIO_InitStructure);
    gpio_on(BUD_PRECHG_RIGHT_PORT,BUD_PRECHG_RIGHT_PIN);
}

void bud_prechg_right_dis(void)
{    
    GPIO_InitType GPIO_InitStructure;
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BUD_PRECHG_RIGHT_PIN;
    GPIO_InitStructure.GPIO_Mode    = GPIO_Mode_Analog;
    GPIO_InitStructure.GPIO_Pull    = GPIO_Pull_Down;
    GPIO_InitPeripheral(BUD_PRECHG_RIGHT_PORT, &GPIO_InitStructure);
}

void bud_boost_left_en(void)
{    
    GPIO_InitType GPIO_InitStructure;
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BOOST_EN_LEFT_PIN;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(BOOST_EN_LEFT_PORT, &GPIO_InitStructure);
    gpio_on(BOOST_EN_LEFT_PORT,BOOST_EN_LEFT_PIN);
}

void bud_boost_left_dis(void)
{    
    GPIO_InitType GPIO_InitStructure;
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BOOST_EN_LEFT_PIN;
    GPIO_InitStructure.GPIO_Mode    = GPIO_Mode_Analog;
    GPIO_InitStructure.GPIO_Pull    = GPIO_Pull_Down;
    GPIO_InitPeripheral(BOOST_EN_LEFT_PORT, &GPIO_InitStructure);
}

void bud_boost_right_en(void)
{    
    GPIO_InitType GPIO_InitStructure;
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BOOST_EN_RIGHT_PIN;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(BOOST_EN_RIGHT_PORT, &GPIO_InitStructure);
    gpio_on(BOOST_EN_RIGHT_PORT,BOOST_EN_RIGHT_PIN);
}

void bud_boost_right_dis(void)
{    
    GPIO_InitType GPIO_InitStructure;
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BOOST_EN_RIGHT_PIN;
    GPIO_InitStructure.GPIO_Mode    = GPIO_Mode_Analog;
    GPIO_InitStructure.GPIO_Pull    = GPIO_Pull_Down;
    GPIO_InitPeripheral(BOOST_EN_RIGHT_PORT, &GPIO_InitStructure);
}
uint8_t get_charging(void)
{
    uint8_t charg_status = charg_status_no_charging;
    if(gpio_read(CHG_PG_L_PORT,CHG_PG_L_PIN))//5V plug in
    
    {
        if(gpio_read(CHG_CHARGING_L_PORT,CHG_CHARGING_L_PIN))
        {// charge full
            charg_status = charg_status_charge_full;
        }
        else
        {//charging
            charg_status = charg_status_charging;
        }
    }
    else
    {
        charg_status = charg_status_no_charging;
    }
    return charg_status;
}



//



void led_blink(void)
{
    gpio_off(LED_RED_PORT,LED_RED_PIN);
    gpio_off(LED_GREEN_PORT,LED_GREEN_PIN);
    gpio_off(LED_BLUE_PORT,LED_BLUE_PIN);
    
    gpio_on(LED_RED_PORT,LED_RED_PIN);
    delay_ms(1000);
    gpio_off(LED_RED_PORT,LED_RED_PIN);
    
    gpio_on(LED_GREEN_PORT,LED_GREEN_PIN);
    delay_ms(1000);
    gpio_off(LED_GREEN_PORT,LED_GREEN_PIN);
    
    gpio_on(LED_BLUE_PORT,LED_BLUE_PIN);
    delay_ms(1000);
    gpio_off(LED_BLUE_PORT,LED_BLUE_PIN);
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
