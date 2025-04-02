
#include "app_includes.h"

uint8_t case_cnt = 0;
case_charger_t case_chg = {0};


// #if 1   //电池：502035-300
// const uint16_t soc_charge[CASE_SOC_ARRAY_SIZE]= {
// 3576,3612,3629,3639,3652,3664,3676,3691,3705,3722,
// 3736,3754,3770,3785,3802,3816,3832,3843,3855,3865,
// 3874,3881,3888,3895,3900,3906,3911,3917,3921,3926,
// 3930,3935,3939,3943,3948,3952,3955,3959,3963,3967,
// 3971,3975,3978,3983,3986,3990,3995,3999,4003,4008,
// 4013,4018,4023,4029,4035,4042,4048,4055,4062,4069,
// 4076,4083,4090,4096,4102,4107,4112,4117,4121,4125,
// 4129,4134,4137,4141,4145,4149,4153,4157,4162,4166,
// 4171,4176,4180,4186,4191,4197,4197,4197,4197,4197,
// 4197,4197,4197,4197,4197,4197,4197,4197,4197,4197,
// };

#if USE_400MAH_HI
#if (DISSCHARGE_400MAH_4350_MODE_1==1)
const uint16_t soc_discharge[CASE_SOC_ARRAY_SIZE] = {   //修改时间11.6号，修改点：将电压值抬高，避免低电量出现通讯异常
3400,3409,3418,3427,3436,3445,3454,3463,3472,3481,
3490,3498,3518,3536,3556,3574,3593,3614,3632,3650,
3666,3681,3693,3704,3715,3724,3734,3742,3750,3757,
3763,3770,3776,3783,3788,3794,3799,3805,3810,3814,
3819,3824,3828,3832,3836,3841,3845,3849,3853,3857,
3861,3866,3869,3873,3876,3881,3884,3888,3893,3896,
3900,3904,3908,3912,3916,3921,3925,3931,3936,3942,
3949,3953,3962,3969,3976,3983,3990,3997,4004,4011,
4017,4024,4028,4034,4039,4043,4049,4054,4059,4063,
4069,4075,4081,4089,4098,4109,4122,4139,4156,4200,
};
#elif (DISSCHARGE_400MAH_4350_MODE_1==2)
const uint16_t soc_discharge[CASE_SOC_ARRAY_SIZE] = {   //修正曲线
3399, 3471, 3480, 3528, 3549, 3573, 3587, 3595, 3608, 3616,
3620, 3624, 3632, 3636, 3642, 3648, 3651, 3655, 3658, 3661,
3668, 3675, 3680, 3682, 3684, 3686, 3689, 3692, 3694, 3697,
3699, 3702, 3707, 3710, 3714, 3718, 3722, 3726, 3732, 3737,
3742, 3749, 3755, 3764, 3772, 3780, 3791, 3796, 3800, 3804,
3808, 3812, 3817, 3820, 3829, 3837, 3843, 3851, 3859, 3865,
3872, 3886, 3888, 3900, 3908, 3915, 3920, 3925, 3939, 3947,
3957, 3970, 3986, 3994, 4005, 4011, 4019, 4035, 4041, 4056,
4062, 4070, 4088, 4097, 4103, 4114, 4129, 4135, 4150, 4158,
4170, 4182, 4191, 4197, 4204, 4209, 4214, 4218, 4221, 4225
};

#else
const uint16_t soc_discharge[CASE_SOC_ARRAY_SIZE] = {   //修改时间11.6号，修改点：将电压值抬高，避免低电量出现通讯异常
3400,3409,3418,3427,3436,3445,3454,3463,3472,3481,
3489,3509,3527,3547,3565,3584,3605,3623,3641,3657,
3672,3684,3695,3706,3715,3725,3733,3741,3748,3754,
3761,3767,3774,3779,3785,3790,3796,3801,3805,3810,
3815,3819,3823,3827,3832,3836,3840,3844,3848,3852,
3857,3860,3864,3867,3872,3875,3879,3884,3887,3891,
3895,3899,3903,3907,3912,3916,3922,3927,3933,3940,
3944,3953,3960,3967,3974,3981,3988,3995,4002,4008,
4015,4019,4025,4030,4034,4040,4045,4050,4054,4060,
4066,4072,4080,4089,4100,4113,4130,4147,4174,4209,
};
#endif



