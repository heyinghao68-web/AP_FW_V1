#ifndef __APP_LIGHTNING_CMD_H__
#define __APP_LIGHTNING_CMD_H__

#ifdef __cplusplus
extern "C" {
#endif

#define BUD_CMD_HEAD1           0xFF
#define BUD_CMD_HEAD2           0xBC
#define BUD_RX_BUFFER_SIZE      100
#define BUD_TX_LOAD_SIZE        100
#define BUD_RX_HEAD_BUFFER_LEN  4   //4~(tota_len-1) 实测自收发不丢数据，其他丢失


#include "app_includes.h"
typedef enum
{
    cmd_bat         = 0x54,
    cmd_case_lid    = 0x56,
    cmd_ping        = 0x5E,
    cmd_reset       = 0x5D,
    cmd_case_ver    = 0x64,
} bud_cmd_t;

void bud_cmd_init(void);
void bud_cmd_test(void);

#ifdef __cplusplus
}
#endif

#endif /* __H__ */
