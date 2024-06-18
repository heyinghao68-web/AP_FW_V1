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

void set_chg_disable(uint8_t on_off)
{
    set_gpio(CHG_DISABLE_PORT, CHG_DISABLE_PIN, on_off);
}

void set_boost(uint8_t on_off)
{
    set_gpio(BOOST_EN_PORT, BOOST_EN_PIN, on_off);
}

void set_boost_en(uint8_t bud_id, uint8_t on_off)
{
    if (bud_id == BUD_ID_LFET)
        set_gpio(BOOST_EN_LEFT_PORT, BOOST_EN_LEFT_PIN, on_off);
    else
        set_gpio(BOOST_EN_RIGHT_PORT, BOOST_EN_RIGHT_PIN, on_off);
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
    on_off = !on_off;
    set_gpio(DEAD_CASE_L_PORT, DEAD_CASE_L_PIN, on_off);
#else
    set_gpio(DEAD_CASE_L_PORT, DEAD_CASE_L_PIN, on_off);
#endif
}

//-----------------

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


