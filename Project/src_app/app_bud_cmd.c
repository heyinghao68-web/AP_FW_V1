
#include "app_bud_cmd.h"

#define bud_str_load_len_base 3//cmd + load len
#define bud_str_total_len_base 6//head1, head2,total len 2, seq,crc

// const uint8_t case_fw_versino[3]={1,8,7};

#if PRO1_VER
const uint8_t case_fw_versino[3]={1,4,1};//手机上显示
#elif V3_VER
const uint8_t case_fw_versino[3]={60,85,0};//手机上显示
#elif  D1_GF
const uint8_t case_fw_versino[3]={1,9,4};
#else
const uint8_t case_fw_versino[3]={1,7,7};
#endif
const uint8_t case_hw_versino[3]={0,0,1};
//序列号
extern uint8_t case_sn[CASE_SN_LEN];
// uint8_t case_sn[CASE_SN_LEN] = {0x47, 0x4D, 0x56, 0x58, 0x4C, 0x32, 0x50, 0x38, 0x48, 0x38, 0x54, 0x54, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
// uint8_t case_sn[CASE_SN_LEN] = {0x48, 0x30, 0x34, 0x43, 0x47, 0x51, 0x45, 0x56, 0x4c, 0x58, 0x32, 0x59, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}; // H04CGQEVLX2Y 
uint8_t case_sn[CASE_SN_LEN] = {STR_SN}; // H04CGQEVD18Y  //GFGY3T6CH8TT //H04CGQEVLX2Y

static uint8_t cmd58_len= 0;
uint8_t cmd58_str[2][4] = {0};

void uint16ouint8_t(uint16_t data16,uint8_t *datah,uint8_t *datal)
{
    *datah=data16>>8;
    *datal=data16;
}

void uint8touint16(uint16_t *data16,uint8_t datah,uint8_t datal)
{
    *data16= (((uint16_t)datah)<<8) + datal;
}

BUD_STR_T bud_str[2];
void bud_cmd_init(void)
{
    bud_str[BUD_ID_LFET].head1 = BUD_CMD_HEAD1;
    bud_str[BUD_ID_LFET].head2 = BUD_CMD_HEAD2;
    bud_str[BUD_ID_LFET].seq = 2;
    bud_str[BUD_ID_LFET].rx_total_len = 0;
    bud_str[BUD_ID_LFET].rx_buffer_counter=0;
    
    bud_str[BUD_ID_RIGHT].head1 = BUD_CMD_HEAD1;
    bud_str[BUD_ID_RIGHT].head2 = BUD_CMD_HEAD2;
    bud_str[BUD_ID_RIGHT].seq = 2;
    bud_str[BUD_ID_RIGHT].rx_total_len = 0;
    bud_str[BUD_ID_RIGHT].rx_buffer_counter=0;
    
    bud_state[0] = bud_state_sleep;
    bud_state[1] = bud_state_sleep;
}

uint8_t bud_crc(uint8_t pData[], uint16_t len)
{
    uint8_t u8Crc;	
    uint16_t i;
    uint16_t j;	
    u8Crc = 0;//一个字节均为0
    for(i=0; i<len; i++)//字节循环
    {  
        u8Crc ^= pData[i];//与0异或是自己本身，取得第一个字节
        for(j=0;j<8;j++)//计算循环
        {
            if(u8Crc & 0x80)//判断高位是否为1
            {
                u8Crc <<= 1;//对齐与0x11D,低位补0
                u8Crc ^= 0x1D; //Autosar profile 1.原为0X11D舍弃了高位1
            }
            else
            {
                u8Crc <<= 1;//左移一位
            }
        }
    }
	u8Crc ^= 0;//与0异或是自己本身
	return u8Crc;//传回CRC
}

uint8_t get_case_bat(void)
{
    return 50;
}
uint8_t get_case_charge_status(void)
{
    //[0: unknown, 1: discharging, 2: charging, 3: charged]
    // if(1==gpio_read(CON_DET_MCU_PORT,CON_DET_MCU_PIN))
    // {
    //     return 1;
    // }
    // else
    // {
    //     return 2;
    // }
    //todo
//    if(1==gpio_read(CHG_CHARGING_L_PORT,CHG_CHARGING_L_PIN))
//    {
//        return 2;
//    }
//    else
//    {
//        return 1;
//    }
//    return 2;//[0: unknown, 1: discharging, 2: charging, 3: charged]

    enum
    {
        _CHARGE_UNKNOWN = 0,
        _CHARGE_DISCHARGING = 1,
        _CHARGE_CHARGING = 2,
        _CHARGE_FULL = 3,
    };
    // 0？/1放电/2充电中/3满

    uint8_t charger_state = 0;
    //0:没电 1：充电 2：充满 3：故障
    charger_t state = get_charger_state();

    switch (state)
    {
    case CHARGE_IDLE:
        charger_state = _CHARGE_DISCHARGING;
        break;
    case CHARGE_CHARGING:
        charger_state = _CHARGE_CHARGING;
        break;
    case CHARGE_FULL:
        charger_state = _CHARGE_FULL;
        break;
    }
    
    // charger_state = 2;//test
    return charger_state;

// //------------------------
// //  CHG_CHARGING_L  CHG_PG_L    result
// //  0               1           充电
// //  1               1           充满
// //  0               0           没电
// //------------------------
//     uint8_t chg_charging = gpio_read(CHG_CHARGING_L_PORT,CHG_CHARGING_L_PIN);
//     uint8_t chg_pg_l = gpio_read(CHG_PG_L_PORT,CHG_PG_L_PIN);
//     uint8_t state = 0;
//     // static uint8_t state_old = 0;
    
//     if(chg_pg_l == 1)
//     {
//         // bat_level_t bat_level = get_case_bat_level();

//         if(chg_charging == 1)
//         {
//             state = 3;//充满
//         }
//         else
//         {
//             state = 2;//充电
//         }
//     }
//     else
//     {
//             state = 1;//断开
//     }
//     // if(state_old != state)
//     // {
//     //     state_old = state;
//     //     if()
//     //         event.charge = CHARGE_EVENT_FULL;
        
//     // }
//     return state;
}

uint8_t get_bud_charge_status(uint8_t bud)
{
// #if USE_NEW_BORAD
//     return 1;
// #else



    uint8_t bud_charge_status; //Bud charging state [0: not charging, 1: charging]
    // if(BUD_ID_LFET == bud)
    // {
        // bud_charge_status = app_bud_is_inbox(bud) || bud_uart_is_connect(bud) ;//在盒/通讯都会充电
        bud_charge_status = app_bud_is_inbox(bud) && get_bud_en_charge(bud) ;//在盒/通讯都会充电
    // }
    // else
    // {
    //     bud_charge_status = is_boost_en_right_on();
    // }
    return bud_charge_status;
// #endif
}

void bytes_copy(uint8_t *target,uint8_t *source,uint16_t len)
{
    for(uint16_t i=0;i<len;i++)
    {
        target[i]=source[i];
    }
}

void uart_bud_send(uint8_t bud,uint8_t *p_buff, uint16_t length)
{
// #if USE_NEW_BORAD
    uart_budLR_send(p_buff, length);
// #else
//     if (BUD_ID_LFET == bud)
//     {
//         uart_budL_send(p_buff, length);
//     }
//     else
//     {
//         uart_budR_send(p_buff, length);
//     }
// #endif
}

