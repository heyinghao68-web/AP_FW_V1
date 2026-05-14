
#include "app.h"
#include "app_includes.h"
#include "cortex_chipid_binding.h"
#include "hw_config.h"
#include "usb_pwr.h"

bool uid_state;

void read_power_on()
{
    uint8_t button = is_key_press();
    uint8_t lid = is_lid_open();
    if(button == 1)
    {
        event.key = 1;
        DEBUG_LOG("[key press]\n");
    }
    if (lid)
    {
        event.lid = 1;
        DEBUG_LOG("[lid open]\n");
    }
}


void forbit_jtag()
{
    GPIO_InitType GPIO_InitStructure;
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin = SWD_DATA_MCU_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Analog;
    GPIO_InitPeripheral(SWD_DATA_MCU_PORT, &GPIO_InitStructure);
    //
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin = SWD_CLOCK_MCU_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Analog;
    GPIO_InitPeripheral(SWD_CLOCK_MCU_PORT, &GPIO_InitStructure);
}


void forbit_uart()
{
    // GPIO_InitType GPIO_InitStructure;
    // GPIO_InitStruct(&GPIO_InitStructure);
    // GPIO_InitStructure.Pin = UART_MCU2BUD_PIN;
    // GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Analog;
    // GPIO_InitPeripheral(UART_MCU2BUD_PORT, &GPIO_InitStructure);
    // //
    // GPIO_InitStruct(&GPIO_InitStructure);
    // GPIO_InitStructure.Pin = UART_BUD2MCU_PIN;
    // GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Analog;
    // GPIO_InitPeripheral(UART_BUD2MCU_PORT, &GPIO_InitStructure);
}

void forbit_usb()
{
    GPIO_InitType GPIO_InitStructure;
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin = USB_MCU_N_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Analog;
    GPIO_InitPeripheral(USB_MCU_N_PORT, &GPIO_InitStructure);
    //
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin = USB_MCU_P_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Analog;
    GPIO_InitPeripheral(USB_MCU_P_PORT, &GPIO_InitStructure);
}


static uint8_t usb_timeout = 0;
uint8_t check_in_timer()
{
    if(usb_timeout>1)
    {
        usb_timeout--;
        // DEBUG_LOG("[usb_timeout=%d]\n",usb_timeout);
    }
    else if(usb_timeout==1)
    {
        usb_timeout = 0;
        if (bDeviceState != CONFIGURED)
        {
            // EXTI_DeInit();
            // KeyInputExtiInit(BUTTON_PORT, BUTTON_PIN);
            // Lid_detect_ExtiInit(LID_DETECT_PORT, LID_DETECT_PIN);
            // ChargePlugExtiInit(CHG_PG_L_PORT, CHG_PG_L_PIN); // test
            // ConDetMcuExtiInit(CON_DET_MCU_PORT, CON_DET_MCU_PIN);
            // // Gp0ExtiInit(GP0_PORT, GP0_PIN);
            // Gp0ExtiInit(CHG_CHARGING_L_PORT, CHG_CHARGING_L_PIN);

            // forbit_usb();
            // forbit_jtag();
            USB_Interrupts_disable();
            if (get_acc_resp() == 2)
            {
                set_en_debug_uart(1);//之前已经验证，中间关闭
                uart_debug_init();
                DEBUG_LOG_EN(1)
            }
            //  RCC_EnableAPB1PeriphClk(RCC_APB1_PERIPH_USB, DISABLE);
            DEBUG_LOG("[usb close]\n");
        }
    }
}


// // //USB使能连接/断线
// // //enable:0,断开
// // //1,允许连接
// void USB_Port_Set(u8 enable)
// {
//         RCC->APB1PCLKEN |= RCC_APB1Periph;
// RCC->APB2ENR|=1
// CRH&=0XFFF00FFF;
// GPIOA->CRH|=0X00033000;
// PAout(12)=0;
// }


 

void usb_detect()
{
    static uint8_t is_usb_mode = 0;
    if(is_chg_in() && is_usb_mode==0)
    {
        lightning_cmd();
        usb_port_en();
        if(get_acc_resp()==1)
        {
            set_usb_port(1);
#if DEBUG_FORBIT_JTAG
            forbit_jtag();           // 禁止jtag，避免产生usb中断
#endif
            DEBUG_LOG("[acc hi]\n"); // 正面-jtag
        }
        if (get_acc_resp() == 2)
        {
            set_usb_port(0);
#if DEBUG_FORBIT_JTAG
            forbit_jtag();           // 禁止jtag，避免产生usb中断
#endif
            DEBUG_LOG("[acc low]\n");
            delay_ms(10);
            // forbit_uart();
            DEBUG_LOG_EN(0)
            uart_debug_close();
        }
        usb_timeout = 20;//usb会产生中断
        // delay_ms(100);
        // forbit_jtag();//禁止jtag，避免产生usb中断
        is_usb_mode = 1;
        if(get_acc_resp()==0)
        {
            return;
        }
        USB_XtallessIni(RCC_UCDR300M_SRC_OSC300M);
        if(USB_Config(SYSCLK_VALUE_48MHz) == SUCCESS)//USB must use 48MHz
        {
            USB_Init();
#if USE_USB_CDC
            cdc_reset();   // clear CDC RX FIFO / TX state for the new enumeration
#endif
        }
    }
}

