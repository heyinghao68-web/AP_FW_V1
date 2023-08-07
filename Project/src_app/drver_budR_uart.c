
#include "drver_budR_uart.h"
#include "app_includes.h"




volatile uint16_t uart_budR_rx_counter = 0;
uint8_t buffer_uart_budR_tx[UART_DEBUG_TX_BUFFER_ZIZE];// The size of the buffer is always a power of two
uint8_t buffer_uart_budR_rx[UART_DEBUG_RX_BUFFER_ZIZE];// The size of the buffer is always a power of two
// Create a FIFO structure
app_fifo_t fifo_uart_budR_rx;

void uart_budR_gpio_init()
{
    GPIO_InitType GPIO_InitStructure;

    /* Initialize GPIO_InitStructure */
    GPIO_InitStruct(&GPIO_InitStructure);

    /* Configure USARTy Tx as alternate function push-pull */
    GPIO_InitStructure.Pin            = USART_budR_TxPin;
    GPIO_InitStructure.GPIO_Mode      = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Alternate = USART_budR_Tx_GPIO_AF;
    GPIO_InitPeripheral(USART_budR_GPIO, &GPIO_InitStructure);


    /* Configure USARTy Rx as alternate function push-pull and pull-up */
    GPIO_InitStructure.Pin            = USART_budR_RxPin;
    GPIO_InitStructure.GPIO_Pull      = GPIO_Pull_Up;
    GPIO_InitStructure.GPIO_Alternate = USART_budR_Rx_GPIO_AF;
    GPIO_InitPeripheral(USART_budR_GPIO, &GPIO_InitStructure);

}


void uart_budR_init(void)
{
    USART_InitType USART_InitStructure;
    NVIC_InitType NVIC_InitStructure;
    
    /* Enable GPIO clock */
    RCC_EnableAPB2PeriphClk(USART_budR_GPIO_CLK, ENABLE);
    /* Enable USART Clock */
    USART_budR_RCC_EnableAPBxPeriphClk(USART_budR_CLK, ENABLE);
    
    /* Enable the USARTz Interrupt */
    NVIC_InitStructure.NVIC_IRQChannel                   = USART_budR_IRQ;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
    
    // Initialize FIFO structure
    uint32_t err_code = app_fifo_init(&fifo_uart_budR_rx, buffer_uart_budR_rx, (uint16_t)sizeof(buffer_uart_budR_rx));
    
    uart_budR_gpio_init();

    USART_StructInit(&USART_InitStructure);
    USART_InitStructure.BaudRate            = 921600;
    USART_InitStructure.WordLength          = USART_WL_8B;
    USART_InitStructure.StopBits            = USART_STPB_1;
    USART_InitStructure.Parity              = USART_PE_NO;
    USART_InitStructure.HardwareFlowControl = USART_HFCTRL_NONE;
    USART_InitStructure.Mode                = USART_MODE_RX | USART_MODE_TX;

    USART_Init(USART_budR, &USART_InitStructure);
    USART_ConfigInt(USART_budR, USART_INT_RXDNE, ENABLE);
    USART_Enable(USART_budR, ENABLE);
}

void uart_budR_close(void)
{
    USART_DeInit(USART_budR);
}


void uart_budR_send(uint8_t *p_buff, uint16_t length)
{
    uint16_t i = 0;
    
    USART_ConfigInt(USART_budR, USART_INT_RXDNE, DISABLE);
    for(i = 0; i < length; i++)
    {
        /* Send one byte from USART */
        USART_SendData(USART_budR, p_buff[i]);
        /* Loop until USARTy DAT register is empty */
        while (USART_GetFlagStatus(USART_budR, USART_FLAG_TXDE) == RESET)
        {
        }
    }
    USART_ConfigInt(USART_budR, USART_INT_RXDNE, ENABLE);
    delay_us(5);
    uart_budR_rx_flush();
}

uint16_t uart_budR_receive_timeout(uint8_t *p_buff, uint16_t rx_length, uint16_t timeout_ms)
{
    uint16_t i = 0;
    uint32_t real_len = 0;
    uint32_t real_len_temp;

    do
    {
        real_len_temp = rx_length - real_len;
        if(NRF_SUCCESS == app_fifo_read(&fifo_uart_budR_rx, p_buff + real_len, &real_len_temp))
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

void uart_budR_rx_flush(void)
{
    app_fifo_flush(&fifo_uart_budR_rx);
}

/**
 * @brief  This function handles global interrupt request.
 */
void USART_budR_IRQHandler(void)
{
    uint8_t rx_data;
    if (USART_GetIntStatus(USART_budR, USART_INT_RXDNE) != RESET)
    {
        /* Read one byte from the receive data register */
        rx_data = USART_ReceiveData(USART_budR);
        app_fifo_put(&fifo_uart_budR_rx,rx_data);
    }
}

void USART_budR_test(void)
{
    uint16_t rx_len;
    uint8_t buffer[20];

    uart_budR_send("USART_budR_test\n", strlen((char *)"USART_budR_tests\n")-1);
    while(1)
    {
        rx_len = uart_budR_receive_timeout(buffer, sizeof(buffer), 100);
        if(rx_len)
        {
            uart_budR_send(buffer,rx_len);
        }
    }
}
