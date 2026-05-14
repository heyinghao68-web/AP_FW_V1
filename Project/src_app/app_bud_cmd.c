
#include "app_bud_cmd.h"

#define bud_str_load_len_base 3//cmd + load len
#define bud_str_total_len_base 6//head1, head2,total len 2, seq,crc

// const uint8_t case_fw_versino[3]={1,8,7};
#if SUPPORT_P2_TEST 
// const uint8_t case_fw_versino[3]={0x36,0x1A,0};//手机上显示
const uint8_t case_fw_versino[3]={0x51,0x07,0};//手机上显示
const uint8_t case_hw_versino[3]={2,7,7};
#else
#if PRO1_VER
const uint8_t case_fw_versino[3]={1,4,1};//手机上显示
#elif V3_VER
const uint8_t case_fw_versino[3]={60,85,0};//手机上显示
#elif  D1_GF
const uint8_t case_fw_versino[3]={1,9,4};
#else
const uint8_t case_fw_versino[3]={1,7,7};
#endif

#if PRO1_VER
const uint8_t case_hw_versino[3]={2,6,7};
#else
const uint8_t case_hw_versino[3]={0,0,1};
#endif
#endif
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


#if SUPPORT_P2_CMD12
extern uint8_t bud_info_cmd13_recv[200]; 
extern uint8_t bud_info_cmd13_len; 
#endif

#if SUPPORT_P2
BUD_STR_2_T bud_str_2;
#if SUPPORT_P2_USE_P1
uint8_t _is_using_p2 = 0;
#else
uint8_t _is_using_p2 = 1;
#endif
uint8_t is_using_p2(void)
{
    return _is_using_p2;
}

void check_to_use_p2()
{
    uint8_t err_count = 0;
    if ((app_bud_is_inbox(BUD_ID_LFET) && bud_uart_is_connect(BUD_ID_LFET) == 0) && 
    app_bud_is_inbox(BUD_ID_RIGHT) && bud_uart_is_connect(BUD_ID_RIGHT) == 0)
    {
        err_count++;
    }
}

void set_using_p2(uint8_t _en)
{
    _is_using_p2 = _en;
}
#endif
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

#if DEBUG_UART_CMD_FILTER
    uint8_t filter_cmds[]  = {cmd_64_case_ver,cmd_65};
#endif
#if SUPPORT_P2
unsigned int crc_32(char *msg, unsigned int len)
{
     static const unsigned int crcTable[] =
        {0x00000000, 0x04c11db7, 0x09823b6e, 0x0d4326d9, 0x130476dc, 0x17c56b6b, 0x1a864db2, 0x1e475005,
         0x2608edb8, 0x22c9f00f, 0x2f8ad6d6, 0x2b4bcb61, 0x350c9b64, 0x31cd86d3, 0x3c8ea00a, 0x384fbdbd,
         0x4c11db70, 0x48d0c6c7, 0x4593e01e, 0x4152fda9, 0x5f15adac, 0x5bd4b01b, 0x569796c2, 0x52568b75,
         0x6a1936c8, 0x6ed82b7f, 0x639b0da6, 0x675a1011, 0x791d4014, 0x7ddc5da3, 0x709f7b7a, 0x745e66cd,
         0x9823b6e0, 0x9ce2ab57, 0x91a18d8e, 0x95609039, 0x8b27c03c, 0x8fe6dd8b, 0x82a5fb52, 0x8664e6e5,
         0xbe2b5b58, 0xbaea46ef, 0xb7a96036, 0xb3687d81, 0xad2f2d84, 0xa9ee3033, 0xa4ad16ea, 0xa06c0b5d,
         0xd4326d90, 0xd0f37027, 0xddb056fe, 0xd9714b49, 0xc7361b4c, 0xc3f706fb, 0xceb42022, 0xca753d95,
         0xf23a8028, 0xf6fb9d9f, 0xfbb8bb46, 0xff79a6f1, 0xe13ef6f4, 0xe5ffeb43, 0xe8bccd9a, 0xec7dd02d,
         0x34867077, 0x30476dc0, 0x3d044b19, 0x39c556ae, 0x278206ab, 0x23431b1c, 0x2e003dc5, 0x2ac12072,
         0x128e9dcf, 0x164f8078, 0x1b0ca6a1, 0x1fcdbb16, 0x018aeb13, 0x054bf6a4, 0x0808d07d, 0x0cc9cdca,
         0x7897ab07, 0x7c56b6b0, 0x71159069, 0x75d48dde, 0x6b93dddb, 0x6f52c06c, 0x6211e6b5, 0x66d0fb02,
         0x5e9f46bf, 0x5a5e5b08, 0x571d7dd1, 0x53dc6066, 0x4d9b3063, 0x495a2dd4, 0x44190b0d, 0x40d816ba,
         0xaca5c697, 0xa864db20, 0xa527fdf9, 0xa1e6e04e, 0xbfa1b04b, 0xbb60adfc, 0xb6238b25, 0xb2e29692,
         0x8aad2b2f, 0x8e6c3698, 0x832f1041, 0x87ee0df6, 0x99a95df3, 0x9d684044, 0x902b669d, 0x94ea7b2a,
         0xe0b41de7, 0xe4750050, 0xe9362689, 0xedf73b3e, 0xf3b06b3b, 0xf771768c, 0xfa325055, 0xfef34de2,
         0xc6bcf05f, 0xc27dede8, 0xcf3ecb31, 0xcbffd686, 0xd5b88683, 0xd1799b34, 0xdc3abded, 0xd8fba05a,
         0x690ce0ee, 0x6dcdfd59, 0x608edb80, 0x644fc637, 0x7a089632, 0x7ec98b85, 0x738aad5c, 0x774bb0eb,
         0x4f040d56, 0x4bc510e1, 0x46863638, 0x42472b8f, 0x5c007b8a, 0x58c1663d, 0x558240e4, 0x51435d53,
         0x251d3b9e, 0x21dc2629, 0x2c9f00f0, 0x285e1d47, 0x36194d42, 0x32d850f5, 0x3f9b762c, 0x3b5a6b9b,
         0x0315d626, 0x07d4cb91, 0x0a97ed48, 0x0e56f0ff, 0x1011a0fa, 0x14d0bd4d, 0x19939b94, 0x1d528623,
         0xf12f560e, 0xf5ee4bb9, 0xf8ad6d60, 0xfc6c70d7, 0xe22b20d2, 0xe6ea3d65, 0xeba91bbc, 0xef68060b,
         0xd727bbb6, 0xd3e6a601, 0xdea580d8, 0xda649d6f, 0xc423cd6a, 0xc0e2d0dd, 0xcda1f604, 0xc960ebb3,
         0xbd3e8d7e, 0xb9ff90c9, 0xb4bcb610, 0xb07daba7, 0xae3afba2, 0xaafbe615, 0xa7b8c0cc, 0xa379dd7b,
         0x9b3660c6, 0x9ff77d71, 0x92b45ba8, 0x9675461f, 0x8832161a, 0x8cf30bad, 0x81b02d74, 0x857130c3,
         0x5d8a9099, 0x594b8d2e, 0x5408abf7, 0x50c9b640, 0x4e8ee645, 0x4a4ffbf2, 0x470cdd2b, 0x43cdc09c,
         0x7b827d21, 0x7f436096, 0x7200464f, 0x76c15bf8, 0x68860bfd, 0x6c47164a, 0x61043093, 0x65c52d24,
         0x119b4be9, 0x155a565e, 0x18197087, 0x1cd86d30, 0x029f3d35, 0x065e2082, 0x0b1d065b, 0x0fdc1bec,
         0x3793a651, 0x3352bbe6, 0x3e119d3f, 0x3ad08088, 0x2497d08d, 0x2056cd3a, 0x2d15ebe3, 0x29d4f654,
         0xc5a92679, 0xc1683bce, 0xcc2b1d17, 0xc8ea00a0, 0xd6ad50a5, 0xd26c4d12, 0xdf2f6bcb, 0xdbee767c,
         0xe3a1cbc1, 0xe760d676, 0xea23f0af, 0xeee2ed18, 0xf0a5bd1d, 0xf464a0aa, 0xf9278673, 0xfde69bc4,
         0x89b8fd09, 0x8d79e0be, 0x803ac667, 0x84fbdbd0, 0x9abc8bd5, 0x9e7d9662, 0x933eb0bb, 0x97ffad0c,
         0xafb010b1, 0xab710d06, 0xa6322bdf, 0xa2f33668, 0xbcb4666d, 0xb8757bda, 0xb5365d03, 0xb1f740b4};
         
    unsigned long crc = 0;
    for (int n = 0; n < len; n++)
    {
    	uint8_t c = msg[n] & 0xff;
        crc = crcTable[(crc >> 24) ^ c] ^ (crc << 8);
    }
    return crc^ 0xFFFFFFFF;
}
#endif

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

