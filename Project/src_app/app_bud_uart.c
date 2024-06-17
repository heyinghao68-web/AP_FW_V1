#include "app_bud_uart.h"


typedef enum
{
    APP_UART_STATE_IDLE,
    // APP_UART_STATE_WAKEUP,
    // APP_UART_STATE_WAIT_WAKEUP_DONE,
    APP_UART_STATE_TX_START,
    APP_UART_STATE_TX,
    // APP_UART_STATE_RX,
    // APP_UART_STATE_RX_FAIL,
} app_uart_state_t;

#define RETRY_TIME 3

typedef struct
{
    uint8_t is_connect;
    app_uart_state_t state;
    app_uart_state_t _state_old;
    uint8_t _cmd_index;//命令序列的指令的索引
    uint8_t _cmds_id;//命令序列的ID
    // uint8_t _retry_count;
    uint8_t _delay_count;//命令发送 间隔计数-不精准
    uint8_t _is_send_done;
}app_bud_uart_t;

app_bud_uart_t bud_uart[2];

// //状态更新（定时）
// void app_bud_uart_update(uint8_t bud_id)
// {
//     // app_bud_uart_t *p_bud_uart = &bud_uart[bud_id];
//     set_boost_en(bud_id, 1); //开启
//     set_bud_en(bud_id, 1);
//     set_boost(1);



//     // bud_cmd_tx(bud_id,cmd_52_wakeupble);
//     // bud_flag_handler(bud_id);

//     bud_state[BUD_ID_LFET] = bud_state_wakeup;
//     bud_wakeup(bud_id);
//     // uint8_t get;
//     // uint8_t str[]={0xFF,0xBC,0x00,0x09,0x7E,0x5E,0x00,0x03,0x9F};
//     // uint16_t led_cont=0;
//     bat_charge_en();
//     boost_en();

//     // gpio_on(DEAD_CASE_L_PORT,DEAD_CASE_L_PIN);//LDO 量产删除

//     // lightning_en_cmd(ACC1_ID0_PORT,ACC1_ID0_PIN);
//     // lightning_en_cmd(ACC2_ID1_PORT,ACC2_ID1_PIN);


// // while (1)
// // {
// //     delay_ms(200);
// //     bud_state_manage(bud_id);
// //     bud_flag_handler(bud_id);
// // }


// }



// void app_uart_start(uint8_t bud_id, uint8_t cmd_id)
// {
//     app_bud_uart_t *p_bud_uart = &bud_uart[bud_id];
//     p_bud_uart->state = APP_UART_STATE_TX_START;
//     p_bud_uart->_cmds_id = cmd_id;
// }


#if  DEBUG_STATE
void _debug_uart_state(uint8_t bud_id)
{
    app_bud_uart_t *p_bud_uart = &bud_uart[bud_id];

    char *_s[] = {
        "APP_UART_STATE_IDLE",
        // "APP_UART_STATE_WAKEUP",
        // "APP_UART_STATE_WAIT_WAKEUP_DONE",
        "APP_UART_STATE_TX_START",
        "APP_UART_STATE_TX",
        // "APP_UART_STATE_RX",
        // "APP_UART_STATE_RX_FAIL",
    };
    if(p_bud_uart->_state_old != p_bud_uart->state)
    {
        DEBUG_LOG("[%s uart state: %s]\n", bud_id == BUD_ID_LFET ? "Left" : "Right", _s[p_bud_uart->state]);
        p_bud_uart->_state_old = p_bud_uart->state;
    }
}
#else
#define  _debug_uart_state(x)
#endif



uint8_t app_uart_is_running(uint8_t bud_id)
{
    app_bud_uart_t *p_bud_uart = &bud_uart[bud_id];
    return p_bud_uart->state != APP_UART_STATE_IDLE;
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
            // delay_ms(2);//
            set_bud_en(bud_id,1);
            delay_10us(20);
            bud_cmd_tx_retry(bud_id);
            set_bud_en(bud_id,0);
            ret = bud_cmd_rx(bud_id);
        }
        else
            break;
    }
    USART_ConfigInt(bud_id == BUD_ID_LFET?USART_budL: USART_budR, USART_INT_RXDNE, DISABLE);
    return ret;
}

