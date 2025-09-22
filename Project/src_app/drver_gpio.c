
#include "drver_gpio.h"
#include "app_includes.h"


ErrorStatus HSEStartUpStatus;
ErrorStatus HSIStartUpStatus;
enum
{
    SYSCLK_PLLSRC_HSI,
    SYSCLK_PLLSRC_HSIDIV2,
    SYSCLK_PLLSRC_HSI_PLLDIV2,
    SYSCLK_PLLSRC_HSIDIV2_PLLDIV2,
    SYSCLK_PLLSRC_HSE,
    SYSCLK_PLLSRC_HSEDIV2,
    SYSCLK_PLLSRC_HSE_PLLDIV2,
    SYSCLK_PLLSRC_HSEDIV2_PLLDIV2,
};

// /**
//  * @brief  This function handles NMI exception.
//  */
// void NMI_Handler(void)
// {
//     /* This interrupt is generated when HSE clock fails */
//     printf("NMI.\n");
//     if (RCC_GetIntStatus(RCC_INT_CLKSSIF) != RESET)
//     {
//         /* At this stage: HSE, PLL are disabled (but no change on PLL config) and HSI
//             is selected as system clock source */

//         /* Enable HSE */
//         RCC_ConfigHse(RCC_HSE_ENABLE);

//         /* Enable HSE Ready interrupt */
//         RCC_ConfigInt(RCC_INT_HSERDIF, ENABLE);

// #ifndef SYSCLK_HSE
//         /* Enable PLL Ready interrupt */
//         RCC_ConfigInt(RCC_INT_PLLRDIF, ENABLE);
// #endif /* SYSCLK_HSE */

//         /* Clear Clock Security System interrupt pending bit */
//         RCC_ClrIntPendingBit(RCC_CLR_CLKSSIF);

//         /* Once HSE clock recover, the HSERDY interrupt is generated and in the RCC INTSTS
//            routine the system clock will be reconfigured to its previous state (before
//            HSE clock failure) */
//     }
// }


// #if 0
// void gpio_init(void)
// {
//     GPIO_InitType GPIO_InitStructure;
    
//     RCC_ConfigLse(RCC_LSE_DISABLE,0x28);//disable LSI, PC14 PC15 as GPIO  //外部晶振
//     RCC_ConfigHse(RCC_HSE_DISABLE);//disable LSI, PD14 PD15 as GPIO //外部晶振
//     RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOA, ENABLE);
//     RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOB, ENABLE);
//     RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOC, ENABLE);
//     RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOD, ENABLE);



//     //-----------------------------------------------------
//     //串口IO
//     GPIO_InitStruct(&GPIO_InitStructure);
//     GPIO_InitStructure.Pin        = TRI_UART1_TX_PIN;//串口TRI  debug
//     GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
//     GPIO_InitPeripheral(TRI_UART1_TX_PORT, &GPIO_InitStructure);
    
//     GPIO_InitStruct(&GPIO_InitStructure);
//     GPIO_InitStructure.Pin        = TRI_UART1_RX_PIN;//串口TRI
//     GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
//     GPIO_InitPeripheral(TRI_UART1_RX_PORT, &GPIO_InitStructure);
    

//     GPIO_InitStruct(&GPIO_InitStructure);
//     GPIO_InitStructure.Pin        = UART_MCU2BUD_PIN;//串口 
//     GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
//     GPIO_InitPeripheral(UART_MCU2BUD_PORT, &GPIO_InitStructure);
    
//     GPIO_InitStruct(&GPIO_InitStructure);
//     GPIO_InitStructure.Pin        = UART_BUD2MCU_PIN;//串口 
//     GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
//     GPIO_InitPeripheral(UART_BUD2MCU_PORT, &GPIO_InitStructure);



//     //-----------------------------------------------------
//     //  output

//     //电池要等MCU初始化，打开MOS再开启
//     // GPIO_InitStruct(&GPIO_InitStructure);
//     // GPIO_InitStructure.Pin        = CHG_DISABLE_PIN;
//     // GPIO_InitStructure.GPIO_Pull    = GPIO_Mode_Analog;
//     // GPIO_InitPeripheral(CHG_DISABLE_PORT, &GPIO_InitStructure);

//     GPIO_InitStruct(&GPIO_InitStructure);
//     GPIO_InitStructure.Pin        = ACC1_ID0_PIN;//ACC1
//     GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
//     GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
//     GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_OD;
//     GPIO_InitPeripheral(ACC1_ID0_PORT, &GPIO_InitStructure);

//     GPIO_InitStruct(&GPIO_InitStructure);
//     GPIO_InitStructure.Pin        = ACC2_ID1_PIN;//ACC2
//     GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
//     GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
//     GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_OD;
//     GPIO_InitPeripheral(ACC2_ID1_PORT, &GPIO_InitStructure);
    
//     //LED
//     // GPIO_InitStruct(&GPIO_InitStructure);
//     // GPIO_InitStructure.Pin        = LED_RED_PIN;//LED R
//     // GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
//     // GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
//     // GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
//     // GPIO_InitPeripheral(LED_RED_PORT, &GPIO_InitStructure);
//     // gpio_off(LED_RED_PORT,LED_RED_PIN);
    
//     // GPIO_InitStructure.Pin        = LED_BLUE_PIN;//LED G
//     // GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
//     // GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
//     // GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
//     // GPIO_InitPeripheral(LED_BLUE_PORT, &GPIO_InitStructure);
//     // gpio_off(LED_BLUE_PORT,LED_BLUE_PIN);
    
//     // GPIO_InitStruct(&GPIO_InitStructure);
//     // GPIO_InitStructure.Pin        = LED_GREEN_PIN;//LED B
//     // GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
//     // GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
//     // GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
//     // GPIO_InitPeripheral(LED_GREEN_PORT, &GPIO_InitStructure);
//     // gpio_off(LED_GREEN_PORT,LED_GREEN_PIN);

//     // GPIO_InitStruct(&GPIO_InitStructure);
//     // GPIO_InitStructure.Pin        = IO_CRICKET_PIN;//IO_CRICKET
//     // // GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
//     // GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
//     // GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
//     // GPIO_InitPeripheral(IO_CRICKET_PORT, &GPIO_InitStructure);
//     // gpio_off(IO_CRICKET_PORT,IO_CRICKET_PIN);

//     GPIO_InitStruct(&GPIO_InitStructure);
//     GPIO_InitStructure.Pin        = AD_BATTERY_DIV_EN_PIN;//AD_BATTERY_DIV_EN
//     // GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
//     GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
//     GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
//     GPIO_InitPeripheral(AD_BATTERY_DIV_EN_PORT, &GPIO_InitStructure);
//     gpio_off(AD_BATTERY_DIV_EN_PORT,AD_BATTERY_DIV_EN_PIN);

//     boost_dis();
//     bud_boost_left_dis();
//     bud_boost_right_dis();
//     io_cricket_dis();
//     ldo_dis();
    

//     //-----------------------------------------------------
//     //  input

//     GPIO_InitStruct(&GPIO_InitStructure);
//     GPIO_InitStructure.Pin        = LID_DETECT_PIN;//霍尔开关
//     GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
//     GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
//     GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
//     GPIO_InitPeripheral(LID_DETECT_PORT, &GPIO_InitStructure);
           
//     GPIO_InitStruct(&GPIO_InitStructure);
//     GPIO_InitStructure.Pin        = BUTTON_PIN;//按键
//     GPIO_InitStructure.GPIO_Pull  = GPIO_Pull_Up;
//     GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
//     GPIO_InitPeripheral(BUTTON_PORT, &GPIO_InitStructure);
    
//     GPIO_InitStruct(&GPIO_InitStructure);
//     GPIO_InitStructure.Pin        = CON_DET_MCU_PIN;//尾插5V
//     GPIO_InitStructure.GPIO_Pull  = GPIO_Pull_Up;//
//     GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
//     GPIO_InitPeripheral(CON_DET_MCU_PORT, &GPIO_InitStructure);

//     GPIO_InitStruct(&GPIO_InitStructure);
//     GPIO_InitStructure.Pin        = CHG_PG_L_PIN;//尾插0V
//     GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
//     GPIO_InitPeripheral(CHG_PG_L_PORT, &GPIO_InitStructure);

