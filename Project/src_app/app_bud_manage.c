
#include "app_bud_manage.h"

bud_state_t bud_state[2];
uint32_t bud_flag[2];
#if SUPPORT_P2
uint8_t bud_info[2][BUD_INFO_LEN_P2];//get left ,store to left,send to right
#if SUPPORT_P2_CMD12
uint8_t bud_info_cmd13_recv[200]; 
uint16_t bud_info_cmd13_len; 
u8 couple_info_exchange_step[2] = {0,0};
#endif


#else
uint8_t bud_info[2][BUD_INFO_LEN];//get left ,store to left,send to right
#endif
uint8_t bud_tx_retry_cnt[2];

uint8_t bud_update[200];
uint8_t bud_addr_last[20];
uint32_t dfu_trans_num = 0;

uint8_t bud_get_ver[2] = {0,0};

uint32_t get_dfu_trans_num()
{
    return dfu_trans_num;
}

void set_dfu_trans_num(uint32_t num)
{
    dfu_trans_num = num;
}

#if RESEND_DFU_CMD
uint8_t bud_send_addr_last = 0;

void bud_set_send_addr_last(uint8_t flag)
{
    bud_send_addr_last = flag;
}

uint8_t bud_is_send_addr_last()
{
    return bud_send_addr_last;
}

void bud_set_addr_last(uint8_t flag)
{
    bud_addr_last[19] = flag;
}

uint8_t bud_get_addr_last()
{
    return bud_addr_last[19];
}
#endif

void bud_update_set_ver_flag(uint8_t bud, uint8_t ver_is_update)
{
    bud_get_ver[bud] = ver_is_update;
}

uint8_t bud_update_get_ver_flag(uint8_t bud)
{
    return bud_get_ver[bud];
}

void bud_update_set_flag(uint8_t bud, uint8_t flag)
{
    bud_update[200-1] = flag;
}

uint8_t bud_update_get_flag(uint8_t bud)
{
    return bud_update[200-1];
}


void bud_update_set_len(uint8_t bud, uint8_t len)
{
    bud_update[200-2] = len;
}

uint8_t bud_update_get_len(uint8_t bud)
{
    return bud_update[200-2];
}

// void key_check(void)
// {
//     static uint8_t last_key=0;
//     uint8_t current_key;

//     current_key = get_key();
//     if(current_key!=last_key)//下降沿事件
//     {
//         if(0==current_key)
//         {
//             if(get_lid()==1)
//             {
//                 if(bud_info[BUD_ID_LFET][BUD_FLAG_B1_POS]&BUD_FLAG_B1_MASTER)
//                 {
//                     bud_cmd_tx(BUD_ID_LFET,cmd_50_key);
//                     bud_flag_handler(BUD_ID_LFET);
//                 }
//                 if(bud_info[BUD_ID_RIGHT][BUD_FLAG_B1_POS]&BUD_FLAG_B1_MASTER)
//                 {
//                     bud_cmd_tx(BUD_ID_RIGHT,cmd_50_key);
//                     bud_flag_handler(BUD_ID_RIGHT);
//                 }
//             }
//             else
//             {
//                 bud_cmd_tx(BUD_ID_LFET,cmd_50_key);
//                 bud_flag_handler(BUD_ID_LFET);
//                 bud_cmd_tx(BUD_ID_RIGHT,cmd_50_key);
//                 bud_flag_handler(BUD_ID_RIGHT);
//             }
//             if((bud_info[BUD_ID_LFET][BUD_FLAG_B1_POS]&BUD_FLAG_B1_MASTER)==(bud_info[BUD_ID_RIGHT][BUD_FLAG_B1_POS]&BUD_FLAG_B1_MASTER))
//             {//耳机没配对
//                 bud_cmd_tx(BUD_ID_LFET,cmd_50_key);
//                 bud_flag_handler(BUD_ID_LFET);
//                 bud_cmd_tx(BUD_ID_RIGHT,cmd_50_key);
//                 bud_flag_handler(BUD_ID_RIGHT);
//             }
//         }
//         last_key = current_key;
//     }
// }

// void lid_check(void)
// {
//     static uint8_t last_lid=0;
//     uint8_t current_lid;
    
//     current_lid = get_lid();
//     if(last_lid!=current_lid)//lid change
//     {
//         bud_cmd_tx(BUD_ID_LFET,cmd_52_wakeupble);
//         bud_flag_handler(BUD_ID_LFET);
//         bud_cmd_tx(BUD_ID_RIGHT,cmd_52_wakeupble);
//         bud_flag_handler(BUD_ID_RIGHT);
//         last_lid = current_lid;
//     }
// }

// void bud_wakeup(uint8_t bud)
// {
//     if(BUD_ID_LFET == bud)
//     {
//         gpio_off(BOOST_EN_LEFT_PORT,BOOST_EN_LEFT_PIN);//boost en loadswitch
//         // gpio_off(BUD_PRECHG_LEFT_PORT,BUD_PRECHG_LEFT_PIN);//pre charge
//         // gpio_off(BUD_EN_LEFT_PORT,BUD_EN_LEFT_PIN);//bud en
//         delay_ms(50);//10ms 不唤醒，15~16ms是临界值，20ms能唤醒，使用50ms保证唤醒

//         gpio_on(DEAD_CASE_L_PORT,DEAD_CASE_L_PIN);//LDO
//         gpio_on(BOOST_EN_PORT,BOOST_EN_PIN);//BOOST 5V
//         gpio_on(BOOST_EN_LEFT_PORT,BOOST_EN_LEFT_PIN);//boost en loadswitch
//         // gpio_on(BUD_PRECHG_LEFT_PORT,BUD_PRECHG_LEFT_PIN);//pre charge
//         // gpio_on(BUD_EN_LEFT_PORT,BUD_EN_LEFT_PIN);//bud en
//     }
//     else
//     {
//         gpio_off(BOOST_EN_RIGHT_PORT,BOOST_EN_RIGHT_PIN);//boost en loadswitch
//         // gpio_off(BUD_PRECHG_RIGHT_PORT,BUD_PRECHG_RIGHT_PIN);//pre charge
//         // gpio_off(BUD_EN_RIGHT_PORT,BUD_EN_RIGHT_PIN);//bud en
//         delay_ms(50);//10ms 不唤醒，15~16ms是临界值，20ms能唤  醒，使用50ms保证唤醒

//         gpio_on(DEAD_CASE_L_PORT,DEAD_CASE_L_PIN);//LDO
//         gpio_on(BOOST_EN_PORT,BOOST_EN_PIN);//BOOST 5V
//         gpio_on(BOOST_EN_RIGHT_PORT,BOOST_EN_RIGHT_PIN);//boost en loadswitch
//         // gpio_on(BUD_PRECHG_RIGHT_PORT,BUD_PRECHG_RIGHT_PIN);//pre charge
//         // gpio_on(BUD_EN_RIGHT_PORT,BUD_EN_RIGHT_PIN);//bud en
//     }
// }




// void case_sleep(void)
// {
//     // RTC_EnableWakeUp(DISABLE);//test

//     DBG_ConfigPeriph(DBG_STOP, ENABLE);

//     DEBUG_LOG("\n[enter sleep !]\n");

//     // RTC_EnableWakeUp(ENABLE);
//     // RCC_EnableAPB1PeriphClk(RCC_APB1_PERIPH_PWR, ENABLE);
//     adc_deinit();
//     USART_DeInit(USART_budL);
//     USART_DeInit(USART_budR);
//     USART_DeInit(USART_debug);
    

//     gpio_sleep();//降低功耗
//     // ldo_en();

//     // GPIO_InitType GPIO_InitStructure;
    
//     // GPIO_InitStruct(&GPIO_InitStructure);
//     // GPIO_InitStructure.Pin        = DEAD_CASE_L_PIN;
//     // GPIO_InitStructure.GPIO_Pull    = GPIO_Pull_Up;
//     // GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
//     // GPIO_InitPeripheral(DEAD_CASE_L_PORT, &GPIO_InitStructure);
//     // gpio_on(DEAD_CASE_L_PORT,DEAD_CASE_L_PIN);

//     set_ldo(0);