// const uint16_t soc_discharge[CASE_SOC_ARRAY_SIZE] = {
// 3300,3323,3347,3370,3382,3392,3413,3434,3452,3472,
// 3489,3509,3527,3547,3565,3584,3605,3623,3641,3657,
// 3672,3684,3695,3706,3715,3725,3733,3741,3748,3754,
// 3761,3767,3774,3779,3785,3790,3796,3801,3805,3810,
// 3815,3819,3823,3827,3832,3836,3840,3844,3848,3852,
// 3857,3860,3864,3867,3872,3875,3879,3884,3887,3891,
// 3895,3899,3903,3907,3912,3916,3922,3927,3933,3940,
// 3944,3953,3960,3967,3974,3981,3988,3995,4002,4008,
// 4015,4019,4025,4030,4034,4040,4045,4050,4054,4060,
// 4066,4072,4080,4089,4100,4113,4130,4147,4174,4209,
// };

//400mah
//const uint16_t soc_charge[CASE_SOC_ARRAY_SIZE]= {
//3513,3529,3542,3555,3567,3580,3592,3606,3617,3629,
//3639,3649,3658,3667,3676,3683,3688,3694,3699,3705,
//3710,3715,3720,3724,3729,3735,3742,3746,3753,3757,
//3764,3770,3775,3782,3787,3793,3800,3806,3812,3820,
//3827,3836,3844,3853,3861,3871,3881,3892,3903,3914,
//3926,3937,3949,3962,3973,3984,3995,4006,4014,4024,
//4034,4042,4052,4061,4068,4076,4085,4094,4101,4108,
//4117,4125,4134,4144,4153,4164,4175,4188,4201,4213,
//4226,4238,4249,4261,4271,4282,4292,4301,4312,4322,
//4333,4343,4349,4349,4349,4349,4349,4349,4349,4349,
//};
const uint16_t soc_charge[CASE_SOC_ARRAY_SIZE]= {
// 3513,3515,3517,3519,3521,3523,3525,3527,3529,3533,
// 3538,3543,3548,3553,3559,3568,3576,3584,3590,3600,
// 3609,3618,3629,3638,3646,3654,3662,3670,3678,3686,
// 3696,3704,3712,3720,3728,3736,3744,3752,3760,3768,
// 3776,3784,3792,3800,3808,3816,3824,3832,3840,3848,
// 3856,3962,3870,3878,3886,3894,3902,3910,3918,3926,
// 3934,3942,3950,3958,3964,3972,3980,3988,3996,4102,
// 4112,4122,4132,4142,4152,4162,4172,4182,4192,4202,
// 4214,4226,4238,4250,4262,4274,4286,4298,4310,4322,
// 4332,4342,4349,4349,4349,4349,4349,4349,4349,4349,

3513, 3515, 3517, 3519, 3521, 3550, 3584, 3611, 3635, 3657,
3679, 3700, 3729, 3760, 3790, 3809, 3829, 3848, 3863, 3874,
3886, 3897, 3904, 3912, 3914, 3919, 3925, 3929, 3933, 3936,
3939, 3942, 3945, 3949, 3953, 3957, 3960, 3964, 3968, 3972,
3974, 3980, 3985, 3991, 3995, 4000, 4004, 4010, 4016, 4020,
4024, 4030, 4035, 4042, 4048, 4053, 4057, 4063, 4070, 4075,
4080, 4086, 4092, 4097, 4103, 4112, 4119, 4128, 4137, 4146,
4155, 4166, 4176, 4188, 4200, 4209, 4219, 4230, 4238, 4246,
4257, 4266, 4273, 4280, 4291, 4300, 4308, 4316, 4323, 4328,
4332, 4342, 4349, 4349, 4349, 4349, 4349, 4349, 4349, 4349
};

#else
const uint16_t soc_discharge[CASE_SOC_ARRAY_SIZE] = {
3300,3320,3340,3360,3370,3379,3397,3415,3430,3447,
// 3184,3250,3298,3330,3358,3379,3397,3415,3430,3447,
3462,3479,3494,3511,3527,3543,3561,3576,3592,3605,
3618,3628,3638,3647,3655,3663,3670,3677,3683,3688,
3694,3699,3705,3710,3715,3719,3724,3728,3732,3736,
3740,3744,3747,3751,3755,3758,3762,3765,3769,3772,
3776,3779,3782,3785,3789,3792,3795,3799,3802,3805,
3809,3812,3816,3819,3823,3827,3832,3836,3841,3847,
3851,3858,3864,3870,3876,3882,3888,3894,3900,3905,
3911,3915,3920,3924,3928,3933,3937,3941,3945,3950,
3955,3960,3967,3975,3984,3995,4010,4024,4047,4077,
};
// #endif

  //电池：710540-400