//-------------------------------------------------
typedef enum {
    UART_CMD_LID_OPEN = 0,
    UART_CMD_LID_CLOSE ,
    UART_CMD_PAIR,
    UART_CMD_UPDATE_BT,
    UART_CMD_PING,
    UART_CMD_RESET,
    UART_CMD_INFO,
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
        "UART_CMD_LID_OPEN",
        "UART_CMD_LID_CLOSE",
        "UART_CMD_PAIR",
        "UART_CMD_UPDATE_BT",
        "UART_CMD_PING",
        "UART_CMD_RESET",
        "UART_CMD_INFO",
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
    cmd_52_wakeupble, 
    cmd_54_bat, 
    cmd_56_case_lid, 
    };

const uint8_t lid_close_cmd_list[] = {
    // cmd_5E_ping, 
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
    // cmd_5E_ping, 
    // cmd_5E_ping, 
    // cmd_5E_ping, 
    // cmd_5E_ping, 
    // cmd_5E_ping, 
    // cmd_5E_ping, 
    // cmd_5E_ping, 
    // cmd_5E_ping,
    // cmd_5E_ping, 
    // cmd_5E_ping, 
    // cmd_5E_ping, 
    cmd_52_wakeupble, 
    // cmd_5E_ping, 
    cmd_54_bat, //?
    cmd_56_case_lid, //?
    };


const uint8_t update_info_list[] = {
    // cmd_5E_ping, 
    // cmd_52_wakeupble, 
    cmd_54_bat, //?
    cmd_56_case_lid, //?
    };

const uint8_t pair_cmd_list[] = {
    cmd_56_case_lid, 
    cmd_50_key, 
    cmd_56_case_lid, 
    };


const uint8_t ping_cmd_list[] = {
    cmd_5E_ping, 
    };

    // set_cmd_58_send_len(0x13);
const uint8_t reset_cmd_list[] = {
    cmd_5E_ping, 
    cmd_54_bat,

    cmd_56_case_lid,
    cmd_56_case_lid,
    cmd_56_case_lid,
    cmd_56_case_lid,
    cmd_56_case_lid,
    cmd_56_case_lid,
    cmd_56_case_lid,
    cmd_56_case_lid,
    cmd_56_case_lid,

    cmd_58_26h_len,
    cmd_58_26h_len,

    cmd_64_case_ver,
    cmd_54_bat,
    cmd_56_case_lid,

    cmd_5A_set_role,

//////////
    cmd_54_bat,
    cmd_56_case_lid,
    cmd_56_case_lid,
    cmd_54_bat,
    cmd_56_case_lid,
    cmd_56_case_lid,
    cmd_54_bat,
    cmd_56_case_lid,
    cmd_56_case_lid,
    cmd_54_bat,
    cmd_56_case_lid,
    cmd_56_case_lid,
//////////

    cmd_58_0fh_len,
    cmd_58_0fh_len,
    cmd_56_case_lid,
//////////
    cmd_5E_ping, 
    cmd_5E_ping, 
    cmd_5E_ping, 
    cmd_5E_ping, 
//////////

    cmd_54_bat,
    cmd_56_case_lid,
    cmd_56_case_lid,

    cmd_58_13h_len,
    cmd_58_13h_len,
    cmd_56_case_lid,


    cmd_58_0fh_len,
    cmd_58_0fh_len,
    cmd_56_case_lid,

    cmd_5A_set_role,
    };

//uart指令列表
const app_bud_uart_cmd_t _app_bud_uart_cmd_map[] = {
    {UART_CMD_LID_OPEN,     sizeof(lid_open_cmd_list),      lid_open_cmd_list},
    {UART_CMD_LID_CLOSE,    sizeof(lid_close_cmd_list),     lid_close_cmd_list},
    {UART_CMD_PAIR,         sizeof(pair_cmd_list),          pair_cmd_list},
    {UART_CMD_UPDATE_BT,    sizeof(update_bt_list),         update_bt_list},
    {UART_CMD_PING,         sizeof(ping_cmd_list),          ping_cmd_list},
    {UART_CMD_RESET,        sizeof(reset_cmd_list),         reset_cmd_list},
    {UART_CMD_INFO,        sizeof(update_info_list),         update_info_list},
};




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
    if(p_bud_uart->_is_send_done == 1)
        return;
    ret = bud_uart_tx_retry(bud_id, p_cmd->cmd[p_bud_uart->_cmd_index], 3);
    if (ret == 0)
    {
        p_bud_uart->_cmd_index++;
        if (p_bud_uart->_cmd_index >= p_cmd->len)
        {
            p_bud_uart->state = APP_UART_STATE_IDLE;
            // _send_all = 0;
            p_bud_uart->_is_send_done = 1;
            DEBUG_LOG("[%s uart OK [%d]]\n", bud_id == BUD_ID_LFET ? "LFET" : "RIGHT", p_bud_uart->_cmd_index);
            p_bud_uart->_cmd_index = 0;
        }
    }
    else
    {
        p_bud_uart->state = APP_UART_STATE_IDLE;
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

    DEBUG_LOG("[%s - cmd: %02x]", bud_id == BUD_ID_LFET ? "LFET" : "RIGHT", cmd);
    // _debug_cmd(p_bud_uart->_cmds_id);
}