//     // //设置为输入，不然没触发
//     // GPIO_InitType GPIO_InitStructure;
//     // GPIO_InitStruct(&GPIO_InitStructure);
//     // GPIO_InitStructure.Pin        = LID_DETECT_PIN;//霍尔开关
//     // GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
//     // GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
//     // GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
//     // GPIO_InitPeripheral(LID_DETECT_PORT, &GPIO_InitStructure);
     
//     // // GPIO_InitStruct(&GPIO_InitStructure);
//     // // GPIO_InitStructure.Pin        = BUTTON_PIN;
//     // // GPIO_InitStructure.GPIO_Pull  = GPIO_Pull_Up;
//     // // GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
//     // // GPIO_InitPeripheral(BUTTON_PORT, &GPIO_InitStructure);

//     // // Exti_Pin_Config();//测试
//     // // KeyInputExtiInit(BUTTON_PORT,BUTTON_PIN);
//     // Lid_detect_ExtiInit(LID_DETECT_PORT, LID_DETECT_PIN);

//     // KeyInputExtiInit_sleep(BUTTON_PORT,BUTTON_PIN);

// // EXTI_ClrITPendBit(KEY_INPUT_EXTI_LINE);
// // EXTI_ClrITPendBit(LID_DETECT_EXTI_LINE);

//     // RTC_EnableWakeUp(DISABLE);//test
//     RTC_init_1();//重新计时

//     // IntInit();//重新设置中断
//     PWR_EnterSTOP2Mode(PWR_STOPENTRY_WFI,PWR_CTRL3_RAM1RET|PWR_CTRL3_RAM2RET);//STOP2 自动关闭休眠模块
//     // PWR_EnterSTOP2Mode(PWR_STOPENTRY_WFI,PWR_CTRL3_RAM1RET);//STOP2 自动关闭休眠模块




//     // RTC_EnableWakeUp(DISABLE);//test
//     // RTC_init();
//     // KeyInputExtiInit(BUTTON_PORT,BUTTON_PIN);

//     // gpio_init();
//     uart_debug_init();
//     uart_budL_init();
//     uart_budR_init();

//     DEBUG_LOG("\n[wakeup !]\n");
// // delay_ms(10);

//     ldo_en();
//     boost_en();
//     bat_charge_en();
//     bud_boost_left_en();
//     bud_boost_right_en();
//     bud_prechg_left_en();
//     bud_prechg_right_en();
//     bud_uart_left_en();
//     bud_uart_right_en();

//     set_ldo(0);
//     set_boost(0);
//     set_boost_en(BUD_ID_LFET, 0);
//     set_boost_en(BUD_ID_RIGHT, 0);
//     set_prechg(BUD_ID_LFET, 0);
//     set_prechg(BUD_ID_RIGHT, 0);

//     adc_init();

//     // KeyInputExtiInit(BUTTON_PORT,BUTTON_PIN);
//     // Lid_detect_ExtiInit(LID_DETECT_PORT, LID_DETECT_PIN);
//     // BudDetectExtiInit();
    
//     TIM6_Configuration();
//     TIM7_Configuration();
//     TIM2_Configuration();

//     // if (RESET != EXTI_GetITStatus(KEY_INPUT_EXTI_LINE))
//     // {
//     //     //key down do something
//     //     EXTI_ClrITPendBit(KEY_INPUT_EXTI_LINE);
// //     EXTI_ClrITPendBit(KEY_INPUT_EXTI_LINE);
// // EXTI_ClrITPendBit(LID_DETECT_EXTI_LINE);


//     // RTC_EnableWakeUp(ENABLE);//test
//     //  IntInit();
// }

void case_wake_up(void)
{
    gpio_wake_up();
    adc_init();
}

void power_manage(void)
{
    if(bud_flag[BUD_ID_LFET]&BUD_FLAG_CASE_SLEEP)
    {
        bud_flag[BUD_ID_LFET] &= ~BUD_FLAG_WAIT_RX;
        //case_sleep();        
        case_wake_up();
    }
}

void bud_sleep(uint8_t bud)
{
    gpio_off(BOOST_EN_LEFT_PORT,BOOST_EN_LEFT_PIN);//boost en loadswitch
}

// void bud_state_manage(uint8_t bud)
// {
//     switch(bud_state[bud])
//     {
//         case bud_state_sleep:
//         //    bud_sleep(bud);
//         //    delay_ms(1000);
//         //    *p_bud_state = bud_state_wakeup;
//             break;
//         case bud_state_wakeup:
//             bud_wakeup(bud);
//             bud_state[bud]++;
//             break;
//         case bud_state_checkbud:
//             bud_state[bud]++;
//             break;
//         case bud_state_5e_ping:
//             bud_cmd_tx(bud,cmd_5E_ping);
//             break;
//         case bud_state_64_version:
//             bud_cmd_tx(bud,cmd_64_case_ver);
//             break;
//         case bud_state_54_case_bat:
//             bud_cmd_tx(bud,cmd_54_bat);
//             break;
//         case bud_state_56_bud_lid:
//             bud_cmd_tx(bud,cmd_56_case_lid);
//             break;
//         case bud_state_52_key:
//             bud_cmd_tx(bud,cmd_52_wakeupble);
//             break;
//         default:
//             break;
//     }
// }

// void bud_flag_handler(uint8_t bud)
// {
//     uint8_t i=0;
//     uint8_t rx_success=0;
    
//     if(bud_flag[bud]&BUD_FLAG_WAIT_RX)
//     {
//         bud_flag[bud] &= ~BUD_FLAG_WAIT_RX;
//         if(bud_cmd_rx(bud)==0)
//         {
//             rx_success =1;
//             return;
//         }
//         else
//         {
//             for(i=0;i<(BUD_TX_RETRY-1);i++)
//             {
//                 bud_cmd_tx(bud,bud_str[bud].cmd);
//                 if(bud_cmd_rx(bud)==0)
//                 {
//                     rx_success =1;
//                     break;
//                 }
//             }
//         }

//         if(0==rx_success)
//         {
//             bud_state[bud] = bud_state_wakeup;
//         }
//     }
// }

uint8_t is_pairing(uint8_t bud)
{
    if(bud_uart_is_connect(bud) == 0)
        return 0;
    return (bud_info[bud][BUD_FLAG_B1_POS] & BUD_FLAG_B1_PAIRING) || 
    (bud_info[bud][BUD_FLAG_B1_POS] & BUD_FLAG_B1_RESET);
}

void clear_bud_info_flag(uint8_t bud)
{
    bud_flag[bud] &= ~BUD_FLAG_GET_BUD_INFO;
}

// #if SUPPORT_P2_TEST
// uint8_t get_bud_info_58_l28_p2_feedback(uint8_t bud)
// {
//     if ((bud_info[bud][BUD_FLAG_B2_POS] & BUD_FLAG_B2_58_L28_FEEDBACK))
//     {
//         return 1;
//     }
//     return 0;
// }
// #endif
uint8_t get_bud_info_58_9_feedback(uint8_t bud)
{
    if ((bud_info[bud][BUD_FLAG_B2_POS] & BUD_FLAG_58_FEEDBACK_MASK_1) == 0x04)
    {
        return 1;
    }
    return 0;
}

uint32_t  d9_count= 0;
uint8_t is_recv_65_len4B[2] = {0,0};
uint8_t check_recv_65_len4B(uint8_t bud_id)
{
    return is_recv_65_len4B[bud_id] ;
}

void reset_recv_65_len4B(uint8_t bud_id)
{
    is_recv_65_len4B[bud_id] = 0;
}

uint8_t bud_err_count[2] = {0, 0};//出错计数
uint8_t bud_reset_count[2] = {0, 0};//延时复位

void bud_recv_reset(uint8_t bud_id)
{
    bud_err_count[bud_id] = 0;
    bud_reset_count[bud_id] = 0;    
}

#if KEEP_RADIO_ON_WHEN_BUD_IN
uint8_t bud_in_timer_en[2] = {0, 0};
uint8_t bud_in_reset_count[2] = {0, 0};
uint8_t bud_in_timer[2] = {0, 0};
void bud_in_timer_start(uint8_t bud)
{
    if (event.main_timer_1 > 3 * 4)
    {
        if (bud_uart_is_connect(bud))
        {
            if (bud_update_get_ver_flag(bud) && is_lid_open())
            {
                bud_in_timer_en[bud] = 1;
                bud_in_timer[bud] = 0;
            }
        }
    }
}

