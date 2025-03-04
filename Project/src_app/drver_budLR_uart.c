#include "drver_budLR_uart.h"
#include "app_includes.h"

volatile uint16_t uart_budLR_rx_counter = 0;
uint8_t buffer_uart_budLR_tx[UART_BUDLR_TX_BUFFER_ZIZE];// The size of the buffer is always a power of two
uint8_t buffer_uart_budLR_rx[UART_BUDLR_RX_BUFFER_ZIZE];// The size of the buffer is always a power of two
// Create a FIFO structure
app_fifo_t fifo_uart_budLR_rx;


void uart_budLR_gpio_init()
{
    GPIO_InitType GPIO_InitStructure;

    /* Initialize GPIO_InitStructure */
    GPIO_InitStruct(&GPIO_InitStructure);

    //初始化左右耳使能引脚
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = BUD_EN_LEFT_RIGHT_PIN;
    GPIO_InitStructure.GPIO_Pull    = GPIO_Pull_Up;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(BUD_EN_LEFT_RIGHT_PORT, &GPIO_InitStructure);
    gpio_on(BUD_EN_LEFT_RIGHT_PORT, BUD_EN_LEFT_RIGHT_PIN);


    /* Configure USARTy Tx as alternate function push-pull */
    GPIO_InitStructure.Pin            = UART_MCU2BUD_PIN;
    GPIO_InitStructure.GPIO_Mode      = GPIO_Mode_AF_PP;
    //GPIO_InitStructure.GPIO_Pull      = GPIO_Pull_Up;   ///
    GPIO_InitStructure.GPIO_Alternate = USART_budLR_Tx_GPIO_AF;
    GPIO_InitPeripheral(UART_MCU2BUD_PORT, &GPIO_InitStructure);


    /* Configure USARTy Rx as alternate function push-pull and pull-up */
    GPIO_InitStructure.Pin            = UART_BUD2MCU_PIN;
    GPIO_InitStructure.GPIO_Pull      = GPIO_Pull_Up;
    GPIO_InitStructure.GPIO_Alternate = USART_budLR_Rx_GPIO_AF;
    GPIO_InitPeripheral(UART_BUD2MCU_PORT, &GPIO_InitStructure);
}

//左右耳共用串口
void uart_budLR_init(void)
{
    USART_InitType USART_InitStructure;
    NVIC_InitType NVIC_InitStructure;
    
    /* Enable GPIO clock */
    RCC_EnableAPB2PeriphClk(USART_budLR_GPIO_CLK, ENABLE);
    /* Enable USART Clock */
    USART_budLR_RCC_EnableAPBxPeriphClk(USART_budLR_CLK, ENABLE);
    
    /* Enable the USARTz Interrupt */
    NVIC_InitStructure.NVIC_IRQChannel                   = USART_budLR_IRQ;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    // Initialize FIFO structure
    uint32_t err_code = app_fifo_init(&fifo_uart_budLR_rx, buffer_uart_budLR_rx, (uint16_t)sizeof(buffer_uart_budLR_rx));

    uart_budLR_gpio_init();

    USART_StructInit(&USART_InitStructure);
    USART_InitStructure.BaudRate            = 921600;
    USART_InitStructure.WordLength          = USART_WL_8B;
    USART_InitStructure.StopBits            = USART_STPB_1;
    USART_InitStructure.Parity              = USART_PE_NO;
    USART_InitStructure.HardwareFlowControl = USART_HFCTRL_NONE;
    USART_InitStructure.Mode                = USART_MODE_RX | USART_MODE_TX;

    USART_Init(USART_budLR, &USART_InitStructure);
    USART_ConfigInt(USART_budLR, USART_INT_RXDNE, ENABLE);
    USART_Enable(USART_budLR, ENABLE);
}

void uart_budLR_close(void)
{
    USART_DeInit(USART_budLR);
}