void bud_cmd_tx_retry(uint8_t bud)
{    
    uart_bud_send(bud,(uint8_t *)&(bud_str[bud].head1),(bud_str[bud].total_len) - 1);
    uart_bud_send(bud,(uint8_t *)&bud_str[bud].crc,1);

#if DEBUG_UART_DATA
    {
#if DEBUG_UART_SHORT
        DEBUG_LOG("[T2(%s)]\n",bud==BUD_ID_LFET?"l":"r")
#elif DEBUG_UART_FULL
        uint8_t *_s = &(bud_str[bud].head1);
        uint8_t len = bud_str[bud].total_len;
        if (len > 6)
            len = 6;
        DEBUG_LOG("[T2(%s)][",bud==BUD_ID_LFET?"l":"r");
        for (uint8_t i = 0; i < len-1; i++)
        {
            DEBUG_LOG("%02X ", _s[i]);
        }
        // DEBUG_LOG("%02X",bud_str[bud].crc);
        DEBUG_LOG("][%02X]\n",_s[5]);
#else
        uint8_t _s[50];
        uint8_t len = bud_str[bud].total_len;
        if(len>16)len=16;
        memset(_s,0,50);
        memcpy(_s,(uint8_t *)&(bud_str[bud].head1), len);
        _s[len-1] = bud_str[bud].crc;
        DEBUG_LOG("[T2(%s)][%02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X]\n", 
        bud==BUD_ID_LFET?"l":"r",_s[0],_s[1],_s[2],_s[3],_s[4],_s[5],_s[6],_s[7],_s[8],_s[9],_s[10],_s[11],_s[12],_s[13],_s[14],_s[15],_s[16]
        );
#endif 
    }
#else
    // uart_debug_send((uint8_t *)&(bud_str[bud].head1),(bud_str[bud].total_len) - 1);
    // uart_debug_send((uint8_t *)&bud_str[bud].crc,1);
    // uart_debug_send(&bud,1);

#endif
}


//设置发送总长度：0x26,0x0F,0x13
void set_cmd_58_send_len(uint8_t len)
{
    cmd58_len = len;
}

uint8_t get_cmd_58_send_len(void)
{
    return cmd58_len;
}


uint8_t get_op_bud_ID(uint8_t bud)//计算相反的耳机ID
{
    if(BUD_ID_LFET==bud)
    {
        return BUD_ID_RIGHT;
    }
    else
    {
        return BUD_ID_LFET;
    }
}

// void bud_cmd_tx(uint8_t bud,bud_cmd_t cmd)
// {
//     bud_str[bud].head1 = BUD_CMD_HEAD1;
//     bud_str[bud].head2 = BUD_CMD_HEAD2;
//     bud_str[bud].seq += 1;
//     if(bud_str[bud].seq == 0x81)
//         bud_str[bud].seq = 1;
//     bud_str[bud].cmd = cmd;
//     switch(cmd)
//     {
//         case cmd_50_key:
//             bud_str[bud].load[0] = 1;//get_key();
//             bud_str[bud].load_len= bud_str_load_len_base + 1;
//             break;
//         case cmd_52_wakeupble:
//             bud_str[bud].load[0] = get_lid();
//             bud_str[bud].load_len= bud_str_load_len_base + 1;
//             break;
//         case cmd_54_bat:
//             bud_str[bud].load[0] = get_case_bat_soc();//get_bat_percent();
//             bud_str[bud].load[1] = get_case_charge_status();
//             bud_str[bud].load[2] = get_bud_charge_status(bud);
//             bud_str[bud].load_len= bud_str_load_len_base + 3;

//             break;
//         case cmd_56_case_lid:
//             bud_str[bud].load[0] = get_lid();
//             if(bud_flag[get_op_bud_ID(bud)]&BUD_FLAG_GET_BUD_INFO)
//             {
//                 bud_str[bud].load_len= bud_str_load_len_base + 1 + BUD_INFO_LEN;
//                 bytes_copy(&(bud_str[bud].load[1]),&(bud_info[get_op_bud_ID(bud)][0]),BUD_INFO_LEN);
//             }
//             else
//             {
//                 bud_str[bud].load_len= bud_str_load_len_base + 1;
//             }
//             break;
//         case cmd_58:
//             if(0x26 == get_cmd_58_send_len())
//             {
//                 bud_str[bud].load_len = 0x20;
//                 bytes_copy(&(bud_str[bud].load[0]), &(bud_info[get_op_bud_ID(bud)][0]), BUD_INFO_LEN);
//             }
//             else if(0x0F == get_cmd_58_send_len())
//             {
//                 bud_str[bud].load_len = 0x09;
//                 bytes_copy(&(bud_str[bud].load[0]), &(bud_info[get_op_bud_ID(bud)][0]), 6);
//             }
//             else if(0x13 == get_cmd_58_send_len())
//             {
//                 bud_str[bud].load_len = 0x0D;
//                 bytes_copy(&(bud_str[bud].load[0]), &(bud_info[get_op_bud_ID(bud)][0]), 6);
//                 bytes_copy(&(bud_str[bud].load[6]), &cmd58_str[bud][0], 4);
//             }
//             break;
//         case cmd_64_case_ver:
//             bud_str[bud].load[0] = case_fw_versino[0];
//             bud_str[bud].load[1] = case_fw_versino[1];
//             bud_str[bud].load[2] = case_fw_versino[2];
//             bud_str[bud].load[3] = case_hw_versino[0];
//             bud_str[bud].load[4] = case_hw_versino[1];;
//             bud_str[bud].load[5] = case_hw_versino[2];;
//             bud_str[bud].load_len= bud_str_load_len_base + 6;
//             break;

//         case cmd_7C:
//             bud_str[bud].load_len= bud_str_load_len_base;
//             break;
        
//         case cmd_5A_set_role:
//             if(BUD_ID_LFET==bud)
//             {
//                 bud_str[bud].load[0] = 1;//0;//1 role send
//                 bud_str[bud].load_len= bud_str_load_len_base + 1;
//             }
//             else
//             {
//                 bud_str[bud].load[0] = 0;//1;//1 role pri
//                 bud_str[bud].load_len= bud_str_load_len_base + 1;
//             }
//             break;
//         case cmd_96_sn:
//             bud_str[bud].load_len= bud_str_load_len_base + 20;
//             bytes_copy(&(bud_str[bud].load[0]), &case_sn[0], CASE_SN_LEN);
//             break;
//         case cmd_5E_ping:
//         case cmd_5C_reset:
//         default://无参数命令集合，直接发送
//             bud_str[bud].load_len= bud_str_load_len_base;
//             break;
//     }
//     bud_str[bud].total_len = bud_str[bud].load_len + bud_str_total_len_base;

//     //修改前5E的数据是正常的，除此外不稳定，改后正常
//     // bud_str[bud].crc = bud_crc((uint8_t *)&(bud_str[bud].head1),bud_str[bud].total_len -1);
//     uint16ouint8_t(bud_str[bud].total_len,&(bud_str[bud].total_len_h),&(bud_str[bud].total_len_l));
//     uint16ouint8_t(bud_str[bud].load_len,&(bud_str[bud].load_len_h),&(bud_str[bud].load_len_l));
//     bud_str[bud].crc = bud_crc((uint8_t *)&(bud_str[bud].head1),bud_str[bud].total_len -1);
    
// #if DEBUG_UART_DATA
//     {
// #if DEBUG_UART_SHORT
//         DEBUG_LOG("[T1(%s)][%02X]\n",bud==BUD_ID_LFET?"l":"r", bud_str[bud].cmd);
// #else
//         uint8_t _s[50];
//         uint8_t len = bud_str[bud].total_len;
//         if(len>16)len=16;
//         memset(_s,0,50);
//         memcpy(_s,(uint8_t *)&(bud_str[bud].head1), len);
//         _s[len-1] = bud_str[bud].crc;

//         DEBUG_LOG("[T1(%s)][%02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X][%02X]\n", 
//         bud==BUD_ID_LFET?"l":"r",_s[0],_s[1],_s[2],_s[3],_s[4],_s[5],_s[6],_s[7],_s[8],_s[9],_s[10],_s[11],_s[12],_s[13],_s[14],_s[15],_s[16],_s[5]
//         );
// #endif
//     }
// #else
//     // uart_debug_send((uint8_t *)&(bud_str[bud].head1),(bud_str[bud].total_len) - 1);
//     // uart_debug_send((uint8_t *)&bud_str[bud].crc,1);
//     // uart_debug_send(&bud,1);

