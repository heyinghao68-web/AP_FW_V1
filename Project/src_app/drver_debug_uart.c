
#include "drver_debug_uart.h"
#include "app_includes.h"
#if USE_USB_CDC
#include "hw_config.h"   /* cdc_send / cdc_tx_in_progress for USB CDC mirror */
#endif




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

// #if 1
// #if USE_NEW_BORAD
#if USE_LPUART

// void RCC_LPUART_Configuration(uint32_t LPUART_CLK_SRC)
// {
//     /* Enable GPIO clock */
//     RCC_EnableAPB2PeriphClk(USART_debug_GPIO_CLK, ENABLE);

//     switch(LPUART_CLK_SRC)
//     {
//         case RCC_LPUARTCLK_SRC_LSE:
//         {            
//             RCC_EnableAPB1PeriphClk (RCC_APB1_PERIPH_PWR, ENABLE); 
//             PWR->CTRL1 |= PWR_CTRL1_DRBP;
//             /* Configures the External Low Speed oscillator (LSE) */
//             RCC_ConfigLse(RCC_LSE_ENABLE,0x1FF);
//             while (RCC_GetFlagStatus(RCC_LDCTRL_FLAG_LSERD) == RESET)
//             {
//             }
//             /* Specifies the LPUART clock source, LSE selected as LPUART clock */
//             RCC_ConfigLPUARTClk(RCC_LPUARTCLK_SRC_LSE);
//         }
//         break;
//         case RCC_LPUARTCLK_SRC_HSI:
//         {
//             /* Configures the High Speed Internal RC clock (HSI) */
//             RCC_ConfigHsi(RCC_HSI_ENABLE);
//             while (RCC_GetFlagStatus(RCC_CTRL_FLAG_HSIRDF) == RESET)
//             {
//             }
//             /* Specifies the LPUART clock source, HSI selected as LPUART clock */
//             RCC_ConfigLPUARTClk(RCC_LPUARTCLK_SRC_HSI);
//         }
//         break;
//         case RCC_LPUARTCLK_SRC_SYSCLK:
//         {
//             /* Specifies the LPUART clock source, SYSCLK selected as LPUART clock */
//             RCC_ConfigLPUARTClk(RCC_LPUARTCLK_SRC_SYSCLK);
//         }
//         break;
//         default:
//         {
//             /* Specifies the LPUART clock source, APB1 selected as LPUART clock */
//             RCC_ConfigLPUARTClk(RCC_LPUARTCLK_SRC_APB1);
//         }
//         break;
//     }    
    
//     /* Enable LPUART Clock */    
//     RCC_EnableRETPeriphClk(RCC_RET_PERIPH_LPUART, ENABLE);
// }

// void uart_debug_init(void)
// {
//     LPUART_InitType LPUART_InitStructure;
//     NVIC_InitType NVIC_InitStructure;
    
//     /* Enable GPIO clock */
//     RCC_EnableAPB2PeriphClk(USART_debug_GPIO_CLK, ENABLE);
//     /* Enable USART Clock */
//     USART_debug_RCC_EnableAPBxPeriphClk(USART_debug_CLK, ENABLE);
//     /* System Clocks Configuration */
//     RCC_LPUART_Configuration(RCC_LPUARTCLK_SRC_APB1); ///
    
//     /* Enable the USARTz Interrupt */
//     NVIC_InitStructure.NVIC_IRQChannel                   = USART_debug_IRQ;
//     NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
//     NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 1;
//     NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
//     NVIC_Init(&NVIC_InitStructure);
    
//     // Initialize FIFO structure
//     uint32_t err_code = app_fifo_init(&fifo_uart_debug_rx, buffer_uart_debug_rx, (uint16_t)sizeof(buffer_uart_debug_rx));
    
//     uart_debug_gpio_init();
    
