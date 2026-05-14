
#include "app_includes.h"

// #include "app_case.h"




//仓的结构体
typedef struct
{
    uint16_t boost_vol;       // boost状态
    charger_t charger;           // 充电器
    power_mode_t power_mode;     // 正常-休眠-定时唤醒
    bat_level_t level;             // 电池
    uint8_t soc;             // 电池百分比
    uint16_t vol;             // 
    uint16_t vol_org;             // 
    power_supply_t power_supply; // 尾插状态
    case_state_t state;
}case_t;
case_t case_obj;



const char* _debug_get_bat_level(uint8_t _value)
{
    const char *_s[] = {
    "BAT_NONE",
    "BAT_EMPTY",
    "BAT_LOW",
    "BAT_NORMAL",
    "BAT_FULL",
    };
    return _s[_value];
    // DEBUG_LOG("\n[%s]\n", _s[_value]);
}


//------------------------------------
charger_t get_charger_state(void)
{
    return case_obj.charger;
}

//------------------------------------
void set_power_mode(power_mode_t _power_mode)
{
    case_obj.power_mode = _power_mode;
}

power_mode_t get_power_mode(void)
{
    return case_obj.power_mode;
}
//------------------------------------


void set_boost_vol(uint16_t vol)
{
    case_obj.boost_vol = vol;
}


uint16_t get_boost_vol(uint16_t vol)
{
    return case_obj.boost_vol;
}

// uint8_t is_boost_level_ok(void)
// {
//     return case_obj.boost_level == BOOST_LEVEL_OK;
// }

void set_case_bat_soc(uint8_t soc)
{
    case_obj.soc = soc;
#if DEBUG_BAT_SOC
    case_obj.soc = DEBUG_BAT_SOC;
#endif
    case_obj.level = convert_case_bat_level(soc);

}

void set_case_vol(uint16_t vol)
{
    case_obj.vol = vol;
}

uint16_t get_case_vol(void)
{
    return case_obj.vol ;
}


void set_case_org_vol(uint16_t vol)
{
    case_obj.vol_org = vol;
}


uint8_t is_case_org_vol_low()
{
    if(case_obj.soc == 0 &&  case_obj.vol_org < 3400)
    {
        return 1;
    }
    return 0;
}

#if WIRELESS_CHG_0POWER //无线充0电启动
uint8_t is_case_org_vol_low_when_wireless_chg()
{
#if _TEST_10
    if (case_obj.soc < 5 && case_obj.vol_org < 4000)
#else
    if (case_obj.vol_org < 4000)
#endif
    {
        return 1;
    }
    return 0;
}
#endif

uint16_t get_case_org_vol(void)//可能为0
{
    return case_obj.vol_org ;
}


uint8_t is_vol_low_in_charge(void)
{
    if(is_case_charging())
    {
        // static uint16_t vol_old = 0;
        // uint16_t vol = get_case_org_vol();
        // if (vol_old != vol)
        // {
        //     vol_old = vol;
        //     DEBUG_LOG("[bat -org vol charging :%d]\n", vol);
        // }
        // if(vol < 3100 && vol > 0)
        // // if(get_case_vol() < 3100 )//充电时候的电压值
        if(is_case_org_vol_low())
        {
            return 1;
        }
    }
    return 0;
}

bat_level_t get_case_bat_level(void)
{
#if DEBUG_LOW_BAT
    case_obj.level = BAT_EMPTY;
#endif
#if DEBUG_FULL_BAT
    case_obj.level = BAT_FULL;
#endif
    return case_obj.level;
}


uint8_t get_case_bat_soc(void)
{
#if SUPPORT_SH366
    if (is_sh366_valid())
    {
        case_obj.soc = get_sh366_soc();
    }
#endif
    return case_obj.soc;
}

//------------------------------------
uint8_t is_case_open(void)
{
    return case_obj.state == CASE_STATE_OPEN;
}
//------------------------------------


// 如果通讯失败，发送一次resest
void app_case_bud_err_check(void)
{
#if SUPPORT_P2_USE_P1==0 && SUPPORT_P2_TEST
    //P2耳机，休眠唤醒后不稳定，需要reset
#else
    if (is_cmd_state()) // cp模式下不做处理
        return;
#endif

    if(get_case_bat_level() == BAT_EMPTY)
        return;
    uint8_t is_reset = 0;
    if (bud_uart_is_connect(BUD_ID_LFET) == 0 && app_bud_is_inbox(BUD_ID_LFET))
    {
        is_reset = 1;
        set_boost_en(BUD_ID_LFET, 0);
        DEBUG_LOG("==========================\n");
        DEBUG_LOG(" boost reset left\n");
        DEBUG_LOG("==========================\n");
#if P2_RESET_200MS_WAY_2
#else//P2_RESET_200MS_WAY_2
#if SUPPORT_P2_TEST
        if (is_cmd_state())
        {
            for (uint8_t j = 0; j < 4; j++)
            {
                factory_mode_handle();
                delay_ms(50); //
            }
        }
        else
            delay_ms(P2_RESET_DELAY_TIME);
#else
        delay_ms(200);
#endif

#if P2_RESET_200MS
        set_boost_en(BUD_ID_LFET, 1);
#endif
#endif//P2_RESET_200MS_WAY_2
    }
    if (bud_uart_is_connect(BUD_ID_RIGHT) == 0 && app_bud_is_inbox(BUD_ID_RIGHT))
    {
        is_reset = 1;
        set_boost_en(BUD_ID_RIGHT, 0);
        DEBUG_LOG("==========================\n");
        DEBUG_LOG(" boost reset right\n");
        DEBUG_LOG("==========================\n");
#if P2_RESET_200MS_WAY_2
#else//P2_RESET_200MS_WAY_2
#if SUPPORT_P2_TEST
        if (is_cmd_state())
        {
            for (uint8_t j = 0; j < 4; j++)
            {
                factory_mode_handle();
                delay_ms(50); //
            }
        }
        else
            delay_ms(P2_RESET_DELAY_TIME);
#else
        delay_ms(200);
#endif
#if P2_RESET_200MS
        set_boost_en(BUD_ID_RIGHT, 1);
#endif  
#endif//P2_RESET_200MS_WAY_2
    }

    // if (is_reset)
    // {
    // //     if(bud_uart_is_connect(BUD_ID_RIGHT)==0 && bud_uart_is_connect(BUD_ID_LFET)==0 )
    // //     {
    // //         set_boost(0);
    //         app_uart_buds_reset();
    // //         DEBUG_LOG("==========================\n");
    // //         DEBUG_LOG(" boost reset \n");
    // //         DEBUG_LOG("==========================\n");
    // //     }
    // //     MCO_set(0);//MCO
    // //     set_ldo(0);
    // //     COMP_DeInit();
    // //     delay_ms(500);


    // // //     set_boost(0);
    // // //     set_boost_en(BUD_ID_LFET, 1);
    // // //     set_boost_en(BUD_ID_RIGHT, 1);
    // // //     delay_ms(400);
    // // //     set_boost_en(BUD_ID_LFET, 0);
    // // //     set_boost_en(BUD_ID_RIGHT, 0);
               
    // // //     delay_ms(200);

    // // //     // NVIC_SystemReset();
    // }
}


void app_case_bud_err_check_update(void)
{
    static  uint8_t count = 0;
    if (count++ < 10)
    {
        return;
    }
    count = 0;
    app_case_bud_err_check();
}


//------------------------------------
uint8_t is_case_discharge(void)
{
    return case_obj.charger == CHARGE_IDLE;
}

uint8_t is_case_charging(void)
{
    return case_obj.charger == CHARGE_CHARGING || case_obj.charger == CHARGE_PRE_CHARGING;
}

uint8_t is_case_charge_full(void)
{
    return case_obj.charger == CHARGE_FULL;
}

uint8_t is_case_charging_err(void)
{
    return case_obj.charger == CHARGE_ERR;
}
//------------------------------------



//------------------------------------
// 充电器 - 无线/有线
//------------------------------------

uint8_t check_charger_once = 0;
uint8_t run_count = 0;