// #endif


    
//     uart_bud_send(bud,(uint8_t *)&(bud_str[bud].head1),(bud_str[bud].total_len) - 1);
//     uart_bud_send(bud,(uint8_t *)&bud_str[bud].crc,1);
//     bud_flag[bud] |= BUD_FLAG_WAIT_RX;
// }

uint8_t is_dfu_tran[2] = {0,0};
void set_dfu_tran_64_once(uint8_t bud)
{
    is_dfu_tran[bud] = 1;
}

#if USE_NEW_BORAD
void uart_buds_async_send(uint8_t bud,uint8_t *p_buff, uint16_t length)
{
    uart_budLR_send(p_buff, length);
}

uint8_t is_bud_ver_new(uint8_t bud)
{
    uint8_t new = 0;
    ver_compare_t ver = get_ver_compare();
    if (bud == BUD_ID_LFET)
    {
        if (ver == VER_LEFT_NEW)
        {
            new = 1;
        }

    }
    else
    {
        if (ver == VER_RIGHT_NEW)
        {
            new = 1;
        }
    }

    return new;
}

// uint8_t step_1[2] = 0;

// void set_bud_bat_err_56(uint8_t bud_id)
// {
//     step_1[bud_id] = 1;
// }

#define ROLE_PRI 1
#define ROLE_SEC 2
uint8_t is_set_as_sec = 0;
void set_role(uint8_t bud_id, uint8_t role_pri)
{
    is_set_as_sec = role_pri ? ROLE_PRI : ROLE_SEC;
}

#define TEST_SEND_CLOSE 1 
#if TEST_SEND_CLOSE
uint8_t is_set_lid = 0;

void set_lid_close_once()
{
    is_set_lid = 1;
}
#endif