//     LPUART_DeInit();
//     LPUART_StructInit(&LPUART_InitStructure);
//     LPUART_InitStructure.BaudRate            = 921600;
//     //LPUART_InitStructure.WordLength          = USART_WL_8B;
//     //LPUART_InitStructure.StopBits            = USART_STPB_1;
//     LPUART_InitStructure.Parity              = LPUART_PE_NO;
//     LPUART_InitStructure.RtsThreshold        = LPUART_RTSTH_FIFOFU;
//     LPUART_InitStructure.HardwareFlowControl = LPUART_HFCTRL_NONE;
//     LPUART_InitStructure.Mode                = LPUART_MODE_RX | LPUART_MODE_TX;

//     LPUART_Init(&LPUART_InitStructure);
//     //LPUART_ConfigInt(LPUART_INT_FIFO_NE, ENABLE);
//     LPUART_ConfigInt(LPUART_INT_FIFO_NE, DISABLE);
//     //LPUART_ConfigInt(LPUART_INT_TXC, ENABLE);
// }

// void uart_debug_close(void)
// {
//     LPUART_DeInit();
// }


// void uart_debug_send(uint8_t *p_buff, uint16_t length)
// {
//     uint16_t i = 0;

//     LPUART_ConfigInt(LPUART_INT_FIFO_NE, DISABLE);
//     for(i = 0; i < length; i++)
//     {
//         /* Send one byte from USART */
//         LPUART_SendData(p_buff[i]);
//         /* Loop until USARTy DAT register is empty */
//         //while (LPUART_GetFlagStatus(USART_FLAG_TXDE) == RESET)
//         while (LPUART_GetFlagStatus(LPUART_FLAG_TXC) == RESET)
//         {
//         }
//         LPUART_ClrFlag(LPUART_FLAG_TXC);
//     }
//     delay_us(5);
//     ///LPUART_ConfigInt(LPUART_INT_FIFO_NE, ENABLE);
//     ///delay_us(5);
//     uart_debug_rx_flush();
// }

// #if 1
// /* retarget the C library printf function to the LPUART */
// int fputc(int ch, FILE* f)
// {
//     LPUART_SendData((uint8_t)ch);
//     while (LPUART_GetFlagStatus(LPUART_FLAG_TXC) == RESET)
//         ;
//     LPUART_ClrFlag(LPUART_FLAG_TXC);

//     return (ch);
// }
// #endif

// uint16_t uart_debug_receive_timeout(uint8_t *p_buff, uint16_t rx_length, uint16_t timeout_ms)
// {
//     uint16_t i = 0;
//     uint32_t real_len = 0;
//     uint32_t real_len_temp;

//     do
//     {
//         real_len_temp = rx_length - real_len;
//         if(NRF_SUCCESS == app_fifo_read(&fifo_uart_debug_rx, p_buff + real_len, &real_len_temp))
//         {
//             i = 0;
//             real_len += real_len_temp;
//             if(real_len >= rx_length)
//             {
//                 break;
//             }
//         }
//         else
//         {
//             i++;
//             delay_ms(1);
//         }
//     }
//     while(i < timeout_ms);

//     return real_len;
// }

// void uart_debug_rx_flush(void)
// {
//     app_fifo_flush(&fifo_uart_debug_rx);
// }

// /**
//  * @brief  This function handles global interrupt request.
//  */
// void USART_debug_IRQHandler(void)
// {
//     uint8_t rx_data;
//     if (LPUART_GetIntStatus(LPUART_INT_FIFO_NE) != RESET)
//     {
//         /* Read one byte from the receive data register */
//         rx_data = LPUART_ReceiveData();
//         app_fifo_put(&fifo_uart_debug_rx,rx_data);
//     }
// }

#else

static uint8_t init_aurt_fifo = 0;

