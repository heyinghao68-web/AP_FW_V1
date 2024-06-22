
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
}power_supply_t;


//仓的结构体
typedef struct
{
    power_mode_t power_mode;
    bat_level_t bat;
    power_supply_t power_supply;//尾插供电状态
    case_state_t state;
    uint32_t _timer;//250ms 那里
}case_t;
case_t case_obj;

void set_power_mode(power_mode_t _power_mode)
{
    case_obj.power_mode = _power_mode;
}

power_mode_t get_power_mode()
{
    return case_obj.power_mode;
}

void set_case_bat_level(uint8_t _percent)
{
    case_obj.bat = convert_case_bat_level(_percent);
}

bat_level_t get_case_bat_level()
{
    return case_obj.bat;
}

uint8_t is_case_open()
{
    return case_obj.state == CASE_STATE_OPEN;
}


//模式：睡眠/睡眠唤醒（发送ping，和查询耳机电量，电量不足，）/
//首次
// void app_case_sleep_handle()
// {

// }


//如果通讯失败，发送一次resest
void app_case_bud_check()
{
    if(bud_uart_LR_disconnect())
    {
        app_uart_buds_reset();
    }
}


void _debug_charge(uint8_t _charge)
{
    const char *_s[] = {
        "full no charge",
        "charging",
        "no charge",
    };

    static uint8_t _charge_old = -1;
    static uint8_t _count;
    if (_charge != _charge_old || _count++ >= 10)//变化/间隔显示
    {
        _count = 0;
        _charge_old = _charge;
        DEBUG_LOG("\n[%s]\n", _s[_charge]);
    }
}


//充电逻辑 定时更新
void app_case_charge_handle()
{
    static uint8_t _charge = 0;
    
    // case_obj.bat = BAT_FULL;//test
    if (case_obj.power_supply == POWER_SUPPLY)
    {
        if (case_obj.bat == BAT_FULL)
        {
            set_chg_disable(0);
            // DEBUG_LOG("\n[full no charge]\n");
            _charge = 0;
        }
        else
        {
            // DEBUG_LOG("\n[charging]\n");
            set_chg_disable(1);
            _charge = 1;
        }
    }
    else
    {
        // DEBUG_LOG("\n[no charge]\n");
        set_chg_disable(0);
        _charge = 2;
    }
    _debug_charge(_charge);
}

//更新尾插状态
void update_usb_power_state(uint8_t _is_chg_in)
{
    if(_is_chg_in)
    {
        case_obj.power_supply = POWER_SUPPLY;
    }
    else
    {
        case_obj.power_supply = NO_SUPPLY;
    }
} 
//--------------------------------------------
void app_case_handle(app_event_t _event)
{
    static uint8_t _timer_1s = 0;
    static uint8_t _timer_250ms = 0;

    static uint8_t _send_count = 0;
    static uint8_t wake_up_count = 0;

    if(_event.main_timer)//250ms
    {
        _timer_250ms ++;
        if(_timer_250ms >= 4)
        {
            _timer_250ms = 0;
            _timer_1s ++;
        }
    }

    // 开关盖事件
    if (_event.lid == LID_EVENT_OPEN)
    {
        _send_count = 0;
        _timer_1s = 0;
        _timer_250ms = 0;
        case_obj.state = CASE_STATE_OPEN;
        //  app_uart_send_cmd_LR_1(cmd_5D);
        app_uart_update();
        app_uart_lid_open();
        app_case_bud_check();

    }
    else if (_event.lid == LID_EVENT_CLOSE)
    {
        _send_count = 0;
        _timer_1s = 0;
        _timer_250ms = 0;
        app_uart_update();
        app_uart_lid_close();
        case_obj.state = CASE_STATE_CLOSE;
        wake_up_count = 0;
        app_case_bud_check();
    }

    switch (case_obj.state)
    {
    case CASE_STATE_NONE: // 上电
        _timer_1s = 0;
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
        if(_event.timer_1s)
        {
           
        }
        if(_event.main_timer)//250ms
        // if(_event.timer_500ms)//250ms
        {
            app_uart_ping();

            {//间隔发送
                static uint8_t _cnt_1 = 0;
                if (_cnt_1++ >= 12)
                {
                    _cnt_1 = 0;
                    // 更新数据（电池）
                    app_uart_update();
                }
            }

            if (_send_count++ < 4)
            {
                app_uart_lid_open();
            }
            else
            {
                _send_count = 20;
            }
        }
        break;

    case CASE_STATE_CLOSE:
        //定时唤醒 - 发送一包后，继续休眠
        {//
            power_mode_t mode = get_power_mode();
            // if (mode == POWER_MODE_TIMER_WAKEUP || mode == POWER_MODE_LONG_TIMER_WAKEUP)
            if (mode == POWER_MODE_TIMER_WAKEUP )
            {
                if(_event.rtc_timer_event)//250ms
                {
                    //发送ping数次，发送update
                    // if (mode == POWER_MODE_LONG_SLEEP)
                    // {
                    //     app_uart_wakeup();//发送特定指令
                    // }
                    app_uart_ping();
                    if(wake_up_count++>10)
                    {
                        wake_up_count = 0;
                        app_uart_update();

                        if (mode == POWER_MODE_TIMER_WAKEUP)
                            set_power_mode(POWER_MODE_SLEEP);
                        // else if (mode == POWER_MODE_LONG_TIMER_WAKEUP)
                        //     set_power_mode(POWER_MODE_LONG_SLEEP);
                    }
                }
                break;
            }
            wake_up_count = 0;
        }

        // if(_timer_1s == 10)
        // {
        //     app_uart_update();
        // }
        if(_timer_1s >= 10)
        {
            break;
        }

        // if(_timer_1s < 4)
        {
            app_uart_ping();       
        }
        if(_timer_1s == 0)
        {
            if (_timer_250ms <= 1)
            {
                app_uart_lid_close();
            } 
        }
        if (_timer_1s == 3)
        {
            if (_timer_250ms < 2)
                app_uart_update();
        }
        if (_timer_1s == 4)
        {
            if (_timer_250ms == 0)
            {
                // 更新蓝牙状态 --关闭蓝牙
                app_uart_update_bt();
            }
            else
            {
                app_uart_update();
            }
        }
        if(_timer_1s > 4)
        {
            break;
        }
     
        // if (_timer_1s == 8)
        // {
        //     // set_power_mode(POWER_MODE_SLEEP);
        //     app_uart_send_cmd_LR_1(cmd_54_bat);
        //     break;
        // }
        // if(_event.main_timer)//250ms
        // {
        //     app_uart_ping();
        //     // if (_timer_250ms <= 1)
        //     // {
        //     //     app_uart_lid_close();
        //     // }

        //     // if (_send_count++ < 4)
        //     // {
        //     //     app_uart_lid_close();
        //     // }
        //     // else
        //     // {
        //     //     _send_count = 20;
        //     // }
        // }
        // if(_event.timer_1s)
        // {
        //     if(_timer_1s == 4)
        //     {
        //         // 更新蓝牙状态 --关闭蓝牙
        //         app_uart_update_bt();
                
        //     }
        //     if(_timer_1s == 3)
        //     {
        //         app_uart_update();
        //     }
        //     if(_timer_1s == 8)
        //     {
        //         // set_power_mode(POWER_MODE_SLEEP);
        //         app_uart_send_cmd_LR_1(cmd_54_bat);
        //         break;
        //     }
        // }
        break;

    default:
        break;
    }



}
//---------------------------------------

