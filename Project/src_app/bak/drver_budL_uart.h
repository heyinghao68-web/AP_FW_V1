#ifndef __DRVER_BUD_UART_H__
#define __DRVER_BUD_UART_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "n32l40x.h"
#include "app_includes.h"

#define USART_budL            USART3
#define USART_budL_IRQ        USART3_IRQn
#define USART_budL_GPIO       GPIOB
#define USART_budL_TxPin      GPIO_PIN_10// mcu TX ,PC RX
#define USART_budL_RxPin      GPIO_PIN_11
#define USART_budL_Tx_GPIO_AF GPIO_AF0_USART3//更换IO 需要更换AFn
#define USART_budL_Rx_GPIO_AF GPIO_AF5_USART3//更换IO 需要更换AFn
#define USART_budL_GPIO_CLK   RCC_APB2_PERIPH_GPIOB
#define USART_budL_CLK RCC_APB1_PERIPH_USART3
#define USART_budL_RCC_EnableAPBxPeriphClk RCC_EnableAPB1PeriphClk
#define USART_budL_IRQHandler USART3_IRQHandler


#define UART_BUDL_RX_BUFFER_ZIZE    1024// must be 2 4 8 16 32 64 128 256 512 1024
#define UART_BUDL_TX_BUFFER_ZIZE    128// must be 2 4 8 16 32 64 128 256 512 1024
extern volatile uint16_t uart_budL_rx_counter;
extern uint8_t buffer_uart_budL_rx[UART_BUDL_RX_BUFFER_ZIZE];
extern uint8_t buffer_uart_budL_tx[UART_BUDL_TX_BUFFER_ZIZE];
extern app_fifo_t fifo_uart_budL_rx;

uint16_t uart_budL_receive_timeout(uint8_t *p_buff, uint16_t rx_length, uint16_t timeout_ms);
void uart_budL_send_no_wait(uint8_t *p_buff, uint16_t length);
void uart_budL_send(uint8_t *p_buff, uint16_t length);
void uart_budL_init(void);
void uart_budL_rx_flush(void);
void USART_budL_test(void);

#ifdef __cplusplus
}
#endif

#endif /* __H__ */
