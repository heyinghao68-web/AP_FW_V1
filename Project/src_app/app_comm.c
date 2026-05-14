#include "app_comm.h"

#include "usb_desc.h"


app_event_t event;

#if UPDATE_PAIR_STATE
// uint8_t is_pair_state = 0;//缓存
// void set_pair_state(uint8_t state)
// {
//     is_pair_state = state;
// }

// uint8_t get_pair_state()
// {
//     return is_pair_state;
// }

uint8_t get_bud_pair_state(uint8_t bud_id)
{
    return bud_info[bud_id][BUD_FLAG_B1_POS] & BUD_FLAG_B1_PAIRING;
}

uint8_t get_bud_reset_state(uint8_t bud_id)
{
    return (bud_info[bud_id][BUD_FLAG_B1_POS] & BUD_FLAG_B1_RESET) ;
}


void keep_pair_when_open()
{
    uint8_t bud = BUD_ID_LFET;
    // 查询主机 --同时为主机？
    uint8_t master_l = bud_info[BUD_ID_LFET][BUD_FLAG_B1_POS] & BUD_FLAG_B1_MASTER;
    uint8_t master_r = bud_info[BUD_ID_RIGHT][BUD_FLAG_B1_POS] & BUD_FLAG_B1_MASTER;
    if (master_l && master_r == 0)
    {
        bud = BUD_ID_LFET;
    }
    if (master_l == 0 && master_r)
    {
        bud = BUD_ID_RIGHT;
    }
    if (bud_uart_is_connect(bud))
    {
        if (get_bud_reset_state(bud)) 
        {
            if (get_bud_pair_state(bud) == 0)
            {
                app_uart_pair();
            }
        }
    }
}


// void pair_is_done()
// {
//     if (bud_uart_is_connect(BUD_ID_LFET)&& bud_uart_is_connect(BUD_ID_RIGHT))
//     {
//         set_pair_state(0);
//     }
// }
#endif
// app_state


uint8_t _debug = 1;

#if DEBUG_NO_CP_MODE
uint8_t _is_cp_mode = 0;
#else
uint8_t _is_cp_mode = 1;
#endif

// #define CP_TIMEOUT 4*10
// void add_cp_timer()
// {
//     event.cp_run_timer ++;
//     if(event.cp_run_timer >= CP_TIMEOUT)
//     {
//         event.cp_run_timer = CP_TIMEOUT;
//     } 
// }

// uint8_t is_cp_timer_timeout()
// {
//     return event.cp_run_timer == CP_TIMEOUT;
// }

// void reset_cp_timer()
// {
//     event.cp_run_timer = 0;
// }

uint8_t is_cp_mode(void)
{
    return _is_cp_mode;
}


void set_cp_mode(uint8_t mode)
{
    _is_cp_mode = mode;
}



//----------------------------------------------------

extern uint8_t case_sn[CASE_SN_LEN];

// uint8_t* get_sn()
// {
//     return case_sn;
// }


void update_sn_from_flash()
{
    uint8_t sn[20];
    memset(sn, 0, 20);
    if(flash_get_sn(sn))
    {
        bytes_copy(case_sn, sn, 20);

        for (uint8_t i = 0; i < 20; i++)
        {
            CustomHID_StringSerial[2*(i+1)] = sn[i];
        }
    }
}




//----------------------------------------------------
// 输出口 的IO状态
uint8_t is_boost_en_on(void)
{
    return gpio_read(BOOST_EN_PORT, BOOST_EN_PIN);
}

uint8_t is_boost_en_left_on(void)
{
#if OCP_6280
    return gpio_read(BOOST_EN_LEFT_PORT, BOOST_EN_LEFT_PIN);
#else
    return gpio_read(BOOST_EN_LEFT_PORT, BOOST_EN_LEFT_PIN)==0;
#endif
}

uint8_t is_boost_en_right_on(void)
{
#if OCP_6280
    return gpio_read(BOOST_EN_RIGHT_PORT, BOOST_EN_RIGHT_PIN);
#else
    return gpio_read(BOOST_EN_RIGHT_PORT, BOOST_EN_RIGHT_PIN)==0;
#endif
}