//     GPIO_InitStruct(&GPIO_InitStructure);
//     GPIO_InitStructure.Pin        = BOOT0_PIN;//boot
//     GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
//     GPIO_InitPeripheral(BOOT0_PORT, &GPIO_InitStructure);


//     // GPIO_InitStruct(&GPIO_InitStructure);
//     // GPIO_InitStructure.Pin        = GP0_PIN;//GP0
//     // GPIO_InitStructure.GPIO_Pull  = GPIO_Pull_Down;//gp0
//     // GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
//     // GPIO_InitPeripheral(GP0_PORT, &GPIO_InitStructure);


//     // GPIO_InitStruct(&GPIO_InitStructure);
//     // GPIO_InitStructure.Pin        = FAULT_L_OUT_PIN;//FAULT_L_OUT
//     // GPIO_InitStructure.GPIO_Pull  = GPIO_Pull_Up;
//     // GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
//     // GPIO_InitPeripheral(FAULT_L_OUT_PORT, &GPIO_InitStructure);

//     // GPIO_InitStruct(&GPIO_InitStructure);
//     // GPIO_InitStructure.Pin        = FAULT_R_OUT_PIN;//FAULT_L_OUT
//     // GPIO_InitStructure.GPIO_Pull  = GPIO_Pull_Up;
//     // GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
//     // GPIO_InitPeripheral(FAULT_R_OUT_PORT, &GPIO_InitStructure);
// }

// #endif

void gpio_init(void)
{
    GPIO_InitType GPIO_InitStructure;
    
    //晶振口设置为gpio
    RCC_ConfigLse(RCC_LSE_DISABLE,0x28);//disable LSI, PC14 PC15 as GPIO  //外部晶振
    RCC_ConfigHse(RCC_HSE_DISABLE);//disable LSI, PD14 PD15 as GPIO //外部晶振

    //gpio时钟
    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOA, ENABLE);
    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOB, ENABLE);
    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOC, ENABLE);
    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOD, ENABLE);

    //全部设置为模拟
    //gpio_all_pin_analog();

    //输入 - 扫描
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = CON_DET_MCU_PIN;//尾插5V
    GPIO_InitStructure.GPIO_Pull  = GPIO_Pull_Up;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(CON_DET_MCU_PORT, &GPIO_InitStructure);

    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = CHG_PG_L_PIN;//尾插0V
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(CHG_PG_L_PORT, &GPIO_InitStructure);

    //
    // GPIO_InitStruct(&GPIO_InitStructure);
    // GPIO_InitStructure.Pin        = GP0_PIN;//GP0
    // GPIO_InitStructure.GPIO_Pull  = GPIO_No_Pull;
    // GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    // GPIO_InitPeripheral(GP0_PORT, &GPIO_InitStructure);

#if USE_GF_P1
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = GP0_PIN;//GP0
    GPIO_InitStructure.GPIO_Pull  = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(GP0_PORT, &GPIO_InitStructure);

#if USE_GP0
#else
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin = GP1_PIN; // GP1
    GPIO_InitStructure.GPIO_Pull = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Input;
    GPIO_InitPeripheral(GP1_PORT, &GPIO_InitStructure);
#endif

#else
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = CHG_CHARGING_L_PIN;//CHG_CHARGING_L
    GPIO_InitStructure.GPIO_Pull  = GPIO_Pull_Up;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(CHG_CHARGING_L_PORT , &GPIO_InitStructure);
#endif


    // GPIO_InitStruct(&GPIO_InitStructure);
    // GPIO_InitStructure.Pin        = FAULT_L_OUT_PIN;//FAULT_L_OUT
    // GPIO_InitStructure.GPIO_Pull  = GPIO_Pull_Up;
    // GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    // GPIO_InitPeripheral(FAULT_L_OUT_PORT, &GPIO_InitStructure);
    
#if USE_GF_P1
#else
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = CHG_DISABLE_PIN;
    GPIO_InitStructure.GPIO_Pull  = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(CHG_DISABLE_PORT, &GPIO_InitStructure);
#endif

    // GPIO_InitStruct(&GPIO_InitStructure);
    // GPIO_InitStructure.Pin        = FAULT_R_OUT_PIN;//FAULT_L_OUT
    // GPIO_InitStructure.GPIO_Pull  = GPIO_Pull_Up;
    // GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    // GPIO_InitPeripheral(FAULT_R_OUT_PORT, &GPIO_InitStructure);

    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = LID_DETECT_PIN;//霍尔开关
    GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(LID_DETECT_PORT, &GPIO_InitStructure);
           
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BUTTON_PIN;//按键
    GPIO_InitStructure.GPIO_Pull  = GPIO_Pull_Up;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(BUTTON_PORT, &GPIO_InitStructure);

    led_en();
    // //输出
    // GPIO_InitStruct(&GPIO_InitStructure);
    // GPIO_InitStructure.Pin        = ACC1_ID0_PIN;//ACC1
    // GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
    // GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    // GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_OD;
    // GPIO_InitPeripheral(ACC1_ID0_PORT, &GPIO_InitStructure);

    // GPIO_InitStruct(&GPIO_InitStructure);
    // GPIO_InitStructure.Pin        = ACC2_ID1_PIN;//ACC2
    // GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
    // GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    // GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_OD;
    // GPIO_InitPeripheral(ACC2_ID1_PORT, &GPIO_InitStructure);
}


void gpio_all_pin_analog(void)
{
    GPIO_InitType GPIO_InitStructure;
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
#if DEBUG_IN_SLEEP  
    GPIO_InitStructure.Pin &= ~SWD_DATA_MCU_PIN; //排除 
    GPIO_InitStructure.Pin &= ~SWD_CLOCK_MCU_PIN; //排除 
#endif
    GPIO_InitPeripheral(GPIOA, &GPIO_InitStructure);
    GPIO_InitPeripheral(GPIOB, &GPIO_InitStructure);
    GPIO_InitPeripheral(GPIOC, &GPIO_InitStructure);
    GPIO_InitPeripheral(GPIOD, &GPIO_InitStructure);
    // GPIO_InitPeripheral(GPIOA, &GPIO_InitStructure);
    // GPIO_InitPeripheral(GPIOB, &GPIO_InitStructure);
    // GPIO_InitPeripheral(GPIOC, &GPIO_InitStructure);
    // GPIO_InitPeripheral(GPIOD, &GPIO_InitStructure);
}

/**
 * @brief  This function handles NMI exception.
 */
void NMI_Handler(void)
{
    /* This interrupt is generated when HSE clock fails */
    printf("NMI.\n");
    if (RCC_GetIntStatus(RCC_INT_CLKSSIF) != RESET)
    {
        /* At this stage: HSE, PLL are disabled (but no change on PLL config) and HSI
            is selected as system clock source */

        /* Enable HSE */
        RCC_ConfigHse(RCC_HSE_ENABLE);

        /* Enable HSE Ready interrupt */
        RCC_ConfigInt(RCC_INT_HSERDIF, ENABLE);

#ifndef SYSCLK_HSE
        /* Enable PLL Ready interrupt */
        RCC_ConfigInt(RCC_INT_PLLRDIF, ENABLE);
#endif /* SYSCLK_HSE */

        /* Clear Clock Security System interrupt pending bit */
        RCC_ClrIntPendingBit(RCC_CLR_CLKSSIF);

        /* Once HSE clock recover, the HSERDY interrupt is generated and in the RCC INTSTS
           routine the system clock will be reconfigured to its previous state (before
           HSE clock failure) */
    }
}


