#ifndef __APP_LIGHTNING_CMD_H__
#define __APP_LIGHTNING_CMD_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "app_includes.h"



void bud_cmd_init(void);
void lightning_en_cmd(GPIO_Module* GPIOx, uint16_t Pin);

#ifdef __cplusplus
}
#endif

#endif /* __H__ */