#if SUPPORT_P2
    if(is_using_p2())
    {
        uart_bud_send(bud, (uint8_t *)&(bud_str_2.head1), (bud_str_2.total_len) - 4);
        uart_bud_send(bud, (uint8_t *)&(bud_str_2.crc), 4);
    }
    else
    {
        uart_bud_send(bud, (uint8_t *)&(bud_str[bud].head1), (bud_str[bud].total_len) - 1);
        uart_bud_send(bud, (uint8_t *)&bud_str[bud].crc, 1);
    }
#else
    uart_bud_send(bud,(uint8_t *)&(bud_str[bud].head1),(bud_str[bud].total_len) - 1);
    uart_bud_send(bud,(uint8_t *)&bud_str[bud].crc,1);
#endif


#if DEBUG_UART_DATA
#if DEBUG_UART_CMD_FILTER
    uint8_t _en = 0;
    for (uint8_t i = 0; i < sizeof(filter_cmds); i++)
    {
#if SUPPORT_P2
        if (is_using_p2())
        {

            if (filter_cmds[i] == bud_str_2.cmd)
                _en = 1;
        }
        else
        {
            if (filter_cmds[i] == bud_str[bud].cmd)
                _en = 1;
        }
#else
        if (filter_cmds[i] == bud_str[bud].cmd)
            _en = 1;
#endif
    }
    
    if(_en)
