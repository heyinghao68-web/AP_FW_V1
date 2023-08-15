#ifndef __APP_BUD_MANAGE_H__
#define __APP_BUD_MANAGE_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "app_includes.h"

#define BUD_INFO_LEN                30
#define BUD_TX_RETRY                3//must not 0

#define BUD_ID_LFET                 0
#define BUD_ID_RIGHT                1
#define BUD_LINK_CONNECTED          1
#define BUD_LINK_DISCONNECTED       0
#define BUD_EVEN_FLAG_NONE          0x0000000
#define BUD_FLAG_WAIT_RX            0x0000001
#define BUD_FLAG_GET_BUD_INFO       0x0000002


typedef enum
{
    bud_state_sleep         = 1,
    bud_state_wakeup        = 2,
    bud_state_checkbud      = 3,
    bud_state_5e_ping       = 4,
    bud_state_64_version    = 5,
    bud_state_54_case_bat   = 6,
    bud_state_get_bud_info,   
    bud_state_56_bud_lid,    
} bud_state_t;


extern bud_state_t bud_state[2];
extern uint32_t bud_flag[2];
extern uint8_t bud_info[2][BUD_INFO_LEN];


void bud_manage(void);
void bud_manage_test(void);


#ifdef __cplusplus
}
#endif

#endif /* __H__ */
