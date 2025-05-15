#include "app_bud_uart.h"


// typedef enum
// {
//     APP_UART_STATE_IDLE,
//     // APP_UART_STATE_WAKEUP,
//     // APP_UART_STATE_WAIT_WAKEUP_DONE,
//     APP_UART_STATE_TX_START,
//     APP_UART_STATE_TX,
//     // APP_UART_STATE_RX,
//     // APP_UART_STATE_RX_FAIL,
// } app_uart_state_t;

#define RETRY_TIME 3

typedef struct
{
    uint8_t is_connect;
    // uint8_t is_connect_count;
    // uint8_t is_connect_old;

    uint8_t is_fault;
    uint8_t err_count;//出错计数

    uint8_t test_once;//
    // app_uart_state_t state;
    // app_uart_state_t _state_old;
    // uint8_t _cmd_index;//命令序列的指令的索引
    // uint8_t _cmds_id;//命令序列的ID
    // uint8_t _retry_count;
    // uint8_t _delay_count;//命令发送 间隔计数-不精准
    // uint8_t _is_send_done;
}app_bud_uart_t;

app_bud_uart_t bud_uart[2];


uint8_t bud_uart_get_err_cout_in_cmd(uint8_t bud_id)
{
    return bud_uart[bud_id].err_count;
}


uint8_t bud_uart_LR_disconnect()
{
    uint8_t ret = 0;
    ret = (bud_uart[BUD_ID_LFET].is_connect == 0 && bud_uart[BUD_ID_RIGHT].is_connect == 0);
    return ret;
}


void set_bud_disconn(uint8_t bud_id)
{
    bud_uart[bud_id].is_connect = 0;
}


#if CMD_DISCONN_TIMEOUT
uint8_t cmd_timeout[2] = {0,0};
#define _CMD_DISCOON_COUNT_MAX 5
void cmd_disconn_factory_mode_handle()
{
    uint8_t last[2];
    last[BUD_ID_LFET] = bud_uart[BUD_ID_LFET].is_connect;
    last[BUD_ID_RIGHT] = bud_uart[BUD_ID_RIGHT].is_connect;
    if (cmd_timeout[BUD_ID_LFET] < _CMD_DISCOON_COUNT_MAX)
    {
        bud_uart[BUD_ID_LFET].is_connect = 1;
    }
    if (cmd_timeout[BUD_ID_RIGHT] < _CMD_DISCOON_COUNT_MAX)
    {
        bud_uart[BUD_ID_RIGHT].is_connect = 1;
    }
    factory_mode_handle();
    bud_uart[BUD_ID_LFET].is_connect = last[BUD_ID_LFET];
    bud_uart[BUD_ID_RIGHT].is_connect = last[BUD_ID_RIGHT];
}

void cmd_disconn_update(uint8_t bud_id)
{
    if (is_cmd_state())
    {
        if (bud_uart[bud_id].is_connect)
        {
            cmd_timeout[bud_id] = 0;
        }
        else
        {
            cmd_timeout[bud_id]++;
        }
        if (cmd_timeout[bud_id] > _CMD_DISCOON_COUNT_MAX)
        {
            cmd_timeout[bud_id] = _CMD_DISCOON_COUNT_MAX;
        }
    }
}
void cmd_disconn_update_all()
{
    cmd_disconn_update(BUD_ID_LFET);
    cmd_disconn_update(BUD_ID_RIGHT);
}
#endif


// budR_cmd_tx_retry 
uint8_t bud_uart_tx_retry(uint8_t bud_id, bud_cmd_t cmd, uint8_t try)
{
#if USE_NEW_BORAD
    uint8_t ret = 1;//0--OK

    // if(is_lid_event())//
    //     return 2;


    set_bud_en_left_right(BUD_ID_LFET == bud_id);//左右耳选择，1左

    bud_uart[bud_id].err_count = 0;

#if MCO_MODE_1
    MCO_set(1); // MCO
    delay_ms(2);
#endif
    delay_10us(20);
    budLR_cmd_tx(bud_id, cmd);
#if MCO_MODE_1
    delay_us(2);
    MCO_set(0); // MCO
#endif

    ret = budLR_cmd_rx(bud_id);
    uint8_t cnt = 1;
    while(cnt < try)
    {
        cnt++;
        if(ret == 1)
        {
            //test
            // gpio_on(LED_GREEN_PORT,LED_GREEN_PIN);//B5 LED3 GREEN
            // delay_ms(2);
            // gpio_off(LED_GREEN_PORT,LED_GREEN_PIN);//B5 LED3 GREEN

            bud_uart[bud_id].err_count = cnt;
            bud_uart[bud_id].is_connect = 0;
#if MCO_MODE_1
            delay_ms(2);
            MCO_set(1); // MCO
#endif
            delay_10us(20);
            if (is_bud_gen1())//延时--提供成功率
            {
                delay_ms(2);
            }

// #if _FIX_BUG_1
//             if (is_in_dfu())
//             {
//                 delay_ms(10); //
//             }
// #endif

            bud_cmd_tx_retry(bud_id);
#if MCO_MODE_1
            delay_us(2);
            MCO_set(0); // MCO
#endif
 
            ret = budLR_cmd_rx(bud_id);
            if(ret == 0)
                bud_uart[bud_id].is_connect = 1;
// #if _TEST_2
//             factory_mode_handle();
// #endif
#if CMD_DISCONN_TIMEOUT
            if (is_cmd_state() )
            {
                cmd_disconn_factory_mode_handle();
            }
#endif
        }
        else
        {
            bud_uart[bud_id].is_connect = 1;
            if(cmd == cmd_54_bat)
                app_bud_set_in_box(bud_id, 1);
            break;
        }
    }

#if SUPPORT_P2_TEST
    if (try == 1)
    {
        if (ret == 0)
        {
            bud_uart[bud_id].is_connect = 1;
        }
    }
#endif
    // USART_ConfigInt(USART_budLR, USART_INT_RXDNE, DISABLE);

    
    // if(bud_uart[bud_id].is_connect != bud_uart[bud_id].is_connect_old)
    // {
    //     if(bud_uart[bud_id].is_connect_count++ > 3)
    //     {
    //         bud_uart[bud_id].is_connect_old = bud_uart[bud_id].is_connect;
    //         if (bud_id == BUD_ID_LFET )
    //         {
    //             if (bud_uart[bud_id].is_connect == 0)//只考虑断开时候
    //             {
    //                 event.bud_connect = bud_uart[bud_id].is_connect ? BUD_EVENT_CONNECT_LEFT : BUD_EVENT_DISCONNECT_LEFT;
    //                 DEBUG_LOG("[left %s]\n", event.bud_connect == BUD_EVENT_CONNECT_LEFT ? "connect" : "disconnect");
    //             }
    //         }
    //         if (bud_id == BUD_ID_RIGHT)
    //         {
    //             if (bud_uart[bud_id].is_connect == 0)//只考虑断开时候
    //             {
    //                 event.bud_connect = bud_uart[bud_id].is_connect ? BUD_EVENT_CONNECT_RIGHT : BUD_EVENT_DISCONNECT_RIGHT;
    //                 DEBUG_LOG("[right %s]\n", event.bud_connect == BUD_EVENT_CONNECT_RIGHT ? "connect" : "disconnect");
    //             }
    //         }
    //     }
    // }
    // else
    // {
    //     bud_uart[bud_id].is_connect_count = 0;
    // }
// #if _TEST_2
//     if(ret > 0)
//     {
//         ret = 1;
//     }
// #endif
    return ret;
#else
    // uint8_t ret = 1;//0--OK
    
    // // delay_ms(2);//
    // set_bud_en(bud_id == BUD_ID_LFET?BUD_ID_RIGHT:BUD_ID_LFET,0);//关闭另一个的bud_en
    // USART_Enable(bud_id == BUD_ID_LFET?USART_budL:USART_budR, ENABLE);//开启串口
    // set_bud_en(bud_id,1);
    // delay_10us(20);     
    // bud_cmd_tx(bud_id, cmd);
    // set_bud_en(bud_id,0);
    // ret = bud_cmd_rx(bud_id);

    // uint8_t cnt = 1;
    // while(cnt < try)
    // {
    //     cnt++;
    //     if(ret == 1)
    //     {
    //         bud_uart[bud_id].is_connect = 0;
    //         // delay_ms(2);//
    //         set_bud_en(bud_id,1);
    //         delay_10us(20);
    //         bud_cmd_tx_retry(bud_id);
    //         set_bud_en(bud_id,0);
    //         ret = bud_cmd_rx(bud_id);
    //     }
    //     else
    //     {
    //         bud_uart[bud_id].is_connect = 1;
    //         break;
    //     }
    // }
    // USART_ConfigInt(bud_id == BUD_ID_LFET?USART_budL: USART_budR, USART_INT_RXDNE, DISABLE);
    // return ret;
#endif
}