uint8_t is_boost_en_x_on(uint8_t bud_id)
{
    if(bud_id == BUD_ID_LFET)
    {
        return is_boost_en_left_on();
    }
    else
    {
        return is_boost_en_right_on();
    }
}

//----------------------------------------------------
// IO 状态保护
typedef  struct 
{
    uint8_t boost_en:1;
    uint8_t boost_en_l:1;
    uint8_t boost_en_r:1;
}io_save_t;

io_save_t io_save;

//发送前保存io设置
void io_store_before_send(void)
{
    uint8_t boost_en = is_boost_en_on();
    uint8_t boost_en_l = is_boost_en_left_on();
    uint8_t boost_en_r = is_boost_en_right_on();
    io_save.boost_en = boost_en;
    io_save.boost_en_l = boost_en_l;
    io_save.boost_en_r = boost_en_r;

    // DEBUG_LOG("\n[store en:%d en_l:%d en_r:%d]\n", boost_en, boost_en_l, boost_en_r,    );
}

//发送后恢复io设置
void io_restore_after_send(void)
{
    set_boost(io_save.boost_en);
    set_boost_en(BUD_ID_LFET, io_save.boost_en_l);
    set_boost_en(BUD_ID_RIGHT, io_save.boost_en_r);
    // DEBUG_LOG("\n[restore en:%d en_l:%d en_r:%d]\n", boost_en, boost_en_l, boost_en_r,    );
}
//----------------------------------------------------




//---------------------------------------
#if CHECK_KEY_IN_50MS
// #define BASE_TIME_1S 20//20-50ms 4-250ms
#define BASE_TIME_1S 4*5//20-50ms 4-250ms
#define KEY_SHORT_TIME 3*4//250*4 1秒

// #define KEY_5S_LONG_TIME 20//250*4*5 5秒
// #define KEY_15S_LONG_TIME 60//250*4*15 5秒

#if KEY_FIRST_PRESS
#define KEY_0p5S_LONG_TIME 1*6
#else
#define KEY_0p5S_LONG_TIME 1*6//太短容易-短按白灯
#endif
#define KEY_1S_LONG_TIME 1*BASE_TIME_1S
#define KEY_2S_LONG_TIME 7*4//2*BASE_TIME_1S
#define KEY_5S_LONG_TIME 5*BASE_TIME_1S
#define KEY_15S_LONG_TIME 15*BASE_TIME_1S
#else
// #define BASE_TIME_1S 20//20-50ms 4-250ms
#define BASE_TIME_1S 4//20-50ms 4-250ms
#define KEY_SHORT_TIME 3//250*4 1秒

// #define KEY_5S_LONG_TIME 20//250*4*5 5秒
// #define KEY_15S_LONG_TIME 60//250*4*15 5秒

#define KEY_0p5S_LONG_TIME 1*1
#define KEY_1S_LONG_TIME 1*BASE_TIME_1S
#define KEY_2S_LONG_TIME 7//2*BASE_TIME_1S
#define KEY_5S_LONG_TIME 5*BASE_TIME_1S
#define KEY_15S_LONG_TIME 15*BASE_TIME_1S
#endif

typedef enum
{
    KEY_STATE_NONE,
    KEY_STATE_PRESS,
    KEY_STATE_RELAESE,
} key_state_t;

typedef struct
{
    key_state_t state;
    uint16_t _timer;//250ms 那里
}key_t;

key_t key;


void key_int_handle(void)
{
    // //平时 -- 检测

    //中断 
    switch (event.intr.key)
    {
    case KEY_INT_EVENT_PRESS:
        DEBUG_LOG("\n\n--------------------\n[intr- key press]\n--------------------\n");
        delay_10us(10);
        if(is_key_press())
        {
            key.state = KEY_STATE_PRESS;
        }
        break;
    case KEY_INT_EVENT_RELEASE:
        DEBUG_LOG("\n\n--------------------\n[intr- key release]\n--------------------\n");
        delay_10us(10);

#if TODO_TEST
#else
        //休眠唤醒后会有一个中断，不处理
        if(event.sleep_wakeup_timer > 4)
#endif
        {
            if(is_key_press() == 0)
            {
                key.state = KEY_STATE_RELAESE;
            }
        }
        break;
    default:

        break;
    }
}

