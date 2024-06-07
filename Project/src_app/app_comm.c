#include "app_comm.h"

#include <stdio.h>
#include <string.h>
// BUD_ID_LFET


app_comm_event_t event;


void set_gpio(GPIO_Module *GPIOx, uint16_t Pin, uint8_t on_off)
{
    if (on_off)
        gpio_on(GPIOx, Pin);
    else
        gpio_off(GPIOx, Pin);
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
    set_gpio(DEAD_CASE_L_PORT, DEAD_CASE_L_PIN, on_off);
}

