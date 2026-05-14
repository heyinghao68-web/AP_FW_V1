#include "app_bud.h"

#define BUD_BAT_POWER_EMPTY         5   //
#define BUD_BAT_POWER_LOW           10  // <10
#define BUD_BAT_POWER_NORMAL        90  // <90
#define BUD_BAT_POWER_FULL          95  // >95

//耳机-
typedef struct
{
    uint8_t en_charge; //允许充电
    uint8_t bat_level;//百分比
    uint8_t bat_percent;//百分比
    uint8_t bat_is_full;
    uint8_t _is_in_box_old;
    uint8_t is_in_box;//是否在盒

    uint8_t adc_count;//

    uint8_t charge_when_no_power_timer;//掉电预充
    uint8_t is_charge_when_no_power;//掉电预充

    uint8_t send_when_no_bud_timer;
    // uint8_t _wait_count;//跳过检测
}bud_t;


bud_t bud[2];


#if  P2_UPDATE_5V_WHEN_CONNECT
void set_en_charge(u8 bud_id, u8 _en_charge)
{
    bud[bud_id].en_charge = _en_charge;
}
#endif

// bat_level_t get_bud_bat_level(uint8_t soc)
bat_level_t convert_bud_bat_level(uint8_t soc)
{   
    bat_level_t level;
    if(soc > BUD_BAT_POWER_NORMAL)
        level = BAT_FULL;
    else if(soc > BUD_BAT_POWER_LOW)
        level = BAT_NORMAL;
    else 
        level = BAT_LOW;
    return level;
}


bat_level_t get_bud_bat_level(uint8_t bud_id)
{
    return bud[bud_id].bat_level;
}

uint8_t get_bud_bat_percent(uint8_t bud_id)
{
    return bud[bud_id].bat_percent ;
}

void set_bud_bat_percent(uint8_t bud_id, uint8_t soc)
{
    bud[bud_id].bat_percent = soc;
    bud[bud_id].bat_level = convert_bud_bat_level(soc);
}

//电量判断
void app_bud_set_bat_state(uint8_t bud_id, uint8_t is_full)
{
    bud[bud_id].bat_is_full =  is_full;

#if DEBUG_BUD_BAT
    DEBUG_LOG("[%s bud %s]\n", bud_id == BUD_ID_LFET? "LFET" : "RIGHT", is_full?"full":"not full");
#endif
    // set_boost_en(bud_id, is_full?0:1);//TODO
}


uint8_t is_bud_bat_full(uint8_t bud_id)
{
    return bud[bud_id].bat_is_full;
}

