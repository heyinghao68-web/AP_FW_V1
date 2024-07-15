
#include "app.h"
#include "app_includes.h"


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

//------------------------------------------

void app_event_handle()
{
    static uint8_t count = 0;
    //-----------------------
    //  量产调试
    //-----------------------
    factory_mode_handle();

    //-----------------------
    // 低功耗处理
    //-----------------------
    if(event.lid_close_timeout)
    {
        event.lid_close_timeout = 0;
        set_power_mode(POWER_MODE_SLEEP);
    }
    app_sleep_mode_handle(); //放在最前，后面要处理唤醒的中断事件

    //-----------------------
    // 输入扫描
    //-----------------------
    input_scan();

    //-----------------------
    // 中断
    //-----------------------
    if (event.intr.key) // 按键
    {
        key_int_handle();
        event.intr.key = 0;
    }

    if (event.intr.lid) // 盖子
    {
        led_state_handle(event);
        lid_int_handle();
        event.intr.lid = 0;
    }

    if (event.intr.chg) // 尾插
    {
        chg_int_handle();
        event.intr.chg = 0;
    }

    if (event.intr.con) // 尾插(插入-拉低)
    {
        con_int_handle();
        event.intr.con = 0;
    }

    //-----------------------
    // 按键
    //-----------------------
    if (event.key)
    {
        app_sleep_reset();
        led_state_handle(event);
        if (event.key == KEY_EVENT_PAIRE)
        {
            app_uart_pair();
        }

        if (event.key == KEY_EVENT_RESET)
        {
            app_uart_reset();
        }
        event.key = 0;
    }

    //-----------------------
    // 开关盖
    //-----------------------
    if (event.lid)
    {
        app_sleep_reset();
        led_state_handle(event);

        app_case_handle(event);
        app_buds_in_box_check_start();//延时00ms
        event.lid = 0;
    }

    //-----------------------
    // 尾插
    //-----------------------
    if (event.con || event.chg)
    {
        update_power_supply();
        event.chg = 0;
        event.con = 0;
    }
    if (event.power_supply)
    {
        app_sleep_reset();

        if (is_case_power_supply())
        {
            lightning_en_cmd(ACC1_ID0_PORT, ACC1_ID0_PIN);
            lightning_en_cmd(ACC2_ID1_PORT, ACC2_ID1_PIN);
        }
        event.power_supply = 0;
    }

    //-----------------------
    // 耳机在盒事件
    //-----------------------
    if (event.bud)
    {
        // app_case_handle(event);
        //灯逻辑
        // led_state_handle(event);
        DEBUG_LOG("[event-bud:%d]", event.bud);
        event.bud = 0;
    }

    //-----------------------
    // 充电器反馈事件
    //-----------------------
    if (event.charge)
    {
        _debug_charger_gp0();
        event.charge = 0;
    }

    //-----------------------
    // 50ms-  500ms
    //-----------------------
    // if (event.timer_50ms)
    // {
    //     event.timer_50ms = 0;
    // }

    if (event.main_timer)
    {
        key_handle();

         //使用adc -用完关闭
        adc_init();//800ua

        app_buds_in_box_handle();
        // io_store_before_send();
        // set_boost(0);
        // // set_boost_en(BUD_ID_LFET, 1);
        // // set_boost_en(BUD_ID_RIGHT, 1);
        // // delay_ms(20);
        // app_bud_is_in_box_handle(BUD_ID_LFET);
        // app_bud_is_in_box_handle(BUD_ID_RIGHT);
        // io_restore_after_send(); 
        // get_bat_percent();

        timer_update_all();
        if(timer_check_ad_battery_div_en())
        {
            get_bat_percent();
            set_ad_battery_div_en(0);
        }
#if NO_USE_BOOST_ADC == 0
        get_case_boost_voltage();
#endif
        Reference_Voltage_Switch(ADC_REFENCE_Volt_VREF);//降低功耗
        adc_deinit();

        app_case_handle(event);
        led_state_handle(event);

        // _debug_charger_gp0();


        event.main_timer = 0;
        event.timer_500ms = 0;

        // _debug_all_boost_io();

    }

    //-----------------------
    // 1s
    //-----------------------
    if (event.timer_1s)
    {
        app_buds_charge_handle(event);
        charger_check_once();//开启一次充电器状态检测
        timer_start_ad_battery_div_en();//开始电池adc检测-充电计时
        // app_bud_charge_handle();  // 耳机充电
        // app_case_charge_handle(); // 仓充电
        lightning_handle_1s();    // 间隔 发送

        _debug_all_boost_io();
        event.timer_1s = 0;
        //app_buds_in_box_check_start();
    }
        // set_boost(1);
        // set_boost_en(BUD_ID_LFET,1);
        // set_boost_en(BUD_ID_RIGHT,1);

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
    uart_debug_init();
    DEBUG_LOG("\nB235 HW EVT FW ver 1.7.5 Application\n");

    flash_read();
    // flash_test();
    
    // //检测按键和lid
    // read_power_on();

    //DEBUG_LOG ("[key:%d,lid:%d,con:%d,chg:%d]\n",is_key_press(), is_lid_open(), is_con_in(), is_chg_in());


    //检测尾插，发送lightning
    // charger_gp0_check_power_on();//延时700ms
    update_power_supply(); //这个可以放在
    DEBUG_LOG("[is_chg_in:%d]",is_chg_in());
    DEBUG_LOG("[is_con_in:%d]",is_con_in());
    if(is_case_power_supply())
    {
        for (uint8_t i = 0; i < 3; i++)
        {
            lightning_cmd();
            delay_ms(2);
        }
    }

    //等待-让电流平缓
    delay_ms(100);

    bud_cmd_init();

    uart_budLR_init();

    //中断
    IntInit();

    delay_ms(100);

    // COM_GPIO_Configuration(); //比较器
    RCC_MCO_output_init();//设置MCO -不耗电

    app_bud_init();

    // timer5_Configuration();
    // timer9_init_led_pwm();
    timer_start_ad_battery_div_en();
    app_buds_in_box_check_start();

    while (1)
    {
        // // set_bud_en(bud_id, 1);
        // void test_box();
        // test_box();

        // void test_left_right();
        // test_left_right();
// void test_boost();
// test_boost();

// app_uart_ping();

//          delay_ms(250);
// gpio_off(BOOST_EN_PORT,BOOST_EN_PIN);               //BOOST 5V
// gpio_off(BOOST_EN_LEFT_PORT,BOOST_EN_LEFT_PIN);      ///左右低开
// gpio_off(BOOST_EN_RIGHT_PORT,BOOST_EN_RIGHT_PIN);    ///左右低开
//          delay_ms(100);

// gpio_on(BOOST_EN_PORT,BOOST_EN_PIN);               //BOOST 5V
// gpio_off(BOOST_EN_LEFT_PORT,BOOST_EN_LEFT_PIN);      ///左右低开
// gpio_off(BOOST_EN_RIGHT_PORT,BOOST_EN_RIGHT_PIN);    ///左右低开

// app_uart_send_one_cmd_1(BUD_ID_LFET, cmd_5E_ping);
// app_uart_send_one_cmd_1(BUD_ID_RIGHT, cmd_5E_ping);
// app_uart_send_one_cmd_1(BUD_ID_LFET, cmd_5E_ping);
// app_uart_send_one_cmd_1(BUD_ID_RIGHT, cmd_5E_ping);
// app_uart_send_one_cmd_1(BUD_ID_LFET, cmd_5E_ping);
// app_uart_send_one_cmd_1(BUD_ID_RIGHT, cmd_5E_ping);
// app_uart_send_one_cmd_1(BUD_ID_LFET, cmd_5E_ping);
// app_uart_send_one_cmd_1(BUD_ID_RIGHT, cmd_5E_ping);


        app_event_handle();
    }
}


void test_boost()
{
    set_boost(1);
    set_boost_en(BUD_ID_LFET,0);
    set_boost_en(BUD_ID_RIGHT,0);
    set_boost_en(BUD_ID_LFET,1);
    set_boost_en(BUD_ID_LFET,0);
    set_boost_en(BUD_ID_RIGHT,1);
    set_boost_en(BUD_ID_RIGHT,0);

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
        // timer_start_ad_battery_div_en();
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

        //         // if(timer_check_ad_battery_div_en())
        //         // {
        //         //     get_bat_percent();
        //         //     set_ad_battery_div_en(0);
        //         // }

        //         // timer_update_all();
        // #if NO_USE_BOOST_ADC == 0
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
