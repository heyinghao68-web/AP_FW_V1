
#include "app_case_sleep.h"
#include "app_includes.h"


uint8_t cmd_rx_buffer[1024];

void rtc_init_500ms()
{
    DEBUG_LOG("\n[rtc_init_500ms]\n");
    // RTC_init_1(1250);//重新计时 --中断后关闭
    RTC_init_1(5000);//重新计时 --中断后关闭
}


void rtc_init_30s()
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



void case_sleep(void)
{
#if USE_NEW_BORAD
    COMP_DeInit();
      
    //这是开发板上使用的--低电平驱动
    gpio_on(LED_RED_PORT, LED_RED_PIN);//test
    gpio_on(LED_BLUE_PORT, LED_BLUE_PIN);//test
    gpio_on(LED_GREEN_PORT, LED_GREEN_PIN);//test  
#endif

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
    set_boost_en(BUD_ID_LFET,0);
    set_boost_en(BUD_ID_RIGHT,0);
    set_prechg(BUD_ID_LFET,0);
    set_prechg(BUD_ID_RIGHT,0);
    set_bud_en(BUD_ID_LFET,0);
    set_bud_en(BUD_ID_RIGHT,0);
    // set_chg_disable(0);
    set_boost(1);
    set_ldo(0);


#if USE_NEW_BORAD == 0
    set_ldo(1); //霍尔需要电源
#endif


    gpio_sleep();//降低功耗

    // rtc_init_by_mode();
    //-----------------------------------
    //  进入休眠
    //-----------------------------------
    PWR_EnterSTOP2Mode(PWR_STOPENTRY_WFI,PWR_CTRL3_RAM1RET|PWR_CTRL3_RAM2RET);//STOP2 自动关闭休眠模块


    //开启耳机中断

    // gpio_init();
    uart_debug_init();
#if USE_NEW_BORAD
    uart_budLR_init();
#else
    uart_budL_init();
    uart_budR_init();
#endif

#if USE_NEW_BORAD
    COM_GPIO_Configuration();
#endif

    DEBUG_LOG("\n[wakeup !]\n");

    ldo_en();
    boost_en();
    // bat_charge_en();
    bud_boost_left_en();
    bud_boost_right_en();
    bud_prechg_left_en();
    bud_prechg_right_en();
    bud_uart_left_en();
    bud_uart_right_en();

    //设置GP0
    GPIO_InitType GPIO_InitStructure;
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = GP0_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
    GPIO_InitPeripheral(GP0_PORT, &GPIO_InitStructure);
    
    set_ldo(0);
    set_boost(0);
    set_boost_en(BUD_ID_LFET, 0);
    set_boost_en(BUD_ID_RIGHT, 0);
    set_prechg(BUD_ID_LFET, 0);
    set_prechg(BUD_ID_RIGHT, 0);

    // BudDetectExtiInit();

    adc_init();

    // TIM6_Configuration();
    TIM7_Configuration();
    TIM2_Configuration();
}

//------------------------------------------
//定时-唤醒 --检测耳机在盒
//按键-唤醒 --回到关机模式（延时进入sleep）
void app_sleep_mode_handle()
{
    power_mode_t mode = get_power_mode();
    switch (mode)
    {
    case POWER_MODE_NORAL:
        // sleep_count = 0;
        break;
    case POWER_MODE_SLEEP:
        if (is_usb_power_supply() == 1 || is_case_charging() == 1) // 无线充电或有线插入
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
            if (event.key || event.lid || event.con || event.chg)
            {
                DEBUG_LOG("\n[key --wakeup]\n");
                set_power_mode(POWER_MODE_NORAL);
            }
        }
        break;
    }
    _debug_power_mode(mode);
}

void app_sleep_reset()
{
    set_power_mode(POWER_MODE_NORAL);
}
