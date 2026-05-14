#ifndef __APP_BUD_CMD_H__
#define __APP_BUD_CMD_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "app_includes.h"

#define BUD_CMD_HEAD1           0xFF

#if SUPPORT_P2
#define BUD_CMD_HEAD2_B2        0xB2
#endif
#define BUD_CMD_HEAD2           0xBC

#if SUPPORT_P2
#define BUD_RX_BUFFER_SIZE      230
#define BUD_TX_LOAD_SIZE        230
#else
#define BUD_RX_BUFFER_SIZE      200
#define BUD_TX_LOAD_SIZE        200
#endif
#define BUD_RX_HEAD_BUFFER_LEN  8   //4~(tota_len-1) 实测自收发不丢数据，其他丢失
#define CASE_SN_LEN             20+1


typedef enum
{
#if SUPPORT_P2_TEST
    cmd_00             = 0x00,//??
    cmd_01             = 0x01,
    cmd_02             = 0x02,//??
    cmd_03             = 0x03,
    cmd_0C             = 0x0C,
    cmd_0D             = 0x0D,
#endif
    cmd_10             = 0x10,
    cmd_11             = 0x11,
    cmd_12             = 0x12,
    cmd_13             = 0x13,
#if SUPPORT_P2_TEST
    cmd_16             = 0x16,
    cmd_17             = 0x17,
    cmd_1C             = 0x1C,//??
    cmd_1D             = 0x1D,
    cmd_1E             = 0x1E,
    cmd_1F             = 0x1F,
    cmd_28             = 0x28,
    cmd_29             = 0x29,
    cmd_30             = 0x30,
    cmd_31             = 0x31,
    cmd_32             = 0x32,
    cmd_33             = 0x33,
#endif
    cmd_50_key         = 0x50,
    cmd_51             = 0x51,
    cmd_52_wakeupble   = 0x52,
    cmd_53             = 0x53,
    cmd_54_bat         = 0x54,
    cmd_55             = 0x55,
    cmd_56_case_lid    = 0x56,
    cmd_57             = 0x57,
    cmd_58             = 0x58,
    cmd_59             = 0x59,
    cmd_5A_set_role    = 0x5A,
    cmd_5B             = 0x5B,
    cmd_5E_ping        = 0x5E,
    cmd_5F             = 0x5F,
    cmd_5C_reset       = 0x5C,
    cmd_5D             = 0x5D,
    cmd_60             = 0x60,
    cmd_61             = 0x61,
    cmd_64_case_ver    = 0x64,
    cmd_65             = 0x65,
    cmd_66             = 0x66,//1代
    cmd_67             = 0x67,//1代
    cmd_6A             = 0x6A,
    cmd_6B             = 0x6B,

    cmd_70_bud_sn      = 0x70,
    cmd_71             = 0x71,
    cmd_7C             = 0x7C,
    cmd_7E             = 0x7E,
    cmd_7F             = 0x7F,
#if SUPPORT_P2_TEST
    cmd_92             = 0x92,
    cmd_93             = 0x93,
#endif

    cmd_96_sn          = 0x96,
    cmd_97             = 0x97,
#if SUPPORT_P2_TEST
    cmd_98             = 0x98,
    cmd_99             = 0x99,
#endif
    cmd_D0             = 0xD0,
    cmd_D1             = 0xD1,
    cmd_D8             = 0xD8,
    cmd_D9             = 0xD9,
    cmd_DA             = 0xDA,
    cmd_DB             = 0xDB,

    //cmd_58 指令的3种长度，指令还是58，长度不同
    // cmd_58_26h_len             = 0x81,
    // cmd_58_0fh_len             = 0x82,
    // cmd_58_13h_len             = 0x83,

} bud_cmd_t;

typedef struct _bud_str
{
    uint8_t head1;//0xFF
    uint8_t head2;//0xBC
    uint8_t total_len_h;
    uint8_t total_len_l;
    uint8_t seq;
    uint8_t cmd;
    uint8_t load_len_h;
    uint8_t load_len_l;
    uint8_t load[BUD_TX_LOAD_SIZE];
    uint8_t crc;
    uint8_t total_len;// load_en + 6
    uint8_t load_len;//cmd + load_en(2) + load
    uint8_t rx_buffer[BUD_RX_BUFFER_SIZE];
    uint16_t rx_total_len;// load_en + 6
    uint16_t rx_load_len;// load_en + 6
    uint16_t rx_buffer_counter;// load_en + 6
} BUD_STR_T;


#if SUPPORT_P2
typedef struct 
{
    uint8_t head1;//0xFF
    uint8_t head2;//0xB2
    uint8_t total_len_l;
    uint8_t total_len_h;
    uint8_t seq;
    uint8_t cmd;
    uint8_t x;
    uint8_t load[BUD_TX_LOAD_SIZE];
    uint8_t crc[4];
    uint8_t total_len; // load_en + 6
    uint8_t load_len;  // cmd + load_en(2) + load
} BUD_STR_2_T;
#endif

extern BUD_STR_T bud_str[2];
extern uint8_t cmd58_str[2][4];

void bud_cmd_init(void);
void bud_cmd_test(void);
void bud_cmd_tx(uint8_t bud,bud_cmd_t cmd);
uint8_t bud_cmd_rx(uint8_t bud);
void bud_rx_cmd_handler(uint8_t bud,bud_cmd_t cmd);
void bytes_copy(uint8_t *target,uint8_t *source,uint16_t len);
void bud_cmd_tx_retry(uint8_t bud);
uint8_t get_op_bud_ID(uint8_t bud);//计算相反的耳机ID

void budLR_cmd_tx(uint8_t bud,bud_cmd_t cmd);
uint8_t budLR_cmd_rx(uint8_t bud);

#ifdef __cplusplus
}
#endif

#endif /* __H__ */