void key_handle(void)
{
    switch (key.state)
    {
    case KEY_STATE_NONE:
        key._timer = 0;
        break;
    case KEY_STATE_PRESS:
#if KEY_FIRST_PRESS
        if (key._timer == 0)
        {
            DEBUG_LOG("\n--------------------\n[key press 0]\n--------------------\n");
            event.key = KEY_EVENT_SHORT_PRESS;
        }
#endif
        key._timer++;
        if (key._timer == KEY_0p5S_LONG_TIME)
        {
            DEBUG_LOG("\n--------------------\n[key press 1s]\n--------------------\n");
            event.key = KEY_EVENT_PAIRE_PREPARE;
        }
        if (key._timer == KEY_2S_LONG_TIME)
        {
            DEBUG_LOG("\n--------------------\n[key press 2s]\n--------------------\n");
            event.key = KEY_EVENT_PAIRE;
        }
        if (key._timer == KEY_15S_LONG_TIME)
        {
            event.key = KEY_EVENT_RESET;
            DEBUG_LOG("\n--------------------\n[key press 15s]\n--------------------\n");
            // key.state = KEY_STATE_NONE;
        }
        if (key._timer > KEY_15S_LONG_TIME*5)//更久自动释放---太短则关盖长按会出现发送short和release//TODO
        {
            key.state = KEY_STATE_NONE;
        }
        break;

    case KEY_STATE_RELAESE:
#if KEY_FIRST_PRESS
        event.key = KEY_EVENT_RELEASE;
        key.state = KEY_STATE_NONE;
#else
        if( key._timer < KEY_SHORT_TIME)
        {
            DEBUG_LOG("\n--------------------\n[key short press]\n--------------------\n");
            event.key = KEY_EVENT_SHORT_PRESS;
            // event.key = KEY_EVENT_RESET;//test
        }
        else
        {
            DEBUG_LOG("\n--------------------\n[key release]\n--------------------\n");
            event.key = KEY_EVENT_RELEASE;
        }
        key.state = KEY_STATE_NONE;
#endif
        break;
    default:
        break;
    }
}


//---------------------------------------
uint8_t lid_delay_close_timer = 0;
uint8_t lid_delay_close_mode = 0;//1计时，2时间到，0无动作

void start_lid_delay_close_timer()
{
    // DEBUG_LOG("[start]+++++++++++\n");

#if DELAY_LID_CLOSE
    lid_delay_close_mode = 1;
    lid_delay_close_timer = 0;
#else
    lid_delay_close_mode = 0;
    event.lid_delay_close = 1;
#endif
}

void stop_lid_delay_close_timer()
{
    lid_delay_close_mode = 0;
    // DEBUG_LOG("[stop]+++++++++++\n");
}

uint8_t lid_delay_close_runing_mode()
{
    return lid_delay_close_mode;
}

void update_lid_close_delay_timer()
{
    if (lid_delay_close_mode == 1)
    {
        if (lid_delay_close_timer < 6)
        {
            lid_delay_close_timer++;
        }
        else
        {
            lid_delay_close_mode = 2;
            event.lid_delay_close = 1;
            // DEBUG_LOG("[+++++ ]+++++++++++\n");
        }
    }
}



void update_lid_close_delay_led()
{
    if (event.lid_delay_close)
    {
        led_state_handle(event);
        // DEBUG_LOG("[led]+++++++++++\n");
        event.lid_delay_close = 0;
    }
}

