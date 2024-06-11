#ifndef __APP_CASE_H__
#define __APP_CASE_H__
// #include "app_includes.h"
#include "app_comm.h"

// void app_case_set_event(lid_event_t _event);
// void app_case_handle();
// void app_case_update_timer();
void app_case_handle(app_comm_event_t _event);
void get_power_state(void);

#endif /* __H__ */

