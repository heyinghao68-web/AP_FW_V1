#include "app_comm.h"




//---------------------------
//升级处理
// uint8_t is_bud_updating = 0;
// uint8_t is_bud_updating_old = 0;
// uint16_t bud_update_step = 0;

// uint8_t bud_update_is_updating()
// {
//     return is_bud_updating;
// }


uint8_t is_ver_data_avilable (uint8_t *data)
{
    return data[0] || data[1] || data[2];
}



ver_compare_t ver_compare = VER_NONE;

// uint8_t is_ver_left_new()
// {
//     return ver_compare == VER_LEFT_NEW;
// }


ver_compare_t get_ver_compare()
{
    return ver_compare;
}

#if TEST_VER
ver_compare_t comp = VER_LEFT_NEW;
void set_test_same()
{
    comp = FW_VER_SAME;
}
#endif
uint8_t get_pending(uint8_t bud_id);


// 主版本一样，有pending，升级
// 主版本不一样，没有pneding，升级
ver_compare_t bud_lr_ver_compare()
{
#if TEST_VER
    return comp;
#endif
    if (is_ver_data_avilable(&bsys_l.fv[0]) && //主版本有效
        is_ver_data_avilable(&bsys_r.fv[0]))
    {

        for (uint8_t i = 0; i < 3; i++)
        {
#if DFU_TO_LOW
            int16_t c = (int16_t)bsys_r.fv[i] - (int16_t)bsys_l.fv[i];
#else
            int16_t c = (int16_t)bsys_l.fv[i] - (int16_t)bsys_r.fv[i];
#endif
            if (c != 0)//主版本不同
            {
                if (get_pending(BUD_ID_LFET) || get_pending(BUD_ID_RIGHT))//有pending
                {
                    return FW_VER_WAIT_TRANS; // 升级完后，等待切换
                }
            }

            if (c > 0)
            {
                return VER_LEFT_NEW;
            }
            if (c < 0)
            {
                return VER_RIGHT_NEW;
            }
        }

        //主版本一样，有pending，是蓝牙升级
        if (get_pending(BUD_ID_LFET))//有pending
        {
            if (get_pending(BUD_ID_RIGHT) == 0)
            {
                return VER_LEFT_NEW;
            }
            else
            {
                return VER_LEFT_RIGHT_NEW;//需要自动切
            }
        }
        else if (get_pending(BUD_ID_RIGHT))
        {
            if (get_pending(BUD_ID_LFET) == 0)
            {
                return VER_RIGHT_NEW;
            }
        }
        return FW_VER_SAME;
    }
    return VER_NONE;
}

void bud_connect_handle(uint8_t bud)
{
    static uint8_t is_in_box_old[2];
    uint8_t is_in_box = app_bud_is_inbox(bud);
    if(is_in_box)
    {
        if(is_in_box_old[bud] == 0)
        {
            app_uart_send_one_cmd(bud, cmd_64_case_ver);

            //如果pending有版本，发送apply
            bsys_t *p_bsys = (bud == BUD_ID_LFET) ? &bsys_l : &bsys_r;
            if (is_ver_data_avilable(&p_bsys->fu[0]))
            {
                DEBUG_LOG("[DFU apply %s]\n",  bud == BUD_ID_LFET ? "LFET" : "RIGHT");
                app_uart_send_one_cmd(bud, cmd_56_case_lid);
                app_uart_send_one_cmd(bud, cmd_D0);
                //
                // set_cmd_58_send_len(0x26);
                // app_uart_send_one_cmd(bud, cmd_58);//test
                // app_uart_send_one_cmd(bud, cmd_58);//test
                // set_cmd_58_send_len(0x0F);//test
                // app_uart_send_one_cmd(bud, cmd_58);//test
                // app_uart_send_one_cmd(bud, cmd_58);//test
                app_uart_send_one_cmd(bud, cmd_5C_reset);
            }
        }
    }
    else
    {
        // 清除旧的信息
        clear_bud_info_flag(bud);
    }
    is_in_box_old[bud] = is_in_box;
}


uint16_t update_try_cnt = 0;//升级尝试次数
uint8_t update_try_timer = 0;//

