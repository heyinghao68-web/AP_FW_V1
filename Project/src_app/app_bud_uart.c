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



void app_uart_start(uint8_t bud_id, uint8_t cmd_id)
{
    app_bud_uart_t *p_bud_uart = &bud_uart[bud_id];
    p_bud_uart->state = APP_UART_STATE_TX_START;
    p_bud_uart->_cmds_id = cmd_id;
}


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
    UART_CMD_LID = 0,
    UART_CMD_PAIR = 0,
}app_bud_uart_cmd_id_t;

typedef struct 
{
    uint8_t cmd_id;
    uint8_t len;
    const uint8_t *cmd;
}app_bud_uart_cmd_t;

const uint8_t lid_cmd_list[] = {
    cmd_5E_ping, 
    cmd_64_case_ver, 
    cmd_54_bat, 
    cmd_56_case_lid, 
    // cmd_52_wakeupble, 
    };

const uint8_t pair_cmd_list[] = {
    cmd_56_case_lid, 
    cmd_50_key, 
    cmd_56_case_lid, 
    };

//uart指令列表
#define SIZE(cmd_list) sizeof(cmd_list)/sizeof(cmd_list[0])
const app_bud_uart_cmd_t _app_bud_uart_cmd_map[] = {
    {UART_CMD_LID, SIZE(lid_cmd_list), lid_cmd_list},
    {UART_CMD_PAIR, SIZE(pair_cmd_list), pair_cmd_list},
};


// void _debug_cmd(uint8_t bud_id)
// {
//     app_bud_uart_t *p_bud_uart = &bud_uart[bud_id];

//     char *_s[] = {
//         "APP_UART_STATE_IDLE",
//         // "APP_UART_STATE_WAKEUP",
//         // "APP_UART_STATE_WAIT_WAKEUP_DONE",
//         "APP_UART_STATE_TX_START",
//         "APP_UART_STATE_TX",
//         // "APP_UART_STATE_RX",
//         // "APP_UART_STATE_RX_FAIL",
//     };
//     if(p_bud_uart->_state_old != p_bud_uart->state)
//     {
//         DEBUG_LOG("[%s uart state: %s]\n", bud_id == BUD_ID_LFET ? "Left" : "Right", _s[p_bud_uart->state]);
//         p_bud_uart->_state_old = p_bud_uart->state;
//     }
// }

//发送开/关盖
void app_uart_lid_change(uint8_t bud_id)
{
    app_uart_start(bud_id, UART_CMD_LID);
}

//配对
void app_uart_pair()
{
    app_uart_start(BUD_ID_LFET, UART_CMD_PAIR);//不区分左右 TODO
}
 

