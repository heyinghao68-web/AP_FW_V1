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
    // app_uart_state_t state;
    // app_uart_state_t _state_old;
    uint8_t _cmd_index;//命令序列的指令的索引
    uint8_t _cmds_id;//命令序列的ID
    // uint8_t _retry_count;
    uint8_t _delay_count;//命令发送 间隔计数-不精准
    uint8_t _is_send_done;
}app_bud_uart_t;

app_bud_uart_t bud_uart[2];

uint8_t bud_uart_LR_disconnect()
{
    uint8_t ret = 0;
    ret = (bud_uart[BUD_ID_LFET].is_connect == 0 && bud_uart[BUD_ID_RIGHT].is_connect == 0);
    return ret;
}

// budR_cmd_tx_retry 
uint8_t bud_uart_tx_retry(uint8_t bud_id, bud_cmd_t cmd, uint8_t try)
{
    uint8_t ret = 0;//0--OK
    
    // delay_ms(2);//
    set_bud_en(bud_id == BUD_ID_LFET?BUD_ID_RIGHT:BUD_ID_LFET,0);//关闭另一个的bud_en
    USART_Enable(bud_id == BUD_ID_LFET?USART_budL:USART_budR, ENABLE);//开启串口
    set_bud_en(bud_id,1);
    delay_10us(20);     
    bud_cmd_tx(bud_id, cmd);
    set_bud_en(bud_id,0);
    ret = bud_cmd_rx(bud_id);

    uint8_t cnt = 1;
    while(cnt < try)
    {
        cnt++;
        if(ret == 1)
        {
            bud_uart[bud_id].is_connect = 0;
            // delay_ms(2);//
            set_bud_en(bud_id,1);
            delay_10us(20);
            bud_cmd_tx_retry(bud_id);
            set_bud_en(bud_id,0);
            ret = bud_cmd_rx(bud_id);
        }
        else
        {
            bud_uart[bud_id].is_connect = 1;
            break;
        }
    }
    USART_ConfigInt(bud_id == BUD_ID_LFET?USART_budL: USART_budR, USART_INT_RXDNE, DISABLE);
    return ret;
}

uint8_t bud_uart_is_connect(uint8_t bud_id)
{
    return bud_uart[bud_id].is_connect;
}

//-------------------------------------------------
typedef enum {
    UART_CMD_NONE = 0,
    UART_CMD_LID_OPEN = 1,
    UART_CMD_LID_CLOSE ,
    UART_CMD_PAIR,
    UART_CMD_UPDATE_BT,
    UART_CMD_PING,
    UART_CMD_INFO,
    UART_CMD_WAKEUP,
}app_bud_uart_cmd_id_t;

typedef struct 
{
    uint8_t cmd_id;
    uint8_t len;
    const uint8_t *cmd;
}app_bud_uart_cmd_t;


#if  DEBUG_STATE
void _debug_cmd(uint8_t cmd)
{
    char *_s[] = {
        "0",
        "UART_CMD_LID_OPEN",
        "UART_CMD_LID_CLOSE",
        "UART_CMD_PAIR",
        "UART_CMD_UPDATE_BT",
        "UART_CMD_PING",
        "UART_CMD_INFO",
        "UART_CMD_WAKEUP",
    };
    DEBUG_LOG("[cmd: %s]\n",  _s[cmd]);
}
#else
#define _debug_cmd(cmd)
#endif

const uint8_t lid_open_cmd_list[] = {
    // cmd_5E_ping, 
    cmd_64_case_ver, 
    cmd_54_bat, 
    cmd_56_case_lid, 
    0,0,0,0,
    cmd_52_wakeupble, 
    0,0,0,0,
    cmd_54_bat, 
    cmd_56_case_lid, 
    };

const uint8_t lid_close_cmd_list[] = {
    // cmd_5E_ping, 
    // cmd_52_wakeupble, 
    cmd_64_case_ver, 
    cmd_54_bat, 
    cmd_56_case_lid, 
    cmd_54_bat, 
    cmd_56_case_lid, 
    cmd_54_bat, 
    cmd_56_case_lid, 
    // cmd_52_wakeupble, 
    };

const uint8_t update_bt_list[] = {
    cmd_52_wakeupble, 
    // cmd_54_bat, //?
    // cmd_56_case_lid, //?
    };


const uint8_t update_info_list[] = {
    cmd_54_bat, //?
    cmd_56_case_lid, //?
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
    cmd_5E_ping, 
    };

const uint8_t wakeup_cmd_list[] = {
    cmd_5E_ping, 
    cmd_64_case_ver, 
    cmd_96_sn,
    cmd_56_case_lid, 
    cmd_56_case_lid, 
    };