#if USE_NEW_BORAD
static void SetSysClockToPLL(uint32_t freq, uint8_t src)
{
    uint32_t pllsrcclk;
    uint32_t pllsrc;
    uint32_t pllmul;
    uint32_t plldiv = RCC_PLLDIVCLK_DISABLE;
    uint32_t latency;
    uint32_t pclk1div, pclk2div;
    uint32_t msi_ready_flag = RESET;

    if (HSE_VALUE != 8000000)
    {
        /* HSE_VALUE == 8000000 is needed in this project! */
        while (1);
    }

    /* SYSCLK, HCLK, PCLK2 and PCLK1 configuration
     * -----------------------------*/

    if ((src == SYSCLK_PLLSRC_HSI)         || (src == SYSCLK_PLLSRC_HSIDIV2) 
     || (src == SYSCLK_PLLSRC_HSI_PLLDIV2) || (src == SYSCLK_PLLSRC_HSIDIV2_PLLDIV2))
    {
        /* Enable HSI */
        RCC_ConfigHsi(RCC_HSI_ENABLE);

        /* Wait till HSI is ready */
        HSIStartUpStatus = RCC_WaitHsiStable();

        if (HSIStartUpStatus != SUCCESS)
        {
            /* If HSI fails to start-up, the application will have wrong clock
               configuration. User can add here some code to deal with this
               error */

            /* Go to infinite loop */
            while (1);
        }

        if ((src == SYSCLK_PLLSRC_HSIDIV2) || (src == SYSCLK_PLLSRC_HSIDIV2_PLLDIV2))
        {
            pllsrc = RCC_PLL_HSI_PRE_DIV2;
            pllsrcclk = HSI_VALUE/2;

            if(src == SYSCLK_PLLSRC_HSIDIV2_PLLDIV2)
            {
                plldiv = RCC_PLLDIVCLK_ENABLE;
                pllsrcclk = HSI_VALUE/4;
            }
        } else if ((src == SYSCLK_PLLSRC_HSI) || (src == SYSCLK_PLLSRC_HSI_PLLDIV2))
        {
            pllsrc = RCC_PLL_HSI_PRE_DIV1;
            pllsrcclk = HSI_VALUE;

            if(src == SYSCLK_PLLSRC_HSI_PLLDIV2)
            {
                plldiv = RCC_PLLDIVCLK_ENABLE;
                pllsrcclk = HSI_VALUE/2;
            }
        }

    } else if ((src == SYSCLK_PLLSRC_HSE)         || (src == SYSCLK_PLLSRC_HSEDIV2) 
            || (src == SYSCLK_PLLSRC_HSE_PLLDIV2) || (src == SYSCLK_PLLSRC_HSEDIV2_PLLDIV2))
    {
        /* Enable HSE */
        RCC_ConfigHse(RCC_HSE_ENABLE);

        /* Wait till HSE is ready */
        HSEStartUpStatus = RCC_WaitHseStable();

        if (HSEStartUpStatus != SUCCESS)
        {
            /* If HSE fails to start-up, the application will have wrong clock
               configuration. User can add here some code to deal with this
               error */

            /* Go to infinite loop */
            while (1);
        }

        if ((src == SYSCLK_PLLSRC_HSEDIV2) || (src == SYSCLK_PLLSRC_HSEDIV2_PLLDIV2))
        {
            pllsrc = RCC_PLL_SRC_HSE_DIV2;
            pllsrcclk = HSE_VALUE/2;

            if(src == SYSCLK_PLLSRC_HSEDIV2_PLLDIV2)
            {
                plldiv = RCC_PLLDIVCLK_ENABLE;
                pllsrcclk = HSE_VALUE/4;
            }
        } else if ((src == SYSCLK_PLLSRC_HSE) || (src == SYSCLK_PLLSRC_HSE_PLLDIV2))
        {
            pllsrc = RCC_PLL_SRC_HSE_DIV1;
            pllsrcclk = HSE_VALUE;

            if(src == SYSCLK_PLLSRC_HSE_PLLDIV2)
            {
                plldiv = RCC_PLLDIVCLK_ENABLE;
                pllsrcclk = HSE_VALUE/2;
            }
        }
    }

    latency = (freq/32000000);
    
    if(freq > 32000000)
    {
        pclk1div = RCC_HCLK_DIV4;
        pclk2div = RCC_HCLK_DIV2;
    }
    else if(freq > 16000000)
    {
        pclk1div = RCC_HCLK_DIV2;
        pclk2div = RCC_HCLK_DIV1;
    }
    else
    {
        pclk1div = RCC_HCLK_DIV1;
        pclk2div = RCC_HCLK_DIV1;
    }
    
    if(((freq % pllsrcclk) == 0) && ((freq / pllsrcclk) >= 2) && ((freq / pllsrcclk) <= 32))
    {
        pllmul = (freq / pllsrcclk);
        if(pllmul <= 16)
        {
            pllmul = ((pllmul - 2) << 18);
        }
        else
        {
            pllmul = (((pllmul - 17) << 18) | (1 << 27));
        }
    }
    else
    {
        /* Cannot make a PLL multiply factor to freq. */
        //log_info("Cannot make a PLL multiply factor to freq..\n");
        while(1);
    }

    /* Cheak if MSI is Ready */
    if(RESET == RCC_GetFlagStatus(RCC_CTRLSTS_FLAG_MSIRD))
    {
        /* Enable MSI and Config Clock */
        RCC_ConfigMsi(RCC_MSI_ENABLE, RCC_MSI_RANGE_4M);
        /* Waits for MSI start-up */
        while(SUCCESS != RCC_WaitMsiStable());

        msi_ready_flag = SET;
    }

    /* Select MSI as system clock source */
    RCC_ConfigSysclk(RCC_SYSCLK_SRC_MSI);

    FLASH_SetLatency(latency);

    /* HCLK = SYSCLK */
    RCC_ConfigHclk(RCC_SYSCLK_DIV1);

    /* PCLK2 = HCLK */
    RCC_ConfigPclk2(pclk2div);

    /* PCLK1 = HCLK */
    RCC_ConfigPclk1(pclk1div);

    /* Disable PLL */
    RCC_EnablePll(DISABLE);

    RCC_ConfigPll(pllsrc, pllmul, plldiv);

    /* Enable PLL */
    RCC_EnablePll(ENABLE);

    /* Wait till PLL is ready */
    while (RCC_GetFlagStatus(RCC_CTRL_FLAG_PLLRDF) == RESET);

    /* Select PLL as system clock source */
    RCC_ConfigSysclk(RCC_SYSCLK_SRC_PLLCLK);

    /* Wait till PLL is used as system clock source */
    while (RCC_GetSysclkSrc() != 0x0C);

    if(msi_ready_flag == SET)
    {
        /* MSI oscillator OFF */
        RCC_ConfigMsi(RCC_MSI_DISABLE, RCC_MSI_RANGE_4M);
    }
}


// #define SET_LOW (RCC->CFG = 0x0004250F)
// #define SET_HI (RCC->CFG = 0x0704250F)
void MCO_set(uint8_t on_off)
{
    if(on_off)
        RCC_ConfigMco(RCC_MCO_PLLCLK);
    else
        RCC_ConfigMco(RCC_MCO_NOCLK);
}
void RCC_MCO_output_init(void)
{
    // DEBUG_LOG("[MCO]\n");
    SetSysClockToPLL(48000000, SYSCLK_PLLSRC_HSI);
    
    // printf("HSI->PLL, 48M.\n");

    /* Enable Clock Security System(CSS): this will generate an NMI exception
       when HSE clock fails */
    RCC_EnableClockSecuritySystem(ENABLE);

#if 1
    /* NVIC configuration
     * ------------------------------------------------------*/
    NVIC_InitType NVIC_InitStructure;
    /* Enable and configure RCC global IRQ channel */
    NVIC_InitStructure.NVIC_IRQChannel                   = RCC_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x05;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 0x0F;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = DISABLE;
    NVIC_Init(&NVIC_InitStructure);
#endif

    /* Output HSE clock on MCO pin
     * ---------------------------------------------*/
    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOA, ENABLE);
    GPIO_InitType GPIO_InitStructure;
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin              = MCO_OUT_PIN;
    // GPIO_InitStructure.Pin             = GPIO_PIN_8;
    GPIO_InitStructure.GPIO_Current     = GPIO_DC_12mA; ///
    GPIO_InitStructure.GPIO_Mode        = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Alternate   = GPIO_AF8_MCO;
    GPIO_InitPeripheral(MCO_OUT_PORT, &GPIO_InitStructure);
    // GPIO_InitPeripheral(GPIOA, &GPIO_InitStructure);

    //RCC_ConfigMcoClkPre(RCC_MCO_CLK_NUM15);
    // RCC_ConfigMco(RCC_MCO_PLLCLK);
}



//0--27 -- 1.4
//1--28 -- 1.5
//2--30 -- 1.6
//3--32 -- 1.7
//4--34 -- 1.8
//4--36 -- 1.9
//4--38 -- 2.0
//4--40 -- 2.1
//4--42 -- 2.2
//实测是 2.7~2.4（加热）


#if USE_COMP_DAC_6bit

