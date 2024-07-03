#ifndef __DRVER_BUDLR_UART_H__
#define __DRVER_BUDLR_UART_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "n32l40x.h"
#include "app_includes.h"


#define USART_budLR            USART1
#define USART_budLR_IRQ        USART1_IRQn

#if 1   ///PA9---tx、PA10---rx, 硬件测试 
#define USART_budLR_GPIO       UART_MCU2BUD_PORT
#define USART_budLR_TxPin      UART_MCU2BUD_PIN// mcu TX ,PC RX
#define USART_budLR_RxPin      UART_BUD2MCU_PIN
// #define USART_budLR_GPIO       GPIOA
// #define USART_budLR_TxPin      GPIO_PIN_9// mcu TX ,PC RX
// #define USART_budLR_RxPin      GPIO_PIN_10
#define USART_budLR_Tx_GPIO_AF GPIO_AF4_USART1//更换IO 需要更换AFn
#define USART_budLR_Rx_GPIO_AF GPIO_AF4_USART1//更换IO 需要更换AFn
#endif


#define USART_budLR_GPIO_CLK   RCC_APB2_PERIPH_GPIOA
#define USART_budLR_CLK RCC_APB2_PERIPH_USART1
#define USART_budLR_RCC_EnableAPBxPeriphClk RCC_EnableAPB2PeriphClk
#define USART_budLR_APBxClkCmd_IRQHandler USART1_IRQHandler
#define UART_BUDLR_RX_BUFFER_ZIZE    1024// must be 2 4 8 16 32 64 128 256 512 1024
#define UART_BUDLR_TX_BUFFER_ZIZE    128// must be 2 4 8 16 32 64 128 256 512 1024

extern volatile uint16_t uart_budLR_rx_counter;
extern uint8_t buffer_uart_budLR_rx[UART_BUDLR_RX_BUFFER_ZIZE];
extern uint8_t buffer_uart_budLR_tx[UART_BUDLR_TX_BUFFER_ZIZE];
extern app_fifo_t fifo_uart_budLR_rx;

uint16_t uart_budLR_receive_timeout(uint8_t *p_buff, uint16_t rx_length, uint16_t timeout_ms);
void uart_budLR_send_no_wait(uint8_t *p_buff, uint16_t length);
void uart_budLR_send(uint8_t *p_buff, uint16_t length);
void uart_budLR_init(void);
void uart_budLR_rx_flush(void);
void USART_budLR_test(void);




#ifdef __cplusplus
}
#endif

#endif /* __H__ */
