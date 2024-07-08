
#include "app_case_sleep.h"
#include "app_includes.h"


uint8_t cmd_rx_buffer[1024];

void rtc_init_500ms(void)
{
    DEBUG_LOG("\n[rtc_init_500ms]\n");
    // RTC_init_1(1250);//重新计时 --中断后关闭
    RTC_init_1(5000);//重新计时 --中断后关闭
}


void rtc_init_30s(void)
{
    DEBUG_LOG("\n[rtc_init_30s]\n");
    RTC_init_1(25000);//重新计时 --中断后关闭
}


void _debug_power_mode(uint8_t _value)
{
    const char *_s[] = {
    "POWER_MODE_NORAL",
    "POWER_MODE_SLEEP",
    "POWER_MODE_TIMER_WAKEUP",
    };

    static uint8_t _old = -1;
    if (_value != _old )//变化/间隔显示
    {
        _old = _value;
        DEBUG_LOG("\n[%s]\n", _s[_old]);
    }
}

void gpio_sleep(void)
{
    GPIO_InitType GPIO_InitStructure;//SWD要设置好
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Analog;
    uint16_t Pin = GPIO_InitStructure.Pin;
    GPIO_InitStructure.Pin &= ~LID_DETECT_PIN;  // 排除 LID
    // GPIO_InitStructure.Pin &= ~DEAD_CASE_L_PIN; // 排除 LDO //output --200ua
    GPIO_InitStructure.Pin &= ~CHG_PG_L_PIN;    // 排除 CHG_PG_L

#if DEBUG_IN_SLEEP  
    GPIO_InitStructure.Pin &= ~SWD_DATA_MCU_PIN; //排除 LDO
    GPIO_InitStructure.Pin &= ~SWD_CLOCK_MCU_PIN; //排除 
#endif
    GPIO_InitPeripheral(GPIOA, &GPIO_InitStructure);

    GPIO_InitStructure.Pin = Pin;
    GPIO_InitStructure.Pin &= ~CON_DET_MCU_PIN;    // 排除 CON_DET_MCU_PIN
    GPIO_InitPeripheral(GPIOB, &GPIO_InitStructure);

    GPIO_InitStructure.Pin = Pin;
    GPIO_InitStructure.Pin &= ~BUTTON_PIN; //排除 KEY
    GPIO_InitPeripheral(GPIOC, &GPIO_InitStructure);

    GPIO_InitStructure.Pin = Pin;
    GPIO_InitPeripheral(GPIOD, &GPIO_InitStructure);


    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = TRI_UART1_TX_PIN;//串口TRI
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    GPIO_InitPeripheral(TRI_UART1_TX_PORT, &GPIO_InitStructure);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = TRI_UART1_RX_PIN;//串口TRI
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    GPIO_InitPeripheral(TRI_UART1_RX_PORT, &GPIO_InitStructure);
    
#if USE_NEW_BORAD
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = UART_MCU2BUD_PIN;//串口 
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    GPIO_InitPeripheral(UART_MCU2BUD_PORT, &GPIO_InitStructure);
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = UART_BUD2MCU_PIN;//串口 
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    GPIO_InitPeripheral(UART_BUD2MCU_PORT, &GPIO_InitStructure);
#else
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
#endif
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


void case_sleep(void)
{
// #if USE_NEW_BORAD
    COMP_DeInit();
      
// #endif

    //禁止全部中断
    EXTI_DeInit();
    //开启有唤醒中断
    KeyInputExtiInit(BUTTON_PORT,BUTTON_PIN);
    Lid_detect_ExtiInit(LID_DETECT_PORT, LID_DETECT_PIN);
    ChargePlugExtiInit(CHG_PG_L_PORT, CHG_PG_L_PIN);//test
    ConDetMcuExtiInit(CON_DET_MCU_PORT, CON_DET_MCU_PIN);

//----------------------------
#if DEBUG_IN_SLEEP
    DBG_ConfigPeriph(DBG_STOP, ENABLE);
#endif
    // rtc_init_500ms();
    rtc_init_30s();

    DEBUG_LOG("\n[enter sleep !]\n");
//----------------------------

    adc_deinit();

#if USE_NEW_BORAD 
    USART_DeInit(USART_budLR);
#else
    USART_DeInit(USART_budL);
    USART_DeInit(USART_budR);
#endif


#if USE_LPUART
    LPUART_DeInit();
#else
    USART_DeInit(USART_debug);
#endif


    // set_boost_en(BUD_ID_LFET,0);
    // set_boost_en(BUD_ID_RIGHT,0);
    // set_io_cricket(0);
    // set_bud_en_left_right(0);
    // // set_prechg(BUD_ID_LFET,0);
    // // set_prechg(BUD_ID_RIGHT,0);
    // // set_bud_en(BUD_ID_LFET,0);
    // // set_bud_en(BUD_ID_RIGHT,0);
    // // set_chg_disable(0);
    // set_boost(0);
    // set_ldo(0);


    //休眠开启充电
    if(get_bud_en_charge(BUD_ID_LFET) || get_bud_en_charge(BUD_ID_RIGHT))
    {
        set_boost(1);
        set_boost_en(BUD_ID_LFET,get_bud_en_charge(BUD_ID_LFET));
        set_boost_en(BUD_ID_LFET,get_bud_en_charge(BUD_ID_RIGHT));
    }


#if USE_NEW_BORAD == 0
    set_ldo(1); //霍尔需要电源
#endif


    gpio_sleep();//降低功耗

    // gpio_all_pin_analog();//test


    // rtc_init_by_mode();
    //-----------------------------------
    //  进入休眠
    //-----------------------------------
    PWR_EnterSTOP2Mode(PWR_STOPENTRY_WFI,PWR_CTRL3_RAM1RET|PWR_CTRL3_RAM2RET);//STOP2 自动关闭休眠模块


    //开启耳机中断

    // gpio_init();
    uart_debug_init();
// #if USE_NEW_BORAD
    uart_budLR_init();
// #else
//     uart_budL_init();
//     uart_budR_init();
// #endif

// #if USE_NEW_BORAD
//     // COM_GPIO_Configuration();
// #endif
    RCC_MCO_output_init();//设置MCO -不耗电 --休眠后会失效

    DEBUG_LOG("\n[wakeup !]\n");


    // ldo_en();
    // boost_en();
    // bud_boost_left_en();
    // bud_boost_right_en();
    // io_cricket_en();

    // set_ldo(0);
    // set_boost(0);
    // set_boost_en(BUD_ID_LFET, 0);
    // set_boost_en(BUD_ID_RIGHT, 0);
    // set_io_cricket(0);

    // //
    // app_bud_data_init(BUD_ID_LFET);
    // app_bud_data_init(BUD_ID_RIGHT);
    app_bud_init();

    gpio_init();

    test_io();
    // //设置GP0
    // GPIO_InitType GPIO_InitStructure;

    // GPIO_InitStruct(&GPIO_InitStructure);
    // GPIO_InitStructure.Pin        = GP0_PIN;//GP0
    // GPIO_InitStructure.GPIO_Pull  = GPIO_Pull_Down;
    // GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    // GPIO_InitPeripheral(GP0_PORT, &GPIO_InitStructure);

    // GPIO_InitStruct(&GPIO_InitStructure);
    // GPIO_InitStructure.Pin        = FAULT_L_OUT_PIN;//FAULT_L_OUT
    // GPIO_InitStructure.GPIO_Pull  = GPIO_Pull_Up;
    // GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    // GPIO_InitPeripheral(FAULT_L_OUT_PORT, &GPIO_InitStructure);

    // GPIO_InitStruct(&GPIO_InitStructure);
    // GPIO_InitStructure.Pin        = FAULT_R_OUT_PIN;//FAULT_L_OUT
    // GPIO_InitStructure.GPIO_Pull  = GPIO_Pull_Up;
    // GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    // GPIO_InitPeripheral(FAULT_R_OUT_PORT, &GPIO_InitStructure);


    // adc_init();

    // TIM6_Configuration();
    // TIM7_Configuration();
    TIM2_Configuration();
}

//------------------------------------------
//定时-唤醒 --检测耳机在盒
//按键-唤醒 --回到关机模式（延时进入sleep）
void app_sleep_mode_handle(void)
{
    power_mode_t mode = get_power_mode();
    switch (mode)
    {
    case POWER_MODE_NORAL:
        // sleep_count = 0;
        if(get_case_bat_level() == BAT_EMPTY)
        {
            DEBUG_LOG("[LOW-POWER !]\n");
            set_power_mode(POWER_MODE_SLEEP);
        }
        break;
    case POWER_MODE_SLEEP:
        if (is_case_power_supply() == 1 || is_case_charging() == 1) // 无线充电或有线插入
        {
            set_power_mode(POWER_MODE_NORAL);
            break;
        }

        app_uart_buds_sleep();

        //--------------------------
        //  休眠
        //--------------------------
        case_sleep();

        if (event.rtc_timer_event == 1)
        {
            set_power_mode(POWER_MODE_TIMER_WAKEUP);
        }
        else
        {
            if(is_key_press() || is_lid_open() || is_case_power_supply())
            {
                DEBUG_LOG ("[key:%d,lid:%d,con:%d,chg:%d -]\n",is_key_press(), is_lid_open(), is_con_in(), is_chg_in());
                DEBUG_LOG("\n[wakeup]\n");
                set_power_mode(POWER_MODE_NORAL);                
            }
        }
        break;
    }
    _debug_power_mode(mode);
}

void app_sleep_reset(void)
{
    set_power_mode(POWER_MODE_NORAL);
}


//验证最低功耗--2.4ua
void sleep_test1(void)
{
    RCC_ConfigLse(RCC_LSE_DISABLE, 0x28); // disable LSI, PC14 PC15 as GPIO  //外部晶振
    RCC_ConfigHse(RCC_HSE_DISABLE);       // disable LSI, PD14 PD15 as GPIO //外部晶振
    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOA, ENABLE);
    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOB, ENABLE);
    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOC, ENABLE);
    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOD, ENABLE);

    //void gpio_all_pin_analog(void);
    delay_ms(1000);
    delay_ms(1000);
    delay_ms(1000);
    gpio_all_pin_analog();
    PWR_EnterSTOP2Mode(PWR_STOPENTRY_WFI, PWR_CTRL3_RAM1RET | PWR_CTRL3_RAM2RET); // STOP2 自动关闭休眠模块
}

