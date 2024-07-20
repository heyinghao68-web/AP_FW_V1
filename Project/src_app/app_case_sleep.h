#ifndef __APP_CASE_SLEEP_H__
#define __APP_CASE_SLEEP_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "n32l40x.h"

void rtc_init_500ms(void);
void rtc_init_30s(void);
void case_sleep(uint8_t is_short);
void app_sleep_mode_handle(void);
void app_set_nor_mode(void);
void gpio_sleep(void);



#ifdef __cplusplus
}
#endif

#endif /* __H__ */