const uint8_t none[] = {0
};

//uart指令列表
const app_bud_uart_cmd_t _app_bud_uart_cmd_map[] = {
    {0,                     sizeof(none),                   none},
    {UART_CMD_LID_OPEN,     sizeof(lid_open_cmd_list),      lid_open_cmd_list},
    {UART_CMD_LID_CLOSE,    sizeof(lid_close_cmd_list),     lid_close_cmd_list},
    {UART_CMD_PAIR,         sizeof(pair_cmd_list),          pair_cmd_list},
    {UART_CMD_UPDATE_BT,    sizeof(update_bt_list),         update_bt_list},
    {UART_CMD_PING,         sizeof(ping_cmd_list),          ping_cmd_list},
    {UART_CMD_INFO,         sizeof(update_info_list),       update_info_list},
    {UART_CMD_WAKEUP,       sizeof(wakeup_cmd_list),        wakeup_cmd_list},
};


//简化版本
// //---------------------------------------------------------------
// //左右耳一起发送指令列表
// void app_uart_cmds_send_LR(const uint8_t* p_cmds, uint8_t cmd_len)
// {
//     uint8_t ret = 0;
//     uint8_t cmd_index = 0;

//     set_boost_en(BUD_ID_LFET, 1); 
//     set_boost_en(BUD_ID_RIGHT, 1); 
//     set_bud_en(BUD_ID_LFET, 1);
//     set_bud_en(BUD_ID_RIGHT, 1);
//     set_boost(1);
//     bat_charge_en();//TODO 
//     ldo_en();

//     while (1)
//     {
//         ret = bud_uart_tx_retry(BUD_ID_LFET, p_cmds[cmd_index], 3);
//         delay_ms(2);
//         ret = bud_uart_tx_retry(BUD_ID_RIGHT, p_cmds[cmd_index], 3);
//         if(cmd_index++ >= cmd_len)
//         {
//             return;
//         }
//         delay_ms(2);
//     } 
// }

// //左/右耳 发送指令列表
// void app_uart_cmds_send(uint8_t bud_id, const uint8_t* p_cmds, uint8_t cmd_len)
// {
//     uint8_t ret = 0;
//     uint8_t cmd_index = 0;

//     set_boost_en(bud_id, 1); 
//     set_bud_en(bud_id, 1);
//     set_boost(1);
//     bat_charge_en();//TODO 
//     ldo_en();

//     while (1)
//     {
//         ret = bud_uart_tx_retry(bud_id, p_cmds[cmd_index], 3);
//         if(cmd_index++ >= cmd_len)
//         {
//             return;
//         }
//         delay_ms(2);
//     } 
// }
// //---------------------------------------------------------------



//设置待发送的指令
void app_uart_cmd_set(uint8_t bud_id, uint8_t cmd_id)
{
    app_bud_uart_t *p_bud_uart = &bud_uart[bud_id];
    

    p_bud_uart->_cmd_index = 0;   //第一条指令
    p_bud_uart->_is_send_done = 0;
    p_bud_uart->_cmds_id = cmd_id;  

    set_boost_en(bud_id, 1); //开启
    set_bud_en(bud_id, 1);
    set_boost(1);
    bat_charge_en();//TODO 
    ldo_en();

    DEBUG_LOG("[%s]", bud_id == BUD_ID_LFET ? "LFET" : "RIGHT");
    _debug_cmd(p_bud_uart->_cmds_id);
}

//设置待发送的指令（左右一起）
void app_uart_cmds_set_LR(uint8_t cmd_id)
{
    app_uart_cmd_set(BUD_ID_LFET, cmd_id);
    app_uart_cmd_set(BUD_ID_RIGHT, cmd_id);
}

//发送一条指令
void app_uart_send_one_cmd_in_list(uint8_t bud_id)
{
    uint8_t ret = 0;
    app_bud_uart_t *p_bud_uart = &bud_uart[bud_id];

    const app_bud_uart_cmd_t *p_cmd = &_app_bud_uart_cmd_map[p_bud_uart->_cmds_id];
    if(p_cmd->cmd[p_bud_uart->_cmd_index]==0)
    {
        p_bud_uart->_cmd_index++;
        delay_ms(2);
        return;
    }
    if(p_bud_uart->_is_send_done == 1)
        return;
    ret = bud_uart_tx_retry(bud_id, p_cmd->cmd[p_bud_uart->_cmd_index], 3);
    if (ret == 0)
    {
        p_bud_uart->_cmd_index++;
        if (p_bud_uart->_cmd_index >= p_cmd->len)
        {
            // p_bud_uart->state = APP_UART_STATE_IDLE;
            // _send_all = 0;
            p_bud_uart->_is_send_done = 1;
            DEBUG_LOG("[%s uart OK [%d]]\n", bud_id == BUD_ID_LFET ? "LFET" : "RIGHT", p_bud_uart->_cmd_index);
            p_bud_uart->_cmd_index = 0;
        }
    }
    else
    {
        // p_bud_uart->state = APP_UART_STATE_IDLE;
        p_bud_uart->_is_send_done= 1;
        // _send_all = 0;
        DEBUG_LOG("[%s uart err [%d]]\n", bud_id == BUD_ID_LFET ? "LFET" : "RIGHT", p_bud_uart->_cmd_index);
    }
    delay_ms(2);
}

