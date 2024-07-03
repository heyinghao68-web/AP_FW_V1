
#include "app.h"
#include "app_includes.h"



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
    app_sleep_mode_handle(); //放在最前，后面要处理唤醒的中断事件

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
        event.lid = 0;
    }

    //-----------------------
    // det 耳机在盒中断
    //-----------------------
    if (event.intr.det[BUD_ID_LFET])
    {
        DEBUG_LOG("[event-int bud:%d]\n", event.intr.det[BUD_ID_LFET]);
        event.intr.det[BUD_ID_LFET] = 0;
    }
    if (event.intr.det[BUD_ID_RIGHT])
    {
        DEBUG_LOG("[event-int bud:%d]\n", event.intr.det[BUD_ID_RIGHT]);
        event.intr.det[BUD_ID_RIGHT] = 0;
    }

    //-----------------------
    // 尾插
    //-----------------------
    if (event.con || event.chg)
    {
        app_sleep_reset();
        // 一个有效
        if (event.chg == CHG_EVENT_IN || event.con == CON_EVENT_IN)
        {
            gpio_on(BOOST_EN_PORT, BOOST_EN_PIN);
            lightning_en_cmd(ACC1_ID0_PORT, ACC1_ID0_PIN);
            lightning_en_cmd(ACC2_ID1_PORT, ACC2_ID1_PIN);
            // app_case_charge_handle(); //
            printf("[chg event in]\n");
        }
        // 一个有效
        else if (event.chg == CHG_EVENT_OUT || event.con == CON_EVENT_OUT)
        {
            // app_case_charge_handle();
            printf("[chg event out]\n");
        }
        update_usb_power_state(event.chg == CHG_EVENT_IN); // 尾插状态
        event.chg = 0;
        event.con = 0;
    }

    //-----------------------
    // 耳机在盒事件
    //-----------------------
    if (event.bud)
    {
        app_case_handle(event);
        DEBUG_LOG("[event-bud:%d]", event.bud);
        event.bud = 0;
    }

    //-----------------------
    // 50ms-  500ms
    //-----------------------
    if (event.main_timer)
    {
        key_handle();

        app_bud_is_in_box_handle(BUD_ID_LFET);
        app_bud_is_in_box_handle(BUD_ID_RIGHT);

        app_case_handle(event);
        led_state_handle(event);

        _debug_charger_gp0();


        event.main_timer = 0;
        event.timer_500ms = 0;
    }

    //-----------------------
    // 1s
    //-----------------------
    if (event.timer_1s)
    {
        app_buds_charge_handle(event);
        charger_check_once();//开启一次充电器状态检测
        // app_bud_charge_handle();  // 耳机充电
        // app_case_charge_handle(); // 仓充电
        lightning_handle_1s();    // 间隔 发送

        _debug_all_boost_io();
        event.timer_1s = 0;
    }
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
    uint16_t rx_len;
    volatile uint16_t rx_len_last;

    gpio_init_power_on();

    //发送指令
    if(get_con_0v() || get_5V())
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

    uart_debug_init();

// #if USE_NEW_BORAD 
    // uart_budL_init();
    // uart_budR_init();
    uart_budLR_init();
// #else
//     uart_budL_init();
//     uart_budR_init();
// #endif

    IntInit();//中断和按键输入

    delay_ms(100);

    adc_init();//800ua
    //检测电池电量
    get_bat_percent();



// #if USE_NEW_BORAD
    // COM_GPIO_Configuration(); //比较器
     RCC_MCO_output_init();//设置MCO -不耗电
// #endif

    DEBUG_LOG("\nB235 HW EVT FW ver 1.7.5 Application\n");

    app_bud_init();

    while (1)
    {
        app_event_handle();
    }
}
