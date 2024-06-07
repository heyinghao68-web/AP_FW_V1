#include "app_bud.h"

#include <stdio.h>
#include <string.h>
//BUD_ID_LFET 

//耳机-
typedef struct
{
    uint8_t _in_box_state_old;
    uint8_t in_box_state;
    uint8_t _wait_count;
    // void (*event)(uint8_t bud_id, uint8_t is_in_box);
}bud_t;


bud_t bud[2];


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


void bud_data_init(uint8_t bud_id)
{
    bud_t *p_bud = &bud[bud_id];
    p_bud->_in_box_state_old = -1;
    p_bud->_wait_count = 0;
}

void bud_event_handler(uint8_t bud_id, uint8_t is_in_box)
{
    if (bud_id == BUD_ID_LFET)
    {
        if (is_in_box)
        {
            event.bud  = BUD_EVENT_IN_BOX_LEFT;
        }
        else
            event.bud  = BUD_EVENT_OUT_BOX_LEFT;
    }
    else
    {
        if (is_in_box)
        {
            event.bud  = BUD_EVENT_IN_BOX_RIGHT;
        }
        else
            event.bud  = BUD_EVENT_OUT_BOX_RIGHT;
    }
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

    bud_data_init(BUD_ID_LFET);
    bud_data_init(BUD_ID_RIGHT);

    TIM_Enable(TIM6, ENABLE);
}



void _update_in_box_state(uint8_t bud_id, uint8_t is_in_box)
{
    bud_t *p_bud = &bud[bud_id];
    p_bud->in_box_state = is_in_box;
    if(p_bud->_in_box_state_old != p_bud->in_box_state)
    {
        DEBUG_LOG("[%s %s]\n", bud_id == BUD_ID_LFET? "LFET" : "RIGHT", is_in_box? "in box" : "out box");
        // p_bud->event(bud_id, is_in_box);
        bud_event_handler(bud_id, is_in_box);
    }
    p_bud->_in_box_state_old = p_bud->in_box_state;
}


//-----------------------
//  在盒状态更新(定时)
//----------------------
//
//耳机在盒状态检测
//唤醒？
//开启prechg -300us
//检测det
void bud_update_in_box_state(uint8_t bud_id)
{
    //先使用阻塞的方式（TODO）
    bud_t *p_bud = &bud[bud_id];
    uint8_t _in ;
    // bud_wakeup_1(bud_id);

    //设置环境 -关闭 左/右耳boost
    set_ldo(1);//需要ldo供电
    // set_boost(1);
    set_boost_en(bud_id, 0); 
    set_bud_en(bud_id, 0);

    //需要延时几百ms在检测
    if(p_bud->_wait_count)
    {
        p_bud->_wait_count --;
        return;
    }

    //预检测 --避开每隔10秒出现的低电平（280ms）
    _in = get_det(bud_id);
    if(_in == 1)//高电平--才开始检测
    {
        //prechg 充电300us
        set_prechg(bud_id, 1);
        delay_10us(30);//300us
        set_prechg(bud_id, 0);

        //检测det
        _in = get_det(bud_id);
        _update_in_box_state(bud_id, _in);
    }
    else
    {
        p_bud->_wait_count = 2;
    }
}

//正常应该检测到det拉低，还要检测它被拉高，可能有误报