void bud_in_timer_update()
{
    for (uint8_t i = 0; i < 2; i++)
    {
        if(bud_in_timer_en[i])
        {
            bud_in_timer[i]++;
            if (bud_in_timer[i] > 20)
            {
                bud_in_timer_en[i] = 0;
            }
        }
    }
}
#endif

uint8_t bud_recv_err_info_handle()
{
    uint8_t j =0;
    uint8_t is_en_reset_bud =0;
    for (uint8_t i = 0; i < 2; i++)
    {
        if(bud_uart_is_connect(i))
        {
            if (bud_err_count[i] > 1)
            {
                if (bud_reset_count[i]++ >= 5)
                {
                    DEBUG_LOG("[bud %s info err - reset]\n", i == BUD_ID_LFET ? "LFET" : "RIGHT");
                    is_en_reset_bud = 1;
                    bud_recv_reset(i);
                }
            }
            else
            {
                bud_recv_reset(i);
            }

#if KEEP_RADIO_ON_WHEN_BUD_IN
            // 耳机蓝牙广播标志 检测
            if (is_lid_open() && bud_in_timer_en[i] )
            {
                if (bud_update_get_ver_flag(i))
                {
                    if ((bud_info[i][BUD_FLAG_B2_POS] & BUD_FLAG_B2_BLE_AD) == 0)
                    {
                        if (bud_in_reset_count[i]++ > 5)
                        {
                            bud_in_reset_count[i] = 0;
                            app_uart_send_one_cmd_LR(cmd_52_wakeupble);
                            // is_en_reset_bud = 1;
                            DEBUG_LOG("[bud %s adv err - reset]\n", i == BUD_ID_LFET ? "LFET" : "RIGHT");
                        }
                    }
                    else
                    {
                        bud_in_reset_count[i] = 0;
                    }
                }
                else
                {
                    bud_in_reset_count[i] = 0;
                }
            }
#endif
        }
        if(is_en_reset_bud)
        {
            app_uart_send_one_cmd_1(i, cmd_5C_reset);
            set_bud_disconn(i);

            for (j = 0; j < 2 * 9; j++)
            {
                set_boost_en(i, 0);
                //factory_mode_handle();
                delay_ms(50); //
            }

            app_uart_send_one_cmd_1(i, cmd_54_bat);
            app_uart_send_one_cmd_1(i, cmd_56_case_lid);
        }
    }
}