void budLR_cmd_tx(uint8_t bud,bud_cmd_t cmd)
{
    bud_str[bud].head1 = BUD_CMD_HEAD1;
    bud_str[bud].head2 = BUD_CMD_HEAD2;
    bud_str[bud].seq += 1;
    if(bud_str[bud].seq == 0x81)
        bud_str[bud].seq = 1;
    bud_str[bud].cmd = cmd;
    switch(cmd)
    {
        case cmd_50_key:
            bud_str[bud].load[0] = 1;//get_key();
            bud_str[bud].load_len= bud_str_load_len_base + 1;
            break;
        case cmd_52_wakeupble:
            bud_str[bud].load[0] = get_lid();
#if TEST_SEND_CLOSE
            if (is_set_lid)
            {
                is_set_lid = 0;
                bud_str[bud].load[0] = 0;
            }
#endif
            // bud_str[bud].load[0] = get_lid_state();
            bud_str[bud].load_len= bud_str_load_len_base + 1;
            break;
        case cmd_54_bat:
            bud_str[bud].load[0] = get_case_bat_soc();//get_bat_percent();//仓电量
            bud_str[bud].load[1] = get_case_charge_status();//仓充电状态
            bud_str[bud].load[2] = get_bud_charge_status(bud);//给耳机的充电状态
            bud_str[bud].load_len= bud_str_load_len_base + 3;

#if DEBUG_54_CMD
            DEBUG_LOG("[send bat- %s bat:%d, case:%d, bud:%d]\n", 
            bud == BUD_ID_LFET ? "LFET" : "RIGHT",
            bud_str[bud].load[0], bud_str[bud].load[1], bud_str[bud].load[2]);
#endif

            break;
        case cmd_56_case_lid:
            bud_str[bud].load[0] = get_lid(); ///1---开，0---关
  
            if(bud_flag[get_op_bud_ID(bud)]&BUD_FLAG_GET_BUD_INFO && bud_uart_is_connect(get_op_bud_ID(bud)))
            {
                // if(is_cmd_state())
                // {
                //     if(step_1[bud] == 1)
                //     {
                //         bud_info[get_op_bud_ID(bud)][BUD_INFO_LEN - 2] = 0xFF; // bat level
                //         bud_info[get_op_bud_ID(bud)][BUD_INFO_LEN - 1] = 0;
                //         step_1[bud] = 2;
                //     }
                //     else if(step_1[bud] == 2)
                //     {
                //         bud_info[get_op_bud_ID(bud)][BUD_INFO_LEN - 2] = 0xFF; // bat level
                //         bud_info[get_op_bud_ID(bud)][BUD_INFO_LEN - 1] = 2;
                //         step_1[bud] ++;
                //     }
                //     else if(step_1[bud] < 20)
                //     {
                //         bud_info[get_op_bud_ID(bud)][BUD_INFO_LEN - 1] = 2;
                //         step_1[bud] ++;
                //     }
                // }

                bud_str[bud].load_len= bud_str_load_len_base + 1 + BUD_INFO_LEN;
                // if(clear_mac_count)
                // {
                //     clear_mac_count --;
                //     memset(&(bud_info[get_op_bud_ID(bud)][0+6]), 0, 6);
                //     // bud_info[get_op_bud_ID(bud)][0+21] = 0x0B;//&= ~4;
                // }
                bytes_copy(&(bud_str[bud].load[1]),&(bud_info[get_op_bud_ID(bud)][0]),BUD_INFO_LEN);//发送对方的 57自己的
            }
            else
            {
                bud_str[bud].load_len= bud_str_load_len_base + 1;
            }
            break;
        case cmd_58:
            if(0x26 == get_cmd_58_send_len())//0x20
            {
                bud_str[bud].load_len = 0x20;
                bytes_copy(&(bud_str[bud].load[0]), &(bud_info[get_op_bud_ID(bud)][0]), BUD_INFO_LEN);
            }
            else if(0x0F == get_cmd_58_send_len())//0x09
            {
                bud_str[bud].load_len = 0x09;
                bytes_copy(&(bud_str[bud].load[0]), &(bud_info[get_op_bud_ID(bud)][0]), 6);
            }
            else if(0x13 == get_cmd_58_send_len())//0x0d
            {
                bud_str[bud].load_len = 0x0D;
                bytes_copy(&(bud_str[bud].load[0]), &(bud_info[get_op_bud_ID(bud)][0]), 6);
                bytes_copy(&(bud_str[bud].load[6]), &cmd58_str[bud][0], 4);
            }
            break;

        case cmd_60:
            bud_str[bud].load_len= bud_str_load_len_base ;
            break;
            
        case cmd_64_case_ver:
            bud_str[bud].load[0] = case_fw_versino[0];
            bud_str[bud].load[1] = case_fw_versino[1];
            bud_str[bud].load[2] = case_fw_versino[2];
            bud_str[bud].load[3] = case_hw_versino[0];
            bud_str[bud].load[4] = case_hw_versino[1];
            bud_str[bud].load[5] = case_hw_versino[2];
            bud_str[bud].load_len= bud_str_load_len_base + 6;

            if(is_dfu_tran[bud])
            {
                is_dfu_tran[bud] = 0;
                //FF BC 00 0F 59 64 00 09 02 00 06 02 00 00 39
                uint8_t cmd_64[6] = {0x02 ,0x00 ,0x06 ,0x02 ,0x00 ,0x00};
                bytes_copy(&(bud_str[bud].load[0]), cmd_64, 6);
            }
            break;

            // FF BC 00 0C 66 66 00 06 01 00 00 61
            // FF BC 00 09 66 67 00 03 8D

            // FF BC 00 0C 7B 66 00 06 02 00 00 B2 (2代)
            // FF BC 00 09 7B 67 00 03 E7
        case cmd_66:
            bud_str[bud].load[0] = is_budx_gen1(bud)?1:2;
            bud_str[bud].load[1] = 0;
            bud_str[bud].load[2] = 0;
            bud_str[bud].load_len= bud_str_load_len_base+3;
            break;
        case cmd_6A:
            bud_str[bud].load[0] = 1;
            bud_str[bud].load_len= bud_str_load_len_base+1;
            break;

        case cmd_5A_set_role:
            if (bud_uart_is_connect(BUD_ID_LFET) && bud_uart_is_connect(BUD_ID_RIGHT))
            {
                if ((bud_info[BUD_ID_LFET][BUD_FLAG_B1_POS] & BUD_FLAG_B1_MASTER) == (bud_info[BUD_ID_RIGHT][BUD_FLAG_B1_POS] & BUD_FLAG_B1_MASTER))//主从一样，修改主从
                {
                    if(BUD_ID_LFET==bud)
                    {
                        bud_str[bud].load[0] = 1;//1 role pri
                    }
                    else
                    {
                        bud_str[bud].load[0] = 0;//0 role sec
                    }
                }
            }
            else if (bud_uart_is_connect(bud))//单个耳机
            {
#if BUD_ROLE_CHG
                bud_str[bud].load[0] = 1;
#else
                bud_str[bud].load[0] = 0;
#endif
            }

            if(is_set_as_sec)
            {
#if BUD_ROLE_CHG
                bud_str[bud].load[0] = is_set_as_sec == ROLE_PRI ? 1 : 0; // 1 role send
#else
                bud_str[bud].load[0] = is_set_as_sec == ROLE_PRI ? 0 : 1; // 1 role send
#endif
                // bud_str[bud].load_len= bud_str_load_len_base + 1;
                is_set_as_sec = 0;
            }
            bud_str[bud].load_len = bud_str_load_len_base + 1;
            break;
        case cmd_96_sn:
            bud_str[bud].load_len= bud_str_load_len_base + 20;
            bytes_copy(&(bud_str[bud].load[0]), &case_sn[0], CASE_SN_LEN);
            break;

        case cmd_D0:
            bytes_copy(&(bud_str[bud].load[0]),&(bud_info[get_op_bud_ID(bud)][0]),BUD_INFO_LEN);//发送对方的 57自己的
            // bytes_copy(&(bud_str[bud].load[0]), &(bud_info[bud][0]), BUD_INFO_LEN); 
            // bytes_copy(&(bud_str[bud].load[12]), &(bud_info[get_op_bud_ID(bud)][12]), 6); 
            bud_str[bud].load_len = bud_str_load_len_base + BUD_INFO_LEN;
            break;

        //FF BC 00 10 09 D8 00 0A 01 7E 00 02 01 00 FD 64
        case cmd_D8:
            // bud_str[bud].seq = 0x50;
            //新的1，旧的2
            bud_str[bud].load[0] = is_bud_ver_new(bud)?1:2;//bud == BUD_ID_LFET ? 2 : 1;
            if (bud_update_get_flag(bud))
            {
                bud_update_set_flag(bud, 0);
                bytes_copy(&(bud_str[bud].load[1]), &bud_update[0], bud_update_get_len(bud));
                bud_str[bud].load_len = bud_str_load_len_base + bud_update_get_len(bud) + 1;
// #if DEBUG_DFU
//                 DEBUG_LOG("[DFU - D8(%s) - tran]\n",bud==BUD_ID_LFET?"L":"R");
// #endif

#if RESEND_DFU_CMD
                //FF BC 00 12 08 D8 00 0C 01 7E 00 04 05 00 00 1E D9 F3
                //----------------------------1~~~~~~~~~~~~~~~~~~~~8
                if(bud_update_get_len(bud) == 8 && bud_update[3] == 5)
                {
                    // dfu_trans_num = (bud_update[4] << 16) + (bud_update[5] << 8) + bud_update[6];
                    DEBUG_LOG("[DFU last: %x %x %x]\n",bud_update[4],bud_update[5],bud_update[6]); 
                    bytes_copy(&(bud_addr_last[0]), &bud_update[0], 8);
                    bud_set_addr_last(1);
                }
#endif
            }
            else
            {
                // FF BC 00 0A 50 D8 00 04 01 F5 //01
                bud_str[bud].load_len = bud_str_load_len_base + 1;
            }

#if RESEND_DFU_CMD
            //发送最后一包的请求
            if(bud_is_send_addr_last())
            {
                bud_set_send_addr_last(0);
                bytes_copy(&(bud_str[bud].load[1]), &bud_addr_last[0], 8);
                bud_str[bud].load_len = bud_str_load_len_base + 8 + 1;               
            }
#endif
            break;

        //FF BC 00 0B 0F DA 00 05 01 01 8C 
        //FF BC 00 0B 56 DA 00 05 02 00 4D 
        case cmd_DA:
            bud_str[bud].load[0] = is_bud_ver_new(bud)?1:2;
            bud_str[bud].load[1] = 1;
            bud_str[bud].load_len= bud_str_load_len_base + 2;
            break;

        case cmd_70_bud_sn:
            // FF B2 00 0C 7E 70 00 06 00 00 02 22
            // FF B2 00 16 7E 71 00 10 47 4E 32 4D 46 54 37 46 4A 4A 4E 56 00 75
            bud_str[bud].load[0] = 0;
            bud_str[bud].load[1] = 0;
            bud_str[bud].load[2] = 2;
            bud_str[bud].load_len= bud_str_load_len_base + 3;
            break;

        case cmd_7E:
            // FF BC 00 0A 7B 7E 00 04 08 1E （！！！！）SEC
            // FF BC 00 09 64 7E 00 03 31 （！！！）PRI
            if(bud_info[bud][BUD_FLAG_B1_POS]&BUD_FLAG_B1_MASTER == 0)
            {
                bud_str[bud].load[0] = 8;
                bud_str[bud].load_len = bud_str_load_len_base + 1;
            }
        case cmd_5E_ping:
        case cmd_5C_reset:        
        default://无参数命令集合，直接发送
            bud_str[bud].load_len= bud_str_load_len_base;
            break;
    }
    bud_str[bud].total_len = bud_str[bud].load_len + bud_str_total_len_base;
    ///bud_str[bud].crc = bud_crc((uint8_t *)&(bud_str[bud].head1), bud_str[bud].total_len -1);
    uint16ouint8_t(bud_str[bud].total_len,&(bud_str[bud].total_len_h),&(bud_str[bud].total_len_l));
    uint16ouint8_t(bud_str[bud].load_len,&(bud_str[bud].load_len_h),&(bud_str[bud].load_len_l));
    bud_str[bud].crc = bud_crc((uint8_t *)&(bud_str[bud].head1), bud_str[bud].total_len -1);
#if TEST_DFU
    if(event.test == 1)
    {
        if( bud_update_get_len(bud) >100 && bud_str[bud].load_len > 100)
        {
            event.test = 0;
            bud_str[bud].load[1] ++;
            DEBUG_LOG("[DFU test1]\n");
        }
    }
#endif

#if DEBUG_UART_DATA
    {
#if DEBUG_UART_SHORT
        DEBUG_LOG("[T1(%s)][%02X]\n",bud==BUD_ID_LFET?"l":"r", bud_str[bud].cmd);
#elif DEBUG_UART_FULL
        uint8_t *_s = &(bud_str[bud].head1);
        uint8_t len = bud_str[bud].total_len;
        if (len > 200)
            len = 200;
        DEBUG_LOG("[T1(%s)][",bud==BUD_ID_LFET?"l":"r");
        for (uint8_t i = 0; i < len-1; i++)
        {
            DEBUG_LOG("%02X ", _s[i]);
        }
        DEBUG_LOG("%02X",bud_str[bud].crc);
        DEBUG_LOG("][%02X]\n",_s[5]);
#else

        uint8_t _s[50];
        uint8_t len = bud_str[bud].total_len;
        if(len>16)len=16;
        memset(_s,0,50);
        memcpy(_s,(uint8_t *)&(bud_str[bud].head1), len);
        _s[len-1] = bud_str[bud].crc;

        DEBUG_LOG("[T1(%s)][%02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X][%02X]\n", 
        bud==BUD_ID_LFET?"l":"r",_s[0],_s[1],_s[2],_s[3],_s[4],_s[5],_s[6],_s[7],_s[8],_s[9],_s[10],_s[11],_s[12],_s[13],_s[14],_s[15],_s[16],_s[5]
        );
        
#endif
    }
#else
    // uart_debug_send((uint8_t *)&(bud_str[bud].head1),(bud_str[bud].total_len) - 1);
    // uart_debug_send((uint8_t *)&bud_str[bud].crc,1);
    // uart_debug_send(&bud,1);

#endif


    uart_buds_async_send(bud,(uint8_t *)&(bud_str[bud].head1),(bud_str[bud].total_len) - 1);
    uart_buds_async_send(bud,(uint8_t *)&bud_str[bud].crc,1);
    bud_flag[bud] |= BUD_FLAG_WAIT_RX;
}
#endif

