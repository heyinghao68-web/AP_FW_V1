#ifndef __APP_CASE_SLEEP_H__
#define __APP_CASE_SLEEP_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "n32l40x.h"

void rtc_init_500ms();
void rtc_init_30s();
void case_sleep(void);
void app_sleep_mode_handle();
void app_sleep_reset();
void gpio_sleep(void);



#ifdef __cplusplus
}
#endif

#endif /* __H__ */