//1: 10us
//0: 2ms
uint8_t is_cmd_delay_short()
{
#if CMD_DELAY_SHORT
    if ((update_try_cnt & 1) == 0)
#else    
    if ((update_try_cnt & 1) == 1)
#endif
    {
        return 1;
    }
    return 0;
}


uint16_t is_ver_diff = 0;




//--------------------------------------------------------------------------------------------------------
#if DFU_NO_LIMIT
uint8_t is_en_dfu = 0;
uint8_t dfu_step = 0;
uint32_t dfu_cmd_timeout_count = 0;
uint16_t dfu_cmd_try_count = 0;
uint32_t dfu_cmd_count = 0;

uint8_t is_pending[2]={0,0};

uint8_t get_pending(uint8_t bud_id)
{
    return is_pending[bud_id];
}

void update_pending()
{
    is_pending[BUD_ID_LFET] = is_ver_data_avilable(&bsys_l.fu[0]); // pending版本
    is_pending[BUD_ID_RIGHT] = is_ver_data_avilable(&bsys_r.fu[0]);
}

#if TEST_VER
uint8_t is_pending_1 = 0;
void set_pending_test(uint8_t on)
{
    is_pending_1 = on;
}
#endif

uint8_t app_bud_update_ver()
{
    //同时在盒才更新升级状态
    if (bud_uart_is_connect(BUD_ID_LFET) && bud_uart_is_connect(BUD_ID_RIGHT))
    {
        if (bud_update_get_ver_flag(BUD_ID_LFET) && bud_update_get_ver_flag(BUD_ID_RIGHT))
        {
            // 版本非0
            if (is_ver_data_avilable(&bsys_l.fv[0]) &&
                is_ver_data_avilable(&bsys_r.fv[0]))
            {
                update_pending();

                ver_compare = bud_lr_ver_compare();
#if TEST_VER_NEW
                ver_compare = VER_LEFT_NEW;
                is_pending[BUD_ID_LFET] = 1;
#endif

#if TEST_VER
                is_pending[BUD_ID_LFET] = is_pending_1;
                is_pending[BUD_ID_RIGHT] = is_pending_1;
#endif
                // 有pending，不升级，升级完成后会出现pend
                // if (is_pending[BUD_ID_LFET] == 0 && is_pending[BUD_ID_RIGHT] == 0) 
                {    

                    // ver_compare = bud_lr_ver_compare();
                    // 版本不同
                    if (ver_compare == VER_LEFT_NEW ||
                        ver_compare == VER_RIGHT_NEW)
                    {
                        if(is_en_dfu == 0)
                        {
                            dfu_step = 1;
                            DEBUG_LOG("[DFU -%s is new]\n",ver_compare == VER_LEFT_NEW?"left":"right");
                        }
                        is_en_dfu = 1;

                        return 1;
                    }
                    else
                    {
                        if(is_en_dfu == 1)
                        {
                            event.dfu_ver_diff = 2;
                            led_state_handle(event);
                            event.dfu_ver_diff = 0;
                        }
                        is_en_dfu = 0;
                    }
                }
            }
        }
    }

    if(app_bud_is_inbox(BUD_ID_LFET)==0 || app_bud_is_inbox(BUD_ID_RIGHT)==0)
    {
    //     is_en_dfu = 0;
        ver_compare = VER_NONE;
    }
    return 0;
}

uint8_t is_in_dfu()
{
    return is_en_dfu;
}

// uint8_t dfu_timeout_out_count;

typedef enum
{
    DFU_MODE_NONE,
    DFU_MODE_OPEN,
    DFU_MODE_OPEN_DONE,
    DFU_MODE_CLOSE,
    DFU_MODE_CLOSE_DONE,
    DFU_MODE_CHG_EVENT,//尾插插入，充电信号
    DFU_MODE_TIMEOUT,//定时
    // DFU_MODE_KEY,
    // DFU_MODE_KEY_DONE,
    DFU_MODE_CP_CT,
}DFU_MODE_T;
DFU_MODE_T dfu_run_mode = DFU_MODE_NONE;


void dfu_open_done()
{
    if(is_in_dfu())
    {
        if(dfu_run_mode == DFU_MODE_OPEN || dfu_run_mode == DFU_MODE_CLOSE)
            dfu_run_mode = DFU_MODE_OPEN_DONE;
    }
}