const uint16_t soc_charge[CASE_SOC_ARRAY_SIZE]= {
3513,3526,3537,3547,3557,3568,3578,3589,3598,3608,
3616,3624,3632,3639,3646,3652,3656,3661,3665,3670,
3674,3678,3682,3686,3690,3695,3700,3704,3709,3713,
3718,3723,3727,3733,3737,3742,3748,3753,3758,3764,
3770,3777,3784,3791,3798,3806,3814,3823,3832,3841,
3851,3860,3870,3880,3889,3898,3907,3916,3923,3931,
3939,3946,3954,3961,3967,3974,3981,3988,3994,4000,
4007,4014,4021,4029,4037,4046,4055,4065,4076,4086,
4096,4106,4115,4125,4133,4142,4150,4158,4167,4175,
4184,4192,4197,4197,4197,4197,4197,4197,4197,4197,//原来的
// 4180,4182,4185,4188,4192,4194,4197,4197,4197,4197,//自动修复
// 4180,4185,4188,4190,4192,4194,4196,4197,4197,4197,
};

#endif

// const uint16_t soc_discharge[CASE_SOC_ARRAY_SIZE] = {
// // 3040,3207,3283,3320,3341,3359,3373,3386,3397,3407,
// 3140,3207,3283,3320,3341,3359,3373,3386,3397,3407,
// 3417,3426,3434,3442,3449,3457,3462,3468,3475,3480,
// 3486,3492,3497,3502,3507,3512,3517,3522,3526,3531,
// 3536,3541,3546,3551,3556,3561,3567,3572,3578,3584,
// 3590,3596,3603,3610,3617,3625,3633,3642,3651,3660,
// 3669,3678,3687,3696,3705,3714,3723,3732,3740,3748,
// 3755,3763,3770,3776,3782,3789,3795,3801,3807,3812,
// 3818,3824,3830,3836,3842,3848,3854,3861,3869,3877,
// 3886,3895,3904,3914,3923,3932,3941,3950,3958,3966,
// 3976,3988,4002,4019,4036,4051,4066,4082,4100,4118,
// };


// const uint16_t soc_discharge[CASE_SOC_ARRAY_SIZE] = {
// 3184,3250,3298,3330,3358,3379,3397,3429,3448,3458,//修改使得最低电压降低
// // 3363,3376,3387,3397,3407,3418,3428,3439,3448,3458,
// 3516,3524,3532,3539,3546,3552,3556,3561,3565,3570,
// 3574,3578,3582,3586,3590,3595,3600,3604,3609,3613,
// 3618,3623,3627,3633,3637,3642,3648,3653,3658,3664,
// 3670,3677,3684,3691,3698,3706,3714,3723,3732,3741,
// 3751,3760,3770,3780,3789,3798,3807,3816,3823,3831,
// 3839,3846,3854,3861,3867,3874,3881,3888,3894,3900,
// 3907,3914,3921,3929,3937,3946,3955,3965,3976,3986,
// 3996,4006,4015,4025,4033,4042,4050,4058,4067,4075,
// 4084,4092,4097,4097,4097,4097,4097,4097,4117,4137,
// };





// void case_charger_clear_param(void)
// {
//     case_chg.t_total = 0;
//     case_chg.t_cv = 0;
// }

uint8_t case_soc_cal(uint8_t length, uint16_t bat_vol, const uint16_t * soc_buf)
{
    uint8_t len, low, high, mid;
    #define soc_map(x) (soc_buf[x] )

    if(bat_vol <= soc_map(0))
        return 0;
    if(bat_vol >= soc_map(length-1))
        return length;
    low = 0;
    len = length;
    high = len - 1;

    while(low <= high)
    {
        mid = (low + high)/2;
        if((bat_vol >= soc_map(mid)) && (bat_vol < soc_map(mid+1)))
        {
            mid += 1;
            break;
        }
        else if(soc_map(mid) > bat_vol)
        {
            high = mid - 1;
        }
        else
        {
            low = mid + 1;
        }
    }
    return mid;

}


// uint8_t get_case_soc(void)
// {
//     uint8_t len, bat_soc;    // low, high, mid;
//     uint16_t bat_vol= get_case_bat_vol();
//     uint16_t *soc_buf;
    
