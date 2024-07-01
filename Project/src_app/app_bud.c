#include "app_bud.h"



//耳机-
typedef struct
{
    uint8_t bat_is_full;
    uint8_t _is_in_box_old;
    uint8_t is_in_box;//是否在盒
    // uint8_t _wait_count;//跳过检测
}bud_t;


bud_t bud[2];




//电量判断
void app_bud_set_bat_state(uint8_t bud_id, uint8_t is_full)
{
    bud_t *p_bud = &bud[bud_id];
    p_bud->bat_is_full =  is_full;

#if DEBUG_BUD_BAT
    DEBUG_LOG("[%s bud %s]\n", bud_id == BUD_ID_LFET? "LFET" : "RIGHT", is_full?"full":"not full");
#endif
    // set_boost_en(bud_id, is_full?0:1);//TODO
}


//耳机充电管理
void app_bud_charge_handle()
{
    uint8_t _is_on = 0;
    if (bud[BUD_ID_LFET].bat_is_full == 0)
    {
        _is_on = 1;
    }
    set_boost_en(BUD_ID_LFET, _is_on);
    set_bud_en(BUD_ID_LFET, _is_on);

    _is_on = 0;
    if (bud[BUD_ID_RIGHT].bat_is_full == 0)
    {
        _is_on = 1;
    }
    set_boost_en(BUD_ID_RIGHT, _is_on);
    set_bud_en(BUD_ID_RIGHT, _is_on);

    if (bud[BUD_ID_LFET].bat_is_full == 1 && bud[BUD_ID_RIGHT].bat_is_full == 1)
    {
        set_boost(0);
    }
    else
    {
        set_boost(1);
    }
}


// void app_bud_wakeup_1(uint8_t bud_id)
// {
//     bud_t *p_bud = &bud[bud_id];
//     set_boost_en(bud_id, 0);
//     set_prechg(bud_id, 0);
//     set_bud_en(bud_id, 0);

//     delay_ms(50);//??

//     set_ldo(1);
//     set_boost(1);
//     set_boost_en(bud_id, 1);
//     set_prechg(bud_id, 1);
//     set_bud_en(bud_id, 1);

//     delay_ms(50);
//     set_prechg(bud_id, 0);//关闭prechg
// }


void app_bud_data_init(uint8_t bud_id)
{
    bud_t *p_bud = &bud[bud_id];
    p_bud->_is_in_box_old = -1;
    //p_bud->_wait_count = 0;
}

void app_bud_event_handler(uint8_t bud_id, uint8_t is_in_box)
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

void app_bud_init()
{
    ldo_en();
    boost_en();
    // bat_charge_en();
    bud_boost_left_en();
    bud_boost_right_en();
    // bud_prechg_left_en();
    // bud_prechg_right_en();
    // bud_uart_left_en();
    // bud_uart_right_en();

    set_ldo(0);
    set_boost(0);
    set_boost_en(BUD_ID_LFET, 0);
    set_boost_en(BUD_ID_RIGHT, 0);
    // set_prechg(BUD_ID_LFET, 0);
    // set_prechg(BUD_ID_RIGHT, 0);
    // set_bud_en(BUD_ID_LFET, 1);

    app_bud_data_init(BUD_ID_LFET);
    app_bud_data_init(BUD_ID_RIGHT);

    // TIM_Enable(TIM6, ENABLE);
}

void _is_in_box_update(uint8_t bud_id, uint8_t is_in_box)
{
    bud_t *p_bud = &bud[bud_id];
    p_bud->is_in_box = is_in_box;//更新状态
    if(p_bud->_is_in_box_old != p_bud->is_in_box)
    {
        DEBUG_LOG("[%s %s]\n", bud_id == BUD_ID_LFET? "LFET" : "RIGHT", is_in_box? "in box" : "out box");
        // p_bud->event(bud_id, is_in_box);
        app_bud_event_handler(bud_id, is_in_box);
    }
    p_bud->_is_in_box_old = p_bud->is_in_box;
}



// //_is_rise：1--拉高
// void bud_detect_pulse_set(uint8_t bud_id, uint8_t _is_rise)
// {
//     set_boost_en(bud_id, 0); //关闭5V
//     bud_detect_exti_Enable(bud_id, ENABLE);
//     set_prechg(bud_id, _is_rise);
// }


// //这个函数需要关闭boost一段时间的，直到检测到det信号，所以一样要
// //1---out, 0---in
// //原 check_budr_det_signal
// uint8_t check_bud_det_signal(uint8_t bud_id)
// {
//     uint8_t is_out = 0;
//     event.wait_det = 0;
//     bud_detect_pulse_set(bud_id,0);
//     delay_ms(20); //这个时间可以调整--高电平时间（时间越长，高电平越久）
//     bud_detect_pulse_set(bud_id,1);
//     buds_detect_timer_enable(); 
//     delay_10us(10);//300us
//     bud_detect_pulse_set(bud_id,0);

//     while (event.wait_det == 0)
//     {
//         if (event.intr.det[bud_id] == DET_INT_EVENT_EXIST)
//         {
//             // event.wait_det = 0;
//             // DEBUG_LOG("[bud det ]\n");
//             is_out = 1;
//             break;
//             // return 1;
//         }
//     }
//     event.wait_det = 0;
//     set_boost_en(bud_id, 1); //
//     return is_out;
//     // return 0;
// }

void app_bud_is_in_box_handle(uint8_t bud_id)
{
    uint8_t _is_out ;
    // _is_out = check_bud_det_signal(bud_id);
    _is_in_box_update(bud_id, _is_out? 0 : 1);
    return;
}