void dfu_close_done()
{
    if(is_in_dfu())
    {
        if(dfu_run_mode == DFU_MODE_OPEN || dfu_run_mode == DFU_MODE_CLOSE)
            dfu_run_mode = DFU_MODE_CLOSE_DONE;
    }
}

void dfu_timeout_done()
{
    if(is_in_dfu())
    {
        if (dfu_run_mode == DFU_MODE_TIMEOUT)
            dfu_run_mode = DFU_MODE_NONE;
    }
}

void dfu_charge_event()
{
    if(is_in_dfu())
    {
        if (event.charge == CHARGE_EVENT_CHARGING ||
            event.charge == CHARGE_EVENT_PRE_CHARGING ||
            event.charge == CHARGE_EVENT_FULL ||
            event.charge == CHARGE_EVENT_ERR)
        {
            DEBUG_LOG("[DFU charge]\n");
            event.dfu_cp_timer = 0;
            dfu_run_mode = DFU_MODE_CHG_EVENT;
        }
    }
}

void dfu_count_timer_update()
{
    if (is_in_dfu())
    {
        event.dfu_cp_timeout++;
        if (event.dfu_cp_timeout > 200)
        {
            event.dfu_cp_timeout = 200;
        }
    }
}

uint8_t is_test_dfu = 0;

void set_test_dfu()
{
    is_test_dfu = 1;
}



void set_roles_in_dfu()
{
    uint8_t bud_to_upgrate = 0xff;
    uint8_t bud_new = 0xff;
    ver_compare_t ver = get_ver_compare();
    switch (ver)
    {
    case VER_LEFT_NEW:
        bud_to_upgrate = BUD_ID_RIGHT;
        break;

    case VER_RIGHT_NEW:
        bud_to_upgrate = BUD_ID_LFET;
        break;
    }

    // 设置更新者为从机
    if (bud_to_upgrate != 0xff)
    {
        bud_new = bud_to_upgrate == BUD_ID_LFET ? BUD_ID_RIGHT : BUD_ID_LFET;
        DEBUG_LOG("[dfu sec:%s]\n", bud_to_upgrate == BUD_ID_LFET ? "L" : "R");
        set_role(bud_to_upgrate, 0);
        app_uart_send_one_cmd_1(bud_to_upgrate, cmd_5A_set_role);
        set_role(bud_new, 1);
        app_uart_send_one_cmd_1(bud_new, cmd_5A_set_role);
    }
}

uint8_t show_info_count = 0;