//发送一个指令列表
void app_uart_send_cmd_list(uint8_t bud_id)
{
    app_bud_uart_t *p_bud_uart = &bud_uart[bud_id];
    while (p_bud_uart->_is_send_done == 0)
    {
        app_uart_send_one_cmd_in_list(bud_id);
    }
    
}

//左右一起发送
void app_uart_send_cmd_list_LR()
{
    while (bud_uart[BUD_ID_LFET]._is_send_done == 0 || bud_uart[BUD_ID_RIGHT]._is_send_done == 0)
    {
        app_uart_send_one_cmd_in_list(BUD_ID_LFET);
        app_uart_send_one_cmd_in_list(BUD_ID_RIGHT);
    }
}





//------------------------------------
//发送具体指令
void app_uart_send_cmd_1(uint8_t bud_id, uint8_t cmd)
{
    set_boost_en(bud_id, 1); //开启
    set_bud_en(bud_id, 1);
    set_boost(1);
    bat_charge_en();//TODO 
    ldo_en();

    bud_uart_tx_retry(bud_id, cmd, 3);

    DEBUG_LOG("[%s - cmd: %02x]\n", bud_id == BUD_ID_LFET ? "LFET" : "RIGHT", cmd);
    // _debug_cmd(p_bud_uart->_cmds_id);
}

//发送具体指令
void app_uart_send_cmd_LR_1(uint8_t cmd)
{
    app_uart_send_cmd_1(BUD_ID_LFET, cmd);
    app_uart_send_cmd_1(BUD_ID_RIGHT, cmd);
}

//----------------------------------------


//发送开/关盖
void app_uart_lid_open()
{
    app_uart_cmds_set_LR(UART_CMD_LID_OPEN);
    app_uart_send_cmd_list_LR();

    // DEBUG_LOG("[lid_open_cmd_list]\n");
    // app_uart_cmds_send_LR(lid_open_cmd_list, sizeof(lid_open_cmd_list));
}

void app_uart_lid_close()
{
    app_uart_cmds_set_LR(UART_CMD_LID_CLOSE);
    app_uart_send_cmd_list_LR();
    // DEBUG_LOG("[lid_close_cmd_list]\n");
    // app_uart_cmds_send_LR(lid_close_cmd_list, sizeof(lid_close_cmd_list));   
}

//配对 
//要两个耳机都在，只发送一次
void app_uart_pair()
{
    app_uart_cmd_set(BUD_ID_LFET, UART_CMD_PAIR);
    while (bud_uart[BUD_ID_LFET]._is_send_done == 0 )
    {
        app_uart_send_one_cmd_in_list(BUD_ID_LFET);
    }

    // DEBUG_LOG("[lid_close_cmd_list]\n");
    // app_uart_cmds_send(BUD_ID_LFET, pair_cmd_list, sizeof(pair_cmd_list));   

}

//关闭--蓝牙（前提关闭盖子）
void app_uart_update()
{
    DEBUG_LOG("[update]");
    DEBUG_LOG_EN(0);
    app_uart_cmds_set_LR( UART_CMD_INFO);
    app_uart_send_cmd_list_LR();
    DEBUG_LOG_EN(1);
}

void app_uart_update_bt()
{
    app_uart_cmds_set_LR( UART_CMD_UPDATE_BT);
    app_uart_send_cmd_list_LR();
}

void app_uart_ping()
{
    DEBUG_LOG("[ping]");
    DEBUG_LOG_EN(0);
    app_uart_cmds_set_LR( UART_CMD_PING);
    app_uart_send_cmd_list_LR();
    DEBUG_LOG_EN(1);
}


//一个指令
void app_uart_set_role_left()
{
    app_uart_cmd_set(BUD_ID_LFET, 0);
    bud_uart_tx_retry(BUD_ID_LFET, cmd_5A_set_role, 3);
}

