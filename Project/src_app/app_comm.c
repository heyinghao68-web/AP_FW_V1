#include "app_comm.h"



app_event_t event;
// app_state


uint8_t _debug = 1;



void set_gpio(GPIO_Module *GPIOx, uint16_t Pin, uint8_t on_off)
{
    if (on_off)
        gpio_on(GPIOx, Pin);
    else
        gpio_off(GPIOx, Pin);
}

#if USE_NEW_BORAD
void set_left_right_en(uint8_t on_off)
{
    set_gpio(BUD_EN_LEFT_RIGHT_PORT, BUD_EN_LEFT_RIGHT_PIN, on_off);
}
#endif

// void set_chg_disable(uint8_t on_off)
// {
//     set_gpio(CHG_DISABLE_PORT, CHG_DISABLE_PIN, on_off);
// }

void set_boost(uint8_t on_off)
{
    set_gpio(BOOST_EN_PORT, BOOST_EN_PIN, on_off);
}

void set_boost_en(uint8_t bud_id, uint8_t on_off)
{
// #if USE_NEW_BORAD==0//test
    if (bud_id == BUD_ID_LFET)
        set_gpio(BOOST_EN_LEFT_PORT, BOOST_EN_LEFT_PIN, on_off);
    else
        set_gpio(BOOST_EN_RIGHT_PORT, BOOST_EN_RIGHT_PIN, on_off);
// #endif
}

void set_prechg(uint8_t bud_id, uint8_t on_off)
{
    if (bud_id == BUD_ID_LFET)
        set_gpio(BUD_PRECHG_LEFT_PORT, BUD_PRECHG_LEFT_PIN, on_off);
    else
        set_gpio(BUD_PRECHG_RIGHT_PORT, BUD_PRECHG_RIGHT_PIN, on_off);
}

void set_bud_en(uint8_t bud_id, uint8_t on_off)
{
    if (bud_id == BUD_ID_LFET)
        set_gpio(BUD_EN_LEFT_PORT, BUD_EN_LEFT_PIN, on_off);
    else
        set_gpio(BUD_EN_RIGHT_PORT, BUD_EN_RIGHT_PIN, on_off);
}

uint8_t get_det(uint8_t bud_id)
{
    uint8_t ret = -1;
    if (bud_id == BUD_ID_LFET)
        ret = GPIO_ReadInputDataBit(BUD_DET_RET_LEFT_PORT, BUD_DET_RET_LEFT_PIN);
    else
        ret = GPIO_ReadInputDataBit(BUD_DET_RET_RIGHT_PORT, BUD_DET_RET_RIGHT_PIN);
    return ret;
}

void set_ldo(uint8_t on_off)
{
#if USE_NEW_BORAD
    // on_off = !on_off;
    set_gpio(DEAD_CASE_L_PORT, DEAD_CASE_L_PIN, on_off);
#else
    set_gpio(DEAD_CASE_L_PORT, DEAD_CASE_L_PIN, on_off);
#endif
}

//-----------------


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
            DEBUG_LOG("\n--------------------\n[key press 1s]\n--------------------\n");
            event.key = KEY_EVENT_PAIRE_PREPARE;
        }
        if (key._timer == KEY_5S_LONG_TIME)
        {
            DEBUG_LOG("\n--------------------\n[key press 5s]\n--------------------\n");
            event.key = KEY_EVENT_PAIRE;
        }
        if (key._timer > KEY_15S_LONG_TIME)
        {
            event.key = KEY_EVENT_RESET;
            DEBUG_LOG("\n--------------------\n[key press 15s]\n--------------------\n");
            key.state = KEY_STATE_NONE;
        }
        break;

    case KEY_STATE_RELAESE:
        if( key._timer < KEY_SHORT_TIME)
        {
            DEBUG_LOG("\n--------------------\n[key short press]\n--------------------\n");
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
            DEBUG_LOG("\n\n--------------------\n[intr- lid open]\n--------------------\n");
            event.lid = LID_EVENT_OPEN;
        }
        break;
    case LID_INT_EVENT_CLOSE:
        delay_10us(10);
        if(is_lid_open() == 0)
        {
            DEBUG_LOG("\n\n--------------------\n[intr- lid close]\n--------------------\n");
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
            DEBUG_LOG("\n\n--------------------\n[intr- chg in]\n--------------------\n");
            event.chg = CHG_EVENT_IN;
        }
        break;
    case CHG_INT_EVENT_OUT:
        delay_10us(10);
        if(get_5V() == 0)
        {
            DEBUG_LOG("\n\n--------------------\n[intr- chg out]\n--------------------\n");
            event.chg = CHG_EVENT_IN;
        }
        break;
    default:

        break;
    }
}

