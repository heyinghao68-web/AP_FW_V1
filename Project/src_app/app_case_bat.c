
#include "app_includes.h"

uint8_t case_cnt = 0;
case_charger_t case_chg = {0};


#if 1   //电池：502035-300
const uint16_t soc_charge[CASE_SOC_ARRAY_SIZE]= {
3576,3612,3629,3639,3652,3664,3676,3691,3705,3722,
3736,3754,3770,3785,3802,3816,3832,3843,3855,3865,
3874,3881,3888,3895,3900,3906,3911,3917,3921,3926,
3930,3935,3939,3943,3948,3952,3955,3959,3963,3967,
3971,3975,3978,3983,3986,3990,3995,3999,4003,4008,
4013,4018,4023,4029,4035,4042,4048,4055,4062,4069,
4076,4083,4090,4096,4102,4107,4112,4117,4121,4125,
4129,4134,4137,4141,4145,4149,4153,4157,4162,4166,
4171,4176,4180,4186,4191,4197,4197,4197,4197,4197,
4197,4197,4197,4197,4197,4197,4197,4197,4197,4197,
};

const uint16_t soc_discharge[CASE_SOC_ARRAY_SIZE] = {
3184,3250,3298,3330,3358,3379,3397,3415,3430,3447,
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
#endif

#if 0   //电池：710540-400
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
4184,4192,4197,4197,4197,4197,4197,4197,4197,4197,
};

const uint16_t soc_discharge[CASE_SOC_ARRAY_SIZE] = {
3040,3207,3283,3320,3341,3359,3373,3386,3397,3407,
3417,3426,3434,3442,3449,3457,3462,3468,3475,3480,
3486,3492,3497,3502,3507,3512,3517,3522,3526,3531,
3536,3541,3546,3551,3556,3561,3567,3572,3578,3584,
3590,3596,3603,3610,3617,3625,3633,3642,3651,3660,
3669,3678,3687,3696,3705,3714,3723,3732,3740,3748,
3755,3763,3770,3776,3782,3789,3795,3801,3807,3812,
3818,3824,3830,3836,3842,3848,3854,3861,3869,3877,
3886,3895,3904,3914,3923,3932,3941,3950,3958,3966,
3976,3988,4002,4019,4036,4051,4066,4082,4100,4118,
};
#endif

void case_charger_clear_param(void)
{
    case_chg.t_total = 0;
    case_chg.t_cv = 0;
}

uint8_t case_soc_cal(uint8_t length, uint16_t bat_vol, const uint16_t * soc_buf)
{
    uint8_t len, low, high, mid;

    if(bat_vol <= soc_buf[0])
        return 0;
    if(bat_vol >= soc_buf[length-1])
        return length;
    low = 0;
    len = length;
    high = len - 1;

    while(low <= high)
    {
        mid = (low + high)/2;
        if((bat_vol >= soc_buf[mid]) && (bat_vol < soc_buf[mid+1]))
        {
            mid += 1;
            break;
        }
        else if(soc_buf[mid] > bat_vol)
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


uint8_t get_case_soc(void)
{
    uint8_t len, bat_soc;    // low, high, mid;
    uint16_t bat_vol= get_case_bat_vol();
    uint16_t *soc_buf;
    
    if(get_charger_state() == CHARGE_FULL)
    // if(CASE_DISCHARGE == case_status.charger)
    {
        soc_buf = (uint16_t *)&soc_discharge[0];
        len = CASE_SOC_ARRAY_SIZE;
        bat_soc = case_soc_cal(len, bat_vol, soc_buf);
    }
    else
    {
        soc_buf = (uint16_t *)&soc_charge[0];
        len = CASE_CHARGE_ARRAY_SIZE;
        case_chg.t_total += case_cnt;
        if(bat_vol < soc_charge[CASE_CHARGE_ARRAY_SIZE-1])
        {
            bat_soc = case_soc_cal(len, bat_vol, soc_buf);
        }
        else
        {
            case_chg.t_cv += case_cnt;  //2s,+1
            if(case_chg.t_cv > CASE_CHARGER_TIME_CV)
            {
                bat_soc = 100;
            }
        }
    }

    return bat_soc;
}


uint8_t soc_des;
uint8_t soc_old;
uint8_t _is_first_chg = 1;
uint8_t _is_first_count = 0;
uint8_t soc_update_count = 0;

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
            soc_old = soc_des;
        }
    }
}

void bat_soc_update(void)
{
    if (soc_old != soc_des)
    {
        soc_update_count++;
        if (soc_update_count > 1)
        {
            soc_update_count = 0;
            if (soc_old > soc_des)
            {
                soc_old--;
            }
            else
            {
                soc_old++;
            }
            set_case_bat_soc(soc_old);
        }
    }
}