//     if(get_charger_state() == CHARGE_FULL)
//     // if(CASE_DISCHARGE == case_status.charger)
//     {
//         soc_buf = (uint16_t *)&soc_discharge[0];
//         len = CASE_SOC_ARRAY_SIZE;
//         bat_soc = case_soc_cal(len, bat_vol, soc_buf);
//     }
//     else
//     {
//         soc_buf = (uint16_t *)&soc_charge[0];
//         len = CASE_CHARGE_ARRAY_SIZE;
//         case_chg.t_total += case_cnt;
//         if(bat_vol < soc_charge[CASE_CHARGE_ARRAY_SIZE-1])
//         {
//             bat_soc = case_soc_cal(len, bat_vol, soc_buf);
//         }
//         else
//         {
//             case_chg.t_cv += case_cnt;  //2s,+1
//             if(case_chg.t_cv > CASE_CHARGER_TIME_CV)
//             {
//                 bat_soc = 100;
//             }
//         }
//     }

//     return bat_soc;
// }


uint8_t soc_des;
uint8_t soc_des_old;
uint8_t soc_count;
uint8_t soc_cur;//显示的
uint16_t bat_vol_charging_full = DEFAULT_FULL_VALUE;
uint16_t bat_vol_charging_offset = 0;
uint16_t bat_vol_discharg_offset = 0;
uint8_t _is_first_chg = 1;//上电
uint8_t _is_first_count = 0;
uint8_t soc_update_count = 0;
uint8_t soc_update_to99_count = 0;

uint8_t is_charge_count = 0;
uint8_t is_charge_step = 0;


typedef enum  
{
    BAT_CHARGE_NONE,
    BAT_CHARGING_STEP1,//恒流
    BAT_CHARGING_TO_99,//恒压
    BAT_CHARGING_FULL,
    BAT_DISCHARGE,
}bat_charge_state_t;

bat_charge_state_t bat_charge_state = BAT_CHARGE_NONE;
bat_charge_state_t bat_charge_state_old = BAT_CHARGE_NONE;

void _debug_bat_charge(uint8_t _value)
{
    const char *_s[] = {
    "BAT_CHARGE_NONE",
    "BAT_CHARGING_STEP1",
    "BAT_CHARGING_TO_99",
    "BAT_CHARGING_FULL",
    "BAT_DISCHARGE",
    };

    DEBUG_LOG("[bat (debug) state: %s]\n", _s[_value]);
}

void set_offset_full(uint16_t full)
{
    bat_vol_charging_full = full;
}

void get_soc_power_on(uint8_t _soc)
{
    _is_first_chg = 0;
    soc_des = _soc;
    set_case_bat_soc(_soc);
    soc_cur = soc_des;
}

void set_bat_soc(uint8_t _soc)
{
    //首次读取，直接更新
    soc_des = _soc;
    if(_is_first_chg)
    {
        if(_is_first_count ++ <= 10)
        {
            _is_first_count = 0;
            _is_first_chg = 0;
            set_case_bat_soc(_soc);
            soc_cur = soc_des;
            DEBUG_LOG("[bat soc first charge]\n"); 
        }
    }    
}


uint8_t wait_adc_update = 0;

void bat_need_wait_adc(void)
{
    wait_adc_update = 1;
}

// void bat_soc_save()
// {
//     save_soc(soc_cur);
// }


uint16_t soc_to_99_timer_1s = 0;
void update_soc_to_99_timer()
{
    if (bat_charge_state == BAT_CHARGING_TO_99)
    {
        if (soc_to_99_timer_1s)
        {
            soc_to_99_timer_1s--;
        }
    }
}


uint8_t soc_cur_old;

void bat_soc_change_led()
{
    if (bud_uart_is_connect(BUD_ID_LFET) == 0 && bud_uart_is_connect(BUD_ID_RIGHT) == 0)
    {
        if(soc_cur_old != soc_cur)
        {
            uint8_t soc_full;
            if (is_case_charging())
            {
                soc_full = LED_FULL_SOC_WHEN_CHARGING;
            }
            else
            {
                soc_full = LED_FULL_SOC_WHEN_DISCHARGE;
            }
            if (soc_cur > soc_full && soc_cur_old <= soc_full && (soc_cur_old > soc_full - 5))
            {
                event.soc_change = 1;
            }
            if(event.soc_change)
            {
                led_state_handle(event);
                event.soc_change = 0;
            }
            soc_cur_old = soc_cur;
        }    
    }
}


