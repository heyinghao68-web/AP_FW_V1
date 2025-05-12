#include "app_comm.h"


#define DEBUG_CMD_HEAD1             0xFF
#define DEBUG_CMD_HEAD2             0xA5
// #define DEBUG_CMD_R                 0x01
// #define DEBUG_CMD_W                 0x02
#define DEBUG_CMD_RSP               0x03
#define DEBUG_REPLY_OK              0x00
#define DEBUG_REPLY_ERR             0x01
#define DEBUG_UART_TEST_ON          0x01
#define DEBUG_UART_TEST_OFF         0x00
//#define DEBUG_CMD_POS               0x05


#define DEBUG_POS_HEAD1             0x00
#define DEBUG_POS_HEAD2             0x01
#define DEBUG_POS_LEN_H             0x02
#define DEBUG_POS_LEN_L             0x03
#define DEBUG_POS_ID1                0x04
#define DEBUG_POS_ID2               0x05
#define DEBUG_POS_CMD               0x06
#define DEBUG_POS_DATA0             0x07
#define DEBUG_POS_DATA1             0x08
#define DEBUG_POS_DATA2             0x09
#define DEBUG_POS_DATA3             0x0A

#define DEBUG_RX_BUFFER_SIZE        100
#define DEBUG_RX_HEAD_BUFFER_LEN    8   //4~(tota_len-1) 实测自收发不丢数据，其他丢失

#define DEBUG_TEST_CMD_ONOFF        0x81
#define DEBUG_TEST_CP_MODE_ONOFF    0x82
#define DEBUG_BOOST_VOL             0x01
#define DEBUG_CASE_BAT_VOL          0x02
#define DEBUG_CASE_SOC              0x03
#define DEBUG_CHARGE_STATUS         0x04
#define DEBUG_CHG_PG_STATUS         0x05
#define DEBUG_WIRELESS_CHG_STATUS   0x06
#define DEBUG_BUDS_POSITION         0x07
#define DEBUG_SW_VERSION            0x08
#define DEBUG_BUDS_COMM             0x09
#define DEBUG_KEY_STATUS            0x0A
#define DEBUG_LID_STATUS            0x0B
#define DEBUG_SET_LED_R             0x0C
#define DEBUG_SET_LED_G             0x0D
#define DEBUG_SET_LED_B             0x0E
#define DEBUG_SET_RGB_ONOFF         0x0F
#define DEBUG_LDO_ONOFF             0x10
#define DEBUG_BOOST_ONOFF           0x11
#define DEBUG_BUD_SELECT            0x12
#define DEBUG_SLEEP_MODE            0x13
#define DEBUG_SW_RESET              0x14
#define DEBUG_FAULT_STATUS          0x15
#define DEBUG_BUDS_COMM01           0x16    //耳机通讯
#define DEBUG_BUDS_CAP              0x17
#define DEBUG_BUDS_CHG              0x18    //充电状态

#if TEST_FACTORY_MODE
uint8_t is_factory_running = 1;
#else
uint8_t is_factory_running = 0;
#endif

uint8_t debug_fw_version[3] ;
uint8_t is_factory_state(void)
{
    return is_factory_running;
}

uint8_t is_cmd_running = 0;

void set_cmd_state(void)
{
    is_cmd_running = 1;
}

void reset_cmd_state(void)
{
    is_cmd_running = 0;
}

uint8_t is_cmd_state(void)
{
    return is_cmd_running;
}

#if SUPPORT_PRO1_CP

uint8_t _is_first_in_cmd = 0;

void set_is_first_in_cmd(uint8_t on)
{
    _is_first_in_cmd = on;
}

uint8_t is_first_in_cmd(void)
{
    return _is_first_in_cmd;
}
#endif

// #define DEBUG_TEST_CMD_ONOFF        0x81
// #define DEBUG_TEST_CP_MODE_ONOFF    0x82
// #define DEBUG_BOOST_VOL             0x01
// #define DEBUG_CASE_BAT_VOL          0x02
// #define DEBUG_CASE_SOC              0x03
// #define DEBUG_CHARGE_STATUS         0x04
// #define DEBUG_CHG_PG_STATUS         0x05
// #define DEBUG_WIRELESS_CHG_STATUS   0x06
// #define DEBUG_BUDS_POSITION         0x07
// #define DEBUG_SW_VERSION            0x08
// #define DEBUG_BUDS_COMM             0x09
// #define DEBUG_KEY_STATUS            0x0A
// #define DEBUG_LID_STATUS            0x0B
// #define DEBUG_SET_LED_R             0x0C
// #define DEBUG_SET_LED_G             0x0D
// #define DEBUG_SET_LED_B             0x0E
// #define DEBUG_SET_RGB_ONOFF         0x0F
// #define DEBUG_LDO_ONOFF             0x10
// #define DEBUG_BOOST_ONOFF           0x11
// #define DEBUG_BUD_SELECT            0x12
// #define DEBUG_SLEEP_MODE            0x13
// #define DEBUG_SW_RESET              0x14
// #define DEBUG_FAULT_STATUS          0x15
// #define DEBUG_BUDS_COMM01           0x16    //耳机通讯
// #define DEBUG_BUDS_CAP              0x17
// #define DEBUG_BUDS_CHG              0x18    //充电状态


typedef union
{
  struct
  {
    uint8_t det:1;                      
    uint8_t chg:1;                      
    uint8_t key:1;                      
    uint8_t lid:1;                      
    uint8_t bud_l_in:1;                      
    uint8_t bud_r_in:1;                      
    uint8_t det_old:1;                      
    uint8_t sleep:1;                      
  } b;                                 
  uint8_t byt;                                 
} factory_info_data_t;

typedef union
{
    struct
    {
        uint8_t fw_same : 1;
        uint8_t encrypt : 1;
        uint8_t pair_l : 1;
        uint8_t pair_r : 1;
        uint8_t role_l : 1;
        uint8_t role_r : 1;
        uint8_t pend_l : 1;
        uint8_t pend_r : 1;
    } b;
    uint8_t byt;
} factory_info_data_2_t;

typedef union
{
  struct
  {
    uint8_t bud_l_charge_state:2;                      
    uint8_t bud_r_charge_state:2;
#if SUPPORT_SC7A20_FACTORY
    uint8_t double_click : 1;
    uint8_t reserve : 3;
#else
    uint8_t reserve : 4;
#endif
  } b;                                 
  uint8_t byt;                    
} factory_bud_info_data_t;

uint8_t send_cout[2] = {0, 0};
uint8_t err_cout[2] = {0, 0};

static uint8_t is_con_old = 0;

uint8_t is_factory_running_old = 0;

uint8_t is_con_in_power_on = 0;
uint8_t color_test = 0;
void factory_con_det_power_on(void)
{
    is_con_in_power_on = is_con_in();
}