uint8_t bud_uart_is_connect(uint8_t bud_id)
{
    // return 1;
    return bud_uart[bud_id].is_connect;
}

//-------------------------------------------------

const uint8_t lid_open_cmd_list[] = {
#if SUPPORT_P2_CMD_TEST
    cmd_6A, 
    cmd_52_wakeupble, 
    cmd_54_bat, //P2发送这个会有断开风险
    cmd_96_sn,
#else
    // cmd_5E_ping, 
    cmd_64_case_ver, 
    cmd_54_bat, 
    cmd_56_case_lid, 
    cmd_52_wakeupble, 
    cmd_54_bat, 
    cmd_96_sn,
    cmd_56_case_lid, 
    // cmd_96_sn,
#endif
    };

const uint8_t lid_close_cmd_list[] = {
#if SUPPORT_P2_CMD_TEST
    cmd_6A, 
    cmd_54_bat, 
    cmd_96_sn,
#else
    // cmd_5E_ping, 
    // cmd_52_wakeupble, 
    cmd_64_case_ver, 
    cmd_54_bat, 
    cmd_56_case_lid, 
    cmd_54_bat, 
    cmd_56_case_lid, 
    cmd_54_bat, 
    cmd_96_sn,
    cmd_56_case_lid, 
    // cmd_52_wakeupble, 
#endif
    };

const uint8_t update_bt_list[] = {
    cmd_52_wakeupble, 
    // cmd_54_bat, //?
    // cmd_56_case_lid, //?
    };


const uint8_t update_info_list[] = {
#if SUPPORT_P2_CMD_TEST
    cmd_6A, 
    cmd_54_bat, //?
#else
    cmd_54_bat, //?
    cmd_56_case_lid, //?
#endif
    };

const uint8_t pair_cmd_list[] = {
    cmd_54_bat, //?
    cmd_56_case_lid, 
    cmd_56_case_lid, 
    cmd_50_key, 
    cmd_54_bat, //?
    cmd_56_case_lid, 
    cmd_56_case_lid, 
    };


const uint8_t ping_cmd_list[] = {
#if SUPPORT_P2_CMD_TEST
    cmd_6A, 
#else
    cmd_5E_ping, 
#endif
    };

const uint8_t wakeup_cmd_list[] = {
    cmd_5E_ping, 
    cmd_64_case_ver, 
    cmd_96_sn,
    cmd_56_case_lid, 
    cmd_56_case_lid, 
    };

#if FIRST_CONN_CMD
const uint8_t first_conn_cmd_list[] = { //0,2,64,96,54,6A
    cmd_64_case_ver, 
    cmd_96_sn,
    };
#endif

//重要指令，增加重发
const uint8_t important_cmd[] = {
    cmd_52_wakeupble, 
    cmd_50_key, 
    cmd_58, 
    // cmd_D8, 
    // cmd_D9, 
    cmd_7C,
};

uint8_t is_important_cmd(uint8_t cmd)
{
#if SUPPORT_P2
    if (cmd == cmd_D8 || cmd == cmd_D9 || cmd == cmd_DA || 
    cmd == cmd_12 || cmd == cmd_DA)
#else
    if (cmd == cmd_D8 || cmd == cmd_D9 || cmd == cmd_DA)
#endif
    {
// #if _TEST_2
//         return 0;
// #endif
        return 2;  
    }
    for(uint8_t i = 0; i < sizeof(important_cmd); i++)
    {
        if(important_cmd[i] == cmd)
        {
            return 1;
        }
    }
    return 0;
}

//------------------------------------

#if NO_SEND_LIST_WHEN_OUT_BOX
uint8_t send_when_in_box = 0;
void send_once_when_out_box()
{
    send_when_in_box = 1;
}
#endif


//发送指令集到左右耳
// bud_type: 10:左右耳; 0:BUD_ID_LFET; 1:BUD_ID_RIGHT;
void _app_uart_send_cmds_LR(uint8_t bud_type, const uint8_t *p_cmd, uint8_t len)
{
    const char *_s[] = {
    "OK",
    "ERR",
    "ERR(no bud)",
    "ERR(no power)",
    "ERR(fault)",
    "ERR(boost-level-err)",
    }; 

    uint8_t ret_l = 0;
    uint8_t ret_r = 0;
    for (uint8_t i = 0; i < len; i++)
    {
        if(is_lid_event())//
            return;
// #if SUPPORT_P2 && (SUPPORT_P2_USE_P1==0)
// #else
        if(is_bud_gen1())
// #endif
        {
            if(p_cmd[i] == cmd_96_sn)
            {
                continue;
            }
        }


        // if (p_cmd[i] == 0)
        //     continue;
#if KEEP_SEND_WHEN_ERR == 0
        if (ret_l == 0)
#endif
        {
            if (bud_type == BUD_ID_LFET || bud_type == 10)
                ret_l = app_uart_send_one_cmd(BUD_ID_LFET, p_cmd[i]);
#if KEEP_SEND_WHEN_ERR == 0
            if (app_bud_is_inbox(BUD_ID_LFET) == 0 && ret_l == 1 )
            {
                DEBUG_LOG("[left:%s(%d)][%2X]\n", _s[ret_l], bud_uart[BUD_ID_LFET].err_count, p_cmd[len - 1]);
            }
#endif
#if NO_SEND_LIST_WHEN_OUT_BOX
            if (app_bud_is_inbox(bud_type) == 0 && ret_l == 1 && send_when_in_box)
            {
                send_when_in_box = 0;
                return;
            }
#endif

#if NO_SEND_LIST_WHEN_DISCONN
            if (bud_uart_is_connect(BUD_ID_LFET) == 0 && ret_l == 1)
            {
                continue;
            }
#endif

        }
#if KEEP_SEND_WHEN_ERR == 0
        if (ret_r == 0)
#endif
        {
            if (bud_type == BUD_ID_RIGHT || bud_type == 10)
                ret_r = app_uart_send_one_cmd(BUD_ID_RIGHT, p_cmd[i]);
#if KEEP_SEND_WHEN_ERR == 0
            if (app_bud_is_inbox(BUD_ID_RIGHT) == 0 && ret_r == 1 )
            {
                DEBUG_LOG("[right:%s(%d)][%2X]\n", _s[ret_r], bud_uart[BUD_ID_RIGHT].err_count, p_cmd[len - 1]);
            }
#endif

#if NO_SEND_LIST_WHEN_DISCONN
            if (bud_uart_is_connect(BUD_ID_RIGHT) == 0 && ret_r == 1)
            {
                continue;
            }
#endif
        }
    }
    if (bud_type == BUD_ID_LFET)
    {
#if DEBUG_SHOW_LAST_CMD
        DEBUG_LOG("[left:%s(%d)][%2X]\n", _s[ret_l],bud_uart[BUD_ID_LFET].err_count,p_cmd[len - 1]);
#else
        DEBUG_LOG("[left:%s(%d)]\n", _s[ret_l],bud_uart[BUD_ID_LFET].err_count);
#endif
    }
    else if (bud_type == BUD_ID_RIGHT)
    {
#if DEBUG_SHOW_LAST_CMD
        DEBUG_LOG("[right:%s(%d)][%2X]\n", _s[ret_r],bud_uart[BUD_ID_RIGHT].err_count,p_cmd[len - 1]);
#else
        DEBUG_LOG("[right:%s(%d)]\n", _s[ret_r],bud_uart[BUD_ID_RIGHT].err_count);
#endif
    }
    else
    {
#if DEBUG_SHOW_LAST_CMD
        DEBUG_LOG("[left:%s(%d)%d  right:%s(%d)%d][%2X]\n",
                  _s[ret_l], bud_uart[BUD_ID_LFET].err_count, app_bud_is_inbox(BUD_ID_LFET),
                  _s[ret_r], bud_uart[BUD_ID_RIGHT].err_count, app_bud_is_inbox(BUD_ID_RIGHT), p_cmd[len - 1]);
#else
        DEBUG_LOG("[left:%s(%d)%d  right:%s(%d)%d]\n",
                  _s[ret_l], bud_uart[BUD_ID_LFET].err_count, app_bud_is_inbox(BUD_ID_LFET),
                  _s[ret_r], bud_uart[BUD_ID_RIGHT].err_count, app_bud_is_inbox(BUD_ID_RIGHT));
#endif
    }
}

