#ifndef __APP_FACTORY_H__
#define __APP_FACTORY_H__

#include "n32l40x.h"
// #include "app_includes.h"


void factory_mode_handle(void);
uint8_t is_factory_state(void);
void set_cmd_state(void);
void factory_mode_auto(void);
void factory_mode_ver_auto(void);
void factory_con_det_power_on(void);
void factory_mode_id_auto(void);
void factory_mode_bud_auto(void);

#endif