void buffer_remove_head(uint8_t *buffer,uint16_t buffer_len,uint16_t remove_len)
{
    uint16_t i;
    
    for(i=0;i<(buffer_len - remove_len);i++)
    {
        buffer[i]=buffer[i+remove_len];
    }
}
// uint16_t uart_bud_receive_timeout(uint8_t bud,uint8_t *p_buff, uint16_t rx_length, uint16_t timeout_ms)
// {
//     uint16_t rx;
//     if(BUD_ID_LFET == bud)
//     {
//         rx=uart_budL_receive_timeout(p_buff,rx_length,timeout_ms);
//     }
//     else
//     {
//         rx=uart_budR_receive_timeout(p_buff,rx_length,timeout_ms);
//     }
//     return rx;
// }

// uint8_t bud_cmd_rx(uint8_t bud)
// {
//     uint16_t rx_len;
//     uint16_t i;
//     uint16_t temp;
//     BUD_STR_T *p_bud_str;
//     uint8_t err_code = 1;
    
//     p_bud_str = &bud_str[bud];
//     //if(BUD_ID_LFET == bud)
//     {
//         if( p_bud_str->rx_buffer_counter < BUD_RX_HEAD_BUFFER_LEN)
//         {
//             //每次固定接收6(BUD_RX_HEAD_BUFFER_LEN)字节，FF BC必须在此长度字节以内，如果FF BC被分割开，会接收失败
//             //连续同时串口收发，会丢数据，需避免同时收发，未来考虑是否增加DMA，加快收发效率
//             rx_len = uart_bud_receive_timeout(bud,&(p_bud_str->rx_buffer[p_bud_str->rx_buffer_counter]),BUD_RX_HEAD_BUFFER_LEN,50);
//             p_bud_str->rx_buffer_counter += rx_len;
//             if(p_bud_str->rx_buffer_counter>=2)
//             {
//                 temp = p_bud_str->rx_buffer_counter -1;
//                 for(i=0;i<temp;i++)
//                 {
//                     if((p_bud_str->rx_buffer[i]==BUD_CMD_HEAD1)&&(p_bud_str->rx_buffer[i+1]==BUD_CMD_HEAD2))
//                     {
//                         buffer_remove_head(p_bud_str->rx_buffer,p_bud_str->rx_buffer_counter,i);
//                         p_bud_str->rx_buffer_counter -= i;
//                     }
//                 }
//                 if((p_bud_str->rx_buffer[0]==BUD_CMD_HEAD1)&&(p_bud_str->rx_buffer[1]==BUD_CMD_HEAD2))
//                 {
//                 }
//                 else
//                 {
//                     p_bud_str->rx_buffer_counter = 0;
//                     err_code = 1;
//                 }
//             }
//         }
//         if( p_bud_str->rx_buffer_counter >= 4)//4 is contain length information
//         {
//             uint8touint16(&(p_bud_str->rx_total_len),p_bud_str->rx_buffer[2],p_bud_str->rx_buffer[3]);
//             if(p_bud_str->rx_total_len > BUD_RX_BUFFER_SIZE)
//             {
//                 p_bud_str->rx_buffer_counter = 0;
//                 memset(p_bud_str->rx_buffer,0,sizeof(p_bud_str->rx_buffer));
//             }
//             if(p_bud_str->rx_total_len > p_bud_str->rx_buffer_counter)
//             {
//                 rx_len = uart_bud_receive_timeout(bud,&(p_bud_str->rx_buffer[p_bud_str->rx_buffer_counter]),p_bud_str->rx_total_len-p_bud_str->rx_buffer_counter,100);
//                 p_bud_str->rx_buffer_counter += rx_len;
//             }
//             if(p_bud_str->rx_buffer_counter >= p_bud_str->rx_total_len)
//             {
//                 if(bud_crc(p_bud_str->rx_buffer,p_bud_str->rx_buffer_counter-1)==p_bud_str->rx_buffer[p_bud_str->rx_buffer_counter-1])
//                 {
//                     uint8touint16(&(p_bud_str->rx_load_len),p_bud_str->rx_buffer[6],p_bud_str->rx_buffer[7]);

//                     //--------------------------------------

// #if DEBUG_UART_DATA
//             {
// #if DEBUG_UART_SHORT
//                 DEBUG_LOG("[R1(%s)][%02X]\n",bud==BUD_ID_LFET?"l":"r", p_bud_str->rx_buffer[5]);
// #elif DEBUG_UART_FULL
//                 uint8_t *_s = p_bud_str->rx_buffer;
//                 uint8_t len = p_bud_str->rx_total_len;
//                 if (len > 200)
//                     len = 200;
//                 DEBUG_LOG("[R1(%s)][",bud==BUD_ID_LFET?"l":"r");
//                 for (uint8_t i = 0; i < len-1; i++)
//                 {
//                     DEBUG_LOG("%02X ", _s[i]);
//                 }
//                 DEBUG_LOG("][%02X]\n",_s[5]);
// #else
//                 uint8_t _s[50];
//                 uint8_t len = p_bud_str->rx_total_len;
//                 if(len>16)len=16;
//                 memset(_s,0,50);
//                 memcpy(_s, p_bud_str->rx_buffer, len);

//                 DEBUG_LOG("[R1(%s)][%02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X]\n", 
//                 bud==BUD_ID_LFET?"l":"r",_s[0],_s[1],_s[2],_s[3],_s[4],_s[5],_s[6],_s[7],_s[8],_s[9],_s[10],_s[11],_s[12],_s[13],_s[14],_s[15],_s[16]
//                 );
// #endif
//             }
// #else
//                     // uint8_t bud_rx;
//                     // uart_debug_send(p_bud_str->rx_buffer,p_bud_str->rx_total_len);//for debug,测试接收成功
//                     // bud_rx = bud|0x10;
//                     // uart_debug_send(&bud_rx,1);

// #endif
//                     //--------------------------------------


//                     bud_rx_cmd_handler(bud,(bud_cmd_t)p_bud_str->rx_buffer[5]);
//                     err_code = 0;
//                 }
//                 uart_budL_rx_flush();
//                 p_bud_str->rx_buffer_counter = 0;
//                 p_bud_str->rx_total_len = 0;
//             }
//         }
//     }
//     return err_code;
// }

uint8_t recv_timer = 10;
void set_bud_recv_time(uint8_t _timer)
{
    recv_timer = _timer;
}