void charger_check_once(void)
{
    check_charger_once = 1;
    run_count = 0;
}


void charger_gp0_check_power_on(void)
{
    uint8_t state = 0;
    uint8_t count = 8;
    while (count--)
    {
        // state = get_charger_gp0();
#if USE_GF_P1

#if USE_GP0
        state = get_charger_gp0();
#else
        state = get_charger_gp1();
#endif

#else
        state = get_chg_charging_l() && get_5V();
#endif
        if(state == 1)
            break;
        delay_ms(100);
    }
    if(state)
    {
        case_obj.charger = CHARGE_CHARGING;//暂定充电中，后面更新
    }
}

void charger_set_pre_charging()
{
    case_obj.charger = CHARGE_PRE_CHARGING;
}

uint8_t check_5v()
{
    return get_5V() && is_chg_adc_5v();
}


#if USE_CHARGE_ERR_CHECK
charger_t charger_old;
uint8_t charger_err_count;
uint8_t is_charger_err;
uint8_t charger_err_timer;
void check_charge_err()
{
    if (charger_err_timer++ > 100)
    {
        charger_err_timer = 0;
        charger_err_count = 0;
    }
    if (charger_old == CHARGE_PRE_CHARGING && case_obj.charger == CHARGE_IDLE)
    {
        charger_err_count++;
    }
    else if (charger_old == CHARGE_IDLE && case_obj.charger == CHARGE_PRE_CHARGING)
    {
        charger_err_count++;
    }
    if (charger_err_count > 3)
    {
        is_charger_err = 1;
        DEBUG_LOG("[charge err]\n");
    }
    charger_old = case_obj.charger;
}
uint8_t is_charger_err_state()
{
    return is_charger_err;
}
#endif

//使用TM2 ，50ms中断
//在中断中检测高电平，
void charger_gp0_intr(void)//不需要一直检测
{
    static uint8_t charge_old = -1;
    static uint8_t charge = -1;
    static uint8_t hi_count = 0;
    static uint8_t low_count = 0;
    // static uint8_t charge_exist = 0;
    uint8_t state = 0;

    if (is_case_discharge())
    {
        // if (charge_exist == 0)
        // {
#if USE_GF_P1

#if USE_GP0
        if (get_charger_gp0())
#else
        if (get_charger_gp1())
#endif

#else
        if (get_chg_charging_l() == 0 && check_5v())
#endif
        {
            case_obj.charger = CHARGE_PRE_CHARGING;
            charge = CHARGE_EVENT_PRE_CHARGING;

            // charge_exist = 1;
            // event.is_gp0_exist = 1;
            // led_state_handle(event);
            // event.is_gp0_exist = 0;
            // DEBUG_LOG("**********************\n");
            led_power_on_done(); // 低电量-拔尾插复位-休眠过快
            charger_check_once();
        }
#if FAST_PRE_CHARGE_CLOSE
        else
        {
            case_obj.charger = CHARGE_IDLE;
            charge = CHARGE_EVENT_IDLE;
        }
#endif
        // }
    }
    // else
    // {
    //     // charge_exist = 0;
    // }

    if(check_charger_once == 0)
        return;

    if(run_count++ > 50)
    {
        run_count = 0;
        check_charger_once = 0;
        return;
    }

    state = get_charger_gp0();
#if USE_GF_P1
#if USE_GP0
    if (get_charger_gp0())
#else
    if (get_charger_gp1())
#endif
        low_count = 0;

    // state = get_chg_charging_l();
    if(state == 1)
    {
        hi_count++;
        low_count = 0;
        if (hi_count > 22 )
        {
            // if(check_5v())
            // {
                case_obj.charger = CHARGE_FULL;
                charge = CHARGE_EVENT_FULL;
            // }
            hi_count = 30;
        }
    }
    else
    {
       if (hi_count <= 21 && hi_count >= 19) // 1s = 50ms * 20(2s周期)  
        {
            case_obj.charger = CHARGE_CHARGING;
            charge = CHARGE_EVENT_CHARGING;
            // case_obj.charger = CHARGE_ERR;
            // charge = CHARGE_EVENT_ERR;
            
            // event.is_gp0_exist = 1;
            // led_state_handle(event);
        }
        else if (hi_count <= 11 && hi_count >= 9) // 500ms = 50ms * 10（1s周期）
        {
            case_obj.charger = CHARGE_ERR;
            charge = CHARGE_EVENT_ERR;
        }
        hi_count = 0;

        //
        low_count++;
        if (low_count > 22)
        {
            case_obj.charger = CHARGE_IDLE;
            charge = CHARGE_EVENT_IDLE;

            // if (check_5v())
            // {
                // case_obj.charger = CHARGE_CHARGING;
                // charge = CHARGE_EVENT_CHARGING;
            // }
            
            low_count = 20;
        }
    }
#else
    state = get_chg_charging_l();
    // state = get_charger_gp0();
    if(state == 1)
    {
        hi_count++;
        low_count = 0;
        if (hi_count > 50 )
        {
            if(check_5v())
            {
                case_obj.charger = CHARGE_FULL;
                charge = CHARGE_EVENT_FULL;
            }
            hi_count = 30;
        }
    }
    else
    {
        if (hi_count <= 5 && hi_count >= 3 && get_5V()) // 1s = 50ms * 20(2s周期)  ///4hz = 50ms * 4
        {
            // case_obj.charger = CHARGE_CHARGING;
            // charge = CHARGE_EVENT_CHARGING;
            case_obj.charger = CHARGE_ERR;
            charge = CHARGE_EVENT_ERR;
            
            // event.is_gp0_exist = 1;
            // led_state_handle(event);
        }
        // else if (hi_count <= 11 && hi_count >= 9) // 500ms = 50ms * 10（1s周期）
        // {
        //     case_obj.charger = CHARGE_ERR;
        //     charge = CHARGE_EVENT_ERR;
        // }
        hi_count = 0;

        //
        low_count++;
        if (low_count > 22)
        {
            if (check_5v())
            {
                // case_obj.charger = CHARGE_IDLE;
                // charge = CHARGE_EVENT_IDLE;
                case_obj.charger = CHARGE_CHARGING;
                charge = CHARGE_EVENT_CHARGING;
            }
            
            low_count = 20;
        }
    }
    if (check_5v()==0)
    {
        case_obj.charger = CHARGE_IDLE;
        charge = CHARGE_EVENT_IDLE;
    }
#endif
    if(charge_old != charge)
    {
        event.charge = charge;
        DEBUG_LOG("[charger event:%d]\n", event.charge);
        // if(is_con_in() && charge == CHARGE_PRE_CHARGING)
        //     return;
#if DELAY_LED_ON_WHEN_CHAGER
#else

// #if TODO_TEST //和外部的重复了
//         if (charge == CHARGE_EVENT_PRE_CHARGING)
// #endif
//         {
//             DEBUG_LOG("[led --event pre-chg]\n");
//             led_state_handle(event); 
//         }

#endif
        if(charge == CHARGE_EVENT_IDLE && 
        (charge_old == CHARGE_EVENT_PRE_CHARGING || charge_old == CHARGE_EVENT_FULL || charge_old ==CHARGE_EVENT_CHARGING))
        {
            led_state_handle(event);
        }
        charge_old = charge;
    }
}

void _debug_charger_gp0(void)
{
    static charger_t _mode_old = -1;
    const char *_s[] = {
    "CHARGE_IDLE",
    "CHARGE_PRE_CHARGING",
    "CHARGE_CHARGING",
    "CHARGE_FULL",
    "CHARGE_ERR",
    };
    if(_mode_old != case_obj.charger)
    {
        DEBUG_LOG("[charger gp0:%s]\n",  _s[case_obj.charger]);
        _mode_old = case_obj.charger;
    }
}


#if 0
//测试-GP0
//在开发板上，放在50ms，中断中测试，关闭主逻辑
void test_io_out()
{
    static uint8_t timer = 0;
    static uint8_t toggle = 0;

    if (timer >= 10)//10//5
    {
        timer = 0;
        if (toggle)
        {
            set_boost(1);
        }
        else
        {
            set_boost(0);
        }
        toggle = !toggle;
    }
    timer++;

    charger_gp0_intr();
    _debug_charger_gp0();
}
#endif