void uart_budLR_send(uint8_t *p_buff, uint16_t length)
{
    uint16_t i = 0;

    USART_ConfigInt(USART_budLR, USART_INT_RXDNE, DISABLE);
    for(i = 0; i < length; i++)
    {
        /* Send one byte from USART */
        USART_SendData(USART_budLR, p_buff[i]);
        /* Loop until USARTy DAT register is empty */
        while (USART_GetFlagStatus(USART_budLR, USART_FLAG_TXDE) == RESET)
        {
        }
    }
    USART_ConfigInt(USART_budLR, USART_INT_RXDNE, ENABLE);
    delay_us(5);
    uart_budLR_rx_flush();
}


// void copy_uint8_t(uint8_t *target, uint8_t *source, uint16_t len)
// {
//     uint16_t i = 0;

//     for(i = 0; i < len; i++)
//     {
//         target[i] = source[i];
//     }
// }

uint16_t uart_budLR_receive_timeout(uint8_t *p_buff, uint16_t rx_length, uint16_t timeout_ms)
{
    uint16_t i = 0;
    uint32_t real_len = 0;
    uint32_t real_len_temp;

    do
    {
        real_len_temp = rx_length - real_len;
        if(NRF_SUCCESS == app_fifo_read(&fifo_uart_budLR_rx, p_buff + real_len, &real_len_temp))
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
// #if _TEST_2
//             if (i%10 == 1)
//             {
//                 factory_mode_handle();
//             }
// #endif
        }
    }
    while(i < timeout_ms);

    return real_len;
}

void uart_budLR_rx_flush(void)
{
    app_fifo_flush(&fifo_uart_budLR_rx);
}

/**
 * @brief  This function handles global interrupt request.
 */
void USART_budLR_APBxClkCmd_IRQHandler(void)
{
    static uint8_t count = 0;
    uint8_t rx_data;
		// uint8_t recv = 0;
    if (USART_GetIntStatus(USART_budLR, USART_INT_RXDNE) != RESET)
    {
        /* Read one byte from the receive data register */
        rx_data = USART_ReceiveData(USART_budLR);
        app_fifo_put(&fifo_uart_budLR_rx,rx_data);
        // count = 0;
				// recv = 1;
    }
    
		if (USART_GetIntStatus(USART_budLR, USART_INT_PEF) != RESET
    || USART_GetIntStatus(USART_budLR, USART_INT_FEF) != RESET
    || USART_GetIntStatus(USART_budLR, USART_INT_OREF) != RESET
    )
    {
        // /*Read the STS register first,and the read the DAT 
        // register to clear the overflow interrupt*/
        // (void)USART_budLR->STS;
        // (void)USART_budLR->DAT;
        USART_ReceiveData(USART_budLR);
    }
    else
    {
			 (void)USART_budLR->STS;
			 (void)USART_budLR->DAT;
			
        // if (recv == 0)
        //     count++;
    }

//  USART_ClrIntPendingBit(USART_budLR,USART_IT_CTS);
}

// void USART_budLR_test(void)
// {    
//     uint16_t rx_len;
//     uint8_t buffer[20];
//     uint8_t i = 0;

//     uart_budLR_send("USART_budLR_test\n", strlen((char *)"USART_budLR_test\n")-1);
//     while(1)
//     {
//         rx_len = uart_budLR_receive_timeout(buffer, sizeof(buffer), 500);
//         if(rx_len)
//         {
//             //uart_debug_send(buffer,rx_len);
// #if 1
//             //if((cmd_59 == cmd) || (cmd_5B == cmd))
//             {
//                 //uint8_t i = 0;
//                 printf("\nbudLR: rx_buff: ");
//                 for(i=0; i< buffer[3]; i++)
//                     printf("%02x ", buffer[i]);
//                 printf("\n");
//             }
// #endif

//         }
//         printf("debug.\n");
//         delay_ms(500);
//         bud_cmd_tx(BUD_ID_LFET, cmd_5E_ping);
//     }
// }