#if INORGE_BOOST_WHEN_CMD_SEND
uint8_t no_boost_when_cmd_send = 0;
void set_no_boost_once()
{
    no_boost_when_cmd_send = 1;
}
#endif

#if SEND_WITHOUT_BOOST
uint8_t no_boost = 0;
void send_uart_no_boost()
{
    no_boost = 1;
}
#endif
//1.发送一条指令到一个耳机(cmd->bud)  //ret：0正常 1出错 2不在盒  3仓电池没电 4foult 5boost-level-err
uint8_t app_uart_send_one_cmd(uint8_t bud_id, uint8_t cmd)
{
    uint8_t ret = 1;
    uint8_t fault = 0;

    // bat_level_t level = get_case_bat_level();
    // if (level == BAT_EMPTY)//低电量不发送
    // {
    //     static bat_level_t level_old = -1;
    //     if(level_old != level)
    //         DEBUG_LOG("[case bat empty]\n");
    //     level_old = level;
    //     return 3;
    // }
#if CMD_DISCONN_TIMEOUT
    cmd_disconn_update(bud_id);
#endif
    // if( bud_uart[bud_id].is_fault == 1)
    // {
    //     return 4;
    // }
#if LOW_BAT_VOL_NO_BOOST
    if (is_vol_low_in_charge())
    {
        set_boost_en(BUD_ID_LFET, 0);
        set_boost_en(BUD_ID_RIGHT, 0);
        return 3;//退出发送，不会出现报错
    }
#endif


#if WIRELESS_CHG_0POWER //无线充0电启动
    if (get_charger_gp1() == 1 && is_con_in()==0) // 没有插线，也没有无线充电中 - （低电量）无线充电时候，可以开boost，不能通讯
    {
        if (is_case_org_vol_low_when_wireless_chg())
        {
            set_boost_en(BUD_ID_LFET, 0);
            set_boost_en(BUD_ID_RIGHT, 0);
            return 3;
        }
    }
#endif

#if BUD_CHECK_BY_ADC 
    if(app_bud_is_inbox(bud_id) == 0)
    {
        // return 2;
        return 1;//方便打印
    }
#endif

    if (cmd == cmd_52_wakeupble && is_lid_open() == 0) //升级时候，不发送关闭蓝牙
    {
        if (bud_info[bud_id][BUD_FLAG_B1_POS] & BUD_FLAG_B1_BLE_DFU)
        {
            return 1; 
        }
    }

// #if USE_BOOST_ADC 
//     uint8_t boost_level_ok = is_boost_level_ok();
//     if(boost_level_ok == 0)
//     {
//         DEBUG_LOG("[%s - boost level err]\n");
//         return 5;
//     }
// #endif


#if KEEP_SEND_WITHOUT_BUD_CHECK
    if(1)
#else
    if (app_bud_is_inbox(bud_id) 
    || bud_uart[bud_id].is_connect
    || bud_uart[bud_id].test_once
    )
#endif
    {
        // 备份boost/boost_en
		// 开启DEAD_CASE_L/MCO/选择BUD_EN_LEFT_RIGHT
		// tx-rx
		// 关闭DEAD_CASE_L/MCO/
		// 恢复boost/boost_en
        // io_store_before_send();
        // RCC_MCO_output_init();//设置MCO
        set_ldo(1);
#if MCO_MODE_2
        MCO_set(1);//MCO
#endif
        COM_GPIO_Configuration(); //比较器

        bud_uart[bud_id].test_once = 0;
#if USE_3V_BOOST_SEND_CMD
        if(is_3v_on(bud_id) == 0)
        {
            set_boost(1);
            if (is_boost_en_x_on(bud_id) == 0)
            {
                set_boost_en(bud_id, 1);
                delay_ms(100);
            }
        }
        else
        {
            bud_3v_boost(bud_id, 1);
        }
#else

#if INORGE_BOOST_WHEN_CMD_SEND
        if(no_boost_when_cmd_send == 0)
        {
#endif
        set_boost(1);
#if USE_DELAY_SEND_WHEN_5V_OFF

#if BUD_CHECK_BY_ADC == 0
        if (is_cmd_state() == 0)//cp模式下，不延时
#endif
        {
            if (is_boost_en_x_on(bud_id) == 0)
            {
                set_boost_en(bud_id, 1);
#if CP_DATA_SHOW
                factory_mode_handle();
                delay_ms(50); //
                factory_mode_handle();
                delay_ms(50); //
#else
                delay_ms(100);
#endif
            }
        }
#endif

        // //等待boost拉高
        // uint8_t count = 0;
        // while(gpio_read(BOOST_EN_PORT, BOOST_EN_PIN) == 0)
        // {
        //     if(count++ > 100)
        //     {
        //         break;
        //     }
        //     delay_us(100);
        // }
        // delay_ms(80);

        
        // set_boost_en(BUD_ID_LFET, 0); //
        // set_boost_en(BUD_ID_RIGHT, 0); //
        // set_boost_en(BUD_ID_LFET, 1); //
        // set_boost_en(BUD_ID_RIGHT, 1); //

#if SEND_WITHOUT_BOOST
        if (is_cmd_state()==0 || no_boost == 0)
        {
            set_boost_en(bud_id, 1); // 开启
        }
        no_boost = 0;
#else
        set_boost_en(bud_id, 1); // 开启
#endif
#if INORGE_BOOST_WHEN_CMD_SEND
        }
        no_boost_when_cmd_send = 0;
#endif

#endif//USE_3V_BOOST_SEND_CMD

        // set_boost_en(bud_id==BUD_ID_LFET?BUD_ID_RIGHT:BUD_ID_LFET, 0); // 开启
        // set_bud_en(bud_id, 1);
        //delay_us(10);
        // delay_ms(100);//不能立即发送
        // bat_charge_en();//TODO
        // ldo_en();

        // DEBUG_LOG("[%s - cmd: %02x]\n", bud_id == BUD_ID_LFET ? "LFET" : "RIGHT", cmd);

        // 耳机在盒，或者通讯正常，发送指令
        uint8_t retry = 4;

        if (is_bud_gen1())//延时--提供成功率
        {
            retry = 7;
        }
        uint8_t cmd_level = is_important_cmd(cmd);
        if(cmd_level == 2)
        {
// #if _FIX_BUG_1
//             retry = 250;//要配合CMD_DISCONN_TIMEOUT，否则卡顿
// #else
            retry = 30;
// #endif
        }
        else if(cmd_level == 1)
        {
            retry = 10;
        }

#if DFU_NO_LIMIT
        if (is_in_dfu() == 0)
        {
            if (is_cmd_state() || is_factory_state())
            {
                retry = 3;
            }
        }
#else
        if (is_cmd_state() || is_factory_state())
        {
            retry = 3;
        }
#endif


#if SUPPORT_P2_SEND_ONCE
            retry = 1;
#endif
        ret = bud_uart_tx_retry(bud_id, cmd, retry);
        // factory_mode_auto_1();

// #if SUPPORT_P2_TEST
//         delay_ms(100); //
// #endif
        // fault = get_fault(bud_id);
        // if(fault)
        // {
        //     DEBUG_LOG("[%s - fault]\n", bud_id == BUD_ID_LFET ? "LFET" : "RIGHT");
        //     bud_uart[bud_id].is_fault = 1;
        //     ret  = 4;
        // }
        // else
        // {
        //     bud_uart[bud_id].is_fault = 0;
        // }
        delay_us(100);

        // set_boost_en(BUD_ID_LFET, 0); //
        // set_boost_en(BUD_ID_RIGHT, 0); //

        // delay_ms(5); //
        // set_boost_en(bud_id, 0); //
        // set_ldo(0);
        delay_us(2);
#if MCO_MODE_2
        MCO_set(0);//MCO
#endif
        COMP_DeInit();//看有否影响
        // set_bud_en_left_right(0);
        // io_restore_after_send();
        if (is_cmd_delay_short())
        {
            delay_us(10);
        }
        else
        {
            // delay_us(100);
            delay_ms(2); //
        }
        
// #if TEST_DFU_TIMER
//         if (is_in_dfu())
//         {
//             delay_ms(2); //
//         }
// #endif
        // if(is_bud_gen1())
        // {
        //     delay_ms(2); //
        // }
    }
    // else
    // {
    //     set_boost_en(bud_id, 0); 
    //     ret = 2;//不在盒   
    // }
    // _debug_cmd(p_bud_uart->_cmds_id);
    return ret;
}