// unsigned int calcMsgCRC(char *msg, unsigned int len)
// {
//      static const unsigned int crcTable[] =
//         {0x00000000, 0x04c11db7, 0x09823b6e, 0x0d4326d9, 0x130476dc, 0x17c56b6b, 0x1a864db2, 0x1e475005,
//          0x2608edb8, 0x22c9f00f, 0x2f8ad6d6, 0x2b4bcb61, 0x350c9b64, 0x31cd86d3, 0x3c8ea00a, 0x384fbdbd,
//          0x4c11db70, 0x48d0c6c7, 0x4593e01e, 0x4152fda9, 0x5f15adac, 0x5bd4b01b, 0x569796c2, 0x52568b75,
//          0x6a1936c8, 0x6ed82b7f, 0x639b0da6, 0x675a1011, 0x791d4014, 0x7ddc5da3, 0x709f7b7a, 0x745e66cd,
//          0x9823b6e0, 0x9ce2ab57, 0x91a18d8e, 0x95609039, 0x8b27c03c, 0x8fe6dd8b, 0x82a5fb52, 0x8664e6e5,
//          0xbe2b5b58, 0xbaea46ef, 0xb7a96036, 0xb3687d81, 0xad2f2d84, 0xa9ee3033, 0xa4ad16ea, 0xa06c0b5d,
//          0xd4326d90, 0xd0f37027, 0xddb056fe, 0xd9714b49, 0xc7361b4c, 0xc3f706fb, 0xceb42022, 0xca753d95,
//          0xf23a8028, 0xf6fb9d9f, 0xfbb8bb46, 0xff79a6f1, 0xe13ef6f4, 0xe5ffeb43, 0xe8bccd9a, 0xec7dd02d,
//          0x34867077, 0x30476dc0, 0x3d044b19, 0x39c556ae, 0x278206ab, 0x23431b1c, 0x2e003dc5, 0x2ac12072,
//          0x128e9dcf, 0x164f8078, 0x1b0ca6a1, 0x1fcdbb16, 0x018aeb13, 0x054bf6a4, 0x0808d07d, 0x0cc9cdca,
//          0x7897ab07, 0x7c56b6b0, 0x71159069, 0x75d48dde, 0x6b93dddb, 0x6f52c06c, 0x6211e6b5, 0x66d0fb02,
//          0x5e9f46bf, 0x5a5e5b08, 0x571d7dd1, 0x53dc6066, 0x4d9b3063, 0x495a2dd4, 0x44190b0d, 0x40d816ba,
//          0xaca5c697, 0xa864db20, 0xa527fdf9, 0xa1e6e04e, 0xbfa1b04b, 0xbb60adfc, 0xb6238b25, 0xb2e29692,
//          0x8aad2b2f, 0x8e6c3698, 0x832f1041, 0x87ee0df6, 0x99a95df3, 0x9d684044, 0x902b669d, 0x94ea7b2a,
//          0xe0b41de7, 0xe4750050, 0xe9362689, 0xedf73b3e, 0xf3b06b3b, 0xf771768c, 0xfa325055, 0xfef34de2,
//          0xc6bcf05f, 0xc27dede8, 0xcf3ecb31, 0xcbffd686, 0xd5b88683, 0xd1799b34, 0xdc3abded, 0xd8fba05a,
//          0x690ce0ee, 0x6dcdfd59, 0x608edb80, 0x644fc637, 0x7a089632, 0x7ec98b85, 0x738aad5c, 0x774bb0eb,
//          0x4f040d56, 0x4bc510e1, 0x46863638, 0x42472b8f, 0x5c007b8a, 0x58c1663d, 0x558240e4, 0x51435d53,
//          0x251d3b9e, 0x21dc2629, 0x2c9f00f0, 0x285e1d47, 0x36194d42, 0x32d850f5, 0x3f9b762c, 0x3b5a6b9b,
//          0x0315d626, 0x07d4cb91, 0x0a97ed48, 0x0e56f0ff, 0x1011a0fa, 0x14d0bd4d, 0x19939b94, 0x1d528623,
//          0xf12f560e, 0xf5ee4bb9, 0xf8ad6d60, 0xfc6c70d7, 0xe22b20d2, 0xe6ea3d65, 0xeba91bbc, 0xef68060b,
//          0xd727bbb6, 0xd3e6a601, 0xdea580d8, 0xda649d6f, 0xc423cd6a, 0xc0e2d0dd, 0xcda1f604, 0xc960ebb3,
//          0xbd3e8d7e, 0xb9ff90c9, 0xb4bcb610, 0xb07daba7, 0xae3afba2, 0xaafbe615, 0xa7b8c0cc, 0xa379dd7b,
//          0x9b3660c6, 0x9ff77d71, 0x92b45ba8, 0x9675461f, 0x8832161a, 0x8cf30bad, 0x81b02d74, 0x857130c3,
//          0x5d8a9099, 0x594b8d2e, 0x5408abf7, 0x50c9b640, 0x4e8ee645, 0x4a4ffbf2, 0x470cdd2b, 0x43cdc09c,
//          0x7b827d21, 0x7f436096, 0x7200464f, 0x76c15bf8, 0x68860bfd, 0x6c47164a, 0x61043093, 0x65c52d24,
//          0x119b4be9, 0x155a565e, 0x18197087, 0x1cd86d30, 0x029f3d35, 0x065e2082, 0x0b1d065b, 0x0fdc1bec,
//          0x3793a651, 0x3352bbe6, 0x3e119d3f, 0x3ad08088, 0x2497d08d, 0x2056cd3a, 0x2d15ebe3, 0x29d4f654,
//          0xc5a92679, 0xc1683bce, 0xcc2b1d17, 0xc8ea00a0, 0xd6ad50a5, 0xd26c4d12, 0xdf2f6bcb, 0xdbee767c,
//          0xe3a1cbc1, 0xe760d676, 0xea23f0af, 0xeee2ed18, 0xf0a5bd1d, 0xf464a0aa, 0xf9278673, 0xfde69bc4,
//          0x89b8fd09, 0x8d79e0be, 0x803ac667, 0x84fbdbd0, 0x9abc8bd5, 0x9e7d9662, 0x933eb0bb, 0x97ffad0c,
//          0xafb010b1, 0xab710d06, 0xa6322bdf, 0xa2f33668, 0xbcb4666d, 0xb8757bda, 0xb5365d03, 0xb1f740b4};
         
//     unsigned long crc = 0;
//     for (int n = 0; n < len; n++)
//     {
//     	uint8_t c = msg[n] & 0xff;
//         crc = crcTable[(crc >> 24) ^ c] ^ (crc << 8);
//     }
//     return crc^ 0xFFFFFFFF;
// }

uint8_t crc = 0;
uint8_t id = 0;

#if TEST_AUTO_SEND
uint8_t en_test_auto = 0;
#endif

factory_bud_info_data_t factory_bud_info_data;
void set_factory_bud_info_double_click(void)
{
    factory_bud_info_data.b.double_click = 1;
}

#if FLASH_TEMP_OFF
void factory_temp_off(void);
void factory_temp_off_reset_send();
#endif

