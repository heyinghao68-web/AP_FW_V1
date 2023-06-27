#ifndef __DRVER_BUDR_UART_H__
#define __DRVER_BUDR_UART_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "n32l40x.h"
#include "app_includes.h"

#define USART_budR            USART1
#define USART_budR_IRQ        USART1_IRQn
#define USART_budR_GPIO       GPIOC
#define USART_budR_TxPin      GPIO_PIN_10// mcu TX ,PC RX
#define USART_budR_RxPin      GPIO_PIN_11
#define USART_budR_Tx_GPIO_AF GPIO_AF5_USART3//更换IO 需要更换AFn
#define USART_budR_Rx_GPIO_AF GPIO_AF5_USART3//更换IO 需要更换AFn
#define USART_budR_GPIO_CLK   RCC_APB2_PERIPH_GPIOC
#define USART_budR_CLK RCC_APB1_PERIPH_USART3
#define USART_budR_RCC_EnableAPBxPeriphClk RCC_EnableAPB1PeriphClk
#define USART_budR_IRQHandler USART1_IRQHandler111


#define UART_BUDL_RX_BUFFER_ZIZE    1024// must be 2 4 8 16 32 64 128 256 512 1024
#define UART_BUDL_TX_BUFFER_ZIZE    128// must be 2 4 8 16 32 64 128 256 512 1024
extern volatile uint16_t uart_budR_rx_counter;
extern uint8_t buffer_uart_budR_rx[UART_BUDL_RX_BUFFER_ZIZE];
extern uint8_t buffer_uart_budR_tx[UART_BUDL_TX_BUFFER_ZIZE];
extern app_fifo_t fifo_uart_budR_rx;

uint16_t uart_budR_receive_timeout(uint8_t *p_buff, uint16_t rx_length, uint16_t timeout_ms);
void uart_budR_send_no_wait(uint8_t *p_buff, uint16_t length);
void uart_budR_send(uint8_t *p_buff, uint16_t length);
void uart_budR_init(void);
void uart_budR_rx_flush(void);
void USART_budR_test(void);

#ifdef __cplusplus
}
#endif

#endif /* __H__ */