void uart_debug_init(void)
{
#if ACC_RECV
    if (is_acc_forbit_debug_uart())
        return ;
#endif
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
    if(init_aurt_fifo == 0)
    {
        init_aurt_fifo = 1;
        uint32_t err_code = app_fifo_init(&fifo_uart_debug_rx, buffer_uart_debug_rx, (uint16_t)sizeof(buffer_uart_debug_rx));
    }

    uart_debug_gpio_init();

    USART_StructInit(&USART_InitStructure);
    if (is_cp_mode())
    {
#if USE_DEBUG_UART_921600
        USART_InitStructure.BaudRate = 921600;

#if SUPPORT_AUTO_CHANGE_CP_FACTORY
        if(is_factory_state())
        {
            USART_InitStructure.BaudRate = 230400;
        }
#endif
#else
        USART_InitStructure.BaudRate = 230400;
#endif
    }
    else
    {
        USART_InitStructure.BaudRate = 750000;
    }
#if TEST_DEBUG_UART_921600
        USART_InitStructure.BaudRate = 921600;
#endif

    USART_InitStructure.WordLength          = USART_WL_8B;
    USART_InitStructure.StopBits            = USART_STPB_1;
    USART_InitStructure.Parity              = USART_PE_NO;
    USART_InitStructure.HardwareFlowControl = USART_HFCTRL_NONE;
    USART_InitStructure.Mode                = USART_MODE_RX | USART_MODE_TX;

    USART_Init(USART_debug, &USART_InitStructure);
    USART_ConfigInt(USART_debug, USART_INT_RXDNE, ENABLE);

#if USE_UART_IDLE 
    USART_ConfigInt(USART_debug, USART_INT_IDLEF, ENABLE);//开启空闲中断
#endif

    USART_Enable(USART_debug, ENABLE);
    // set_en_debug_uart(1);
}


#if 1
/* retarget the C library printf function to the USART */
int fputc(int ch, FILE* f)
{
#if ACC_RECV

    if (is_acc_forbit_debug_uart())
        return 0;
    // if ((USART_debug->CTRL1 | ((uint16_t)0x2000)) == 0)
    //     return 0;
#endif
    USART_SendData(USART_debug, (uint8_t)ch);
    while (USART_GetFlagStatus(USART_debug, USART_FLAG_TXDE) == RESET)
        ;

#if USE_USB && USE_USB_CDC
    /* Mirror the byte into the CDC TX FIFO (non-blocking). When USB host
     * is connected this lets printf banners / DEBUG_LOG reach the upper
     * computer over the virtual COM port too.                              */
    {
        uint8_t b = (uint8_t)ch;
        cdc_send(&b, 1);
    }
#endif

    return (ch);
}
#endif
void uart_debug_send(uint8_t *p_buff, uint16_t length)
{
    uint16_t i = 0;
#if ACC_RECV
    if(is_acc_forbit_debug_uart())
        return;
#endif

    for(i = 0; i < length; i++)
    {
        /* Send one byte from USART */
        USART_SendData(USART_debug, p_buff[i]);
        /* Loop until USARTy DAT register is empty */
        while (USART_GetFlagStatus(USART_debug, USART_FLAG_TXDE) == RESET)
        {
        }
    }

    /* Mirror the same bytes to the USB CDC virtual COM port. cdc_send is
     * fully buffered (512-byte ring) and non-blocking - it silently drops
     * if USB isn't configured yet or the FIFO is full.                      */
#if USE_USB && USE_USB_CDC
    cdc_send(p_buff, length);
#endif
}