//状态机（定时）
void app_uart_state_handle(uint8_t bud_id)
{
    uint8_t ret = 0;

    app_bud_uart_t *p_bud_uart = &bud_uart[bud_id];
    _debug_uart_state(bud_id);
    switch (p_bud_uart->state)
    {
    // case APP_UART_STATE_IDLE:
    //     break;

    // case APP_UART_STATE_WAKEUP:
    //     app_wakeup_start(bud_id);
    //     p_bud_uart->state = APP_UART_STATE_WAIT_WAKEUP_DONE;
    //     break;

    // case APP_UART_STATE_WAIT_WAKEUP_DONE:
    //     if(app_wakeup_is_running(bud_id) == 0)
    //     {
    //         p_bud_uart->state = APP_UART_STATE_TX_START;
    //     }

    //     // bud_cmd_test();
    //     break;

    case APP_UART_STATE_TX_START:

        // // ldo_en();
        // // boost_en();
        // // bat_charge_en();
        // // bud_boost_left_en();
        // // bud_boost_right_en();
        // // bud_prechg_left_en();
        // // bud_prechg_right_en();
        // // bud_uart_left_en();
        // // bud_uart_right_en();

        // // gpio_on(DEAD_CASE_L_PORT,DEAD_CASE_L_PIN);      //LDO
        // // gpio_off(BOOST_EN_PORT,BOOST_EN_PIN);           //BOOST 5V
        // // gpio_off(BOOST_EN_LEFT_PORT,BOOST_EN_LEFT_PIN); //boost en loadswitch
        // // gpio_off(BOOST_EN_RIGHT_PORT, BOOST_EN_RIGHT_PIN);//boost en loadswitch
        // // gpio_off(BUD_PRECHG_LEFT_PORT,BUD_PRECHG_LEFT_PIN);
        // // gpio_off(BUD_PRECHG_RIGHT_PORT,BUD_PRECHG_RIGHT_PIN);


        p_bud_uart->_cmd_index = 0;   //第一条指令
        p_bud_uart->state = APP_UART_STATE_TX;
        // p_bud_uart->_retry_count = RETRY_TIME; //
        // break;

    case APP_UART_STATE_TX:
        // if(p_bud_uart->_delay_count)
        // {
        //     p_bud_uart->_delay_count --;
        //     break;
        // }
        // else
        // {
        //     p_bud_uart->_delay_count = 1;
        // }
        
        set_boost_en(bud_id, 1); //开启
        set_bud_en(bud_id, 1);
        set_boost(1);
        bat_charge_en();//TODO 

        ldo_en();
        // set_prechg(bud_id, 0);

        uint8_t _sending = 1;
        while(_sending)
        {
            // delay_ms(2);
            ret = bud_uart_tx_retry(bud_id, _app_bud_uart_cmd_map[p_bud_uart->_cmds_id].cmd[p_bud_uart->_cmd_index], 3);
            if(ret == 0)
            {
                p_bud_uart->_cmd_index++;
                if(p_bud_uart->_cmd_index >= _app_bud_uart_cmd_map[p_bud_uart->_cmds_id].len)
                {
                    p_bud_uart->state = APP_UART_STATE_IDLE;
                    _sending = 0;
                    DEBUG_LOG("[%s uart OK [%d]]\n", bud_id == BUD_ID_LFET? "LFET" : "RIGHT",p_bud_uart->_cmd_index);
                    p_bud_uart->_cmd_index = 0;
                }
            }
            else
            {
                p_bud_uart->state = APP_UART_STATE_IDLE;
                _sending = 0;
                DEBUG_LOG("[%s uart err [%d]]\n", bud_id == BUD_ID_LFET? "LFET" : "RIGHT",p_bud_uart->_cmd_index);
            }
        }
        // delay_ms(10);
        break;


        // ldo_en();
        // // boost_en();   
        // // bud_boost_right_en();
        // bud_prechg_right_dis();
        // bud_uart_right_dis();

        // // bud_boost_left_en();
        // bud_prechg_left_dis();
        // bud_uart_left_dis();


        // bud_wakeup(BUD_ID_LFET);
        // bud_wakeup(BUD_ID_RIGHT);

        // bud_cmd_tx(BUD_ID_RIGHT, cmd_5E_ping);
        // bud_cmd_rx(BUD_ID_RIGHT);
        // break;


    //     bud_cmd_tx(bud_id, case_lid_cmd_list[p_bud_uart->_cmd_index]);
    // //     p_bud_uart->state = APP_UART_STATE_RX;
    // //     // break;

    // // case APP_UART_STATE_RX:
    //     if (bud_cmd_rx(bud_id) == 0)
    //     {
    //         if (p_bud_uart->_cmd_index >= 5)
    //         {
    //             p_bud_uart->state = APP_UART_STATE_IDLE;
    //         }
    //         else
    //         {
    //             p_bud_uart->_cmd_index++;
    //             p_bud_uart->state = APP_UART_STATE_TX;
    //         }
    //     }
    //     else
    //     {
    //         if (p_bud_uart->_retry_count)
    //         {
    //             p_bud_uart->_retry_count--;
    //             p_bud_uart->state = APP_UART_STATE_TX;
    //         }
    //         else
    //         {
    //             p_bud_uart->_cmd_index = 0; // 第一条指令
    //             p_bud_uart->state = APP_UART_STATE_IDLE;
    //         }
    //     }
    //     delay_ms(10);
    //     break;

    default:
        break;
    }
}