//---------------------------------------
void lid_int_handle(void)
{
    // DEBUG_LOG("[lid int:%d]", event.intr.lid);
    // //平时 -- 检测


    //中断 
    switch (event.intr.lid)
    {
    case LID_INT_EVENT_OPEND:
        delay_10us(10);
        if(is_lid_open())
        {
            DEBUG_LOG("\n\n--------------------\n[intr- lid open]\n--------------------\n");
            event.lid = LID_EVENT_OPEN;
        }
        break;
    case LID_INT_EVENT_CLOSE:
        delay_10us(10);
        if(is_lid_open() == 0)
        {
            DEBUG_LOG("\n\n--------------------\n[intr- lid close]\n--------------------\n");
            event.lid = LID_EVENT_CLOSE;
            // event.lid_delay_close = 1;
        }
        start_lid_delay_close_timer();
        break;
    default:

        break;
    }
}

void chg_int_handle(void)
{
    // DEBUG_LOG("[chg int:%d]", event.intr.lid);
    // //平时 -- 检测


    //中断 
    switch (event.intr.chg)
    {
    case CHG_INT_EVENT_IN:
        delay_10us(10);
        if(is_chg_in())
        {
            DEBUG_LOG("\n\n--------------------\n[intr- chg in]\n--------------------\n");
            event.chg = CHG_EVENT_IN;
        }
        break;
    case CHG_INT_EVENT_OUT:
        delay_10us(10);
        if(is_chg_in() == 0)
        {
            DEBUG_LOG("\n\n--------------------\n[intr- chg out]\n--------------------\n");
            event.chg = CHG_EVENT_OUT;
        }
        break;
    default:

        break;
    }
}

void con_int_handle(void)
{
    // DEBUG_LOG("[con int:%d]", event.intr.lid);
    // //平时 -- 检测


    //中断 
    switch (event.intr.con)
    {
    case CON_INT_EVENT_IN:
        delay_10us(10);
        if(is_con_in())
        {
            DEBUG_LOG("\n\n--------------------\n[intr- con in]\n--------------------\n");
            event.con = CON_EVENT_IN;
        }
        break;
    case CON_INT_EVENT_OUT:
        delay_10us(10);
        if(is_con_in() == 0)
        {
            DEBUG_LOG("\n\n--------------------\n[intr- con out]\n--------------------\n");
            event.con = CON_EVENT_OUT;
        }
        break;
    default:

        break;
    }
}


#if TEST_ACC_VOL
void test_acc_vol(uint8_t count)
{
    acc1_en(); // ACC1_ID0_PORT
    test_lightning_en_cmd(ACC1_ID0_PORT, ACC1_ID0_PIN, count);
    acc1_dis();
    acc2_en(); // ACC1_ID1_PORT
    test_lightning_en_cmd(ACC2_ID1_PORT, ACC2_ID1_PIN, count);
    acc2_dis();
}
#endif

#if USE_GF_P1
uint8_t is_running_acc = 0;
#endif