#if USE_USB_CDC
/* Forward anything the host wrote on the CDC virtual COM port into the
 * existing UART5 RX FIFO. This way the project's original command-pump
 * (factory_mode_handle -> cmd_handler) processes USB and UART5 data through
 * the exact same path - no duplicate logic, all auto-comm preserved.        */
static void cdc_rx_drain(void)
{
    static uint8_t buf[64];
    uint16_t i, n = cdc_recv(buf, sizeof(buf));
    for (i = 0; i < n; i++)
    {
        if (app_fifo_put(&fifo_uart_debug_rx, buf[i]) != NRF_SUCCESS)
        {
            break;  /* FIFO full - drop remainder */
        }
    }
    if (n)
    {
        /* Mimic the UART5 ISR's behaviour so factory_mode_handle wakes up. */
        event.intr.recv_debug_uart = 1;
    }
}
#endif /* USE_USB_CDC */

//------------------------------------------


void app_event_handle()
{
    static uint8_t count = 0;

#if TEST_UNCOUPLE
    test_uncouple();
#endif

#if CON_IN_ACC_UPDATE_MAIN
    con_in_acc_handle();
#endif

    //-----------------------
    //  量产调试
    //-----------------------
    factory_mode_handle();
    factory_mode_bud_reset();

    // update_lid_close_delay_led();

    //-----------------------
    // 低功耗处理
    //-----------------------
    app_sleep_mode_handle(); //放在最前，后面要处理唤醒的中断事件

    //-----------------------
    // 输入扫描
    //-----------------------
    input_scan();

    //-----------------------
    // 开关盖
    //-----------------------
    if (event.intr.lid) // 盖子
    {
        // led_state_handle(event);
        lid_int_handle();
        event.intr.lid = 0;
    }
    if (event.lid)
    {
        // app_set_nor_mode();
        if (event.lid == LID_EVENT_OPEN && lid_delay_close_runing_mode())//延时关盖的时候-开盖，不用处理open
        {
            event.lid_open_when_delay_close = 1;
            led_state_handle(event);
            event.lid_open_when_delay_close = 0;
            stop_lid_delay_close_timer();
        }
        else
        {
            led_state_handle(event);
        }
 
        app_case_handle(event);
        // app_buds_in_box_check_start();//延时00ms

        if (event.lid == LID_EVENT_OPEN)
            timer_start_bat_adc_prechg();//开始电池adc检测-充电计时

        event.lid = 0;
    }


#if SUPPORT_P2_USE_100ms
    if (event.timer_100ms) //
    {
        event.timer_100ms = 0;
        app_case_handle(event);
    }
#endif

    //-----------------------
    // 尾插
    //-----------------------
    if (event.intr.chg) // 尾插
    {
        // led_state_handle(event);
        // event.con_in_timer = 0;//只有chg中断，没有con
        chg_int_handle();
        event.intr.chg = 0;
    }
    if (event.intr.con) // 尾插(插入-拉低)
    {
        con_int_handle();
        event.intr.con = 0;
    }

    if (event.con || event.chg)
    {
        // update_chg_adc();
        if(event.con == CON_EVENT_IN || event.chg == CHG_EVENT_IN)
        {
            lightning_cmd();
            delay_ms(1);
            lightning_cmd();
        }
        if(event.chg == CHG_EVENT_IN || event.con == CON_EVENT_IN )//con也要检测5V--chg可能会漏
            wait_chg_adc_5V();

#if USE_LED_CHG_EVENT_IN
        if(event.chg == CHG_EVENT_IN || event.con == CON_EVENT_IN )
        {
            DEBUG_LOG("[chg:%d  con:%d --]\n", event.chg, event.con);
            if (get_chg_adc_buff() > 4500)
            {
#if 0
                DEBUG_LOG("[pre chg]\n");
                uint8_t chg_old = event.chg;
                event.chg = CHG_EVENT_NONE;
                event.charge = CHARGE_EVENT_PRE_CHARGING;
                led_state_handle(event);
                event.charge = CHARGE_EVENT_NONE;
                event.chg = chg_old;
                led_state_handle(event);
#else
                uint8_t chg_old = event.chg;
                event.chg = CHG_EVENT_IN;
                led_state_handle(event);
                event.chg = chg_old;
#endif
            }
        }
#endif
        update_power_supply();
        DEBUG_LOG("[is_chg_in:%d  is_con_in:%d --]\n",is_chg_in(),is_con_in());

        timer_delay_check_bat_adc();//切换时候，延时检测，等待电压平稳
        event.chg = 0;
        event.con = 0;
        // DEBUG_LOG("[ACC chg .con ]\n");
    }

    //-----------------------
    // 耳机在盒事件
    //-----------------------
    if (event.bud)
    {
#if KEEP_RADIO_ON_WHEN_BUD_IN
        if(event.bud == BUD_EVENT_IN_BOX_LEFT)
        {
            bud_in_timer_start(BUD_ID_LFET);
        }
        else if(event.bud == BUD_EVENT_IN_BOX_RIGHT)
        {
            bud_in_timer_start(BUD_ID_RIGHT);
        }
#endif

#if FIRST_CONN_CMD
#if SUPPORT_P2_TEST
        if (get_case_bat_level() != BAT_EMPTY)
        {
            if (event.bud == BUD_EVENT_IN_BOX_LEFT)
            {
                app_uart_first(BUD_ID_LFET);
            }
            else if (event.bud == BUD_EVENT_IN_BOX_RIGHT)
            {
                app_uart_first(BUD_ID_RIGHT);
            }
        }
#else
        if (get_case_bat_level() != BAT_EMPTY)
        {
            if (event.bud == BUD_EVENT_IN_BOX_LEFT)
            {
                set_dfu_tran_64_once(BUD_ID_LFET);
                app_uart_first(BUD_ID_LFET);
            }
            else if (event.bud == BUD_EVENT_IN_BOX_RIGHT)
            {
                set_dfu_tran_64_once(BUD_ID_RIGHT);
                app_uart_first(BUD_ID_RIGHT);
            }
        }
#endif
#endif

        if (get_case_bat_level() != BAT_EMPTY)//低电量时候，不用发送，否则唤醒蓝牙
        {
            app_uart_send_one_cmd_LR(cmd_54_bat);
        }



#if LED_EVENT_LIMIT_WHEN_CON_IN
        if (event.con_in_timer < (1 * 4 * 4) && is_con_in()) // 尾插插入时候不处理bud事件
        {
            DEBUG_LOG("[event-bud:%d]\n", event.bud);
            event.bud = 0;
            return;
        }
#else
#endif
#if BUD_CHECK_LED_FAST
        if (event.bud != BUD_EVENT_OUT_BOX_LEFT && event.bud != BUD_EVENT_OUT_BOX_RIGHT)
        {
            led_state_handle(event);
            // 在其他地方处理.
        }
#else
        led_state_handle(event);
        // 在其他地方处理.
#endif

        // app_case_handle(event);
        //灯逻辑
        // led_state_handle(event);
        DEBUG_LOG("[event-bud:%d]\n", event.bud);
        event.bud = 0;
    }

    //-----------------------
    update_SC7A20();

// #if TEST_SC7A20_CLICK
//     if (get_wire_less_charge_mode() == 0) // 无线充时才能触发
//     {
//         SC7A20_Init();
//         SC7A20_input_en();
//         set_wire_less_charge_mode(1);
//     }
// #endif



    //-----------------------
    // 充电器反馈事件
    //-----------------------
    if (event.charge)
    {
        dfu_charge_event();
        // DEBUG_LOG("[event.charge:%d]\n",event.charge);
        _debug_charger_gp0();
        // if(event.charge == CHARGE_EVENT_FULL )
        //     set_bat_full();
        if(event.charge == CHARGE_EVENT_CHARGING ||
        event.charge == CHARGE_EVENT_PRE_CHARGING ||
        event.charge == CHARGE_EVENT_FULL)
        {
            bat_need_wait_adc();
            timer_start_bat_adc_prechg();

#if USE_GF_P1
#if WIRE_SC7A20_CLICK
            if (get_wire_less_charge_mode() == 0)//充电时候，可以触发
#else
// #if TEST_SC7A20_CLICK
//             if (get_wire_less_charge_mode() == 0)//充电时候，可以触发
// #else
            if (get_wire_less_charge_mode() == 0 && is_con_in() == 0)//无线充时才能触发
// #endif
#endif
            {
                set_wire_less_charge_mode(1);
                event.con_in_timer = 0;
                SC7A20_Init();
                SC7A20_input_en();
            }
#endif
        }
        else
        {
#if USE_GF_P1
#if SC7A20_EN_CLOSE_DOULBLE_CLICK
            SCA20_stop();
#endif
            set_wire_less_charge_mode(0);
#endif
        }
        if(event.charge == CHARGE_EVENT_ERR)
        {
             DEBUG_LOG("[chg reset 1]\n"); 

            set_chg_disable_en(0);
            delay_ms(100);
            set_chg_disable_en(1);
        }

#if USE_GF_P1
#if USE_LED_CHG_EVENT_IN //chg 检测时候，不用pre-chg
        if(event.charge == CHARGE_EVENT_PRE_CHARGING && is_con_in() == 0)
#else
        if(event.charge == CHARGE_EVENT_PRE_CHARGING )
#endif
        {
            led_state_handle(event);
        }
#endif
        // led_state_handle(event);
        event.charge = 0;
    }

    
    //-----------------------
    // 按键
    //-----------------------
    if (event.intr.key) // 按键
    {
        key_int_handle();
        event.intr.key = 0;
        app_case_reset_count_when_key_press();
    }


#if USE_USB
     usb_detect();
#if USE_USB_CDC
     cdc_rx_drain();   // push CDC RX bytes into the project's UART5 FIFO
#endif
#endif

#if CHECK_KEY_IN_50MS
    if (event.timer_50ms)
    {
        update_lid_close_delay_led();//实现了
        key_handle();
        if(event.key > 0)
        {
            led_state_handle(event);
        }
        event.timer_50ms = 0;
    }
#endif

#if P2_USE_200MS
    if (event.timer_200ms) //
    {
        app_case_first_handle(BUD_ID_LFET);
        app_case_first_handle(BUD_ID_RIGHT);
        event.timer_200ms = 0;


    }
#endif

#if TEST_P2_3V_CHECK_INBOX
    if (event.main_timer)
    {
        app_bud_3v_in_box_handle(BUD_ID_LFET);
        event.main_timer = 0;
    }
#endif
    //-----------------------
    // 250ms
    //-----------------------
    if (event.main_timer)
    {
        // IWDG_ReloadKey();
        factory_mode_auto();
        
#if CHECK_KEY_IN_50MS
        if (event.key == KEY_EVENT_NONE)
            led_state_handle(event);
#else
        key_handle();
        led_state_handle(event);
#endif

        fw_upgrate_update(event);

        //------------------------------------------
         //使用adc -用完关闭
        adc_init();//800ua

#if BUD_CHECK_BY_ADC
        boost_en_LR_handle();
#else
        app_buds_in_box_handle(); // 耳机在盒检测
#endif

#if BUD_CHECK_LED_FAST
        if (event.bud == BUD_EVENT_OUT_BOX_LEFT || event.bud == BUD_EVENT_OUT_BOX_RIGHT)
        {
            if (get_case_bat_level() != BAT_EMPTY) // 低电量时候，不用发送，否则唤醒蓝牙
            {
                app_uart_send_one_cmd_LR(cmd_54_bat);
            }
            led_state_handle(event);

            DEBUG_LOG("[event-bud:%d]\n", event.bud);
            event.bud = 0;
        }
#endif


        timer_update_all();
        if(timer_check_bat_adc_prechg())
        {
            update_case_soc();
            // get_bat_percent();
            set_ad_battery_div_en(0);
            // is_get_first_bat_done = 1;
        }
#if USE_BOOST_ADC
        get_case_boost_voltage();
#endif
#if USE_COMP_DAC_6bit
        comp_6b_dac_adc_update();
#endif
        Reference_Voltage_Switch(ADC_REFENCE_Volt_VREF);//降低功耗
        adc_deinit();
        //------------------------------------------

#if SUPPORT_SH366
        sh366_run();
#endif


#if P2_3V_CHECK_INBOX 
        app_bud_3v_in_box_handle(BUD_ID_LFET);
        app_bud_3v_in_box_handle(BUD_ID_RIGHT);
#endif
        app_case_handle(event);

#if FAST_BUD_OUT_LED
        if ((app_bud_is_inbox(BUD_ID_LFET) && bud_uart_is_connect(BUD_ID_LFET) == 0) ||
            (app_bud_is_inbox(BUD_ID_RIGHT) && bud_uart_is_connect(BUD_ID_RIGHT) == 0))
        {
            adc_init(); // 800ua
            app_buds_in_box_handle();
            Reference_Voltage_Switch(ADC_REFENCE_Volt_VREF); // 降低功耗
            adc_deinit();//
        }
#endif

        if (get_case_bat_level() == BAT_EMPTY)//低电量时候，及时关闭boost
        {
            app_buds_charge_handle(event); // 充电处理
        }

#if P2_ERR_CHAECK
#if P2_FIRST_CONN_250MS
        if (event.main_timer)
#else
        if (event.timer_500ms)
#endif
        {
#if NO_RESET_OUTSIDE==0
            app_case_bud_err_check();
#endif
        }
#endif
        // app_buds_charge_handle(event); // 5V充电处理

        // _debug_charger_gp0();
        if(event.main_timer_1 >= 4)
        {
            led_power_on_done();
        }

        event.main_timer = 0;
        event.timer_500ms = 0;

        // _debug_all_boost_io();
    }

    //-----------------------
    // 按键
    //-----------------------
    if (event.key)
    {
        // app_set_nor_mode();
        //led_state_handle(event);
        if(is_case_open())
        {
            if (event.key == KEY_EVENT_PAIRE)
            {
                // app_uart_reset();//test
                if(get_bud_mac_match() == BUDS_MAC_DISMATCH)
                {
                    // app_uart_reset();
                    app_uart_couple();
                }
                app_uart_pair();

#if TEST_VER
                set_test_same();
                set_pending_test(0);
#endif
                app_bud_mac_handle();
                auto_send_pair_start();
            }

            if (event.key == KEY_EVENT_RESET)
            {
                app_uart_reset();
                app_uart_pair();
                // auto_send_pair_start();
            }
        }
        cp_mode_handle(event);

// #if DFU_NO_LIMIT
//         dfu_key_done();
// #endif
        event.key = 0;
    }

    //-----------------------
    // 1s
    //-----------------------
    if (event.timer_1s)
    {
#if UID_ENCRYPT
        static uint8_t count = 0;
        if(count++ >= 100)
        {
            if(uid_state == false)
            {
                event.timer_1s = 0;
                if(count == 100)
                    app_uart_pair();
                if(count == 120)
                    app_uart_reset();
                // return;
                if(count == 140)
                {
                    if(ChipUIDAlgo_Check() == false)
                    {
                        delay_ms(100);
                        app_uart_reset();
                    }
                }
            }
        }
#endif
        auto_send_pair(event);
        update_temp();
        update_soc_to_99_timer();


        // led_power_on_done();
#if DFU_NO_LIMIT
#if TEST_NO_DFU
#else
        app_dfu_run();
#endif
#else
        // bud_update_handle();
#endif
        app_bud_mac_handle();
        bud_recv_err_info_handle();
#if KEEP_RADIO_ON_WHEN_BUD_IN
        bud_in_timer_update();
#endif

        update_chg_adc();

        IWDG_ReloadKey();
        bat_soc_change_led();
        bat_soc_update();//soc处理
        app_buds_charge_handle(event); // 充电处理
        charger_check_once();          // 开启一次充电器状态检测
        // app_bud_charge_handle();  // 5V耳机充电
        // app_case_charge_handle(); // 仓充电
        lightning_handle_update(); // 间隔10s 发送

        bat_adc_check();//电池定时检测（长时间）
        // app_case_bud_err_check_update(); // 查询耳机出错
#if SUPPORT_P2_TEST && (P2_ERR_CHAECK == 0)
#if NO_RESET_OUTSIDE==0
        app_case_bud_err_check();
#endif
#endif

        _debug_all_boost_io();
        event.timer_1s = 0;
        // app_buds_in_box_check_start();

    }
   event.intr.gp0 = 0;
}