// uint32_t  d9_long_count= 0;
void bud_rx_cmd_handler(uint8_t bud,bud_cmd_t cmd)
{
    if(cmd!=(bud_str[bud].cmd+1))
    {
        return;
    }
    switch(cmd)
    {
        case cmd_55: 
            //P2
            // FF B2 0E 00 12 54 00 28 01 01 1C DA 4F 12 
            // FF B2 24 00 12 55 00 00 01 60 0F BD FF FC 01 31 F0 29 03 31 31 FE 02 61 00 20 06 00 00 00 00 04 C3 10 5B 48  
            //--------------------------|

            bud_info[bud][BUD_INFO_LEN-2] = bud_str[bud].rx_buffer[9];//bat level
            bud_info[bud][BUD_INFO_LEN-1] = bud_str[bud].rx_buffer[8];//bud charge state 02 充电 03 充满
            bud_state[bud]++;

// #if SUPPORT_P2_TEST
//             break;       //TEST   

// #endif
            // app_bud_set_bat_state(bud, bud_info[bud][BUD_INFO_LEN-2] == 100 );
#if BUD_FULL_JUDGE
            app_bud_set_bat_state(bud, bud_info[bud][BUD_INFO_LEN - 1] == 3 && (bud_info[bud][BUD_INFO_LEN - 2] == 100 || bud_info[bud][BUD_INFO_LEN - 2] == 255));

#if BUD_FULL_JUDGE_WAKEUP
            power_mode_t mode = get_power_mode();
            if(mode == POWER_MODE_TIMER_WAKEUP)
            {
                app_bud_set_bat_state(bud, bud_info[bud][BUD_INFO_LEN-1] == 3 || bud_info[bud][BUD_INFO_LEN-2] == 100|| bud_info[bud][BUD_INFO_LEN-2] == 255);
            }
#endif
#else
            app_bud_set_bat_state(bud, bud_info[bud][BUD_INFO_LEN-1] == 3 || bud_info[bud][BUD_INFO_LEN-2] == 100|| bud_info[bud][BUD_INFO_LEN-2] == 255);
#endif

#if TEST_BUD_FULL_JUDGE
            {
                // static uint8_t count = 0;
                // if(count ++ > 2)
                {
                    // count = 0;
                    app_bud_set_bat_state(bud, 1);
                }
            }
#endif
            // FF BC 00 21 2E 55 00 1B 02 62 10 C7 00 06 01 2B 01 98 10 CA 11 6F 13 6A 13 7A 01 2B FF FB 76 F1 35 
            // FF B2 24 00 43 55 00 00 03 64 10 23 00 04 00 E0 02 CF 10 1F 10 B0 13 78 13 F7 00 FE FF FD 26 B8 2D CE AE 55 6D 85 27
            //--------------------------|


            // FF B2 0E 00 86 54 00 52 01 01 7E 5B A5 30 
            // FF B2 24 00 86 55 00 00 02 4B 0F 91 00 34 01 19 02 A0 0F A2 0F F2 13 2E 13 4B 01 3C 00 82 59 E1 19 DB 9A 2B 
            //------------------------|--|--|
                     
// #define TEST_55_RECV_ERR 1
// #if TEST_55_RECV_ERR
//             for (uint8_t i = 0; i < 7; i++)
//             {
//                 bud_str[bud].rx_buffer[8 + i] = 0xff;
//             }
// #endif

#if SUPPORT_P2
            uint8_t _en = 0;
            if (is_using_p2())
            {
                if ((bud_str[bud].rx_buffer[2] == 0x24))
                    _en = 1;
            }
            else
            {
                if ((bud_str[bud].rx_buffer[7] == 0x1b) ||
                    (is_budx_gen1(bud) && bud_str[bud].rx_buffer[7] == 0x0A))
                    _en = 1;
            }
                        
            //P2
            // FF B2 0E 00 12 54 00 28 01 01 1C DA 4F 12 
            // FF B2 24 00 12 55 00 00 01 60 0F BD FF FC 01 31 F0 29 03 31 31 FE 02 61 00 20 06 00 00 00 00 04 C3 10 5B 48  
            //--------------------------|
            if(_en)
#else
            //FF BC 00 10 0A 55 00 0A 00 FF FF FF FF FF FF BE  出错
            //-------------------------8
            if((bud_str[bud].rx_buffer[7] == 0x1b)|| 
             (is_budx_gen1(bud) && bud_str[bud].rx_buffer[7] == 0x0A))
#endif
            {
                extern torch_t torch;
                if (bud == BUD_ID_LFET)
                {
                    batman.lcs = bud_str[bud].rx_buffer[8 + 0]; // 其他数据出错的时候0xff，这个为0
                    batman.lsoc = bud_str[bud].rx_buffer[8 + 1];
                    batman.lvol = bud_str[bud].rx_buffer[8 + 2] * 256 + bud_str[bud].rx_buffer[8 + 3];
                    batman.lcurrent = bud_str[bud].rx_buffer[8 + 4] * 256 + bud_str[bud].rx_buffer[8 + 5];
#if SUPPORT_PRO1_CP
                    torch.ltemp = bud_str[bud].rx_buffer[8 + 6]*256 + bud_str[bud].rx_buffer[8 + 7];
#else
                    torch.ltemp = bud_str[bud].rx_buffer[8 + 6];
#endif
                }
                else
                {
                    batman.rcs = bud_str[bud].rx_buffer[8 + 0];
                    batman.rsoc = bud_str[bud].rx_buffer[8 + 1];
                    batman.rvol = bud_str[bud].rx_buffer[8 + 2] * 256 + bud_str[bud].rx_buffer[8 + 3];
                    batman.rcurrent = bud_str[bud].rx_buffer[8 + 4] * 256 + bud_str[bud].rx_buffer[8 + 5];
#if SUPPORT_PRO1_CP
                    torch.rtemp = bud_str[bud].rx_buffer[8 + 6]*256 + bud_str[bud].rx_buffer[8 + 7];
#else
                    torch.rtemp = bud_str[bud].rx_buffer[8 + 6];
#endif
                }

                // if (is_bud_gen1())
                {
                    bud_err_count[bud] = 0;
                    if (batman.lcs == 0xff)
                    {
                        batman.lcs = 0;
                    }
                    if (batman.lsoc == 0xff)
                    {
                        batman.lsoc = 0;
                        bud_err_count[bud]++;
                    }
                    if (batman.lvol == 0xffff)
                    {
                        bud_err_count[bud]++;
                        batman.lvol = 0;
                    }
                    if (torch.ltemp == 0xff)
                    {
                        torch.ltemp = 0;
                    }

                    if (batman.rcs == 0xff)
                    {
                        batman.rcs = 0;
                    }
                    if (batman.rsoc == 0xff)
                    {
                        bud_err_count[bud]++;
                        batman.rsoc = 0;
                    }
                    if (batman.rvol == 0xffff)
                    {
                        bud_err_count[bud]++;
                        batman.rvol = 0;
                    }
                    if (torch.rtemp == 0xff)
                    {
                        torch.rtemp = 0;
                    }

#if CP_DATA_SHOW
                    if(batman.lcurrent > 5000)
                    {
                        batman.lcurrent = 0;
                    }
                    if (batman.rcurrent > 5000)
                    {
                        batman.rcurrent = 0;
                    }
#endif
                }

                // if (bud_update_get_ver_flag(bud))
                {
                    if (is_budx_gen1(bud))
                    {
                        if (bud_str[bud].rx_buffer[9] != 0xff)
                        {
                            set_bud_bat_percent(bud, bud_str[bud].rx_buffer[9]);
                        }
                    }
                    else
                    {
                        set_bud_bat_percent(bud, bud_str[bud].rx_buffer[9]); // 有些耳机只有soc出错
                    }
                }
            }
            //  buds_status[BUD_ID_LEFT].bat.soc = bud_str[BUD_ID_LEFT].rx_buffer[9];
            //buds_status[BUD_ID_LEFT].bat.level = get_bud_bat_level(buds_status[BUD_ID_LEFT].bat.soc);
           
#if RECORD_CURRENT
            DEBUG_LOG("[bud %s level:%d cur:%d charge:%d]\n", bud == BUD_ID_LFET ? "LFET" : "RIGHT", bud_str[bud].rx_buffer[9], ((bud==BUD_ID_LFET)?batman.lcurrent:batman.rcurrent), bud_str[bud].rx_buffer[8]);
#else
            DEBUG_LOG("[bud %s level:%d charge:%d]\n", bud == BUD_ID_LFET ? "LFET" : "RIGHT", bud_str[bud].rx_buffer[9],bud_str[bud].rx_buffer[8]);
#endif
            break;          
        case cmd_57:
//            extern bsys_t bsys_l ;
//            extern bsys_t bsys_r ;
            // if (bud == BUD_ID_LFET)
            // {
            //     bytes_copy(&(bsys_l.ba[0]), &(bud_str[bud].rx_buffer[8]), 6);
            //     bytes_copy(&(bsys_l.ca[0]), &(bud_str[bud].rx_buffer[8 + 6]), 6);
            //     bytes_copy(&(bsys_l.fv[0]), &(bud_str[bud].rx_buffer[8 + 12]), 3);
            //     bytes_copy(&(bsys_l.fu[0]), &(bud_str[bud].rx_buffer[8 + 15]), 3);
            // }
            // else
            // {
            //     bytes_copy(&(bsys_r.ba[0]), &(bud_str[bud].rx_buffer[8]), 6);
            //     bytes_copy(&(bsys_r.ca[0]), &(bud_str[bud].rx_buffer[8 + 6]), 6);
            //     bytes_copy(&(bsys_r.fv[0]), &(bud_str[bud].rx_buffer[8 + 12]), 3);
            //     bytes_copy(&(bsys_r.fu[0]), &(bud_str[bud].rx_buffer[8 + 15]), 3);
            // }


            if((is_mac_data_avilable(bsys_l.ba) && bud == BUD_ID_LFET)
            || (is_mac_data_avilable(bsys_r.ba) && bud == BUD_ID_RIGHT))
            {
                bud_update_set_ver_flag(bud, 1); // 只要有一次就行，其他缓存 bud_info
            }

            bud_flag[bud] |= BUD_FLAG_GET_BUD_INFO;
            if(bud_str[bud].rx_load_len >4)
            {
#if KEEP_RADIO_ON_WHEN_BUD_IN
                bud_in_reset_count[bud]++;
#endif
                if (bud == BUD_ID_LFET)
                {
                    bytes_copy(&(bsys_l.ba[0]), &(bud_str[bud].rx_buffer[8]), 6);
                    bytes_copy(&(bsys_l.ca[0]), &(bud_str[bud].rx_buffer[8 + 6]), 6);
                    bytes_copy(&(bsys_l.fv[0]), &(bud_str[bud].rx_buffer[8 + 12]), 3);//active 
                    bytes_copy(&(bsys_l.fu[0]), &(bud_str[bud].rx_buffer[8 + 15]), 3);//pend
#if SUPPORT_PRO1_CP
                    bytes_copy(&(bsys_l.hv[0]), &(bud_str[bud].rx_buffer[8 + 18]), 3);//hv
#endif
                }
                else
                {
                    bytes_copy(&(bsys_r.ba[0]), &(bud_str[bud].rx_buffer[8]), 6);
                    bytes_copy(&(bsys_r.ca[0]), &(bud_str[bud].rx_buffer[8 + 6]), 6);
                    bytes_copy(&(bsys_r.fv[0]), &(bud_str[bud].rx_buffer[8 + 12]), 3);
                    bytes_copy(&(bsys_r.fu[0]), &(bud_str[bud].rx_buffer[8 + 15]), 3);
#if SUPPORT_PRO1_CP
                    bytes_copy(&(bsys_r.hv[0]), &(bud_str[bud].rx_buffer[8 + 18]), 3);
#endif
                }

                bytes_copy(&(bud_info[bud][0]),&(bud_str[bud].rx_buffer[8]),bud_str[bud].rx_load_len -3);

// #define TEST_BLE_ADV 1
// #if TEST_BLE_ADV
//                 bud_info[bud][BUD_FLAG_B2_POS] &= ~BUD_FLAG_B2_BLE_AD;
// #endif

#if DEBUG_MASTER
                DEBUG_LOG("[master:L(%d),R(%d) pair:L(%d),R(%d) reset:L(%d),R(%d) dfu:L(%d),R(%d) ad:L(%d),R(%d)]\n",
                          (bud_info[BUD_ID_LFET][BUD_FLAG_B1_POS] & BUD_FLAG_B1_MASTER) > 0 ? 1 : 0,
                          (bud_info[BUD_ID_RIGHT][BUD_FLAG_B1_POS] & BUD_FLAG_B1_MASTER) > 0 ? 1 : 0,
                          (bud_info[BUD_ID_LFET][BUD_FLAG_B1_POS] & BUD_FLAG_B1_PAIRING) > 0 ? 1 : 0,
                          (bud_info[BUD_ID_RIGHT][BUD_FLAG_B1_POS] & BUD_FLAG_B1_PAIRING) > 0 ? 1 : 0,
                          (bud_info[BUD_ID_LFET][BUD_FLAG_B1_POS] & BUD_FLAG_B1_RESET) > 0 ? 1 : 0,
                          (bud_info[BUD_ID_RIGHT][BUD_FLAG_B1_POS] & BUD_FLAG_B1_RESET) > 0 ? 1 : 0,
                          (bud_info[BUD_ID_LFET][BUD_FLAG_B1_POS] & BUD_FLAG_B1_BLE_DFU) > 0 ? 1 : 0,
                          (bud_info[BUD_ID_RIGHT][BUD_FLAG_B1_POS] & BUD_FLAG_B1_BLE_DFU) > 0 ? 1 : 0,
                          (bud_info[BUD_ID_LFET][BUD_FLAG_B2_POS] & BUD_FLAG_B2_BLE_AD) > 0 ? 1 : 0,
                          (bud_info[BUD_ID_RIGHT][BUD_FLAG_B2_POS] & BUD_FLAG_B2_BLE_AD) > 0 ? 1 : 0
                          );
#endif

            }
            bud_state[bud] = bud_state_54_case_bat;

#if DEBUG_MAC
            DEBUG_LOG("[mac(L)][");
            uint8_t len = 12;
            uint8_t i;
            for (i = 0; i < len - 1; i++)
            {
                DEBUG_LOG("%02X ", bsys_l.ba[i]);
            }
            DEBUG_LOG("]\n");
            DEBUG_LOG("[mac(R)][");
            for (i = 0; i < len - 1; i++)
            {
                DEBUG_LOG("%02X ", bsys_r.ba[i]);
            }
            DEBUG_LOG("]\n");
#endif

// FF BC 00 24 5D 57 00 1E 90 62 3F 29 8B A4 90 62 3F 36 18 DA 65 01 50 00 00 00 02 0F 20 9A 21 68 02 00 06 26
// FF BC 00 24 5E 57 00 1E 90 62 3F 36 18 DA 90 62 3F 29 8B A4 65 01 50 00 00 00 02 0F 20 88 21 48 02 00 06 0B 
//-----------------------|-----------------------------------------------------------------|
//-----------------------------------------------------------------------------------------A:bit1:1 master 8:bit1:0 slave

            if (bud_uart_is_connect(BUD_ID_LFET) && bud_uart_is_connect(BUD_ID_RIGHT))
            {
                if ((bud_info[BUD_ID_LFET][BUD_FLAG_B1_POS] & BUD_FLAG_B1_MASTER) == (bud_info[BUD_ID_RIGHT][BUD_FLAG_B1_POS] & BUD_FLAG_B1_MASTER))
                {
                    // if(bud_update_is_updating() == 0)
                    if (is_in_dfu() == 0)
                    {
                        bud_uart_tx_retry(BUD_ID_LFET, cmd_5A_set_role, 3);
                        bud_uart_tx_retry(BUD_ID_RIGHT, cmd_5A_set_role, 3);
                    }

                    // bud_cmd_tx(BUD_ID_LFET,cmd_5A_set_role);
                    // bud_flag_handler(BUD_ID_LFET);
                    // bud_cmd_tx(BUD_ID_RIGHT,cmd_5A_set_role);
                    // bud_flag_handler(BUD_ID_RIGHT); //？？--BUD_ID_RIGHT没返回
                }
            }
            break;
        case cmd_59:
#if SUPPORT_P2
            // FF B2 28 00 2C 58 00 D8 A2 5E 11 97 AC AC 90 85 82 7D 8E 65 01 50 00 00 00 02 0E 20 8B 21 48 01 04 01 64 03 77 0A CC B5
            // FF B2 0D 00 2C 59 00 00 01 F2 9D EF 71

            // FF B2 11 00 3B 58 00 D8 A2 5E 11 97 AC AE 78 B4 2E 
            // FF B2 10 00 3B 59 00 00 16 D1 08 00 21 EB 97 DE (这个)

            // FF B2 15 00 40 58 00 D8 A2 5E 11 97 AC 16 D1 08 00 C1 8A 79 39
            // FF B2 10 00 40 59 00 00 16 D1 08 00 E9 02 B1 AA

            _en = 0;
            if (is_using_p2())
            {
                if ((0x10) == bud_str[bud].rx_buffer[2])
                    _en = 1;
            }
            else
            {
                if (0x0D == bud_str[bud].rx_buffer[3])

                    _en = 1;
            }
            if (_en)
#else
            // FF BC 00 0F 62 58 00 09 90 62 3F 29 8B A4 7F
            // FF BC 00 0D 09 59 00 07 7C 94 09 00 43
            if(0x0D == bud_str[bud].rx_buffer[3])
#endif
            {
                bytes_copy(&(cmd58_str[bud][0]), &(bud_str[bud].rx_buffer[8]), 4);
            }
            break;
        case cmd_5F:
            bud_state[bud]++;
            break;
        case cmd_61:
            bud_state[bud]++;
            break;
        case cmd_65:

#if SUPPORT_P2
            //P2---
            // FF B2 51 00 36 65 00 00 74 05 D0 00 00 00 00 00 00 03 14 20 51 07 00 00 00 00 02 07 07 4A 00 00 00 00 00 00 00 82 13 67 42 E9 03 08 00 2F 01 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 C1 87 C1 71[65]
            //------------------------|-bud-sw-|--------|--------|-bud-hw-|-case-sw|--------|-case-hw|
        
            // FF BC 00 51 59 65 00 4B 10 29 50 65 01 50 00 00 00 02 0F 20 02 00 06 01 08 07 02 00 00 00 00 00 0A 00 00 00 00 00 00 00 00 F4 3B 74 D9 12 01 00 60 00 00 00 00 00 00 00 41 00 00 00 00 00 00 00 40 57 8D 5A FA A2 06 00 34 00 00 00 00 00 00 00 95

            // FF B2 11 00 5D 64 00 02 00 06 02 00 E0 12 02 07（crc-X）
            // FF B2 54 00 5D 65 00 00 65 01 50 00 00 00 00 00 00 02 0E 20 02 00 06 01 04 01 02 00 00 00 00 00 41 00 00 00 00 00 00 00 40 57 8D 5A FA A2 06 00 34 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 33 DA 86 3B][65]
            //
            // FF B2 11 00 C5 64 00 36 1A 00 02 07 07 5D 2E C8 58
            // FF B2 54 00 C5 65 00 00 60 14 60 00 00 00 00 00 00 02 0E 20 36 1A 00 01 04 00 02 07 07 00 00 00 3C 00 00 00 00 00 00 00 00 8E 8B 0A F1 A2 06 00 03 01 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 3E 87 30 7C
            uint8_t para[3] = {3, 0x4B, 0x1E};
            if (is_using_p2())
            {
                para[0] = 3 - 2;
                para[1] = 0x4B - 2;
                para[2] = 0x1E - 2;
            }

            if(bud_str[bud].rx_load_len == para[0])//未出现
            {
                // FF BC 00 0F 57 64 00 09 02 00 06 02 00 00 B6
                // FF BC 00 09 57 65 00 03 7C
            }
            else if(bud_str[bud].rx_load_len == para[1])//长度为65
            {
                is_recv_65_len4B[bud] = 1;
            }
            else if(bud_str[bud].rx_load_len == para[2])//未出现
            {
                if (bud == BUD_ID_LFET)
                {
                    //-----------------------------------------------------------------------------------------|--------------|
                    bytes_copy(&(bsys_l.scp_fw[0]), &(bud_str[bud].rx_buffer[8 + 21]), 3); // 03 07 02
                    bytes_copy(&(bsys_l.scp_arch[0]), &(bud_str[bud].rx_buffer[8 + 24]), 3);
                }
                else
                {
                    bytes_copy(&(bsys_r.scp_fw[0]), &(bud_str[bud].rx_buffer[8 + 21]), 3); 
                    bytes_copy(&(bsys_r.scp_arch[0]), &(bud_str[bud].rx_buffer[8 + 24]), 3);
                }
            }       
#else

            if(bud_str[bud].rx_load_len == 3)
            {
                // FF BC 00 0F 57 64 00 09 02 00 06 02 00 00 B6
                // FF BC 00 09 57 65 00 03 7C
            }
            else if(bud_str[bud].rx_load_len == 0x4B)
            {
                is_recv_65_len4B[bud] = 1;
                // DEBUG_LOG("[bud %s recv-65-len4B]\n", bud == BUD_ID_LFET ? "L" : "R");
                // FF BC 00 0F 59 64 00 09 02 00 06 02 00 00 39
                // FF BC 00 51 59 65 00 4B 10 29 50 65 01 50 00 00 00 02 0F 20 02 00 06 01 08 07 02 00 00 00 00 00 0A 00 00 00 00 00 00 00 00 F4 3B 74 D9 12 01 00 60 00 00 00 00 00 00 00 41 00 00 00 00 00 00 00 40 57 8D 5A FA A2 06 00 34 00 00 00 00 00 00 00 95
            }
            else if(bud_str[bud].rx_load_len == 0x1E)
            {
                if (bud == BUD_ID_LFET)
                {
                    // FF BC 00 24 03 65 00 1E 03 07 02 00 00 00 02 06 04 01 00 00 01 07 07 01 07 07 00 00 01 03 04 01 01 06 00 C1
                    //-----------------------------------------------------------------------------------------|--------------|
                    bytes_copy(&(bsys_l.scp_fw[0]), &(bud_str[bud].rx_buffer[8 + 21]), 3); // 03 07 02
                    bytes_copy(&(bsys_l.scp_arch[0]), &(bud_str[bud].rx_buffer[8 + 24]), 3);
                }
                else
                {
                    bytes_copy(&(bsys_r.scp_fw[0]), &(bud_str[bud].rx_buffer[8 + 21]), 3); 
                    bytes_copy(&(bsys_r.scp_arch[0]), &(bud_str[bud].rx_buffer[8 + 24]), 3);
                }
            }
#endif

            bud_state[bud]++;
            break;  
        case cmd_67:
            bud_state[bud]++;
            break;  
        //协议1（57）
        //FF BC 00 24 5E 57 00 1E 90 62 3F 36 18 DA 90 62 3F 29 8B A4 65 01 50 00 00 00 02 0F 20 88 21 48 02 00 06 0B 
        //协议2
        //FF B2 4C 00 05 6B 00 00 AC 90 85 82 7D 8E D8 A2 5E 11 97 AC 65 01 50 00 00 00 02 0E 20 88 21 68 01 04 01 41 00 40 57 8D 5A FA A2 06 00 34 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 62 1D 41 FA

        //协议2
        //FF BC 00 49 20 6B 00 43 AC 90 85 82 7D 8E D8 A2 5E 11 97 AC 65 01 50 00 00 00 02 0E 20 9A 21 00 00 00 00 41 00 40 57 8D 5A FA A2 06 00 34 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 D1
        //--------------|--------|-----------------|-----------------|--------|--------|--------|--------|--------|
        //---------------------------------------------------------------act-----pend-----hv------状态----case_pend

        //P2
        //FF B2 4C 00 11 6B 00 00 C4 35 D9 02 0C 4A 00 00 00 00 00 00 74 05 D0 00 00 00 03 14 20 80 A1 C8 00 00 00 4A 00 82 13 67 42 E9 03 08 00 2F 01 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 02 00 00 00 00 FF B1 E8 38 
        //--------------|--------|-----------------|-----------------|--------|--------|--------|--------|--------|
        //---------------------------------------------------------------act-----pend-----hv------状态----case_pend
#if SUPPORT_P2
        case cmd_6B:
            if((is_mac_data_avilable(bsys_l.ba) && bud == BUD_ID_LFET)
            || (is_mac_data_avilable(bsys_r.ba) && bud == BUD_ID_RIGHT))
            {
                bud_update_set_ver_flag(bud, 1); // 只要有一次就行，其他缓存 bud_info
            }

            bud_flag[bud] |= BUD_FLAG_GET_BUD_INFO;
            if(bud_str[bud].rx_load_len >4)
            {
#if KEEP_RADIO_ON_WHEN_BUD_IN
                bud_in_reset_count[bud]++;
#endif
                if (bud == BUD_ID_LFET)
                {
                    bytes_copy(&(bsys_l.ba[0]), &(bud_str[bud].rx_buffer[8]), 6);
                    bytes_copy(&(bsys_l.ca[0]), &(bud_str[bud].rx_buffer[8 + 6]), 6);
                    bytes_copy(&(bsys_l.fv[0]), &(bud_str[bud].rx_buffer[8 + 12]), 3);//active 
                    bytes_copy(&(bsys_l.fu[0]), &(bud_str[bud].rx_buffer[8 + 15]), 3);//pend
#if SUPPORT_PRO1_CP
                    bytes_copy(&(bsys_l.hv[0]), &(bud_str[bud].rx_buffer[8 + 18]), 3);//hv
#endif
                }
                else
                {
                    bytes_copy(&(bsys_r.ba[0]), &(bud_str[bud].rx_buffer[8]), 6);
                    bytes_copy(&(bsys_r.ca[0]), &(bud_str[bud].rx_buffer[8 + 6]), 6);
                    bytes_copy(&(bsys_r.fv[0]), &(bud_str[bud].rx_buffer[8 + 12]), 3);
                    bytes_copy(&(bsys_r.fu[0]), &(bud_str[bud].rx_buffer[8 + 15]), 3);
#if SUPPORT_PRO1_CP
                    bytes_copy(&(bsys_r.hv[0]), &(bud_str[bud].rx_buffer[8 + 18]), 3);
#endif
                }

                uint8_t bud_info_len = bud_str[bud].rx_load_len - 3;
                if (bud_info_len > BUD_INFO_LEN_P2)
                {
                    bud_info_len = BUD_INFO_LEN_P2;
                }
                bytes_copy(&(bud_info[bud][0]), &(bud_str[bud].rx_buffer[8]), bud_info_len);

                // #define TEST_BLE_ADV 1
                // #if TEST_BLE_ADV
                //                 bud_info[bud][BUD_FLAG_B2_POS] &= ~BUD_FLAG_B2_BLE_AD;
                // #endif
#if DEBUG_BUD_STATE
                DEBUG_LOG("[%s: %02X %02X %02X]", bud == BUD_ID_LFET ? "L" : "R", bud_info[bud][BUD_FLAG_B1_POS], bud_info[bud][BUD_FLAG_B2_POS], bud_info[bud][23]);
#endif
#if DEBUG_MASTER
                DEBUG_LOG("[master:L(%d),R(%d) pair:L(%d),R(%d) reset:L(%d),R(%d) dfu:L(%d),R(%d) ad:L(%d),R(%d)]\n",
                          (bud_info[BUD_ID_LFET][BUD_FLAG_B1_POS] & BUD_FLAG_B1_MASTER) > 0 ? 1 : 0,
                          (bud_info[BUD_ID_RIGHT][BUD_FLAG_B1_POS] & BUD_FLAG_B1_MASTER) > 0 ? 1 : 0,
                          (bud_info[BUD_ID_LFET][BUD_FLAG_B1_POS] & BUD_FLAG_B1_PAIRING) > 0 ? 1 : 0,
                          (bud_info[BUD_ID_RIGHT][BUD_FLAG_B1_POS] & BUD_FLAG_B1_PAIRING) > 0 ? 1 : 0,
                          (bud_info[BUD_ID_LFET][BUD_FLAG_B1_POS] & BUD_FLAG_B1_RESET) > 0 ? 1 : 0,
                          (bud_info[BUD_ID_RIGHT][BUD_FLAG_B1_POS] & BUD_FLAG_B1_RESET) > 0 ? 1 : 0,
                          (bud_info[BUD_ID_LFET][BUD_FLAG_B1_POS] & BUD_FLAG_B1_BLE_DFU) > 0 ? 1 : 0,
                          (bud_info[BUD_ID_RIGHT][BUD_FLAG_B1_POS] & BUD_FLAG_B1_BLE_DFU) > 0 ? 1 : 0,
                          (bud_info[BUD_ID_LFET][BUD_FLAG_B2_POS] & BUD_FLAG_B2_BLE_AD) > 0 ? 1 : 0,
                          (bud_info[BUD_ID_RIGHT][BUD_FLAG_B2_POS] & BUD_FLAG_B2_BLE_AD) > 0 ? 1 : 0
                          );
#endif
            }
            bud_state[bud] = bud_state_54_case_bat;

#if DEBUG_MAC
            DEBUG_LOG("[mac(L)][");
            uint8_t len = 12;
            uint8_t i;
            for (i = 0; i < len - 1; i++)
            {
                DEBUG_LOG("%02X ", bsys_l.ba[i]);
            }
            DEBUG_LOG("]\n");
            DEBUG_LOG("[mac(R)][");
            for (i = 0; i < len - 1; i++)
            {
                DEBUG_LOG("%02X ", bsys_r.ba[i]);
            }
            DEBUG_LOG("]\n");
#endif
        //FF BC 00 49 20 6B 00 43 AC 90 85 82 7D 8E D8 A2 5E 11 97 AC 65 01 50 00 00 00 02 0E 20 9A 21 00 00 00 00 41 00 40 57 8D 5A FA A2 06 00 34 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 D1
        //--------------|--------|-----------------|-----------------|--------|--------|--------|--------|--------|
        //---------------------------------------------------------------act-----pend-----hv------状态----case_pend
        
        //FF BC 00 24 5E 57 00 1E 90 62 3F 36 18 DA 90 62 3F 29 8B A4 65 01 50 00 00 00 02 0F 20 88 21 48 02 00 06 0B （协议1，57）
        //--------------|--------|-----------------|-----------------|----------------------------|
        //----------------------------------------------------------------------------------------A:bit1:1 master 8:bit1:0 slave

            if (bud_uart_is_connect(BUD_ID_LFET) && bud_uart_is_connect(BUD_ID_RIGHT))
            {
                if ((bud_info[BUD_ID_LFET][BUD_FLAG_B1_POS] & BUD_FLAG_B1_MASTER) == (bud_info[BUD_ID_RIGHT][BUD_FLAG_B1_POS] & BUD_FLAG_B1_MASTER))
                {
                    // if(bud_update_is_updating() == 0)
                    if (is_in_dfu() == 0)
                    {
                        bud_uart_tx_retry(BUD_ID_LFET, cmd_5A_set_role, 3);
                        bud_uart_tx_retry(BUD_ID_RIGHT, cmd_5A_set_role, 3);
                    }

                    // bud_cmd_tx(BUD_ID_LFET,cmd_5A_set_role);
                    // bud_flag_handler(BUD_ID_LFET);
                    // bud_cmd_tx(BUD_ID_RIGHT,cmd_5A_set_role);
                    // bud_flag_handler(BUD_ID_RIGHT); //？？--BUD_ID_RIGHT没返回
                }
            }
            break;
#endif

        case cmd_53:
            bud_state[bud]=bud_state_64_version;;
            break;

#if SUPPORT_P2_TEST
        case cmd_01:
        case cmd_03:
        case cmd_93:
#endif

        case cmd_97:
        case cmd_7F:
        case cmd_D1:
            bud_state[bud]++;
            break;


        case cmd_71:
            // G---> 47,
            // N---> 4e,
            // 2---> 32,
            // M---> 4d,
            // F---> 46,
            // T---> 54,
            // 7---> 37,
            // F---> 46,
            // J---> 4a,
            // J---> 4a,
            // N---> 4e,
            // V---> 56
            // FF B2 00 16 7E 71 00 10 47 4E 32 4D 46 54 37 46 4A 4A 4E 56 00 75
            memset(&(bsys_l.sn[0]),0,20);
            memset(&(bsys_r.sn[0]),0,20);
            if (bud == BUD_ID_LFET)
                bytes_copy(&(bsys_l.sn[0]), &(bud_str[bud].rx_buffer[8]), 12); 
            else
                bytes_copy(&(bsys_r.sn[0]), &(bud_str[bud].rx_buffer[8]), 12);

#if DEBUG_BUD_SN
            {
                uint8_t sn[20];
                memset(sn, 0, 20);
                uint8_t *_sn = (bud == BUD_ID_LFET) ? &(bsys_l.sn[0]) : &(bsys_r.sn[0]);
                bytes_copy(&(sn[0]), _sn, 12);
                DEBUG_LOG("[bud %s sn:%s]\n", bud == BUD_ID_LFET ? "L" : "R", _sn);
            }
#endif
            break;

#if SUPPORT_P2
        case cmd_13:

#if SUPPORT_P2_CMD12
            // FF B2 0D 00 A3 12 00 1E 01 8A 6A 30 F1
            // FF B2 0E 00 A3 13 00 00 1E 01 F0 D4 80 17 //配对时候的特定包

            // [FF B2 58 00 3C 13 00 00 1D 01 D0 B1 02 00 4A 00 00 41 00 04 F9 30 63 3E A0 24 1E 57 E7 06 31 75 43 C9 A5 A0 E6 81 11 57 3A 26 11 7B F7 61 39 F2 52 E8 D4 F5 FB CC 19 7B FD B3 B5 B3 B2 9C 9E 57 BF 05 91 79 1A B5 C9 AC 15 91 37 1B 5E B1 0A 69 65 A6 33 41 81_86_A2_75_]
            //D0 B1 02 00 //ECDH 公钥 + 随机挑战
            if (bud_str[bud].rx_buffer[8] == 0x1E || bud_str[bud].rx_buffer[8] == 0x1D)
            {

                
                if (bud_str[bud].rx_buffer[9] == 0 && bud_str[bud].rx_total_len == 0x0E)//结束信号
                {
                    couple_info_exchange_step[bud] = 3; // 关闭cmd12
                }
                bud_info_cmd13_len = 0;
                if (bud_str[bud].rx_total_len > 0x0E)
                {
                    bud_info_cmd13_len = bud_str[bud].rx_total_len - 0x0e;
#if P2_SHOW_CMD13_TYPE
                    extern u8 cmd_13_cout;
                    cmd_13_cout++;
                    if (bud_str[bud].rx_buffer[10] == 0xD0 && bud_str[bud].rx_buffer[11] == 0xB1)
                    {
                        const char *type_str;
                        switch (bud_str[bud].rx_buffer[12])
                        {
                            case 0x02: type_str = "challenge"; break;
                            case 0x03: type_str = "cert_chain"; break;
                            case 0x04: type_str = "cert"; break;
                            case 0x05: type_str = "signature"; break;
                            case 0x06: type_str = "auth_token"; break;
                            case 0x07: type_str = "auth_token2"; break;
                            default:   type_str = "unknown"; break;
                        }
                        DEBUG_LOG("[couple cmd_13:%d(%d) type:%02X(%s) ]\n", bud_info_cmd13_len, cmd_13_cout,bud_str[bud].rx_buffer[12], type_str);
                    }
#else
                        DEBUG_LOG("[couple cmd_13:%d]\n", bud_info_cmd13_len);
#endif

                    bytes_copy(&(bud_info_cmd13_recv[0]), &(bud_str[bud].rx_buffer[10]), bud_info_cmd13_len);
                }

                bud_state[bud]++;
                break;
            }
#endif

            if(bud_str[bud].rx_load_len > 3)
            {

                // FF B2 18 00 75 13 00 00 01 01 7E 00 06 80 01 00 00 00 3C 3D 46 99 D7 8E
                //-----------------------|------------------------------------------------
                //-----------------------|--|--|---------------------------
                // len = 0x18-10-3


                //FF B2 0F 00 09 13 00 00 01 01 90 95 F6 4F AA (情况2--只有一个有效数据 90)
                //-----------------------|------------------------------------------------
                //-----------------------|--|--|---------------------------
                uint8_t len = bud_str[bud].rx_load_len - 3; // 2字节长度和1字节校验和固定 02 01


                bud_update_set_len(0, len);

#if TEST_DFU
                if(event.test == 1)
                {
                    if (bud_str[bud].rx_load_len > 100)
                    {
                        DEBUG_LOG("[DFU test]\n");   
                    }
                }
#endif 

                bytes_copy(&(bud_update[0]), &(bud_str[bud].rx_buffer[8 + 2]), len);
                bud_update_set_flag(bud, 1);
                event.dfu_get_vaild = 1;
#if DEBUG_DFU
                //FF BC 00 13 47 D9 00 0D 02 01 7E 00 04 05 00 02 31 C4 B8
                //-------------------------------1~~~~~~~~~~~~~~~~~~~~8
                if(bud_update_get_len(bud) == 8 && bud_update[3] == 5)
                {
                    set_dfu_trans_num((bud_update[4] << 16) + (bud_update[5] << 8) + bud_update[6]);
                }
                // else
                // {
                //     set_dfu_trans_num(-1);
                // }


                // if (bud_str[bud].rx_load_len > 100)
                // {
                //     ++d9_long_count;
                // }
                DEBUG_LOG("[DFU (%s) - recv(len:%3d, count:%6d(addr:%6d)]\n",bud==BUD_ID_LFET?"L":"R",len, ++d9_count, get_dfu_trans_num());
                // DEBUG_LOG("[DFU (%s) - recv(len:%3d, count:%6d(long:%6d addr:%6d)]\n",bud==BUD_ID_LFET?"L":"R",len, ++d9_count, d9_long_count, get_dfu_trans_num());

#if DEBUG_DFU_D9
                uint8_t *_s = &(bud_update[0]);
                DEBUG_LOG("[DFU (%s)][",bud==BUD_ID_LFET?"L":"R");
                for (uint8_t i = 0; i < len; i++)
                {
                    DEBUG_LOG("%02X ", _s[i]);
                }
                DEBUG_LOG("]\n");
#endif
#endif

            }
            else
            {
                // FF B2 0E 00 0A 13 00 00 01 01 79 A7 B7 B5 （无数据）
                //-----------------------|--|--|---------------------------

                // FF BC 00 0B 10 D9 00 05 02 01 37（满）
                bud_update_set_flag(bud, 0);
                if(bud_str[bud].rx_buffer[8+1] == 2)
                {
                    event.dfu_done = 1;
                    d9_count = 0;
                    // d9_long_count = 0;
                    DEBUG_LOG("[DFU - update done]\n");
                }
            }
            bud_state[bud]++;
            break;
#endif

        case cmd_D9:
            if(bud_str[bud].rx_load_len > 5)
            {
                // FF BC 00 11 1A D9 00 0B 02 01 7E 00 02 01 00 FD 8D
                //-------------------|--|--|--|--------------------|
                // len = b-3-2
                uint8_t len = bud_str[bud].rx_load_len - 5; // 2字节长度和1字节校验和固定 02 01
                bud_update_set_len(0, len);

#if TEST_DFU
                if(event.test == 1)
                {
                    if (bud_str[bud].rx_load_len > 100)
                    {
                        // // event.test = 0;
                        // bud_str[bud].rx_buffer[8 + 2] ++;
                        // bud_str[bud].rx_buffer[8 + 3] ++;
                        // bud_str[bud].rx_buffer[8 + 4] ++;
                        DEBUG_LOG("[DFU test]\n");   
                    }
                }
#endif 


                bytes_copy(&(bud_update[0]), &(bud_str[bud].rx_buffer[8 + 2]), len);
                bud_update_set_flag(bud, 1);
                event.dfu_get_vaild = 1;
#if DEBUG_DFU
                //FF BC 00 13 47 D9 00 0D 02 01 7E 00 04 05 00 02 31 C4 B8
                //-------------------------------1~~~~~~~~~~~~~~~~~~~~8
                if(bud_update_get_len(bud) == 8 && bud_update[3] == 5)
                {
                    set_dfu_trans_num((bud_update[4] << 16) + (bud_update[5] << 8) + bud_update[6]);
                }


                // if (bud_str[bud].rx_load_len > 100)
                // {
                //     ++d9_long_count;
                // }
                DEBUG_LOG("[DFU (%s) - recv(len:%3d, count:%6d(addr:%6d)]\n",bud==BUD_ID_LFET?"L":"R",len, ++d9_count, get_dfu_trans_num());
                // DEBUG_LOG("[DFU (%s) - recv(len:%3d, count:%6d(long:%6d addr:%6d)]\n",bud==BUD_ID_LFET?"L":"R",len, ++d9_count, d9_long_count, get_dfu_trans_num());

#if DEBUG_DFU_D9
                uint8_t *_s = &(bud_update[0]);
                DEBUG_LOG("[DFU (%s)][",bud==BUD_ID_LFET?"L":"R");
                for (uint8_t i = 0; i < len; i++)
                {
                    DEBUG_LOG("%02X ", _s[i]);
                }
                DEBUG_LOG("]\n");
#endif
#endif

            }
            else
            {
                // FF BC 00 0B 10 D9 00 05 02 01 37
                bud_update_set_flag(bud, 0);
                // FF BC 00 0B 10 D9 00 05 02 02 xx
                if(bud_str[bud].rx_buffer[8+1] == 2)
                {
                    event.dfu_done = 1;
                    d9_count = 0;
                    // d9_long_count = 0;
                    DEBUG_LOG("[DFU - update done]\n");
                }
            }
            bud_state[bud]++;
            break;  

#if SUPPORT_P2
        case cmd_11:
            bud_state[bud]++;
            d9_count = 0;
            // d9_long_count = 0;
            break;  
#endif

        case cmd_DB:
            bud_state[bud]++;
            d9_count = 0;
            // d9_long_count = 0;
            break;  
 
 #if P2_FIRST_RECV_1D
        case cmd_1D:
            // FF B2 0F 00 04 1C 90 00 33 55 01 C8 E8 A2 A9 
            // FF B2 0D 00 04 1D 90 00 01 FB CC 59 6F //通讯异常 01（正常是41）
            extern u8 cmd_1C_step;
            if(cmd_1C_step == 1)
            {
                event.first_recv_1d[bud] = 0;
                if(bud_str[bud].rx_buffer[8] == 1 || bud_str[bud].rx_buffer[8] == 0x41)
                {
                    event.first_recv_1d[bud] = bud_str[bud].rx_buffer[8];
#if DEBUG_P2_FIRST_RECV_1D
                    DEBUG_LOG("[recv 1D: %02X ][1D]\n", bud_str[bud].rx_buffer[8]);
#endif
                }
            }
             
            bud_state[bud]++;
            break;
#endif

        default:
#if SUPPORT_P2_TEST
            if (cmd <= cmd_DB)
            {
                bud_state[bud]++;
            }
#endif
            break;
    }
}