void app_uart_send_one_cmd_1(uint8_t bud_id, uint8_t cmd)
{  
     _app_uart_send_cmds_LR(bud_id, &cmd, 1);
}

//2.发送一个指令到左右耳 (cmd->buds)
void app_uart_send_one_cmd_LR(uint8_t cmd)
{
    const uint8_t _cmd[1] = {cmd};
    _app_uart_send_cmds_LR(10, _cmd, 1);
}

//发送指令集到一个耳机 (cmds->bud) 外部使用 app_uart_send_cmds
void _app_uart_send_cmds(uint8_t bud_id, const uint8_t *p_cmd, uint8_t len)
{
    _app_uart_send_cmds_LR(bud_id, p_cmd, len);
}

//3.发送指令集到一个耳机 (cmds->bud)
#define app_uart_send_cmds(bud_id, p_cmd)\
    _app_uart_send_cmds(bud_id, p_cmd, sizeof(p_cmd))


//4.发送指令集到左右耳 (cmds->buds)
#define app_uart_send_cmds_LR(p_cmd)\
    _app_uart_send_cmds_LR(10, p_cmd, sizeof(p_cmd))




//----------------------------------------

//断开/耳机不在 ，发送一次测试包
void bud_uart_test_once(uint8_t bud_id)
{
    // if (app_bud_is_inbox() == 0)
    // {
        bud_uart[bud_id].test_once = 1;
        app_uart_send_one_cmd_LR(cmd_5E_ping);
    // }
}

//发送开/关盖
void app_uart_lid_open(void)
{
    DEBUG_LOG("---------------------\n");
    DEBUG_LOG("[app_uart_lid_open]\n");
    DEBUG_LOG("---------------------\n");
#if NO_SEND_LIST_WHEN_OUT_BOX
    send_once_when_out_box();
#endif
    app_uart_send_cmds_LR(lid_open_cmd_list);
}

void app_uart_lid_close(void)
{
    DEBUG_LOG("---------------------\n");
    DEBUG_LOG("[app_uart_lid_close]\n");
    DEBUG_LOG("---------------------\n");
#if NO_SEND_LIST_WHEN_OUT_BOX
    send_once_when_out_box();
#endif
    app_uart_send_cmds_LR(lid_close_cmd_list);
}

//配对 
//要两个耳机都在，只发送一次
void app_uart_pair(void)
{
    set_roles_in_dfu();

#if PAIR_BUG_1
    if ((bud_info[BUD_ID_LFET][BUD_FLAG_B1_POS] & BUD_FLAG_B1_MASTER) == (bud_info[BUD_ID_RIGHT][BUD_FLAG_B1_POS] & BUD_FLAG_B1_MASTER)) // 主从一样，修改主从
    {
        app_uart_send_one_cmd_LR(cmd_5A_set_role); // 会导致配对时候，切换master，pair消失
    }
#else
    app_uart_send_one_cmd_LR(cmd_5A_set_role);//会导致配对时候，切换master，pair消失
#endif

    app_uart_send_one_cmd_LR(cmd_56_case_lid);

    DEBUG_LOG("[app_uart_pair]\n");

    if (bud_uart_is_connect(BUD_ID_LFET) && bud_uart_is_connect(BUD_ID_RIGHT))
    {
        uint8_t master_l = bud_info[BUD_ID_LFET][BUD_FLAG_B1_POS] & BUD_FLAG_B1_MASTER;
        uint8_t master_r = bud_info[BUD_ID_RIGHT][BUD_FLAG_B1_POS] & BUD_FLAG_B1_MASTER;
        if ((master_l == master_r) || is_case_open() == 0)
        {
            app_uart_send_one_cmd_LR(cmd_50_key);
        }
        else
        {
            if (master_l)
            {
                DEBUG_LOG("[app_uart_pair -L]\n");
                app_uart_send_one_cmd(BUD_ID_LFET, cmd_50_key);
            }
            if (master_r)
            {
                DEBUG_LOG("[app_uart_pair -R]\n");
                app_uart_send_one_cmd(BUD_ID_RIGHT, cmd_50_key);
            }
        }
    }
    else
    {
        app_uart_send_one_cmd_LR(cmd_50_key);
    }
}

//关闭--蓝牙（前提关闭盖子）
void app_uart_update(void)
{
    DEBUG_LOG("[update]\n");

    app_uart_send_cmds_LR(update_info_list);
    // // DEBUG_LOG_EN(1);
    // if (app_bud_is_inbox(BUD_ID_LFET) && bud_uart_is_connect(BUD_ID_LFET))
    // {
    //     app_uart_send_one_cmd_LR(cmd_54_bat);
    // }
}


#if FIRST_CONN_CMD
void app_uart_first(uint8_t bud_id)
{
    DEBUG_LOG("[first %s]",bud_id==BUD_ID_LFET?"L":"R");
    app_uart_send_cmds(bud_id, first_conn_cmd_list);
}
#endif

void app_uart_update_bt(void)
{
    DEBUG_LOG("[app_uart_update_bt]\n");
    app_uart_send_one_cmd_LR(cmd_52_wakeupble);
}

void app_uart_ping(void)
{
    DEBUG_LOG("[ping]\n");
    // DEBUG_LOG_EN(0);
    app_uart_send_one_cmd_LR(cmd_5E_ping);
    // DEBUG_LOG_EN(1);
}


// //一个指令
// void app_uart_set_role_left(void)
// {
//     DEBUG_LOG("[app_uart_set_role_left]\n");
//     app_uart_send_one_cmd_LR(cmd_5A_set_role);
// }

//长时间唤醒，发送
void app_uart_wakeup(void)
{
    DEBUG_LOG("[app_uart_wakeup]\n");
    app_uart_send_cmds_LR(wakeup_cmd_list);
}

//耳机复位
void app_uart_buds_reset(void)
{
    DEBUG_LOG("[app_uart_buds_reset]\n");
    app_uart_send_one_cmd_LR(cmd_5C_reset);
}

void app_uart_buds_sleep(void)
{
    DEBUG_LOG("[app_uart_buds_sleep]\n");
    app_uart_send_one_cmd_LR(cmd_7C);
}


void app_uart_54(void)
{
    app_uart_send_one_cmd_LR(cmd_54_bat);
}

// uint8_t clear_mac_count = 0;
void clear_bud_mac()
{
    app_uart_send_one_cmd_LR(cmd_7E);
}

void send_66()
{
    ver_compare_t ver = get_ver_compare();
    if (ver == VER_LEFT_NEW)
        app_uart_send_one_cmd_1(BUD_ID_RIGHT, cmd_66);
    if (ver == VER_RIGHT_NEW)
        app_uart_send_one_cmd_1(BUD_ID_LFET, cmd_66);
}

#if SUPPORT_PRO1_CP
void send_6A()
{
    app_uart_send_one_cmd_LR(cmd_6A);
}
#endif

// uint8_t get_dfu_bud()
// {
//     ver_compare_t ver = get_ver_compare();
//     if(ver == VER_LEFT_NEW)
//         return BUD_ID_RIGHT;
//     if(ver == VER_RIGHT_NEW)
//         return BUD_ID_LFET;
//     return -1;
// }



// buds_match_t match = get_bud_mac_match();
// if (match == BUDS_MAC_DISMATCH)
// {
//     DEBUG_LOG("[led dismatch:%d]\n", match);
//     event.bum_mac_dismatch = 1;
//     led_state_handle(event);
//     event.bum_mac_dismatch = 0;
// }

uint8_t is_fw_upgrate_mode = 0;
uint16_t is_fw_upgrate_mode_step = 0;

void fw_upgrate_start()
{
    is_fw_upgrate_mode = 1;
    is_fw_upgrate_mode_step = 1;
}

uint8_t is_fw_upgrate()
{
    return is_fw_upgrate_mode;
}