void uart_debug_close(void)
{
    set_en_debug_uart(0);
    USART_DeInit(USART_debug);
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
    // USART_Enable(USART_budLR, DISABLE);
        real_len_temp = rx_length - real_len;
        if(NRF_SUCCESS == app_fifo_read(&fifo_uart_debug_rx, p_buff + real_len, &real_len_temp))
        {
            i = 0;
            real_len += real_len_temp;
            if(real_len >= rx_length)
            {
                break;
            }
    // USART_Enable(USART_budLR, ENABLE);
        }
        else
        {
    // USART_Enable(USART_budLR, ENABLE);
            i++;
            // if (timeout_ms != 0)//不能增加，会有接收bug？？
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
#if NO_LR_UART_INT_WHEN_CP
    USART_Enable(USART_budLR, DISABLE);
#endif
    uint8_t rx_data;
    if (USART_GetIntStatus(USART_debug, USART_INT_RXDNE) != RESET)
    {
        /* Read one byte from the receive data register */
        rx_data = USART_ReceiveData(USART_debug);
        app_fifo_put(&fifo_uart_debug_rx,rx_data);
#if USE_UART_IDLE == 0
        event.intr.recv_debug_uart = 1;
#endif
        event.dfu_cp_intr_timer = 0;
    }

#if USE_UART_IDLE 
    if (USART_GetIntStatus(USART_debug, USART_INT_IDLEF) != RESET)
    {
        // /* Read one byte from the receive data register */
        // rx_data = USART_ReceiveData(USART_debug);
        // app_fifo_put(&fifo_uart_debug_rx,rx_data);
        // USART_ClrIntPendingBit(USART_debug, USART_INT_IDLEF); //清除接收中断标志位
        (void)USART_debug->STS;
        (void)USART_debug->DAT;
        event.intr.recv_debug_uart = 1;
        event.dfu_cp_intr_timer = 0;
    }   
#endif

    if(USART_GetIntStatus(USART_debug, USART_INT_OREF) != RESET)
    {
        /*Read the STS register first,and the read the DAT 
        register to clear the overflow interrupt*/
        (void)USART_debug->STS;
        (void)USART_debug->DAT;
    }
#if NO_LR_UART_INT_WHEN_CP
    USART_Enable(USART_budLR, ENABLE);
#endif
}


#endif

// #define GPIO_PORT_LDO GPIOD
// #define GPIO_PIN_LDO GPIO_PIN_14

// #define GPIO_PORT_BOOST_EN GPIOD
// #define GPIO_PIN_BOOST_EN GPIO_PIN_15

// #define GPIO_PORT_UART_SEL GPIOB
// #define GPIO_PIN_UART_SEL GPIO_PIN_13
// void gpio_output_init(GPIO_Module* GPIOx, uint16_t Pin)
// {    
//     GPIO_InitType GPIO_InitStructure;
    
//     GPIO_InitStruct(&GPIO_InitStructure);
//     GPIO_InitStructure.Pin        = Pin;
//     GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
//     GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
//     GPIO_InitPeripheral(GPIOx, &GPIO_InitStructure);
// }


// #define TEST_IO_ON_OFF(x, num, port,pin,s)\
//     if(num == x)\
//     {\
//         gpio_output_init(port, pin);\
//         static uint8_t toggle_##num = 0;\
//         if (toggle_##num)\
//         {\
//             DEBUG_LOG("[%s on]\n",s);\
//             gpio_on(port, pin);\
//         }\
//         else\
//         {\
//             DEBUG_LOG("[%s off]\n",s);\
//             gpio_off(port, pin);\
//         }\
//         toggle_##num = !toggle_##num;\
//     }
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
            // // 16	LDO使能ON/OFF
            // // 17	BOOST使能ON/OFF
            // // 18	L/R通道选择
            // // 19	进入休眠
            // TEST_IO_ON_OFF(buffer[0],0x16,GPIO_PORT_LDO,GPIO_PIN_LDO,"LDO");
            // TEST_IO_ON_OFF(buffer[0],0x17,GPIO_PORT_BOOST_EN,GPIO_PIN_BOOST_EN,"BOOST");
            // TEST_IO_ON_OFF(buffer[0],0x18,GPIO_PORT_UART_SEL,GPIO_PIN_UART_SEL,"L/R SEL");
            // if(buffer[0] == 20)
            // {
            //     case_sleep();
            // }
            uart_debug_send(buffer,rx_len);

        }
    }
}
