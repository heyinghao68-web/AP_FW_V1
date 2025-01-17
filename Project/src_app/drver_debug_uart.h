#ifndef __DRVER_UART_H__
#define __DRVER_UART_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "n32l40x.h"
#include "app_includes.h"

//#define USART_debug            UART4
//#define USART_debug_IRQ        UART4_IRQn
//#define USART_debug_GPIO       GPIOB
//#define USART_debug_TxPin      GPIO_PIN_14// mcu TX ,PC RX
//#define USART_debug_RxPin      GPIO_PIN_15
//#define USART_debug_Rx_GPIO_AF GPIO_AF6_UART4
//#define USART_debug_Tx_GPIO_AF GPIO_AF6_UART4
//#define USART_debug_GPIO_CLK   RCC_APB2_PERIPH_GPIOB
//#define USART_debug_CLK RCC_APB2_PERIPH_UART4
//#define USART_debug_RCC_EnableAPBxPeriphClk RCC_EnableAPB2PeriphClk
//#define USART_debug_APBxClkCmd_IRQHandler UART4_IRQHandler



//#if 1
// #if USE_LPUART

// // #if USE_NEW_BORAD

// #define USART_debug            LPUART
// #define USART_debug_IRQ        LPUART_IRQn
// #define USART_debug_GPIO       GPIOB
// #define USART_debug_TxPin      GPIO_PIN_6// mcu TX ,PC RX
// #define USART_debug_RxPin      GPIO_PIN_7
// #define USART_debug_Tx_GPIO_AF GPIO_AF6_LPUART//更换IO 需要更换AFn
// #define USART_debug_Rx_GPIO_AF GPIO_AF6_LPUART//更换IO 需要更换AFn
// #define USART_debug_GPIO_CLK    RCC_APB2_PERIPH_GPIOB
// #define USART_debug_CLK         RCC_APB2_PERIPH_USART1
// #define USART_debug_RCC_EnableAPBxPeriphClk RCC_EnableAPB2PeriphClk
// #define USART_debug_APBxClkCmd_IRQHandler LPUART_IRQHandler
// #define UART_DEBUG_RX_BUFFER_ZIZE    1024// must be 2 4 8 16 32 64 128 256 512 1024
// #define UART_DEBUG_TX_BUFFER_ZIZE    128// must be 2 4 8 16 32 64 128 256 512 1024

// #else


#if USE_GF_P1

#define USART_debug            UART5
#define USART_debug_IRQ        UART5_IRQn
#define USART_debug_GPIO       GPIOB

#define USART_debug_TxPin      GPIO_PIN_4// mcu TX ,PC RX
#define USART_debug_RxPin      GPIO_PIN_5
#define USART_debug_Tx_GPIO_AF GPIO_AF6_UART5//更换IO 需要更换AFn
#define USART_debug_Rx_GPIO_AF GPIO_AF7_UART5//更换IO 需要更换AFn

#define USART_debug_GPIO_CLK   RCC_APB2_PERIPH_GPIOB
#define USART_debug_CLK RCC_APB2_PERIPH_UART5
#define USART_debug_RCC_EnableAPBxPeriphClk RCC_EnableAPB2PeriphClk
#define USART_debug_APBxClkCmd_IRQHandler UART5_IRQHandler
#define UART_DEBUG_RX_BUFFER_ZIZE    1024// must be 2 4 8 16 32 64 128 256 512 1024
#define UART_DEBUG_TX_BUFFER_ZIZE    128// must be 2 4 8 16 32 64 128 256 512 1024

#else
#define USART_debug            USART3
#define USART_debug_IRQ        USART3_IRQn
#define USART_debug_GPIO       GPIOB

#define USART_debug_TxPin      GPIO_PIN_10// mcu TX ,PC RX
#define USART_debug_RxPin      GPIO_PIN_11
#define USART_debug_Tx_GPIO_AF GPIO_AF0_USART3//更换IO 需要更换AFn
#define USART_debug_Rx_GPIO_AF GPIO_AF5_USART3//更换IO 需要更换AFn

#define USART_debug_GPIO_CLK   RCC_APB2_PERIPH_GPIOB
#define USART_debug_CLK RCC_APB1_PERIPH_USART3
#define USART_debug_RCC_EnableAPBxPeriphClk RCC_EnableAPB1PeriphClk
#define USART_debug_APBxClkCmd_IRQHandler USART3_IRQHandler
#define UART_DEBUG_RX_BUFFER_ZIZE    1024// must be 2 4 8 16 32 64 128 256 512 1024
#define UART_DEBUG_TX_BUFFER_ZIZE    128// must be 2 4 8 16 32 64 128 256 512 1024
#endif

// #endif


extern volatile uint16_t uart_debug_rx_counter;
extern uint8_t buffer_uart_debug_rx[UART_DEBUG_RX_BUFFER_ZIZE];
extern uint8_t buffer_uart_debug_tx[UART_DEBUG_TX_BUFFER_ZIZE];
extern app_fifo_t fifo_uart_debug_rx;

uint16_t uart_debug_receive_timeout(uint8_t *p_buff, uint16_t rx_length, uint16_t timeout_ms);
void uart_debug_send_no_wait(uint8_t *p_buff, uint16_t length);
void uart_debug_send(uint8_t *p_buff, uint16_t length);
void uart_debug_init(void);
void uart_debug_rx_flush(void);
void USART_debug_test(void);

#ifdef __cplusplus
}
#endif

#endif /* __H__ */