void lightning_cmd(void)
{
#if ACC_RECV
#if DEBUG_UART_WHEN_CON_OUT
#else
    if (is_chg_in() == 0 && is_con_in() == 0)
    {
        reset_acc_check_done();
        acc_recv_clear();//复位也会清空
        return;
    }
#endif
    if(is_acc_check_done())
    {
       return; 
    }
#if USE_GF_P1
    if(is_running_acc)//预防中断中调用
    {
        return;
    }
    is_running_acc = 1;//注意到=0时候，中间不能return
#endif
    DEBUG_LOG("[ACC]\n");

    uart_debug_close();
    // USART_DeInit(USART_debug);
    debug_uart_dis();
    // set_en_debug_uart(0);//暂时关闭uart

#if USE_ACC_INPUT
    EXTI_Disable_IMASK(ACC1_EXTI_LINE);
    EXTI_Disable_IMASK(ACC2_EXTI_LINE);
#endif


    // acc1_acc2_en();
    acc1_en();//ACC1_ID0_PORT
    acc_check_resp_pre(0);
    lightning_en_cmd(ACC1_ID0_PORT, ACC1_ID0_PIN);
    acc1_dis();
    acc2_en();//ACC1_ID1_PORT
    acc_check_resp_pre(1);
    lightning_en_cmd(ACC2_ID1_PORT, ACC2_ID1_PIN);
    acc2_dis();
    // acc1_acc2_dis();
    // DEBUG_LOG("[ACC --]\n");

    acc_check_update();
    // set_en_debug_uart(1);
    if(is_acc_forbit_debug_uart())
    {
        uart_debug_close();
        // USART_DeInit(USART_debug);
        debug_uart_dis();
    }
    else
    {
#if TEST
#else
        uart_debug_init();
        // DEBUG_LOG("\nB235 HW EVT FW ver 1.9.4 Application\n");
#if USE_GF_P1
        printf("\nB427 HW EVT FW ver 1.4.1 Application\n");//1代仓，上电复位？需要主动发送一次，cp模式下是关闭的
#else
        printf("\nB235 HW EVT FW ver 1.9.4 Application\n");//1代仓，上电复位？需要主动发送一次，cp模式下是关闭的
#endif

        DEBUG_LOG("[acc resp:%d]\n", get_acc_resp());
        // DEBUG_LOG("[acc --NONE DATA-USB]\n");
#endif
    }

#if USE_ACC_INPUT
    EXTI_ClrITPendBit(ACC1_EXTI_LINE);
    EXTI_ClrITPendBit(ACC2_EXTI_LINE);
    EXTI_Enable_IMASK(ACC1_EXTI_LINE);
    EXTI_Enable_IMASK(ACC2_EXTI_LINE);
#endif

#if USE_GF_P1
    is_running_acc = 0;
#endif

#else
    // acc1_acc2_en();
    acc1_en();//ACC1_ID0_PORT
    lightning_en_cmd(ACC1_ID0_PORT, ACC1_ID0_PIN);
    acc1_dis();
    acc2_en();//ACC1_ID1_PORT
    lightning_en_cmd(ACC2_ID1_PORT, ACC2_ID1_PIN);
    acc2_dis();
    DEBUG_LOG("[ACC --]\n");
#endif
}

void lightning_handle_update(void)
{
    static uint8_t count = 0;
    if (count++ > 1)
    {
        count = 0;
        // update_power_supply();
        if(is_case_power_supply())
        {
            lightning_cmd();
            // DEBUG_LOG("[ACC]\n");
        }
    }
}


//1s刷新
void bat_adc_check(void)
{
    uint8_t delay_count_1s = 10;

    //低电量加快检测
    if(get_case_bat_level() == BAT_EMPTY)
    {
        delay_count_1s = 5;
    }
#if TEST_BAT_DETECT
    delay_count_1s = 3;//test
#endif
    static uint8_t count = 0;
    if(++count >= delay_count_1s)
    {
        count = 0;
        timer_start_bat_adc_prechg();
    }
}


void update_power_supply(void)
{
    if (is_chg_in() || is_con_in())
    {
        set_case_power_supply(1);
    }
    else
    {
        set_case_power_supply(0);
    }
}

//---------------------------
//电池电量
#define CASE_BAT_POWER_EMPTY        5   //
#define CASE_BAT_POWER_LOW          15  // <30
#define CASE_BAT_POWER_NORMAL       90  // <90
#define CASE_BAT_POWER_FULL         95  // >95



bat_level_t convert_case_bat_level(uint8_t soc)
{
    bat_level_t level;
    if(soc > CASE_BAT_POWER_NORMAL)
        level = BAT_FULL;
    else if(soc > CASE_BAT_POWER_LOW)
        level = BAT_NORMAL;
    else if(soc > CASE_BAT_POWER_EMPTY)
        level = BAT_LOW;
    else
        level = BAT_EMPTY;

    return level;
}


//---------------------------
// uint8_t is_get_first_bat_done = 0;//


#if P2_CHECK_COUPLE_DONE
void app_reset_bud(uint8_t bud)
{
    DEBUG_LOG("[app_reset_bud]!!!!\n");
    set_boost_en(bud, 0);
    for (u8 i = 0; (i < 12); i++)
    {
        IWDG_ReloadKey();
        factory_mode_handle();
        delay_ms(25);
    }
}
#endif
//---------------------------