// void bud_manage(void)
// {
//     bud_state_manage(BUD_ID_LFET);
//     bud_flag_handler(BUD_ID_LFET);
//     bud_state_manage(BUD_ID_RIGHT);
//     bud_flag_handler(BUD_ID_RIGHT);
// }


#define SRAM2_START_ADDR   0x20004000
#define SRAM2_SIZE         (1024*8)


void test_init_green()
{
    GPIO_InitType GPIO_InitStructure;
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = LED_GREEN_PIN;
    GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(LED_GREEN_PORT, &GPIO_InitStructure);
    // gpio_off(LED_GREEN_PORT,LED_GREEN_PIN);
}


// void sleep_test(void)
// {
//     delay_ms(2000); //可以上电时候，有足够时间（非休眠态）烧录程序
//     DBG_ConfigPeriph(DBG_STOP, ENABLE);
//     while(1)
//     {
//         test_init_green();
//         //gpio_on(TEST_LED_GREEN_PORT,TEST_LED_GREEN_PIN);
//         gpio_off(LED_GREEN_PORT,LED_GREEN_PIN);
//         gpio_on(LED_GREEN_PORT,LED_GREEN_PIN);
//         delay_ms(10);
//         gpio_off(LED_GREEN_PORT,LED_GREEN_PIN);

