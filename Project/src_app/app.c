
#include "app.h"
#include "app_includes.h"


uint8_t cmd_rx_buffer[1024];//="[BSYS-L]<bsys-L-BA:4C3275C25D49-CA:D08B7E1961D2-FV:6.8.8-FU:0.0.0-HV:1.0.0-CV:1.8.7-P0-R1-SEC-S0:0x88-S1:0x81-S2:0x40-L:30-T:00076-1>";
uint8_t test_str_7777[]={
    0x7E,0x00,0x84,0x85,0x01,0x00,0x02,0x55,0x04,0x03,0x0C,0x17,0x49,0x50,0x5F,0x30,
    0x33,0x31,0x35,0x30,0x31,0x30,0x37,0x30,0x35,0x31,0x37,0x30,0x31,0x31,0x33,0x30,
    0x30,0x30,0x30,0x30,0x81,0x9F,0x30,0x0D,0x06,0x09,0x2A,0x86,0x48,0x86,0xF7,0x0D,
    0x01,0x01,0x01,0x05,0x00,0x03,0x81,0x8D,0x00,0x30,0x81,0x89,0x02,0x81,0x81,0x00,
    0xBC,0x62,0x68,0xD2,0x8E,0xB4,0xC4,0xCD,0x74,0xDF,0x0C,0xBF,0x57,0x52,0x74,0x59,
    0x60,0xA1,0x19,0x19,0xF9,0x42,0x52,0x7D,0x5E,0x12,0xD2,0x75,0x42,0xFD,0x47,0xCC,
    0xA8,0x85,0xE8,0x97,0x31,0x79,0x7B,0x12,0x84,0x1F,0x74,0xBB,0xF0,0x1C,0x60,0x60,
    0x22,0x45,0x87,0x84,0xCD,0x83,0x30,0x03,0xD5,0x06,0x5A,0xCD,0x45,0x65,0xFE,0x09,
    0xC7,0xFC,0x05,0x4B,0x26,0x1A,0x13,0x77,0x77
};
uint8_t test_srt2[]={
    0x7E,0x00,0x84,0x85,0x00,0x00,0x78,0x0E,0xA8,0xFE,0xF7,0x53,0xF9,0x07,0x48,0x40,0x30,0xC1,
    0x68,0x02,0x05,0x11,0x43,0xC1,0x60,0xA1,0x6B,0xD0,0x10,0x01,0x43,0xA1,0x63,0xA1,0x6B,0x01,
    0x43,0xA1,0x63,0x15,0xB0,0x30,0xBD,0x00,0x10,0x02,0x40,0x7F,0xBB,0x00,0x00,0x10,0xB5,0x00,
    0xF0,0x01,0xF8,0x10,0xBD,0xF8,0xB5,0x00,0x21,0x68,0x46,0x01,0x80,0x2B,0x4D,0x69,0x68,0x01,
    0x80,0x00,0x88,0x2A,0x4C,0x21,0x68,0x08,0x40,0xC0,0x0B,0x01,0xD0,0xFD,0xF7,0x43,0xF8,0x68,
    0x46,0x00,0x88,0x21,0x88,0x26,0x4E,0x08,0x40,0x40,0x05,0x09,0xD5,0x25,0x48,0x68,0x60,0x30,
    0x68,0x01,0x69,0x24,0x48,0x88,0x47,0x00,0x21,0x23,0x48,0xFD,0xF7,0x30,0xFB,0x68,0x46,0x01,
    0x88,0x20,0x68,0x01,0x40,0x89,0x04,0x01,0xD5,0x44 
};
uint8_t test_srt3[]={0,1,2,3,4,5,6,7,8,9};
extern uint8_t dfu_cmd_check_sum(uint8_t *cmd, uint16_t cmd_len);
extern void bytes_remove_first_byte(uint8_t pdata[], uint16_t *data_len, uint16_t rm_index);

void only_for_test(void)//remove before release
{
    dfu_case_rx_prase(test_str_7777,sizeof(test_str_7777));
}


//---------------------------------------
#define BASE_TIME_1S 4
#define KEY_SHORT_TIME 3//250*4 1秒

// #define KEY_5S_LONG_TIME 20//250*4*5 5秒
// #define KEY_15S_LONG_TIME 60//250*4*15 5秒

#define KEY_1S_LONG_TIME 1*BASE_TIME_1S
#define KEY_5S_LONG_TIME 3*BASE_TIME_1S
#define KEY_15S_LONG_TIME 8*BASE_TIME_1S

