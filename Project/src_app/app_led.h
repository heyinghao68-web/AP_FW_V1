#ifndef __APP_LED_H__
#define __APP_LED_H__
#include "app_includes.h"

#define LED_FULL_SOC_WHEN_CHARGING 90
#define LED_FULL_SOC_WHEN_DISCHARGE 60

// typedef enum
// {
//     COLOR_OFF,
//     COLOR_R,
//     COLOR_G,
//     COLOR_B,
//     COLOR_WHITE,
// }led_color_t;



void led_state_handle(app_event_t _event);
// void led_set(led_color_t _color);
// void led_power_on_done(void);

#endif /* __H__ */

