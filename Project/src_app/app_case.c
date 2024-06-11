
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

//仓的结构体
typedef struct
{
    case_state_t state;
    uint32_t _timer;//250ms 那里
}case_t;
case_t case_obj;


static lid_event_t _lid_event;
void app_case_handle();
void app_case_set_event(lid_event_t _event)
{
    _lid_event = _event;
    app_case_handle();
}


//250ms 定时刷新
void app_case_update_timer()
{
    case_obj._timer++;
    app_case_handle();
}


#define _BASE_TIME_1s 4
void app_case_handle()
{
    if (_lid_event == LID_EVENT_OPEN)
    {
        app_uart_update();
        app_uart_lid_open(BUD_ID_LFET);
        // app_uart_lid_open(BUD_ID_RIGHT);
    }
    else if (_lid_event == LID_EVENT_CLOSE)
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
        if (_lid_event == LID_EVENT_CLOSE)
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
        if (case_obj._timer >= (1 * _BASE_TIME_1s)) //
        {
            static uint8_t _cnt = 0;
            static uint8_t _cnt_1 = 0;
            {
                _cnt = 0;
                if(_cnt_1++ >= 4)
                {
                    _cnt_1 = 0;
                    app_uart_update();
                }
                app_uart_ping();
            }
            // case_obj._timer = 0;
            //休眠
        }
        break;
    case CASE_STATE_CLOSE:
        if (_lid_event == CASE_STATE_OPEN)
        {
            case_obj.state = CASE_STATE_OPEN;
            case_obj._timer = 0;
        }

        // {
        //     static uint8_t _cnt = 0;
        //     static uint8_t _cnt_1 = 0;
        //     if(_cnt++ >= 4)
        //     {
        //         _cnt = 0;
        //         app_uart_ping();
        //         if(_cnt_1++ >= 4)
        //         {
        //             _cnt_1 = 0;
        //         // app_uart_update();
        //         }
        //     }
        // }
        if (case_obj._timer == (4 * _BASE_TIME_1s)) //
        {
            app_uart_update_bt();
            // app_uart_update();
        }
        else
        {
            app_uart_ping();
        }
    //     if (case_obj._timer == (6 * _BASE_TIME_1s)) //
    //     {
    //         // app_uart_ping();
    //         // app_uart_update();
    // // set_boost(0);
    //         case_obj._timer = 5*_BASE_TIME_1s;//1秒刷新一次

    //     }

        break;
    default:
        break;
    }
    _lid_event = LID_EVENT_NONE;
}

//---------------------------------------