void factory_mode_auto(void)
{
#if TEST_AUTO_SEND
    if(event.main_timer_1 < 3*4)
    {
        if(app_bud_is_inbox(BUD_ID_LFET)==0 && app_bud_is_inbox(BUD_ID_RIGHT)==0 
        && is_key_press()
        && is_lid_open())
        {
            en_test_auto = 1;
        }
    }
    if(event.main_timer_1 > 60*4)
    {
        is_factory_running = 0;
        en_test_auto = 0;
    }
    if (en_test_auto)
    {
        static uint8_t count = 0;
        if (count++ < 10)
        {
            uint8_t chip1[12];
            GetUID(chip1);
            id = bud_crc(chip,11);//chip[0];
            // id = chip1[0];
            crc = bud_crc(chip1, 12);
            // _crc = calcMsgCRC(chip1,12);

            factory_mode_ver_auto();
            delay_ms(100);
        }
        is_factory_running = 1;
    }
#endif

    if(is_factory_running_old != is_factory_running)
    {
        is_factory_running_old = is_factory_running;

        uint8_t chip[12];
        GetUID(chip);
        id = bud_crc(chip,11);//chip[0];
        // id = chip[0];
        crc = bud_crc(chip,12);

        factory_mode_ver_auto();
        delay_ms(100);
#if FACTORY_SEND_ID
        factory_mode_id_auto();
        delay_ms(100);
#endif
        // factory_mode_id_auto();
        // delay_ms(10);
    }
    else if(is_factory_running)
    {
        factory_mode_bud_auto();
        uint16_t rx_len;
        buffer_uart_debug_tx[DEBUG_POS_HEAD1] = DEBUG_CMD_HEAD1;
        buffer_uart_debug_tx[DEBUG_POS_HEAD2] = DEBUG_CMD_HEAD2;

        buffer_uart_debug_tx[DEBUG_POS_ID1] = id;
        buffer_uart_debug_tx[DEBUG_POS_ID2] = crc;

#if COMP_ADC
        rx_len = 17+7+3+7+2+2+2+2;
#else
        rx_len = 17+7+3+7+2;
#endif
        buffer_uart_debug_tx[DEBUG_POS_LEN_H] = rx_len>>8;
        buffer_uart_debug_tx[DEBUG_POS_LEN_L] = rx_len;
        buffer_uart_debug_tx[DEBUG_POS_CMD] = 0x20;
        set_ad_battery_div_en(1);
        
        //app_uart_send_one_cmd_LR(cmd_5E_ping);
        adc_init();//800ua
        // if(bud_uart_is_connect(BUD_ID_LFET) == 0 || bud_uart_is_connect(BUD_ID_RIGHT) == 0)
        {
            static uint8_t is_in_box[2];
            static uint8_t is_in_box_count = 0;
            if ((is_in_box[BUD_ID_LFET] == 0 && app_bud_is_inbox(BUD_ID_LFET)) ||
                (is_in_box[BUD_ID_RIGHT] == 0 && app_bud_is_inbox(BUD_ID_RIGHT)))
            {
                if(is_in_box_count ++ > 2)
                {
                    is_in_box_count = 0;
                    set_boost_en(BUD_ID_LFET, 0);
                    set_boost_en(BUD_ID_RIGHT, 0);
                    delay_ms(200); //

                    app_bud_is_in_box_handle(BUD_ID_LFET);
                    app_bud_is_in_box_handle(BUD_ID_RIGHT);
                    is_in_box[BUD_ID_LFET] = app_bud_is_inbox(BUD_ID_LFET);
                    is_in_box[BUD_ID_RIGHT] = app_bud_is_inbox(BUD_ID_RIGHT);
                }
            }
            if (app_bud_is_inbox(BUD_ID_LFET) == 0)
                is_in_box[BUD_ID_LFET] = 0;
            if (app_bud_is_inbox(BUD_ID_RIGHT) == 0)
                is_in_box[BUD_ID_RIGHT] = 0;
        }

        // app_buds_in_box_handle();
        update_case_soc();
        uint16_t boost_adc = get_case_boost_voltage();
        uint16_t chg_adc = get_chg_adc_vol();
        Reference_Voltage_Switch(ADC_REFENCE_Volt_VREF);//降低功耗
        adc_deinit();

        uint16ouint8_t(get_case_vol(), &buffer_uart_debug_tx[DEBUG_POS_DATA0], &buffer_uart_debug_tx[DEBUG_POS_DATA1]);
        buffer_uart_debug_tx[DEBUG_POS_DATA1+1] = get_case_bat_soc();
        factory_info_data_t factory_info_data;
        factory_info_data.b.det = is_con_in();
        factory_info_data.b.lid = is_lid_open();
        factory_info_data.b.chg = is_chg_in();
        factory_info_data.b.key = is_key_press();
        factory_info_data.b.bud_l_in = app_bud_is_inbox(BUD_ID_LFET);
        factory_info_data.b.bud_r_in = app_bud_is_inbox(BUD_ID_RIGHT);
        factory_info_data.b.det_old = is_con_in_power_on;
        factory_info_data.b.sleep = (get_power_mode() == POWER_MODE_SLEEP);
        buffer_uart_debug_tx[DEBUG_POS_DATA1 + 2] = factory_info_data.byt;
        buffer_uart_debug_tx[DEBUG_POS_DATA1 + 3] = get_charger_state();
        buffer_uart_debug_tx[DEBUG_POS_DATA1 + 4] = get_bud_adc(BUD_ID_LFET) >> 8;
        buffer_uart_debug_tx[DEBUG_POS_DATA1 + 5] = get_bud_adc(BUD_ID_LFET);
        buffer_uart_debug_tx[DEBUG_POS_DATA1 + 6] = get_bud_adc(BUD_ID_RIGHT) >> 8;
        buffer_uart_debug_tx[DEBUG_POS_DATA1 + 7] = get_bud_adc(BUD_ID_RIGHT);

        //------------------
        buffer_uart_debug_tx[DEBUG_POS_DATA1 + 8] = bud_info[BUD_ID_LFET][BUD_INFO_LEN - 2];  // 电量
        buffer_uart_debug_tx[DEBUG_POS_DATA1 + 9] = bud_info[BUD_ID_RIGHT][BUD_INFO_LEN - 2]; // 电量
        //------------------
        factory_bud_info_data.b.bud_l_charge_state = bud_info[BUD_ID_LFET][BUD_INFO_LEN - 1]; // 充电状态
        factory_bud_info_data.b.bud_r_charge_state = bud_info[BUD_ID_RIGHT][BUD_INFO_LEN - 1];
        // 0: unknown, 1: discharging, 2: charging, 3: charged]
        buffer_uart_debug_tx[DEBUG_POS_DATA1 + 10] = factory_bud_info_data.byt;
#if SUPPORT_SC7A20_FACTORY
        {
            static uint8_t _count = 0;
            if (_count++ == 0)
            {
                SC7A20_Init();
                SC7A20_input_en();
            }
            if(factory_bud_info_data.b.double_click)
            {
                factory_bud_info_data.b.double_click = 0;
            }
        }
#endif
        //------------------
        send_cout[0]++;
        if (app_bud_is_inbox(BUD_ID_LFET) && bud_uart_get_err_cout_in_cmd(BUD_ID_LFET))
        {
            err_cout[0]++;
        }
        send_cout[1]++;
        if (app_bud_is_inbox(BUD_ID_RIGHT) && bud_uart_get_err_cout_in_cmd(BUD_ID_RIGHT))
        {
            err_cout[1]++;
        }

        // bud_uart[BUD_ID_RIGHT].err_count;
        buffer_uart_debug_tx[DEBUG_POS_DATA1 + 11] = err_cout[0]; // 成功率
        buffer_uart_debug_tx[DEBUG_POS_DATA1 + 12] = err_cout[1];
        //------------------
        buffer_uart_debug_tx[DEBUG_POS_DATA1 + 13] = boost_adc >> 8;
        buffer_uart_debug_tx[DEBUG_POS_DATA1 + 14] = boost_adc;

        buffer_uart_debug_tx[DEBUG_POS_DATA1 + 15] = chg_adc >> 8;
        buffer_uart_debug_tx[DEBUG_POS_DATA1 + 16] = chg_adc;

        uint8_t time = event.main_timer_1>>2;
        if(time > 200)
            buffer_uart_debug_tx[DEBUG_POS_DATA1 + 17] = 201;
        else
            buffer_uart_debug_tx[DEBUG_POS_DATA1 + 17] = time;

        buffer_uart_debug_tx[DEBUG_POS_DATA1 + 18] = batman.lvol>>8;
        buffer_uart_debug_tx[DEBUG_POS_DATA1 + 19] = batman.lvol;
        buffer_uart_debug_tx[DEBUG_POS_DATA1 + 20] = batman.rvol>>8;
        buffer_uart_debug_tx[DEBUG_POS_DATA1 + 21] = batman.rvol;
        buffer_uart_debug_tx[DEBUG_POS_DATA1 + 22] = batman.lcurrent;
        buffer_uart_debug_tx[DEBUG_POS_DATA1 + 23] = batman.rcurrent;
        factory_info_data_2_t factory_info_data_2;
        ver_compare_t ver = get_ver_compare();

        factory_info_data_2.b.fw_same = ChipUIDAlgo_Check();//ver ==  FW_VER_SAME;//is_ver_left_new();
 #if UID_ENCRYPT
        factory_info_data_2.b.encrypt = 1;
#else
        factory_info_data_2.b.encrypt = 0;
#endif       
        factory_info_data_2.b.pair_l = (bud_info[BUD_ID_LFET][BUD_FLAG_B1_POS] & BUD_FLAG_B1_PAIRING)>0?1:0;
        factory_info_data_2.b.pair_r = (bud_info[BUD_ID_RIGHT][BUD_FLAG_B1_POS] & BUD_FLAG_B1_PAIRING)>0?1:0;
        factory_info_data_2.b.pend_l = is_ver_data_avilable(&bsys_l.fu[0]);
        factory_info_data_2.b.pend_r = is_ver_data_avilable(&bsys_r.fu[0]);
        factory_info_data_2.b.role_l = (bud_info[BUD_ID_LFET][BUD_FLAG_B1_POS]&BUD_FLAG_B1_MASTER)>0?1:0;
        factory_info_data_2.b.role_r = (bud_info[BUD_ID_RIGHT][BUD_FLAG_B1_POS]&BUD_FLAG_B1_MASTER)>0?1:0;
        buffer_uart_debug_tx[DEBUG_POS_DATA1 + 24] = factory_info_data_2.byt;
        
        buffer_uart_debug_tx[DEBUG_POS_DATA1 + 25] = get_case_org_vol()>>8;
        buffer_uart_debug_tx[DEBUG_POS_DATA1 + 26] = get_case_org_vol();

#if COMP_ADC
        uint16_t adc = get_adc_comp();
        buffer_uart_debug_tx[DEBUG_POS_DATA1 + 27] = adc>>8;
        buffer_uart_debug_tx[DEBUG_POS_DATA1 + 28] = adc;
        adc_temp();
        buffer_uart_debug_tx[DEBUG_POS_DATA1 + 29] = get_adc_temp()>>8;
        buffer_uart_debug_tx[DEBUG_POS_DATA1 + 30] = get_adc_temp();
        buffer_uart_debug_tx[DEBUG_POS_DATA1 + 31] = torch.ltemp/10;
        buffer_uart_debug_tx[DEBUG_POS_DATA1 + 32] = torch.rtemp/10;
#endif              
        buffer_uart_debug_tx[rx_len-1]=0x55;

        if(get_power_mode() == POWER_MODE_SLEEP)
            delay_ms(100);
        uart_debug_send(buffer_uart_debug_tx, rx_len);

#if TEST_FACTORY_NO_LED
#else
        // if(is_key_press())
        {
            if (color_test == 0 || color_test == 9)
            {
                cp_mode_set(RGB_CH_G);//绿
            }
            else if (color_test == 3 || color_test == 12)
            {
                cp_mode_set(RGB_CH_R);//红
            }
            else if (color_test == 6 || color_test == 15)
            {
                cp_mode_set(RGB_CH_B);//白
            }
            if (color_test < 16)
                color_test++;
        }
#endif
    }
}