//更新bat电压/百分比
//每1秒调用, 每5秒更新一回计数，时间可适当调高
void update_case_soc(void)
{
    uint8_t len, bat_soc;    // low, high, mid;
    uint16_t *soc_buf;
    uint16_t bat_vol = get_case_bat_vol();

    // case_cnt++;
    // if(case_cnt <2)
    //     return;

    uint8_t is_charging = (is_case_charging() || is_case_power_supply());
    if(is_charging)//充电中/尾插接入
    {
        //充电
        soc_buf = (uint16_t *)&soc_charge[0];
        len = CASE_CHARGE_ARRAY_SIZE;
        case_chg.t_total += case_cnt;
        if(bat_vol < soc_charge[CASE_CHARGE_ARRAY_SIZE-1])
        {
            bat_soc = case_soc_cal(len, bat_vol, soc_buf);
            case_chg.t_cv = 0;
        }
        else
        {
            case_chg.t_cv += case_cnt;  //2s,+1
            if(case_chg.t_cv > CASE_CHARGER_TIME_CV)
            {
                bat_soc = 100;
                if(case_chg.t_cv > 800)
                    case_chg.t_cv = 800;
            }else
            {
                if(case_chg.t_cv < CASE_CHARGER_TIME_CV94)
                    bat_soc = 93;
                else if(case_chg.t_cv < CASE_CHARGER_TIME_CV95)
                    bat_soc = 94;
                else if(case_chg.t_cv < CASE_CHARGER_TIME_CV96)
                    bat_soc = 95;
                else if(case_chg.t_cv < CASE_CHARGER_TIME_CV97)
                    bat_soc = 96;
                else if(case_chg.t_cv < CASE_CHARGER_TIME_CV98)
                    bat_soc = 97;
                else if(case_chg.t_cv < CASE_CHARGER_TIME_CV99)
                    bat_soc = 98;
                else if(case_chg.t_cv < CASE_CHARGER_TIME_CV100)
                    bat_soc = 99;
                else
                    bat_soc = 100;
            }
        }
    }
    else
    {
        //放电
        soc_buf = (uint16_t *)&soc_discharge[0];
        len = CASE_SOC_ARRAY_SIZE;
        bat_soc = case_soc_cal(len, bat_vol, soc_buf);
    }

    set_bat_soc(bat_soc);

    // set_case_bat_soc(bat_soc);
    set_case_vol(bat_vol);

    case_cnt = 0;
        
    bat_level_t level = get_case_bat_level();
    DEBUG_LOG("[bat soc:%d%%(->%d) vol:%d level:%s {%s}]\n", bat_soc,soc_des, bat_vol, _debug_get_bat_level(level), is_charging?"charging":"discharge");
}


// //每5秒查看
// void buds_bat_management(void)
// {
//     if(INBOX ==buds_status[BUD_ID_LEFT].locate)
//     {
//         buds_status[BUD_ID_LEFT].bat.level = get_bud_bat_level(buds_status[BUD_ID_LEFT].bat.soc);
//          if(100 == buds_status[BUD_ID_LEFT].bat.soc)
//         {
//             buds_status[BUD_ID_LEFT].charger = BUD_CHARGE_FULL;
//             gpio_off(BOOST_EN_LEFT_PORT,BOOST_EN_LEFT_PIN); //left boost en loadswitch
//         }
//         else if(buds_status[BUD_ID_LEFT].bat.soc < 92)
//         {
//             gpio_on(DEAD_CASE_L_PORT,DEAD_CASE_L_PIN);//LDO
//             gpio_on(BOOST_EN_PORT,BOOST_EN_PIN);//BOOST 5V
//             gpio_on(BOOST_EN_LEFT_PORT,BOOST_EN_LEFT_PIN);//left boost en loadswitch
//         }
//     }

//     if(INBOX == buds_status[BUD_ID_RIGHT].locate)
//     {
//         buds_status[BUD_ID_RIGHT].bat.level = get_bud_bat_level(buds_status[BUD_ID_RIGHT].bat.soc);
//         if(100 == buds_status[BUD_ID_RIGHT].bat.soc)
//         {
//             buds_status[BUD_ID_RIGHT].charger = BUD_CHARGE_FULL;
//             gpio_off(BOOST_EN_RIGHT_PORT, BOOST_EN_RIGHT_PIN);//right boost en loadswitch
//         }
//         else if(buds_status[BUD_ID_RIGHT].bat.soc < 92)
//         {
//             gpio_on(DEAD_CASE_L_PORT,DEAD_CASE_L_PIN);//LDO
//             gpio_on(BOOST_EN_PORT,BOOST_EN_PIN);//BOOST 5V
//             gpio_on(BOOST_EN_RIGHT_PORT,BOOST_EN_RIGHT_PIN);//right boost en loadswitch
//         }
//     }
// }

// //每5秒查看
// void case_bat_management(void)
// {
//     if(case_cnt < 2)
//         return;

//     buds_bat_management();

//     case_status.bat.soc = get_case_soc();
//     case_status.bat.level = set_case_bat_soc(case_status.bat.soc);
//     printf("bat_vol:%d, bat_soc:%d.\n", case_status.bat.vol, case_status.bat.soc);

//     if(POWER_SUPPLY == case_status.power)
//     {
//         if(case_status.bat.soc >= 100)
//         {
//             case_status.charger = CASE_CHARGE_FULL;
//             gpio_off(CHG_DISABLE_PORT,CHG_DISABLE_PIN); //关充电
//         }
//         else if(case_status.bat.soc < 92)
//         {
//             gpio_on(CHG_DISABLE_PORT,CHG_DISABLE_PIN);  //开充电
//         }
//     }
//     else
//     {
//         if(case_status.bat.soc < 5)
//         {
//             gpio_off(BOOST_EN_PORT, BOOST_EN_PIN);
//             gpio_off(BOOST_EN_LEFT_PORT,BOOST_EN_LEFT_PIN); //left boost en loadswitch
//             gpio_off(BOOST_EN_RIGHT_PORT, BOOST_EN_RIGHT_PIN);//right boost en loadswitch
//         }
//     }
//     case_cnt = 0;
// }