void fw_upgrate_update(app_event_t _event)
{
    ver_compare_t ver = get_ver_compare();
    if(is_fw_upgrate_mode == 0)
    {
        if(ver == VER_LEFT_RIGHT_NEW)//主动升级
        {
            is_fw_upgrate_mode = 1;
            is_fw_upgrate_mode_step = 3*4;
        }
    }

    if(is_fw_upgrate_mode)
    {
        if(is_lid_open() == 0)
        {
            uint8_t bud_to_upgrate = 0xff;
            // ver_compare_t ver = get_ver_compare();
            switch (ver)
            {
            case VER_LEFT_NEW://
                bud_to_upgrate = BUD_ID_RIGHT;
                break;

            case VER_RIGHT_NEW://
                bud_to_upgrate = BUD_ID_LFET;
                break;
                
            case FW_VER_SAME:
                is_fw_upgrate_mode = 0;
                is_fw_upgrate_mode_step = 1;
                return;
                break;

            case VER_LEFT_RIGHT_NEW://主版本一样，两个pending
            case FW_VER_WAIT_TRANS://主版本不同，有pending
                if ((bud_info[BUD_ID_LFET][BUD_FLAG_B1_POS] & BUD_FLAG_B1_MASTER) == 0)
                {
                    bud_to_upgrate = BUD_ID_LFET;
                }
                else if ((bud_info[BUD_ID_RIGHT][BUD_FLAG_B1_POS] & BUD_FLAG_B1_MASTER) == 0)
                {
                    bud_to_upgrate = BUD_ID_RIGHT;
                }
                break;
            }

            if (is_fw_upgrate_mode_step == 1)
            {
                // 设置更新者为从机
                if (bud_to_upgrate != 0xff)
                {
                    DEBUG_LOG("[couple sec:%s]\n", bud_to_upgrate == BUD_ID_LFET ? "L" : "R");
                    set_role(bud_to_upgrate, 0);
                    app_uart_send_one_cmd_1(bud_to_upgrate, cmd_5A_set_role);
                }
            }
            // else if (is_fw_upgrate_mode_step == 5 * 4)
            // {
            //     DEBUG_LOG("[couple 60]\n");
            //     app_uart_send_one_cmd_LR(cmd_60);

            // }
            // else if (is_fw_upgrate_mode_step == 7 * 4)
            // {
            //     DEBUG_LOG("[couple reset]\n");
            //     {
            //         set_boost_en(bud_to_upgrate, 0);
            //         // set_boost_en(BUD_ID_RIGHT, 0);
            //         delay_ms(1000); //
            //         set_boost_en(bud_to_upgrate, 1);
            //         // set_boost_en(BUD_ID_RIGHT, 1);
            //         delay_ms(200); //

            //         DEBUG_LOG("[couple 64]\n");
            //         reset_recv_65_len4B(BUD_ID_LFET);
            //         reset_recv_65_len4B(BUD_ID_RIGHT);
            //         for (uint8_t i = 0; i < 500; i++)
            //         {
            //             IWDG_ReloadKey();
            //             // send_66();
            //             if (check_recv_65_len4B(BUD_ID_LFET) == 0)
            //             {
            //                 set_dfu_tran_64_once(BUD_ID_LFET);
            //                 app_uart_send_one_cmd_1(BUD_ID_LFET, cmd_64_case_ver);
            //             }

            //             if (check_recv_65_len4B(BUD_ID_RIGHT) == 0)
            //             {
            //                 set_dfu_tran_64_once(BUD_ID_RIGHT);
            //                 app_uart_send_one_cmd_1(BUD_ID_RIGHT, cmd_64_case_ver);
            //             }
            //             if (check_recv_65_len4B(BUD_ID_LFET) && check_recv_65_len4B(BUD_ID_RIGHT))
            //             {
            //                 DEBUG_LOG("[couple 65  done]\n");
            //                 break;
            //             }
            //         }
            //     }
            // }
            else if (is_fw_upgrate_mode_step == 3 * 4)
            {
                // 从机发送
                DEBUG_LOG("[couple D0]\n");
                if (bud_to_upgrate != 0xff)
                {
                    DEBUG_LOG("[couple -sec:%s]\n", bud_to_upgrate == BUD_ID_LFET ? "L" : "R");
                    app_uart_send_one_cmd_1(bud_to_upgrate, cmd_D0);
                }
                else
                {
                    app_uart_send_one_cmd_LR(cmd_D0);
                }
                // if (ver == VER_LEFT_NEW)
                //     app_uart_send_one_cmd_1(BUD_ID_RIGHT, cmd_D0);
                // if (ver == VER_RIGHT_NEW)
                //     app_uart_send_one_cmd_1(BUD_ID_LFET, cmd_D0);
                DEBUG_LOG("[couple reset]\n");
                {
                    set_boost_en(bud_to_upgrate, 0);
                    // set_boost_en(BUD_ID_RIGHT, 0);
                    delay_ms(1000); //
                    set_boost_en(bud_to_upgrate, 1);
                    // set_boost_en(BUD_ID_RIGHT, 1);
                    delay_ms(200); //
                }

                DEBUG_LOG("[couple 64]\n");
                reset_recv_65_len4B(BUD_ID_LFET);
                reset_recv_65_len4B(BUD_ID_RIGHT);
                for (uint8_t i = 0; i < 100; i++)
                {
                    IWDG_ReloadKey();
                    // send_66();
                    if (check_recv_65_len4B(BUD_ID_LFET) == 0 && bud_uart_is_connect(BUD_ID_LFET))
                    {
                        set_dfu_tran_64_once(BUD_ID_LFET);
                        app_uart_send_one_cmd_1(BUD_ID_LFET, cmd_64_case_ver);
                    }

                    if (check_recv_65_len4B(BUD_ID_RIGHT) == 0 && bud_uart_is_connect(BUD_ID_RIGHT))
                    {
                        set_dfu_tran_64_once(BUD_ID_RIGHT);
                        app_uart_send_one_cmd_1(BUD_ID_RIGHT, cmd_64_case_ver);
                    }
                    if (check_recv_65_len4B(BUD_ID_LFET) && check_recv_65_len4B(BUD_ID_RIGHT))
                    {
                        DEBUG_LOG("[couple 65  done]\n");
                        break;
                    }
                }
            }
            else if (is_fw_upgrate_mode_step == 5 * 4)
            {
                is_fw_upgrate_mode = 0;
                is_fw_upgrate_mode_step = 1;
                return;
            }
            else
            {
                send_66();
                app_uart_send_one_cmd_LR(cmd_54_bat);
                app_uart_send_one_cmd_LR(cmd_56_case_lid);
                app_uart_send_one_cmd_LR(cmd_52_wakeupble);

            }

            if (_event.main_timer)
                is_fw_upgrate_mode_step++;
        }
    }
}

