#ifndef __APP_BUD_UART_H__
#define __APP_BUD_UART_H__

#include "app_includes.h"



void app_uart_state_handle(uint8_t bud_id);
// void app_uart_start(uint8_t bud_id, uint8_t cmd_id);
void app_uart_lid_open(void);
void app_uart_lid_close(void);
void app_uart_pair(void);
void app_uart_update(void);
void app_uart_send_cmd_LR_1(uint8_t cmd);
void app_uart_set_role_left(void);
void app_uart_ping(void);
uint8_t bud_uart_is_connect(uint8_t bud_id);
void app_uart_wakeup(void);
uint8_t bud_uart_LR_disconnect(void);
void app_uart_buds_reset(void);
void app_uart_54(void);
void app_uart_send_one_cmd_1(uint8_t bud_id, uint8_t cmd);
uint8_t app_uart_send_one_cmd(uint8_t bud_id, uint8_t cmd);
void app_uart_reset(void);
void app_uart_send_one_cmd_LR(uint8_t cmd);
void app_uart_couple_x(uint8_t bud);
#endif
