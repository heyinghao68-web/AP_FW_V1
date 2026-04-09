#ifndef __APP_BUD_MANAGE_H__
#define __APP_BUD_MANAGE_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "app_includes.h"
#include "app_config.h"

#if SUPPORT_P2
#define BUD_INFO_LEN_P2             66
#endif
#define BUD_INFO_LEN                29
#define BUD_TX_RETRY                3//must not 0,原则同一序列号，最多连发3次

#define BUD_ID_LFET                 0
#define BUD_ID_RIGHT                1
#define BUD_LINK_CONNECTED          1
#define BUD_LINK_DISCONNECTED       0
#define BUD_EVEN_FLAG_NONE          0x0000000
#define BUD_FLAG_WAIT_RX            0x0000001
#define BUD_FLAG_GET_BUD_INFO       0x0000002
#define BUD_FLAG_BUD_SLEEP          0x0000004
#define BUD_FLAG_CASE_SLEEP         0x0000010

#define BUD_FLAG_B1_POS             21
#define BUD_FLAG_B1_PAIRING         0x01//手机进行配对中1，手机没有在进行配对0，两个耳机分别进行，先进行主机配对再进行从机配对，已确认
#define BUD_FLAG_B1_MASTER          0x02//主1，从0，已确认
#define BUD_FLAG_B1_BLE_CONNECTED   0x08//已连接1，未连接0，待确认
#define BUD_FLAG_B1_BLE_DFU         0x40//升级
#define BUD_FLAG_B1_80              0x80//未知
#define BUD_FLAG_B1_RESET           0x04//配对中2（配对状态保存，直到配对结束）
#define BUD_FLAG_B1_BLE_CONNECT     0x10//蓝牙连接

#define BUD_FLAG_B2_POS             22
#define BUD_FLAG_B2_BLE_AD          0x01//蓝牙广播1，关闭广播0

#define BUD_FLAG_58_FEEDBACK_MASK_1      0x06//58指令后，bit2=1, bit1=0

// #if SUPPORT_P2_TEST
// #define BUD_FLAG_B2_58_L28_FEEDBACK     0x02//配对时候，发58(28长度)，左右两边置位，发58(11长度)
// #endif

#define BUD_FLAG_B2_80              0x80//未知

#define BUD_FLAG_B3_LID             0x02//开盖1，关盖0，已确认

typedef enum
{
    bud_state_sleep         = 1,
    bud_state_wakeup,
    bud_state_checkbud,
    bud_state_64_version,
    bud_state_5e_ping,
    bud_state_54_case_bat,
    bud_state_56_bud_lid,
    bud_state_52_key,
} bud_state_t;


extern bud_state_t bud_state[2];
extern uint32_t bud_flag[2];
#if SUPPORT_P2
extern uint8_t bud_info[2][BUD_INFO_LEN_P2];
#else
extern uint8_t bud_info[2][BUD_INFO_LEN];
#endif
extern uint8_t bud_update[200];
extern uint8_t bud_addr_last[20];

void bud_update_set_len(uint8_t bud, uint8_t len);
uint8_t bud_update_get_len(uint8_t bud);
void bud_update_set_flag(uint8_t bud, uint8_t flag);
uint8_t bud_update_get_flag(uint8_t bud);

void bud_update_set_ver_flag(uint8_t bud, uint8_t ver_is_update);
uint8_t bud_update_get_ver_flag(uint8_t bud);

void bud_manage(void);
void bud_manage_test(void);
void bud_flag_handler(uint8_t bud);
void key_check(void);
void lid_check(void);
// void case_sleep(void);
void sleep_test(void);
uint8_t is_pairing(uint8_t bud);
void clear_bud_info_flag(uint8_t bud);


#ifdef __cplusplus
}
#endif

#endif /* __H__ */
