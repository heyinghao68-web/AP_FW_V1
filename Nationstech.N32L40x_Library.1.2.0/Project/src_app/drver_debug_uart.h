#ifndef __DRVER_UART_H__
#define __DRVER_UART_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "n32l40x.h"
#include "app_includes.h"

#define uart_debug                UART4
#define uart_debug_GPIO           GPIOB
#define uart_debug_CLK            RCC_APB2_PERIPH_UART4
#define uart_debug_GPIO_CLK       RCC_APB2_PERIPH_GPIOB
#define uart_debug_RxPin          GPIO_PIN_15
#define uart_debug_TxPin          GPIO_PIN_14
#define uart_debug_Rx_GPIO_AF     GPIO_AF6_UART4
#define uart_debug_Tx_GPIO_AF     GPIO_AF6_UART4
#define uart_debug_APBxClkCmd     RCC_EnableAPB2PeriphClk
#define uart_debug_DAT_Base       (UART4_BASE + 0x04)
#define uart_debug_Tx_DMA_Channel DMA_CH5
#define uart_debug_Tx_DMA_FLAG    DMA_FLAG_TC5
#define uart_debug_Tx_DMA_REMAP   DMA_REMAP_UART4_TX
#define uart_debug_Rx_DMA_Channel DMA_CH2
#define uart_debug_Rx_DMA_FLAG    DMA_FLAG_TC2
#define uart_debug_Rx_DMA_REMAP   DMA_REMAP_UART4_RX
#define uart_debug_IRQn           UART4_IRQn


#define UART_DEBUG_RX_BUFFER_ZIZE    1024// must be 2 4 8 16 32 64 128 256 512 1024
#define UART_DEBUG_TX_BUFFER_ZIZE    128// must be 2 4 8 16 32 64 128 256 512 1024
extern volatile uint16_t uart_debug_rx_counter;
extern uint8_t buffer_uart_debug_rx[UART_DEBUG_RX_BUFFER_ZIZE];
extern uint8_t buffer_uart_debug_tx[UART_DEBUG_RX_BUFFER_ZIZE];
extern app_fifo_t fifo_uart_debug_rx;

uint16_t uart_debug_receive_timeout(uint8_t *p_buff, uint16_t rx_length, uint16_t timeout_ms);
void uart_debug_send_no_wait(uint8_t *p_buff, uint16_t length);
void uart_debug_send(uint8_t *p_buff, uint16_t length);
void uart_debug_init(void);
void uart_debug_rx_flush(void);

#ifdef __cplusplus
}
#endif

#endif /* __H__ */