uint8_t budLR_cmd_rx(uint8_t bud)
{
    uint16_t rx_len;
    uint16_t i;
    uint16_t temp;
    BUD_STR_T *p_bud_str;
    uint8_t err_code = 1;
    
    p_bud_str = &bud_str[bud];
    //if(BUD_ID_LFET == bud)
    {
        if( p_bud_str->rx_buffer_counter < BUD_RX_HEAD_BUFFER_LEN)
        {
            //每次固定接收6(BUD_RX_HEAD_BUFFER_LEN)字节，FF BC必须在此长度字节以内，如果FF BC被分割开，会接收失败
            //连续同时串口收发，会丢数据，需避免同时收发，未来考虑是否增加DMA，加快收发效率
            //rx_len = uart_bud_receive_timeout(bud,&(p_bud_str->rx_buffer[p_bud_str->rx_buffer_counter]),BUD_RX_HEAD_BUFFER_LEN,200);
            rx_len = uart_budLR_receive_timeout(&(p_bud_str->rx_buffer[p_bud_str->rx_buffer_counter]), BUD_RX_HEAD_BUFFER_LEN, recv_timer);
            p_bud_str->rx_buffer_counter += rx_len;
            if(p_bud_str->rx_buffer_counter>=2)
            {
                temp = p_bud_str->rx_buffer_counter -1;
                for(i=0;i<temp;i++)
                {
                    if((p_bud_str->rx_buffer[i]==BUD_CMD_HEAD1)&&(p_bud_str->rx_buffer[i+1]==BUD_CMD_HEAD2))
                    {
                        buffer_remove_head(p_bud_str->rx_buffer,p_bud_str->rx_buffer_counter,i);
                        p_bud_str->rx_buffer_counter -= i;
                    }
                }
                if((p_bud_str->rx_buffer[0]==BUD_CMD_HEAD1)&&(p_bud_str->rx_buffer[1]==BUD_CMD_HEAD2))
                {
                }
                else
                {
                    p_bud_str->rx_buffer_counter = 0;
                    err_code = 1;
                }
            }
        }
        if( p_bud_str->rx_buffer_counter >= 4)//4 is contain length information
        {
            uint8touint16(&(p_bud_str->rx_total_len),p_bud_str->rx_buffer[2],p_bud_str->rx_buffer[3]);
            if(p_bud_str->rx_total_len > BUD_RX_BUFFER_SIZE)
            {
                p_bud_str->rx_buffer_counter = 0;
                memset(p_bud_str->rx_buffer,0,sizeof(p_bud_str->rx_buffer));
            }
            if(p_bud_str->rx_total_len > p_bud_str->rx_buffer_counter)
            {
                //rx_len = uart_bud_receive_timeout(bud,&(p_bud_str->rx_buffer[p_bud_str->rx_buffer_counter]),p_bud_str->rx_total_len-p_bud_str->rx_buffer_counter,100);
                rx_len = uart_budLR_receive_timeout(&(p_bud_str->rx_buffer[p_bud_str->rx_buffer_counter]), p_bud_str->rx_total_len-p_bud_str->rx_buffer_counter, recv_timer);
                p_bud_str->rx_buffer_counter += rx_len;
            }
            if(p_bud_str->rx_buffer_counter >= p_bud_str->rx_total_len)
            {
                if(bud_crc(p_bud_str->rx_buffer,p_bud_str->rx_buffer_counter-1)==p_bud_str->rx_buffer[p_bud_str->rx_buffer_counter-1])
                {
                    uint8touint16(&(p_bud_str->rx_load_len),p_bud_str->rx_buffer[6],p_bud_str->rx_buffer[7]);
//                    uint8_t bud_rx;
                    ///uart_debug_send(p_bud_str->rx_buffer,p_bud_str->rx_total_len);//for debug,测试接收成功
//                    bud_rx = bud|0x10;
                    ///uart_debug_send(&bud_rx,1);


                    //--------------------------------------
#if DEBUG_UART_DATA
                    {
#if DEBUG_UART_SHORT
                        DEBUG_LOG("[R1(%s)][%02X]\n", bud == BUD_ID_LFET ? "l" : "r", p_bud_str->rx_buffer[5]);
#elif DEBUG_UART_FULL
                        uint8_t *_s = p_bud_str->rx_buffer;
                        uint8_t len = p_bud_str->rx_total_len;
                        if (len > 200)
                            len = 200;
                        DEBUG_LOG("[R1(%s)][", bud == BUD_ID_LFET ? "l" : "r");
                        for (uint8_t i = 0; i < len ; i++)
                        {
                            DEBUG_LOG("%02X ", _s[i]);
                        }
                        DEBUG_LOG("][%02X]\n", _s[5]);
#else
                        uint8_t _s[50];
                        uint8_t len = p_bud_str->rx_total_len;
                        if (len > 16)
                            len = 16;
                        memset(_s, 0, 50);
                        memcpy(_s, p_bud_str->rx_buffer, len);

                        DEBUG_LOG("[R1(%s)][%02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X]\n",
                                  bud == BUD_ID_LFET ? "l" : "r", _s[0], _s[1], _s[2], _s[3], _s[4], _s[5], _s[6], _s[7], _s[8], _s[9], _s[10], _s[11], _s[12], _s[13], _s[14], _s[15], _s[16]);
#endif
                    }
#else
//                    uint8_t bud_rx;
//                    uart_debug_send(p_bud_str->rx_buffer, p_bud_str->rx_total_len); // for debug,测试接收成功
//                    bud_rx = bud | 0x10;
//                    uart_debug_send(&bud_rx, 1);

#endif
                    //--------------------------------------

                    bud_rx_cmd_handler(bud,(bud_cmd_t)p_bud_str->rx_buffer[5]);
                    err_code = 0;
                }
                // // uart_budL_rx_flush();
                // uart_budLR_rx_flush();
                // p_bud_str->rx_buffer_counter = 0;
                // p_bud_str->rx_total_len = 0;
            }
        }
        // uart_budL_rx_flush();
        uart_budLR_rx_flush();
        p_bud_str->rx_buffer_counter = 0;
        p_bud_str->rx_total_len = 0;
    }
    return err_code;
}

#if 0
void debugtobudL(void)
{
    uint16_t rx_len;
    uint8_t buffer[50];
    
    gpio_on(DEAD_CASE_L_PORT,DEAD_CASE_L_PIN);//LDO
    gpio_on(BOOST_EN_PORT,BOOST_EN_PIN);//BOOST 5V
    gpio_on(BOOST_EN_LEFT_PORT,BOOST_EN_LEFT_PIN);//boost en loadswitch
    gpio_on(BUD_PRECHG_LEFT_PORT,BUD_PRECHG_LEFT_PIN);//pre charge
    gpio_on(BUD_EN_LEFT_PORT,BUD_EN_LEFT_PIN);//bud en
    while(1)
    {
        rx_len = uart_debug_receive_timeout(buffer, sizeof(buffer), 10);
        if(rx_len)
        {
            uart_budL_send(buffer,rx_len);
        }
        rx_len = uart_budL_receive_timeout(buffer, sizeof(buffer), 10);
        if(rx_len)
        {
            uart_debug_send(buffer,rx_len);
        }
    }
}

void debugtobudR(void)
{
    uint16_t rx_len;
    uint8_t buffer[50];
    
    gpio_on(DEAD_CASE_L_PORT,DEAD_CASE_L_PIN);//LDO
    gpio_on(BOOST_EN_PORT,BOOST_EN_PIN);//BOOST 5V
    gpio_on(BOOST_EN_RIGHT_PORT,BOOST_EN_RIGHT_PIN);//boost en loadswitch
    gpio_on(BUD_PRECHG_RIGHT_PORT,BUD_PRECHG_RIGHT_PIN);//pre charge
    gpio_on(BUD_EN_RIGHT_PORT,BUD_EN_RIGHT_PIN);//bud en
    while(1)
    {
        rx_len = uart_debug_receive_timeout(buffer, sizeof(buffer), 10);
        if(rx_len)
        {
            uart_budR_send(buffer,rx_len);
        }
        rx_len = uart_budR_receive_timeout(buffer, sizeof(buffer), 10);
        if(rx_len)
        {
            uart_debug_send(buffer,rx_len);
        }
    }
}