//刷新显示时间
void bat_soc_update(void)
{
    if (soc_cur != soc_des)
    {
        if(wait_adc_update)
                return;
        soc_update_count++;
        if (soc_update_count > 5)//刷新频率
        {
            soc_update_count = 0;

            switch (bat_charge_state)
            {
							
            case BAT_CHARGING_TO_99:
                if (soc_cur >= CASE_CHARGE_ARRAY_SIZE)
                {
                    if(soc_to_99_timer_1s > 0)
                    {
                        break;
                    }
                    // if (soc_update_to99_count++ > 5)
                    // {
                    //     soc_update_to99_count = 0;
                    // }
                    // else
                    // {
                    //     break;
                    // }
                }
                // soc_des = 99;
            case BAT_CHARGING_STEP1:
                if (soc_cur < soc_des)
                {
                    soc_to_99_timer_1s = 3*60;
                    soc_cur++;
                    DEBUG_LOG("[bat (update) soc_cur:%d soc_des:%d]\n", soc_cur,soc_des);
                    save_soc(soc_cur); // 记录在flash
                }
                break;

            case BAT_CHARGING_FULL://不能下降
                if (soc_cur < soc_des)
                {
                    soc_cur++;
                    save_soc(soc_cur); // 记录在flash
                }
                break;

            case BAT_DISCHARGE:
                if (soc_cur > soc_des)
                {
                    soc_cur--;
                    save_soc(soc_cur); // 记录在flash
                }
                break;
            }
            set_case_bat_soc(soc_cur);
            DEBUG_LOG("[bat (update) soc:%d(->%d)]\n", soc_cur, soc_des);
            _debug_bat_charge(bat_charge_state);
        }
    }
}

// void set_bat_full()
// {
//     // if (is_case_charge_full()) // 只运行一次
//     // {
//         // set_bat_soc(100);
//         // soc_cur = 100;
//         DEBUG_LOG("[bat (set) real-full -]\n");
//         // update_case_soc();
//     // }
// }




void calc_offset()
{
    //实测的full值大，需要降低
    if (bat_vol_charging_full > soc_charge[CASE_CHARGE_ARRAY_SIZE - 1])
        bat_vol_charging_offset = bat_vol_charging_full - soc_charge[CASE_CHARGE_ARRAY_SIZE - 1];
    else
        bat_vol_charging_offset = soc_charge[CASE_CHARGE_ARRAY_SIZE - 1] - bat_vol_charging_full;
    DEBUG_LOG("[bat (calc) offset:%s %d]\n", bat_vol_charging_full > soc_charge[CASE_CHARGE_ARRAY_SIZE - 1]?"-":"+", bat_vol_charging_offset);
}


void update_case_when_0soc()
{
    if (get_5V())
    {
        TIM2_Configuration(); // 获取充电状态
        charger_gp0_check_power_on();
        // case_obj.charger = CHARGE_PRE_CHARGING;
        // charger_set_pre_charging();
        get_case_bat_vol();//需要读取一次adc，数值会偏大
    }
    update_case_soc();
}