void app_dfu_run(void)
{
    //耳机在盒--通讯正常--更新版本--版本不一样
    //进入升级模式--开始--升级中--升级完成
    //耳机离开--退出升级
    app_bud_update_ver();

    
    set_bud_recv_time(10); // 修改接收时间
        
    if(is_in_dfu() == 0)
        return;

    if(event.dfu_cp_timeout > 12)
    {
        dfu_step = 1;
        is_en_dfu = 0;
        event.dfu_cp_timeout = 0;
        event.dfu_ver_diff = 2;
        led_state_handle(event);
        event.dfu_ver_diff = 0;
        set_bud_recv_time(10); // 修改接收时间
        return;
    }    
    if (bud_uart_is_connect(BUD_ID_LFET) == 0 || bud_uart_is_connect(BUD_ID_RIGHT) == 0)
    {
        app_uart_send_one_cmd_LR(cmd_56_case_lid);
        return;
    }
    set_bud_recv_time(3);//修改接收时间

REPEAT_DFU:
    switch (dfu_step)
    {
    case 1:
        // set_roles_in_dfu();
        delay_ms(10);
        event.dfu_ver_diff = 1;
        led_state_handle(event);
        event.dfu_ver_diff = 0;
        
        dfu_cmd_timeout_count = 0;

        set_bud_recv_time(3);//修改接收时间
        set_dfu_trans_num(0);
        dfu_run_mode = DFU_MODE_NONE;
        event.dfu_done = 0;
#if SUPPORT_P2_DFU && SUPPORT_P2
        if (is_using_p2())
            app_uart_send_one_cmd_LR(cmd_10);
        else
            app_uart_send_one_cmd_LR(cmd_DA);

#else
        app_uart_send_one_cmd_LR(cmd_DA);
#endif
        delay_ms(10);
        dfu_step = 2;
        dfu_cmd_try_count++;
        dfu_cmd_count = 0;
        if(dfu_cmd_try_count > 500)
        {
            
        }
#if RESEND_DFU_CMD
        if (is_bud_gen1())
        {
            bud_set_addr_last(0);
            bud_set_send_addr_last(0);
        }
#endif
        show_info_count = 0;
        break;

    case 2:
#if SUPPORT_P2_DFU && SUPPORT_P2
        if (is_using_p2())
            app_uart_send_one_cmd_LR(cmd_12);
        else
            app_uart_send_one_cmd_LR(cmd_D8);
#else
        app_uart_send_one_cmd_LR(cmd_D8);
#endif
// #if DELAY_WHEN_CP_DFU
//         if (is_cmd_state())
//         {
//             if (is_lid_open())
//             {
//                 delay_ms(50);
//             }
//             else
//             {
//                 delay_ms(20);
//             }
//         }
// #endif

        if (event.dfu_get_vaild)
        {
            event.dfu_get_vaild = 0;
            dfu_cmd_timeout_count = 0;
            event.dfu_cp_timeout = 0;
        }
        if (event.dfu_done == 1)
        {
            event.dfu_done = 0;
            dfu_step = 3;
            DEBUG_LOG("[DFU step 3(done)]\n");
            goto REPEAT_DFU;//运行步骤3
        }
        dfu_cmd_count++;
        dfu_cmd_timeout_count++;
        uint32_t count = 100;

// #if BUD_CHECK_BY_ADC
//         boost_en_LR_handle();
// #else
//         app_buds_in_box_handle(); // 耳机在盒检测
// #endif
        if(is_cmd_state())
            count = 30;//cp模式下减少重试，避免卡顿  D8指令重试
        // if (bud_uart_is_connect(BUD_ID_LFET) == 0 || bud_uart_is_connect(BUD_ID_RIGHT) == 0)
        // {
        //     count = 10;
        // }

        uint32_t count1 = 30;
        if(is_bud_gen1())
        {
            count1 = 200;
            if (bud_uart_is_connect(BUD_ID_LFET) == 0 || bud_uart_is_connect(BUD_ID_RIGHT) == 0) // 拿出耳机
            {
                count1 = 30;
            }
        }
        if (dfu_cmd_timeout_count >= count1)
        {
            if (is_bud_gen1())
            {
                app_case_bud_err_check(); // 检测和复位耳机
            }
#if RESEND_DFU_CMD
            if (is_bud_gen1())
            // if (cmd_timeout_count == 100)
            {
                if (bud_get_addr_last())
                {
                    // set_boost(0);
                    // delay_ms(500);
                    // set_boost(1);
                    // set_boost_en(BUD_ID_LFET, 1);
                    // set_boost_en(BUD_ID_RIGHT, 1);
                    // delay_ms(500);

                    bud_set_send_addr_last(1);
                }
            }
#endif
            if (bud_uart_is_connect(BUD_ID_LFET) == 0 || bud_uart_is_connect(BUD_ID_RIGHT) == 0)//拿出耳机
            {
                // count = 10;
                // app_uart_send_one_cmd_LR(cmd_54_bat);
                set_bud_recv_time(10); // 修改接收时间
                app_uart_send_one_cmd_LR(cmd_54_bat);
                app_uart_send_one_cmd_LR(cmd_56_case_lid);
                set_bud_recv_time(3); // 修改接收时间
                app_bud_update_ver();
                if (is_in_dfu() == 0)//放入新同版耳机，退出
                {
                    dfu_step = 1;
                    return;
                }

                event.dfu_cp_timer = 0;
                dfu_run_mode = DFU_MODE_TIMEOUT;
            }
        }

// #if _FIX_BUG_1
//         count = 800;
//         delay_ms(5);
// #endif
        if(is_bud_gen1())
        {
            count = 800;
            delay_ms(5);//1代需要延时
        }
        if (dfu_cmd_timeout_count > count)
        {
            dfu_step = 1;
            set_bud_recv_time(10); // 修改接收时间
            app_uart_send_one_cmd_LR(cmd_54_bat);
            app_uart_send_one_cmd_LR(cmd_56_case_lid);
            app_uart_send_one_cmd_LR(cmd_5C_reset);
            app_case_bud_err_check(); // 检测和复位耳机
            if (update_try_cnt % 10 == 1)
            {
                set_boost(0);
                delay_ms(500);
                set_boost(1);
                set_boost_en(BUD_ID_LFET, 1);
                set_boost_en(BUD_ID_RIGHT, 1);
                delay_ms(500);
            }
            app_uart_ping();
            DEBUG_LOG("[DFU timeout !]\n");
            break;
        }

#if DEBUG_CP_DFU
        if (is_test_dfu)
        {
            static uint16_t dfu_cmd_count_old = 0;
            if (dfu_cmd_count_old != (dfu_cmd_count / 100))
            {
                dfu_cmd_count_old = dfu_cmd_count / 100;
                DEBUG_LOG_CP("[DFU count----:% 6d (try:%2d-%d)]\n", dfu_cmd_count, dfu_cmd_timeout_count, dfu_cmd_try_count);
            }
        }
#else
        DEBUG_LOG("[DFU count:% 6d (try:%2d-%d)]\n", dfu_cmd_count, dfu_cmd_timeout_count, dfu_cmd_try_count);
#endif
        break;
        
     case 3:
#if SUPPORT_P2_DFU && SUPPORT_P2
         if (is_using_p2())
             app_uart_send_one_cmd_LR(cmd_10);
         else
             app_uart_send_one_cmd_LR(cmd_DA);
#else
         app_uart_send_one_cmd_LR(cmd_DA);
#endif
         app_uart_send_one_cmd_LR(cmd_64_case_ver);
         app_uart_send_one_cmd_LR(cmd_56_case_lid);
         if (is_bud_gen1() == 0)
         {
             // app_uart_send_one_cmd_LR(cmd_D0);

             uint8_t bud_to_upgrate = 0xff;
             if ((bud_info[BUD_ID_LFET][BUD_FLAG_B1_POS] & BUD_FLAG_B1_MASTER) == 0)
             {
                 bud_to_upgrate = BUD_ID_LFET;
             }
             else if ((bud_info[BUD_ID_RIGHT][BUD_FLAG_B1_POS] & BUD_FLAG_B1_MASTER) == 0)
             {
                 bud_to_upgrate = BUD_ID_RIGHT;
             }
             // app_uart_send_one_cmd_1(bud_to_upgrate, cmd_D0);

             if (bud_to_upgrate != 0xff)
             {
                 DEBUG_LOG("[dfu - -sec:%s]\n", bud_to_upgrate == BUD_ID_LFET ? "L" : "R");
                 app_uart_send_one_cmd_1(bud_to_upgrate, cmd_D0);
                 delay_ms(50); //

                 DEBUG_LOG("[dfu reset]\n");
                 {
                     set_boost_en(bud_to_upgrate, 0);
                     // set_boost_en(BUD_ID_RIGHT, 0);
                     delay_ms(1000); //
                     set_boost_en(bud_to_upgrate, 1);
                     // set_boost_en(BUD_ID_RIGHT, 1);
                     delay_ms(200); //
                     app_uart_send_one_cmd_LR(cmd_54_bat);
                     app_uart_send_one_cmd_LR(cmd_56_case_lid);
                 }
             }
             else
             {
                 app_uart_send_one_cmd_LR(cmd_D0);
             }
         }
         DEBUG_LOG("[DFU ok]\n");
         dfu_step = 4;

         app_uart_send_one_cmd_LR(cmd_54_bat);
         app_uart_send_one_cmd_LR(cmd_56_case_lid);
         event.dfu_cp_timer = 0;
         dfu_run_mode = DFU_MODE_TIMEOUT;

         break;

     default:
         break;
     }
     IWDG_ReloadKey();

     if (dfu_step == 2)
     {
         if (event.intr.lid == LID_INT_EVENT_OPEND)
         {
             dfu_run_mode = DFU_MODE_OPEN;
         }
         if (event.intr.lid == LID_INT_EVENT_CLOSE)
         {
             dfu_run_mode = DFU_MODE_CLOSE;
         }

            //  factory_mode_handle();
         if (event.intr.recv_debug_uart)
         {
             // event.intr.recv_debug_uart = 0;
             // event.dfu_cp_timer = 0;
             // if(event.dfu_cp_intr_timer >= 2)
             // {
             // if(dfu_run_mode != DFU_MODE_CP_CT)
             // {
             //     dfu_run_mode = DFU_MODE_CP_CT;
             // }
#if CMD_DISCONN_TIMEOUT
             //  cmd_disconn_update_all();
             cmd_disconn_factory_mode_handle();
#else
             factory_mode_handle();
#endif
             // reset_cmd_state();
             // }

             if (is_factory_state())
             {
                 dfu_run_mode = DFU_MODE_CP_CT;
             }
         }
         if (dfu_run_mode == DFU_MODE_CP_CT)
         {
             if (is_factory_state() == 0)
             {
                 dfu_run_mode = DFU_MODE_NONE;
             }
         }

         // 尾插中断
         if (event.intr.chg == CHG_INT_EVENT_IN || event.intr.con == CON_INT_EVENT_IN)
         {
             DEBUG_LOG("[DFU chg in]\n");
             set_boost(0);
             lightning_cmd();
             wait_chg_adc_5V();
             // lightning_cmd();
             event.dfu_cp_timer = 0;
             dfu_run_mode = DFU_MODE_CHG_EVENT;
         }

         if (is_chg_in())
         {
#if DEBUG_NO_CP_MODE//调试时候，不用开启

#else
            lightning_cmd();
#endif
        }

        // if (event.charge == CHARGE_EVENT_CHARGING ||
        //     event.charge == CHARGE_EVENT_PRE_CHARGING ||
        //     event.charge == CHARGE_EVENT_FULL)
        // {
        //     DEBUG_LOG("[DFU charge]\n");
        //     event.dfu_cp_timer = 0;
        //     dfu_run_mode = DFU_MODE_CHG_EVENT;
        // }
        
        // if (event.intr.gp0)
        // {
        //     DEBUG_LOG("[DFU gp0]\n");
        //     event.dfu_cp_timer = 0;
        //     dfu_run_mode = DFU_MODE_CHG_EVENT;
        // }

        if(dfu_run_mode == DFU_MODE_CHG_EVENT)
        {
            if(event.dfu_cp_timer >= 6)
            {
                dfu_run_mode = DFU_MODE_NONE;
            }
        }
        if (dfu_run_mode == DFU_MODE_NONE)
        {
            uint16_t quit_count = 4*60;
            
            if(is_bud_gen1() && is_lid_open())
            {
                if(show_info_count < 10)
                {
                    quit_count = 4 * 10;
                }
                else
                {
                    show_info_count++;
                }
            }
#if TEST_VER
            quit_count = 4 * 8;//加速退出
            if(event.dfu_cp_timer >= 4*8)
            {
                event.dfu_done = 1;
                set_pending_test(1);
                // set_test_same();
            }
#endif
            if(event.dfu_cp_timer >= quit_count)//60s退出一次 //dfu_cp_timer不超过255
            {
                event.dfu_cp_timer = 0;
                app_uart_send_one_cmd_LR(cmd_54_bat);
                app_uart_send_one_cmd_LR(cmd_56_case_lid);
                dfu_run_mode = DFU_MODE_TIMEOUT;
            }
        }

        if (dfu_run_mode == DFU_MODE_TIMEOUT)
        {
            if(event.dfu_cp_timer >= 4)
            {
                DEBUG_LOG("[DFU timeout done]\n");
                dfu_run_mode = DFU_MODE_NONE;
            }
        }

        if(dfu_run_mode == DFU_MODE_OPEN_DONE)
        {
            dfu_run_mode = DFU_MODE_NONE;
        }
        if(dfu_run_mode == DFU_MODE_CLOSE_DONE)
        {
            dfu_run_mode = DFU_MODE_NONE;
        }
        if (dfu_run_mode == DFU_MODE_NONE)
        {
            goto REPEAT_DFU;
        }
    }
    set_bud_recv_time(10); // 修改接收时间
}

#endif


uint8_t is_bud_ver_diff()
{
#if DFU_NO_LIMIT
    return is_in_dfu();
#endif

    return is_ver_diff;
}


//---------------------------





