
#include "app_bud_manage.h"

bud_state_t bud_state[2];
uint32_t bud_flag[2];
uint8_t bud_info[2][BUD_INFO_LEN];//get left ,store to left,send to right
uint8_t bud_tx_retry_cnt[2];

void bud_wakeup(uint8_t bud)
{
    if(BUD_ID_LFET == bud)
    {
        gpio_off(BOOST_EN_LEFT_PORT,BOOST_EN_LEFT_PIN);//boost en loadswitch
        gpio_off(BUD_PRECHG_LEFT_PORT,BUD_PRECHG_LEFT_PIN);//pre charge
        gpio_off(BUD_EN_LEFT_PORT,BUD_EN_LEFT_PIN);//bud en
        delay_ms(1000);//10ms 不唤醒，15~16ms是临界值，20ms能唤醒，使用50ms保证唤醒

        gpio_on(DEAD_CASE_L_PORT,DEAD_CASE_L_PIN);//LDO
        gpio_on(BOOST_EN_PORT,BOOST_EN_PIN);//BOOST 5V
        gpio_on(BOOST_EN_LEFT_PORT,BOOST_EN_LEFT_PIN);//boost en loadswitch
        gpio_on(BUD_PRECHG_LEFT_PORT,BUD_PRECHG_LEFT_PIN);//pre charge
        gpio_on(BUD_EN_LEFT_PORT,BUD_EN_LEFT_PIN);//bud en
    }
    else
    {
        gpio_off(BOOST_EN_RIGHT_PORT,BOOST_EN_RIGHT_PIN);//boost en loadswitch
        gpio_off(BUD_PRECHG_RIGHT_PORT,BUD_PRECHG_RIGHT_PIN);//pre charge
        gpio_off(BUD_EN_RIGHT_PORT,BUD_EN_RIGHT_PIN);//bud en
        delay_ms(1000);//10ms 不唤醒，15~16ms是临界值，20ms能唤  醒，使用50ms保证唤醒

        gpio_on(DEAD_CASE_L_PORT,DEAD_CASE_L_PIN);//LDO
        gpio_on(BOOST_EN_PORT,BOOST_EN_PIN);//BOOST 5V
        gpio_on(BOOST_EN_RIGHT_PORT,BOOST_EN_RIGHT_PIN);//boost en loadswitch
        gpio_on(BUD_PRECHG_RIGHT_PORT,BUD_PRECHG_RIGHT_PIN);//pre charge
        gpio_on(BUD_EN_RIGHT_PORT,BUD_EN_RIGHT_PIN);//bud en
    }
}

void bud_sleep(uint8_t bud)
{
    gpio_off(BOOST_EN_LEFT_PORT,BOOST_EN_LEFT_PIN);//boost en loadswitch
}

void bud_state_manage(bud_state_t *p_bud_state,uint8_t bud)
{
    switch(*p_bud_state)
    {
        case bud_state_sleep:
//            bud_sleep(bud);
//            delay_ms(1000);
//            *p_bud_state = bud_state_wakeup;
            break;
        case bud_state_wakeup:
            bud_wakeup(bud);
            *p_bud_state = bud_state_checkbud;
            break;
        case bud_state_checkbud:
            *p_bud_state = bud_state_64_version;
            break;
        case bud_state_5e_ping:
            bud_cmd_tx(bud,cmd_5E_ping);
            break;
        case bud_state_64_version:
            bud_cmd_tx(bud,cmd_64_case_ver);
            break;
        case bud_state_54_case_bat:
            bud_cmd_tx(bud,cmd_54_bat);
            break;
        case bud_state_get_bud_info:
            bud_cmd_tx(bud,cmd_56_case_lid);
            break;
        case bud_state_56_bud_lid:
            bud_cmd_tx(bud,cmd_56_case_lid);
            break;
        default:
            break;
    }
}

void bud_flag_handler(uint32_t *bud_flag,uint8_t bud)
{
    if(*bud_flag&&BUD_FLAG_WAIT_RX)
    {
        *bud_flag &= ~BUD_FLAG_WAIT_RX;
        if(bud_cmd_rx(bud)==0)
        {
            return;
        }
        else
        {
            for(uint8_t i=0;i<(BUD_TX_RETRY-1);i++)
            {
                bud_cmd_tx_retry(bud);
                if(bud_cmd_rx(bud)==0)
                {
                    break;
                }
            }
        }
    }
}

void bud_rx_cmd_handler(uint8_t bud,bud_cmd_t cmd)
{
    if(cmd!=(bud_str[bud].cmd+1))
    {
        return;
    }
    switch(cmd)
    {
        case cmd_55: 
            bud_info[bud][BUD_INFO_LEN-2] = bud_str[bud].rx_buffer[9];//bat level
            bud_info[bud][BUD_INFO_LEN-1] = bud_str[bud].rx_buffer[8];//bud charge state 02 充电 03 充满
            if(bud_flag[bud]&BUD_FLAG_GET_BUD_INFO)
            {
                bud_state[bud]=bud_state_56_bud_lid;
            }
            else
            {
                bud_state[bud]=bud_state_get_bud_info;
            }
            break;          
        case cmd_57:
            if(BUD_ID_LFET == bud)
            {
                bud_flag[BUD_ID_RIGHT] |= BUD_FLAG_GET_BUD_INFO;
            }
            else
            {
                bud_flag[BUD_ID_LFET] |= BUD_FLAG_GET_BUD_INFO;
            }
            if(bud_str[bud].rx_load_len >4)
            {
                bytes_copy(&(bud_info[bud][0]),&(bud_str[bud].rx_buffer[8]),bud_str[bud].rx_load_len -3);
            }
            if(bud_state[bud]==bud_state_56_bud_lid)
            {
                bud_state[bud]=bud_state_sleep;
            }
            else
            {
                bud_state[bud]=bud_state_56_bud_lid;
            }
            break;
        case cmd_5F:
            bud_state[bud] = bud_state_54_case_bat;
            break;
        case cmd_65:
            bud_state[bud] = bud_state_5e_ping;
            break;  
        default:
            break;
    }
}

void bud_manage(void)
{
    bud_state_manage(&bud_state[BUD_ID_LFET],BUD_ID_LFET);
    bud_flag_handler(&bud_flag[BUD_ID_LFET],BUD_ID_LFET);
    bud_state_manage(&bud_state[BUD_ID_RIGHT],BUD_ID_RIGHT);
    bud_flag_handler(&bud_flag[BUD_ID_RIGHT],BUD_ID_RIGHT);
}

void bud_manage_test(void)    
{
    bud_state[BUD_ID_LFET] = bud_state_wakeup;
    bud_state[BUD_ID_RIGHT] = bud_state_wakeup;
    bud_wakeup(BUD_ID_LFET);
    bud_wakeup(BUD_ID_RIGHT);
    uint8_t str[]={0xFF,0xBC,0x00,0x09,0x7E,0x5E,0x00,0x03,0x9F};
    while(1)
    {
        bud_manage();
//        bud_cmd_tx(BUD_ID_LFET,cmd_5E_ping);
//        bud_cmd_rx(BUD_ID_LFET);
//        bud_cmd_tx(BUD_ID_RIGHT,cmd_5E_ping);
//        bud_cmd_rx(BUD_ID_RIGHT);
    }
}