//更新bat电压/百分比
void update_case_soc(void)
{
    uint8_t len;
    uint8_t bat_soc = 0;    
    uint16_t *soc_buf;
    uint16_t bat_vol_org = get_case_bat_vol();//获取adc
    uint16_t bat_vol ;


    bat_vol = bat_vol_org;
    #define BAT_VOL_MAX 5500
    if(bat_vol > BAT_VOL_MAX)//出错时候是7739-（7739/1.89=4095）
    {
        DEBUG_LOG("[bat (get) err:%d]\n",bat_vol); 
        // bat_vol_org = get_case_bat_vol();//重新读取一次
        // if(bat_vol > BAT_VOL_MAX)
            return;
    }
    set_case_org_vol(bat_vol_org);
    wait_adc_update = 0;

    calc_offset();
    if (bat_vol_charging_full > soc_charge[CASE_CHARGE_ARRAY_SIZE - 1])
    {
        if(bat_vol >= bat_vol_charging_offset)//电压不能太小
        {
            bat_vol -= bat_vol_charging_offset;
        }
    }
    else
    {
        bat_vol += bat_vol_charging_offset;
    }
    DEBUG_LOG("[bat (get) vol:%d(org:%d)]\n", bat_vol, bat_vol_org);

    // uint8_t is_charging = (is_case_charging() || is_case_power_supply());
    if(is_case_charging())//充电中/尾插接入
    {
//        is_full_old = 0;

        //充电
        soc_buf = (uint16_t *)&soc_charge[0];
        len = CASE_CHARGE_ARRAY_SIZE;
        // case_chg.t_total += case_cnt;
        if(bat_vol < soc_charge[CASE_CHARGE_ARRAY_SIZE-1])
        {
            bat_soc = case_soc_cal(len, bat_vol, soc_buf);
            // bat_soc = case_soc_cal(len, bat_vol, soc_buf, bat_vol_charging_offset);
            // DEBUG_LOG("[bat soc charging:%d%%]\n", bat_soc); 
            bat_charge_state = BAT_CHARGING_STEP1;
        }
        else
        {
            bat_charge_state = BAT_CHARGING_TO_99;
#if CHARGE_AUTO_TO_100
            bat_soc = 100;

#else
            bat_soc = 99;
#endif
            // event.soc_change = 1;
        }
    }
    else if (is_case_charge_full()) // 只运行一次
    {
        if(bat_vol_org > 4200 )//原始值要足够大---预防full异常发送
        {
            bat_charge_state = BAT_CHARGING_FULL;
            if (check_run_timer() > 10) // 需要运行至少10秒，预防复位导致重置
            {
                if(bat_charge_state_old != bat_charge_state)
                {
                    // bat_charge_state_old = bat_charge_state;
                    bat_vol_charging_full = bat_vol_org;
                    DEBUG_LOG("[bat (get) real-full:%d - save]\n",bat_vol_charging_full); 
                    calc_offset();
                    save_full(bat_vol_charging_full);
                    // event.soc_change = 1;
                }
            }
            bat_soc = 100;
        }
        else
        {
#if USE_GF_P1
#else
            DEBUG_LOG("[chg reset 2]\n"); 
            set_chg_disable_en(0);
            delay_ms(100);
            set_chg_disable_en(1);
#endif
        }
    }
    else
    {
        bat_charge_state = BAT_DISCHARGE;
        //放电
        soc_buf = (uint16_t *)&soc_discharge[0];
        len = CASE_SOC_ARRAY_SIZE;
        bat_soc = case_soc_cal(len, bat_vol, soc_buf);
    }
    bat_charge_state_old = bat_charge_state;

    static uint8_t is_to_hi = 0;
    static uint8_t is_to_low = 0;
    uint8_t en_chg = 1;

    //
    if(bat_soc < soc_cur)//to low
    {
        if(is_to_hi)
        {
            is_to_hi--;
            en_chg = 0;
        }
        else
        {
            is_to_low = 1;
        }
    }
    else if (bat_soc > soc_cur) // to hi
    {
        if (is_to_low)
        {
            is_to_low--;
            en_chg = 0;
        }
        else
        {
            is_to_hi = 1;
        }
    }

    if (en_chg)
        set_bat_soc(bat_soc);

    // set_case_bat_soc(bat_soc);
    set_case_vol(bat_vol);

    case_cnt = 0;
        
    uint8_t chg = 0;
    if(bat_soc != soc_cur)
    {
        if(en_chg == 0)
            chg = bat_soc;
    }

    bat_level_t level = get_case_bat_level();
#if USE_GF_P1
#if TEST_GET_TEMP_CIRCLE
    DEBUG_LOG("[bat (get)soc:%03d%%(->%03d) vol:%04d(%04d) level:%s {%s} temp:%d]\n",
              soc_cur, soc_des, bat_vol, bat_vol_org, _debug_get_bat_level(level),
              is_case_charging() ? "charging" : (is_case_charge_full() ? "full" : "discharge"), get_adc_temp());
#else
    DEBUG_LOG("[bat (get)soc:%03d%%(->%03d) vol:%04d(%04d) level:%s {%s} chgr:%d]\n",
              soc_cur, soc_des, bat_vol, bat_vol_org, _debug_get_bat_level(level),
              is_case_charging() ? "charging" : (is_case_charge_full() ? "full" : "discharge"), chg);
#endif

#else
    DEBUG_LOG("[bat (get)soc:%03d%%(->%03d) vol:%04d(%04d) level:%s {%s} chr_en:%d chgr:%d]\n",
              soc_cur, soc_des, bat_vol, bat_vol_org, _debug_get_bat_level(level),
              is_case_charging() ? "charging" : (is_case_charge_full() ? "full" : "discharge"), get_chg_disable_en(), chg);
#endif
}