typedef enum
{
    KEY_STATE_NONE,
    KEY_STATE_PRESS,
    KEY_STATE_RELAESE,
} key_state_t;

typedef struct
{
    key_state_t state;
    uint16_t _timer;//250ms 那里
}key_t;

key_t key;


void key_int_handle()
{
    DEBUG_LOG("[key int:%d]", event.intr.key);
    // //平时 -- 检测

    //中断 
    switch (event.intr.key)
    {
    case KEY_INT_EVENT_PRESS:
        delay_10us(10);
        if(is_key_press())
        {
            key.state = KEY_STATE_PRESS;
        }
        break;
    case KEY_INT_EVENT_RELEASE:
        delay_10us(10);
        if(is_key_press() == 0)
        {
            key.state = KEY_STATE_RELAESE;
        }
        break;
    default:

        break;
    }
}

void key_handle()
{
    switch (key.state)
    {
    case KEY_STATE_NONE:
        key._timer = 0;
        break;
    case KEY_STATE_PRESS:
        key._timer++;
        if (key._timer == KEY_1S_LONG_TIME)
        {
            DEBUG_LOG("\n---------------\n[key press 1s]\n---------------\n");
            event.key = KEY_EVENT_PAIRE_PREPARE;
        }
        if (key._timer == KEY_5S_LONG_TIME)
        {
            DEBUG_LOG("\n---------------\n[key press 5s]\n---------------\n");
            event.key = KEY_EVENT_PAIRE;
        }
        if (key._timer > KEY_15S_LONG_TIME)
        {
            event.key = KEY_EVENT_RESET;
            DEBUG_LOG("\n---------------\n[key press 15s]\n---------------\n");
            key.state = KEY_STATE_NONE;
        }
        break;

    case KEY_STATE_RELAESE:
        if( key._timer < KEY_SHORT_TIME)
        {
            DEBUG_LOG("\n---------------\n[key short press]\n---------------\n");
            event.key = KEY_EVENT_SHORT_PRESS;
            // event.key = KEY_EVENT_RESET;//test
        }
        key.state = KEY_STATE_NONE;
        break;
    default:
        break;
    }
}

//---------------------------------------
void lid_int_handle()
{
    DEBUG_LOG("[lid int:%d]", event.intr.lid);
    // //平时 -- 检测


    //中断 
    switch (event.intr.lid)
    {
    case LID_INT_EVENT_OPEND:
        delay_10us(10);
        if(is_lid_open())
        {
            DEBUG_LOG("\n\n------------\n[intr- lid open]\n------------\n");
            event.lid = LID_EVENT_OPEN;
        }
        break;
    case LID_INT_EVENT_CLOSE:
        delay_10us(10);
        if(is_lid_open() == 0)
        {
            DEBUG_LOG("\n\n------------\n[intr- lid close]\n------------\n");
            event.lid = LID_EVENT_CLOSE;
        }
        break;
    default:

        break;
    }
}

void chg_int_handle()
{
    DEBUG_LOG("[chg int:%d]", event.intr.lid);
    // //平时 -- 检测


    //中断 
    switch (event.intr.chg)
    {
    case CHG_INT_EVENT_IN:
        delay_10us(10);
        if(get_5V())
        {
            DEBUG_LOG("\n\n------------\n[intr- chg in]\n------------\n");
            event.chg = CHG_EVENT_IN;
        }
        break;
    case CHG_INT_EVENT_OUT:
        delay_10us(10);
        if(get_5V() == 0)
        {
            DEBUG_LOG("\n\n------------\n[intr- chg out]\n------------\n");
            event.chg = CHG_EVENT_IN;
        }
        break;
    default:

        break;
    }
}


//定时-唤醒 --检测耳机在盒
//按键-唤醒 --回到关机模式（延时进入sleep）
void app_sleep_mode_handle()
{
    power_mode_t mode = get_power_mode();
    if(get_power_mode() == POWER_MODE_SLEEP)
    {
        case_sleep();
        if (event.rtc_timer_event == 1)
        {
            set_power_mode(POWER_MODE_TIMER_WAKEUP);
        }
        else
        {
            set_power_mode(POWER_MODE_NORAL);
        }        
    }
    if(get_power_mode() == POWER_MODE_TIMER_WAKEUP)
    {

    }

}