uint8_t is_bud_lr_mac_same()
{
    uint8_t c;
    for (uint8_t i = 0; i < 6; i++)
    {
        c = (int16_t)bsys_r.ba[i] - (int16_t)bsys_l.ca[i];
        if(c)
            return 0;
        c = (int16_t)bsys_l.ba[i] - (int16_t)bsys_r.ca[i];
        if(c)
            return 0;
    }
    return 1;
}

uint8_t is_mac_data_avilable (uint8_t *data)
{
    return data[0] || data[1] || data[2]|| data[3]|| data[4]|| data[5];
}

uint8_t is_ver_gen1(uint8_t* fv)
{
    if((fv[0] == 6 && fv[1] == 8 && fv[2] == 8) || (fv[0] == 3))
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

uint8_t get_bud_mac(uint8_t bud_id)
{
    if(bud_uart_is_connect(bud_id))
    {
        if(bud_update_get_ver_flag(BUD_ID_LFET) )
        {
            return 1;
        } 
    }
    return 0;
}


uint8_t is_budx_gen1(uint8_t bud_id)
{
    if(bud_uart_is_connect(bud_id))
    {
        if(bud_update_get_ver_flag(bud_id) )
        {
            if (bud_id == BUD_ID_LFET)
            {
                return is_ver_gen1(&bsys_l.fv[0]);
            }
            else
            {
                return is_ver_gen1(&bsys_r.fv[0]);
            }
        }
    }
}


//mac 检测 1：匹配，2：不匹配，0：其他
buds_match_t get_bud_mac_match()
{
    if (bud_uart_is_connect(BUD_ID_LFET) && bud_uart_is_connect(BUD_ID_RIGHT))
    {
        if(bud_update_get_ver_flag(BUD_ID_LFET) && bud_update_get_ver_flag(BUD_ID_RIGHT))
        {
            //代不一样，mac也不匹配
            if (is_ver_gen1(&bsys_l.fv[0]) != is_ver_gen1(&bsys_r.fv[0]))
            {
                return BUDS_MAC_DISMATCH;
            }

            if(is_mac_data_avilable(bsys_l.ba) 
            && is_mac_data_avilable(bsys_r.ba)//对方的mac可以是0，解绑的时候
            )
            {
                if (is_bud_lr_mac_same())
                {
                    return BUDS_MAC_MATCH;
                }
                else
                {
                    return BUDS_MAC_DISMATCH;
                }
            }
            //有pengding，认为不匹配
            if (get_pending(BUD_ID_LFET) || get_pending(BUD_ID_RIGHT))
            {
                return BUDS_MAC_DISMATCH;
            }
        }
    }
    return BUDS_MAC_UNKNOWN;
}




uint8_t is_bud_gen1()
{
    // if (bud_uart_is_connect(BUD_ID_LFET) && bud_uart_is_connect(BUD_ID_RIGHT))
    {
        // if(bud_update_get_ver_flag(BUD_ID_LFET) && bud_update_get_ver_flag(BUD_ID_RIGHT))
        {
           if (is_ver_gen1(&bsys_l.fv[0]) && is_ver_gen1(&bsys_r.fv[0]))//不用判断在线，因为1代容易断开
           {
              return 1;
           }
        }
    }
    return 0;   
}

void factory_mode_ver_auto(void)
{
    if(is_factory_running)
    {
        uint16_t rx_len;
        buffer_uart_debug_tx[DEBUG_POS_HEAD1] = DEBUG_CMD_HEAD1;
        buffer_uart_debug_tx[DEBUG_POS_HEAD2] = DEBUG_CMD_HEAD2;
        
        buffer_uart_debug_tx[DEBUG_POS_ID1] = id;
        buffer_uart_debug_tx[DEBUG_POS_ID2] = crc;
        
        buffer_uart_debug_tx[DEBUG_POS_CMD] = 0x21;

        uint8_t *ver = VERSION_SHOW();
        uint8_t _len = sizeof(VERSION_SHOW());
        bytes_copy(&(buffer_uart_debug_tx[DEBUG_POS_DATA0]), ver, _len);

        rx_len = 7+_len+1;
        buffer_uart_debug_tx[DEBUG_POS_LEN_H] = rx_len>>8;
        buffer_uart_debug_tx[DEBUG_POS_LEN_L] = rx_len;

        buffer_uart_debug_tx[rx_len-1]=0x55;
        uart_debug_send(buffer_uart_debug_tx,rx_len);
    }
}


#if FACTORY_SEND_ID
void factory_mode_id_auto(void)
{
    if(is_factory_running)
    {
        uint8_t chip[12];
        GetUID(chip);
        uint16_t rx_len;
        uint8_t _len = 12;
        buffer_uart_debug_tx[DEBUG_POS_HEAD1] = DEBUG_CMD_HEAD1;
        buffer_uart_debug_tx[DEBUG_POS_HEAD2] = DEBUG_CMD_HEAD2;
        
        buffer_uart_debug_tx[DEBUG_POS_ID1] = id;
        buffer_uart_debug_tx[DEBUG_POS_ID2] = crc;
        
        buffer_uart_debug_tx[DEBUG_POS_CMD] = 0x31;

        bytes_copy(&(buffer_uart_debug_tx[DEBUG_POS_DATA0]), chip, _len);

        rx_len = 7+_len+1;
        buffer_uart_debug_tx[DEBUG_POS_LEN_H] = rx_len>>8;
        buffer_uart_debug_tx[DEBUG_POS_LEN_L] = rx_len;

        buffer_uart_debug_tx[rx_len-1]=0x55;
        uart_debug_send(buffer_uart_debug_tx,rx_len);
    }
}
#endif

// uint8_t is_factory_running_bud_left = 0;
// uint8_t is_factory_running_bud_right = 0;



uint8_t mac_send_count = 0;
// uint8_t dismatch_old = 0;
uint8_t bud_is_in[2] = {0,0};
void factory_mode_bud_auto(void)
{
    if(is_factory_running)
    {
        uint8_t _en = 0;


        if(get_bud_mac(BUD_ID_LFET) && bud_is_in[BUD_ID_LFET]==0)
        {
            bud_is_in[BUD_ID_LFET] = 1;
            mac_send_count = 10;
        }
        if(app_bud_is_inbox(BUD_ID_LFET)==0)
        {
            bud_is_in[BUD_ID_LFET] = 0;
        }
        if(get_bud_mac(BUD_ID_RIGHT) && bud_is_in[BUD_ID_RIGHT]==0)
        {
            bud_is_in[BUD_ID_RIGHT] = 1;
            mac_send_count = 10;
        }
        if(app_bud_is_inbox(BUD_ID_RIGHT)==0)
        {
            bud_is_in[BUD_ID_RIGHT] = 0;
        }
        
        // uint8_t dismatch = get_bud_mac_match();
        // if (dismatch_old != dismatch)
        // {
        //     dismatch_old = dismatch;
        //     mac_send_count = 10;

        // }
        if (mac_send_count > 0)
        {
            mac_send_count--;
             _en = 1;
            // is_factory_running_bud_left = 0;
            // is_factory_running_bud_right = 0;
        }

        // uint8_t _en = 0;
        // if(bsys_l.ba[0] != 0)
        // {
        //     if(is_factory_running_bud_left == 0)
        //     {
        //         is_factory_running_bud_left = 1;
        //         _en = 1;
        //     }
        // }
        // if(bsys_r.ba[0] != 0)
        // {
        //     if(is_factory_running_bud_right == 0)
        //     {
        //         is_factory_running_bud_right = 1;
        //         _en = 1;
        //     }
        // }
        if(_en == 0)
            return;
        uint16_t rx_len;
        buffer_uart_debug_tx[DEBUG_POS_HEAD1] = DEBUG_CMD_HEAD1;
        buffer_uart_debug_tx[DEBUG_POS_HEAD2] = DEBUG_CMD_HEAD2;

        buffer_uart_debug_tx[DEBUG_POS_CMD] = 0x22;

        uint8_t *ver = VERSION_SHOW();
        uint8_t _len = 18;

        bytes_copy(&(buffer_uart_debug_tx[DEBUG_POS_DATA0]), bsys_l.ba, _len);
        if(bud_is_in[BUD_ID_LFET]==0)
        {
            memset(&(buffer_uart_debug_tx[DEBUG_POS_DATA0]),0,18);
        }
        bytes_copy(&(buffer_uart_debug_tx[DEBUG_POS_DATA0+18]), bsys_r.ba, _len);
        if(bud_is_in[BUD_ID_RIGHT]==0)
        {
            memset(&(buffer_uart_debug_tx[DEBUG_POS_DATA0+18]),0,18);
        }
        rx_len = 7+2*_len+1;
        buffer_uart_debug_tx[DEBUG_POS_LEN_H] = rx_len>>8;
        buffer_uart_debug_tx[DEBUG_POS_LEN_L] = rx_len;

        buffer_uart_debug_tx[rx_len-1]=0x55;
        uart_debug_send(buffer_uart_debug_tx,rx_len);
        delay_ms(100);
    }
    else
    {
        mac_send_count = 10;
        // is_factory_running_bud_left = 0;
        // is_factory_running_bud_right = 0;
    }
}


uint8_t slow_cp_mode_step = 0;
uint8_t buffer_uart_debug_rx_slow[40];
uint8_t uart_debug_rx_slow_index = 0;

//-------------------
uint8_t cmd_recv_timer = 0;
uint8_t cmd_recv_state = 0;
void start_cmd_recv_timer()
{
    cmd_recv_timer = 0;
    cmd_recv_state = 1;
}

// uint8_t check_cmd_recv_timer()
// {
//     return cmd_recv_state == 2;
// }

// void update_cmd_recv_timer()
// {
//     if (cmd_recv_state == 1)
//     {
//         if (cmd_recv_timer < 3)//15
//         {
//             cmd_recv_timer++;
//         }
//         else
//         {
//             cmd_recv_state = 2;
//         }
//     }
// }

// void stop_cmd_recv_timer()
// {
//     cmd_recv_state = 0;
// }
//-------------------
uint8_t recv_cmd_mode = 0;

uint8_t check_recv_one_frame()
{
    return recv_cmd_mode == 1;
}
    uint16_t rx_len_1;


void factory_mode_handle(void)
{
    uint16_t rx_len;
    uint8_t buffer_uart_debug_rx[40];
    uint8_t buffer_uart_debug_tx[40];

    if (is_case_power_supply() == 0)
    {
        is_con_old = is_con_in();
        is_cmd_running = 0;
        is_factory_running = 0;
        return;
    }

    // if (check_cmd_recv_timer())
    // {
    //     stop_cmd_recv_timer();
    //     // if (buffer_uart_debug_rx_slow[0] == 0x0A && buffer_uart_debug_rx_slow[1] == 0x0A && buffer_uart_debug_rx_slow[2] == 0x0a)
    //     // {
    //     //     cmd_handler(buffer_uart_debug_rx_slow + 3, uart_debug_rx_slow_index - 3);
    //     // }
    //     // else
    //     {
    //         memset(buffer_uart_debug_rx_slow,sizeof(buffer_uart_debug_rx_slow),0);
    //         cmd_handler(buffer_uart_debug_rx_slow, uart_debug_rx_slow_index + 1);
    //     }
    //     uart_debug_rx_slow_index = 0;
    // }

    //使用空闲模式
    if (event.intr.recv_debug_uart == 0)
    {
        return;
    }
    event.intr.recv_debug_uart = 0;
    // delay_ms(1);

    // if (is_cmd_running )
    //     rx_len = uart_debug_receive_timeout(buffer_uart_debug_rx, sizeof(buffer_uart_debug_rx), 8);//延时影响主程序速度 ，注意接线自发自收的情况
    // else
    rx_len = uart_debug_receive_timeout(buffer_uart_debug_rx, sizeof(buffer_uart_debug_rx), 0);
    rx_len_1 = rx_len;
    if (rx_len)
    {
#if SUPPORT_SPLITE_UART
        if (buffer_uart_debug_rx[DEBUG_POS_HEAD1] != DEBUG_CMD_HEAD1 && buffer_uart_debug_rx[DEBUG_POS_HEAD2] != DEBUG_CMD_HEAD2)
        {
            if ((uart_debug_rx_slow_index + rx_len) <= sizeof(buffer_uart_debug_rx_slow)-1 )
            {
                if(buffer_uart_debug_rx[0] == 0x0d)
                {
                    bytes_copy(buffer_uart_debug_rx_slow + uart_debug_rx_slow_index, buffer_uart_debug_rx + 1, rx_len - 1);
                    uart_debug_rx_slow_index += rx_len - 1;
                }
                else
                {
                    bytes_copy(buffer_uart_debug_rx_slow + uart_debug_rx_slow_index, buffer_uart_debug_rx, rx_len);
                    uart_debug_rx_slow_index += rx_len;
                }
            }
            else
            {
                uart_debug_rx_slow_index = 0;
                recv_cmd_mode = 0;
            }
            if(buffer_uart_debug_rx[rx_len-1] == 0x0d || buffer_uart_debug_rx[rx_len-1] == 0x0a || buffer_uart_debug_rx[rx_len-1] == ']')
            {
                // stop_cmd_recv_timer();
                if(recv_cmd_mode == 0)
                {
                    recv_cmd_mode = 1; //情况：buffer_uart_debug_rx=[BSYS-L] rx_len=8
                }
                else if (recv_cmd_mode == 2)
                {
                    cmd_handler(buffer_uart_debug_rx, rx_len);
                }
                cmd_handler(buffer_uart_debug_rx_slow, uart_debug_rx_slow_index );//这个长度-有问题，+1 会出错
#if CLEAR_CMD_UART
                memset(buffer_uart_debug_rx, 0, sizeof(buffer_uart_debug_rx));
                memset(buffer_uart_debug_rx_slow, 0, sizeof(buffer_uart_debug_rx_slow));
#endif
                // bytes_copy(buffer_uart_debug_rx, buffer_uart_debug_rx_slow, uart_debug_rx_slow_index+1);
                // rx_len = uart_debug_rx_slow_index+1;
                // cmd_handler(buffer_uart_debug_rx, rx_len);
                uart_debug_rx_slow_index = 0;
                recv_cmd_mode = 0;
            }
            else
            {//收到一半：如"[LI"
                // start_cmd_recv_timer();
                recv_cmd_mode = 2;
                cmd_handler(buffer_uart_debug_rx, rx_len);
#if CLEAR_CMD_UART
                memset(buffer_uart_debug_rx, 0, sizeof(buffer_uart_debug_rx));
#endif
            }
        }
#else
        if (buffer_uart_debug_rx[DEBUG_POS_HEAD1] != DEBUG_CMD_HEAD1 && buffer_uart_debug_rx[DEBUG_POS_HEAD2] != DEBUG_CMD_HEAD2)
        {
            cmd_handler(buffer_uart_debug_rx, rx_len);
        }
#endif
        // uart_debug_send(buffer_uart_debug_rx, rx_len);
    }

    // if (rx_len == 1)
    // {
    //     if(slow_cp_mode_step == 0)
    //     {
    //         if (buffer_uart_debug_rx[0] == '[')
    //         {
    //             slow_cp_mode_step = 1;
    //             uart_debug_rx_slow_index = 0;
    //         }
    //     }
    //     else if(slow_cp_mode_step == 1)
    //     {
    //         if (buffer_uart_debug_rx[0] == ']')
    //         {
    //             slow_cp_mode_step = 2;
    //         }
    //     }
    //     uart_debug_send(buffer_uart_debug_rx, 1);

    //     buffer_uart_debug_rx_slow[uart_debug_rx_slow_index] = buffer_uart_debug_rx[0];
    //     if(slow_cp_mode_step == 2)
    //     {
    //         if(uart_debug_rx_slow_index <= 38)
    //         {
    //             bytes_copy(buffer_uart_debug_rx, buffer_uart_debug_rx_slow, uart_debug_rx_slow_index+1);
            
    //             if (buffer_uart_debug_rx[DEBUG_POS_HEAD1] != DEBUG_CMD_HEAD1 && buffer_uart_debug_rx[DEBUG_POS_HEAD2] != DEBUG_CMD_HEAD2)
    //             {
    //                 cmd_handler(buffer_uart_debug_rx, uart_debug_rx_slow_index+1);
    //             }
    //         }
    //         slow_cp_mode_step = 0;
    //     }
    //     uart_debug_rx_slow_index++;
    // }
    // else
    // {
    //     slow_cp_mode_step = 0;
    //     uart_debug_rx_slow_index = 0;
    // }

    // if (rx_len && rx_len != 1)
    if (rx_len)
    {
        // if (buffer_uart_debug_rx[DEBUG_POS_HEAD1] != DEBUG_CMD_HEAD1 && buffer_uart_debug_rx[DEBUG_POS_HEAD2] != DEBUG_CMD_HEAD2)
        // {
        //     cmd_handler(buffer_uart_debug_rx, rx_len);
        // }
        // //uart_debug_send(buffer_uart_debug_rx,rx_len);
        // else if (buffer_uart_debug_rx[DEBUG_POS_HEAD1] == DEBUG_CMD_HEAD1 && buffer_uart_debug_rx[DEBUG_POS_HEAD2] == DEBUG_CMD_HEAD2)

#if SUPPORT_AUTO_CHANGE_CP_FACTORY
        // if (event.main_timer_1 < 2 * 4)//3秒内--mac命令行软件时候，可能会有230400串口--同时预防其他情况下
        {
            if (is_cmd_state() == 0 && is_factory_state() == 0)
            {
                if (buffer_uart_debug_rx[DEBUG_POS_HEAD1] == 0xF8 && (rx_len < 4))
                {
                    is_factory_running = 1;
                    uart_debug_init();
                    is_factory_running = 0;
                }
            }
        }

#endif

        if (buffer_uart_debug_rx[DEBUG_POS_HEAD1] == DEBUG_CMD_HEAD1 && buffer_uart_debug_rx[DEBUG_POS_HEAD2] == DEBUG_CMD_HEAD2)
        {
            uart_debug_rx_slow_index = 0;

            bytes_copy(&(buffer_uart_debug_tx[0]), &(buffer_uart_debug_rx[0]), rx_len);
            if(buffer_uart_debug_rx[DEBUG_POS_CMD] == DEBUG_TEST_CMD_ONOFF)
            {
                is_factory_running = buffer_uart_debug_rx[DEBUG_POS_DATA0];
                is_factory_running_old = 0;
            }

            if(buffer_uart_debug_rx[DEBUG_POS_CMD] == DEBUG_TEST_CP_MODE_ONOFF)//0x82 切换cp模式
            {
                uint8_t mode_1 = buffer_uart_debug_rx[DEBUG_POS_DATA0]>0?1:0; //变成debug，不保存，复位恢复
                set_cp_mode(mode_1);
                DEBUG_LOG_EN(mode_1==0);
                if(mode_1 == 0)
                {
                    is_cmd_running = 0; // 退出
                    is_factory_running = 0;//退出，否则不能打印全？
                }
                //
                uint8_t mode = buffer_uart_debug_rx[DEBUG_POS_DATA1]>0?1:0;//变成debug，保存，复位有效
                flash_save_cp_mode(mode);//复位起效
            }

#if 1
            if(is_factory_running == 1)
            {
                uint8_t _resp = 1;
                switch (buffer_uart_debug_rx[DEBUG_POS_CMD])
                {
//                case DEBUG_TEST_CMD_ONOFF:
//                    is_factory_running = buffer_uart_debug_rx[DEBUG_POS_DATA0];
//                    break;
                case DEBUG_BOOST_VOL:
                case DEBUG_CASE_BAT_VOL:
                case DEBUG_CASE_SOC:

                    adc_init();//800ua
                    app_buds_in_box_handle();
                    update_case_soc();
                    uint16_t boost_adc = get_case_boost_voltage();
                    Reference_Voltage_Switch(ADC_REFENCE_Volt_VREF);//降低功耗
                    adc_deinit();

                    if (buffer_uart_debug_rx[DEBUG_POS_CMD] == DEBUG_BOOST_VOL)
                        uint16ouint8_t(boost_adc, &buffer_uart_debug_tx[DEBUG_POS_DATA0], &buffer_uart_debug_tx[DEBUG_POS_DATA1]);
                    else  if (buffer_uart_debug_rx[DEBUG_POS_CMD] == DEBUG_CASE_BAT_VOL)
                        uint16ouint8_t(get_case_vol(), &buffer_uart_debug_tx[DEBUG_POS_DATA0], &buffer_uart_debug_tx[DEBUG_POS_DATA1]);
                    // break;
                    else
                        buffer_uart_debug_tx[DEBUG_POS_DATA0] = get_case_bat_soc();
                // case DEBUG_CASE_SOC:

                    // adc_init(); // 800ua

                    // Reference_Voltage_Switch(ADC_REFENCE_Volt_VREF); // 降低功耗
                    // adc_deinit();

                    break;
                case DEBUG_CHARGE_STATUS:
                    buffer_uart_debug_tx[DEBUG_POS_DATA0] = get_charger_state(); //

                    break;
                case DEBUG_CHG_PG_STATUS:
                    buffer_uart_debug_tx[DEBUG_POS_DATA0] = is_con_in() || is_chg_in();
                    break;
                case DEBUG_WIRELESS_CHG_STATUS:
                    buffer_uart_debug_tx[DEBUG_POS_DATA0] = get_charger_state();
                    break;
                case DEBUG_BUDS_POSITION:
                    buffer_uart_debug_tx[DEBUG_POS_DATA0] = app_bud_is_inbox(BUD_ID_LFET);
                    buffer_uart_debug_tx[DEBUG_POS_DATA1] = app_bud_is_inbox(BUD_ID_RIGHT);
                    break;
                case DEBUG_SW_VERSION:
                    uint8_t *ver = VERSION_SHOW();
                    uint8_t _len = sizeof(VERSION_SHOW());
                    bytes_copy(&(buffer_uart_debug_tx[DEBUG_POS_DATA0]), ver, _len);

                    // buffer_uart_debug_tx[DEBUG_POS_DATA0] = ver[0];
                    // buffer_uart_debug_tx[DEBUG_POS_DATA0] = ver[1];
                    // buffer_uart_debug_tx[DEBUG_POS_DATA2] = ver[2];
                    rx_len = 0x07+_len;
                    // total_len = 0x0B;
                    break;
                case DEBUG_KEY_STATUS:
                    buffer_uart_debug_tx[DEBUG_POS_DATA0] = is_key_press();
                    break;
                case DEBUG_LID_STATUS:
                    buffer_uart_debug_tx[DEBUG_POS_DATA0] = is_lid_open();
                    break;
                case DEBUG_SET_LED_R:
                    if (0x01 == buffer_uart_debug_rx[DEBUG_POS_DATA0]) // 打开
                        cp_mode_set(RGB_CH_R); // 白色

                    else if (0x00 == buffer_uart_debug_rx[DEBUG_POS_DATA0])
                        led_display_off(); // 

                    break;
                case DEBUG_SET_LED_G:
                    if (0x01 == buffer_uart_debug_rx[DEBUG_POS_DATA0])
                        cp_mode_set(RGB_CH_G); // 白色
                    else if (0x00 == buffer_uart_debug_rx[DEBUG_POS_DATA0])
                        led_display_off(); // 
                    break;
                case DEBUG_SET_LED_B:
                    if (0x01 == buffer_uart_debug_rx[DEBUG_POS_DATA0])
                        cp_mode_set(RGB_CH_B); // 白色
                    else if (0x00 == buffer_uart_debug_rx[DEBUG_POS_DATA0])
                        led_display_off(); // 
                    break;
                case DEBUG_SET_RGB_ONOFF:
                    break;

                case DEBUG_LDO_ONOFF:
                    if (0x01 == buffer_uart_debug_rx[DEBUG_POS_DATA0])
                        gpio_on(DEAD_CASE_L_PORT, DEAD_CASE_L_PIN);
                    else if (0x00 == buffer_uart_debug_rx[DEBUG_POS_DATA0])
                        gpio_off(DEAD_CASE_L_PORT, DEAD_CASE_L_PIN);

                    break;
                case DEBUG_BOOST_ONOFF:
                    if (0x01 == buffer_uart_debug_rx[DEBUG_POS_DATA0])
                        gpio_on(BOOST_EN_PORT, BOOST_EN_PIN);
                    else if (0x00 == buffer_uart_debug_rx[DEBUG_POS_DATA0])
                        gpio_off(BOOST_EN_PORT, BOOST_EN_PIN);

                    break;
                case DEBUG_BUD_SELECT:
                    if (0x01 == buffer_uart_debug_rx[DEBUG_POS_DATA0])
                        gpio_on(BUD_EN_LEFT_RIGHT_PORT, BUD_EN_LEFT_RIGHT_PIN); // 左右耳选择，1右
                    else if (0x00 == buffer_uart_debug_rx[DEBUG_POS_DATA0])
                        gpio_off(BUD_EN_LEFT_RIGHT_PORT, BUD_EN_LEFT_RIGHT_PIN); // 左右耳选择，0左

                    break;
                case DEBUG_SLEEP_MODE:
                    buffer_uart_debug_tx[DEBUG_POS_DATA1] = DEBUG_REPLY_OK; // ok
                    set_power_mode(POWER_MODE_SLEEP);
                    break;
                case DEBUG_SW_RESET:
                    buffer_uart_debug_tx[DEBUG_POS_DATA1] = DEBUG_REPLY_OK; // ok
                    NVIC_SystemReset();
                    break;
                case DEBUG_FAULT_STATUS:
                    // buffer_uart_debug_tx[DEBUG_POS_DATA0] = get_fault(BUD_ID_LFET); 
                    // buffer_uart_debug_tx[DEBUG_POS_DATA1] = get_fault(BUD_ID_RIGHT); 
                    break;
                case DEBUG_BUDS_COMM01:
                    uint8_t err_cout[2] = {0,0};
                    for (uint8_t i = 0; i < 25; i++)
                    {
                        app_uart_send_one_cmd_LR(cmd_5E_ping);
                        err_cout[BUD_ID_LFET] += bud_uart_get_err_cout_in_cmd(BUD_ID_LFET);
                        err_cout[BUD_ID_RIGHT] += bud_uart_get_err_cout_in_cmd(BUD_ID_RIGHT);
                    }
                    // bud_uart[BUD_ID_RIGHT].err_count;
                    buffer_uart_debug_tx[DEBUG_POS_DATA0] = 100-err_cout[0];
                    buffer_uart_debug_tx[DEBUG_POS_DATA1] = 100-err_cout[1];
                    break;
                case DEBUG_BUDS_CAP:
                    app_uart_54();
                    buffer_uart_debug_tx[DEBUG_POS_DATA0] = bud_info[BUD_ID_LFET][BUD_INFO_LEN - 2];
                    buffer_uart_debug_tx[DEBUG_POS_DATA1] = bud_info[BUD_ID_RIGHT][BUD_INFO_LEN - 2];
                    break;
                case DEBUG_BUDS_CHG:
                    app_uart_54();
                    buffer_uart_debug_tx[DEBUG_POS_DATA0] = bud_info[BUD_ID_LFET][BUD_INFO_LEN - 1];
                    buffer_uart_debug_tx[DEBUG_POS_DATA1] = bud_info[BUD_ID_RIGHT][BUD_INFO_LEN - 1];
                    break;
                default:
                    _resp = 0;
                    break;
                }
                if(_resp)
                {
                    uart_debug_send(buffer_uart_debug_tx, rx_len);
                    uart_debug_rx_flush();
                    delay_ms(10);
                    // if(is_factory_running_old == 0)
                    //     delay_ms(100);
                }
            }
#endif
        }
    }
    uart_debug_rx_flush();
}

extern uint8_t is_bud_reset_flag;



void factory_mode_bud_reset(void)
{
    if(is_cmd_state())
    {
        uint8_t i;
        if (is_bud_reset_flag == 1)
        {
            // set_bud_bat_err_56(BUD_ID_LFET);
            // clear_bud_info_flag(BUD_ID_LFET);
            // clear_bud_info_flag(BUD_ID_RIGHT);
            // app_uart_send_one_cmd_1(BUD_ID_LFET, cmd_54_bat);
            // app_uart_send_one_cmd_1(BUD_ID_LFET, cmd_56_case_lid);
            // app_uart_send_one_cmd_1(BUD_ID_LFET, cmd_56_case_lid);
            // app_uart_send_one_cmd_1(BUD_ID_LFET, cmd_56_case_lid);
            // app_uart_send_one_cmd_1(BUD_ID_LFET, cmd_7C);
            app_uart_send_one_cmd_1(BUD_ID_LFET, cmd_5C_reset);
            set_bud_disconn(BUD_ID_LFET);

            // app_reset_bud(BUD_ID_LFET);
            for (i = 0; i < 2 * 9; i++)
            {
                set_boost_en(BUD_ID_LFET, 0);
                // send_uart_no_boost();
                // app_uart_send_one_cmd_1(BUD_ID_LFET, cmd_64_case_ver);
                factory_mode_handle();
                delay_ms(50); //
            }
            // delay_ms(150); //
            // for (i = 0; i < 100; i++)
            // {
            //     app_uart_send_one_cmd_1(BUD_ID_LFET, cmd_64_case_ver);
            // }

            app_uart_send_one_cmd_1(BUD_ID_LFET, cmd_54_bat);
            app_uart_send_one_cmd_1(BUD_ID_LFET, cmd_56_case_lid);
        }
        else if (is_bud_reset_flag == 2)
        {

            // set_bud_bat_err_56(BUD_ID_RIGHT);
            // clear_bud_info_flag(BUD_ID_RIGHT);
            // clear_bud_info_flag(BUD_ID_LFET);
            // app_uart_send_one_cmd_1(BUD_ID_RIGHT, cmd_54_bat);
            // app_uart_send_one_cmd_1(BUD_ID_RIGHT, cmd_56_case_lid);
            // app_uart_send_one_cmd_1(BUD_ID_RIGHT, cmd_56_case_lid);
            // app_uart_send_one_cmd_1(BUD_ID_RIGHT, cmd_56_case_lid);
            // app_uart_send_one_cmd_1(BUD_ID_RIGHT, cmd_56_case_lid);
            app_uart_send_one_cmd_1(BUD_ID_RIGHT, cmd_5C_reset);
            // app_uart_send_one_cmd_1(BUD_ID_RIGHT, cmd_7C);
            set_bud_disconn(BUD_ID_RIGHT);
            // app_reset_bud(BUD_ID_RIGHT);
            for (i = 0; i < 2 * 9; i++)
            {
                set_boost_en(BUD_ID_RIGHT, 0);
                // send_uart_no_boost();
                // app_uart_send_one_cmd_1(BUD_ID_LFET, cmd_64_case_ver);
                factory_mode_handle();
                delay_ms(50); //
            }
            // delay_ms(150); //
            // for (i = 0; i < 100; i++)
            // {
            //     app_uart_send_one_cmd_1(BUD_ID_RIGHT, cmd_64_case_ver);
            // }
            app_uart_send_one_cmd_1(BUD_ID_RIGHT, cmd_54_bat);
            app_uart_send_one_cmd_1(BUD_ID_RIGHT, cmd_56_case_lid);
        }
        is_bud_reset_flag = 0;
    }
}