uint8_t get_bud_en_charge(uint8_t bud_id)
{
    return bud[bud_id].en_charge;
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
    // bud_t *p_bud = &bud[bud_id];
    bud[bud_id]._is_in_box_old = -1;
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

uint8_t app_bud_is_inbox(uint8_t bud_id)
{
    // return 0;//test
    if(bud_uart_is_connect(bud_id))
    {
        return 1;
    }
    // return (bud_uart_is_connect(bud_id));//通讯结果作为在不在盒的标准
    
    return bud[bud_id].is_in_box;
}


// XM-D_01-
void app_bud_init(void)
{
    ldo_en();
    boost_en();
    bud_boost_left_en();
    bud_boost_right_en();
#if TEST_BUD_BOOST_BUG
    set_boost_en(BUD_ID_RIGHT, 0);
    set_boost_en(BUD_ID_RIGHT, 1);
    set_boost_en(BUD_ID_LFET, 0);
    set_boost_en(BUD_ID_LFET, 1);
    set_boost_en(BUD_ID_RIGHT, 0);
    set_boost_en(BUD_ID_RIGHT, 1);
#endif
    io_cricket_en();
    ad_battery_div_en();
    bud_en_left_right_en();


    set_ldo(0);
    set_boost(0);
    set_boost_en(BUD_ID_LFET, 0);
    set_boost_en(BUD_ID_RIGHT, 0);
    set_io_cricket(0);
    set_ad_battery_div_en(0);
    set_bud_en_left_right(0);

    //


    // TIM_Enable(TIM6, ENABLE);
}

// void _is_in_box_update(uint8_t bud_id, uint8_t is_in_box)
// {
//     p_bud->is_in_box = is_in_box;//更新状态
//     if(p_bud->_is_in_box_old != p_bud->is_in_box)
//     {
//         DEBUG_LOG("[%s %s]\n", bud_id == BUD_ID_LFET? "LFET" : "RIGHT", is_in_box? "in box" : "out box");
//         // p_bud->event(bud_id, is_in_box);
//         app_bud_event_handler(bud_id, is_in_box);
//     }
//     p_bud->_is_in_box_old = p_bud->is_in_box;
// }


void app_bud_set_in_box(uint8_t bud_id, uint8_t is_in_box)
{
    bud[bud_id].is_in_box = is_in_box;
    if(bud[bud_id]._is_in_box_old != bud[bud_id].is_in_box)
    {
        DEBUG_LOG("[%s %s]\n", bud_id == BUD_ID_LFET? "LFET" : "RIGHT", is_in_box? "in box" : "out box");
        // p_bud->event(bud_id, is_in_box);
        app_bud_event_handler(bud_id, is_in_box);
        // led_state_handle(event);
        bud[bud_id]._is_in_box_old = bud[bud_id].is_in_box;
    }
}


uint16_t bud_adc[2];
uint16_t get_bud_adc(uint8_t bud_id)
{
   return bud_adc[bud_id]; 
}

//0---不在盒，1---在盒
void app_bud_is_in_box_handle(uint8_t bud_id)
{
    // bud_t *p_bud = &bud[bud_id];

#if DEBUG_BUD_SUCC
    bud[bud_id].is_in_box = 1;
    return;
#endif

    __IO uint16_t ADCConvertedValue;
    uint8_t is_in_box = 0;

    set_boost_en(bud_id, 0);
    set_io_cricket(1);
    // delay_us(10);
    ADCConvertedValue = get_bud_det_adc_value(bud_id);
    set_io_cricket(0);

    bud_adc[bud_id] = ADCConvertedValue;
    is_in_box = ((ADCConvertedValue > AD_BUDS_DET_VALUE) ? (0) : (1));

#if DEBUG_BUD_ADC
    // if(bud[bud_id]._is_in_box_old != is_in_box)
    {
        DEBUG_LOG("[%s %s(%d)]\n", bud_id == BUD_ID_LFET? "LFET" : "RIGHT", is_in_box? "in box" : "out box",ADCConvertedValue);
    }
#endif

#if 0 //连续测试多次才生效
    if(is_in_box != bud[bud_id]._is_in_box_old)
    {
        if(bud[bud_id].adc_count++ >= 5)
        {
            bud[bud_id].adc_count = 0;
            // bud[bud_id].is_in_box = is_in_box;//更新状态
            app_bud_set_in_box(bud_id, is_in_box);
        }
    }
    else
    {
        bud[bud_id].adc_count = 0;  
    }
#else
    // bud[bud_id].is_in_box = is_in_box;//更新状态
    app_bud_set_in_box(bud_id, is_in_box);
#endif

    // if(bud[bud_id]._is_in_box_old != bud[bud_id].is_in_box)
    // {
    //     DEBUG_LOG("[%s %s(%d)]\n", bud_id == BUD_ID_LFET? "LFET" : "RIGHT", is_in_box? "in box" : "out box",ADCConvertedValue);
    //     // p_bud->event(bud_id, is_in_box);
    //     app_bud_event_handler(bud_id, is_in_box);
    //     bud[bud_id]._is_in_box_old = bud[bud_id].is_in_box;
    // }
}

//------------------------------
uint8_t buds_in_box_check_once = 0;
void app_buds_in_box_check_start(void)
{
    buds_in_box_check_once = 1;
}

uint8_t buds_in_box_check_count = 0;

//耳机处理 ,放在250ms
//断开时候立即检测，长时间检测一次(250*20=5000ms)

uint8_t buds_check_count_max = 30;
uint8_t buds_check_count[2];
void bud_check(uint8_t bud_id)
{
    uint8_t state = bud_uart_is_connect(bud_id);
    if (state == 0)
    {
#if LOW_POWER_CONTROLL //低电量-耳机在的时候，不做重启
        if(bud[bud_id].is_in_box && get_case_bat_level() == BAT_EMPTY)//低电量时候
        {
            return;
        }
#endif
#if BUD_CHECK_LED_FAST
        if (buds_check_count[bud_id]++ == 1)//首次，可能有临时的断开，间隔一次在检测
#else
        if (buds_check_count[bud_id]++ == 2)//首次，可能有临时的断开，间隔一次在检测
#endif
        {
            app_buds_in_box_check_start();
        }
        if(bud[bud_id].is_in_box)
            buds_check_count_max = 30;//在盒，7秒检测 --（后面定时，复位耳机），有可能耳机没电状态
        else
            buds_check_count_max = 100;//不在盒，21秒检测 

        if (buds_check_count[bud_id] == buds_check_count_max)
        {
            buds_check_count[bud_id] = 0; 
        }
    }
    else
    {
        buds_check_count[bud_id] = 0;
    }
}


//------------------------------------------
#if BUD_CHECK_BY_ADC

typedef enum{
    BUD_CONNECT_NONE,
    BUD_CONNECT_OK,
    BUD_CONNECT_FAIL,
    // BUD_CONNECT_TIMEOUT,
    BUD_OUT_CHECK,
    BUD_OUT_CHECK_WAIT,
    BUD_OUT_CHECK_DONE,
}BOOST_EN_LR_MODE_T;
BOOST_EN_LR_MODE_T boost_en_LR_mode[2];
uint8_t boost_en_LR_conn_check_timer[2];
// uint8_t boost_en_LR_check_timer[2];
#define BOOST_EN_LR_CHECK_TIMER_MAX 5

void _boost_en_LR_out_box_update(uint8_t bud_id)
{
    // switch (boost_en_LR_mode[bud_id])
    // {
    // case BUD_CONNECT_NONE:
    // case BUD_CONNECT_OK:
    //     if (bud_uart_is_connect(bud_id) == 0)
    //     {
    //         if (boost_en_LR_conn_check_timer[bud_id]++ >= 1)
    //         {
    //             boost_en_LR_conn_check_timer[bud_id] = 0;
    //             boost_en_LR_mode[bud_id] = BUD_CONNECT_FAIL;
    //         }
    //     }
    //     break;
        
    // case BUD_OUT_CHECK_WAIT:
    //         if (boost_en_LR_conn_check_timer[bud_id]++ >= 4)
    //         {
    //             boost_en_LR_conn_check_timer[bud_id] = 0;
    //             boost_en_LR_mode[bud_id] = BUD_OUT_CHECK;
    //         }   
    //     break;

    // case BUD_OUT_CHECK:
    //     break;
    // }
}

void boost_en_LR_manager(uint8_t bud_id)
{
    if (bud_uart_is_connect(bud_id))
    {
        boost_en_LR_conn_check_timer[bud_id] = 0;
        boost_en_LR_mode[bud_id] = BUD_CONNECT_OK;
        app_bud_set_in_box(bud_id, 1);
    }

    switch (boost_en_LR_mode[bud_id])
    {
    case BUD_CONNECT_NONE:
    case BUD_CONNECT_OK:
        if (bud_uart_is_connect(bud_id) == 0)
        {
            set_boost_en(bud_id, 0);
            boost_en_LR_mode[bud_id] = BUD_OUT_CHECK;
        }
        break;

    case BUD_OUT_CHECK:
        app_bud_is_in_box_handle(bud_id);
        if (app_bud_is_inbox(bud_id))
        {
            boost_en_LR_mode[bud_id] = BUD_CONNECT_NONE;
        }
        // boost_en_LR_mode[bud_id] = BUD_OUT_CHECK_DONE;
        break;
    }

    // switch (boost_en_LR_mode[bud_id])
    // {
    // case BUD_CONNECT_FAIL:
    //     DEBUG_LOG("[boost-en-LR off: %s]\n", bud_id == BUD_ID_LFET? "LFET" : "RIGHT");
    //     set_boost_en(bud_id, 0);
    //     boost_en_LR_mode[bud_id] = BUD_OUT_CHECK_WAIT;
    //     break;
    // case BUD_OUT_CHECK:
    //     DEBUG_LOG("[boost-en-LR check: %s]\n", bud_id == BUD_ID_LFET? "LFET" : "RIGHT");
    //     app_bud_is_in_box_handle(bud_id);
    //     // boost_en_LR_mode[bud_id] = BUD_OUT_CHECK_DONE;
    //     break;
    // }
}

void boost_en_LR_out_box_update()
{
    // _boost_en_LR_out_box_update(BUD_ID_LFET);
    // _boost_en_LR_out_box_update(BUD_ID_RIGHT);
}

#if BUD_CHECK_BY_ADC
void boost_en_LR_handle()
{
    boost_en_LR_manager(BUD_ID_LFET);
    boost_en_LR_manager(BUD_ID_RIGHT);
}
#endif

#endif
//------------------------------------------

#if P2_3V_CHECK_INBOX 
void app_bud_update_disconnect_timeout(u8 bud_id)
{
    if (bud_uart_is_connect(bud_id) == 0)
    {
        event.diaconnect_50ms_count[bud_id]++;
    }
    else
    {
        event.diaconnect_50ms_count[bud_id] = 0;
    }
}

void app_bud_3v_is_in_box_handle(u8 bud_id)
{ 
        __IO uint16_t ADCConvertedValue;
    uint8_t is_in_box = 0;

    set_boost_en(bud_id, 0);
    // set_io_cricket(1);
    // delay_us(10);
    ADCConvertedValue = get_bud_det_adc_value(bud_id);
    // set_io_cricket(0);

    bud_adc[bud_id] = ADCConvertedValue;
    is_in_box = ((ADCConvertedValue > AD_BUDS_DET_VALUE) ? (0) : (1));

#if DEBUG_BUD_ADC
   DEBUG_LOG("[%s %s(%d)]\n", bud_id == BUD_ID_LFET? "LFET" : "RIGHT", is_in_box? "in box" : "out box",ADCConvertedValue);
#endif

    app_bud_set_in_box(bud_id, is_in_box);
}

void bud_3v_boost(uint8_t bud_id, uint8_t on_off);
void app_bud_3v_in_box_handle(u8 bud_id)
{       
    // 断线过久，判断为出盒（不能立即3V检测，会影响正常的断线）
    // 关闭5V--开启3V--维持10ms
    // 关闭3V，等待数ms，检测adc
    // 判断是否在盒

    if (bud_uart_is_connect(bud_id) == 0 && event.diaconnect_50ms_count[bud_id] > 20)//这个时间要考虑 FAST_BUD_OUT_LED
    {
        set_boost_en(bud_id, 0);
        bud_3v_boost(bud_id, 1);
        delay_ms(5);
        bud_3v_boost(bud_id, 0);
        delay_ms(5);

        adc_init(); // 800ua
        // app_bud_is_in_box_handle(bud_id);
        app_bud_3v_is_in_box_handle(bud_id);
        Reference_Voltage_Switch(ADC_REFENCE_Volt_VREF); // 降低功耗
        adc_deinit();                                    //
    }
    
}
#endif

void app_buds_in_box_handle(void)
{
#if DEBUG_BUD_SUCC
    bud[BUD_ID_LFET].is_in_box = 1;
    bud[BUD_ID_RIGHT].is_in_box = 1;
    return;
#endif

    bud_check(BUD_ID_LFET);
    bud_check(BUD_ID_RIGHT);
    
    if(buds_in_box_check_once == 0)
        return;

#if OCP_6280
    io_store_before_send();
    if (bud_uart_is_connect(BUD_ID_LFET) == 0)
        set_boost_en(BUD_ID_LFET, 0);
    if (bud_uart_is_connect(BUD_ID_RIGHT) == 0)
        set_boost_en(BUD_ID_RIGHT, 0);

    if (is_boost_en_x_on(BUD_ID_LFET) == 0 || is_boost_en_x_on(BUD_ID_RIGHT) == 0)
    {
#if FAST_BUD_OUT_LED
        delay_ms(10); //
#else
        if(is_cmd_state())
        {
            //延时对导致cp通讯断开，影响效果
            for (uint8_t i = 0; i < 4; i++)
            {
                factory_mode_handle();
                delay_ms(50); //
            }
        }
        else
        {
            delay_ms(200); //
        }
#endif
    }

    if (bud_uart_is_connect(BUD_ID_LFET) == 0)
        app_bud_is_in_box_handle(BUD_ID_LFET);
    if (bud_uart_is_connect(BUD_ID_RIGHT) == 0)
        app_bud_is_in_box_handle(BUD_ID_RIGHT);
    io_restore_after_send(); 
#else
    io_store_before_send();
    set_boost(0);
    set_boost_en(BUD_ID_LFET, 1);
    set_boost_en(BUD_ID_RIGHT, 1);
    // delay_ms(80);
    delay_ms(400); //
    app_bud_is_in_box_handle(BUD_ID_LFET);
    app_bud_is_in_box_handle(BUD_ID_RIGHT);
    io_restore_after_send(); 
#endif
    // io_restore_after_send(); 
    // set_boost(1);
    // set_boost_en(BUD_ID_LFET, 1);
    // set_boost_en(BUD_ID_RIGHT, 1);
    // delay_ms(100);//
    buds_in_box_check_once = 0;
}
//------------------------------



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




//充电处理
void app_bud_charge_handle(uint8_t bud_id,app_event_t _event)
{
    if (_event.timer_1s)
    {
        // 耳机在
        if (app_bud_is_inbox(bud_id))
        {
            if (bud_uart_is_connect(bud_id))
            {
                bud[bud_id].is_charge_when_no_power = 0;
                bud[bud_id].en_charge = 1; // 耳机在

                // //满电关闭 -- 取消
                // if (bud[bud_id].bat_is_full)
                // {
                //     bud[bud_id].en_charge = 0;
                //     // set_boost_en(bud_id, 0);
                // }
                // else
                // {
                //     bud[bud_id].en_charge = 1;
                //     // set_boost(1);
                //     // set_boost_en(bud_id, 1);
                // }
            }
            else
            // // 串口出错 -- 可能是没电
            // {
            //     //是否在预充
            //     if (bud[bud_id].is_charge_when_no_power == 0)
            //     {
            //         // 开启60s充电
            //         bud[bud_id].is_charge_when_no_power = 1;
            //         bud[bud_id].charge_when_no_power_timer = 60*5;
            //     }
            //     else
            //     {
            //         if (bud[bud_id].charge_when_no_power_timer > 0)
            //         {
            //             bud[bud_id].charge_when_no_power_timer--;
            //             bud[bud_id].en_charge = 1;
            //             // set_boost(1);
            //             // set_boost_en(bud_id, 1);
            //             DEBUG_LOG("[%s bud charge timer %d]\n", bud_id == BUD_ID_LFET ? "LFET" : "RIGHT",bud[bud_id].charge_when_no_power_timer);
            //         }
            //     }
            // }
            {
            }

        }
        else
        // 耳机不在，定时发送一包
        {
            // bud[bud_id].en_charge = 0;
            // if (bud[bud_id].send_when_no_bud_timer++ > 10)
            // {
            //     bud[bud_id].send_when_no_bud_timer = 0;
            //     DEBUG_LOG("[%s bud send once]\n", bud_id == BUD_ID_LFET ? "LFET" : "RIGHT");
            //     bud_uart_test_once(bud_id);
            // }
        }

        // //出错保护，等待它恢复
        // if(get_fault(bud_id))
        // {
        //     bud[bud_id].en_charge = 0;
        //     // set_boost_en(bud_id, 0);
        // }
    }
}



void app_bud_mac_handle()
{
    if(is_in_dfu() == 0)
    {
        buds_match_t match = get_bud_mac_match();
        if (match == BUDS_MAC_DISMATCH)
        {
            DEBUG_LOG("[led dismatch:%d]\n", match);
            event.bum_mac_dismatch = 1;
            led_state_handle(event);
            event.bum_mac_dismatch = 0;
        }
    }
}




#if USE_3V_BOOST 
void bud_3v_boost(uint8_t bud_id, uint8_t on_off)
{
// #if _TEST_3
//     set_io_cricket_dir(0);
// #else
    io_cricket_dis();
// #endif
    // set_boost_en(bud_id, 0);

    set_bud_comm_power(bud_id, on_off);
    // set_bud_en_left_right(bud_id==0);
}

uint8_t is_3v_on(uint8_t bud_id)
{
    if(bud_id == BUD_ID_LFET)
    {
        return GPIO_ReadInputDataBit(AD_LEFT_DET_DIV_PORT,AD_LEFT_DET_DIV_PIN);
    }
    else
    {
        return GPIO_ReadInputDataBit(AD_RIGHT_DET_DIV_PORT,AD_RIGHT_DET_DIV_PIN);
    }
}
#endif


#if USE_3V_BOOST || USE_3V_BOOST_SAVE
uint8_t state_3v[2] ;
void bud_3v_state_save()
{
    uint8_t state = is_3v_on(BUD_ID_LFET);
    state_3v[BUD_ID_LFET] = state;
    state = is_3v_on(BUD_ID_RIGHT);
    state_3v[BUD_ID_RIGHT] = state;
}

void  bud_3v_state_restore()
{
    if(state_3v[BUD_ID_LFET])
    {
        bud_3v_boost(BUD_ID_LFET,1);
    }
    if(state_3v[BUD_ID_RIGHT])
    {
        bud_3v_boost(BUD_ID_RIGHT,1);
    }
}
#endif

// void app_bud_close_LR_boost()
// {
//     set_boost(0);
//     set_boost_en(BUD_ID_LFET, 0);
//     set_boost_en(BUD_ID_RIGHT, 0);
// }

void app_buds_charge_handle(app_event_t _event)
{
#if BUD_CHECK_BY_ADC
    bud[BUD_ID_LFET].en_charge = app_bud_is_inbox(BUD_ID_LFET);
    bud[BUD_ID_RIGHT].en_charge = app_bud_is_inbox(BUD_ID_RIGHT);
#else
    app_bud_charge_handle(BUD_ID_LFET, _event);
    app_bud_charge_handle(BUD_ID_RIGHT, _event);

    //不在盒，关闭boost
    if (app_bud_is_inbox(BUD_ID_LFET) == 0 && app_bud_is_inbox(BUD_ID_RIGHT) == 0)
    {
        // app_bud_close_LR_boost();
        bud[BUD_ID_LFET].en_charge = 0;
        bud[BUD_ID_RIGHT].en_charge = 0;


#if USE_3V_BOOST
        bud_3v_boost(BUD_ID_LFET, 0);
        bud_3v_boost(BUD_ID_RIGHT, 0);
#endif
    }
#endif

    // //在盒，正常通讯，充满，关闭boost
    // if (app_bud_is_inbox(BUD_ID_LFET) && app_bud_is_inbox(BUD_ID_RIGHT) &&
    //     bud_uart_is_connect(BUD_ID_LFET) && bud_uart_is_connect(BUD_ID_RIGHT) &&
    //     bud[BUD_ID_LFET].bat_is_full == 1 && bud[BUD_ID_RIGHT].bat_is_full == 1)
    // {
    //     // app_bud_close_LR_boost();
    //     bud[BUD_ID_LFET].en_charge = 0;
    //     bud[BUD_ID_RIGHT].en_charge = 0;
    // }

    //有尾插，不用考虑电量
    //涓流时候，耳机没电，可能要不够电

#if IGNORE_EMPTY_WHEN_CHG_IN 
    if(is_chg_in())
    {
        
    }
    else
#endif
    {
        //仓电量过低，关闭boost
        bat_level_t level = get_case_bat_level();
        if (level == BAT_EMPTY)
        {
#if USE_3V_BOOST
            if(app_bud_is_inbox(BUD_ID_LFET) || app_bud_is_inbox(BUD_ID_RIGHT))
            {
                bud_3v_boost(BUD_ID_LFET, 1);
                bud_3v_boost(BUD_ID_RIGHT, 1);
            }
#endif
            // app_bud_close_LR_boost();
            bud[BUD_ID_LFET].en_charge = 0;
            bud[BUD_ID_RIGHT].en_charge = 0;

        }
    }
    if(bud[BUD_ID_LFET].en_charge == 1 || bud[BUD_ID_RIGHT].en_charge == 1)
    {
        set_boost(1);
#if BUD_CHECK_BY_ADC
        //需要关闭，延时检测adc
#else
        // 一个开，一起开
        set_boost_en(BUD_ID_LFET, 1);
        set_boost_en(BUD_ID_RIGHT, 1);
#endif

#if USE_3V_BOOST
        bud_3v_boost(BUD_ID_LFET, 0);
        bud_3v_boost(BUD_ID_RIGHT, 0);
#endif

#if BUD_CHG_CUTDOWN
        if (is_bud_power_cut())
        {
            bud_3v_boost(BUD_ID_LFET, 1);
            bud_3v_boost(BUD_ID_RIGHT, 1);
            set_boost_en(BUD_ID_LFET, 0);
            set_boost_en(BUD_ID_RIGHT, 0);
        }
#endif
    }
    else
    {
        uint16_t c1 = get_rgb_ch_pwm(RGB_CH_R);
        uint16_t c2 = get_rgb_ch_pwm(RGB_CH_G);
        uint16_t c3 = get_rgb_ch_pwm(RGB_CH_B);
        if(c1 || c2 || c3)
        {
            set_boost(1);
            // return;
        }
        else
        {
            set_boost(0);
        }
    
        set_boost_en(BUD_ID_LFET, 0);
        set_boost_en(BUD_ID_RIGHT, 0);
    }
}

//测试-读取io
void _debug_all_boost_io(void)
{
    uint8_t boost_en = is_boost_en_on();
    uint8_t boost_en_l = is_boost_en_left_on();
    uint8_t boost_en_r = is_boost_en_right_on();
    DEBUG_LOG("\n[boost:%d {boost_l:%d boost_r:%d} {bud_l:%d bud_r:%d} {uart_l:%d uart_r:%d}]\n",    
    boost_en, boost_en_l, boost_en_r,    
    app_bud_is_inbox(BUD_ID_LFET),app_bud_is_inbox(BUD_ID_RIGHT), 
    bud_uart_is_connect(BUD_ID_LFET) , bud_uart_is_connect(BUD_ID_RIGHT));
}