//------------------------------------




// void _debug_charge(uint8_t _charge)
// {
//     const char *_s[] = {
//         "full no charge",
//         "charging",
//         "no charge",
//     };

//     static uint8_t _charge_old = -1;
//     static uint8_t _count;
//     if (_charge != _charge_old || _count++ >= 10)//变化/间隔显示
//     {
//         _count = 0;
//         _charge_old = _charge;
//         DEBUG_LOG("\n[%s]\n", _s[_charge]);
//     }
// }


// //充电逻辑 定时更新
// void app_case_charge_handle()
// {
//     static uint8_t _charge = 0;
    
//     // case_obj.bat = BAT_FULL;//test
//     if (case_obj.power_supply == POWER_SUPPLY)
//     {
//         if (case_obj.bat == BAT_FULL)
//         {
//             // set_chg_disable(0);
//             // DEBUG_LOG("\n[full no charge]\n");
//             _charge = 0;
//         }
//         else
//         {
//             // DEBUG_LOG("\n[charging]\n");
//             // set_chg_disable(1);
//             _charge = 1;
//         }
//     }
//     else
//     {
//         // DEBUG_LOG("\n[no charge]\n");
//         // set_chg_disable(0);
//         _charge = 2;
//     }
//     _debug_charge(_charge);
// }

//更新尾插状态
void set_case_power_supply(uint8_t _is_in)
{
    // static uint8_t power_supply_old = -1;
    // if(power_supply_old != case_obj.power_supply)
    // {
    //     DEBUG_LOG("[power supply:%s]\n", _is_in ? "in" : "out");
    //     power_supply_old = case_obj.power_supply;
        
    //     event.power_supply = _is_in?POWER_SUPPLY_EVENT_IN:POWER_SUPPLY_EVENT_OUT;
    // }

    if(_is_in)
    {
        case_obj.power_supply = POWER_SUPPLY;
    }
    else
    {
        case_obj.power_supply = NO_SUPPLY;
    }
} 

uint8_t is_case_power_supply()
{
#if TEST_CASE_NO_SUPPLY
    return 0;
#endif
    update_power_supply();
    return case_obj.power_supply == POWER_SUPPLY;
}

//休眠唤醒延时处理
void app_case_wakeup_delay()
{
    // 发送ping数次，发送update
    set_ldo(1);
    MCO_set(1); // MCO
    // COM_GPIO_Configuration(); //比较器
    set_boost(1);
    set_boost_en(BUD_ID_LFET, 1);
    set_boost_en(BUD_ID_RIGHT, 1);
    delay_ms(80);
    app_uart_ping();
    DEBUG_LOG("[wakeup delay]\n");
}


void app_get_connect()
{
    for (uint8_t try = 0; try < 50; try++)
    {
        for (uint8_t i = 0; i < 2; i++)
        {
            if (app_bud_is_inbox(i))
            {
                if (bud_uart_is_connect(i) == 0)
                {
                    app_uart_update();
                    delay_ms(10);
                }
            }
        }
    }
}

//休眠唤醒延时处理
void app_case_deep_wakeup_delay()
{
    // 发送ping数次，发送update
    set_ldo(1);
    MCO_set(1); // MCO
    delay_ms(20);
    // COM_GPIO_Configuration(); //比较器
    set_boost(1);
    delay_ms(20);
    set_boost_en(BUD_ID_LFET, 1);
    set_boost_en(BUD_ID_RIGHT, 1);
#if SUPPORT_P2_SLEEP_WAKEUP

    app_uart_send_one_cmd_LR(cmd_00);
    // if (app_bud_is_inbox(BUD_ID_LFET) && bud_uart_is_connect(BUD_ID_LFET) == 0)
    // {
    //     app_uart_send_one_cmd_1(BUD_ID_LFET, cmd_00);
    // }
    // if (app_bud_is_inbox(BUD_ID_RIGHT) && bud_uart_is_connect(BUD_ID_RIGHT) == 0)
    // {
    //     app_uart_send_one_cmd_1(BUD_ID_RIGHT, cmd_00);
    // }
    app_case_bud_err_check();
    // app_uart_send_one_cmd_LR(cmd_00);
    // app_case_bud_err_check();

    set_cmd_1e_step(1);
    set_cmd_6a_step(1);
    reset_p2_seq();
    app_uart_first(BUD_ID_LFET);
    app_uart_first(BUD_ID_RIGHT);
    app_case_bud_err_check();
#else
    app_uart_update();
#endif
    app_get_connect();
    DEBUG_LOG("[deep wakeup delay]\n");
}


// //充电时候，当大于3.6V时候，帮耳机充电时候，
// //开10秒关闭10秒，
// //耳机（80%）满电时候，累计20分钟（10多分钟），正常开启
// void app_case_charge_manage()
// {
//     if(is_case_charging())
//     {

//     }
// }
//--------------------------------------------
// uint8_t sleep_count_when_open = 0;
static uint8_t _send_count = 0;
static uint8_t is_bud_sleep;


uint8_t is_bud_sleep_when_close()
{
    return is_bud_sleep;
}

void app_case_clear_send_count()
{
    _send_count = 0;
}

void app_keep_radio_on(uint8_t bud)
{
    if (bud_uart_is_connect(bud))
    {
        if (bud_update_get_ver_flag(bud))
        {
            if ((bud_info[bud][BUD_FLAG_B2_POS] & BUD_FLAG_B2_BLE_AD) == 0)
            {
                app_uart_send_one_cmd_1(bud, cmd_52_wakeupble);
            }
        }
    }
}

uint8_t is_in_ble_dfu(uint8_t bud)
{
    if (app_bud_is_inbox(bud))
    // if (bud_uart_is_connect(bud))
    {
        // if (bud_update_get_ver_flag(bud))
        {
            if ((bud_info[bud][BUD_FLAG_B1_POS] & BUD_FLAG_B1_BLE_DFU)) // 升级
            {
                return 1;
            }
        }
    }
    return 0;
}

uint8_t is_in_ble_dfu_LR()
{
    return is_in_ble_dfu(BUD_ID_LFET) || is_in_ble_dfu(BUD_ID_RIGHT);
}


void app_keep_radio_off(uint8_t bud)
{
    if (bud_uart_is_connect(bud))
    {
        if (bud_update_get_ver_flag(bud))
        {
            if ((bud_info[bud][BUD_FLAG_B2_POS] & BUD_FLAG_B2_BLE_AD) )//radio开
            {
                if ((bud_info[bud][BUD_FLAG_B1_POS] & BUD_FLAG_B1_BLE_DFU) == 0) // 升级
                {
#if SUPPORT_P2_SLEEP_WAKEUP
                    app_uart_send_one_cmd_1(bud, cmd_52_wakeupble);
#else
                    app_uart_send_one_cmd_1(bud, cmd_54_bat);
                    app_uart_send_one_cmd_1(bud, cmd_56_case_lid);
                    app_uart_send_one_cmd_1(bud, cmd_52_wakeupble);
#endif     
                }
            }
        }
    }
}

// void app_keep_radio_off_LR()
// {
//     app_keep_radio_off(BUD_ID_LFET);
//     app_keep_radio_off(BUD_ID_RIGHT);
// }


void update_case_open_state()
{
    case_obj.state = CASE_STATE_OPEN;
}


void app_case_reset_count_when_key_press()
{
    if(case_obj.state == CASE_STATE_CLOSE)
    {
        _send_count = 0;
    }
}

#if BUD_CHG_CUTDOWN
uint8_t _is_bud_power_cut = 0;
uint8_t bud_power_cut_count = 0;
uint8_t is_bud_power_cut()
{
    return _is_bud_power_cut;
}

void set_bud_power_cut(uint8_t _is_cut)
{
    _is_bud_power_cut = _is_cut;
}