static uint8_t count = 0;
static uint8_t is_en_count = 0;

void auto_send_pair_start()
{
    is_en_count = 1;
}
void auto_send_pair(app_event_t _event)
{
    if (is_lid_open() && is_key_press())
    {
        if (is_en_count)
        {
            if(_event.timer_1s)
            {
                if (count++ > 5)
                {
                    count = 0;
                    app_uart_pair();
                }
            }
        }
    }
    else
    {
       is_en_count = 0; 
    }
}

#if TEST_UNCOUPLE
uint8_t test_uncouple_flag = 0;
void test_uncouple()
{
    if (test_uncouple_flag)
    {
        test_uncouple_flag = 0;
        clear_bud_mac();
    }
}
#endif

uint8_t is_key_press(void)
{
    return get_key() == 0;
}

uint8_t is_lid_open(void)
{
    return get_lid() == 1;
}

uint8_t is_con_in(void)
{
#if _TEST_6
    return 0;
#endif
    return get_con_0v();
}

uint8_t is_chg_in(void)
{
    return get_5V();
}



//---------------------------
void update_temp()
{
#if TEST_GET_TEMP_CIRCLE
    static uint8_t count = 0;
    if (count++ > 10)
    {
        count = 0;
        adc_temp();
    }
#else
    if (is_cmd_state())
    {
        adc_temp();
    }
#endif


#if COMP_ADC
    if (is_factory_state())
    {
        adc_temp();
    }
#endif
}

//---------------------------
// 扫描 input --上电/重启

uint8_t key_old = -1;
uint8_t lid_old = -1;
uint8_t con_old = -1;
uint8_t chg_old = -1;


void input_scan_init(void)
{
    key_old = is_key_press();
    lid_old = is_lid_open();
    con_old = is_con_in();
    chg_old = is_chg_in();
}

void input_scan(void)
{
    uint8_t key = is_key_press();
    if (key_old != key_old)
    {
        key_old = key;
        if (key == 1)
            event.intr.key = KEY_INT_EVENT_PRESS;
        else
            event.intr.key = KEY_INT_EVENT_RELEASE;
    }
    uint8_t lid = is_lid_open();
    if (lid_old != lid)
    {
        lid_old = lid;
        event.intr.lid = lid ? LID_INT_EVENT_OPEND : LID_INT_EVENT_CLOSE;
    }
    uint8_t con = is_con_in();
    if (con_old != con)
    {
        con_old = con;
        event.intr.con = con ? CON_INT_EVENT_IN : CON_INT_EVENT_OUT;
    }
    uint8_t chg = is_chg_in();
    if (chg_old != chg)
    {
        chg_old = chg;
        event.intr.chg = chg ? CHG_INT_EVENT_IN : CHG_INT_EVENT_OUT;
    }
}


uint8_t _cp_timer = 0;
uint8_t _en_cp = 1;
uint8_t _cp_step = 0;
uint8_t _mode = 1;