void debugtobudLR(void)
{
    uint16_t rx_len;
    uint8_t buffer[100];
    uint8_t buffer0[5]={0,0,0,0,0};
    uint8_t buffer1[5]={1,1,1,1,1};
    
    gpio_on(DEAD_CASE_L_PORT,DEAD_CASE_L_PIN);//LDO
    gpio_on(BOOST_EN_PORT,BOOST_EN_PIN);//BOOST 5V
    gpio_on(BOOST_EN_LEFT_PORT,BOOST_EN_LEFT_PIN);//boost en loadswitch
    gpio_on(BUD_PRECHG_LEFT_PORT,BUD_PRECHG_LEFT_PIN);//pre charge
    gpio_on(BUD_EN_LEFT_PORT,BUD_EN_LEFT_PIN);//bud en
    
    gpio_on(DEAD_CASE_L_PORT,DEAD_CASE_L_PIN);//LDO
    gpio_on(BOOST_EN_PORT,BOOST_EN_PIN);//BOOST 5V
    gpio_on(BOOST_EN_RIGHT_PORT,BOOST_EN_RIGHT_PIN);//boost en loadswitch
    gpio_on(BUD_PRECHG_RIGHT_PORT,BUD_PRECHG_RIGHT_PIN);//pre charge
    gpio_on(BUD_EN_RIGHT_PORT,BUD_EN_RIGHT_PIN);//bud en
    while(1)
    {
        rx_len = uart_debug_receive_timeout(buffer, sizeof(buffer), 10);
        if(rx_len)
        {
            if(buffer[0]==0)
            {
                buffer_remove_head(buffer,rx_len,1);
                rx_len--;
                uart_budL_send(buffer,rx_len);
            }
            else if(buffer[0]==1)
            {
                buffer_remove_head(buffer,rx_len,1);
                rx_len--;
                uart_budR_send(buffer,rx_len);
            } else
            {
                uart_budL_send(buffer,rx_len);
                uart_budR_send(buffer,rx_len);
            }
            if((rx_len==3)&&(buffer[0]==02)&&(buffer[1]==01))
            {
                gpio_off(BOOST_EN_LEFT_PORT,BOOST_EN_LEFT_PIN);//boost en loadswitch
                gpio_off(BOOST_EN_RIGHT_PORT,BOOST_EN_RIGHT_PIN);//boost en loadswitch
                delay_ms(buffer[2]*10);//10ms 不唤醒，15~16ms是临界值，20ms能唤醒，使用50ms保证唤醒
                gpio_on(BOOST_EN_LEFT_PORT,BOOST_EN_LEFT_PIN);//boost en loadswitch
                gpio_on(BOOST_EN_RIGHT_PORT,BOOST_EN_RIGHT_PIN);//boost en loadswitch

            }
            delay_us(10);
        }
        rx_len = uart_budL_receive_timeout(buffer, sizeof(buffer), 20);
        if(rx_len)
        {
            uart_debug_send(buffer0,5);
            uart_debug_send(buffer,rx_len);
        }
        rx_len = uart_budR_receive_timeout(buffer, sizeof(buffer), 20);
        if(rx_len)
        {
            uart_debug_send(buffer1,5);
            uart_debug_send(buffer,rx_len);
        }
    }
}
#endif

// void send_lid_open_event_to_buds(void)
// {	
// 	// // bud_wakeup(BUD_ID_LFET);
// 	// bud_cmd_tx(BUD_ID_LFET, cmd_5E_ping);
// 	// bud_cmd_rx(BUD_ID_LFET);
//     // delay_ms(10);
// 	// bud_cmd_tx(BUD_ID_LFET, cmd_64_case_ver);
// 	// bud_cmd_rx(BUD_ID_LFET);
//     // delay_ms(10);
// 	// // bud_cmd_tx(BUD_ID_LFET, cmd_96_sn);
// 	// // bud_cmd_rx(BUD_ID_LFET);	
// 	// bud_cmd_tx(BUD_ID_LFET, cmd_54_bat);
// 	// bud_cmd_rx(BUD_ID_LFET);
//     // delay_ms(10);
// 	// bud_cmd_tx(BUD_ID_LFET, cmd_56_case_lid);
// 	// bud_cmd_rx(BUD_ID_LFET);
//     // delay_ms(10);
// 	// bud_cmd_tx(BUD_ID_LFET, cmd_52_wakeupble);
// 	// bud_cmd_rx(BUD_ID_LFET);	
//     // delay_ms(10);

// 	// bud_cmd_tx(BUD_ID_LFET, cmd_56_case_lid);
// 	// bud_cmd_rx(BUD_ID_LFET);
	
// 	// bud_wakeup(BUD_ID_RIGHT);
//     delay_ms(10);
// 	bud_cmd_tx(BUD_ID_RIGHT, cmd_5E_ping);
// 	bud_cmd_rx(BUD_ID_RIGHT);
//     delay_ms(10);

// 	bud_cmd_tx(BUD_ID_RIGHT, cmd_64_case_ver);
// 	bud_cmd_rx(BUD_ID_RIGHT);
// 	delay_ms(10);

//     // bud_cmd_tx(BUD_ID_LFET, cmd_96_sn);
// 	// bud_cmd_rx(BUD_ID_LFET);	
// 	bud_cmd_tx(BUD_ID_RIGHT, cmd_54_bat);
// 	bud_cmd_rx(BUD_ID_RIGHT);
// 	delay_ms(10);

//     bud_cmd_tx(BUD_ID_RIGHT, cmd_56_case_lid);
// 	bud_cmd_rx(BUD_ID_RIGHT);
// 	delay_ms(10);

//     bud_cmd_tx(BUD_ID_RIGHT, cmd_52_wakeupble);
// 	bud_cmd_rx(BUD_ID_RIGHT);	
//     delay_ms(10);

//     bud_cmd_tx(BUD_ID_RIGHT, cmd_56_case_lid);
// 	bud_cmd_rx(BUD_ID_RIGHT);
//     delay_ms(10);
// }