void update_bud_power_cut()
{
    if(_is_bud_power_cut)
    {
        if (bud_power_cut_count++ > 5)
        {
            bud_power_cut_count = 0;
            _is_bud_power_cut = 0;
        }
    }
    else
    {
        if (bud_power_cut_count++ > 5)
        {
            bud_power_cut_count = 0;
            _is_bud_power_cut = 1;
        }
    }
}
#endif

#if BUD_SLEEP_SUCESS
// uint8_t bud_sleep_send_done[2] = {0,0};
// void bud_sleep_send_done_clear(uint8_t bud_id)
// {
//     bud_sleep_send_done[bud_id] = 0;
// }

void bud_send_until_sucess(uint8_t bud_id, uint8_t cmd)
{
    uint8_t count = 10;
    DEBUG_LOG("[bud 0x%x %s]\n", cmd, bud_id == BUD_ID_LFET ? "left" : "right")
    app_uart_send_one_cmd_1(bud_id, cmd);
    while (count--)
    {
        if (app_bud_is_inbox(bud_id) && bud_uart_is_connect(bud_id) == 0)
        {
#if SNED_SUCESS_BUG_1
            //增加中断
            if(is_lid_event())//
                break;
            IWDG_ReloadKey();
            set_boost_en(bud_id, 0);
            if (is_cmd_state())
            {
                for (uint8_t j = 0; j < 10; j++)
                {
                    factory_mode_handle();
                    delay_ms(50); //
                }
            }
            else
                delay_ms(500);
            set_boost_en(bud_id, 1);
            if (is_cmd_state())
            {
                for (uint8_t j = 0; j < 4; j++)
                {
                    factory_mode_handle();
                    delay_ms(50); //
                }
            }
            else
                delay_ms(200);
            app_uart_send_one_cmd_1(bud_id, cmd);
#else
            IWDG_ReloadKey();
            set_boost_en(bud_id, 0);
            delay_ms(500);
            set_boost_en(bud_id, 1);
            delay_ms(200);
            app_uart_send_one_cmd_1(bud_id, cmd);
#endif
        }
        else
            break;
    }
    // if (app_bud_is_inbox(bud_id) && bud_uart_is_connect(bud_id))
    // {
    //     bud_sleep_send_done[bud_id] = 1;
    // }
}

// uint8_t is_bud_sleep_send_done(uint8_t bud_id)
// {
//     return bud_sleep_send_done[bud_id];
// }

// void bud_sleep_send_check_and_wakeup(uint8_t bud_id)
// {
//     if (is_bud_sleep_send_done(bud_id))
//     {
//         bud_sleep_send_done[bud_id] = 0;
//         DEBUG_LOG("[bud sleep-wakeup %s]\n",bud_id==BUD_ID_LFET?"left":"right")
//         uint8_t count = 10;
//         app_uart_send_one_cmd_1(bud_id, cmd_52_wakeupble);
//         while (count--)
//         {
//             if (app_bud_is_inbox(bud_id) && bud_uart_is_connect(bud_id) == 0)
//             {
//                 IWDG_ReloadKey();
//                 set_boost_en(bud_id, 0);
//                 delay_ms(500);
//                 set_boost_en(bud_id, 1);
//                 delay_ms(200);
//                 app_uart_send_one_cmd_1(bud_id, cmd_52_wakeupble);
//             }
//             else
//                 break;
//         }
//     }
// }

void buds_sleep_until_sucess()
{
    bud_send_until_sucess(BUD_ID_LFET, cmd_7C);
    bud_send_until_sucess(BUD_ID_RIGHT, cmd_7C);
#if SUPPORT_P2_TEST
    app_uart_send_one_cmd_LR(cmd_00);
    set_cmd_1c_step(5);
    app_uart_send_one_cmd_LR(cmd_1C);
#endif
}

void buds_wakeup_until_sucess()
{
    bud_send_until_sucess(BUD_ID_LFET, cmd_52_wakeupble);
    bud_send_until_sucess(BUD_ID_RIGHT, cmd_52_wakeupble);
}
#endif

void app_uart_update_bt_1()
{
#if BUD_SLEEP_SUCESS
    buds_wakeup_until_sucess();
#else
    app_uart_update_bt();
#endif
}

#if SUPPORT_P2_TEST
extern u8 last_cmd_sleep[];
#endif

#if SUPPORT_3V_SINGLE
void tran_5v_3v(u8 bud_id, u8 en)
{
    if(en)
    {
        set_boost_en(bud_id, 0);
        bud_3v_boost(bud_id, 1);
    }
    else
    {
        bud_3v_boost(bud_id, 0);
        set_boost_en(bud_id, 1);
    }
}
#endif

#if P2_DELAY_CP
void delay_cp(uint8_t _50ms)
{
    for (u8 j = 0; j < _50ms; j++)
    {
        IWDG_ReloadKey();
        factory_mode_handle();
        delay_ms(50); 
    }
}
#endif




#if P2_FIRST_CONN_NO_BLOCK
CONNECT_STEP_T g_connect_step[2];
u8 g_connect_step_00_cnt[2] = {0,0};

#if DEBUG_P2_FIRST_CONN_NO_BLOCK
void debug_connnect_step(uint8_t bud_id)
{
    static CONNECT_STEP_T step[2] = {0,0};
    const char *_s[] = {
        "CONNECT_STEP_NONE" ,
        "CONNECT_STEP_90" ,
        "CONNECT_STEP_90_1" ,
        "CONNECT_STEP_90_1_1D_01" ,
        "CONNECT_STEP_90_1_1D_41" ,
        "CONNECT_STEP_90_2" ,
        "CONNECT_STEP_00",//连续10次，200ms（修改时间基值）
        "CONNECT_STEP_RESET",
        "CONNECT_STEP_00_OK",
        "CONNECT_STEP_OK",
    };
    if (g_connect_step[bud_id] != step[bud_id])
    {
        step[bud_id] = g_connect_step[bud_id];
        DEBUG_LOG("%s connect step: %s\n", bud_id==BUD_ID_LFET?"L":"R" ,_s[step[bud_id]]);
    }
    
}
#endif
#if P2_FIRST_CONN_NO_BLOCK_90_TRY_RESET
u8 g_connect_90_count[2] = {0, 0};
#endif

