#ifndef __APP_BUD_H__
#define __APP_BUD_H__

#include "app_includes.h"


#define DEBUG_LOG(s, ...)           \
        printf(s, ##__VA_ARGS__);   \

void bud_update_in_box_state(uint8_t bud_id);
void bud_init();


#endif