void NVIC_Configuration(void)
{
    NVIC_InitType NVIC_InitStructure;

    /* Enable and configure RCC global IRQ channel */
    NVIC_InitStructure.NVIC_IRQChannel                   = RCC_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}


void app_main(void)
{

#if TEST_SC7A20
    test_update_sc7a20();
    while(1);
#endif

#if TEST_SH366
	// i2c_master_init();
	// SC7A20_run_Init();

    // I2C_Enable(I2C1, DISABLE);
    // I2C_DeInit(I2C1);

    test_update_sh366();
    while(1);
#endif
// #if TWO_IWDG_TIMER
//     IWDG_Init_1();
// #else
//     IWDG_Init();
// #endif

    led_init();

#if TEST_ACC_VOL
    test_acc_vol(5);
#endif

#if ACC_RECV
    if(is_chg_in() || is_con_in())
    {
        lightning_cmd();//这时候boost未开启
    }
#endif

#if TEST
#else
    uart_debug_init();
#endif

// #if TEST_ACC_VOL
//     test_acc_vol(6);
// #endif

#if SAVE_SN_ALONE
    uint8_t flash_ret = flash_read();
    uint8_t flash_ret_1 = flash_read_1();
    if(flash_ret == 0)
    {
        set_cp_mode(flash_get_cp_mode());
    }
    if(flash_ret_1 == 0)
    {
        update_sn_from_flash();//判断有效
    }
#else
    uint8_t flash_ret = flash_read();
    if(flash_ret == 0)
    {
        set_cp_mode(flash_get_cp_mode());
        update_sn_from_flash();
    }
#endif

    uart_debug_init();
    ChipUIDInitial();
    uid_state = ChipUIDAlgo_Check();
    // if(uid_state == false)
    // {
    //     printf("\nreset - err\n");
    // }

    if(is_cp_mode())
    {
        // printf("\nB235 HW EVT FW ver 1.9.4 Application\n");
        DEBUG_LOG_EN(0);
    }
    else
    {
        printf("=========================\n");
        printf(VERSION_SHOW());
        printf("=========================\n");

        reset_reason();
    }

    //debug flash
    if(flash_ret == 0)
    {
        _debug_flash();
        DEBUG_LOG("[flash read ok]\n");
    }
    else
    {
        flash_save();//初始值保存
        // flash_ret = flash_read();
        DEBUG_LOG("[flash chk err]\n");
    }
// #if TEST_ACC_VOL
//     test_acc_vol(7);
// #endif

#if SAVE_SN_ALONE
    if(flash_ret_1 == 0)
    {
        _debug_flash_1();
        DEBUG_LOG("[flash read 1 ok]\n");
    }
    // else
    // {
    //     flash_save_1();//初始值保存
    //     // flash_ret = flash_read();
    //     DEBUG_LOG("[flash chk 1 err]\n");
    // }
#endif

    if(flash_ret == 0)
    {
        uint8_t _soc = get_soc();
        uint16_t _full = get_full();
        DEBUG_LOG("[bat (flash) read real-full:%d]\n",_full);
        if(_full > 3000 && _full< 5000)
        {
            set_offset_full(_full);
        }
        else 
        {
            set_offset_full(DEFAULT_FULL_VALUE);
            DEBUG_LOG("[bat (flash) set real-full init:%d]\n",DEFAULT_FULL_VALUE);
        }


        if(_soc <= 100 && _soc >= 1)
        {
            get_soc_power_on(_soc);
        }
        DEBUG_LOG("[bat (flash) read soc:%d%%]\n",_soc);
        if(_soc == 0)//等待soc变化时候，再保存
        {
            ad_battery_div_en();
            set_ad_battery_div_en(1);
            delay_ms(50);
            adc_init(); // 800ua
        // get_case_bat_vol();//需要读取一次adc
            update_case_when_0soc();//
            // update_case_soc();
            Reference_Voltage_Switch(ADC_REFENCE_Volt_VREF); // 降低功耗
            adc_deinit();
            set_ad_battery_div_en(0);
            DEBUG_LOG("[bat (init) soc:%d%%]\n",get_case_bat_soc());
        }
    }
    // else

    if(get_case_vol() == 0)
    {
        ad_battery_div_en();
        set_ad_battery_div_en(1);
        delay_ms(50);
        adc_init(); // 800ua
        // get_case_bat_vol();//需要读取一次adc
        update_case_when_0soc();//
        // uint16_t bat_vol_org = get_case_bat_vol();//获取adc
        // if(bat_vol_org > 6000)//出错时候是7739-（7739/1.89=4095）
        // {
        //     if(get_case_bat_soc() > 0)
        //     {
        //        bat_vol_org = 3300; 
        //     }
        //     DEBUG_LOG("[bat (get) err-1:%d]\n",bat_vol_org); 
        // }
        // else
        // {
        //     DEBUG_LOG("[bat (get) org:%d]\n", bat_vol_org);
        //     set_case_org_vol(bat_vol_org);

        // }
    
        Reference_Voltage_Switch(ADC_REFENCE_Volt_VREF); // 降低功耗
        set_ad_battery_div_en(0);
        adc_deinit();
        DEBUG_LOG("[bat (init-1) soc:%d%%]\n",get_case_bat_soc());
    }
    // flash_test();
    
    // //检测按键和lid
    // read_power_on();

    //DEBUG_LOG ("[key:%d,lid:%d,con:%d,chg:%d]\n",is_key_press(), is_lid_open(), is_con_in(), is_chg_in());


    //检测尾插，发送lightning
    // charger_gp0_check_power_on();//延时700ms
    update_power_supply(); //这个可以放在
    DEBUG_LOG("[is_chg_in:%d  is_con_in:%d]\n",is_chg_in(),is_con_in());
    if(is_case_power_supply())
    {
        // DEBUG_LOG("[ACC]\n");
        for (uint8_t i = 0; i < 2; i++)
        {
            lightning_cmd();
            // delay_ms(2);
        }
    }
#if TEST_ACC_VOL
    test_acc_vol(4);
#endif


    //等待-让电流平缓0
    // delay_ms(100);

    bud_cmd_init();

    uart_budLR_init();

    //中断
    IntInit();

    // delay_ms(100);

    // COM_GPIO_Configuration(); //比较器
    RCC_MCO_output_init();//设置MCO -不耗电

    app_bud_init();
    app_bud_data_init(BUD_ID_LFET);
    app_bud_data_init(BUD_ID_RIGHT);

    timer5_Configuration();
    timer9_init_led_pwm();
    timer_start_bat_adc_prechg();
    app_buds_in_box_check_start();

#if TEST_ACC_VOL
    test_acc_vol(3);
#endif

#if USE_GF_P1
#if WIRELESS_CHG_0POWER //无线充0电启动
    if (is_lid_open() || is_con_in() || (get_charger_gp1() && is_con_in()==0)) // 开盖--重启--亮灯  //0电 上电
#else
    if (is_lid_open() || is_con_in()) // 开盖--重启--亮灯  //0电 上电
#endif
    {

#if TEST_ACC_VOL
        test_acc_vol(1);
#endif

        if(is_con_in())
        {
            ldo_en();
            wait_chg_adc_5V();
            set_led_power_on();
            // delay_ms(100);
            // wait_chg_adc_5V();
        }
#if WIRELESS_CHG_0POWER //无线充0电启动
        if(get_charger_gp1() && is_con_in()==0)
        {
            set_led_power_on();
            ldo_en();

            // if (get_wire_less_charge_mode() == 0)//无线充时才能触发
            // {
            //     set_wire_less_charge_mode(1);
            //     event.con_in_timer = 0;
            //     SC7A20_Init();
            //     SC7A20_input_en();
            // }
        }
#endif
        event.power_on = 1;
        boost_en();
        set_boost(1);
        if (is_chg_in() == 0)
        {
            app_uart_update();//发送一包，更新状态
        }
        app_get_connect();
        // check_bud_connect_when_power_on();
        led_state_handle(event);
        event.power_on = 0;

    }
#else
    event.power_on = 1;
    boost_en();
    set_boost(1);
    check_bud_connect_when_power_on();
    led_state_handle(event);
    event.power_on = 0;
#endif

    //检测一次耳机在盒，更新事件
    adc_init(); // 800ua
    app_buds_in_box_handle();

    
    Reference_Voltage_Switch(ADC_REFENCE_Volt_VREF); // 降低功耗
    //update_chg_adc();
    adc_deinit();
    factory_con_det_power_on();
    
#if USE_GF_P1
#else
    set_chg_disable_en(1);
#endif
    
    // DEBUG_LOG("chg_disable_en:%d\n",get_chg_disable_en());
    // led_key_press_set();
    // delay_ms(500);
    // set_led_indication(ENABLE, IND_CASE_SOC, LED_DISPLAY_TIME_3S);
    // delay_ms(5000);

// #if UID_ENCRYPT
//     if(uid_state == false)
//         return;
// #endif
    input_scan_init();


    while (1)
    {
        app_event_handle();
    }
}




