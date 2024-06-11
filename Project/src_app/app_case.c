
#include "app_includes.h"
// #include "app_case.h"


//---------------------------------------
//仓的状态
//开启
//关闭
typedef enum
{
    CASE_STATE_NONE,
    CASE_STATE_OPEN,
    CASE_STATE_CLOSE,
} case_state_t;


typedef enum{
    NO_SUPPLY,
    POWER_SUPPLY,
}power_state_t;

//仓的结构体
typedef struct
{
    power_state_t power;
    case_state_t state;
    uint32_t _timer;//250ms 那里
}case_t;
case_t case_obj;


static lid_event_t _lid_event;
void app_case_handle();
// void app_case_set_event(lid_event_t _event)
// {
//     _lid_event = _event;
//     app_case_handle();
// }


//250ms 定时刷新
// void app_case_update_timer()
// {
//     case_obj._timer++;
//     app_case_handle();
// }


void get_power_state(void)
{
    static power_state_t _power_old = NO_SUPPLY;
    if(gpio_read(CHG_PG_L_PORT,CHG_PG_L_PIN))
    {
        case_obj.power = POWER_SUPPLY;
    }
    else
    {
        case_obj.power = NO_SUPPLY;
    }

    if(case_obj.power != _power_old)
    {
        _power_old = case_obj.power;
        if(case_obj.power == POWER_SUPPLY)
        {
            DEBUG_LOG("POWER_SUPPLY\n");
        }
        else
            DEBUG_LOG("NO_SUPPLY\n");

        
    }
} 
//--------------------------------------------
#define _BASE_TIME_1s 4
void app_case_handle(app_comm_event_t _event)
{
    if(_event.rtc_timer_event)
    {
        case_obj._timer++;
    }
    //发送串口指令
    if (_event.lid == LID_EVENT_OPEN)
    {
        app_uart_update();
        app_uart_lid_open(BUD_ID_LFET);
        // app_uart_lid_open(BUD_ID_RIGHT);
    }
    else if (_event.lid == LID_EVENT_CLOSE)
    {
        app_uart_update();
        app_uart_lid_close(BUD_ID_LFET);
        // app_uart_lid_close(BUD_ID_RIGHT);
    }

    switch (case_obj.state)
    {
    case CASE_STATE_NONE: // 上电
        case_obj._timer = 0;
        if (is_lid_open())
        {
            case_obj.state = CASE_STATE_OPEN;
        }
        else
        {
            case_obj.state = CASE_STATE_CLOSE;
        }
        break;

    case CASE_STATE_OPEN:
        if (_event.lid == LID_EVENT_CLOSE)
        {
            case_obj.state = CASE_STATE_CLOSE;
            case_obj._timer = 0;
        }
        
        if (case_obj._timer == 2) //
        {
            //case_obj._timer = 0;
            // app_uart_update();
            //休眠
        }
        // if (case_obj._timer >= (5 * _BASE_TIME_1s)) //
        // {
        //     static uint8_t _cnt = 0;
        //     if(_cnt++ >= 4)
        //     {
        //         _cnt = 0;
        //         app_uart_ping();
            
        //     }
        // }

         if (case_obj._timer >= (1 * _BASE_TIME_1s)) //
        {
            static uint8_t _cnt_1 = 0;
            if(_cnt_1++ >= 4)
            {
                _cnt_1 = 0;
                //更新数据（电池）
                app_uart_update();
            }
            app_uart_ping();
        }
        break;

    case CASE_STATE_CLOSE:
        if (_event.lid == CASE_STATE_OPEN)
        {
            case_obj.state = CASE_STATE_OPEN;
            case_obj._timer = 0;
        }

        if (case_obj._timer == (4 * _BASE_TIME_1s)) //
        {
            //更新蓝牙状态
            app_uart_update_bt();
        }
        else
        {
            app_uart_ping();
        }


        break;
    default:
        break;
    }
    _lid_event = LID_EVENT_NONE;
}

//---------------------------------------

