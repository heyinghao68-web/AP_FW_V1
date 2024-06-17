#ifndef __APP_BUD_UART_H__
#define __APP_BUD_UART_H__

#include "app_includes.h"



void app_uart_state_handle(uint8_t bud_id);
// void app_uart_start(uint8_t bud_id, uint8_t cmd_id);
uint8_t app_uart_is_running(uint8_t bud_id);
void app_uart_lid_open();
void app_uart_lid_close();
void app_uart_pair();
void app_uart_update();
void app_uart_send_cmd_LR_1(uint8_t cmd);

#endif