//0--27 -- 1.4
//1--28 -- 1.5
//2--30 -- 1.6
//3--32 -- 1.7
//4--34 -- 1.8
//4--36 -- 1.9
//4--38 -- 2.0
//4--40 -- 2.1
//4--42 -- 2.2
//4--44 -- 2.3
//4--46 -- 2.4
//4--48 -- 2.5
//4--50 -- 2.6
//4--52 -- 2.7

uint8_t comp_6b_dac = 48;
void COMP_set_vol(uint16_t vol)
{
    if (vol > 2900) 
    {
        comp_6b_dac = 52;
    }
    else if (vol > 2800)
    {
        comp_6b_dac = 50;
    }
    else if (vol > 2700)// 2.5
    {
        comp_6b_dac = 48;
    }
    else if (vol > 2600)
    {
        comp_6b_dac = 46;
    }
    else if (vol > 2500)
    {
        comp_6b_dac = 44;
    }
    else if (vol > 2400)
    {
        comp_6b_dac = 42;
    }
    else if (vol > 2300)
    {
        comp_6b_dac = 40;
    }
    else if (vol > 2200)
    {
        comp_6b_dac = 38;
    }
    else if (vol > 2100)
    {
        comp_6b_dac = 36;
    }
    else if (vol > 2000)
    {
        comp_6b_dac = 34;
    }
    else if (vol > 1900)
    {
        comp_6b_dac = 32;
    }
    else if (vol > 1800)
    {
        comp_6b_dac = 30;
    }
    else if (vol > 1700)
    {
        comp_6b_dac = 28;
    }
    else if (vol > 1500)
    {
        comp_6b_dac = 26;
    }
    else if (vol > 1400)
    {
        comp_6b_dac = 24;
    }
    else if (vol > 1300)
    {
        comp_6b_dac = 22;
    }
    else if (vol > 1200)
    {
        comp_6b_dac = 20;
    }

    // const uint8_t _vol_map[] = {40, 42, 44, 46, 48};
    // if (vol_item > sizeof(_vol_map)-1)
    // {
    //     vol_item = sizeof(_vol_map)-1;
    // }
    // // COMP_SetRefScl(16, true, _vol_map[vol_item], true);
    // comp_6b_dac = _vol_map[vol_item];
}

void COM_GPIO_Configuration(void)
{
    GPIO_InitType GPIO_InitStructure;

    /* Enable COMPE clocks */
    RCC_EnableAPB1PeriphClk(RCC_APB1_PERIPH_COMP | RCC_APB1_PERIPH_COMP_FILT, ENABLE);

    GPIO_InitStruct(&GPIO_InitStructure);
    // INP
    GPIO_InitStructure.GPIO_Mode    = GPIO_Mode_Analog;
    GPIO_InitStructure.GPIO_Current = GPIO_DC_12mA;///GPIO_DC_4mA;

    GPIO_InitStructure.Pin          = COMP_INP_PIN;     
    GPIO_InitPeripheral(COMP_INP_PORT, &GPIO_InitStructure); 

    //comp1 out PB8
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.Pin       = COMP_OUT_PIN;
    GPIO_InitStructure.GPIO_Alternate = GPIO_AF7_COMP1;
    GPIO_InitPeripheral(COMP_OUT_PORT, &GPIO_InitStructure);


    COMP_InitType COMP_Initial;

    /*Set dac2,dac1. because dac1/PA4 is share pin line,so only PB0 puls 0/1, can find out puls*/
    if (comp_6b_dac > 52)
        comp_6b_dac = 52;
    else if (comp_6b_dac < 20)
        comp_6b_dac = 20;
    COMP_SetRefScl(16, true, comp_6b_dac, true);//34--1.8V

#if DEBUG_COMP_ADC
    static uint8_t comp_6b_dac_old = 0;
    static uint8_t count = 0;
    if (comp_6b_dac_old != comp_6b_dac || count++ > 20)
    {
        count = 0;
        comp_6b_dac_old = comp_6b_dac;
        DEBUG_LOG("[comp-set comp-:%d]\n", comp_6b_dac);
    }
#endif
    /*Initial comp*/
    COMP_StructInit(&COMP_Initial);
    COMP_Initial.InpSel     = COMP1_CTRL_INPSEL_PA0;
    COMP_Initial.InmSel     = COMP1_CTRL_INMSEL_VREF_VC1;
    COMP_Initial.SampWindow = 18;       //(0~31)
    COMP_Initial.Thresh     = 12;       //Thresh should be greater than half of SampWindow and should be less than SampWindow at the same time.
    COMP_Init(COMP1, &COMP_Initial);
    COMP_Enable(COMP1, ENABLE);
}

//4--42 -- 2.2
//4--44 -- 2.3
//4--46 -- 2.4
//4--48 -- 2.5

uint16_t comp_adc;
void comp_6b_dac_adc_update(void)
{
    static u8 count = 9;
    if(count++ > 10)
    {
        count = 0;
        comp_adc = get_adc_comp();
        COMP_set_vol(comp_adc);
    }
}

#else

void COM_GPIO_Configuration(void)
{
    GPIO_InitType GPIO_InitStructure;

    /* Enable COMPE clocks */
    RCC_EnableAPB1PeriphClk(RCC_APB1_PERIPH_COMP | RCC_APB1_PERIPH_COMP_FILT, ENABLE);


    GPIO_InitStruct(&GPIO_InitStructure);
    // INP
    GPIO_InitStructure.GPIO_Mode    = GPIO_Mode_Analog;
    GPIO_InitStructure.GPIO_Current = GPIO_DC_12mA;///GPIO_DC_4mA;

    GPIO_InitStructure.Pin          = COMP_INP_PIN;     
    GPIO_InitPeripheral(COMP_INP_PORT, &GPIO_InitStructure);
    // GPIO_InitStructure.Pin        = GPIO_PIN_0;     //COMP+:PA0
    // GPIO_InitPeripheral(GPIOA, &GPIO_InitStructure);

    // INM
    GPIO_InitStructure.Pin          = COMP_INM_PIN;            
    GPIO_InitPeripheral(COMP_INM_PORT, &GPIO_InitStructure);
    // GPIO_InitStructure.Pin = GPIO_PIN_3;            //COMP-:PA2
    // GPIO_InitPeripheral(GPIOA, &GPIO_InitStructure);

    //comp1 out PB8
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.Pin       = COMP_OUT_PIN;
    GPIO_InitStructure.GPIO_Alternate = GPIO_AF7_COMP1;
    GPIO_InitPeripheral(COMP_OUT_PORT, &GPIO_InitStructure);
    // GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    // GPIO_InitStructure.Pin = GPIO_PIN_8;
    // GPIO_InitStructure.GPIO_Alternate = GPIO_AF7_COMP1;
    // GPIO_InitPeripheral(GPIOB, &GPIO_InitStructure);

    COMP_InitType COMP_Initial;
    /*Set dac2,dac1. because dac1/PA4 is share pin line,so only PB0 puls 0/1, can find out puls*/
    COMP_SetRefScl(16, true, 30, true);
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


#endif


// //开启探测中断
// void budl_detect_exti_Enable(FunctionalState cmd)
// {
//     EXTI_InitType EXTI_InitStructure;

//     EXTI_InitStructure.EXTI_Line    = BUDL_DET_EXTI_LINE;
//     EXTI_InitStructure.EXTI_Mode    = EXTI_Mode_Interrupt;
//     EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
//     EXTI_InitStructure.EXTI_LineCmd = cmd;
//     EXTI_InitPeripheral(&EXTI_InitStructure);
// }

// void budr_detect_exti_Enable(FunctionalState cmd)
// {
//     EXTI_InitType EXTI_InitStructure;

//     EXTI_InitStructure.EXTI_Line    = BUDR_DET_EXTI_LINE;
//     EXTI_InitStructure.EXTI_Mode    = EXTI_Mode_Interrupt;
//     EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
//     EXTI_InitStructure.EXTI_LineCmd = cmd;
//     EXTI_InitPeripheral(&EXTI_InitStructure);
// }

// void bud_detect_exti_Enable(uint8_t bud_id, FunctionalState cmd)
// {
//     if (bud_id == BUD_ID_LFET)
//         budl_detect_exti_Enable(cmd);
//     else
//         budr_detect_exti_Enable(cmd);
// }

//void EXTI0_IRQHandler(void)
//{
//	if (EXTI_GetITStatus(EXTI_LINE0) != RESET)
//    {
//		EXTI_ClrITPendBit(EXTI_LINE0);

//        event.intr.det[BUD_ID_LFET] = DET_INT_EVENT_EXIST;
//        budl_detect_exti_Enable(DISABLE);
//		//printf("EXTI_LINE0\r\n");
//    }
//}



// void EXTI1_IRQHandler(void)
// {
//     if (RESET != EXTI_GetITStatus(BUDR_DET_EXTI_LINE))
//     {
//         EXTI_ClrITPendBit(BUDR_DET_EXTI_LINE);
//         event.intr.det[BUD_ID_RIGHT] = DET_INT_EVENT_EXIST;
//         // budr_detect_exti_Enable(DISABLE);
//         //printf("budR int.\n");
//     }
// }
 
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
#if LID_LOW_OPEN
    return gpio_read(LID_DETECT_PORT, LID_DETECT_PIN)==0;
#else
    // return 1;//测试
    return gpio_read(LID_DETECT_PORT, LID_DETECT_PIN);
#endif
}