//发送具体指令
void app_uart_send_cmd_LR_1(uint8_t cmd)
{
    app_uart_send_cmd_1(BUD_ID_LFET, cmd);
    app_uart_send_cmd_1(BUD_ID_RIGHT, cmd);
}

//----------------------------------------

// void app_uart_send_LR_by_mode(uint8_t _is_LR_mode)
// {
//     if(_is_LR_mode)
//     {
//         app_uart_send_cmd_list_LR();
//     }
//     else
//     {
//         app_uart_send_cmd_list(BUD_ID_LFET);
//         app_uart_send_cmd_list(BUD_ID_RIGHT);
//     }
// }


//发送开/关盖
void app_uart_lid_open()
{
    // app_uart_start(bud_id, UART_CMD_LID_OPEN);
    app_uart_cmds_set_LR(UART_CMD_LID_OPEN);
    app_uart_send_cmd_list_LR();
    // app_uart_send_cmd_list(bud_id);
}

void app_uart_lid_close()
{
    // app_uart_start(bud_id, UART_CMD_LID_CLOSE);
    app_uart_cmds_set_LR(UART_CMD_LID_CLOSE);
    app_uart_send_cmd_list_LR();
    // app_uart_send_cmd_list(bud_id);
}

//配对
void app_uart_pair()
{
    app_uart_cmds_set_LR(UART_CMD_PAIR);
    app_uart_send_cmd_list_LR();
    // app_uart_start(BUD_ID_LFET, UART_CMD_PAIR);//不区分左右 TODO
}

//关闭--蓝牙（前提关闭盖子）
void app_uart_update()
{
    DEBUG_LOG("[update]");
    // DEBUG_LOG_EN(0);
    // app_uart_start(BUD_ID_LFET, UART_CMD_UPDATE_BT);//不区分左右 TODO
    // app_uart_start(BUD_ID_RIGHT, UART_CMD_UPDATE_BT);//不区分左右 TODO
    app_uart_cmds_set_LR( UART_CMD_INFO);
    app_uart_send_cmd_list_LR();
    // app_uart_send_cmd_list(BUD_ID_LFET);
    // app_uart_send_cmd_list(BUD_ID_RIGHT);

    // DEBUG_LOG_EN(1);

}

void app_uart_update_bt()
{
    // app_uart_start(BUD_ID_LFET, UART_CMD_UPDATE_BT);//不区分左右 TODO
    // app_uart_start(BUD_ID_RIGHT, UART_CMD_UPDATE_BT);//不区分左右 TODO
    app_uart_cmds_set_LR( UART_CMD_UPDATE_BT);
    app_uart_send_cmd_list_LR();
    // app_uart_send_cmd_list(BUD_ID_LFET);
    // app_uart_send_cmd_list(BUD_ID_RIGHT);

}

void app_uart_ping()
{
    DEBUG_LOG("[ping]");
    DEBUG_LOG_EN(0);
    app_uart_cmds_set_LR( UART_CMD_PING);
    app_uart_send_cmd_list_LR();
    DEBUG_LOG_EN(1);
    // app_uart_start(BUD_ID_LFET, UART_CMD_PING);
    // app_uart_start(BUD_ID_RIGHT, UART_CMD_PING);
}


#define budR_cmd_tx_retry(cmd,try) bud_uart_tx_retry(BUD_ID_RIGHT, cmd, try)
#define budL_cmd_tx_retry(cmd,try) bud_uart_tx_retry(BUD_ID_LFET, cmd, try)

void send_long2_key_event_to_buds(void)
{
    // if((OUTBOX == buds_status[BUD_ID_LEFT].locate) || (OUTBOX == buds_status[BUD_ID_RIGHT].locate))
    //     return;
    uint8_t i;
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
    app_uart_cmds_set_LR( UART_CMD_RESET);
    // app_uart_send_cmd_list_LR();

    send_long2_key_event_to_buds();
    // app_uart_start(BUD_ID_LFET, UART_CMD_RESET);
    // app_uart_start(BUD_ID_RIGHT, UART_CMD_RESET);

    // app_uart_cmds_set_LR( UART_CMD_RESET);
    // app_uart_send_cmd_list_LR();
}