#if 0
void test_buds()
{
    adc_init(); // 800ua
    set_boost(0);
    while (1)
    {
        // static uint8_t count = 0;
        // if(count++>100)
        // {
        //     count = 0;
        //     set_boost(1);
        //     set_boost_en(BUD_ID_LFET, 1);
        //     set_boost_en(BUD_ID_RIGHT, 1);
        //     delay_ms(10);
        //     set_boost(0);
        // }

        // delay_ms(80);
        app_bud_is_in_box_handle(BUD_ID_LFET);
        app_bud_is_in_box_handle(BUD_ID_RIGHT);
        IWDG_ReloadKey();
    }
    Reference_Voltage_Switch(ADC_REFENCE_Volt_VREF); // 降低功耗
    adc_deinit();
}


void test_commu()
{
    app_uart_ping();

    app_uart_send_one_cmd_1(BUD_ID_LFET, cmd_5E_ping);

    uint8_t _l = bud_uart_get_err_cout_in_cmd(BUD_ID_LFET);
    
    delay_ms(250);
    // app_uart_send_one_cmd_1(BUD_ID_LFET, cmd_5E_ping);
}


void test_boost()
{
    // set_boost(1);
    // set_boost_en(BUD_ID_LFET,0);
    // set_boost_en(BUD_ID_RIGHT,0);
    // delay_ms(5000);
    // DEBUG_LOG("[1]");
    // set_boost(1);
    // set_boost_en(BUD_ID_LFET,1);
    // set_boost_en(BUD_ID_RIGHT,1);
    // delay_ms(5000);
    // DEBUG_LOG("[2]");

    // set_boost(0);
    // set_boost_en(BUD_ID_LFET,0);
    // set_boost_en(BUD_ID_RIGHT,0);
    // delay_ms(500);
    // app_uart_send_one_cmd_1(BUD_ID_LFET, cmd_5E_ping);
    // app_uart_send_one_cmd_1(BUD_ID_LFET, cmd_5E_ping);
    // app_uart_send_one_cmd_1(BUD_ID_LFET, cmd_5E_ping);
    for (uint8_t i = 0; i < 100; i++)
    {
    app_uart_ping();
    }
    
    // app_uart_ping();
    // app_uart_ping();
    // app_uart_ping();
    // app_uart_ping();
    // app_uart_ping();
    // app_uart_ping();
    // app_uart_ping();
    // app_uart_ping();
    delay_ms(500);
    case_sleep(1);


    DEBUG_LOG("[3]");

}