uint8_t get_5V(void)//1    5V plug in, 0 out 
{
#if DEBUG_CHG_SUCC
    return 0;
#endif

#if USE_CHG_ADC
    if (1)
#else
    if (is_factory_state())
#endif
    {
        GPIO_InitType GPIO_InitStructure;
        GPIO_InitStruct(&GPIO_InitStructure);
        GPIO_InitStructure.Pin = CHG_PG_L_PIN; // 尾插0V
        GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Input;
        GPIO_InitPeripheral(CHG_PG_L_PORT, &GPIO_InitStructure);
    }

    return gpio_read(CHG_PG_L_PORT,CHG_PG_L_PIN);
}


uint8_t get_con_0v(void)//1    0V plug in (拉低), 0   5V out（ldo上拉） 
{
#if DEBUG_CON_SUCC
    return 0;
#endif
    return gpio_read(CON_DET_MCU_PORT, CON_DET_MCU_PIN) == 0 ? 1 : 0;
}


// uint8_t get_charger_gp0()//1 满/充/err   0：充/err/idle
// {
//     return gpio_read(GP0_PORT, GP0_PIN) ;
// }

#if USE_GF_P1
uint8_t get_charger_gp0()//1 满/充/err   0：充/err/idle
{
    return gpio_read(GP0_PORT, GP0_PIN) ;
}

uint8_t get_charger_gp1()//1 满/充/err   0：充/err/idle
{
    return gpio_read(GP1_PORT, GP1_PIN) ;
}

#else
// CHGLED 引脚 充电中拉低常亮，充满高阻灭灯，充电异常闪烁
uint8_t get_chg_charging_l()//1:满/err 0:充
{
    return gpio_read(CHG_CHARGING_L_PORT, CHG_CHARGING_L_PIN) ;
}
#endif


// uint8_t get_fault(uint8_t bud_id)
// {
// #if DEBUG_FAULT_SUCC
//     return 0;
// #endif
//     if (bud_id == BUD_ID_LFET)
//         return gpio_read(FAULT_L_OUT_PORT, FAULT_L_OUT_PIN) == 0 ? 1 : 0;
//     else
//         return gpio_read(FAULT_R_OUT_PORT, FAULT_R_OUT_PIN) == 0 ? 1 : 0;
// }



//----------------------------------------------
void _set_gpio(GPIO_Module *GPIOx, uint16_t Pin, uint8_t on_off)
{
    if (on_off)
        gpio_on(GPIOx, Pin);
    else
        gpio_off(GPIOx, Pin);
}

void ldo_en(void)
{
    GPIO_InitType GPIO_InitStructure;

    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin = DEAD_CASE_L_PIN;
    GPIO_InitStructure.GPIO_Pull = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(DEAD_CASE_L_PORT, &GPIO_InitStructure);

// #if USE_NEW_BORAD
//     gpio_off(DEAD_CASE_L_PORT, DEAD_CASE_L_PIN);
// #else
    gpio_on(DEAD_CASE_L_PORT, DEAD_CASE_L_PIN);
// #endif
}

void ldo_dis(void)
{
    GPIO_InitType GPIO_InitStructure;
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = DEAD_CASE_L_PIN;
    GPIO_InitStructure.GPIO_Mode    = GPIO_Mode_Analog;//外部有下拉电阻，默认下拉
    GPIO_InitPeripheral(DEAD_CASE_L_PORT, &GPIO_InitStructure);
}

void set_ldo(uint8_t on_off)
{
// #if USE_NEW_BORAD
//     on_off = !on_off;
//     _set_gpio(DEAD_CASE_L_PORT, DEAD_CASE_L_PIN, on_off);
// #else
    _set_gpio(DEAD_CASE_L_PORT, DEAD_CASE_L_PIN, on_off);
// #endif
}



void boost_en(void)
{
    GPIO_InitType GPIO_InitStructure;
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin          = BOOST_EN_PIN;
    GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode    = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(BOOST_EN_PORT, &GPIO_InitStructure);
    gpio_on(BOOST_EN_PORT,BOOST_EN_PIN);
}

void boost_dis(void)
{
    GPIO_InitType GPIO_InitStructure;
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin          = BOOST_EN_PIN;
    GPIO_InitStructure.GPIO_Mode    = GPIO_Mode_Analog;//外部有下拉电阻，默认下拉
    GPIO_InitPeripheral(BOOST_EN_PORT, &GPIO_InitStructure);
}


void set_boost(uint8_t on_off)
{
#if LOW_BAT_VOL_NO_BOOST
    // 关盖，接线，电池低压，不开boost
    if (is_case_open() == 0)
    {
        if (is_vol_low_in_charge())
        {
            on_off = 0;
        }
    }
#endif

// #if WIRELESS_CHG_0POWER //无线充0电启动
//     if (get_charger_gp1() == 1) // 没有插线，也没有无线充电中 - （低电量）无线充电时候，可以开boost，不能通讯
//     {
//         // if (is_case_org_vol_low_when_wireless_chg())
//         {
//            set_boost_en(BUD_ID_LFET,0);
//            set_boost_en(BUD_ID_RIGHT,0);
//         }
//     }
// #endif

//这个是线供电时候逻辑，需要等待5V TODO！！！！

#if LOW_USB_VOL_NO_BOOST
    static uint8_t show = -1;
    if(is_chg_in() && is_wait_chg_adc())//插入--切换成线供电
    {
        if(is_chg_adc_5v() == 0)//不够5V，关闭
        {
            if(show == 0)
            {
                DEBUG_LOG("[ 5v level err]\n");
            }
            show = 1;
            on_off = 0;
        }
        else
        {
            show = 0;
        }
    }
    else
    {
        show = 0;
    }
#endif

#if USE_BOOST_ADC 
    if(get_boost_vol() > 6000)
    {
        DEBUG_LOG("[ boost level err]\n");
        on_off = 0;
    }
#endif

// #if LOW_BAT_VOL_NO_BOOST
    //电量低，不通讯，不亮灯，避免复位
#if WIRELESS_CHG_0POWER //无线充0电启动
    if(is_chg_in() == 0 && get_charger_gp1()==0)//低电量 且（非有线充，非无线充）时候，关闭boost //无线充不受这个影响；低电量，无线充电时，可以开boost，不能通讯(关闭boost_en)
#else
    if(is_chg_in() == 0)
#endif
    {
        if(is_case_org_vol_low())
        {
            on_off = 0;
        }
    }
// #endif

    _set_gpio(BOOST_EN_PORT, BOOST_EN_PIN, on_off);
}

#if USE_GF_P1
#else
void set_chg_disable_en( uint8_t on_off)
{
    _set_gpio(CHG_DISABLE_PORT, CHG_DISABLE_PIN, on_off);
}
#endif

void set_chg_disable_en( uint8_t on_off)
{
    _set_gpio(CHG_DISABLE_PORT, CHG_DISABLE_PIN, on_off);
}

uint8_t get_chg_disable_en( void )
{
    return GPIO_ReadInputDataBit(CHG_DISABLE_PORT,CHG_DISABLE_PIN);
}