// 检测90状态：
// 未连接时候，只发送00
// 连接后，发送90序列
// 检测00状态：
// 其中1D指令的响应，如果是41，通讯状态，否者连续查询10次
// 查询10次失败，重启200ms，变检测90状态
// 成功，送其他指令
void app_case_first_handle(u8 bud_id)
{
#if P2_NO_SEND_UNTILL_FIRST_OK
    event.en_send[bud_id] = 1;
#endif
#if DEBUG_P2_FIRST_CONN_NO_BLOCK
    debug_connnect_step(bud_id);
#endif
    switch (g_connect_step[bud_id])
    {
    case CONNECT_STEP_90:
#if P2_FIRST_CONN_NO_BLOCK_90_DELAY
        {
            set_boost_en(bud_id, 1);
            static u8 cnt[2];
            if(cnt[bud_id] ++ < 3)
            {
                break;
            }
            cnt[bud_id] = 0;
        }
#endif
        reset_p2_seq();
        app_uart_send_one_cmd_1(bud_id, cmd_00); // 90
        if (bud_uart_is_connect(bud_id))
        {
#if P2_FIRST_CONN_NO_BLOCK_90_TRY_RESET
            g_connect_90_count[bud_id] = 0;
#endif
            g_connect_step[bud_id] = CONNECT_STEP_90_1;
            DEBUG_LOG("first connect--start\n");
        }
        else
        {
#if P2_FIRST_CONN_NO_BLOCK_90_TRY_RESET
            if (g_connect_90_count[bud_id]++ > 10)
            {
                g_connect_step[bud_id] = CONNECT_STEP_RESET;
            }
#endif
            break;
        }
    case CONNECT_STEP_90_1:
        reset_p2_seq();
        app_uart_first(bud_id);
        if (bud_uart_is_connect(bud_id))
        {
            g_connect_step[bud_id] = CONNECT_STEP_00;
            g_connect_step_00_cnt[bud_id] = 0;
        }
        else
        {
            g_connect_step[bud_id] = CONNECT_STEP_90;
            break;
        }
    case CONNECT_STEP_00:
        reset_p2_seq();
        set_cmd_00_step(2);                      // 正常的00
        app_uart_send_one_cmd_1(bud_id, cmd_00); //
        set_cmd_00_step(1);
        g_connect_step_00_cnt[bud_id]++;
#if P2_DISCONNECT_JUDGE
        if (bud_uart_is_connect_00(bud_id))
#else
        if (bud_uart_is_connect(bud_id))
#endif
        {
            g_connect_step[bud_id] = CONNECT_STEP_00_OK;
            DEBUG_LOG("first connect--end\n");
            break;
        }
#define _CONNECT_COUNT 11
        if (g_connect_step_00_cnt[bud_id] >= _CONNECT_COUNT)
        {
            g_connect_step[bud_id] = CONNECT_STEP_RESET;
        }
        break;
    case CONNECT_STEP_RESET:
        g_connect_step[bud_id] = CONNECT_STEP_90;
        set_boost_en(bud_id, 0);
#if P2_RESET_IN_BLOCK_NO_WAIT
#else
        DEBUG_LOG("first connect-- !! reset %s\n", bud_id == BUD_ID_LFET ? "L" : "R");
#if SUPPORT_P2_TEST
        if (is_cmd_state())
        {
            for (uint8_t j = 0; j < 4; j++)
            {
                factory_mode_handle();
                delay_ms(50); //
            }
        }
        else
            delay_ms(200);
#endif
        set_boost_en(bud_id, 1);
#endif // P2_RESET_IN_BLOCK_NO_WAIT
        break;
    case CONNECT_STEP_00_OK:
        reset_p2_seq();
        app_uart_first_1(bud_id);
#if P2_DISCONNECT_JUDGE
        if (bud_uart_is_connect_00(bud_id))
#else
        if (bud_uart_is_connect(bud_id))
#endif
        {
            g_connect_step[bud_id] = CONNECT_STEP_OK;
        }
        else
        {
            g_connect_step[bud_id] = CONNECT_STEP_90; //
        }
        break;
    default:
        if (bud_uart_is_connect(bud_id) == 0)
        {
            g_connect_step[bud_id] = CONNECT_STEP_90;
        }
        break;
    }



#if P2_NO_SEND_UNTILL_FIRST_OK
    if (g_connect_step[bud_id] == CONNECT_STEP_OK)
    {
        event.en_send[bud_id] = 1;
    }
    else
    {
        event.en_send[bud_id] = 0;
    }
#endif
}

u8 is_first_connnecting(u8 bud_id)
{
    return g_connect_step[bud_id] == CONNECT_STEP_90;
}

u8 is_first_connnect_ok(u8 bud_id)
{
    return g_connect_step[bud_id] == CONNECT_STEP_OK;
}
#endif // P2_FIRST_CONN_NO_BLOCK

#if P2_FIRST_CONN
void app_case_first_handle(u8 bud_id)
{
#if P2_NO_SEND_UNTILL_FIRST_OK
    event.en_send[bud_id] = 1;
#endif
    if (bud_uart_is_connect(bud_id) == 0)
    {
        reset_p2_seq();
        app_uart_send_one_cmd_1(bud_id, cmd_00); // 90
        event.connect_step[bud_id] = 1;
    }
    if (bud_uart_is_connect(bud_id))
    {
        if (event.connect_step[bud_id] == 1)
        {
            DEBUG_LOG("first connect--start\n");

            //首次90流程
            reset_p2_seq();
            app_uart_first(bud_id);

#if P2_CHECK_00_WHEN_90_OK
#else
            if (event.first_recv_1d[bud_id] == 0x01)
#endif
            {                
                //10次正常00
                for (u8 i = 0; i < 11; i++)
                {
#if P2_DELAY_CP
                    delay_cp(4);
#else
                    for (u8 j = 0; j < 4; j++)
                    {
                        IWDG_ReloadKey();
                        factory_mode_handle();
                        delay_ms(50); //
                    }
#endif

                    //
                    reset_p2_seq();
                    set_cmd_00_step(2);//正常的00
                    app_uart_send_one_cmd_1(bud_id, cmd_00);//
                    set_cmd_00_step(1);
                    if (bud_uart_is_connect(bud_id))
                    {
                        event.connect_step[bud_id] = 2;
                        DEBUG_LOG("first connect--end\n");
                        break;
                    }
                }
#if P2_DELAY_CP
                delay_cp(4);//尾部等待了（90-ok-00-err 恢复调试，按波形，后期可以去掉）
#endif
            }
#if P2_CHECK_00_WHEN_90_OK
#else
            else if( event.first_recv_1d[bud_id] == 0x41)
            {
                event.connect_step[bud_id] = 2;
                DEBUG_LOG("first connect--end 11 \n");
            }
#endif

#if P2_RESET_IN_BLOCK
            // 出错--重启
            if (bud_uart_is_connect(bud_id) == 0) // 这个重启可以不用？？  外部有重启
            {
#if TEST_BUD_BOOST_BUG
                bud_boost_left_en();
                bud_boost_right_en();
#endif
                set_boost_en(bud_id, 0);
#if P2_RESET_IN_BLOCK_NO_WAIT
#else
                DEBUG_LOG("first connect-- !! reset %s\n", bud_id == BUD_ID_LFET ? "L" : "R");
#if SUPPORT_P2_TEST
                if (is_cmd_state())
                {
                    for (uint8_t j = 0; j < 4; j++)
                    {
                        factory_mode_handle();
                        delay_ms(50); //
                    }
                }
                else
                    delay_ms(200);
#endif
                set_boost_en(bud_id, 1);
#endif//P2_RESET_IN_BLOCK_NO_WAIT
            }
#endif

            // app_case_bud_err_check();

            // #if TEST_P2_READ_64_3V
            //             set_boost_en(BUD_ID_LFET, 0);
            //             set_boost_en(BUD_ID_RIGHT, 0);
            //             bud_3v_boost(BUD_ID_LFET, 1);
            //             bud_3v_boost(BUD_ID_RIGHT, 1);
            // #endif

            //后续90
            if (event.connect_step[bud_id] == 2)
            {
                reset_p2_seq();
                app_uart_first_1(bud_id);
                event.connect_step[bud_id] == 3;
            }

            // #if TEST_P2_READ_64_3V
            //             bud_3v_boost(BUD_ID_LFET, 0);
            //             bud_3v_boost(BUD_ID_RIGHT, 0);
            //             set_boost_en(BUD_ID_LFET, 1);
            //             set_boost_en(BUD_ID_RIGHT, 1);
            // #endif
            // event.connect_step[bud_id] = 1;
        }
    }
#if P2_NO_SEND_UNTILL_FIRST_OK
    if (event.connect_step[bud_id] != 1)
    {
        event.en_send[bud_id] = 1;
    }
    else
    { 
        event.en_send[bud_id] = 0;
    }
#endif
}
#endif

