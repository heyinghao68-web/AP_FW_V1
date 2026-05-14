
#include "drver_budL_uart.h"
#include "app_includes.h"


volatile uint16_t uart_budL_rx_counter = 0;
uint8_t buffer_uart_budL_tx[UART_DEBUG_TX_BUFFER_ZIZE];// The size of the buffer is always a power of two
uint8_t buffer_uart_budL_rx[UART_DEBUG_RX_BUFFER_ZIZE];// The size of the buffer is always a power of two
// Create a FIFO structure
app_fifo_t fifo_uart_budL_rx;

void uart_budL_gpio_init()
{
    GPIO_InitType GPIO_InitStructure;

    /* Initialize GPIO_InitStructure */
    GPIO_InitStruct(&GPIO_InitStructure);

    /* Configure USARTy Tx as alternate function push-pull */
    GPIO_InitStructure.Pin            = USART_budL_TxPin;
    GPIO_InitStructure.GPIO_Mode      = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Alternate = USART_budL_Tx_GPIO_AF;
    GPIO_InitPeripheral(USART_budL_GPIO, &GPIO_InitStructure);


    /* Configure USARTy Rx as alternate function push-pull and pull-up */
    GPIO_InitStructure.Pin            = USART_budL_RxPin;
    GPIO_InitStructure.GPIO_Pull      = GPIO_Pull_Up;
    GPIO_InitStructure.GPIO_Alternate = USART_budL_Rx_GPIO_AF;
    GPIO_InitPeripheral(USART_budL_GPIO, &GPIO_InitStructure);

}


void uart_budL_init(void)
{
    USART_InitType USART_InitStructure;
    NVIC_InitType NVIC_InitStructure;
    
    /* Enable GPIO clock */
    RCC_EnableAPB2PeriphClk(USART_budL_GPIO_CLK, ENABLE);
    /* Enable USART Clock */
    USART_budL_RCC_EnableAPBxPeriphClk(USART_budL_CLK, ENABLE);
    
    /* Enable the USARTz Interrupt */
    NVIC_InitStructure.NVIC_IRQChannel                   = USART_budL_IRQ;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
    
    // Initialize FIFO structure
    uint32_t err_code = app_fifo_init(&fifo_uart_budL_rx, buffer_uart_budL_rx, (uint16_t)sizeof(buffer_uart_budL_rx));
    
    uart_budL_gpio_init();

    USART_StructInit(&USART_InitStructure);
    USART_InitStructure.BaudRate            = 921600;
    USART_InitStructure.WordLength          = USART_WL_8B;
    USART_InitStructure.StopBits            = USART_STPB_1;
    USART_InitStructure.Parity              = USART_PE_NO;
    USART_InitStructure.HardwareFlowControl = USART_HFCTRL_NONE;
    USART_InitStructure.Mode                = USART_MODE_RX | USART_MODE_TX;

    USART_Init(USART_budL, &USART_InitStructure);
    USART_ConfigInt(USART_budL, USART_INT_RXDNE, ENABLE);
    USART_Enable(USART_budL, ENABLE);
}

void uart_budL_close(void)
{
    USART_DeInit(USART_budL);
}


void uart_budL_send(uint8_t *p_buff, uint16_t length)
{
    uint16_t i = 0;
    
    USART_ConfigInt(USART_budL, USART_INT_RXDNE, DISABLE);
    for(i = 0; i < length; i++)
    {
        /* Send one byte from USART */
        USART_SendData(USART_budL, p_buff[i]);
        /* Loop until USARTy DAT register is empty */
        while (USART_GetFlagStatus(USART_budL, USART_FLAG_TXDE) == RESET)
        {
        }
    }
    USART_ConfigInt(USART_budL, USART_INT_RXDNE, ENABLE);
    delay_us(5);
    uart_budL_rx_flush();
}

uint16_t uart_budL_receive_timeout(uint8_t *p_buff, uint16_t rx_length, uint16_t timeout_ms)
{
    uint16_t i = 0;
    uint32_t real_len = 0;
    uint32_t real_len_temp;

    do
    {
        real_len_temp = rx_length - real_len;
        if(NRF_SUCCESS == app_fifo_read(&fifo_uart_budL_rx, p_buff + real_len, &real_len_temp))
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

void uart_budL_rx_flush(void)
{
    app_fifo_flush(&fifo_uart_budL_rx);
}


// #if USE_NEW_BORAD == 0

// /**
//  * @brief  This function handles global interrupt request.
//  */
// void USART_budL_IRQHandler(void)
// {
//     uint8_t rx_data;
//     if (USART_GetIntStatus(USART_budL, USART_INT_RXDNE) != RESET)
//     {
//         /* Read one byte from the receive data register */
//         rx_data = USART_ReceiveData(USART_budL);
//         app_fifo_put(&fifo_uart_budL_rx,rx_data);
//     }
// }
// #endif

void USART_budL_test(void)
{
    uint16_t rx_len;
    uint8_t buffer[20];

    uart_budL_send("USART_budL_test\n", strlen((char *)"USART_budL_tests\n")-1);
    while(1)
    {
        rx_len = uart_budL_receive_timeout(buffer, sizeof(buffer), 100);
        if(rx_len)
        {
            uart_budL_send(buffer,rx_len);
        }
    }
}

