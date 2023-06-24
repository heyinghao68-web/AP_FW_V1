#ifndef __APP_LIGHTNING_CMD_H__
#define __APP_LIGHTNING_CMD_H__

#ifdef __cplusplus
extern "C" {
#endif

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