void set_boost_en(uint8_t bud_id, uint8_t on_off)
{

#if TEST_BOOST_EN
    if(on_off == 0)
    {
        on_off ++;
        on_off = 0;
    }
#endif

#if LOW_BAT_VOL_NO_BOOST
    // 接线
    if (is_vol_low_in_charge())
    {
        on_off = 0;
    }
#endif


// #if WIRELESS_CHG_0POWER //无线充0电启动
//     if (get_charger_gp1() == 1 && is_con_in()==0) // 没有插线，也没有无线充电中 - （低电量）无线充电时候，可以开boost，不能通讯
//     {
//         // if (is_case_org_vol_low_when_wireless_chg())
//         {
//             on_off = 0;
//         }
//     }
// #endif


#if LOW_BAT_VOL_NO_BOOST
    //非接线，电量低，不通讯，避免复位
    if(is_chg_in() == 0)
    {
        if(is_case_org_vol_low())
        {
            on_off = 0;
        }
    }
#endif

#if OCP_6280
#else
    on_off = on_off > 0 ? 0 : 1;
#endif

    // #if USE_NEW_BORAD==0//test
    if (bud_id == BUD_ID_LFET)
        _set_gpio(BOOST_EN_LEFT_PORT, BOOST_EN_LEFT_PIN, on_off);
    else
        _set_gpio(BOOST_EN_RIGHT_PORT, BOOST_EN_RIGHT_PIN, on_off);
// #endif
}


void ad_battery_div_en(void)
{
#if USE_AD_BAT_DIV_EN
    GPIO_InitType GPIO_InitStructure;
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = AD_BATTERY_DIV_EN_PIN;//AD_BATTERY_DIV_EN
    // GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(AD_BATTERY_DIV_EN_PORT, &GPIO_InitStructure);
    gpio_on(AD_BATTERY_DIV_EN_PORT,AD_BATTERY_DIV_EN_PIN);
#endif
}

void ad_battery_div_dis(void)
{
#if USE_AD_BAT_DIV_EN
    GPIO_InitType GPIO_InitStructure;
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin          = AD_BATTERY_DIV_EN_PIN;
    GPIO_InitStructure.GPIO_Mode    = GPIO_Mode_Analog;//外部有下拉电阻，默认下拉
    GPIO_InitPeripheral(AD_BATTERY_DIV_EN_PORT, &GPIO_InitStructure);
#endif
}

void set_ad_battery_div_en( uint8_t on_off)
{
#if USE_AD_BAT_DIV_EN
#if TEST_BAT_AD_ON
    on_off = 1;
#endif
    _set_gpio(AD_BATTERY_DIV_EN_PORT, AD_BATTERY_DIV_EN_PIN, on_off);
#endif
}





#if USE_3V_BOOST

void set_io_cricket_dir(uint8_t on_off)
{
    io_cricket_en();
    _set_gpio(IO_CRICKET_PORT, IO_CRICKET_PIN, on_off);
}

void set_io_cricket(uint8_t on_off)
{
// #if USE_NEW_BORAD
//     // on_off = !on_off;
//     _set_gpio(IO_CRICKET_PORT, IO_CRICKET_PIN, on_off);
// #else
// #endif

    if (on_off)
    {
        io_cricket_en();
        _set_gpio(IO_CRICKET_PORT, IO_CRICKET_PIN, 1);
    }
    else
    {
        io_cricket_dis();
    }
}
#else

void set_io_cricket(uint8_t on_off)
{
#if USE_NEW_BORAD
    // on_off = !on_off;
    _set_gpio(IO_CRICKET_PORT, IO_CRICKET_PIN, on_off);
#else
#endif
}
#endif


#if USE_3V_BOOST
void left_det_div_en()
{
    GPIO_InitType GPIO_InitStructure;

    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = AD_LEFT_DET_DIV_PIN;
    // GPIO_InitStructure.GPIO_Pull    = GPIO_Pull_Up;
    GPIO_InitStructure.GPIO_Current = GPIO_DC_12mA;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(AD_LEFT_DET_DIV_PORT, &GPIO_InitStructure);
}

void left_det_div_dis()
{
    GPIO_InitType GPIO_InitStructure;
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin          = AD_LEFT_DET_DIV_PIN;
    GPIO_InitStructure.GPIO_Mode    = GPIO_Mode_Analog;
    GPIO_InitPeripheral(AD_LEFT_DET_DIV_PORT, &GPIO_InitStructure);
}

void set_left_det_div( uint8_t on_off)
{
    _set_gpio(AD_LEFT_DET_DIV_PORT, AD_LEFT_DET_DIV_PIN, on_off);
}

void right_det_div_en()
{
    GPIO_InitType GPIO_InitStructure;

    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = AD_RIGHT_DET_DIV_PIN;
    // GPIO_InitStructure.GPIO_Pull    = GPIO_Pull_Up;
    GPIO_InitStructure.GPIO_Current = GPIO_DC_12mA;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(AD_RIGHT_DET_DIV_PORT, &GPIO_InitStructure);
}

void right_det_div_dis()
{
    GPIO_InitType GPIO_InitStructure;
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin          = AD_RIGHT_DET_DIV_PIN;
    GPIO_InitStructure.GPIO_Mode    = GPIO_Mode_Analog;
    GPIO_InitPeripheral(AD_RIGHT_DET_DIV_PORT, &GPIO_InitStructure);
}

void set_right_det_div( uint8_t on_off)
{
    _set_gpio(AD_RIGHT_DET_DIV_PORT, AD_RIGHT_DET_DIV_PIN, on_off);
}


void set_bud_comm_power(uint8_t bud_id, uint8_t on_off)
{
    if(bud_id == BUD_ID_LFET)
    {
        left_det_div_en();
        set_left_det_div(on_off);
// #if _TEST_3
// #else
        if (on_off == 0)
            left_det_div_dis();
// #endif
    }
    else
    {
        right_det_div_en();
        set_right_det_div(on_off);
// #if _TEST_3
// #else
        if (on_off == 0)
            right_det_div_dis();
// #endif
    }
}
#endif


void bud_boost_left_en(void)
{    
// #if USE_NEW_BORAD==0
    GPIO_InitType GPIO_InitStructure;
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BOOST_EN_LEFT_PIN;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(BOOST_EN_LEFT_PORT, &GPIO_InitStructure);
    // gpio_on(BOOST_EN_LEFT_PORT,BOOST_EN_LEFT_PIN);
    set_boost_en(BUD_ID_LFET,1);
// #endif
}

void bud_boost_left_dis(void)
{    
// #if USE_NEW_BORAD==0
    GPIO_InitType GPIO_InitStructure;
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BOOST_EN_LEFT_PIN;
    GPIO_InitStructure.GPIO_Mode    = GPIO_Mode_Analog;
    GPIO_InitStructure.GPIO_Pull    = GPIO_Pull_Down;
    GPIO_InitPeripheral(BOOST_EN_LEFT_PORT, &GPIO_InitStructure);
// #endif
}

void bud_boost_right_en(void)
{    
// #if USE_NEW_BORAD==0
    GPIO_InitType GPIO_InitStructure;
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BOOST_EN_RIGHT_PIN;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(BOOST_EN_RIGHT_PORT, &GPIO_InitStructure);
    // gpio_on(BOOST_EN_RIGHT_PORT,BOOST_EN_RIGHT_PIN);
    set_boost_en(BUD_ID_RIGHT,1);
// #endif
}






void bud_boost_right_dis(void)
{    
// #if USE_NEW_BORAD==0
    GPIO_InitType GPIO_InitStructure;
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BOOST_EN_RIGHT_PIN;
    GPIO_InitStructure.GPIO_Mode    = GPIO_Mode_Analog;
    GPIO_InitStructure.GPIO_Pull    = GPIO_Pull_Down;
    GPIO_InitPeripheral(BOOST_EN_RIGHT_PORT, &GPIO_InitStructure);
// #endif
}




// void acc1_acc2_en(void)
// {
//     GPIO_InitType GPIO_InitStructure;
//     GPIO_InitStruct(&GPIO_InitStructure);
//     GPIO_InitStructure.Pin          = ACC1_ID0_PIN;
//     GPIO_InitStructure.GPIO_Current = GPIO_DC_12mA;
//     GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
//     GPIO_InitStructure.GPIO_Mode    = GPIO_Mode_Out_OD;
//     GPIO_InitPeripheral(ACC1_ID0_PORT, &GPIO_InitStructure);