uint8_t is_lr_mode = 0;

void app_uart_state_update()
{
    app_bud_uart_t *p_bud_uart = &bud_uart[BUD_ID_LFET];
    while (p_bud_uart->_is_send_done)
    {
        /* code */
    }
    
}




// //状态机（定时）
// void app_uart_state_handle(uint8_t bud_id)
// {
//     uint8_t ret = 0;

//     app_bud_uart_t *p_bud_uart = &bud_uart[bud_id];
//     // _debug_uart_state(bud_id);
//     switch (p_bud_uart->state)
//     {
//     // case APP_UART_STATE_IDLE:
//     //     break;

//     // case APP_UART_STATE_WAKEUP:
//     //     app_wakeup_start(bud_id);
//     //     p_bud_uart->state = APP_UART_STATE_WAIT_WAKEUP_DONE;
//     //     break;

//     // case APP_UART_STATE_WAIT_WAKEUP_DONE:
//     //     if(app_wakeup_is_running(bud_id) == 0)
//     //     {
//     //         p_bud_uart->state = APP_UART_STATE_TX_START;
//     //     }

//     //     // bud_cmd_test();
//     //     break;

//     case APP_UART_STATE_TX_START:

//         // // ldo_en();
//         // // boost_en();
//         // // bat_charge_en();
//         // // bud_boost_left_en();
//         // // bud_boost_right_en();
//         // // bud_prechg_left_en();
//         // // bud_prechg_right_en();
//         // // bud_uart_left_en();
//         // // bud_uart_right_en();

//         // // gpio_on(DEAD_CASE_L_PORT,DEAD_CASE_L_PIN);      //LDO
//         // // gpio_off(BOOST_EN_PORT,BOOST_EN_PIN);           //BOOST 5V
//         // // gpio_off(BOOST_EN_LEFT_PORT,BOOST_EN_LEFT_PIN); //boost en loadswitch
//         // // gpio_off(BOOST_EN_RIGHT_PORT, BOOST_EN_RIGHT_PIN);//boost en loadswitch
//         // // gpio_off(BUD_PRECHG_LEFT_PORT,BUD_PRECHG_LEFT_PIN);
//         // // gpio_off(BUD_PRECHG_RIGHT_PORT,BUD_PRECHG_RIGHT_PIN);

//         set_boost_en(bud_id, 1); //开启
//         set_bud_en(bud_id, 1);
//         set_boost(1);
//         bat_charge_en();//TODO 

//         ldo_en();
//         // set_prechg(bud_id, 0);

//         _debug_cmd(p_bud_uart->_cmds_id);

//         p_bud_uart->_cmd_index = 0;   //第一条指令
//         p_bud_uart->state = APP_UART_STATE_TX;
//         // p_bud_uart->_retry_count = RETRY_TIME; //
//         // break;

//     case APP_UART_STATE_TX:
//     // if(p_bud_uart->_cmds_id == UART_CMD_LID_OPEN)
//     // {
//     //     set_boost_en(BUD_ID_LFET, 1); //开启
//     //     set_boost_en(BUD_ID_RIGHT, 1); //开启
//     //     set_bud_en(BUD_ID_LFET, 1);
//     //     set_bud_en(BUD_ID_RIGHT, 1);
//     //     set_boost(1);
//     //     bat_charge_en();//TODO 

//     //     ldo_en();