void test_left_right()
{
    set_boost(1);

    set_boost_en(BUD_ID_LFET,0);
    set_boost_en(BUD_ID_RIGHT,0);
    set_ldo(1);
    // RCC_MCO_output_init();//设置MCO
    MCO_set(1);               // MCO
    COM_GPIO_Configuration(); // 比较器

    set_bud_en_left_right(0);//右

    uint8_t count = 100;
    uint8_t p_buff[1] = {0x55};
    while (count)
    {
        count--;
        uart_budLR_send(p_buff, 1);
        delay_ms(10);
    }

    delay_ms(1000);
    count = 100;

    set_bud_en_left_right(1);//左
    while (count)
    {
        count--;
        uart_budLR_send(p_buff, 1);
        delay_ms(10);
    }
    delay_ms(1000);

    // set_boost(1);

    // // //等待boost拉高
    // // uint8_t count = 0;
    // // while(gpio_read(BOOST_EN_PORT, BOOST_EN_PIN) == 0)
    // // {
    // //     if(count++ > 100)
    // //     {
    // //         break;
    // //     }
    // //     delay_us(100);
    // // }

    // set_boost_en(BUD_ID_LFET, 0); //
    // set_boost_en(BUD_ID_RIGHT, 0); //
    // set_boost_en(BUD_ID_LFET, 1); // 开启
    // // set_boost_en(bud_id==BUD_ID_LFET?BUD_ID_RIGHT:BUD_ID_LFET, 0); // 开启
    // // set_bud_en(bud_id, 1);
    // delay_us(10);
    // // bat_charge_en();//TODO
    // // ldo_en();

    // // DEBUG_LOG("[%s - cmd: %02x]\n", bud_id == BUD_ID_LFET ? "LFET" : "RIGHT", cmd);

    // // 耳机在盒，或者通讯正常，发送指令
    // bud_uart_tx_retry(0, cmd_5E_ping, 3);

    // // set_boost_en(bud_id, 0); //
    // // set_bud_en_left_right(0);
    // set_ldo(0);
    // delay_us(2);
    MCO_set(0);    // MCO
    COMP_DeInit(); // 看有否影响
    // io_restore_after_send();

    // delay_ms(2); //

}