void app_event_handle()
{
    static uint8_t count = 0;

    //低功耗处理
    app_sleep_mode_handle();

    //中断
    if(event.intr.key)//按键
    {
        key_int_handle();
        event.intr.key = 0;
    }

    if(event.intr.lid)//盖子
    {
        led_state_handle(event);
        lid_int_handle();
        event.intr.lid = 0;
    }

    if(event.intr.chg)//尾插
    {
        chg_int_handle();
        event.intr.chg = 0;
    }





    //按键
    if(event.key)
    {
        led_state_handle(event); 
        if(event.key == KEY_EVENT_PAIRE)
        {
            app_uart_pair();
        }

        if(event.key == KEY_EVENT_RESET)
        {
            app_uart_reset();
        }
        event.key = 0;
    }

    //开关盖  
    if(event.lid != LID_EVENT_NONE)
    {
        led_state_handle(event); 

        app_case_handle(event);
    }



    //det
    if (event.intr.det[BUD_ID_LFET])
    {
        // DEBUG_LOG("[event-int bud:%d]\n", event.intr.det[BUD_ID_LFET]);
        event.intr.det[BUD_ID_LFET] = 0;
    }
    if (event.intr.det[BUD_ID_RIGHT])
    {
        // DEBUG_LOG("[event-int bud:%d]\n", event.intr.det[BUD_ID_RIGHT]);
        event.intr.det[BUD_ID_RIGHT] = 0;
    }

    //尾插
    if(event.chg)
    {
        if (event.chg == CHG_EVENT_IN)
        {

            // gpio_on(CHG_DISABLE_PORT, CHG_DISABLE_PIN);//
            gpio_on(BOOST_EN_PORT, BOOST_EN_PIN);
            lightning_en_cmd(ACC1_ID0_PORT, ACC1_ID0_PIN);
            lightning_en_cmd(ACC2_ID1_PORT, ACC2_ID1_PIN);
            app_case_charge_handle(); //
            printf("[chg event in]\n");
        }
        else
        {
            //  gpio_off(CHG_DISABLE_PORT,CHG_DISABLE_PIN);
            app_case_charge_handle();
            // case_status.charger = CASE_DISCHARGE;
            printf("[chg event out]\n");
        }

        update_usb_power_state(event.chg == CHG_EVENT_IN); // 尾插状态
        event.chg = 0;
    }

    //250ms
    if (event.main_timer) 
    {
        // static uint8_t _count = 0;
        
        key_handle();

        app_bud_is_in_box_handle(BUD_ID_LFET);
        app_bud_is_in_box_handle(BUD_ID_RIGHT);


        app_case_handle(event);
        led_state_handle(event);

        event.main_timer = 0;
    }

    //1s
    if(event.timer_1s)
    {
        app_bud_charge_handle();//耳机充电
        app_case_charge_handle();//仓充电
        event.timer_1s = 0;
    }

    if (event.bud)
    {
        DEBUG_LOG("[event-bud:%d]", event.bud);
        event.bud = 0;
    }

    event.lid = 0;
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

    bud_cmd_init();
    uart_debug_init();
    uart_budL_init();
    uart_budR_init();
    adc_init();
    IntInit();

#if USE_NEW_BORAD
    COM_GPIO_Configuration();
#endif

    sprintf((char *)cmd_rx_buffer, "\nB235 HW EVT FW ver 1.7.5 Application\n");
    uart_debug_send(cmd_rx_buffer, strlen((char *)cmd_rx_buffer));

    app_bud_init();

    // app_uart_set_role_left();//设置为左边


    while (1)
    {
        app_event_handle();
    }

//    gpio_test();
//    int_test();
//    adc_test();
//    USART_budL_test();
//    USART_budR_test();
//    USART_debug_test();
    //sleep_test();
    //  bud_manage_test();
    // bud_cmd_test();
    // while(1)
    // {
    //     rx_len = uart_debug_receive_timeout(cmd_rx_buffer, sizeof(cmd_rx_buffer), 100);
    //     if(rx_len)
    //     {
    //         rx_len_last= rx_len;
    //         //            uart_debug_send("get:", sizeof("get:")-1);
    //         //            uart_debug_send(test_str, rx_len);
    //         //            uart_debug_send("\r\n", sizeof("\r\n")-1);
    //         cmd_handler(cmd_rx_buffer, rx_len);
    //         uart_debug_rx_flush();
    //     }
    // }



}