void cp_mode_handle(app_event_t _event)
{
    // if(_event.main_timer)
    // {
    //     if(_en_cp)
    //     {
    //         _cp_timer ++;
    //         if(_cp_timer > 20*4)
    //         {
    //             _en_cp = 0;
    //             DEBUG_LOG("[cp mode off]\n");
    //         }
    //     }
    //     else
    //     {
    //         _cp_timer = 100;
    //     }
    // }
    // if(is_case_open() == 0 && _en_cp == 1)
    // {
    //     if (is_case_power_supply())
    //     {
    //         if (_event.key == KEY_EVENT_PAIRE) // 切换cp
    //         {
    //             printf(VERSION_SHOW());
    //         }
    //         // if (_event.key == KEY_EVENT_RESET) // 切换cp
    //         // {
    //         //     if (_cp_step == 0)
    //         //     {
    //         //         uint8_t mode = is_cp_mode();
    //         //         if (mode)
    //         //         {
    //         //             cp_mode_set(RGB_CH_B); // 白色
    //         //         }
    //         //         else
    //         //         {
    //         //             cp_mode_set(RGB_CH_R); // 橙色 --debug
    //         //         }
    //         //         _cp_step = 1;
    //         //     }
    //         // }
    //         // if (_cp_step == 1)
    //         // {
    //         //     if (_event.key == KEY_EVENT_SHORT_PRESS) // 切换cp
    //         //     {
    //         //         _cp_step = 2;
    //         //         uint8_t mode = is_cp_mode();
    //         //         if (mode)
    //         //         {
    //         //             mode = 0;
    //         //             cp_mode_set(RGB_CH_R); // 橙色 --debug
    //         //         }
    //         //         else
    //         //         {
    //         //             mode = 1;
    //         //             cp_mode_set(RGB_CH_B); // 白色
    //         //         }
    //         //         flash_save_cp_mode(mode); // 复位起效
    //         //         printf("[cp mode:%d(reset-active)]\n", mode);
    //         //     }
    //         // }
    //     }
    // }
    if(is_case_open())
    {
        if (_event.key == KEY_EVENT_PAIRE) 
        {
            //-----------------
            // 切换 单步调试
            //-----------------
#if DEBUG_MODE_KEEP
#else
            _mode = 1;
            if(_mode == 0 || _mode == 1)
            {
                flash_save_cp_mode(_mode);//复位起效
                DEBUG_LOG("[cp mode:%d(reset-active)-]\n", _mode); 
            }
            if(_mode == 2)
            {
                clear_bud_mac();
            }
            if(_mode == 3)
            {
                app_uart_couple();
            }
#endif
        }
    }
}

uint16_t chg_adc = 0;
uint16_t is_chg_adc_5v()
{
#if USE_CHG_ADC

    if (chg_adc > 4000 && chg_adc < 6000)
        return 1;
    else
        return 0;
#else
    return 1;
#endif
}



uint16_t get_chg_adc_buff()
{
    return chg_adc;
}




void set_debug_io()
{
    GPIO_InitType GPIO_InitStructure;
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin = TRI_UART1_TX_PIN; // 串口TRI
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Analog;
    GPIO_InitPeripheral(TRI_UART1_TX_PORT, &GPIO_InitStructure);

    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin = TRI_UART1_RX_PIN; // 串口TRI
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Analog;
    GPIO_InitPeripheral(TRI_UART1_RX_PORT, &GPIO_InitStructure);
}

void update_chg_adc()
{
    if(is_chg_in())
    {
        // if(is_chg_adc_5v()==0)//没有高电压时候，读一次
        {
            adc_init();//800ua
            chg_adc = get_chg_adc_vol();
            DEBUG_LOG("[chg=%d]\n",chg_adc);

            if(chg_adc <= 4500)
            {
                reset_acc_check_done();
            }
            
            Reference_Voltage_Switch(ADC_REFENCE_Volt_VREF);//降低功耗
            adc_deinit();    
        }
    }
    else
        chg_adc = 0;
}

uint8_t _is_wait_chg_adv ;
uint8_t is_wait_chg_adc()
{
   return _is_wait_chg_adv == 1;
}


#if WAIT_5V
uint8_t _is_waiting_5v = 0;
#endif
uint8_t is_waiting_5v()
{
    return _is_waiting_5v;
}