//     GPIO_InitStruct(&GPIO_InitStructure);
//     GPIO_InitStructure.Pin          = ACC2_ID1_PIN;
//     GPIO_InitStructure.GPIO_Current = GPIO_DC_12mA;
//     GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
//     GPIO_InitStructure.GPIO_Mode    = GPIO_Mode_Out_OD;
//     GPIO_InitPeripheral(ACC2_ID1_PORT, &GPIO_InitStructure);
// }

void acc1_en(void)
{
    GPIO_InitType GPIO_InitStructure;
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin          = ACC1_ID0_PIN;
    GPIO_InitStructure.GPIO_Current = GPIO_DC_12mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode    = GPIO_Mode_Out_OD;
    GPIO_InitPeripheral(ACC1_ID0_PORT, &GPIO_InitStructure);
}

void acc2_en(void)
{
    GPIO_InitType GPIO_InitStructure;
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin          = ACC2_ID1_PIN;
    GPIO_InitStructure.GPIO_Current = GPIO_DC_12mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode    = GPIO_Mode_Out_OD;
    GPIO_InitPeripheral(ACC2_ID1_PORT, &GPIO_InitStructure);
}


typedef struct
{
    uint16_t pin;
    GPIO_Module *port;
} acc_data_t;
const acc_data_t acc_data[2] =
{
    {ACC1_ID0_PIN, ACC1_ID0_PORT},
    {ACC2_ID1_PIN, ACC2_ID1_PORT}
};

uint8_t acc_resp[2];

void acc_set_input(uint8_t acc_n)
{
    GPIO_InitType GPIO_InitStructure;
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = acc_data[acc_n].pin;//CHG_CHARGING_L
    GPIO_InitStructure.GPIO_Pull  = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(acc_data[acc_n].port , &GPIO_InitStructure);
}



uint8_t acc_opp = 0;
uint16_t count_timeout ;
uint8_t acc_recv[100] ;
uint8_t acc_8bit_recv[20] ;
uint8_t data_index = 0;
// uint8_t count_hi = 0;
uint8_t count_low = 0;
uint8_t is_data_usb[2] = {0,0};
uint8_t is_en_debug_uart = 0;
uint8_t _is_acc_check_done = 0;



uint8_t is_acc_check_done()
{
    return _is_acc_check_done;
}

uint8_t reset_acc_check_done()
{
    _is_acc_check_done = 0;
}



void set_en_debug_uart(uint8_t en)
{
    is_en_debug_uart = en;
}

uint8_t is_acc_forbit_debug_uart()
{
#if TEST_CP_MODE_PASS_UART
    if (is_cp_mode() == 0)
    {
        return 0; // 通过
    }
#endif
    if (is_en_debug_uart == 0)//串口使能关闭，不能使用发送
        return 1;
#if DEBUG_UART_WHEN_CON_OUT
    return 0;//通过
#else
    if (is_chg_in() == 0 && is_con_in() == 0) // 没接线，关闭uart
        return 1;
#endif
    uint8_t data = (is_data_usb[0] + is_data_usb[1]);//2开启
    if (data == 1)
        return 1;
    if (data == 2)
        return 0;//通过
    return 2;
}


void  acc_check_update()
{
#if DEBUG_NO_ACC_CHECK
    is_data_usb[0] = 0;
    is_data_usb[1] = 2;
#endif
    if (is_data_usb[0] + is_data_usb[1] == 2)
    {
        is_en_debug_uart = 1;
    }
}

void acc_check_resp_pre(uint8_t acc_n)
{
    acc_opp = acc_n ? 0 : 1;
    count_timeout = 200;
    data_index = 0;
    // count_hi = 0;
    count_low = 0;
    is_data_usb[acc_n] = 0;
}

#define READ_PIN(GPIOx, Pin) ((GPIOx->PID & Pin) > 0)


typedef struct
{
    uint8_t id0;
    uint8_t id1;
}uart_line_pass_id_item_t;
const uart_line_pass_id_item_t uart_line_pass_id[] = {
    {0x13,0xF1},
    {0x08,0xF9},
    {0x20,0xFF},//0xff表示通配
};

uint8_t check_uart_line_pass_id(uint8_t *data)
{
    uint8_t len = sizeof(uart_line_pass_id)/sizeof(uart_line_pass_id[0]);
    for (uint8_t i = 0; i <len ; i++)
    {
        if( uart_line_pass_id[i].id0 == data[0])
        {
             if (uart_line_pass_id[i].id1 == data[1] || uart_line_pass_id[i].id1 == 0xFF )
            {
                return 1;
            }
        }
    }
    return 0;
}


uint8_t get_crc8(const uint8_t *data,uint8_t length) 
{
	uint8_t crc = 0xff;
	uint8_t extract;
	uint8_t sum;
	for(uint8_t i=0;i<length;i++)
	{
		extract = *data;
		for (char tempI = 8; tempI; tempI--) 
		{
			sum = (crc ^ extract) & 0x01;
			crc >>= 1;
			if (sum)
			crc ^= 0x8C;
		extract >>= 1;
	}
	data++;
	}
	return crc;
}

void acc_recv_clear()
{
    acc_resp[0] = 0;
    acc_resp[1] = 0;
}
//存在，有时候没返回的，不能每次都清除acc_resp[acc_n]
void acc_check_resp(uint8_t acc_n)
{
    //ACC1_ID0_PORT, ACC1_ID0_PIN
#if ACC_RECV
    GPIO_Module *port = acc_data[acc_n].port;
    uint16_t pin = acc_data[acc_n].pin;
    do
    {
        // acc_data[acc_opp].port->PBSC = acc_data[acc_opp].pin; // write 1
        // acc_data[acc_opp].port->PBC = acc_data[acc_opp].pin;  // write 0

        // uint8_t  io = gpio_read(acc_data[acc_n].port, acc_data[acc_n].pin);
        uint8_t io = READ_PIN(port, pin);
        if (io)
        {
            // count_hi++;
            // if (count_low > 0 && count_low < 3)
            // {
            if (count_low > 0)
            {
                acc_recv[data_index++] = count_low;
                count_timeout = 50;
                if (data_index >= sizeof(acc_recv))
                    break;
            }
            //     if (data_index >= sizeof(acc_recv))
            //         break;
            // }
            // else if (count_low < 6)
            // {
            //     acc_recv[data_index++] = count_low;
            //     count_timeout = 50;
            //     if (data_index >= sizeof(acc_recv))
            //         break;
            // }
            // else
            // {

            // }
            count_low = 0;
        }
        else
        {
            count_low++;
            // acc_data[acc_opp].port->PBSC = acc_data[acc_opp].pin; // write 1
            // acc_data[acc_opp].port->PBC = acc_data[acc_opp].pin;  // write 0
        }
    } while (count_timeout--);

    if (data_index)
    {
        data_index--;

        uint8_t byte_index = 0;
        uint8_t byte_index_old = 0;
        uint8_t bit_index;

        memset(acc_8bit_recv, 0, sizeof(acc_8bit_recv));
        for (uint8_t i = 0; i < data_index+1; i++)
        {
            byte_index = i / 8;
            bit_index = i % 8;
            acc_8bit_recv[byte_index] = (acc_8bit_recv[byte_index] >> 1) | (acc_recv[i] < 4 ? 0x80 : 0);
            // if (byte_index != byte_index_old)
            // {
            //     byte_index_old = byte_index;
            //     DEBUG_LOG(" [%d]\n", byte_index);
            // }
            // DEBUG_LOG("%d ", acc_recv[i]);
        }
        // if (data_index)
        //     DEBUG_LOG("\n");

        // for (uint8_t i = 0; i < byte_index + 1; i++)
        // {
        //     DEBUG_LOG("[acc-8[%d]:%02x]\n", i, acc_8bit_recv[i]);
        // }
        if (acc_8bit_recv[0] == 0x75)
        {
            uint8_t crc = get_crc8(acc_8bit_recv, 7);
            if (crc == acc_8bit_recv[7])
            {                
                if(check_uart_line_pass_id(&acc_8bit_recv[1]))
                {
                    is_data_usb[acc_n] = 2;
                }            
                else
                {
                    is_data_usb[acc_n] = 1;
                }
            }


            if (is_data_usb[acc_n])
            {
                _is_acc_check_done = 1;
                // DEBUG_LOG(" [acc- done: %d]\n", is_data_usb[acc_n]);
            }

        }

        if (byte_index)
        {
            acc_resp[acc_n] = 1;
        }
    }

    // if (is_chg_in() == 0)
    // {
    //     is_data_usb = 0;
    // }
#else
    acc_resp[acc_n] = 0;
    acc_set_input(acc_n);
    uint8_t count = 0;
    uint8_t count_change = 0;
    uint8_t resp_old = 1;
    while (count++ < 20)
    {
        uint8_t  resp = gpio_read(acc_data[acc_n].port, acc_data[acc_n].pin);
        delay_10us(1);
        if(resp != resp_old)
        {
            resp_old = resp;
            count_change ++;
        }
    }
    DEBUG_LOG("[acc-%d:%d]\n",acc_n==0?1:2,count_change);
    if(count_change >= 2)
        acc_resp[acc_n] = 1;
#endif
}