void test_box()
{
    while (1)
    {
        // timer_start_bat_adc_prechg();
        // set_ad_battery_div_en(1);
        set_boost(1);
        delay_ms(5);
        set_boost(0);
        // delay_ms(5);
        // set_boost_en(BUD_ID_LFET, 1);
        // set_boost_en(BUD_ID_RIGHT, 1);
        // delay_ms(400);
        set_boost_en(BUD_ID_LFET, 0);
        set_boost_en(BUD_ID_RIGHT, 0);
        //     delay_ms(10);
        // set_io_cricket(1);
        // delay_ms(12000);

        adc_init(); // 800ua
        app_bud_is_in_box_handle(BUD_ID_LFET);
        app_bud_is_in_box_handle(BUD_ID_RIGHT);
        //         // get_bat_percent();

        //         // if(timer_check_bat_adc_prechg())
        //         // {
        //         //     get_bat_percent();
        //         //     set_ad_battery_div_en(0);
        //         // }

        //         // timer_update_all();
        // #if USE_BOOST_ADC
        //         get_case_boost_voltage();
        // #endif
        Reference_Voltage_Switch(ADC_REFENCE_Volt_VREF); // 降低功耗
        adc_deinit();

       
    }
}


void test_cmd()
{
    uint8_t cmd_rx_buffer[1024];
    uint16_t rx_len;
    volatile uint16_t rx_len_last;
    while (1)
    {
        rx_len = uart_debug_receive_timeout(cmd_rx_buffer, sizeof(cmd_rx_buffer), 100);
        if (rx_len)
        {
            rx_len_last = rx_len;
            //            uart_debug_send("get:", sizeof("get:")-1);
            //            uart_debug_send(test_str, rx_len);
            //            uart_debug_send("\r\n", sizeof("\r\n")-1);
            cmd_handler(cmd_rx_buffer, rx_len);
            uart_debug_rx_flush();
        }
    }
}


void test_sn()
{
    uint8_t sn_temp[12] = {1,2,3,4,5,6,7,8,9,10,11,12};
    flash_save_sn(sn_temp);
    flash_read();
    uint8_t sn_temp1[12];
    flash_get_sn(sn_temp1);
}

#endif
