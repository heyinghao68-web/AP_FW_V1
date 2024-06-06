#include "app_bud.h"

#include <stdio.h>
#include <string.h>
//BUD_ID_LFET 

//耳机-
typedef struct
{
    uint8_t _in_box_state_old;
    uint8_t in_box_state;

}bud_t;


//定义一个函数指针
//


bud_t bud[2];
// bud_t *p_bud = bud;









void set_gpio(GPIO_Module* GPIOx, uint16_t Pin, uint8_t on_off)
{
    if (on_off)
        gpio_on(GPIOx, Pin);
    else
        gpio_off(GPIOx, Pin);
}


void set_boost(uint8_t on_off)
{
    set_gpio(BOOST_EN_PORT,BOOST_EN_PIN,on_off);
}

void set_boost_en(uint8_t bud_id, uint8_t on_off)
{
    if(bud_id == BUD_ID_LFET)
        set_gpio(BOOST_EN_LEFT_PORT,BOOST_EN_LEFT_PIN,on_off);
    else
        set_gpio(BOOST_EN_RIGHT_PORT,BOOST_EN_RIGHT_PIN,on_off);
}

void set_prechg(uint8_t bud_id, uint8_t on_off)
{
    if(bud_id == BUD_ID_LFET)
        set_gpio(BUD_PRECHG_LEFT_PORT,  BUD_PRECHG_LEFT_PIN,on_off);
    else
        set_gpio(BUD_PRECHG_RIGHT_PORT, BUD_PRECHG_RIGHT_PIN,on_off);
}


void set_bud_en(uint8_t bud_id, uint8_t on_off)
{
    if(bud_id == BUD_ID_LFET)
        set_gpio(BUD_EN_LEFT_PORT,  BUD_EN_LEFT_PIN,on_off);
    else
        set_gpio(BUD_EN_RIGHT_PORT, BUD_EN_RIGHT_PIN,on_off);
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


void bud_wakeup_1(uint8_t bud_id)
{
    bud_t *p_bud = &bud[bud_id];
    set_boost_en(bud_id, 0);
    set_prechg(bud_id, 0);
    set_bud_en(bud_id, 0);

    delay_ms(50);//??

    set_ldo(1);
    set_boost(1);
    set_boost_en(bud_id, 1);
    set_prechg(bud_id, 1);
    set_bud_en(bud_id, 1);

    delay_ms(50);
    set_prechg(bud_id, 0);//关闭prechg
}

void bud_init()
{
    ldo_en();
    boost_en();
    bat_charge_en();
    bud_boost_left_en();
    bud_boost_right_en();
    bud_prechg_left_en();
    bud_prechg_right_en();
    bud_uart_left_en();
    bud_uart_right_en();

    set_ldo(0);
    set_boost(0);
    set_boost_en(BUD_ID_LFET, 0);
    set_boost_en(BUD_ID_RIGHT, 0);
    set_prechg(BUD_ID_LFET, 0);
    set_prechg(BUD_ID_RIGHT, 0);
    // set_bud_en(BUD_ID_LFET, 1);

    bud[0]._in_box_state_old = -1;
    bud[1]._in_box_state_old = -1;

    TIM_Enable(TIM6, ENABLE);
}


void _update_in_box_state(uint8_t bud_id, uint8_t is_in_box)
{
    bud_t *p_bud = &bud[bud_id];
    p_bud->in_box_state = is_in_box;
    if(p_bud->_in_box_state_old != p_bud->in_box_state)
    {
        DEBUG_LOG("[%s %s]\n", bud_id == BUD_ID_LFET? "LFET" : "RIGHT", is_in_box? "in box" : "out box");
    }
    p_bud->_in_box_state_old = p_bud->in_box_state;
}


volatile uint8_t _in ;
volatile uint8_t _in_1 ; //调试


//在盒状态更新
//
//耳机在盒状态检测
//唤醒
//开启prechg -300us
//检测det
//
void bud_update_in_box_state(uint8_t bud_id)
{
    //先使用阻塞的方式（TODO）
    bud_t *p_bud = &bud[bud_id];
    uint8_t _in ;
    // bud_wakeup_1(bud_id);

    //设置环境
    set_ldo(1);//需要ldo供电
    // set_boost(1);
    set_boost_en(bud_id, 0); //需要关闭 当前boost
    set_bud_en(bud_id, 0);

    //预检测 --避开每隔10秒出现的低电平（280ms）
    _in = get_det(bud_id);
    if(_in == 1)//高电平--才开始检测
    {
        //充电
        set_prechg(bud_id, 1);
        delay_10us(30);//300us
        set_prechg(bud_id, 0);

        //检测
        // delay_10us(30);
        _in_1 = get_det(bud_id);
        _update_in_box_state(bud_id, _in_1);
    }
}

//正常应该检测到det拉低，还要检测它被拉高，可能有误报








uint8_t bud_get_in_box_state(uint8_t bud_id)
{
    return 0;
}