void acc_dis(uint8_t acc_n)
{
    GPIO_InitType GPIO_InitStructure;
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = acc_data[acc_n].pin;
#if USE_ACC_INPUT
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;//所有端口都有外部中断能力，可以在 EXTI 模块中配置, 端口必须配置成输入模式
#else
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
#endif
    GPIO_InitPeripheral(acc_data[acc_n].port, &GPIO_InitStructure);   
}

void acc1_dis(void)
{
    acc_check_resp(0);
    acc_dis(0);
    // GPIO_InitType GPIO_InitStructure;
    // GPIO_InitStruct(&GPIO_InitStructure);
    // GPIO_InitStructure.Pin        = ACC1_ID0_PIN;
    // GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    // GPIO_InitPeripheral(ACC1_ID0_PORT, &GPIO_InitStructure);
}

uint8_t get_acc_resp()
{
    if(acc_resp[0] && acc_resp[1])
    {
        
    }
    else if(acc_resp[0])
    {
        return 1;
    }
    else if(acc_resp[1])
    {
        return 2;
    }
    return 0;
}

void usb_port_en()
{    
    GPIO_InitType GPIO_InitStructure;
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = COMP_REF_DAC_PIN;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(COMP_REF_DAC_PORT, &GPIO_InitStructure);
}

void set_usb_port(uint8_t on_off)
{    
    _set_gpio(COMP_REF_DAC_PORT, COMP_REF_DAC_PIN, on_off);
}

void usb_port_dis()
{    
    GPIO_InitType GPIO_InitStructure;
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = COMP_REF_DAC_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    GPIO_InitPeripheral(COMP_REF_DAC_PORT, &GPIO_InitStructure); 
}




void acc2_dis(void)
{
    acc_check_resp(1);
    acc_dis(1);
    // GPIO_InitType GPIO_InitStructure;
    // GPIO_InitStruct(&GPIO_InitStructure);
    // GPIO_InitStructure.Pin        = ACC2_ID1_PIN;
    // GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    // GPIO_InitPeripheral(ACC2_ID1_PORT, &GPIO_InitStructure);   
}

#if SLEEP_DET_BUDS_WAIT_ADC_LONG_PULL_UP
void io_cricket_pull(void)
{
    GPIO_InitType GPIO_InitStructure;
    GPIO_InitStructure.Pin        = IO_CRICKET_PIN;//IO_CRICKET
    // GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_Pull_Up;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(IO_CRICKET_PORT, &GPIO_InitStructure);
    gpio_off(IO_CRICKET_PORT,IO_CRICKET_PIN);
}
#endif

void io_cricket_en(void)
{
    GPIO_InitType GPIO_InitStructure;
    GPIO_InitStructure.Pin        = IO_CRICKET_PIN;//IO_CRICKET
    GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(IO_CRICKET_PORT, &GPIO_InitStructure);
    gpio_off(IO_CRICKET_PORT,IO_CRICKET_PIN);
}


void io_cricket_dis(void)
{
    GPIO_InitType GPIO_InitStructure;
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = IO_CRICKET_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    GPIO_InitPeripheral(IO_CRICKET_PORT, &GPIO_InitStructure);  
}


void bud_en_left_right_en(void)
{    
    GPIO_InitType GPIO_InitStructure;
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BUD_EN_LEFT_RIGHT_PIN;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    // GPIO_InitStructure.GPIO_Pull    = GPIO_Pull_Up;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(BUD_EN_LEFT_RIGHT_PORT, &GPIO_InitStructure);
    gpio_on(BUD_EN_LEFT_RIGHT_PORT, BUD_EN_LEFT_RIGHT_PIN);
}


void bud_en_left_right_dis(void)
{    
    GPIO_InitType GPIO_InitStructure;
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BUD_EN_LEFT_RIGHT_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    GPIO_InitPeripheral(BUD_EN_LEFT_RIGHT_PORT, &GPIO_InitStructure);  
}


// #if USE_NEW_BORAD
//on_off：1左 --0V
void set_bud_en_left_right(uint8_t on_off) //低：左（芯片B0-A）
{
#if LR_REVERSE
#else
    on_off=on_off>0?0:1;
#endif
    _set_gpio(BUD_EN_LEFT_RIGHT_PORT, BUD_EN_LEFT_RIGHT_PIN, on_off);
}
// #endif

void led_en(void)//TODO
{
    GPIO_InitType GPIO_InitStructure;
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
}


void led_dis(void)
{
    GPIO_InitType GPIO_InitStructure;
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = LED_RED_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    GPIO_InitPeripheral(LED_RED_PORT, &GPIO_InitStructure);
    gpio_off(LED_RED_PORT,LED_RED_PIN);
    
    GPIO_InitStructure.Pin        = LED_BLUE_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    GPIO_InitPeripheral(LED_BLUE_PORT, &GPIO_InitStructure);
    gpio_off(LED_BLUE_PORT,LED_BLUE_PIN);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = LED_GREEN_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    GPIO_InitPeripheral(LED_GREEN_PORT, &GPIO_InitStructure);
    gpio_off(LED_GREEN_PORT,LED_GREEN_PIN);
}


void debug_uart_dis(void)
{
    GPIO_InitType GPIO_InitStructure;
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = TRI_UART1_TX_PIN;//串口TRI  debug
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    GPIO_InitPeripheral(TRI_UART1_TX_PORT, &GPIO_InitStructure);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = TRI_UART1_RX_PIN;//串口TRI
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    GPIO_InitPeripheral(TRI_UART1_RX_PORT, &GPIO_InitStructure);
}

void mcu2bud_uart_dis(void)
{
    GPIO_InitType GPIO_InitStructure;
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = UART_MCU2BUD_PIN;//串口 
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    GPIO_InitPeripheral(UART_MCU2BUD_PORT, &GPIO_InitStructure);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = UART_BUD2MCU_PIN;//串口 
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    GPIO_InitPeripheral(UART_BUD2MCU_PORT, &GPIO_InitStructure);
}


// void gpio_test(void)
// {
//     while(1)
//     {
// //        while(1)
// //        {
// //            ACC1_ID0_PORT->POD ^= ACC1_ID0_PIN;// 6条指令，200ns+175ns周期 2.667MHz
// //        }
// //        gpio_toggle(ACC1_ID0_PORT,ACC1_ID0_PIN);
// //        if(GPIO_ReadInputDataBit(BUD_DET_RET_LEFT_PORT,BUD_DET_RET_LEFT_PIN))
// //        {
// //            //gpio_on(ACC1_ID0_PORT,ACC1_ID0_PIN);//B5 LED3 GREEN
// //            GPIO_WriteBit(ACC1_ID0_PORT,ACC1_ID0_PIN,1);
// //        }
// //        else
// //        {
// //            //gpio_off(ACC1_ID0_PORT,ACC1_ID0_PIN);
// //            GPIO_WriteBit(ACC1_ID0_PORT,ACC1_ID0_PIN,0);
// //        }       
//         PWR_EnterSTOP2Mode(PWR_STOPENTRY_WFI,PWR_CTRL3_RAM1RET|PWR_CTRL3_RAM2RET);
//         lightning_en_cmd(ACC1_ID0_PORT,ACC1_ID0_PIN);
//         lightning_en_cmd(ACC2_ID1_PORT,ACC2_ID1_PIN);
//         delay_ms(10);
//     }
// }