void app_uart_couple_1(void)
{ 
    uint8_t i;
    uint8_t j;
    DEBUG_LOG("[couple 1]\n");

    DEBUG_LOG("[couple 58-20]\n");
    set_cmd_58_send_len(0x26);//20
    app_uart_send_one_cmd_LR(cmd_58);
    app_uart_send_one_cmd_LR(cmd_56_case_lid);
    app_uart_send_one_cmd_LR(cmd_58);
    // send_66();

    for (i = 0; i < 30; i++)
    {
        IWDG_ReloadKey();
        // DEBUG_LOG("[couple 1--]\n");
        // app_uart_send_one_cmd_LR(cmd_54_bat);
        app_uart_send_one_cmd_LR(cmd_56_case_lid);
#if RUN_CMD_WHEN_COUPLE
    for (j = 0; j < 4; j++)
    {
        factory_mode_handle();
        delay_ms(50); //
    }
#else
    delay_ms(200);
#endif
        if(get_bud_info_58_9_feedback(BUD_ID_LFET) && get_bud_info_58_9_feedback(BUD_ID_RIGHT))
        {
            // DEBUG_LOG("[couple 1 done]\n");
            break;
        }
    }

    // ver_compare_t ver = get_ver_compare();

    // //设置更新者为从机
    // if(ver == VER_LEFT_NEW)
    // {
    //     DEBUG_LOG("[couple sec:R]\n");
    //     set_role(BUD_ID_RIGHT, 0);
    //     app_uart_send_one_cmd_1(BUD_ID_RIGHT, cmd_5A_set_role);
    // }
    // if (ver == VER_RIGHT_NEW)
    // {
    //     DEBUG_LOG("[couple sec:L]\n");
    //     set_role(BUD_ID_LFET, 0);
    //     app_uart_send_one_cmd_1(BUD_ID_LFET, cmd_5A_set_role);
    // }

    DEBUG_LOG("[couple 58-09]\n");
    set_cmd_58_send_len(0x0F);//09
    app_uart_send_one_cmd_LR(cmd_58);
    app_uart_send_one_cmd_LR(cmd_56_case_lid);
    app_uart_send_one_cmd_LR(cmd_58);
    // send_66();
#if RUN_CMD_WHEN_COUPLE
    for (j = 0; j < 2; j++)
    {
        factory_mode_handle();
        delay_ms(50); //
    }
#else
    delay_ms(100);
#endif

    app_uart_send_one_cmd_LR(cmd_56_case_lid);
#if RUN_CMD_WHEN_COUPLE
    for (j = 0; j < 2; j++)
    {
        factory_mode_handle();
        delay_ms(50); //
    }
#else
    delay_ms(100);
#endif
    app_uart_send_one_cmd_LR(cmd_56_case_lid);
#if RUN_CMD_WHEN_COUPLE
    for (j = 0; j < 2; j++)
    {
        factory_mode_handle();
        delay_ms(50); //
    }
#else
    delay_ms(100);
#endif
    send_66();

    // IWDG_ReloadKey();
    DEBUG_LOG("[couple 58-0D]\n");
    set_cmd_58_send_len(0x13);//0D
    app_uart_send_one_cmd_LR(cmd_58);
    app_uart_send_one_cmd_LR(cmd_56_case_lid);
    app_uart_send_one_cmd_LR(cmd_58);
    // send_66();
#if RUN_CMD_WHEN_COUPLE
    for (j = 0; j < 2; j++)
    {
        factory_mode_handle();
        delay_ms(50); //
    }
#else
    delay_ms(100);
#endif

    app_uart_send_one_cmd_LR(cmd_56_case_lid);
#if RUN_CMD_WHEN_COUPLE
    for (j = 0; j < 2; j++)
    {
        factory_mode_handle();
        delay_ms(50); //
    }
#else
    delay_ms(100);
#endif
    app_uart_send_one_cmd_LR(cmd_56_case_lid);
#if RUN_CMD_WHEN_COUPLE
    for (j = 0; j < 2; j++)
    {
        factory_mode_handle();
        delay_ms(50); //
    }
#else
    delay_ms(100);
#endif
    // send_66();

    // DEBUG_LOG("[couple 58-09]\n");
    // set_cmd_58_send_len(0x0F);//09
    // app_uart_send_one_cmd_LR(cmd_58);
    // app_uart_send_one_cmd_LR(cmd_56_case_lid);
    // app_uart_send_one_cmd_LR(cmd_58);
    // delay_ms(100);

    DEBUG_LOG("[couple -20]\n");
    set_cmd_58_send_len(0x26);//20
    app_uart_send_one_cmd_LR(cmd_58);
    app_uart_send_one_cmd_LR(cmd_56_case_lid);
    app_uart_send_one_cmd_LR(cmd_58);
#if RUN_CMD_WHEN_COUPLE
    for (j = 0; j < 40; j++)
    {
        factory_mode_handle();
        delay_ms(50); //
    }
#else
    delay_ms(50*40);
#endif
    // send_66();

    fw_upgrate_start();

    // for (uint8_t i = 0; i < 20; i++)
    // {
    //     if(bud_uart_is_connect(BUD_ID_LFET) && bud_uart_is_connect(BUD_ID_RIGHT))
    //         break;
    //     IWDG_ReloadKey();
    //     // send_66();
    //     app_uart_send_one_cmd_LR(cmd_54_bat);
    //     app_uart_send_one_cmd_LR(cmd_56_case_lid);
    //     delay_ms(100);
    // }

    // DEBUG_LOG("[couple close lid]\n");
    // set_lid_close_once();
    // app_uart_send_one_cmd_LR(cmd_52_wakeupble);
    // delay_ms(100);

    // // IWDG_ReloadKey();
    // for (uint8_t i = 0; i < 20; i++)
    // {
    //     IWDG_ReloadKey();
    //     // send_66();
    //     app_uart_send_one_cmd_LR(cmd_54_bat);
    //     app_uart_send_one_cmd_LR(cmd_56_case_lid);
    //     delay_ms(100);
    // }

    // DEBUG_LOG("[couple 60]\n");
    // app_uart_send_one_cmd_LR(cmd_60);

    // for (uint8_t i = 0; i < 20; i++)
    // {
    //     app_uart_send_one_cmd_LR(cmd_54_bat);
    //     app_uart_send_one_cmd_LR(cmd_56_case_lid);
    // }
    // // if(ver == VER_LEFT_NEW)
    // //     app_uart_send_one_cmd_1(BUD_ID_RIGHT,cmd_60);
    // // if(ver == VER_RIGHT_NEW)
    // //     app_uart_send_one_cmd_1(BUD_ID_LFET,cmd_60);
    // for (uint8_t i = 0; i < 20; i++)
    // {
    //     IWDG_ReloadKey();
    //     // send_66();
    //     app_uart_send_one_cmd_LR(cmd_54_bat);
    //     app_uart_send_one_cmd_LR(cmd_56_case_lid);
    //     delay_ms(100);
    // }

    // DEBUG_LOG("[couple reset]\n");
    // {
    //     set_boost_en(BUD_ID_LFET, 0);
    //     set_boost_en(BUD_ID_RIGHT, 0);
    //     delay_ms(1000); //
    //     set_boost_en(BUD_ID_LFET, 1);
    //     set_boost_en(BUD_ID_RIGHT, 1);
    //     delay_ms(400); //
    // }

    // DEBUG_LOG("[couple 64]\n");
    // reset_recv_65_len4B(BUD_ID_LFET);
    // reset_recv_65_len4B(BUD_ID_RIGHT);
    // for (uint8_t i = 0; i < 500; i++)
    // {
    //     IWDG_ReloadKey();
    //     // send_66();
    //     if (check_recv_65_len4B(BUD_ID_LFET) == 0)
    //     {
    //         set_dfu_tran_64_once(BUD_ID_LFET);
    //         app_uart_send_one_cmd_1(BUD_ID_LFET, cmd_64_case_ver);
    //     }

    //     if (check_recv_65_len4B(BUD_ID_RIGHT) == 0)
    //     {
    //         set_dfu_tran_64_once(BUD_ID_RIGHT);
    //         app_uart_send_one_cmd_1(BUD_ID_RIGHT, cmd_64_case_ver);
    //     }
    //     if (check_recv_65_len4B(BUD_ID_LFET) && check_recv_65_len4B(BUD_ID_RIGHT))
    //     {
    //         DEBUG_LOG("[couple 65  done]\n");
    //         break;
    //     }
    // }

    // delay_ms(100);


    // DEBUG_LOG("[couple wait]\n");
    // for (uint8_t i = 0; i < 10; i++)
    // {
    //     IWDG_ReloadKey();
    //     send_66();
    //     app_uart_send_one_cmd_LR(cmd_54_bat);
    //     app_uart_send_one_cmd_LR(cmd_56_case_lid);
    //     delay_ms(100);
    // }

    // //从机发送
    // DEBUG_LOG("[couple D0]\n");
    // if(ver == VER_LEFT_NEW)
    //     app_uart_send_one_cmd_1(BUD_ID_RIGHT,cmd_D0);
    // if(ver == VER_RIGHT_NEW)
    //     app_uart_send_one_cmd_1(BUD_ID_LFET,cmd_D0);
    // // send_66();
    // delay_ms(100);

    // // uint8_t bud = 0;
    // // if (ver == VER_LEFT_NEW)
    // // {
    // //     bud = BUD_ID_RIGHT;
    // // }
    // DEBUG_LOG("[couple reset]\n");
    // {
    //     set_boost_en(BUD_ID_LFET, 0);
    //     set_boost_en(BUD_ID_RIGHT, 0);
    //     delay_ms(1000); //
    //     set_boost_en(BUD_ID_LFET, 1);
    //     set_boost_en(BUD_ID_RIGHT, 1);
    //     delay_ms(400); //
    // }
    // DEBUG_LOG("[couple 64--]\n");
    // reset_recv_65_len4B(BUD_ID_LFET);
    // reset_recv_65_len4B(BUD_ID_RIGHT);
    // for (uint8_t i = 0; i < 500; i++)
    // {
    //     // send_66();
    //     IWDG_ReloadKey();
    //     if (check_recv_65_len4B(BUD_ID_LFET) == 0)
    //     {
    //         set_dfu_tran_64_once(BUD_ID_LFET);
    //         app_uart_send_one_cmd_1(BUD_ID_LFET, cmd_64_case_ver);
    //     }

    //     if (check_recv_65_len4B(BUD_ID_RIGHT) == 0)
    //     {
    //         set_dfu_tran_64_once(BUD_ID_RIGHT);
    //         app_uart_send_one_cmd_1(BUD_ID_RIGHT, cmd_64_case_ver);
    //     }
    //     if (check_recv_65_len4B(BUD_ID_LFET) && check_recv_65_len4B(BUD_ID_RIGHT))
    //     {
    //         DEBUG_LOG("[couple 65  done]\n");
    //         break;
    //     }
    // }

    // DEBUG_LOG("[couple ok]\n");
}