void con_int_handle()
{
    DEBUG_LOG("[con int:%d]", event.intr.lid);
    // //平时 -- 检测


    //中断 
    switch (event.intr.con)
    {
    case CON_INT_EVENT_IN:
        delay_10us(10);
        if(get_con_0v())
        {
            DEBUG_LOG("\n\n--------------------\n[intr- con in]\n--------------------\n");
            event.con = CON_EVENT_IN;
        }
        break;
    case CON_INT_EVENT_OUT:
        delay_10us(10);
        if(get_con_0v() == 0)
        {
            DEBUG_LOG("\n\n--------------------\n[intr- con out]\n--------------------\n");
            event.con = CON_EVENT_IN;
        }
        break;
    default:

        break;
    }
}


void lightning_cmd()
{
    lightning_en_cmd(ACC1_ID0_PORT, ACC1_ID0_PIN);
    lightning_en_cmd(ACC2_ID1_PORT, ACC2_ID1_PIN);
}

void lightning_handle_1s()
{
    static uint8_t count = 0;
    if (count++ > 10)
    {
        count = 0;
        if (get_5V() || get_con_0v()) // 一个有效就行
        {
            lightning_cmd();
        }
    }
}

//---------------------------
//电池电量
#define CASE_BAT_POWER_EMPTY        5   //
#define CASE_BAT_POWER_LOW          30  // <30
#define CASE_BAT_POWER_NORMAL       90  // <90
#define CASE_BAT_POWER_FULL         95  // >95

// void update_bat_voltage()
// {
//     uint8_t percent = 0;

//    percent = get_bat_percent();
//     bat_level_t level = set_case_bat_level(percent);
// }


bat_level_t convert_case_bat_level(uint8_t percent)
{
    bat_level_t level;
    if(percent > CASE_BAT_POWER_NORMAL)
        level = BAT_FULL;
    else if(percent > CASE_BAT_POWER_LOW)
        level = BAT_NORMAL;
    else
        level = BAT_LOW;

    return level;
}

//---------------------------

uint8_t is_key_press()
{
    return get_key() == 0;
}

uint8_t is_lid_open()
{
    return get_lid() == 1;
}


//---------------------------
//充满：高电平
//充电：连续1/2次的高或低，
//故障：连续高/低 超过3
//无：连续低

//开临时的timer检测

typedef enum {
    
}charger_gp0_t;

//在中断中检测高电平，
void set_gp0_intr_handle()
{
    uint8_t state = 0;
    static uint8_t hi_count = 0;
    state = gpio_read(GP0_PORT, GP0_PIN);
    if(state == 1)
    {
        hi_count++;
    }
    else
    {
        if(hi_count > 10)
        {

        }
        hi_count = 0;
    }
}

uint8_t get_gp0_state()
{

}

void gp0_handle()
{
    static uint8_t data[20] = 0;
    static uint8_t count = 0;

    uint8_t state = get_gp0_state();
    data[count] = state;
    if (count++ > 19)
        count = 0;


}


//---------------------------

void factory_mode_handle()
{
    uint16_t rx_len;
    uint8_t buffer[20];

    rx_len = uart_debug_receive_timeout(buffer, sizeof(buffer), 0);
    if(rx_len)
    {
        uart_debug_send(buffer,rx_len);
    }
}


