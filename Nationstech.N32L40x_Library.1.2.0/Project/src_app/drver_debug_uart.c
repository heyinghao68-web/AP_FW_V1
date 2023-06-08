
#include "drver_debug_uart.h"
#include "app_includes.h"

#define USART_debug            UART4
#define USART_debug_GPIO       GPIOB
#define USART_debug_CLK        RCC_APB1_PERIPH_USART3
#define USART_debug_GPIO_CLK   RCC_APB2_PERIPH_GPIOB
#define USART_debug_RxPin      GPIO_PIN_14
#define USART_debug_TxPin      GPIO_PIN_15
#define USART_debug_Rx_GPIO_AF GPIO_AF6_UART4
#define USART_debug_Tx_GPIO_AF GPIO_AF6_UART4
#define USART_debug_APBxClkCmd RCC_EnableAPB2PeriphClk


volatile uint16_t uart_debug_rx_counter = 0;
uint8_t buffer_uart_debug_tx[UART_DEBUG_RX_BUFFER_ZIZE];// The size of the buffer is always a power of two
uint8_t buffer_uart_debug_rx[UART_DEBUG_RX_BUFFER_ZIZE];// The size of the buffer is always a power of two
// Create a FIFO structure
app_fifo_t fifo_uart_debug_rx;

void uart_debug_gpio_init()
{
    GPIO_InitType GPIO_InitStructure;

    /* Initialize GPIO_InitStructure */
    GPIO_InitStruct(&GPIO_InitStructure);

    /* Configure USARTy Tx as alternate function push-pull */
    GPIO_InitStructure.Pin            = USART_debug_TxPin;
    GPIO_InitStructure.GPIO_Mode      = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Alternate = USART_debug_Tx_GPIO_AF;
    GPIO_InitPeripheral(USART_debug_GPIO, &GPIO_InitStructure);


    /* Configure USARTy Rx as alternate function push-pull and pull-up */
    GPIO_InitStructure.Pin            = USART_debug_RxPin;
    GPIO_InitStructure.GPIO_Pull      = GPIO_Pull_Up;
    GPIO_InitStructure.GPIO_Alternate = USART_debug_Rx_GPIO_AF;
    GPIO_InitPeripheral(USART_debug_GPIO, &GPIO_InitStructure);

}

void uart_debug_DMA_Configuration(void)
{
    DMA_InitType DMA_InitStructure;

    /* USART_Tx_DMA_Channel (triggered by USART Tx event) Config */
    DMA_DeInit(uart_debug_Tx_DMA_Channel);
    DMA_StructInit(&DMA_InitStructure);
    DMA_InitStructure.PeriphAddr     = uart_debug_DAT_Base;
    DMA_InitStructure.MemAddr        = (uint32_t)buffer_uart_debug_tx;
    DMA_InitStructure.Direction      = DMA_DIR_PERIPH_DST;
    DMA_InitStructure.BufSize        = sizeof(buffer_uart_debug_tx);
    DMA_InitStructure.PeriphInc      = DMA_PERIPH_INC_DISABLE;
    DMA_InitStructure.DMA_MemoryInc  = DMA_MEM_INC_ENABLE;
    DMA_InitStructure.PeriphDataSize = DMA_PERIPH_DATA_SIZE_BYTE;
    DMA_InitStructure.MemDataSize    = DMA_MemoryDataSize_Byte;
    DMA_InitStructure.CircularMode   = DMA_MODE_NORMAL;
    DMA_InitStructure.Priority       = DMA_PRIORITY_VERY_HIGH;
    DMA_InitStructure.Mem2Mem        = DMA_M2M_DISABLE;
    DMA_Init(uart_debug_Tx_DMA_Channel, &DMA_InitStructure);
    DMA_RequestRemap(uart_debug_Tx_DMA_REMAP, DMA, uart_debug_Tx_DMA_Channel, ENABLE);

    /* USART RX DMA1 Channel (triggered by USARTz Rx event) Config */
    DMA_DeInit(uart_debug_Rx_DMA_Channel);
    DMA_InitStructure.PeriphAddr = uart_debug_DAT_Base;
    DMA_InitStructure.MemAddr    = (uint32_t)buffer_uart_debug_rx;
    DMA_InitStructure.Direction  = DMA_DIR_PERIPH_SRC;
    DMA_InitStructure.BufSize    = sizeof(buffer_uart_debug_rx);
    DMA_Init(uart_debug_Rx_DMA_Channel, &DMA_InitStructure);
    DMA_RequestRemap(uart_debug_Rx_DMA_REMAP, DMA, uart_debug_Rx_DMA_Channel, ENABLE);
}

void uart_debug_init(void)
{
    USART_InitType USART_InitStructure;

    // Initialize FIFO structure
    uint32_t err_code = app_fifo_init(&fifo_uart_debug_rx, buffer_uart_debug_rx, (uint16_t)sizeof(buffer_uart_debug_rx));

    uart_debug_gpio_init();

    USART_StructInit(&USART_InitStructure);
    USART_InitStructure.BaudRate            = 230400;
    USART_InitStructure.WordLength          = USART_WL_8B;
    USART_InitStructure.StopBits            = USART_STPB_1;
    USART_InitStructure.Parity              = USART_PE_NO;
    USART_InitStructure.HardwareFlowControl = USART_HFCTRL_NONE;
    USART_InitStructure.Mode                = USART_MODE_RX | USART_MODE_TX;

    USART_Init(USART_debug, &USART_InitStructure);
    USART_ConfigInt(USART_debug, USART_INT_RXDNE, ENABLE);
    USART_Enable(USART_debug, ENABLE);
}

void uart_debug_close(void)
{
    USART_DeInit(uart_debug);
}


void uart_debug_send(uint8_t *p_buff, uint16_t length)
{
    uint16_t i = 0;
    
    uart_debug_rx_flush();
    for(i = 0; i < length; i++)
    {
        /* Loop until USARTy DAT register is empty */
        while (USART_GetFlagStatus(USART_debug, USART_FLAG_TXDE) == RESET)
        {
        }
        /* Send one byte from USART */
        USART_SendData(USART_debug, p_buff[i]);
    }
}

void copy_uint8_t(uint8_t *target, uint8_t *source, uint16_t len)
{
    uint16_t i = 0;

    for(i = 0; i < len; i++)
    {
        target[i] = source[i];
    }
}

uint16_t uart_debug_receive_timeout(uint8_t *p_buff, uint16_t rx_length, uint16_t timeout_ms)
{
    uint16_t i = 0;
    uint32_t real_len = 0;
    uint32_t real_len_temp;

    do
    {
        real_len_temp = rx_length - real_len;
        if(NRF_SUCCESS == app_fifo_read(&fifo_uart_debug_rx, p_buff + real_len, &real_len_temp))
        {
            i = 0;
            real_len += real_len_temp;
            if(real_len >= rx_length)
            {
                break;
            }
        }
        else
        {
            i++;
            delay_ms(1);
        }
    }
    while(i < timeout_ms);

    return real_len;
}

void uart_debug_rx_flush(void)
{
    app_fifo_flush(&fifo_uart_debug_rx);
}
