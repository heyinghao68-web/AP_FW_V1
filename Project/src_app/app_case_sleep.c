
#include "app_case_sleep.h"
#include "app_includes.h"


uint8_t cmd_rx_buffer[1024];

void rtc_init_500ms(void)
{
    DEBUG_LOG("\n[rtc_init_500ms]\n");
    RTC_init_1(300);//重新计时 --中断后关闭  //300ms
    // RTC_init_1(500);//重新计时 --中断后关闭  //300ms
    // RTC_init_1(1250);//重新计时 --中断后关闭
    // RTC_init_1(5000);//重新计时 --中断后关闭
}


void rtc_init_30s(void)
{
    DEBUG_LOG("\n[rtc_init_30s]\n");
#if TEST_SLEEP_SHORT
    RTC_init_1(25000); // 重新计时 --中断后关闭
#else
    // RTC_init_1(65500); // 重新计时 --中断后关闭
    RTC_init_1(61000); // 重新计时 --中断后关闭  需要短于26s
#endif
}

void _debug_power_mode(uint8_t _value)
{
    const char *_s[] = {
    "POWER_MODE_NORAL",
    "POWER_MODE_LOW_POWER",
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
    GPIO_InitStructure.Pin &= ~SWD_DATA_MCU_PIN; //排除 JLINK
    GPIO_InitStructure.Pin &= ~SWD_CLOCK_MCU_PIN; //排除 
#endif
    GPIO_InitPeripheral(GPIOA, &GPIO_InitStructure);
    //-------------------------------------------------

    GPIO_InitStructure.Pin = Pin;
    GPIO_InitStructure.Pin &= ~CON_DET_MCU_PIN;    // 排除 CON_DET_MCU_PIN
#if USE_GF_P1

#if USE_GP0
    GPIO_InitStructure.Pin &= ~GP0_PIN;    // 排除 GP0_PIN
#else
    GPIO_InitStructure.Pin &= ~GP1_PIN;    // 排除 GP0_PIN
#endif

#if IIC_LOW_WHEN_SLEEP
    GPIO_InitStructure.Pin &= ~GPIO_PIN_6;    // 排除 IIC
    GPIO_InitStructure.Pin &= ~GPIO_PIN_7;    // 排除 IIC
#endif

#endif
    // GPIO_InitStructure.Pin &= ~CHG_CHARGING_L_PIN;    // 排除 GP0_PIN
    GPIO_InitPeripheral(GPIOB, &GPIO_InitStructure);
    //-------------------------------------------------
    

    GPIO_InitStructure.Pin = Pin;
    GPIO_InitStructure.Pin &= ~BUTTON_PIN; //排除 KEY
#if USE_ACC_INPUT
    // GPIO_InitStructure.Pin &= ~ACC1_ID0_PIN;  // 排除 ACC1
    // GPIO_InitStructure.Pin &= ~ACC2_ID1_PIN;  // 排除 ACC2
#endif
    GPIO_InitPeripheral(GPIOC, &GPIO_InitStructure);

    //-------------------------------------------------

    GPIO_InitStructure.Pin = Pin;
    // GPIO_InitStructure.Pin &= ~DEAD_CASE_L_PIN;    // 排除 GP0_PIN --可以使ldo为0，但是scl/sck拉高，导致漏电
    GPIO_InitPeripheral(GPIOD, &GPIO_InitStructure);
    //-------------------------------------------------


    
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


uint8_t is_gen1_before_sleep = 0;
void case_sleep(uint8_t is_short)
{
#if TWO_IWDG_TIMER
    IWDG_Init();
#else
#endif
// #if USE_NEW_BORAD
    COMP_DeInit();
      
// #endif
    // TIM_DeInit(TIM2);

#if TODO_TEST
    led_display_off();
    led_clear();
    set_wire_less_charge_mode(0);
#endif
    led_timer_off();

#if USE_GF_P1
#if SC7A20_EN_CLOSE_DOULBLE_CLICK
#if SC7A20_EN_CLOSE_IN_SLEEP
    ldo_en();
    set_ldo(1);
    delay_ms(10);
    SCA20_stop();//可能影响功耗，能降下就不用
    // delay_ms(2);
    set_ldo(0);
#else
#endif
#endif
    ldo_en();
    set_ldo(0);
    SC7A20_dis();
#endif


#if _TEST_5
    adc_deinit();
#endif

    //禁止全部中断
    EXTI_DeInit();
    //开启有唤醒中断
    KeyInputExtiInit(BUTTON_PORT,BUTTON_PIN);
    Lid_detect_ExtiInit(LID_DETECT_PORT, LID_DETECT_PIN);
    ChargePlugExtiInit(CHG_PG_L_PORT, CHG_PG_L_PIN);//test
    ConDetMcuExtiInit(CON_DET_MCU_PORT, CON_DET_MCU_PIN);

#if USE_GF_P1

#if USE_GP0
    Gp0ExtiInit(GP0_PORT, GP0_PIN);
#else
    Gp1ExtiInit(GP1_PORT, GP1_PIN);
#endif

#endif
    // Gp0ExtiInit(CHG_CHARGING_L_PORT, CHG_CHARGING_L_PIN);
//----------------------------
#if DEBUG_IN_SLEEP
    DBG_ConfigPeriph(DBG_STOP, ENABLE);
#endif



    if (is_short)
        rtc_init_500ms();
    else
        rtc_init_30s();

    DEBUG_LOG("\n[enter sleep !]\n");
//----------------------------
#if _TEST_5
#else
    adc_deinit();
#endif

    // USART_DeInit(USART_budLR);
    uart_debug_close();

#if USE_LPUART
    LPUART_DeInit();
#else
    // USART_DeInit(USART_debug);
    uart_debug_close();
#endif



#if USE_NEW_BORAD == 0
    set_ldo(1); //霍尔需要电源
#endif
    set_boost_en(BUD_ID_LFET,0); 
    set_boost_en(BUD_ID_RIGHT,0); 
    set_boost(0); 

#if IIC_LOW_WHEN_SLEEP
    SC7A20_low();
#endif

    gpio_sleep();//降低功耗

    //休眠开启充电
    // if(get_bud_en_charge(BUD_ID_LFET) || get_bud_en_charge(BUD_ID_RIGHT))
    // {
    //     boost_en();
    //     bud_boost_left_en();
    //     bud_boost_right_en();

    //     set_boost(1);
    //     set_boost_en(BUD_ID_LFET,get_bud_en_charge(BUD_ID_LFET));
    //     set_boost_en(BUD_ID_RIGHT,get_bud_en_charge(BUD_ID_RIGHT));
    // }

    IWDG_ReloadKey();
    event.rtc_timer_event = 0;
    //-----------------------------------
    //  进入休眠
    //-----------------------------------
    PWR_EnterSTOP2Mode(PWR_STOPENTRY_WFI,PWR_CTRL3_RAM1RET|PWR_CTRL3_RAM2RET);//STOP2 自动关闭休眠模块
    RTC_EnableWakeUp(DISABLE);
    RTC_DeInit();


    //开启耳机中断
    uart_debug_init();
    uart_budLR_init();
    RCC_MCO_output_init();//设置MCO -不耗电 --休眠后会失效

    DEBUG_LOG("\n[wakeup !]\n");

    app_bud_init();
    gpio_init();

    // timer_clear_bat_adc_prechg();
    // timer_start_bat_adc_prechg();
    // set_ldo(1);
    // set_boost(1);
    // set_boost_en(BUD_ID_LFET, 1);
    // set_boost_en(BUD_ID_RIGHT, 1);
    IWDG_ReloadKey();

    TIM2_Configuration();
    timer5_Configuration();
    timer9_init_led_pwm();
}

uint8_t app_sleep_check(uint8_t bud)
{
    //不在盒
    if(app_bud_is_inbox(bud) == 0)
    {
        return 1;
    }
    else
    {
        //在盒

        //没通讯 - 考虑耳机没电 --预充时间不定
        if(bud_uart_is_connect(bud) == 0)
        {
            // return 2;
        }
        else
        {
            // 充满
            if (is_bud_bat_full(bud))
            {
                return 1;
            }
        }
    }
    return 0;
}

void read_bat_adc_step1(void)
{
    ad_battery_div_en();
    set_ad_battery_div_en(1);
}

void read_bat_adc_step2(void)
{
    adc_init(); // 800ua
    update_case_soc();
    set_ad_battery_div_en(0);
    Reference_Voltage_Switch(ADC_REFENCE_Volt_VREF); // 降低功耗
    adc_deinit();
}


uint8_t is_full;
led_rgb_ch_t rgb;
uint16_t timer;
void led_save_before_sleep()
{
    update_level();
    is_full = is_levels_full();
    rgb = is_full ? RGB_CH_G : RGB_CH_R;
    timer = LED_DISPLAY_TIME_10S;
    // buds_match_t match = get_bud_mac_match();
    // ver_compare_t ver = get_ver_compare();
}

void led_restore_after_sleep()
{
    led_set_next(rgb, timer);
}


#if SUPPORT_P2_TEST
extern u8 last_cmd_sleep[];
#endif

//---------------------------------------
// 深度睡眠计时
// uint8_t enter_deep_sleep_timer = 0;
#if CASE_SLEEP_VERY_LONG
uint32_t enter_deep_sleep_count = 0;
uint32_t enter_deep_sleep_count_max = 20;
#else
uint16_t enter_deep_sleep_count = 0;
uint16_t enter_deep_sleep_count_max = 20;
#endif
//------------------------------------------
//定时-唤醒 --检测耳机在盒
//按键-唤醒 --回到关机模式（延时进入sleep）
void app_sleep_mode_handle(void)
{
    power_mode_t mode = get_power_mode();

// delay_ms(3000);
// ldo_en();
// set_ldo(1);
// case_sleep(0);

    switch (mode)
    {
    case POWER_MODE_NORAL:
        // sleep_count = 0;

        //在低电量时候（关盖....），直接进入低功耗
        if (                    // is_case_power_supply() == 0 &&
            is_chg_in() == 0 && //
            is_case_charging() == 0 &&
            is_key_press() == 0 &&
            is_lid_open() == 0)
        {
            if(get_case_bat_level() == BAT_EMPTY)
            {
                DEBUG_LOG("[LOW-POWER !]\n");
                set_power_mode(POWER_MODE_SLEEP);
            }
        }


        // 关盖时间到
        if(event.lid_close_timeout)
        {
            event.lid_close_timeout = 0;
            //同时不在盒
            //耳机在盒且充满
            
            if(app_sleep_check(BUD_ID_LFET) && app_sleep_check(BUD_ID_RIGHT))
            {
                set_power_mode(POWER_MODE_SLEEP);
            }
            // if ((app_bud_is_inbox(BUD_ID_LFET)==0 && app_bud_is_inbox(BUD_ID_RIGHT) == 0)|| 
            //     ((app_bud_is_inbox(BUD_ID_LFET) && is_bud_bat_full(BUD_ID_LFET)) &&
            //     (app_bud_is_inbox(BUD_ID_RIGHT) && is_bud_bat_full(BUD_ID_RIGHT))))
            // {
            //     set_power_mode(POWER_MODE_SLEEP);
            //     // set_power_mode(POWER_MODE_LOW_POWER);
            // }
        }
        // enter_deep_sleep_timer = 0;

        if(is_cmd_state())
        {
            if(get_case_bat_level() != BAT_EMPTY)
            {
                set_power_mode(POWER_MODE_NORAL);
            }
        }

        if(is_fw_upgrate())
        {
            if (get_case_bat_level() != BAT_EMPTY)
            {
                set_power_mode(POWER_MODE_NORAL);
            }
        }
        break;

    case POWER_MODE_SLEEP:
#if USE_GP0
        DEBUG_LOG("[key:%d,lid:%d,con:%d,chg:%d,gp0:%d --]\n", is_key_press(), is_lid_open(), is_con_in(), is_chg_in(), get_gp0_inir());
#else
        DEBUG_LOG("[key:%d,lid:%d,con:%d,chg:%d,gp0:%d --]\n", is_key_press(), is_lid_open(), is_con_in(), is_chg_in(), get_gp1_inir());
#endif
        if (//is_case_power_supply() == 1 || // 有线插入
        is_chg_in() == 1 ||// 有线插入
        is_case_charging() == 1 ||     // 无线充电
        is_case_charge_full() == 1 ||     // 无线充电在座上
        is_key_press() == 1 ||         // 按键按下
        is_lid_open() == 1          // 盖子开启
        )
        {
            // DEBUG_LOG("[key:%d,lid:%d,con:%d,chg:%d,gp0:%d --]\n", is_key_press(), is_lid_open(), is_con_in(), is_chg_in());
            set_power_mode(POWER_MODE_NORAL);
#if USE_WAKEUP_DELAY
            app_case_wakeup_delay();
#endif

            break;
        }

        if(is_bud_ver_diff() )
        {
            set_power_mode(POWER_MODE_NORAL);
#if USE_WAKEUP_DELAY
            app_case_wakeup_delay();
#endif
            DEBUG_LOG ("[DFU lis_bud_ver_diff]\n");
            break;            
        }

        bat_level_t level = get_case_bat_level();
        if (level != BAT_EMPTY)//低电量
        {
            //耳机需要充电，不用休眠
            if(bud_uart_is_connect(BUD_ID_LFET) && is_bud_bat_full(BUD_ID_LFET)==0)
            {
                DEBUG_LOG ("[left charge]\n");
                set_power_mode(POWER_MODE_NORAL);
                break;
            }
            if(bud_uart_is_connect(BUD_ID_RIGHT) && is_bud_bat_full(BUD_ID_RIGHT)==0)
            {
                DEBUG_LOG ("[right charge]\n");
                set_power_mode(POWER_MODE_NORAL);
                break;
            }
        }
        else
        {
            DEBUG_LOG("[low bat - sleep]\n");
        }

        factory_mode_auto();
#if SUPPORT_P2_SLEEP_WAKEUP
        app_keep_radio_off(BUD_ID_LFET);
        app_keep_radio_off(BUD_ID_RIGHT);
#endif


#if TEST_NO_SLEEP_SEND
#else
#if BUD_SLEEP_SUCESS
        buds_sleep_until_sucess();
#else
        app_uart_buds_sleep();
#endif
#endif

#if SUPPORT_P2_TEST
        last_cmd_sleep[BUD_ID_LFET] = 2;
        last_cmd_sleep[BUD_ID_RIGHT] = 2;
#endif

#if BUD_SLEEP_SUCESS_2//发送失败--不能进入休眠
    if (app_bud_is_inbox(BUD_ID_LFET) && bud_uart_is_connect(BUD_ID_LFET) == 0)
    {
        set_power_mode(POWER_MODE_NORAL);
        break;
    }
    if (app_bud_is_inbox(BUD_ID_RIGHT) && bud_uart_is_connect(BUD_ID_RIGHT) == 0)
    {
        set_power_mode(POWER_MODE_NORAL);
        break;
    }
#endif

#if SLEEP_DET_BUDS_WAIT
    if (app_bud_is_inbox(BUD_ID_LFET) || app_bud_is_inbox(BUD_ID_RIGHT))
    {
        set_boost_en(BUD_ID_LFET, 0);
        set_boost_en(BUD_ID_RIGHT, 0);
        set_boost(0);
        uint16_t count_1 = 3000 / 10;
        uint16_t count_2 = 0;
        uint8_t is_wake = 0;
#if SLEEP_DET_BUDS_WAIT_ADC_LONG_P1
        uint16_t count_3[2] = {0,0};
#endif

#if SLEEP_DET_BUDS_WAIT_ADC
        count_1 = 3000 / 100;
        uint16_t low_vol[2] = {4096, 4096};
        uint8_t is_zero = 0;

#if SLEEP_DET_BUDS_WAIT_ADC_LONG
        count_1 = 15000 / 100;
#endif

        adc_init_det_buds();

#if DELAY_CP
        delay_with_cp_1(600);
#else
        delay_ms(600);//过了前面的下降波形
#endif

#if SLEEP_DET_BUDS_WAIT_ADC_LONG_PULL_UP
        io_cricket_pull();
#endif
        while (count_1)
        {
            if(event.intr.lid || event.intr.key || event.intr.con)
            {
                is_wake = 1;
                break;
            }
            count_1--;
            IWDG_ReloadKey();
            __IO uint16_t left_adc = get_bud_det_adc_value(BUD_ID_LFET);
            __IO uint16_t right_adc = get_bud_det_adc_value(BUD_ID_RIGHT);
#if SLEEP_DET_BUDS_WAIT_ADC_LONG_PULL_UP
            #define _LOW_ADC_MIN 500 //有效低电位
            #define _LOW_ADC_MAX 3000
            if(is_cp_mode() == 0)
            {
                uint8_t is_over_l = left_adc>_LOW_ADC_MAX && left_adc<4000;
                uint8_t is_over_r = right_adc>_LOW_ADC_MAX && right_adc<4000;
                DEBUG_LOG("[bud sleep adc L:%04d,R:%04d] %s %s\r\n", left_adc, right_adc,is_over_l?"*":"",is_over_r?"*":"");
            }
#else
            DEBUG_LOG("[bud sleep adc L:%04d,R:%04d]\r\n", left_adc, right_adc);
#endif
            delay_ms(100);
            // if(low_vol[0] > left_adc)
            // {
            //     low_vol[0] = left_adc;
            // }
            // else if(left_adc > (low_vol[0]+200))
            // {
            //     is_wake = 1;
            //     break;
            // }

            // if(low_vol[1] > right_adc)
            // {
            //     low_vol[1] = right_adc;
            // }
            // else if(right_adc > (low_vol[0]+200))
            // {
            //     is_wake = 1;
            //     break;
            // }
#if SLEEP_DET_BUDS_WAIT_ADC_LONG
#if SLEEP_DET_BUDS_WAIT_ADC_LONG_P1
#if SLEEP_DET_BUDS_WAIT_ADC_LONG_PULL_UP
            if (((right_adc > _LOW_ADC_MIN && right_adc<_LOW_ADC_MAX) || app_bud_is_inbox(BUD_ID_RIGHT)==0)
             && ((left_adc > _LOW_ADC_MIN && left_adc<_LOW_ADC_MAX) || app_bud_is_inbox(BUD_ID_LFET)==0)) //  --不在盒..可能大于0
            {
                is_zero = 1;
                count_3[0]=0;
                count_3[1]=0;
            }
            if (is_zero == 1)
            {
                if (left_adc > _LOW_ADC_MAX && app_bud_is_inbox(BUD_ID_LFET))
                {
                    count_3[0]++;
                }
                if (right_adc > _LOW_ADC_MAX && app_bud_is_inbox(BUD_ID_RIGHT))
                {
                    count_3[1]++;
                }
#if TEST_SLEEP_DET_BUDS_WAIT_ADC_LONG_NO_WAKE
#else
                if(count_3[0]>=2 ||  count_3[1]>=2)
                {
                    DEBUG_LOG("[bud sleep detect hi !!]\n");
                    is_wake = 1;
                    break;
                }
#endif
            }
#else
            if ((right_adc == 0 || app_bud_is_inbox(BUD_ID_RIGHT)==0) && (left_adc == 0 || app_bud_is_inbox(BUD_ID_LFET)==0)) //  --不在盒..可能大于0
            {
                is_zero = 1;
                count_3[0]=0;
                count_3[1]=0;
            }

            uint8_t adc_min = 10;
#if SLEEP_DET_BUDS_WAIT_ADC_WHEN_LOW_BAT
            bat_level_t level = get_case_bat_level();
            if (level == BAT_EMPTY || level == BAT_LOW) // 低电量
            {
                adc_min = 5;
            }
#endif

            if (is_zero == 1)
            {
                if (left_adc > adc_min)
                {
                    count_3[0]++;
                }
                if (right_adc > adc_min)
                {
                    count_3[1]++;
                }
                if(count_3[0]>=2 ||  count_3[1]>=2)
                {
                    is_wake = 1;
                    break;
                }
            }
#endif

#else
            if (right_adc == 0 && left_adc == 0) // 为0后
            {
                is_zero = 1;
            }
            if (is_zero == 1)
            {
                if (right_adc > 50 || left_adc > 50)
                {
                    is_wake = 1;
                    break;
                }
            }
            if (count_1 == 1) // 最后一个，应该为0（可能一直不为0）
            {
                if (right_adc > 50 || left_adc > 50)
                {
                    is_wake = 1;
                    break;
                }
            }
#endif
#else
            if (right_adc == 0 && left_adc == 0)
            {
                break;
            }

            if (count_2++ > 20)
            {
                is_wake = 1;
                break;
            }
#endif
        }
#if SLEEP_DET_BUDS_WAIT_ADC_LONG_PULL_UP
        io_cricket_dis();
#endif
        DEBUG_LOG("[bud sleep count:%d]\r\n", count_2);
        Reference_Voltage_Switch(ADC_REFENCE_Volt_VREF); // 降低功耗
        adc_deinit_det_buds();
#else
        left_det_input();
        right_det_input();
        while (count_1)
        {
#if DELAY_CP
            delay_with_cp_1(100);
#else
            delay_ms(100);
#endif
            IWDG_ReloadKey();
            count_1--;
            volatile uint8_t left = gpio_read(AD_LEFT_DET_DIV_PORT, AD_LEFT_DET_DIV_PIN);
            volatile uint8_t right = gpio_read(AD_RIGHT_DET_DIV_PORT, AD_RIGHT_DET_DIV_PIN);

            if (app_bud_is_inbox(BUD_ID_LFET) && left)
            {
                is_wake = 1;
                break;
            }
            if (app_bud_is_inbox(BUD_ID_RIGHT) && right)
            {
                is_wake = 1;
                break;
            }
            delay_ms(10);
        }
#endif
        if (is_wake)
        {
            DEBUG_LOG("[bud sleep wakeup]\r\n");
            set_power_mode(POWER_MODE_NORAL);
            break;
        }
    }
#endif

        uint8_t is_short = 0;

#if GEN1_SLEEP_SUPPORT
        if(is_bud_gen1())
        {
            DEBUG_LOG("[gen1]\n");
            is_gen1_before_sleep = 1;
            is_short = 1;
        }
        else
        {
            is_short = 0;
            is_gen1_before_sleep = 0;
        }
#endif

#if NO_WAKE_WHEN_FIRST_SLEEP
        u8 no_run_first_wakeup = 1;
#endif
        //--------------------------
        //  休眠
        //--------------------------
REAPEAT_SLEPP:
        case_sleep(is_short);//长时间休眠

        lightning_cmd();
        event.sleep_wakeup_timer = 0;
        uint8_t key_is_press = is_key_press();//使用缓存，预防中间延时导致的松开



        // if(get_case_bat_level() == BAT_EMPTY)
        // {
        //     DEBUG_LOG("[LOW-POWER !]\n");
            
        // }
        // if(is_key_press() || is_lid_open() || is_case_power_supply() || is_case_charging() || get_gp0_inir())
#if USE_GP0
        uint8_t gp_state = get_gp0_inir();
#else
        uint8_t gp_state = get_gp1_inir();
#endif
        if(key_is_press || is_lid_open()  || is_chg_in()  || event.intr.con == CON_INT_EVENT_IN || is_case_charging() || gp_state)
        {
            event.intr.gp1 = 0;
            DEBUG_LOG ("[key:%d,lid:%d,con:%d,chg:%d gp0:%d]\n",key_is_press, is_lid_open(), is_con_in(), is_chg_in(), gp_state);
            DEBUG_LOG("\n[wakeup]\n");
            set_power_mode(POWER_MODE_NORAL);                
        }
        else if (event.rtc_timer_event == 1)
        {

#if KEEP_SLEEP_WHEN_BAT_EMPTY_AND_TIMEOUT_WAKEUP
            if(get_case_bat_level() == BAT_EMPTY || get_case_bat_level() == BAT_LOW)
            {
                DEBUG_LOG("\n[low power -sleep]\n");
                goto REAPEAT_SLEPP;
            }
#endif
            // event.rtc_timer_event = 0;
#if TEST_NO_SLEEP_DELAY

#else

#if CASE_SLEEP_VERY_LONG
            //5*24*3600/24.2 = 1785
            enter_deep_sleep_count_max = 17850;//23s*150=57min  //实测每次应该是 24.2s
            
#elif CASE_SLEEP_LONG
            if(get_case_bat_level() == BAT_EMPTY)
            {
                enter_deep_sleep_count_max = 250;
            }
            else if(get_case_bat_level() == BAT_LOW)
            {
                enter_deep_sleep_count_max = 200;
            }
            else
            {
                enter_deep_sleep_count_max = 150;//23s*150=57min
            }
#else
            if(get_case_bat_level() == BAT_EMPTY)
            {
                enter_deep_sleep_count_max = 200;
            }
            else if(get_case_bat_level() == BAT_LOW)
            {
                enter_deep_sleep_count_max = 100;
            }
            else
            {
                enter_deep_sleep_count_max = 30;//23s*30=11min
            }
#endif

#if GEN1_SLEEP_SUPPORT
            if(is_gen1_before_sleep)
            {
                // enter_deep_sleep_count_max = 2000;
                set_boost(1);
                set_boost_en(BUD_ID_LFET, 1);
                set_boost_en(BUD_ID_RIGHT, 1);
                delay_us(500);
                set_boost(0); 
                // delay_ms(10);
                // enter_deep_sleep_count_max = 200;
                goto REAPEAT_SLEPP;
            }
#endif
// enter_deep_sleep_count_max = 0;
            // 重复进入休眠
            if (enter_deep_sleep_count == 0 || enter_deep_sleep_count > enter_deep_sleep_count_max)
            {
                enter_deep_sleep_count = enter_deep_sleep_count_max;
#if NO_WAKE_WHEN_FIRST_SLEEP
                if (no_run_first_wakeup)
                {
                    no_run_first_wakeup = 0;
                    goto REAPEAT_SLEPP;
                }
#endif
            }
            else
            {

#if CASE_SLEEP_VERY_LONG_UPDATE_ADC
                if (enter_deep_sleep_count_max > 1000 )
                {
                    read_bat_adc_step1();
                    delay_ms(50);
                    read_bat_adc_step2();
                }
#endif
                DEBUG_LOG("[sleep count:%d]\n", enter_deep_sleep_count);
                enter_deep_sleep_count--;
                goto REAPEAT_SLEPP;
            }
#endif
#if NO_COMMU_WHEN_WAKEUP
            read_bat_adc_step1();
            delay_ms(50);
            read_bat_adc_step2(); 
            goto REAPEAT_SLEPP;
#endif
            set_power_mode(POWER_MODE_TIMER_WAKEUP);
            event.main_timer = 1;//生成一个事件
        }
        event.rtc_timer_event = 0;

        app_case_clear_send_count();
        wait_chg_adc_5V();

        // led_restore_after_sleep();
        if(is_lid_open())
        {
            DEBUG_LOG("[sleep is_lid_open]\n");
#if SAVE_LED_STATE
            led_restore_last();
#else


            event.lid = LID_EVENT_OPEN;
            led_state_handle(event);
            led_set_up_down_max();
            event.lid = LID_EVENT_NONE;
#endif

// #if SAVE_PAIR_STATE
//             if (led_get_pair_state() == 1)
//             {
//                 event.lid_open_pair_when_wakeup = 1;
//                 led_state_handle(event);
//                 event.lid_open_pair_when_wakeup = 0;
//                 update_case_open_state();
//                 reset_led_save_timer();
//             }
// #endif

        }
        else if(key_is_press)//关盖按键
        {
            DEBUG_LOG("[sleep is_key_press]\n");
            event.key = KEY_EVENT_SHORT_PRESS;
            led_state_handle(event);
            event.key = LID_EVENT_NONE;
        }
        else if(is_chg_in())//关盖插电
        {
#if USE_LED_CHG_EVENT_IN
            uint8_t chg_old = event.chg;
            event.chg = CHG_EVENT_IN;
            led_state_handle(event);
            event.chg = chg_old;
#else
            event.charge = CHARGE_EVENT_PRE_CHARGING;
            charger_set_pre_charging();
            led_state_handle(event);
            event.charge = CHARGE_EVENT_NONE;
#endif
        }

        //timer_start_bat_adc_prechg();
        read_bat_adc_step1();
#if USE_WAKEUP_DELAY        
        app_case_deep_wakeup_delay();
#endif
        read_bat_adc_step2();



        break;

    case POWER_MODE_TIMER_WAKEUP:
        if (event.lid_close_timeout)
        {
            event.lid_close_timeout = 0;
            set_power_mode(POWER_MODE_SLEEP);
        }
        break;
    }
    _debug_power_mode(mode);
}

void app_set_nor_mode(void)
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

