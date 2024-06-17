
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
            DEBUG_LOG("\n------------\n[lid open]\n------------\n");
            event.lid = LID_EVENT_OPEN;
        }
        break;
    case LID_INT_EVENT_CLOSE:
        delay_10us(10);
        if(is_lid_open() == 0)
        {
            DEBUG_LOG("\n------------\n[lid close]\n------------\n");
            event.lid = LID_EVENT_CLOSE;
        }
        break;
    default:

        break;
    }
}



void app_event_handle()
{
    static uint8_t count = 0;

    if(get_power_mode() == POWER_MODE_SLEEP)
    {
        case_sleep();
        set_power_mode(POWER_MODE_NORAL);
    }

    //中断
    if(event.intr.key)
    {
        key_int_handle();
        event.intr.key = 0;
    }

    if(event.intr.lid)
    {
        led_state_handle(event);
        lid_int_handle();
        event.intr.lid = 0;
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

    if(event.power == POWER_EVENT_IN)
    {
        // gpio_on(CHG_DISABLE_PORT, CHG_DISABLE_PIN);//
        gpio_on(BOOST_EN_PORT, BOOST_EN_PIN);
        lightning_en_cmd(ACC1_ID0_PORT,ACC1_ID0_PIN);
        lightning_en_cmd(ACC2_ID1_PORT,ACC2_ID1_PIN);
        app_case_charge_handle();//
        printf("[POWER_EVENT_IN]\n");
    }
    else if(event.power == POWER_EVENT_OUT)
    {
        //  gpio_off(CHG_DISABLE_PORT,CHG_DISABLE_PIN);
        app_case_charge_handle();
        //case_status.charger = CASE_DISCHARGE;
        printf("[POWER_EVENT_OUT]\n");
    }
    event.power = POWER_EVENT_NONE;


    //250ms
    if (event.rtc_timer_event) 
    {
        // static uint8_t _count = 0;
        update_usb_power_state();//尾插状态
        
        key_handle();

        app_bud_is_in_box_handle(BUD_ID_LFET);
        app_bud_is_in_box_handle(BUD_ID_RIGHT);
        
    // set_boost_en(BUD_ID_LFET, 1); 
    // set_boost_en(BUD_ID_RIGHT, 1); 



        app_case_handle(event);
        led_state_handle(event);

   
        //仓 时间更新
        // app_case_update_timer();
        // app_case_manage();

        // 耳机出入处理
        // if (app_uart_is_running(BUD_ID_LFET) == 1)//通讯时候不做 耳机在盒检测
        // {

        // }

        // if(count++ > 10)
        // {
        //     // count = 0;
        //     //通讯处理
        //     app_uart_state_handle(BUD_ID_LFET);
        //     app_uart_state_handle(BUD_ID_RIGHT);
        // }

        //wakup处理
        // app_wakeup_update_timer(BUD_ID_LFET);
        // app_wakeup_update_timer(BUD_ID_RIGHT);

        // app_wakeup_handle(BUD_ID_LFET);
        // app_wakeup_handle(BUD_ID_RIGHT);
        event.rtc_timer_event = 0;
    }

    if(event.timer_1s)
    {
        static uint8_t count = 0;
        if(count++ > 10)//间隔10秒刷新一次
        {
           count = 0;
           update_usb_power_state(); 
        }
        event.timer_1s = 0;
    }

    if (event.bud)
    {
        DEBUG_LOG("[event-bud:%d]", event.bud);
        event.bud = 0;
    }

    event.lid = 0;
}


// GPIO_InitType GPIO_InitStructure;
// RCC_ClocksType RCC_ClockFreq;
// ErrorStatus HSEStartUpStatus;
// ErrorStatus HSIStartUpStatus;

// enum
// {
//     SYSCLK_PLLSRC_HSI,
//     SYSCLK_PLLSRC_HSIDIV2,
//     SYSCLK_PLLSRC_HSI_PLLDIV2,
//     SYSCLK_PLLSRC_HSIDIV2_PLLDIV2,
//     SYSCLK_PLLSRC_HSE,
//     SYSCLK_PLLSRC_HSEDIV2,
//     SYSCLK_PLLSRC_HSE_PLLDIV2,
//     SYSCLK_PLLSRC_HSEDIV2_PLLDIV2,
// };

// void SetSysClockToPLL1(uint32_t freq, uint8_t src)
// {
//     uint32_t pllsrcclk;
//     uint32_t pllsrc;
//     uint32_t pllmul;
//     uint32_t plldiv = RCC_PLLDIVCLK_DISABLE;
//     uint32_t latency;
//     uint32_t pclk1div, pclk2div;
//     uint32_t msi_ready_flag = RESET;

//     if (HSE_VALUE != 8000000)
//     {
//         /* HSE_VALUE == 8000000 is needed in this project! */
//         while (1);
//     }

//     /* SYSCLK, HCLK, PCLK2 and PCLK1 configuration
//      * -----------------------------*/

//     if ((src == SYSCLK_PLLSRC_HSI)         || (src == SYSCLK_PLLSRC_HSIDIV2) 
//      || (src == SYSCLK_PLLSRC_HSI_PLLDIV2) || (src == SYSCLK_PLLSRC_HSIDIV2_PLLDIV2))
//     {
//         /* Enable HSI */
//         RCC_ConfigHsi(RCC_HSI_ENABLE);

//         /* Wait till HSI is ready */
//         HSIStartUpStatus = RCC_WaitHsiStable();

//         if (HSIStartUpStatus != SUCCESS)
//         {
//             /* If HSI fails to start-up, the application will have wrong clock
//                configuration. User can add here some code to deal with this
//                error */

//             /* Go to infinite loop */
//             while (1);
//         }

//         if ((src == SYSCLK_PLLSRC_HSIDIV2) || (src == SYSCLK_PLLSRC_HSIDIV2_PLLDIV2))
//         {
//             pllsrc = RCC_PLL_HSI_PRE_DIV2;
//             pllsrcclk = HSI_VALUE/2;

//             if(src == SYSCLK_PLLSRC_HSIDIV2_PLLDIV2)
//             {
//                 plldiv = RCC_PLLDIVCLK_ENABLE;
//                 pllsrcclk = HSI_VALUE/4;
//             }
//         } else if ((src == SYSCLK_PLLSRC_HSI) || (src == SYSCLK_PLLSRC_HSI_PLLDIV2))
//         {
//             pllsrc = RCC_PLL_HSI_PRE_DIV1;
//             pllsrcclk = HSI_VALUE;

//             if(src == SYSCLK_PLLSRC_HSI_PLLDIV2)
//             {
//                 plldiv = RCC_PLLDIVCLK_ENABLE;
//                 pllsrcclk = HSI_VALUE/2;
//             }
//         }

//     } else if ((src == SYSCLK_PLLSRC_HSE)         || (src == SYSCLK_PLLSRC_HSEDIV2) 
//             || (src == SYSCLK_PLLSRC_HSE_PLLDIV2) || (src == SYSCLK_PLLSRC_HSEDIV2_PLLDIV2))
//     {
//         /* Enable HSE */
//         RCC_ConfigHse(RCC_HSE_ENABLE);

//         /* Wait till HSE is ready */
//         HSEStartUpStatus = RCC_WaitHseStable();

//         if (HSEStartUpStatus != SUCCESS)
//         {
//             /* If HSE fails to start-up, the application will have wrong clock
//                configuration. User can add here some code to deal with this
//                error */

//             /* Go to infinite loop */
//             while (1);
//         }

//         if ((src == SYSCLK_PLLSRC_HSEDIV2) || (src == SYSCLK_PLLSRC_HSEDIV2_PLLDIV2))
//         {
//             pllsrc = RCC_PLL_SRC_HSE_DIV2;
//             pllsrcclk = HSE_VALUE/2;

//             if(src == SYSCLK_PLLSRC_HSEDIV2_PLLDIV2)
//             {
//                 plldiv = RCC_PLLDIVCLK_ENABLE;
//                 pllsrcclk = HSE_VALUE/4;
//             }
//         } else if ((src == SYSCLK_PLLSRC_HSE) || (src == SYSCLK_PLLSRC_HSE_PLLDIV2))
//         {
//             pllsrc = RCC_PLL_SRC_HSE_DIV1;
//             pllsrcclk = HSE_VALUE;

//             if(src == SYSCLK_PLLSRC_HSE_PLLDIV2)
//             {
//                 plldiv = RCC_PLLDIVCLK_ENABLE;
//                 pllsrcclk = HSE_VALUE/2;
//             }
//         }
//     }

//     latency = (freq/32000000);
    
//     if(freq > 32000000)
//     {
//         pclk1div = RCC_HCLK_DIV4;
//         pclk2div = RCC_HCLK_DIV2;
//     }
//     else if(freq > 16000000)
//     {
//         pclk1div = RCC_HCLK_DIV2;
//         pclk2div = RCC_HCLK_DIV1;
//     }
//     else
//     {
//         pclk1div = RCC_HCLK_DIV1;
//         pclk2div = RCC_HCLK_DIV1;
//     }
    
//     if(((freq % pllsrcclk) == 0) && ((freq / pllsrcclk) >= 2) && ((freq / pllsrcclk) <= 32))
//     {
//         pllmul = (freq / pllsrcclk);
//         if(pllmul <= 16)
//         {
//             pllmul = ((pllmul - 2) << 18);
//         }
//         else
//         {
//             pllmul = (((pllmul - 17) << 18) | (1 << 27));
//         }
//     }
//     else
//     {
//         /* Cannot make a PLL multiply factor to freq. */
//         // log_info("Cannot make a PLL multiply factor to freq..\n");
//         while(1);
//     }

//     /* Cheak if MSI is Ready */
//     if(RESET == RCC_GetFlagStatus(RCC_CTRLSTS_FLAG_MSIRD))
//     {
//         /* Enable MSI and Config Clock */
//         RCC_ConfigMsi(RCC_MSI_ENABLE, RCC_MSI_RANGE_4M);
//         /* Waits for MSI start-up */
//         while(SUCCESS != RCC_WaitMsiStable());

//         msi_ready_flag = SET;
//     }

//     /* Select MSI as system clock source */
//     RCC_ConfigSysclk(RCC_SYSCLK_SRC_MSI);

//     FLASH_SetLatency(latency);

//     /* HCLK = SYSCLK */
//     RCC_ConfigHclk(RCC_SYSCLK_DIV1);

//     /* PCLK2 = HCLK */
//     RCC_ConfigPclk2(pclk2div);

//     /* PCLK1 = HCLK */
//     RCC_ConfigPclk1(pclk1div);

//     /* Disable PLL */
//     RCC_EnablePll(DISABLE);

//     RCC_ConfigPll(pllsrc, pllmul, plldiv);

//     /* Enable PLL */
//     RCC_EnablePll(ENABLE);

//     /* Wait till PLL is ready */
//     while (RCC_GetFlagStatus(RCC_CTRL_FLAG_PLLRDF) == RESET);

//     /* Select PLL as system clock source */
//     RCC_ConfigSysclk(RCC_SYSCLK_SRC_PLLCLK);

//     /* Wait till PLL is used as system clock source */
//     while (RCC_GetSysclkSrc() != 0x0C);

//     if(msi_ready_flag == SET)
//     {
//         /* MSI oscillator OFF */
//         RCC_ConfigMsi(RCC_MSI_DISABLE, RCC_MSI_RANGE_4M);
//     }
// }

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
// //---------------------------------

//     SetSysClockToPLL1(48000000, SYSCLK_PLLSRC_HSI);
//     RCC_EnableClockSecuritySystem(ENABLE);

//     /* NVIC configuration
//      * ------------------------------------------------------*/
//     NVIC_Configuration();

//     /* Output HSE clock on MCO pin
//      * ---------------------------------------------*/
//     RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOA, ENABLE);

//     GPIO_InitStruct(&GPIO_InitStructure);
//     GPIO_InitStructure.Pin             = GPIO_PIN_8;
//     GPIO_InitStructure.GPIO_Mode       = GPIO_Mode_AF_PP;
//     GPIO_InitStructure.GPIO_Alternate  = GPIO_AF8_MCO;
//     GPIO_InitPeripheral(GPIOA, &GPIO_InitStructure);

//     //RCC_ConfigMcoClkPre(RCC_MCO_CLK_NUM15);
//     RCC_ConfigMco(RCC_MCO_PLLCLK);
// //---------------------------------



    sprintf((char *)cmd_rx_buffer, "\nB235 HW EVT FW ver 1.7.5 Application\n");
    uart_debug_send(cmd_rx_buffer, strlen((char *)cmd_rx_buffer));

    app_bud_init();


    while (1)
    {
        // USART_debug_test();
        app_event_handle();
        // bud_cmd_test();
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