//注意：使用了adcDeint
void wait_chg_adc_5V()
{
#if 1
    if (is_con_in())//休眠唤醒后
#else
    if (is_chg_in())
#endif
    {
        uint8_t diff = 0;
        uint16_t chg_adc_old = 0;
        uint8_t count = 15;
        uint8_t count_1 = 100;
        _is_waiting_5v = 1;
        adc_init(); // 800ua
        while (--count)
        {
            if (--count_1 == 0)
                break;

            lightning_cmd();
            factory_mode_handle();
            delay_ms(10);
            if (chg_adc_old < chg_adc)
            {
                chg_adc_old = chg_adc + 10;
                count = 10; // 有变化，重置次数
            }
            chg_adc = get_chg_adc_vol();
            DEBUG_LOG("[chg-1=%d(%d)]\n", chg_adc, count);
            if (chg_adc > 4500)
            {
#if TEST_ACC_VOL
                test_acc_vol(2);
#endif
                break;
            }
        }
        if(count == 0)
            reset_acc_check_done();

// #if SUPPORT_C
//         if(count == 0)
//         {
//             set_debug_io();
//         }

//         count = 10;
//         while (--count)
//         {
//             lightning_cmd();
//             delay_ms(10);
//             chg_adc = get_chg_adc_vol();
//             // DEBUG_LOG("[chg-2=%d]\n", chg_adc);
//             if(chg_adc > 4500)
//                 break;
//         }

//         if(count == 0)
//         {
//             uart_debug_init();
//         }
// #endif
        _is_wait_chg_adv = 1;
        Reference_Voltage_Switch(ADC_REFENCE_Volt_VREF); // 降低功耗
        adc_deinit();
    }
    else
        chg_adc = 0; 
#if WAIT_5V
    _is_waiting_5v = 0;
#endif
}

uint16_t get_chg_adc()
{
    return chg_adc;
}

//---------------------------
//充满：高电平
//充电：连续1/2次的高或低，
//故障：连续高/低 超过3
//无：连续低

//开临时的timer检测


// void factory_mode_handle(void)
// {
//     uint16_t rx_len;
//     uint8_t buffer[20];

//     rx_len = uart_debug_receive_timeout(buffer, sizeof(buffer), 0);
//     if(rx_len)
//     {
//         uart_debug_send(buffer,rx_len);


//     }
// }

#define TEST_OUT_IO(x)\
{\
    uint8_t data = 0;\
    uint8_t io;\
    _set_gpio(x##_PORT, x##_PIN, data);\
    io = gpio_read(x##_PORT, x##_PIN);\
        DEBUG_LOG("["#x":on %s]\n", data == io?"OK":"Err");\
    _set_gpio(x##_PORT, x##_PIN, data);\
    io = gpio_read(x##_PORT, x##_PIN);\
        DEBUG_LOG("["#x":off %s]\n", data == io?"OK":"Err");\
}



//void test_io(void)
//{
//    set_ad_battery_div_en(1);
//    

//    TEST_OUT_IO(AD_BATTERY_DIV_EN)
//    //uint8_t io = gpio_read(AD_BATTERY_DIV_EN_PORT, AD_BATTERY_DIV_EN_PIN);
//    TEST_OUT_IO(BOOST_EN_LEFT)
//    TEST_OUT_IO(BOOST_EN_RIGHT)
//    TEST_OUT_IO(BOOST_EN)
//    TEST_OUT_IO(BUD_EN_LEFT_RIGHT)
//    TEST_OUT_IO(DEAD_CASE_L)
//    TEST_OUT_IO(IO_CRICKET)
//    
//    // set_ad_battery_div_en(0);
//    // set_boost_en(BUD_ID_LFET,1);
//    // set_boost_en(BUD_ID_LFET,0);
//    // set_boost_en(BUD_ID_RIGHT,1);
//    // set_boost_en(BUD_ID_RIGHT,0);
//    // set_boost(1);
//    // set_boost(0);
//    // set_bud_en_left_right(1);
//    // set_bud_en_left_right(0);
//    // set_ldo(1);
//    // set_ldo(0);
//    // set_io_cricket(1);
//    // set_io_cricket(0);
//}


// void update_soc_change()
// {
//     if(event.soc_change)
//     {
//         led_state_handle(event);
//         event.soc_change = 0;
//     }
// }


#if USE_GF_P1
uint8_t is_wire_less_charge_mode = 0;
uint8_t get_wire_less_charge_mode()
{
    return is_wire_less_charge_mode;    
}

uint8_t set_wire_less_charge_mode(uint8_t mdoe)
{
    is_wire_less_charge_mode = mdoe;    
}
#endif