#if 0
void bud_cmd_test(void)
{
    uint8_t test_str[]={0xFF, 0xBC, 0x00, 0x09, 0x02, 0x5E, 0x00, 0x03 ,0xB6 };
    uint8_t test_str_bat[]={0xFF,0xBC,0x00,0x0C,0x45,0x54,0x00,0x06,0x0F,0x02,0x01,0xD5};
    __IO uint8_t crc;
		uint16_t det_coutn=0;
		
    crc = bud_crc(test_str,8);
    bud_wakeup(BUD_ID_LFET);
    bud_wakeup(BUD_ID_RIGHT);
//    debugtobudL();
//    debugtobudR();
    // debugtobudLR();
    // while(1)
    // {
    //     delay_ms(500);
    //     gpio_on(DEAD_CASE_L_PORT,DEAD_CASE_L_PIN);//LDO
    //     gpio_on(BOOST_EN_PORT,BOOST_EN_PIN);//BOOST 5V
    //     gpio_on(BOOST_EN_LEFT_PORT,BOOST_EN_LEFT_PIN);//boost en loadswitch
    //     gpio_on(BUD_PRECHG_LEFT_PORT,BUD_PRECHG_LEFT_PIN);//pre charge
    //     gpio_on(BUD_EN_LEFT_PORT,BUD_EN_LEFT_PIN);//bud en
    //     bud_cmd_tx(BUD_ID_LFET,cmd_5E_ping);
    //     bud_cmd_rx(BUD_ID_LFET);
    // }

    // //测试IO 
    // while(1)
    // {
    //     delay_ms(1000);
    //     boost_en();
    //     gpio_on(BOOST_EN_PORT,BOOST_EN_PIN);//BOOST 5V
    //     delay_ms(1000);
    //     gpio_off(BOOST_EN_PORT,BOOST_EN_PIN);//BOOST 5V
    // }

    //全部初始化+拉高
    ldo_en();
    boost_en();   
    // boost_dis(); 
    bud_boost_right_en();
    // bud_prechg_right_en();
    bud_prechg_right_dis();
    bud_uart_right_dis();

    bud_boost_left_en();
    // bud_prechg_left_en();
    bud_prechg_left_dis();
    bud_uart_left_dis();
    
    // while(1)//心跳
    // {        
    //     delay_ms(500);

    //     gpio_on(DEAD_CASE_L_PORT,DEAD_CASE_L_PIN);//LDO
    //     gpio_on(BOOST_EN_PORT,BOOST_EN_PIN);//BOOST 5V
    //     gpio_on(BOOST_EN_RIGHT_PORT,BOOST_EN_RIGHT_PIN);//boost en loadswitch
    //     gpio_on(BUD_PRECHG_RIGHT_PORT,BUD_PRECHG_RIGHT_PIN);//pre charge
    //     gpio_on(BUD_EN_RIGHT_PORT,BUD_EN_RIGHT_PIN);//bud en
    //     bud_cmd_tx(BUD_ID_RIGHT,cmd_5E_ping);
    //     bud_cmd_rx(BUD_ID_RIGHT);
    // }

    // bud_state[BUD_ID_LFET] = bud_state_wakeup;
    // bud_state[BUD_ID_RIGHT] = bud_state_wakeup;
    while(1)//开盖
    {        
        // delay_ms(10);

        // bud_manage();
        send_lid_open_event_to_buds();
    }




    while(1)
    {//充电
        lightning_en_cmd(ACC1_ID0_PORT,ACC1_ID0_PIN);
        lightning_en_cmd(ACC2_ID1_PORT,ACC2_ID1_PIN);
        
//        gpio_toggle(LED_RED_PORT,LED_RED_PIN);
//        gpio_toggle(LED_BLUE_PORT,LED_BLUE_PIN);
//        gpio_toggle(LED_GREEN_PORT,LED_GREEN_PIN);

        gpio_on(DEAD_CASE_L_PORT,DEAD_CASE_L_PIN);//LDO
        gpio_on(BOOST_EN_PORT,BOOST_EN_PIN);//BOOST 5V
        gpio_on(BOOST_EN_RIGHT_PORT,BOOST_EN_RIGHT_PIN);//boost en loadswitch
        gpio_on(BUD_PRECHG_RIGHT_PORT,BUD_PRECHG_RIGHT_PIN);//pre charge
        gpio_on(BUD_EN_RIGHT_PORT,BUD_EN_RIGHT_PIN);//bud en
        delay_ms(500);
//        uart_debug_send(test_str,9);
        //bud_cmd_tx(BUD_ID_RIGHT,cmd_5E_ping);
        uart_budL_send(test_str_bat,12);
        bud_cmd_rx(BUD_ID_RIGHT);
        
        
        lightning_en_cmd(ACC1_ID0_PORT,ACC1_ID0_PIN);
        lightning_en_cmd(ACC2_ID1_PORT,ACC2_ID1_PIN);
        
//        gpio_toggle(LED_RED_PORT,LED_RED_PIN);
//        gpio_toggle(LED_BLUE_PORT,LED_BLUE_PIN);
//        gpio_toggle(LED_GREEN_PORT,LED_GREEN_PIN);

        gpio_on(DEAD_CASE_L_PORT,DEAD_CASE_L_PIN);//LDO
        gpio_on(BOOST_EN_PORT,BOOST_EN_PIN);//BOOST 5V
        gpio_on(BOOST_EN_LEFT_PORT,BOOST_EN_LEFT_PIN);//boost en loadswitch
        gpio_on(BUD_PRECHG_LEFT_PORT,BUD_PRECHG_LEFT_PIN);//pre charge
        gpio_on(BUD_EN_LEFT_PORT,BUD_EN_LEFT_PIN);//bud en
//        delay_ms(500);
//        uart_debug_send(test_str,9);
        //bud_cmd_tx(BUD_ID_LFET,cmd_5E_ping);
        uart_budR_send(test_str_bat,12);
        bud_cmd_rx(BUD_ID_LFET);
    }
    while(1)
    { //测试充电
        lightning_en_cmd(ACC1_ID0_PORT,ACC1_ID0_PIN);
        lightning_en_cmd(ACC2_ID1_PORT,ACC2_ID1_PIN);
        
//        gpio_toggle(LED_RED_PORT,LED_RED_PIN);
//        gpio_toggle(LED_BLUE_PORT,LED_BLUE_PIN);
//        gpio_toggle(LED_GREEN_PORT,LED_GREEN_PIN);

        gpio_on(DEAD_CASE_L_PORT,DEAD_CASE_L_PIN);//LDO
        gpio_on(BOOST_EN_PORT,BOOST_EN_PIN);//BOOST 5V
        gpio_on(BOOST_EN_LEFT_PORT,BOOST_EN_LEFT_PIN);//boost en loadswitch
        gpio_on(BUD_PRECHG_LEFT_PORT,BUD_PRECHG_LEFT_PIN);//pre charge
        gpio_on(BUD_EN_LEFT_PORT,BUD_EN_LEFT_PIN);//bud en
//        delay_ms(500);
//        uart_debug_send(test_str,9);
//        bud_cmd_tx(BUD_ID_LFET,cmd_5E_ping);
        bud_cmd_rx(BUD_ID_LFET);
    }
    while(1)
    {//
        gpio_on(BUD_PRECHG_LEFT_PORT,BUD_PRECHG_LEFT_PIN);
        gpio_on(BUD_PRECHG_RIGHT_PORT,BUD_PRECHG_RIGHT_PIN);
			
        delay_10us(30);//300us
        while(GPIO_ReadInputDataBit(BUD_DET_RET_LEFT_PORT,BUD_DET_RET_LEFT_PIN)==1)
        {
                det_coutn++;
                delay_ms(1);
        }
        if(det_coutn>=2)
        {
            while(GPIO_ReadInputDataBit(BUD_DET_RET_LEFT_PORT,BUD_DET_RET_LEFT_PIN)==0)
            {
                gpio_on(BUD_PRECHG_LEFT_PORT,BUD_PRECHG_LEFT_PIN);
                gpio_on(BUD_PRECHG_RIGHT_PORT,BUD_PRECHG_RIGHT_PIN);
                delay_ms(100);
                uart_debug_send(test_str,9);
                bud_cmd_tx(BUD_ID_LFET,cmd_5E_ping);
                bud_cmd_rx(BUD_ID_LFET);
            }
        }
        det_coutn = 0;
//			
//				delay_ms(20);
//				while(GPIO_ReadInputDataBit(BUD_DET_RET_LEFT_PORT,BUD_DET_RET_LEFT_PIN)==0)
//				{
//						gpio_on(BUD_PRECHG_LEFT_PORT,BUD_PRECHG_LEFT_PIN);
//						gpio_on(BUD_PRECHG_RIGHT_PORT,BUD_PRECHG_RIGHT_PIN);
//						delay_ms(100);
//						uart_debug_send(test_str,9);
//						bud_cmd_tx(BUD_ID_LFET,cmd_5E_ping);
//						bud_cmd_rx(BUD_ID_LFET);
//				}
        gpio_off(BUD_PRECHG_LEFT_PORT,BUD_PRECHG_LEFT_PIN);
        gpio_off(BUD_PRECHG_RIGHT_PORT,BUD_PRECHG_RIGHT_PIN);
        delay_ms(250);
    }
}

#endif