void app_uart_couple_2()
{
    DEBUG_LOG("[couple 1]\n");
    uint8_t i;
    uint8_t j;
    DEBUG_LOG("[couple -20]\n");
    set_cmd_58_send_len(0x26);//20
    app_uart_send_one_cmd_LR(cmd_58);
    app_uart_send_one_cmd_LR(cmd_56_case_lid);
    app_uart_send_one_cmd_LR(cmd_58);

    for (i = 0; i < 30; i++)
    {
        // DEBUG_LOG("[couple 1--]\n");
        // app_uart_send_one_cmd_LR(cmd_54_bat);
        app_uart_send_one_cmd_LR(cmd_56_case_lid);
        IWDG_ReloadKey();
#if RUN_CMD_WHEN_COUPLE
        for (j = 0; j < 4; j++)
        {
            factory_mode_handle();
            delay_ms(50); //
        }
#else
        delay_ms(200);
#endif
        if(get_bud_info_58_9_feedback(BUD_ID_LFET) && get_bud_info_58_9_feedback(BUD_ID_RIGHT))
        {
            DEBUG_LOG("[couple 1 done]\n");
            break;
        }
    }


    DEBUG_LOG("[couple -09]\n");
    set_cmd_58_send_len(0x0F);//09
    app_uart_send_one_cmd_LR(cmd_58);
    app_uart_send_one_cmd_LR(cmd_56_case_lid);
    app_uart_send_one_cmd_LR(cmd_58);
#if RUN_CMD_WHEN_COUPLE
    for (j = 0; j < 2; j++)
    {
        factory_mode_handle();
        delay_ms(50); //
    }
#else
    delay_ms(100);
#endif

    DEBUG_LOG("[couple -0D]\n");
    set_cmd_58_send_len(0x13);//0D
    app_uart_send_one_cmd_LR(cmd_58);
    app_uart_send_one_cmd_LR(cmd_56_case_lid);
    app_uart_send_one_cmd_LR(cmd_58);
#if RUN_CMD_WHEN_COUPLE
    for ( j = 0; j < 2; j++)
    {
        factory_mode_handle();
        delay_ms(50); //
    }
#else
    delay_ms(100);
#endif

    DEBUG_LOG("[couple -09]\n");
    set_cmd_58_send_len(0x0F);//09
    app_uart_send_one_cmd_LR(cmd_58);
    app_uart_send_one_cmd_LR(cmd_56_case_lid);
    app_uart_send_one_cmd_LR(cmd_58);

#if RUN_CMD_WHEN_COUPLE
    for ( j = 0; j < 5; j++)
    {
        factory_mode_handle();
        delay_ms(50); //
    }
#else
    delay_ms(250);
#endif

    // DEBUG_LOG("[couple 58-20]\n");
    // set_cmd_58_send_len(0x26);//20
    // app_uart_send_one_cmd_LR(cmd_58);
    // app_uart_send_one_cmd_LR(cmd_56_case_lid);
    // app_uart_send_one_cmd_LR(cmd_58);
    // delay_ms(100);
}
uint8_t is_run_couple = 0;
void app_uart_couple(void)
{
    if(is_run_couple)
    {
        return;
    }
    is_run_couple = 1;
    ver_compare_t ver = get_ver_compare();
    if (is_bud_gen1())
    {
        app_uart_couple_2();
        // if (ver == VER_LEFT_NEW || ver == VER_RIGHT_NEW)
        // {
        //     fw_upgrate_start();
        // }
    }
    else
    {
        if (ver == VER_LEFT_NEW || ver == VER_RIGHT_NEW ||  ver == FW_VER_WAIT_TRANS)
        {
            app_uart_couple_1();
        }
        else
        {
            app_uart_couple_2();
        }
    }
    is_run_couple = 0;
}

#define budR_cmd_tx_retry(cmd,try) if( app_uart_send_one_cmd(BUD_ID_RIGHT, cmd) != 0 || event.intr.lid == LID_INT_EVENT_CLOSE){goto start;}
#define budL_cmd_tx_retry(cmd,try) if( app_uart_send_one_cmd(BUD_ID_LFET, cmd) != 0 || event.intr.lid == LID_INT_EVENT_CLOSE){goto start;}

