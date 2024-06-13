
#include "drver_debug_uart.h"
#include "app_includes.h"




volatile uint16_t uart_debug_rx_counter = 0;
uint8_t buffer_uart_debug_tx[UART_DEBUG_TX_BUFFER_ZIZE];// The size of the buffer is always a power of two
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

void uart_debug_init(void)
{
    USART_InitType USART_InitStructure;
    NVIC_InitType NVIC_InitStructure;
    
    /* Enable GPIO clock */
    RCC_EnableAPB2PeriphClk(USART_debug_GPIO_CLK, ENABLE);
    /* Enable USART Clock */
    USART_debug_RCC_EnableAPBxPeriphClk(USART_debug_CLK, ENABLE);
    
    /* Enable the USARTz Interrupt */
    NVIC_InitStructure.NVIC_IRQChannel                   = USART_debug_IRQ;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    // Initialize FIFO structure
    uint32_t err_code = app_fifo_init(&fifo_uart_debug_rx, buffer_uart_debug_rx, (uint16_t)sizeof(buffer_uart_debug_rx));

    uart_debug_gpio_init();

    USART_StructInit(&USART_InitStructure);
    USART_InitStructure.BaudRate            = 921600;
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
    USART_DeInit(USART_debug);
}

#if 1
/* retarget the C library printf function to the USART */
int fputc(int ch, FILE* f)
{
    USART_SendData(USART_debug, (uint8_t)ch);
    while (USART_GetFlagStatus(USART_debug, USART_FLAG_TXDE) == RESET)
        ;

    return (ch);
}
#endif
void uart_debug_send(uint8_t *p_buff, uint16_t length)
{
    uint16_t i = 0;
    
    for(i = 0; i < length; i++)
    {
        /* Send one byte from USART */
        USART_SendData(USART_debug, p_buff[i]);
        /* Loop until USARTy DAT register is empty */
        while (USART_GetFlagStatus(USART_debug, USART_FLAG_TXDE) == RESET)
        {
        }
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

/**
 * @brief  This function handles global interrupt request.
 */
void USART_debug_APBxClkCmd_IRQHandler(void)
{
    uint8_t rx_data;
    if (USART_GetIntStatus(USART_debug, USART_INT_RXDNE) != RESET)
    {
        /* Read one byte from the receive data register */
        rx_data = USART_ReceiveData(USART_debug);
        app_fifo_put(&fifo_uart_debug_rx,rx_data);
    }
}



#define GPIO_PORT_LDO GPIOD
#define GPIO_PIN_LDO GPIO_PIN_14

#define GPIO_PORT_BOOST_EN GPIOD
#define GPIO_PIN_BOOST_EN GPIO_PIN_15

#define GPIO_PORT_UART_SEL GPIOB
#define GPIO_PIN_UART_SEL GPIO_PIN_13
void gpio_output_init(GPIO_Module* GPIOx, uint16_t Pin)
{    
    GPIO_InitType GPIO_InitStructure;
    
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = Pin;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(GPIOx, &GPIO_InitStructure);
}


#define TEST_IO_ON_OFF(x, num, port,pin,s)\
    if(num == x)\
    {\
        gpio_output_init(port, pin);\
        static uint8_t toggle_##num = 0;\
        if (toggle_##num)\
        {\
            DEBUG_LOG("[%s on]\n",s);\
            gpio_on(port, pin);\
        }\
        else\
        {\
            DEBUG_LOG("[%s off]\n",s);\
            gpio_off(port, pin);\
        }\
        toggle_##num = !toggle_##num;\
    }
void USART_debug_test(void)
{    
    uint16_t rx_len;
    uint8_t buffer[20];


    uart_debug_send("USART_debug_test\n", strlen((char *)"USART_debug_test\n")-1);
    while(1)
    {
        rx_len = uart_debug_receive_timeout(buffer, sizeof(buffer), 100);
        if(rx_len)
        {
            // 16	LDO使能ON/OFF
            // 17	BOOST使能ON/OFF
            // 18	L/R通道选择
            // 19	进入休眠
            TEST_IO_ON_OFF(buffer[0],0x16,GPIO_PORT_LDO,GPIO_PIN_LDO,"LDO");
            TEST_IO_ON_OFF(buffer[0],0x17,GPIO_PORT_BOOST_EN,GPIO_PIN_BOOST_EN,"BOOST");
            TEST_IO_ON_OFF(buffer[0],0x18,GPIO_PORT_UART_SEL,GPIO_PIN_UART_SEL,"L/R SEL");
            if(buffer[0] == 20)
            {
                case_sleep();
            }
            uart_debug_send(buffer,rx_len);

        }
    }
}
