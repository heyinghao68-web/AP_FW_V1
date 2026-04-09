#ifndef __APP_CP_CMD_H__
#define __APP_CP_CMD_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "app_includes.h"

typedef enum
{
    _CMD_ERROR = 0,
    _TSETELPPA,
    _BSYS_L,
    _BSYS_R,
    _lid,
    _BOUT_0,
    _BOUT_1,
    _BATMAN,
    _GG,
    _TORCH_B,
    _SCPSV_R,
    _SCPSV_L,
    _SR,
    _SV,
    _DM_00000000,
    _COUP,
    _CCLR_B,
    _BHR_L,
    _BHR_R,
    _TM_12,
    _PAIR_1_L,
    _PAIR_1_R,
    _PAIR_0_L,
    _PAIR_0_R,
    _BROLE_1_R,
    _BROLE_1_L,
    _BROLE_0_R,
    _BROLE_0_L,
    _DFU,
    _EAS_1,
    _LINK,
    _TTIM,
    _TUNNEL,
    _BTH,
    _FORCEUP,
    _CMD_UNKNOWN_WITHOUT_PARA,
    _CMD_UNKNOWN_WITH_PARA,
    _CMD_ILLEGAL,
    _LINK_L,
    _FSN,
    _DUT_L_BFSN,
    _DUT_R_BFSN,
    _TEST_DFU,

#if SUPPORT_PRO1_CP
    _BSV_L, 
    _BSV_R, 
    _PS, 
    _CRAP, 
    _MSTAT,
    _DM_,
    _MSV,
    _TORCH,
    _DM_XX,
#if SUPPORT_SELF_CP
    _SELF_DUT_L_BFSN,
    _SELF_DUT_R_BFSN,
    _START,
#endif
#if SUPPORT_P2_CP_CMD
    _CP_ON,
    _CP_OFF,
#endif
#endif

} cmd_id_t;

typedef struct
{
    cmd_id_t            cmd_id;
    uint8_t             cmd_len;
    uint8_t             cmd_str[20];
} cmd_list_t;

typedef struct
{
    uint8_t             RL;//RL
    uint8_t             ba[6];//Bluetooth address in Hex BA:D08B7E1961D2
    uint8_t             ca[6];//Couple address in Hex  CA:4C3275C25D49
    uint8_t             fv[3];//Bud active fifirmware version
    uint8_t             fu[3];//Bud pending fifirmware version
    uint8_t             hv[3];//Bud hardware version
    uint8_t             cv[3];//Case firmware update image in the bud
    uint8_t             pair;//Pairing Mode [0: off, 1: on]
    uint8_t             radio;//Radio state
    uint8_t             role[4];//Bud role [PRI: Primary, SEC: Secondary]
    uint8_t             s0;//Status byte0 in Hex
    uint8_t             s1;//Status byte1 in Hex
    uint8_t             s2;//Status byte2 in Hex
    uint8_t             len;//Payload length
    uint32_t            time;//Elapsed Time in milli seconds since last sys-info update.
    uint8_t             link;// Link status [0: Disconnected, 1: Connected, 2: Error - Retrying, 3: Cap detected trying to connect]
    uint8_t             scp_fw[3];//scp_fw
    uint8_t             scp_arch[3];//scp_arch
    uint8_t             sn[20];//sn
} bsys_t;//bud system

typedef struct
{
    uint8_t             case_soc;//Case battery State of charge (SOC) in %
    uint16_t            case_vol;//Case battery voltage in mV
    uint8_t             case_cs;//Case battery state [0: unknown, 1: discharging, 2: charging, 3: charged]
    uint8_t             lsoc;//Following info is for Left bud
    uint8_t             lcs;//Bud charging state
    uint16_t            lvol;//Bud battery voltage in mV
    uint16_t            lcurrent;//Bud charging current in mA
    uint8_t             llink;//Link status [0: Disconnected, 1: Connected, 2: Error Retrying, 3: Cap detected trying to connect]
    uint8_t             rsoc;//Following info is for Left bud
    uint8_t             rcs;//Bud charging state
    uint16_t            rvol;//Bud battery voltage in mV
    uint16_t            rcurrent;//Bud charging current in mA
    uint8_t             rlink;//Link status [0: Disconnected, 1: Connected, 2: Error Retrying, 3: Cap detected trying to connect]
} batman_t;//battery management

typedef struct
{
    uint16_t            vol;//Case battery voltage in mV
    uint16_t            current;//charging current in mA
#if TEMP_RANGE
    int16_t             temp;//temparturen
#else
    uint16_t            temp;//temparturen
#endif
    uint8_t             soc;//
    uint8_t             h;//unknow fix 02
    uint8_t             hv;//unknow fix 0
} gg_t;//gas gauge

typedef struct
{
    uint16_t            ltemp;
    uint16_t            rtemp;
} torch_t;//battery management

typedef struct
{
    uint8_t            lid;//lid
    uint8_t            bout;//boost out status
    uint8_t            sv[3];//software version
} cp_case_status_t;//battery management

typedef struct
{
    cmd_id_t           cmd_id;
    uint16_t           cmd_len;
    uint16_t           pare_char_position;
} cp_cmd_info_t;//battery management

extern bsys_t bsys_l;// 0:R  1:L
extern bsys_t bsys_r;// 0:R  1:L
extern batman_t batman;
extern gg_t gg;
extern torch_t torch;
extern cp_case_status_t cp_case_status;
extern cp_cmd_info_t cp_cmd_info;
void cmd_handler(uint8_t *cmd, uint32_t len);

#ifdef __cplusplus
}
#endif

#endif /* __H__ */