void send_long2_key_event_to_buds(void)
{
    
    // if((OUTBOX == buds_status[BUD_ID_LEFT].locate) || (OUTBOX == buds_status[BUD_ID_RIGHT].locate))
    //     return;
    uint8_t i;
    uint8_t j;
    uint8_t cout = 0;;

start:  //出错3次则退出
#if SUPPORT_P2_TEST
    app_case_bud_err_check();
#endif

    if(cout++ > 3)
    {
#if COUPLE_WDG
        IWDG_ReloadKey();
#endif
        DEBUG_LOG("[Factory Err]\n");
#if RUN_CMD_WHEN_COUPLE
        for (j = 0; j < 2; j++)
        {
            factory_mode_handle();
            delay_ms(50); //
        }
#else
        delay_ms(100);
#endif
        app_uart_couple();
        return;
    }



    set_boost_en(BUD_ID_LFET, 1); //开启
    set_boost_en(BUD_ID_RIGHT, 1); //开启
    // set_bud_en(BUD_ID_LFET, 1);
    // set_bud_en(BUD_ID_RIGHT, 1);
    set_boost(1);


    DEBUG_LOG("***Factory start***.\n");

    budR_cmd_tx_retry(cmd_54_bat, 2);
    delay_ms(2);
    budL_cmd_tx_retry(cmd_54_bat, 2);
#if RUN_CMD_WHEN_COUPLE
        for (j = 0; j < 2; j++)
        {
            factory_mode_handle();
            delay_ms(50); //
        }
#else
        delay_ms(100);
#endif
    for(i=0; i<3; i++)
    {
        budR_cmd_tx_retry(cmd_56_case_lid, 2);
        delay_ms(2);
        budL_cmd_tx_retry(cmd_56_case_lid, 2);
        delay_ms(2);
        budR_cmd_tx_retry(cmd_56_case_lid, 2);
        delay_ms(2);
        budL_cmd_tx_retry(cmd_56_case_lid, 2);
        delay_ms(2);
        budR_cmd_tx_retry(cmd_56_case_lid, 2);
        delay_ms(2);
        budL_cmd_tx_retry(cmd_56_case_lid, 2);
        delay_ms(2);
    }
    set_cmd_58_send_len(0x26);
    budR_cmd_tx_retry(cmd_58, 2);
    delay_ms(2);
    budL_cmd_tx_retry(cmd_58, 2);
    delay_ms(2);
    budR_cmd_tx_retry(cmd_58, 2);
    delay_ms(2);
    budL_cmd_tx_retry(cmd_58, 2);
    delay_ms(2);
#if RUN_CMD_WHEN_COUPLE
    for (j = 0; j < 4; j++)
    {
        factory_mode_handle();
        delay_ms(50); //
    }
#else
    delay_ms(200);
#endif

    budR_cmd_tx_retry(cmd_64_case_ver, 2);
    delay_ms(2);
    budL_cmd_tx_retry(cmd_64_case_ver, 2);
    delay_ms(2);
    budR_cmd_tx_retry(cmd_54_bat, 2);
    delay_ms(2);
    budL_cmd_tx_retry(cmd_54_bat, 2);
    delay_ms(2);
    budR_cmd_tx_retry(cmd_56_case_lid, 2);
    delay_ms(2);
    budL_cmd_tx_retry(cmd_56_case_lid, 2);
    delay_ms(200);
    budL_cmd_tx_retry(cmd_5A_set_role, 2);

    for(i=0; i<11; i++)
    {
        budR_cmd_tx_retry(cmd_54_bat, 2);
        delay_ms(2);
        budL_cmd_tx_retry(cmd_54_bat, 2);
        delay_ms(2);
        budR_cmd_tx_retry(cmd_56_case_lid, 2);
        delay_ms(2);
        budL_cmd_tx_retry(cmd_56_case_lid, 2);
        delay_ms(2);
        budR_cmd_tx_retry(cmd_56_case_lid, 2);
        delay_ms(2);
        budL_cmd_tx_retry(cmd_56_case_lid, 2);
        delay_ms(2);
        budR_cmd_tx_retry(cmd_56_case_lid, 2);
        delay_ms(2);
        budL_cmd_tx_retry(cmd_56_case_lid, 2);
#if RUN_CMD_WHEN_COUPLE
        for (j = 0; j < 4; j++)
        {
            factory_mode_handle();
            delay_ms(50); //
        }
#else
        delay_ms(200);
#endif
    }

    set_cmd_58_send_len(0x0F);
    budR_cmd_tx_retry(cmd_58, 2);
    delay_ms(2);
    budL_cmd_tx_retry(cmd_58, 2);
    delay_ms(2);
    budR_cmd_tx_retry(cmd_58, 2);
    delay_ms(2);
    budL_cmd_tx_retry(cmd_58, 2);
    delay_ms(2);
    budR_cmd_tx_retry(cmd_56_case_lid, 2);
    delay_ms(2);
    budL_cmd_tx_retry(cmd_56_case_lid, 2);
    delay_ms(2);

#if RUN_CMD_WHEN_COUPLE
    for (j = 0; j < 4; j++)
    {
        factory_mode_handle();
        delay_ms(50); //
    }
#else
    delay_ms(200);
#endif
    budR_cmd_tx_retry(cmd_54_bat, 2);
    delay_ms(2);
    budL_cmd_tx_retry(cmd_54_bat, 2);
    delay_ms(2);
    budR_cmd_tx_retry(cmd_56_case_lid, 2);
    delay_ms(2);
    budL_cmd_tx_retry(cmd_56_case_lid, 2);
    delay_ms(2);
    budR_cmd_tx_retry(cmd_56_case_lid, 2);
    delay_ms(2);
    budL_cmd_tx_retry(cmd_56_case_lid, 2);
    delay_ms(2);

    set_cmd_58_send_len(0x13);
    budR_cmd_tx_retry(cmd_58, 2);
    delay_ms(2);
    budL_cmd_tx_retry(cmd_58, 2);
    delay_ms(2);
    budR_cmd_tx_retry(cmd_58, 2);
    delay_ms(2);
    budL_cmd_tx_retry(cmd_58, 2);
    delay_ms(2);
    budR_cmd_tx_retry(cmd_56_case_lid, 2);
    delay_ms(2);
    budL_cmd_tx_retry(cmd_56_case_lid, 2);
#if RUN_CMD_WHEN_COUPLE
    for (j = 0; j < 2; j++)
    {
        factory_mode_handle();
        delay_ms(50); //
    }
#else
    delay_ms(100);
#endif
    budR_cmd_tx_retry(cmd_56_case_lid, 2);
    delay_ms(2);
    budL_cmd_tx_retry(cmd_56_case_lid, 2);
    delay_ms(2);
    budR_cmd_tx_retry(cmd_56_case_lid, 2);
    delay_ms(2);
    budL_cmd_tx_retry(cmd_56_case_lid, 2);
#if RUN_CMD_WHEN_COUPLE
    for (j = 0; j < 4; j++)
    {
        factory_mode_handle();
        delay_ms(50); //
    }
#else
    delay_ms(200);
#endif

    set_cmd_58_send_len(0x0F);
    budR_cmd_tx_retry(cmd_58, 2);
    delay_ms(2);
    budL_cmd_tx_retry(cmd_58, 2);
    delay_ms(2);
    budR_cmd_tx_retry(cmd_58, 2);
    delay_ms(2);
    budL_cmd_tx_retry(cmd_58, 2);
    delay_ms(2);
    budR_cmd_tx_retry(cmd_56_case_lid, 2);
    delay_ms(2);
    budL_cmd_tx_retry(cmd_56_case_lid, 2);
    delay_ms(2);
    budL_cmd_tx_retry(cmd_5A_set_role, 2);

    DEBUG_LOG("***Factory complete***.\n");
}


void app_uart_reset(void)
{
#if COUPLE_BUG
    app_uart_couple();
#else
    send_long2_key_event_to_buds();
#endif
}



  

void app_uart_couple_x(uint8_t bud)
{ 
    uint8_t i;
    set_cmd_58_send_len(0x26);
    app_uart_send_one_cmd(bud,cmd_58);
    app_uart_send_one_cmd(bud,cmd_56_case_lid);
    app_uart_send_one_cmd(bud,cmd_58);

    for (i = 0; i < 8; i++)
    {
        app_uart_send_one_cmd(bud,cmd_54_bat);
        app_uart_send_one_cmd(bud,cmd_56_case_lid);
        delay_ms(100);
    }

    set_cmd_58_send_len(0x0F);
    app_uart_send_one_cmd(bud,cmd_58);
    app_uart_send_one_cmd(bud,cmd_56_case_lid);
    app_uart_send_one_cmd(bud,cmd_58);
    delay_ms(100);

    set_cmd_58_send_len(0x13);
    app_uart_send_one_cmd(bud,cmd_58);
    app_uart_send_one_cmd(bud,cmd_56_case_lid);
    app_uart_send_one_cmd(bud,cmd_58);
    delay_ms(100);

    set_cmd_58_send_len(0x26);
    app_uart_send_one_cmd(bud,cmd_58);
    app_uart_send_one_cmd(bud,cmd_56_case_lid);
    app_uart_send_one_cmd(bud,cmd_58);
}



// uint8_t ms250_cnt_lr=0;
// uint8_t snd_cnt_lr=0;
// uint8_t runone=0;
// void buds_closebox_comm_init(void)
// {
//     ms250_cnt_lr = 0;
//     snd_cnt_lr = 0;
//     runone = 0;
// }


// #define budR_cmd_tx_retry(cmd,try) ( bud_uart_tx_retry(BUD_ID_RIGHT, cmd, try) != 0 )
// #define budL_cmd_tx_retry(cmd,try) ( bud_uart_tx_retry(BUD_ID_LFET, cmd, try) != 0 )
// void buds_closebox_comm(void)
// {
//     ms250_cnt_lr++;
//     if(ms250_cnt_lr >= 2)
//     {
//         //printf("buds_closebox_comm.\n");
//         ms250_cnt_lr = 0;
//         snd_cnt_lr++;
//         if((snd_cnt_lr>=8) && runone==0)  //4秒关蓝牙
//         {
//             budL_cmd_tx_retry(cmd_52_wakeupble, 2);
//             delay_ms(2);
//             budR_cmd_tx_retry(cmd_52_wakeupble, 2);
//             delay_ms(2);
//             runone = 1;
//         }
//         else
//         {
//             if(snd_cnt_lr >= 11)
//             {
//                 //此处开启低功耗或休眠，计数，不通讯
//                 if(snd_cnt_lr >= 60)
//                     snd_cnt_lr = 0;
//             }
//             else if(snd_cnt_lr >= 10)
//             {
//                 budL_cmd_tx_retry(cmd_54_bat, 2);
//                 delay_ms(2);
//                 budR_cmd_tx_retry(cmd_54_bat, 2);
//                 delay_ms(2);
//                 budL_cmd_tx_retry(cmd_56_case_lid, 2);
//                 delay_ms(2);
//                 budR_cmd_tx_retry(cmd_56_case_lid, 2);
//                 delay_ms(2);

//                 //30s 休眠
//                 //snd_cnt_lr = 0;
//                 //delay_ms(28000);
//             }
//             else
//             {
//                 budL_cmd_tx_retry(cmd_5E_ping, 3);
//                 delay_ms(2);
//                 budR_cmd_tx_retry(cmd_5E_ping, 3);
//                 delay_ms(2);
//             }
//         }
//     }

// }