//         case_sleep();
        
//     }

// }

// void bud_manage_test(void)    
// {
//     bud_state[BUD_ID_LFET] = bud_state_wakeup;
//     bud_state[BUD_ID_RIGHT] = bud_state_wakeup;
//     bud_wakeup(BUD_ID_LFET);
//     bud_wakeup(BUD_ID_RIGHT);
//     uint8_t get;
//     uint8_t str[]={0xFF,0xBC,0x00,0x09,0x7E,0x5E,0x00,0x03,0x9F};
//     uint16_t led_cont=0;
//     bat_charge_en();
    
//     gpio_on(DEAD_CASE_L_PORT,DEAD_CASE_L_PIN);//LDO 量产删除
//     while(1)
//     {
//         led_cont++;
//         lightning_en_cmd(ACC1_ID0_PORT,ACC1_ID0_PIN);
//         lightning_en_cmd(ACC2_ID1_PORT,ACC2_ID1_PIN);
//         if(0==(led_cont%16)){
//             gpio_on(LED_RED_PORT,LED_RED_PIN);
//             gpio_off(LED_BLUE_PORT,LED_BLUE_PIN);
//             gpio_off(LED_GREEN_PORT,LED_GREEN_PIN);
//         }
//         if(4==(led_cont%16)){
//             gpio_off(LED_RED_PORT,LED_RED_PIN);
//             gpio_on(LED_BLUE_PORT,LED_BLUE_PIN);
//             gpio_off(LED_GREEN_PORT,LED_GREEN_PIN);
//         }
//         if(8==(led_cont%16)){
//             gpio_off(LED_RED_PORT,LED_RED_PIN);
//             gpio_off(LED_BLUE_PORT,LED_BLUE_PIN);
//             gpio_on(LED_GREEN_PORT,LED_GREEN_PIN);
//         }
//         if(12==(led_cont%16)){
//             gpio_off(LED_RED_PORT,LED_RED_PIN);
//             gpio_off(LED_BLUE_PORT,LED_BLUE_PIN);
//             gpio_off(LED_GREEN_PORT,LED_GREEN_PIN);
//         }
//         delay_ms(200);
//         // bud_manage();
//         key_check();
//         lid_check();
//         get_charging();
//     }
// }