//长时间唤醒，发送
void app_uart_wakeup()
{
    app_uart_cmds_set_LR(UART_CMD_WAKEUP);
    app_uart_send_cmd_list_LR();
    app_uart_cmd_set(BUD_ID_LFET, 0);
    bud_uart_tx_retry(BUD_ID_LFET, cmd_96_sn, 3);
}

//耳机复位
void app_uart_buds_reset()
{
    app_uart_cmds_set_LR( 0);//设置io
    bud_uart_tx_retry(BUD_ID_LFET,cmd_5C_reset,3);
    bud_uart_tx_retry(BUD_ID_RIGHT,cmd_5C_reset,3);
}

void app_uart_buds_sleep()
{
    app_uart_cmds_set_LR( 0);//设置io
    bud_uart_tx_retry(BUD_ID_LFET,cmd_7C,3);
    bud_uart_tx_retry(BUD_ID_RIGHT,cmd_7C,3);
}


#define budR_cmd_tx_retry(cmd,try) if( bud_uart_tx_retry(BUD_ID_RIGHT, cmd, try) != 0 ){goto start;}
#define budL_cmd_tx_retry(cmd,try) if( bud_uart_tx_retry(BUD_ID_LFET, cmd, try) != 0 ){goto start;}

void send_long2_key_event_to_buds(void)
{
    // if((OUTBOX == buds_status[BUD_ID_LEFT].locate) || (OUTBOX == buds_status[BUD_ID_RIGHT].locate))
    //     return;
    uint8_t i;
    uint8_t cout = 0;;

start:  //出错3次则退出
    if(cout++ > 3)
    {
        DEBUG_LOG("[Factory Err]\n");
        return;
    }

    printf("***Factory start***.\n");

    budR_cmd_tx_retry(cmd_54_bat, 2);
    delay_ms(2);
    budL_cmd_tx_retry(cmd_54_bat, 2);
    delay_ms(100);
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
    delay_ms(200);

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
        delay_ms(200);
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

    delay_ms(200);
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
    delay_ms(100);
    budR_cmd_tx_retry(cmd_56_case_lid, 2);
    delay_ms(2);
    budL_cmd_tx_retry(cmd_56_case_lid, 2);
    delay_ms(2);
    budR_cmd_tx_retry(cmd_56_case_lid, 2);
    delay_ms(2);
    budL_cmd_tx_retry(cmd_56_case_lid, 2);
    delay_ms(200);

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

    printf("***Factory complete***.\n");
}


void app_uart_reset()
{
    app_uart_cmds_set_LR( 0);
    send_long2_key_event_to_buds();
}


uint8_t ms250_cnt_lr=0;
uint8_t snd_cnt_lr=0;
uint8_t runone=0;
void buds_closebox_comm_init(void)
{
    ms250_cnt_lr = 0;
    snd_cnt_lr = 0;
    runone = 0;
}


#define budR_cmd_tx_retry(cmd,try) ( bud_uart_tx_retry(BUD_ID_RIGHT, cmd, try) != 0 )
#define budL_cmd_tx_retry(cmd,try) ( bud_uart_tx_retry(BUD_ID_LFET, cmd, try) != 0 )
void buds_closebox_comm(void)
{
    ms250_cnt_lr++;
    if(ms250_cnt_lr >= 2)
    {
        //printf("buds_closebox_comm.\n");
        ms250_cnt_lr = 0;
        snd_cnt_lr++;
        if((snd_cnt_lr>=8) && runone==0)  //4秒关蓝牙
        {
            budL_cmd_tx_retry(cmd_52_wakeupble, 2);
            delay_ms(2);
            budR_cmd_tx_retry(cmd_52_wakeupble, 2);
            delay_ms(2);
            runone = 1;
        }
        else
        {
            if(snd_cnt_lr >= 11)
            {
                //此处开启低功耗或休眠，计数，不通讯
                if(snd_cnt_lr >= 60)
                    snd_cnt_lr = 0;
            }
            else if(snd_cnt_lr >= 10)
            {
                budL_cmd_tx_retry(cmd_54_bat, 2);
                delay_ms(2);
                budR_cmd_tx_retry(cmd_54_bat, 2);
                delay_ms(2);
                budL_cmd_tx_retry(cmd_56_case_lid, 2);
                delay_ms(2);
                budR_cmd_tx_retry(cmd_56_case_lid, 2);
                delay_ms(2);

                //30s 休眠
                //snd_cnt_lr = 0;
                //delay_ms(28000);
            }
            else
            {
                budL_cmd_tx_retry(cmd_5E_ping, 3);
                delay_ms(2);
                budR_cmd_tx_retry(cmd_5E_ping, 3);
                delay_ms(2);
            }
        }
    }

}