#endif
    {
#if SUPPORT_P2
        uint8_t *_s;
        uint8_t len;
        if (is_using_p2())
        {
            _s = &(bud_str_2.head1);
            len = bud_str_2.total_len - 4;
            if (len > 200)
                len = 200;
            DEBUG_LOG("[T2(%s)][", bud == BUD_ID_LFET ? "l" : "r");
            for (uint8_t i = 0; i < len; i++)
            {
                DEBUG_LOG("%02X ", _s[i]);
            }
            for (uint8_t i = 0; i < 4; i++)
            {
                DEBUG_LOG("%02X_", bud_str_2.crc[i]);
            }
            DEBUG_LOG("][%02X]\n", _s[5]);
        }
        else
        {
            _s = &(bud_str[bud].head1);
            len = bud_str[bud].total_len;
            if (len > 6)
                len = 6;
            DEBUG_LOG("[T2(%s)][", bud == BUD_ID_LFET ? "l" : "r");
            for (uint8_t i = 0; i < len - 1; i++)
            {
                DEBUG_LOG("%02X ", _s[i]);
            }
            // DEBUG_LOG("%02X",bud_str[bud].crc);
            DEBUG_LOG("][%02X]\n", _s[5]);
        }
#else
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
#endif //SUPPORT_P2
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


#if SUPPORT_P2_CMD12
extern u8 couple_info_exchange_step[];
// u8 is_wait_58_l28_p2_feedback = 0;
// u8 is_wait_58_l28_p2_feedback_step = 0;


//  FF B2 38 00 07 0C 03 01 30 30 30 30 30 38 34 34 38 35 30 37 39 20 52 20 42 75 64 20 73 65 74 20 73 74 61 74 65 3A 20 66 69 72 73 74 20 63 6F 6E 6E 65 63 74 42 F4 E6 F5  FF B2 38 00 07 0C 03 01 30 30 30 30 30 38 34 34 38 35 30 37 39 20 52 20 42 75 64 20 73 65 74 20 73 74 61 74 65 3A 20 66 69 72 73 74 20 63 6F 6E 6E 65 63 74 42 F4 E6 F5
// 80000084485079 R Bud set state: first connectBl

//const u8 _0c_1[] = {0xFF, 0xB2, 0x38, 0x00, 0x07, 0x0C, 0x03, 0x01, 0x30, 0x30, 0x30, 0x30, 0x30, 0x38, 0x34, 0x34, 0x38, 0x35, 0x30, 0x37, 0x39, 0x20, 0x52, 0x20, 0x42, 0x75, 0x64, 0x20, 0x73, 0x65, 0x74, 0x20, 0x73, 0x74, 0x61, 0x74, 0x65, 0x3A, 0x20, 0x66, 0x69, 0x72, 0x73, 0x74, 0x20, 0x63, 0x6F, 0x6E, 0x6E, 0x65, 0x63, 0x74, 0x42, 0xF4, 0xE6, 0xF5};
////-----------------------------------------------------| x   |load[0]
////-----------------------------------------------------------------------------------------------------------------------------------------------------|R

#define S_0C_1 "%013d %s Bud set state: first connect"
#define S_0C_2 "%013d %s Bud set state: not charging"
#define S_0C_3 "%013d %s Bud ULP Not Ready: Bud: oob:0, obc_rdy:0, data_valid:1, chg_st_rdy:1, bt:0, ba:0, my_bud:1; Case: pwr:0, lid:1, ggSoC:%d, uiSoC:%d, fwup:0, ttr:0"
#define S_0C_4 "%013d %s Bud ULP Not Ready. 30s Met: lid:0, fwup:1, bt:1, power:1, debounce_done:1; in_case_2_hr:0, t_remaining(s):7199"

#endif



#if SUPPORT_P2_TEST
u8 cmd_1e_step = 0;
void set_cmd_1e_step(uint8_t step)
{
    cmd_1e_step = step;
}
u8 cmd_1C_step = 0;
void set_cmd_1c_step(uint8_t step)
{
    cmd_1C_step = step;
}
//--------
u8 cmd_16_step = 0;
void set_cmd_16_step(uint8_t step)
{
    cmd_16_step = step;
}
//-------------

u8 cmd_6A_step = 0;
void set_cmd_6a_step(uint8_t step)
{
    cmd_6A_step = step;
}
//------------
u8 cmd_58_step = 0;
void set_cmd_58_step(uint8_t step)
{
    cmd_58_step = step;
}
//------------
u8 cmd_00_step = 1;
void set_cmd_00_step(uint8_t step)
{
    cmd_00_step = step;
}
//-----------
u8 cmd_02_step = 0;
void set_cmd_02_step(uint8_t step)
{
    cmd_02_step = step;
}

//-----------
u8 cmd_0c_step = 0;
void set_cmd_0c_step(uint8_t step)
{
    cmd_0c_step = step;
}
//------------
u8 cmd_66_step = 0;
void set_cmd_66_step(uint8_t step)
{
    cmd_66_step = step;
}
//------------
#endif
#if SUPPORT_P2_TEST

void reset_p2_seq()
{
    bud_str[BUD_ID_LFET].seq = 0xFE;
    bud_str[BUD_ID_RIGHT].seq = 0xFE;
}

void set_p2_seq(u8 _seq)
{
    bud_str[BUD_ID_LFET].seq = _seq;
    bud_str[BUD_ID_RIGHT].seq = _seq;
}
#endif

#if P2_DISCONNECT_JUDGE
u8 is_sub_cmd_90 = 0;
#endif

#if P2_SHOW_CMD13_TYPE
u8 cmd_13_cout = 0;
#endif

void budLR_cmd_tx(uint8_t bud,bud_cmd_t cmd)
{

#if P2_HEAD_BUG==0
#if SUPPORT_P2_TEST
    // FE FE FE FE FE FE FE
    uint8_t cmd_s[] = {0xFE, 0xFE, 0xFE, 0xFE, 0xFE, 0xFE, 0xFE};
    uart_buds_async_send(bud, (uint8_t *)&(cmd_s[0]), 7);
#endif
#endif

    bud_str[bud].head1 = BUD_CMD_HEAD1;
    bud_str[bud].head2 = BUD_CMD_HEAD2;
    bud_str[bud].seq += 1;
#if SUPPORT_P2_TEST
    if (bud_str[bud].seq == 0x0)
        bud_str[bud].seq = 1;
#else
    if (bud_str[bud].seq == 0x81)
        bud_str[bud].seq = 1;
#endif
    // #if SUPPORT_P2_TEST
    //     if(cmd == cmd_56_case_lid || cmd == cmd_5E_ping)
    //     {
    //         cmd = cmd_6A;
    //     }
    //     if(bud_uart_is_connect(bud) == 0 )
    //     {
    //         cmd = cmd_6A;
    //     }
    // #endif
#if P2_FIRST_CONN_00 
#if P2_FIRST_CONN
    if (bud_uart_is_connect(bud) == 0 && event.connect_step[bud] == 0)
    {
        cmd = cmd_00;
    }
#endif
#if P2_FIRST_CONN_NO_BLOCK
    if (bud_uart_is_connect(bud) == 0 && is_first_connnecting())
    {
        cmd = cmd_00;
    }
#endif
#endif//P2_FIRST_CONN_00
    bud_str[bud].cmd = cmd;



    switch(cmd)
    {
#if SUPPORT_P2_TEST

        // FF B2 0D 00 FF 00 90 00 02 E9 2C 6B DD 
        // FF B2 0E 00 FF 01 90 00 02 03 7B 40 21 52  
        //
        // FF B2 0D 00 FF 00 00 00 02 19 A7 B7 2C
        //---------------|cm|--|d1|d2|
        // FF B2 0E 00 FF 01 00 00 02 02 72 4D 12 07
        case cmd_00:
            if (cmd_00_step == 1)
            {
                bud_str_2.x = 0x90;//特殊
                bud_str[bud].load[0] = 0;
                bud_str[bud].load[1] = 2;
                bud_str[bud].load_len= bud_str_load_len_base + 2;
            }
            else if (cmd_00_step == 2)
            {
                bud_str_2.x = 0;
                bud_str[bud].load[0] = 0;
                bud_str[bud].load[1] = 2;
                bud_str[bud].load_len= bud_str_load_len_base + 2;               
            }
            break;

        case cmd_02:
            if (cmd_02_step == 1)
            {
                //-------------------0（正常的应该是0）
                // FF B2 0C 00 11 02 90 03 57 C3 01 07 //特殊
                // FF B2 11 00 11 03 90 00 03 01 B0 85 02 7A 18 0D A5
                bud_str_2.x = 0x90; // 特殊
                bud_str[bud].load[0] = 0x03;
                bud_str[bud].load_len = bud_str_load_len_base + 1;
            }
            else if (cmd_02_step == 2)
            {
                // FF B2 0C 00 05 02 00 00 A3 C7 7E 13 
                // FF B2 3E 00 05 03 00 00 00 16 20 06 00 01 01 01 01 27 8C 13 88 DD 03 74 00 ED FF FF FF 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 01 30 2E 62 2C  
                bud_str[bud].load[0] = 0;
                bud_str[bud].load_len = bud_str_load_len_base + 1;
            }


            break;
        case cmd_0C:

            bud_str_2.x = 3;
            bud_str[bud].load[0] = 1;

            u32 timer = event.main_timer_1*250 + event.dfu_cp_intr_timer;
            if (cmd_0c_step == 1)
            {
                sprintf(&(bud_str[bud].load[0 + 1]), S_0C_1, timer, bud == BUD_ID_LFET ? "L" : "R"); ////0000084485079 L Bud set state: first connect
            }
            else if (cmd_0c_step == 2)
            {
                sprintf(&(bud_str[bud].load[0 + 1]), S_0C_2, timer, bud == BUD_ID_LFET ? "L" : "R"); ////0000084485079 L Bud set state: first connect
            }
            else if (cmd_0c_step == 3)
            {
                sprintf(&(bud_str[bud].load[0 + 1]), S_0C_3, timer,bud == BUD_ID_LFET ? "L" : "R", get_case_bat_soc(), get_case_bat_soc()); //
            }
            else if (cmd_0c_step == 4)
            {
                sprintf(&(bud_str[bud].load[0 + 1]), S_0C_4, timer, bud == BUD_ID_LFET ? "L" : "R"); //
            }
            else if (cmd_0c_step == 5)
            {
                sprintf(&(bud_str[bud].load[0 + 1]), S_0C_3, timer,bud == BUD_ID_RIGHT ? "L" : "R", get_case_bat_soc(), get_case_bat_soc()); //反过来
            }
            else if (cmd_0c_step == 6)
            {
                sprintf(&(bud_str[bud].load[0 + 1]), S_0C_4, timer, bud == BUD_ID_RIGHT ? "L" : "R");  //反过来
            }

            u8 len = strlen(&(bud_str[bud].load[0 + 1]))+1;
            bud_str[bud].load_len = bud_str_load_len_base + len;

            DEBUG_LOG("[C]%s\n", &(bud_str[bud].load[0]));
            break;
        case cmd_16:
            // FF B2 0F 00 06 16 90 00 33 59 E2 81 2B 9A DF//
            // FF B2 0C 00 06 17 90 00 AD E0 E4 FA
            // FF B2 0F 00 07 16 90 00 33 51 00 D5 1D AE D6//
            // FF B2 0C 00 07 17 90 00 1A 7A 89 26
            // FF B2 11 00 08 16 90 00 33 55 41 42 68 82 0D 60 4D//
            // FF B2 0C 00 08 17 90 00 7B 1C E1 C3
            // FF B2 10 00 09 16 90 00 33 59 E0 A0 21 F0 CE B7//
            // FF B2 0C 00 09 17 90 00 CC 86 8C 1F
            // FF B2 0F 00 0A 16 90 00 33 51 01 66 AE 9D D7//
            // FF B2 0C 00 0A 17 90 00 A2 34 FB 7F

            //00 33 59 E2
            //00 33 51 00
            //00 33 55 41 42 68
            //00 33 59 E0 A0
            //00 33 51 01
            bud_str_2.x = 0x90;//特殊(开始时候)
            bud_str[bud].load[0] = 0x00;
            bud_str[bud].load[1] = 0x33;
            if (cmd_16_step == 1)
            {
                bud_str[bud].load[2] = 0x59;
                bud_str[bud].load[3] = 0xE2;
                bud_str[bud].load_len= bud_str_load_len_base + 4;
            }
            else if (cmd_16_step == 2)
            {
                bud_str[bud].load[2] = 0x51;
                bud_str[bud].load[3] = 0x00;
                bud_str[bud].load_len= bud_str_load_len_base + 4;
            }
            else if (cmd_16_step == 3)
            {
                bud_str[bud].load[2] = 0x55;
                bud_str[bud].load[3] = 0x41;
                bud_str[bud].load[4] = 0x42;
                bud_str[bud].load[5] = 0x68;
                bud_str[bud].load_len= bud_str_load_len_base + 6;
            }
            else if (cmd_16_step == 4)
            {
                bud_str[bud].load[2] = 0x59;
                bud_str[bud].load[3] = 0xE0;
                bud_str[bud].load[4] = 0xA0;
                bud_str[bud].load_len= bud_str_load_len_base + 5;
            }
            else if (cmd_16_step == 5)
            {
                bud_str[bud].load[2] = 0x51;
                bud_str[bud].load[3] = 0x01;
                bud_str[bud].load_len= bud_str_load_len_base + 4;
            }
            // FF B2 0F 00 0E 16 90 00 33 59 E0 09 6B 21 A5
            // FF B2 0C 00 0E 17 90 00 A7 78 0E 03
            // 00 33 59 E0 
            else if (cmd_16_step == 6)
            {
                bud_str[bud].load[2] = 0x59;
                bud_str[bud].load[3] = 0xE0;
                bud_str[bud].load_len= bud_str_load_len_base + 4;
            }



            break;

            // FF B2 0F 00 0D 1C 90 00 33 59 01 C4 99 A0 5A  //59  数据会变？？？？
            // FF B2 0D 00 0D 1D 90 00 E0 BE 97 D5 A6
        case cmd_1C:
            // 00 33 55 01//
            // 00 33 59 01
            // 00 33 55 03//
            // 00 33 59 02
            // 00 33 59 01
            // 00 33 55 03//
            // 00 33 59 02
            // 00 33 59 01
            // 00 33 55 03//
            // 00 33 59 02
            bud_str_2.x = 0x90;//特殊
            bud_str[bud].load[0] = 0;
            bud_str[bud].load[1] = 0x33;
            if(cmd_1C_step == 1)
            {
                bud_str[bud].load[2] = 0x55;//会变
                bud_str[bud].load[3] = 0x01;
            }
            else if(cmd_1C_step == 2)
            {
                // bud_str[bud].load[1] = 0x33;
                bud_str[bud].load[2] = 0x55;//相对固定
                bud_str[bud].load[3] = 0x03;                
            }
            else if(cmd_1C_step == 3)
            {
                // bud_str[bud].load[1] = 0x33;
                bud_str[bud].load[2] = 0x59;//
                bud_str[bud].load[3] = 0x01;                
            }
            else if(cmd_1C_step == 4)
            {
                // bud_str[bud].load[1] = 0x33;
                bud_str[bud].load[2] = 0x59;//
                bud_str[bud].load[3] = 0x02;                
            }
            else if(cmd_1C_step == 5)//33 40 0E
            {
                // bud_str[bud].load[1] = 0x33;
                bud_str[bud].load[2] = 0x40;//
                bud_str[bud].load[3] = 0x0E;                
            }
            bud_str[bud].load_len= bud_str_load_len_base + 4;
            break;

            //首次休眠开盖，固定发送？
            // FF B2 10 00 02 1E 90 01 11 18 4E 04 DD 85 0E BB
            // FF B2 10 00 02 1F 90 00 80 00 01 02 D6 B0 C3 C5
            // FF B2 10 00 03 1E 90 01 11 A0 00 14 F7 6D 6A 46
            // FF B2 20 00 03 1F 90 00 FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF 43 38 41 8C FE FE FE FE FE
        case cmd_1E:
            bud_str_2.x = 0x90;//特殊
            if(cmd_1e_step == 1)
            {
                bud_str[bud].load[0] = 1;
                bud_str[bud].load[1] = 0x11;
                bud_str[bud].load[2] = 0x18;
                bud_str[bud].load[3] = 0x4E;
                bud_str[bud].load[4] = 0x04;
                cmd_1e_step = 2;
            }
            else if(cmd_1e_step == 2)
            {
                bud_str[bud].load[0] = 1;
                bud_str[bud].load[1] = 0x11;
                bud_str[bud].load[2] = 0xA0;
                bud_str[bud].load[3] = 0x00;
                bud_str[bud].load[4] = 0x14;
            }
            bud_str[bud].load_len= bud_str_load_len_base + 5;
            break;

        case cmd_28:
            // FF B2 1B 00 03 28 05 08 00 00 00 01 00 00 00 1C 00 00 00 00 00 00 00 45 C0 C7 7F 
            // FF B2 0C 00 03 29 05 00 5B 42 15 73
            bud_str_2.x = 0x05; // 特殊
            memset(&(bud_str[bud].load[0] ),0,17);
            bud_str[bud].load[0] = 0x08;
            bud_str[bud].load[4] = 0x01;
            bud_str[bud].load[8] = 0x1C;
            bud_str[bud].load_len= bud_str_load_len_base + 16;
            break;

        case cmd_30:
            // FF B2 0B 00 06 30 05 A6 72 2F 07 
            // FF B2 0E 00 06 31 05 00 02 00 3A A3 9A 47     
            bud_str_2.x = 0x05; // 特殊
            bud_str[bud].load_len= bud_str_load_len_base ;
            break;

        case cmd_32:
            // FF B2 0E 00 0F 32 05 00 00 00 1A F3 17 FE
            // FF B2 0C 00 0F 33 05 00 12 63 F4 E6
            bud_str_2.x = 0x05; // 特殊
            bud_str[bud].load[0] = 0;
            bud_str[bud].load[1] = 0;
            bud_str[bud].load[2] = 0;
            bud_str[bud].load_len = bud_str_load_len_base+3;
            break;
#endif
        case cmd_50_key:
            bud_str[bud].load[0] = 1;//get_key();
            bud_str[bud].load_len= bud_str_load_len_base + 1;
            break;
        case cmd_52_wakeupble:
#if SUPPORT_P2_TEST
            bud_str[bud].load[0] = is_case_open();
#else
            bud_str[bud].load[0] = get_lid();
#endif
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
            //P2
            // FF B2 0E 00 12 54 00 28 01 01 1C DA 4F 12 
            // FF B2 24 00 12 55 00 00 01 60 0F BD FF FC 01 31 F0 29 03 31 31 FE 02 61 00 20 06 00 00 00 00 04 C3 10 5B 48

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
            if(0x26 == get_cmd_58_send_len())//0x20 (P2-0x28)
            {
                bud_str[bud].load_len = 0x20;
                bytes_copy(&(bud_str[bud].load[0]), &(bud_info[get_op_bud_ID(bud)][0]), BUD_INFO_LEN);
            }
            else if(0x0F == get_cmd_58_send_len())//0x09 (P2-0x11)
            {
                bud_str[bud].load_len = 0x09;
                bytes_copy(&(bud_str[bud].load[0]), &(bud_info[get_op_bud_ID(bud)][0]), 6);
            }
            else if(0x13 == get_cmd_58_send_len())//0x0d (P2-0x0F)
            {
                bud_str[bud].load_len = 0x0D;
                bytes_copy(&(bud_str[bud].load[0]), &(bud_info[get_op_bud_ID(bud)][0]), 6);
                bytes_copy(&(bud_str[bud].load[6]), &cmd58_str[bud][0], 4);
            }
#if SUPPORT_P2_TEST
            if(cmd_58_step == 1)
            {
                // FF B2 1F 00 04 58 03 98 02 28 8C 9B 01 00 00 30 74 28 87 9B 01 00 00 80 70 00 00 BE E2 0C 6F
                // FF B2 20 00 04 59 03 00 BF 03 28 8C 9B 01 00 00 30 74 28 87 9B 01 00 00 80 70 00 00 B8 70 AF 70
                bud_str_2.x = 0x03; // 特殊
#if SUPPORT_P2_58_FIRST_0
                // FF B2 1F 00 04 58 03 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 A2 3D 5C 07
                // FF B2 20 00 04 59 03 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 AD 3F 3E 04
                const u8 _58_cmd[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
#else
                const u8 _58_cmd[] = {0x98, 0x02, 0x28, 0x8C, 0x9B, 0x01, 0x00, 0x00, 0x30, 0x74, 0x28, 0x87, 0x9B, 0x01, 0x00, 0x00, 0x80, 0x70, 0x00, 0x00};
#endif
                bytes_copy(&(bud_str[bud].load[0]), (u8*)_58_cmd, sizeof(_58_cmd));
                bud_str[bud].load_len = bud_str_load_len_base + 20;
            }
#endif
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

            // bud_str[bud].load[0] = is_budx_gen1(bud) ? 1 : 2;
            // FF B2 0E 00 0B 66 00 01 00 00 1E 32 1B 96 //P2
            // FF B2 0C 00 0B 67 00 00 CE 94 FF 61
            bud_str[bud].load[0] = cmd_66_step;// 会变 0/1/2
            bud_str[bud].load[1] = 0;
            bud_str[bud].load[2] = 0;
            bud_str[bud].load_len = bud_str_load_len_base + 3;
            break;

            // FF B2 0C 00 3D 6A 00 01 54 FC 53 B0 
            // FF B2 4C 00 3D 6B 00 00 14 28 76 91 AB 22 14 28 76 95 6C 5F 74 05 D0 00 00 00 03 24 20 88 A1 28 00 00 00 4A 00 82 13 67 42 E9 03 08 00 2F 01 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 02 00 00 00 00 3F D2 41 7E 
            // -----------------------|-----------------|-----------------|
            //   
            // FF B2 4C 00 3D 6B 00 00 14 28 76 91 AB 22 14 28 76 95 6C 5F 74 05 D0 00 00 00 03 24 20 88 A1 28 00 00 00 4A 00 82 13 67 42 E9 03 08 00 2F 01 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 02 00 00 00 00 3F D2 41 7E 
            // -----------------------|-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
            //                                                                          66个
 #if SUPPORT_P2           
        case cmd_6A:
            bud_str[bud].load[0] = get_lid(); ///1---开，0---关
 #if SUPPORT_P2_TEST           
 #if SUPPORT_P2_6A_FIRST          
            if (bud_uart_is_connect(bud) == 0 || cmd_6A_step)
#else
            if (bud_uart_is_connect(bud) == 0)
#endif
            {
                if(cmd_6A_step )
                {
                    DEBUG_LOG("[cmd_6A_step=%d]\n", cmd_6A_step);
                }
                bud_str[bud].load_len = bud_str_load_len_base + 1;
                cmd_6A_step = 0;
                break;
            }
    
#endif
            if (bud_flag[get_op_bud_ID(bud)] & BUD_FLAG_GET_BUD_INFO && bud_uart_is_connect(get_op_bud_ID(bud)))
            {
                bud_str[bud].load_len = bud_str_load_len_base + 1 + BUD_INFO_LEN_P2;
                bytes_copy(&(bud_str[bud].load[1]), &(bud_info[get_op_bud_ID(bud)][0]), BUD_INFO_LEN_P2); // 发送对方的
                bud_str[bud].load[65] = (get_op_bud_ID(bud)==BUD_ID_LFET)?batman.lsoc:batman.rsoc;
                bud_str[bud].load[66] = get_bud_charge_status(bud);
            }
            else
            {
                bud_str[bud].load_len = bud_str_load_len_base + 1;
            }
            break;
#endif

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
#if PAIR_BUG_1
                else if (bud_info[bud][BUD_FLAG_B1_POS] & BUD_FLAG_B1_MASTER)
                {
                    bud_str[bud].load[0] = 1;
                }
                else
                {
                    bud_str[bud].load[0] = 0;
                }
#endif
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

#if SUPPORT_P2_TEST
        // FF B2 10 00 32 92 00 00 00 00 00 00 16 32 BE 71 
        //---------------|cm|--|d1|d2|--------|
        // FF B2 11 00 32 93 00 00 00 00 00 00 64 74 BD 1C F6  
        case cmd_92:
            bud_str[bud].load[0] = 0;
            bud_str[bud].load[1] = 0;
            bud_str[bud].load[2] = 0;
            bud_str[bud].load[3] = 0;
            bud_str[bud].load[4] = 0;
            bud_str[bud].load_len = bud_str_load_len_base + 5;
            break;

        case cmd_98:
            // FF B2 0B 00 0A 98 00 05 62 2A 31 
            // FF B2 14 00 0A 99 00 00 0F 2D 5B 69 FF FB 01 32 7E 37 F2 66  
            bud_str[bud].load_len = bud_str_load_len_base ;
            break;
#endif

        case cmd_96_sn:

            // FF B2 18 00 16 96 00 56 36 54 54 47 44 4B 36 33 31 00 00 00 1A ED 79 26 
            // FF B2 0D 00 16 97 00 00 01 D3 0B 5B 6C 
            // FF B2 1F 00 21 96 00 48 36 52 46 51 4A 43 32 30 43 36 4C 00 00 00 00 00 00 00 00 D2_08_24_E0_
#if CMD_96_P2

            // FF B2 18 00 02 96 00 46 39 39 56 54 59 43 51 47 37 00 00 00 F7 91 59 5C 
            // FF B2 0D 00 02 97 00 00 01 5C 86 7D CF 

            bud_str[bud].load_len= bud_str_load_len_base + 13;
            bytes_copy(&(bud_str[bud].load[0]), &case_sn[0], CASE_SN_LEN);
#else
            bud_str[bud].load_len= bud_str_load_len_base + 20;
            bytes_copy(&(bud_str[bud].load[0]), &case_sn[0], CASE_SN_LEN);
#endif
            break;

        case cmd_D0:
            bytes_copy(&(bud_str[bud].load[0]),&(bud_info[get_op_bud_ID(bud)][0]),BUD_INFO_LEN);//发送对方的 57自己的
            // bytes_copy(&(bud_str[bud].load[0]), &(bud_info[bud][0]), BUD_INFO_LEN); 
            // bytes_copy(&(bud_str[bud].load[12]), &(bud_info[get_op_bud_ID(bud)][12]), 6); 
            bud_str[bud].load_len = bud_str_load_len_base + BUD_INFO_LEN;
            break;

        case cmd_12:
            // FF B2 13 00 71 12 00 01 01 7E 00 02 00 01 FD D7 BD 43 8C
            //---------------|cmd
            //---------------------|len
            //------------------------|1:L,2:R
            //---------------------------------|len
            //------------------------------------|data|
            //---------------------lr-fix
            bud_str[bud].load[0] = is_bud_ver_new(bud) ? 1 : 2; // bud == BUD_ID_LFET ? 2 : 1;
            bud_str[bud].load[1] = 1;
            if (bud_update_get_flag(bud))
            {
                bud_update_set_flag(bud, 0);
                bytes_copy(&(bud_str[bud].load[2]), &bud_update[0], bud_update_get_len(bud));
                bud_str[bud].load_len = bud_str_load_len_base + bud_update_get_len(bud) + 2;
            }
            else
            {
                // FF B2 0D 00 6A 12 00 01 01 D8 A9 5C 5F (带一个数据 01)
                //---------------------lr-fix
                bud_str[bud].load_len = bud_str_load_len_base + 2;
            }

#if SUPPORT_P2_CMD12

            // FF B2 0D 00 55 12 00 1E 01 52 2C 37 C8 
            // FF B2 0E 00 55 13 00 00 1E 01 6F 91 3D E6 
            // FF B2 CD 00 68 12 00 1D 01 D0 B1 03 00 C1 05 00 2D 05 46 00 41 00 30 82 05 29 30 82 03 11 A0 03 02 01 02 02 04 63 50 03 A8 30 0D 06 09 2A 86 48 86 F7 0D 01 01 0B 05 00 30 7D 31 0B 30 09 06 03 55 04 06 13 02 55 53 31 13 30 11 06 03 55 04 0A 13 0A 41 70 70 6C 65 20 49 6E 63 2E 31 59 30 57 06 03 55 04 03 13 50 46 44 52 2D 43 41 31 2D 52 4F 4F 54 2D 43 4D 20 38 36 42 44 35 42 41 45 43 42 41 34 44 39 45 43 34 43 37 41 39 42 46 45 46 44 33 42 37 41 31 34 33 37 39 41 31 35 45 35 46 42 33 36 30 33 42 43 45 36 39 30 35 30 37 33 45 43 30 36 30 41 33 46 30 1E 17 0D 32 32 31 30 31 39 31 32 30 33 32 30 5A 17 F8 B7 9C DC
            if(couple_info_exchange_step[bud])
            {
                // uint8_t master = bud_info[bud][BUD_FLAG_B1_POS] & BUD_FLAG_B1_MASTER;
                if(bud == BUD_ID_RIGHT)
                {
                    bud_str[bud].load[0] = 0x1D;
                }
                else
                {
                    bud_str[bud].load[0] = 0x1E;
                }
                bud_str[bud].load[1] = 1;
                bud_str[bud].load_len = bud_str_load_len_base + 2+bud_info_cmd13_len; //
                if(bud_info_cmd13_len)
                {
                    DEBUG_LOG("[couple cmd_12:%d]\n",bud_info_cmd13_len);
                    bytes_copy(&(bud_str[bud].load[2]), &(bud_info_cmd13_recv[0]), bud_info_cmd13_len);
                }
                bud_info_cmd13_len = 0;
            }
#endif
            break;

        // FF BC 00 10 09 D8 00 0A 01 7E 00 02 01 00 FD 64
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

#if SUPPORT_P2
        case cmd_10:
        //FF B2 0D 00 69 10 00 01 01 96 29 51 38
        //FF B2 0D 00 06 10 00 02 01 A6 58 1F F5
            bud_str[bud].load[0] = is_bud_ver_new(bud)?1:2;
            // bud_str[bud].load[0] = ((bud == BUD_ID_LFET) ? 1 : 2);
            bud_str[bud].load[1] = 1;
            bud_str[bud].load_len= bud_str_load_len_base + 2;
            if(couple_info_exchange_step[bud] > 0)
            {
                // 等待58（28长度）是发送一包
                //  FF B2 0D 00 87 10 00 1E 01 7F C0 BB 6E （数值意义？？？）
                //  FF B2 0E 00 87 11 00 00 1E 01 D3 A7 78 81
                // uint8_t master = bud_info[bud][BUD_FLAG_B1_POS] & BUD_FLAG_B1_MASTER;
                if(bud == BUD_ID_RIGHT)
                {
                    bud_str[bud].load[0] = 0x1D;
                }
                else
                {
                    bud_str[bud].load[0] = 0x1E;
                }
                if(couple_info_exchange_step[bud] == 1)
                {
                    bud_str[bud].load[1] = 1;
                }
                else if(couple_info_exchange_step[bud] == 2)
                {
                    bud_str[bud].load[1] = 0;
                }
                bud_str[bud].load_len = bud_str_load_len_base + 2;
#if P2_SHOW_CMD13_TYPE
                cmd_13_cout = 0;
#endif
            }
        break;
#endif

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

#if P2_DISCONNECT_JUDGE
    is_sub_cmd_90 = 0;
    if (bud_str_2.x == 0x90)
    {
        is_sub_cmd_90 = 1;
    }
#endif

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

#if SUPPORT_P2
    // if(cmd_54_bat == cmd)
    if (is_using_p2())
    {


        // FF B2 0E 00 C6 54 00 64 06 01 34 85 A3 F5
        //---------------|-----|--------|-----------|

        bud_str_2.head1 = BUD_CMD_HEAD1;
        bud_str_2.head2 = 0xB2;
        bud_str_2.seq = bud_str[bud].seq;
        bud_str_2.cmd = bud_str[bud].cmd;
        bud_str_2.load_len = bud_str[bud].load_len - bud_str_load_len_base;
        bud_str_2.total_len = bud_str_2.load_len + bud_str_total_len_base + 1 + 4;
        uint16ouint8_t(bud_str_2.total_len, &(bud_str_2.total_len_h), &(bud_str_2.total_len_l));

        bytes_copy(&(bud_str_2.load[0]), &(bud_str[bud].load[0]), bud_str_2.load_len);
// #if 1//test
//         bud_str_2.seq = 0xC6;
//         bud_str_2.cmd = 0x54;
//         bud_str_2.load[0] = 0x64;
//         bud_str_2.load[1] = 0x06;
//         bud_str_2.load[2] = 0x01;
// #endif

        uint32_t crc32 = crc_32((uint8_t *)&(bud_str_2.head1), bud_str_2.total_len - 4);

        bud_str_2.crc[3] = crc32 >> 24;
        bud_str_2.crc[2] = crc32 >> 16;
        bud_str_2.crc[1] = crc32 >> 8;
        bud_str_2.crc[0] = crc32;
    }

#endif

#if DEBUG_UART_DATA
#if DEBUG_UART_CMD_FILTER
    uint8_t _en = 0;
    for (uint8_t i = 0; i < sizeof(filter_cmds); i++)
    {
#if SUPPORT_P2
        if (is_using_p2())
        {
            if (filter_cmds[i] == bud_str_2.cmd)
                _en = 1;
        }
        else
        {
            if (filter_cmds[i] == bud_str[bud].cmd)
                _en = 1;
        }
#else
        if (filter_cmds[i] == bud_str[bud].cmd)
            _en = 1;
#endif
    }

    if(_en)
#endif
    {
#if SUPPORT_P2
        uint8_t *_s ;
        uint8_t len ;
        if (is_using_p2())
        {
             _s = &(bud_str_2.head1);
             len = bud_str_2.total_len - 4;
            if (len > 200)
                len = 200;
            DEBUG_LOG("[T1(%s)][", bud == BUD_ID_LFET ? "l" : "r");
            for (uint8_t i = 0; i < len; i++)
            {
#if SHOW_P2_STATE
                if ((bud_str[bud].cmd == cmd_6A ) && (i >= 29 && i < 31))
                {
                    DEBUG_LOG("%02X_", _s[i]);
                }
                else
                {
                    DEBUG_LOG("%02X ", _s[i]);
                }
#else
                DEBUG_LOG("%02X ", _s[i]);
#endif
            }
            for (uint8_t i = 0; i < 4; i++)
            {
                DEBUG_LOG("%02X_", bud_str_2.crc[i]);
            }
#if DEBUG_SHOW_P2_STATE
            DEBUG_LOG("][%02X]%s\n", _s[5], ((_s[5] & 1 )== 0) ? "=>" : "");
#else
            DEBUG_LOG("][%02X]\n", _s[5]);
#endif
        }
        else
        {
             _s = &(bud_str[bud].head1);
             len = bud_str[bud].total_len;
            if (len > 200)
                len = 200;
            DEBUG_LOG("[T1(%s)][", bud == BUD_ID_LFET ? "l" : "r");
            for (uint8_t i = 0; i < len - 1; i++)
            {
                DEBUG_LOG("%02X ", _s[i]);
            }
            DEBUG_LOG("%02X", bud_str[bud].crc);
            DEBUG_LOG("][%02X]\n", _s[5]);
        }
#else

        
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
#if SHOW_P2_STATE
            if ((bud_str[bud].cmd == cmd_6A) && (i >= 29 && i < 31))
            {
                DEBUG_LOG("%02X_", _s[i]);
            }
            else
            {
                DEBUG_LOG("%02X ", _s[i]);
            }
#else
            DEBUG_LOG("%02X ", _s[i]);
#endif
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
#endif//SUPPORT_P2
    }
#else//DEBUG_UART_DATA
    // uart_debug_send((uint8_t *)&(bud_str[bud].head1),(bud_str[bud].total_len) - 1);
    // uart_debug_send((uint8_t *)&bud_str[bud].crc,1);
    // uart_debug_send(&bud,1);

#endif//DEBUG_UART_DATA

#if SUPPORT_P2

#if P2_HEAD_BUG
    if (event.p2_head_count >= 2)
    {
        event.p2_head_count = 0;
        // FE FE FE FE FE FE FE
        uint8_t cmd_s[] = {0xFE, 0xFE, 0xFE, 0xFE, 0xFE, 0xFE, 0xFE};
        uart_buds_async_send(bud, (uint8_t *)&(cmd_s[0]), 7);
    }
#endif

    if (is_using_p2())
    {
        uart_buds_async_send(bud, (uint8_t *)&(bud_str_2.head1), (bud_str_2.total_len) - 4);
        uart_buds_async_send(bud, (uint8_t *)&(bud_str_2.crc), 4);
    }
    else
    {
        uart_buds_async_send(bud, (uint8_t *)&(bud_str[bud].head1), (bud_str[bud].total_len) - 1);
        uart_buds_async_send(bud, (uint8_t *)&bud_str[bud].crc, 1);
    }
#else
    uart_buds_async_send(bud,(uint8_t *)&(bud_str[bud].head1),(bud_str[bud].total_len) - 1);
    uart_buds_async_send(bud,(uint8_t *)&bud_str[bud].crc,1);
#endif
    bud_flag[bud] |= BUD_FLAG_WAIT_RX;

// #if SUPPORT_P2_TEST
//     bud_str_2.x = 0;//cmd_02 有个特殊的值
// #endif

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
// #if _TEST_2
//     // delay_ms(30);
//     // BUD_STR_T *p_bud_str_1;
//     // p_bud_str_1 = &bud_str[bud];
//     // bud_rx_cmd_handler(bud, (bud_cmd_t)0x5f);
//     // // BUD_STR_T *p_bud_str_1;
//     // p_bud_str_1 = &bud_str[bud];
//     // uart_budLR_receive_timeout(&(p_bud_str_1->rx_buffer[p_bud_str_1->rx_buffer_counter]), BUD_RX_HEAD_BUFFER_LEN, recv_timer);
//     // uart_budLR_rx_flush();

//     uint32_t count = 30;
//     uint32_t real_len = 0;
//     uint32_t real_len_temp;
//     uint8_t p_buff[100];
//     while (count--)
//     {
//         if (NRF_SUCCESS == app_fifo_read(&fifo_uart_budLR_rx, p_buff, &real_len_temp))
//         {
//         }
//         else
//             delay_ms(1);
//     }

//     BUD_STR_T *p_bud_str_1;
//     p_bud_str_1 = &bud_str[bud];
//     bud_rx_cmd_handler(bud, (bud_cmd_t)0xD9);

//     return 1;
// #endif


    uint16_t rx_len;
    uint16_t i;
    uint16_t temp;
    BUD_STR_T *p_bud_str;
    uint8_t err_code = 1;

#if TEST_RECV_TIMER
    recv_timer = 20;
#endif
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
                uint8_t _head2 = BUD_CMD_HEAD2;
                if (is_using_p2())
                    _head2 = BUD_CMD_HEAD2_B2;
                temp = p_bud_str->rx_buffer_counter -1;
                for(i=0;i<temp;i++)
                {
                    if((p_bud_str->rx_buffer[i]==BUD_CMD_HEAD1)&&(p_bud_str->rx_buffer[i+1]==_head2))
                    {
                        buffer_remove_head(p_bud_str->rx_buffer,p_bud_str->rx_buffer_counter,i);
                        p_bud_str->rx_buffer_counter -= i;
                    }
                }
                if((p_bud_str->rx_buffer[0]==BUD_CMD_HEAD1)&&(p_bud_str->rx_buffer[1]==_head2))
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
#if SUPPORT_P2
            if (is_using_p2())
                uint8touint16(&(p_bud_str->rx_total_len), p_bud_str->rx_buffer[3], p_bud_str->rx_buffer[2]);
            else
                uint8touint16(&(p_bud_str->rx_total_len), p_bud_str->rx_buffer[2], p_bud_str->rx_buffer[3]);

#else
            uint8touint16(&(p_bud_str->rx_total_len),p_bud_str->rx_buffer[2],p_bud_str->rx_buffer[3]);
#endif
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
#if SUPPORT_P2
                uint8_t _crc_check = 0;

                if (is_using_p2())
                {
                    uint32_t _crc32 = 0;
                    _crc32 = crc_32((uint8_t *)&(p_bud_str->rx_buffer), p_bud_str->rx_buffer_counter - 4);
                    // #define crc(x) rx_buffer[p_bud_str->rx_buffer_counter-1]
                    if (p_bud_str->rx_buffer[p_bud_str->rx_buffer_counter - 1] == (uint8_t)(_crc32 >> 24) &&
                        p_bud_str->rx_buffer[p_bud_str->rx_buffer_counter - 2] == (uint8_t)(_crc32 >> 16) &&
                        p_bud_str->rx_buffer[p_bud_str->rx_buffer_counter - 3] == (uint8_t)(_crc32 >> 8) &&
                        p_bud_str->rx_buffer[p_bud_str->rx_buffer_counter - 4] == (uint8_t)(_crc32))
                        _crc_check = 1;
                }
                else
                {
                    if (bud_crc(p_bud_str->rx_buffer, p_bud_str->rx_buffer_counter - 1) == p_bud_str->rx_buffer[p_bud_str->rx_buffer_counter - 1])
                        _crc_check = 1;
                }
                if (_crc_check)
#else
                if(bud_crc(p_bud_str->rx_buffer,p_bud_str->rx_buffer_counter-1)==p_bud_str->rx_buffer[p_bud_str->rx_buffer_counter-1])
#endif
                {
#if SUPPORT_P2
                    if (is_using_p2())
                        p_bud_str->rx_load_len = p_bud_str->rx_total_len - 11; // 6+4+1
                    else
                        uint8touint16(&(p_bud_str->rx_load_len), p_bud_str->rx_buffer[6], p_bud_str->rx_buffer[7]);

#else
                    uint8touint16(&(p_bud_str->rx_load_len),p_bud_str->rx_buffer[6],p_bud_str->rx_buffer[7]);
#endif
//                    uint8_t bud_rx;
                    ///uart_debug_send(p_bud_str->rx_buffer,p_bud_str->rx_total_len);//for debug,测试接收成功
//                    bud_rx = bud|0x10;
                    ///uart_debug_send(&bud_rx,1);


                    //--------------------------------------
#if DEBUG_UART_DATA
#if DEBUG_UART_CMD_FILTER
                    // uint8_t filter_cmds[]  = {cmd_64_case_ver};
                    uint8_t _en = 0;
                    for (uint8_t i = 0; i < sizeof(filter_cmds); i++)
                    {
                        if (filter_cmds[i] == p_bud_str->cmd)
                            _en = 1;
                    }
                    
                    if(_en)
#endif
                    {
#if SUPPORT_P2
                        uint8_t *_s = p_bud_str->rx_buffer;
                        uint8_t len = p_bud_str->rx_total_len;
                        if (len > 200)
                            len = 200;
                        DEBUG_LOG("[R1(%s)][", bud == BUD_ID_LFET ? "l" : "r");
                        if (len >= 4)
                        {
                            for (uint8_t i = 0; i < len - 4; i++)
                            {
#if SHOW_P2_STATE
                                if ((p_bud_str->cmd == cmd_6A) && (i >= 29 && i < 31))
                                {
                                    DEBUG_LOG("%02X_", _s[i]);
                                }
                                else
                                {
                                    DEBUG_LOG("%02X ", _s[i]);
                                }
#else
                                    DEBUG_LOG("%02X ", _s[i]);
#endif
                            }
                        }
                        for (uint8_t i = len - 4; i < len; i++)
                        {
                            DEBUG_LOG("%02X_", _s[i]);
                        }
                        DEBUG_LOG("][%02X]\n", _s[5]);

#else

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
#endif//SUPPORT_P2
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
#if TEST_P2_CMD12_RECV
        extern u8 cur_cmd;
        // if (cur_cmd == cmd_12 && err_code == 1)
        if (cur_cmd == cmd_12)
        {
            cur_cmd = cmd_12 + 1;
        }
#endif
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