//     //     bud_uart_tx_retry(BUD_ID_LFET ,cmd_5E_ping, 2);
//     //     delay_ms(2);
//     //     bud_uart_tx_retry(BUD_ID_RIGHT ,cmd_5E_ping, 2);
//     //     delay_ms(2);
//     //     bud_uart_tx_retry(BUD_ID_LFET ,cmd_64_case_ver, 2);
//     //     delay_ms(2);
//     //     bud_uart_tx_retry(BUD_ID_RIGHT ,cmd_64_case_ver, 2);
//     //     delay_ms(2);
//     //     bud_uart_tx_retry(BUD_ID_LFET ,cmd_54_bat, 2);
//     //     delay_ms(2);
//     //     bud_uart_tx_retry(BUD_ID_RIGHT ,cmd_54_bat, 2);
//     //     delay_ms(2);
//     //     bud_uart_tx_retry(BUD_ID_LFET ,cmd_56_case_lid, 2);
//     //     delay_ms(2);
//     //     bud_uart_tx_retry(BUD_ID_RIGHT ,cmd_56_case_lid, 2);
//     //     delay_ms(2);
//     //     bud_uart_tx_retry(BUD_ID_LFET ,cmd_52_wakeupble, 2);
//     //     delay_ms(2);
//     //     bud_uart_tx_retry(BUD_ID_RIGHT ,cmd_52_wakeupble, 2);
//     //     delay_ms(2);    
//     //     bud_uart_tx_retry(BUD_ID_LFET ,cmd_56_case_lid, 2);
//     //     delay_ms(2);
//     //     bud_uart_tx_retry(BUD_ID_RIGHT ,cmd_56_case_lid, 2);
//     //     delay_ms(2);
//     //     p_bud_uart->state = APP_UART_STATE_IDLE;
//     //     break;

//     // }
//         // if(p_bud_uart->_delay_count)
//         // {
//         //     p_bud_uart->_delay_count --;
//         //     break;
//         // }
//         // else
//         // {
//         //     p_bud_uart->_delay_count = 1;
//         // }

        
        

//         // uint8_t _send_all = 1;
//         // while(_send_all)
//         {
//             delay_ms(2);
//             const app_bud_uart_cmd_t *p_cmd = &_app_bud_uart_cmd_map[p_bud_uart->_cmds_id];
//             ret = bud_uart_tx_retry(bud_id, p_cmd->cmd[p_bud_uart->_cmd_index], 3);
//             if(ret == 0)
//             {
//                 p_bud_uart->_cmd_index++;
//                 if(p_bud_uart->_cmd_index >= p_cmd->len)
//                 {
//                     p_bud_uart->state = APP_UART_STATE_IDLE;
//                     // _send_all = 0;
//                     p_bud_uart->_is_send_done;
//                     DEBUG_LOG("[%s uart OK [%d]]\n", bud_id == BUD_ID_LFET? "LFET" : "RIGHT",p_bud_uart->_cmd_index);
//                     p_bud_uart->_cmd_index = 0;
//                 }
//             }
//             else
//             {
//                 p_bud_uart->state = APP_UART_STATE_IDLE;
//                 p_bud_uart->_is_send_done;
//                 // _send_all = 0;
//                 DEBUG_LOG("[%s uart err [%d]]\n", bud_id == BUD_ID_LFET? "LFET" : "RIGHT",p_bud_uart->_cmd_index);
//             }
//         }
//         // delay_ms(10);
//         break;


//         // ldo_en();
//         // // boost_en();   
//         // // bud_boost_right_en();
//         // bud_prechg_right_dis();
//         // bud_uart_right_dis();

//         // // bud_boost_left_en();
//         // bud_prechg_left_dis();
//         // bud_uart_left_dis();


//         // bud_wakeup(BUD_ID_LFET);
//         // bud_wakeup(BUD_ID_RIGHT);

//         // bud_cmd_tx(BUD_ID_RIGHT, cmd_5E_ping);
//         // bud_cmd_rx(BUD_ID_RIGHT);
//         // break;


//     //     bud_cmd_tx(bud_id, case_lid_cmd_list[p_bud_uart->_cmd_index]);
//     // //     p_bud_uart->state = APP_UART_STATE_RX;
//     // //     // break;

//     // // case APP_UART_STATE_RX:
//     //     if (bud_cmd_rx(bud_id) == 0)
//     //     {
//     //         if (p_bud_uart->_cmd_index >= 5)
//     //         {
//     //             p_bud_uart->state = APP_UART_STATE_IDLE;
//     //         }
//     //         else
//     //         {
//     //             p_bud_uart->_cmd_index++;
//     //             p_bud_uart->state = APP_UART_STATE_TX;
//     //         }
//     //     }
//     //     else
//     //     {
//     //         if (p_bud_uart->_retry_count)
//     //         {
//     //             p_bud_uart->_retry_count--;
//     //             p_bud_uart->state = APP_UART_STATE_TX;
//     //         }
//     //         else
//     //         {
//     //             p_bud_uart->_cmd_index = 0; // 第一条指令
//     //             p_bud_uart->state = APP_UART_STATE_IDLE;
//     //         }
//     //     }
//     //     delay_ms(10);
//     //     break;

//     default:
//         break;
//     }
// }