void app_case_handle(app_event_t _event)
{
    static uint8_t _timer_1s = 0;
    static uint8_t _timer_500ms = 0;

    // static uint8_t _send_count_1 = 0;
    static uint8_t wake_up_count = 0;
    static uint8_t cmd_count = 0;



    // if(is_factory_state())
    // {
    //     return;
    // }

    // if(is_get_first_bat_done == 0)
    // {
    //     return;
    // }

    // if(POWER_MODE_LOW_POWER == get_power_mode())
    // {
    //     return;
    // }
    
// #if SUPPORT_P2_TEST
//     send_6A();//test
//     send_6A();//test
//     send_6A();//test
//     send_6A();//test
//     send_6A();//test
//     send_6A();//test
//     send_6A();//test
//     // app_uart_send_one_cmd_LR(cmd_54_bat);
//     send_6A();//test
//     send_6A();//test
//     if (_event.lid == LID_EVENT_OPEN )
//     {
//         case_obj.state = CASE_STATE_OPEN;
//         app_uart_lid_close();
//         app_uart_send_one_cmd_LR(cmd_52_wakeupble);
//     }
//     if (_event.lid == LID_EVENT_CLOSE)
//     {
//         case_obj.state = CASE_STATE_CLOSE;
//         app_uart_lid_close();
//         app_uart_send_one_cmd_LR(cmd_52_wakeupble);
//     }
//     return;
// #endif


    if (is_cmd_state())
    {
        //耳机不在盒，只需发送一包
        if (app_bud_is_inbox(BUD_ID_LFET) == 0 && app_bud_is_inbox(BUD_ID_RIGHT) == 0)
        {
            if(is_bud_sleep == 0)
            {
                app_uart_ping();
            }

            //开关盖需要更新
            if (_event.lid == LID_EVENT_OPEN)
            {
                case_obj.state = CASE_STATE_OPEN;
            }
            else if (_event.lid == LID_EVENT_CLOSE)
            {
                case_obj.state = CASE_STATE_CLOSE;
            }
            return;
        }
    }
// #if SUPPORT_P2_TEST
//                 send_6A();//test
// #endif
    if(is_cmd_state())//cmd模式可能会误入，限制其发送
    {
        if(is_bud_sleep == 0)
        {
            if(cmd_count ++ < 10)
            {
                app_uart_send_one_cmd_LR(cmd_64_case_ver);
#if SUPPORT_PRO1_CP
                send_6A();
#endif
            }
            else
            cmd_count = 10;
        }
    }
    else
    {
        cmd_count = 0;
    }

#if DELAY_CLOSE_BT_WHEN_PAIRING
    uint8_t is_in_pairing = 0;
    if (is_pairing(BUD_ID_LFET) || is_pairing(BUD_ID_RIGHT))
    {
        is_in_pairing = 1;
    }
#endif
    // 开关盖事件
    if (_event.lid == LID_EVENT_OPEN)
    {
        _send_count = 0;
        // _send_count_1 = 0;
        _timer_1s = 0;
        _timer_500ms = 0;
        case_obj.state = CASE_STATE_OPEN;
        //  app_uart_send_cmd_LR_1(cmd_5D);

#if SUPPORT_P2_SLEEP_WAKEUP
        if (last_cmd_sleep[BUD_ID_LFET]  || last_cmd_sleep[BUD_ID_RIGHT] )
        {
            if(last_cmd_sleep[BUD_ID_LFET] == 1 || last_cmd_sleep[BUD_ID_RIGHT] == 1)
            {
                set_boost_en(BUD_ID_LFET, 0);
                set_boost_en(BUD_ID_RIGHT, 0);
                delay_ms(500);
                set_boost_en(BUD_ID_LFET, 1);
                set_boost_en(BUD_ID_RIGHT, 1);
            }
            DEBUG_LOG("last_cmd_sleep:%d--%d\n", last_cmd_sleep[BUD_ID_LFET] ,last_cmd_sleep[BUD_ID_RIGHT] );
            last_cmd_sleep[BUD_ID_LFET] = 0;
            last_cmd_sleep[BUD_ID_RIGHT] = 0;
            // delay_ms(1000);
            // set_cmd_1e_step(1);

            // bud_send_until_sucess(BUD_ID_LFET, cmd_00);
            // bud_send_until_sucess(BUD_ID_RIGHT, cmd_00);
            // bud_send_until_sucess(BUD_ID_LFET, cmd_64_case_ver);
            // bud_send_until_sucess(BUD_ID_RIGHT, cmd_64_case_ver);

            // bud_send_until_sucess(BUD_ID_LFET, cmd_00);
            // bud_send_until_sucess(BUD_ID_RIGHT, cmd_00);

            if (app_bud_is_inbox(BUD_ID_LFET) && bud_uart_is_connect(BUD_ID_LFET) == 0)
            {
                app_uart_send_one_cmd_1(BUD_ID_LFET, cmd_00);
            }
            if (app_bud_is_inbox(BUD_ID_RIGHT) && bud_uart_is_connect(BUD_ID_RIGHT) == 0)
            {
                app_uart_send_one_cmd_1(BUD_ID_RIGHT, cmd_00);
            }
            app_case_bud_err_check();
            // app_uart_send_one_cmd_LR(cmd_00);
            // app_case_bud_err_check();
            
            set_cmd_1e_step(1);
            set_cmd_6a_step(1);
            reset_p2_seq();
            app_uart_first(BUD_ID_LFET);
            app_uart_first(BUD_ID_RIGHT);
            app_case_bud_err_check();
        }
#endif

        app_uart_update();
        app_uart_lid_open();
        app_case_bud_err_check();

#if SEND_WHEN_BUD_SLEEP
        //插电时候，耳机休眠唤醒，增加重试
        if ((bud_uart_is_connect(BUD_ID_LFET) == 0 && app_bud_is_inbox(BUD_ID_LFET)) ||
            bud_uart_is_connect(BUD_ID_RIGHT) == 0 && app_bud_is_inbox(BUD_ID_RIGHT))
        {
            app_uart_update();
            app_uart_lid_open();
            if(is_bud_sleep)
            {
                delay_ms(100);
            }
            app_uart_update();
            app_uart_lid_open();
        }
#endif
// #if SAVE_PAIR_STATE
//         if (led_get_pair_state() == 1)
//         {
//             reset_led_save_timer();
//         }
// #endif

    }
    else if (_event.lid == LID_EVENT_CLOSE)
    {
        _send_count = 0;
        // _send_count_1 = 0;
        _timer_1s = 0;
        _timer_500ms = 0;
        app_uart_update();
        app_uart_lid_close();
        case_obj.state = CASE_STATE_CLOSE;
        wake_up_count = 0;
        app_case_bud_err_check();
    }


    power_mode_t mode = get_power_mode();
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
        //------------------------------
        // 开盖：
        // 一次发送54/56/52/64
        // 然后发送25秒的54/56
        // 然发送9次5E一次54/56
        //------------------------------
#if P2_USE_200MS

#elif P2_FIRST_CONN_250MS
        if (_event.main_timer) //
        {
            app_case_first_handle(BUD_ID_LFET);
            app_case_first_handle(BUD_ID_RIGHT);  
        }
#endif

// #if SUPPORT_P2_TEST
// #else
        if (_event.timer_500ms) // 500ms
// #endif
        {
#if BUD_CHG_CUTDOWN
            set_bud_power_cut(0);
#endif

#if P2_FIRST_CONN || P2_FIRST_CONN_NO_BLOCK
#if P2_FIRST_CONN_250MS
#else
            app_case_first_handle(BUD_ID_LFET);
            app_case_first_handle(BUD_ID_RIGHT);    
#endif
#endif
            //连接
#if SUPPORT_P2_DELAY_COUPLE_WHEN_CLEAR
            if (bud_uart_is_connect(BUD_ID_LFET) && bud_uart_is_connect(BUD_ID_RIGHT) && event.delay_couple_timer > 10)
#else
            if (bud_uart_is_connect(BUD_ID_LFET) && bud_uart_is_connect(BUD_ID_RIGHT))
#endif
            {
                // 未配对mac(bsys_l.fu)为空或不是匹配的
                if (is_ver_data_avilable(bsys_l.ca) == 0 || is_ver_data_avilable(bsys_r.ca) == 0)
                {
                    DEBUG_LOG("[auto_couple]\n");
                    app_uart_couple_2();
                }
            }

            if(is_bud_sleep == 1)
            {
                is_bud_sleep = 0;
// #if USE_WAKEUP_DELAY
//                 app_case_deep_wakeup_delay();
// #endif
            }
#if 0
            app_uart_lid_open();
#else
            // if (event.is_sleep_wakeup)
            // {
            //     event.is_sleep_wakeup = 0;
            //     app_case_wakeup_delay();
            // }

            // if(get_case_bat_level() == BAT_EMPTY)
            // {
            //     if(sleep_count_when_open++ == 0 )
            //     {
            //     }
            //     else if(sleep_count_when_open > 2 )
            //     {
            //         sleep_count_when_open = 0;
            //         break;
            //     }
            // }

            //注意，长按配对情况
            // if (get_case_bat_level() == BAT_EMPTY) // 低电量时候，及时关闭boost, 充电时候-也要及时关闭 --低电量时候会休眠
            // {
            //     if (_send_count > 5)
            //     {
            //         if(_send_count%1==0)
            //         {
            //             break;
            //         }
            //     }
            // }
#if DFU_NO_LIMIT
            if (_send_count > 5)
                dfu_open_done();
#endif
            if (_send_count < 1)
            {
                app_uart_lid_open();
            }
            else if (_send_count < 50) // 发update
            {
                app_uart_send_one_cmd_LR(cmd_52_wakeupble);
                app_uart_update();
            }
            else if (_send_count >= 50) // 发ping和update
            {
                // if (_send_count_1++ > 9)
                // {
                //     _send_count_1 = 0;

                    app_uart_update();

                    app_keep_radio_on(BUD_ID_LFET);
                    app_keep_radio_on(BUD_ID_RIGHT);
                    // }
                    // else
                    // {
                    app_uart_ping();
#if UPDATE_PAIR_STATE
                    keep_pair_when_open();
#endif
                // }


            }
            if (_send_count > 59) // 重复
            {
                _timer_1s = 50;
            }
            _send_count++;
#endif
        }
        break;

    case CASE_STATE_CLOSE:
        //------------------------------
        // 发送64/96/54/56
        // 后面是54/56
        // 第4秒，发送52指令
        // 后面是54和56
        // 20秒后进入休眠，然后是休眠30秒
        //------------------------------
        // sleep_count_when_open = 0;

        //定时唤醒 - 发送一包后，继续休眠
        {//
            // if (mode == POWER_MODE_TIMER_WAKEUP || mode == POWER_MODE_LONG_TIMER_WAKEUP)
            if (mode == POWER_MODE_TIMER_WAKEUP )
            {
#if DFU_NO_LIMIT
                dfu_close_done();
#endif
                // if(_event.rtc_timer_event)//250ms
                // {
                    //发送ping数次，发送update
                    
                    // if (wake_up_count==0)
                    // {
                    //     app_case_wakeup_delay();

                    //     app_uart_wakeup();//发送特定指令
                    //     delay_ms(10);
                    //     app_uart_wakeup();//发送特定指令
                    // }

                    //注意，低电量时候不发送,可能会影响sleep的发送

                    // if(get_case_bat_level() != BAT_EMPTY)
                    {
                        app_uart_ping();
                    // app_uart_lid_close();
                        app_uart_update();//加速休眠时候的偶尔弹窗的关闭
                    }

                    if (wake_up_count++ > 2)
                    {
                        wake_up_count = 0;
                        // app_uart_update();

                        // if (mode == POWER_MODE_TIMER_WAKEUP)
                        // if(is_key_press() == 0 && is_lid_open()== 0 && is_case_power_supply() ==0)
                        // {
                        //     set_power_mode(POWER_MODE_SLEEP);
                        // }
                        // else
                        // {
                        //     set_power_mode(POWER_MODE_NORAL);
                        // }
                        event.lid_close_timeout = 1;
                    }
                // }
                break;
            }
            wake_up_count = 0;
        }

        if (_event.timer_500ms) // 500ms
        {

#if RESET_WHEN_CHARGE_AND_CLOSE
            static charger_t _charger_old = CHARGE_IDLE;
            charger_t _charger = case_obj.charger;
            if((_charger == CHARGE_IDLE && _charger_old != CHARGE_IDLE)||
            (_charger_old == CHARGE_IDLE && _charger != CHARGE_IDLE))//充电器状态切换（放电--其他状态）
            {
                _send_count = 0;
                DEBUG_LOG("[charge (close) :%d]\n", _charger!=CHARGE_IDLE);
            }
            _charger_old = _charger;
#endif

#if DFU_NO_LIMIT
            if (_send_count > 3)
                dfu_close_done();
#endif
            
            if(is_factory_state())//产测时候，不休眠，正常发送
            {
                
            }
            // else if(is_cmd_state() && get_case_bat_level() != BAT_EMPTY)
            // {
                
            // }
            // else if (get_case_bat_level() == BAT_EMPTY || is_case_charging() || is_case_charge_full()) // 低电量时候，及时关闭boost, 充电时候-也要及时关闭 --低电量时候会休眠
#if INCLUDE_CHARGE_ERR
            else if (is_case_charging() || is_case_charge_full() || is_case_charging_err()) // 充电时候-也要及时关闭 --低电量时候会休眠
#else
            else if (is_case_charging() || is_case_charge_full()) // 充电时候-也要及时关闭 --低电量时候会休眠
#endif
            {
                if (_send_count < 1)
                {
                    app_uart_lid_close();
                    app_uart_update();
                }
                else if (_send_count == 2)
                {
                    app_uart_update();
// #if DELAY_CLOSE_BT_WHEN_PAIRING
//                     if (is_in_pairing == 0)
//                         app_uart_update_bt();
// #else
                    app_uart_update_bt_1();
                    app_uart_update();//刷新配对状态
                    app_uart_update();
                    // factory_mode_auto();
                    app_uart_update();
                    app_uart_update();
                    app_uart_update();
// #endif
                }
#if BUD_SLEEP_WHEN_TIMEOUT
                if (_send_count == 3)
                {
// #if DELAY_CLOSE_BT_WHEN_PAIRING
//                     if (is_in_pairing == 0)
//                         app_keep_radio_off_LR();//关闭radio，需要时才发送
// #else
//                     app_keep_radio_off_LR();
// #endif

                    if(is_bud_ver_diff() == 0 && is_in_ble_dfu_LR() == 0)
                    {
#if BUD_SLEEP_SUCESS
                        buds_sleep_until_sucess();
#else
                        app_uart_buds_sleep();
#endif


#if SUPPORT_P2_TEST
                        last_cmd_sleep[BUD_ID_LFET] = 1;
                        last_cmd_sleep[BUD_ID_RIGHT] = 1;
#endif

// #if BUD_SLEEP_SUCESS_3
//                         if (app_bud_is_inbox(BUD_ID_LFET) && bud_uart_is_connect(BUD_ID_LFET) == 0)
//                         {
//                             _send_count = 2;
//                         }
//                         if (app_bud_is_inbox(BUD_ID_RIGHT) && bud_uart_is_connect(BUD_ID_RIGHT) == 0)
//                         {
//                             _send_count = 2;
//                         }
// #endif
                    }
                }
                _send_count ++;//重复
                if (_send_count >= 240)//48~20s 68~34s 240~120s
                {
                    app_uart_ping();
                    _send_count = 3;//重复发送sleep
                }
                break;
#else

                //--------------------------------
                //   cp 时候
                //--------------------------------
                if(is_cmd_state())
                {
#if BUD_SLEEP_LONG
                    #define BUD_SLEEP_COUNT 120 //2~200 120-60s
#else
                    #define BUD_SLEEP_COUNT 10 //2~200 120-60s
#endif
                    if (_send_count > 2 && _send_count < BUD_SLEEP_COUNT)
                    {
                        app_uart_update();

                        if (_send_count > 10)
                        {
// #if DELAY_CLOSE_BT_WHEN_PAIRING
//                             if (is_in_pairing == 0)
//                                 app_keep_radio_off_LR();
// #else
//                             app_keep_radio_off_LR();
// #endif
                        }
                    }
                    if (_send_count == BUD_SLEEP_COUNT)
                    {
                        is_bud_sleep = 0;

                        // 休眠耳机-关闭蓝牙，不弹窗
                        if (app_bud_is_inbox(BUD_ID_LFET) && app_bud_is_inbox(BUD_ID_RIGHT))
                        {
                            if (is_bud_bat_full(BUD_ID_LFET) && is_bud_bat_full(BUD_ID_RIGHT))
                            {
                                is_bud_sleep = 1;
                            }
                        }
                        else if (app_bud_is_inbox(BUD_ID_LFET) && is_bud_bat_full(BUD_ID_LFET))
                        {
                            is_bud_sleep = 1;
                        }
                        else if (app_bud_is_inbox(BUD_ID_RIGHT) && is_bud_bat_full(BUD_ID_RIGHT))
                        {
                            is_bud_sleep = 1;
                        }

                        if (is_bud_ver_diff())
                            is_bud_sleep = 0;

                        if (is_in_ble_dfu_LR())//不能sleep
                            is_bud_sleep = 0;

                        if (is_bud_sleep)
                        {
                            if (is_bud_ver_diff() == 0 && is_in_ble_dfu_LR() == 0)
                            {
#if BUD_SLEEP_SUCESS
                                buds_sleep_until_sucess();
#else
                                app_uart_buds_sleep();
#endif
#if SUPPORT_P2_TEST
                                last_cmd_sleep[BUD_ID_LFET] = 1;
                                last_cmd_sleep[BUD_ID_RIGHT] = 1;
#endif
                            }
                        }
                    }
                    _send_count++;
                    if (is_bud_sleep == 1)
                    {
                        if (_send_count >= 200) // 48~20s 68~34s 240~120s
                        {
                            _send_count = 200; // 重复发送sleep
                        }
                    }
#if FAST_UPDATE_IN_CP
                    if (is_bud_sleep == 0)
                    {
                        if (_send_count >= BUD_SLEEP_COUNT + 20) //
                        {
                            _send_count = 3; //
                        }
                    }
#endif

#if BUD_CHG_CUTDOWN
                    //set_bud_power_cut(0);
                    if (is_bud_ver_diff() == 0 && is_in_ble_dfu_LR() == 0)
                    {
                        if (is_bud_sleep == 0)
                        {
                            update_bud_power_cut();
                        }
                    }
                    if (is_bud_sleep == 1)
                    {
                        set_bud_power_cut(1);
                    }
#endif
                    break;
                }//cmd
                //----------------------------------------------

                //--------------------------------
                //   非cp --充电时候
                //--------------------------------
                // static uint8_t is_bud_sleep_when_case_low;
                if (_send_count == 3)
                {
                    is_bud_sleep = 0;
               
                    // 休眠耳机-关闭蓝牙，不弹窗
                    if (app_bud_is_inbox(BUD_ID_LFET) && app_bud_is_inbox(BUD_ID_RIGHT))
                    {
                        if (is_bud_bat_full(BUD_ID_LFET) && is_bud_bat_full(BUD_ID_RIGHT))
                        {
                            is_bud_sleep = 1;
                        }
                    }
                    else if (app_bud_is_inbox(BUD_ID_LFET) && is_bud_bat_full(BUD_ID_LFET))
                    {
                        is_bud_sleep = 1;
                    }
                    else if (app_bud_is_inbox(BUD_ID_RIGHT) && is_bud_bat_full(BUD_ID_RIGHT))
                    {
                        is_bud_sleep = 1;
                    }

#if NO_SLEEP_IN_WIRELESS_CHG
                    if(is_con_in() == 0)
                    {
                        is_bud_sleep = 0;
                    }
#endif
                    if(is_bud_ver_diff() )
                        is_bud_sleep = 0;

                    if (is_in_ble_dfu_LR()) // 不能sleep
                        is_bud_sleep = 0;

                    if (is_bud_sleep)
                    {
                        if(is_bud_ver_diff() == 0 && is_in_ble_dfu_LR() == 0)
                        {
#if BUD_SLEEP_SUCESS
                            buds_sleep_until_sucess();
#else
                            app_uart_buds_sleep();
#endif

#if SUPPORT_P2_TEST
                            last_cmd_sleep[BUD_ID_LFET] = 1;
                            last_cmd_sleep[BUD_ID_RIGHT] = 1;
#endif
                        }
                    }
                    else
                    {
                        // //电量不足，boost关闭，需要先休眠，等开启boost后才开始update
                        // if(get_case_bat_level() == BAT_EMPTY)
                        // {
                        //     //保证发送成功
                        //     app_uart_buds_sleep();
                        //     is_bud_sleep_when_case_low = 1;
                        //     // uint8_t count = 10;
                        //     // uint8_t _l;
                        //     // uint8_t _r;
                        //     // while (count--)
                        //     // {
                        //     //     _l = bud_uart_get_err_cout_in_cmd(BUD_ID_LFET);
                        //     //     _r = bud_uart_get_err_cout_in_cmd(BUD_ID_RIGHT);
                        //     //     if (_l < 10 && _r < 10)
                        //     //         break;
                        //     //     app_uart_buds_sleep();
                        //     // }
                        //     // is_bud_sleep = 1;
                        // }
                        // else
                            app_uart_update();
                    }
                }
                _send_count ++;//重复

// #if NO_SLEEP_IN_WIRELESS_CHG
//                 if (is_con_in() == 0)
//                 {
//                     is_bud_sleep = 0;
//                     if (_send_count % 10 == 0)
//                     {
//                         app_uart_update();
//                         app_keep_radio_off(BUD_ID_LFET);
//                         app_keep_radio_off(BUD_ID_RIGHT);
//                     }
//                 }
// #endif

#if BUD_CHG_CUTDOWN
                //set_bud_power_cut(0);
                if (is_bud_ver_diff() == 0 && is_in_ble_dfu_LR() == 0)
                {
                    if(is_bud_sleep == 0)
                    {
                        update_bud_power_cut();
                    }
                }
                if (is_bud_sleep == 1)
                {
                    set_bud_power_cut(1);
                }
#endif
                if (is_bud_sleep == 1)
                {
// #if BUD_SLEEP_SUCESS
//                     //确保发送正常，不用重复发送sleep
//                     if (_send_count >= 240)
//                     {
//                         _send_count = 240; //
//                     }
// #else
#if _TEST_8
                    if (_send_count >= 20)//48~20s 68~34s 240~120s
                    {
                        _send_count = 3;//重复发送sleep
                    }
#else
                    if (_send_count >= 240)//48~20s 68~34s 240~120s
                    {
                        _send_count = 3;//重复发送sleep
                    }
#endif
// #endif
                }
                else
                {
                    if (_send_count >= 48)//48~20s 68~34s 240~120s
                    {
                        _send_count = 3;//重复发送sleep
                    }


#if BUD_ERR_CHG_IN
                    if (app_bud_is_inbox(BUD_ID_LFET) && bud_uart_is_connect(BUD_ID_LFET) == 0)
                    {
                        _send_count = 2;
                    }
                    if (app_bud_is_inbox(BUD_ID_RIGHT) && bud_uart_is_connect(BUD_ID_RIGHT) == 0)
                    {
                        _send_count = 2;
                    }
#endif

                }
                break;
#endif
            }//充电时候的


            //------------------------------------
            //  不充电--静置
            //------------------------------------
            if (_send_count < 1)
            {
                app_uart_lid_close();
            }
            else if (_send_count < 5)
            {
                // app_uart_update_bt();//test
                // event.lid_close_timeout = 1;//test
                // set_power_mode(POWER_MODE_SLEEP);//test

                app_uart_update();
            }
            else if (_send_count == 5)
            {
#if DELAY_CLOSE_BT_WHEN_PAIRING
                if (is_in_pairing == 0)
                    app_uart_update_bt_1();
#else
                app_uart_update_bt_1();
#endif
            }
            else if (_send_count < 15)
            {
#if DELAY_CLOSE_BT_WHEN_PAIRING
                if (_send_count == 10)
                {
                    if (is_in_pairing == 1)
                        app_uart_update_bt_1();
                }
#endif
                app_uart_update();
            }
            else if (_send_count < 20)
            {
                app_uart_ping();
            }
            if (_send_count >= 20)
            {

                // if(is_key_press() == 0 && is_lid_open()== 0 && is_case_power_supply() ==0)
                // {
                //     set_power_mode(POWER_MODE_SLEEP);
                // 						//_send_count = 0;
                // }
                // else
                // {
                //     set_power_mode(POWER_MODE_NORAL);
                // }

                if (is_in_ble_dfu_LR() == 0)
                {
                    event.lid_close_timeout = 1;
                }

                _send_count = 6; // 重复发送
            }

            _send_count++;
        }
        break;
    }

    if(_event.main_timer)//250ms
    {
        _timer_500ms ++;
        if(_timer_500ms > 1)
        {
            _timer_500ms = 0;
            _timer_1s ++;
        }
    }

}
//---------------------------------------

