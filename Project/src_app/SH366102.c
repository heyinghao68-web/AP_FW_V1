#include "SC7A20.h"
#include "app_comm.h"

#define I2CT_FLAG_TIMEOUT ((uint32_t)0x1000)
#define I2CT_LONG_TIMEOUT ((uint32_t)(10 * I2CT_FLAG_TIMEOUT))
//#define I2C_MASTER_ADDR   0x30
//#define I2C_SLAVE_ADDR    0x10

#ifdef NON_REENTRANT
static uint32_t Mutex_Flag = 0;
#endif

#define I2C1_TEST
#define I2C1_REMAP
#define I2Cx I2C1
#define I2Cx_SCL_PIN GPIO_PIN_6
#define I2Cx_SDA_PIN GPIO_PIN_7
#define GPIOx        GPIOB

// uint8_t tx_buf[TEST_BUFFER_SIZE] = {0};
// uint8_t rx_buf[TEST_BUFFER_SIZE] = {0};

#define I2CTimeout I2CTimeout_1
#define Comm_Flag Comm_Flag_1

static __IO uint32_t I2CTimeout;
static CommCtrl_t Comm_Flag = C_READY;
// static uint8_t RCC_RESET_Flag = 0;

// Status Buffercmp(uint8_t* pBuffer1, uint8_t* pBuffer2, uint16_t BufferLength);
// void Memset(void* s, uint8_t c, uint32_t count);
// void CommTimeOut_CallBack(ErrCode_t errcode);

// void Delay(uint32_t nCount)
// {
//     uint32_t tcnt;
//     while(nCount--)
//     {
//         tcnt = 64000 / 5;
//         while (tcnt--){;}
//     }
// }

// void Delay_us(uint32_t nCount)
// {
//     uint32_t tcnt;
//     while (nCount--)
//     {
//         tcnt = 64 / 5;
//         while (tcnt--){;}
//     }
// }

void IIC_RestoreSlaveByClock(void)
{
    uint8_t i;
    GPIO_InitType i2cx_gpio;
    
    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOB, ENABLE);
    GPIO_AFIOInitDefault();
    GPIO_DeInit(GPIOx);
    
    GPIO_InitStruct(&i2cx_gpio);
    i2cx_gpio.Pin               = I2Cx_SCL_PIN;
    i2cx_gpio.GPIO_Slew_Rate    = GPIO_Slew_Rate_High;
    i2cx_gpio.GPIO_Mode         = GPIO_Mode_Out_PP;
    i2cx_gpio.GPIO_Alternate    = GPIO_NO_AF;
    i2cx_gpio.GPIO_Pull         = GPIO_No_Pull;	  
    GPIO_InitPeripheral(GPIOx, &i2cx_gpio);
    
    for (i = 0; i < 9; i++)
    {
        GPIO_SetBits(GPIOx, I2Cx_SCL_PIN);
        delay_us(5);
        GPIO_ResetBits(GPIOx, I2Cx_SCL_PIN);
        delay_us(5);
    }
}
    

void IIC_RCCReset(void)
{
    // if (RCC_RESET_Flag >= 3)
    // {
    //     SystemNVICReset();
    // }
    // else
    {
        // RCC_RESET_Flag++;
        
        RCC_EnableAPB1PeriphReset(RCC_APB1_PERIPH_I2C1, ENABLE);
        RCC_EnableAPB1PeriphReset(RCC_APB1_PERIPH_I2C1, DISABLE);
        
        RCC_EnableAPB1PeriphClk(RCC_APB1_PERIPH_I2C1, DISABLE );
        GPIOB->PMODE |= 0x000F0000;
        RCC_EnableAPB2PeriphClk( RCC_APB2_PERIPH_AFIO, DISABLE);
        RCC_EnableAPB2PeriphClk (RCC_APB2_PERIPH_GPIOB, DISABLE );
        
        RCC_EnableAPB1PeriphReset(RCC_APB1_PERIPH_I2C1, ENABLE);
        RCC_EnableAPB1PeriphReset(RCC_APB1_PERIPH_I2C1, DISABLE);
        
        IIC_RestoreSlaveByClock();
        
        // log_info("***** IIC module by RCC reset! *****\r\n");
        // i2c_master_init_1();
    }
}

void IIC_SWReset(void)
{
    GPIO_InitType i2cx_gpio;
    
    GPIO_InitStruct(&i2cx_gpio);
    i2cx_gpio.Pin               = I2Cx_SCL_PIN | I2Cx_SDA_PIN;
    i2cx_gpio.GPIO_Slew_Rate    = GPIO_Slew_Rate_High;
    i2cx_gpio.GPIO_Mode         = GPIO_Mode_Input;
    i2cx_gpio.GPIO_Alternate    = GPIO_NO_AF;
    i2cx_gpio.GPIO_Pull         = GPIO_No_Pull;	  
    GPIO_InitPeripheral(GPIOx, &i2cx_gpio);
    
    I2CTimeout = I2CT_LONG_TIMEOUT;
    for (;;)
    {
        if ((I2Cx_SCL_PIN | I2Cx_SDA_PIN) == (GPIOx->PID & (I2Cx_SCL_PIN | I2Cx_SDA_PIN)))
        {
            I2Cx->CTRL1 |= 0x8000;
            __NOP();
            __NOP();
            __NOP();
            __NOP();
            __NOP();
            I2Cx->CTRL1 &= ~0x8000;
            
            // log_info("***** IIC module self reset! *****\r\n");
            break;
        }
        else
        {
            if ((I2CTimeout--) == 0)
            {
                // IIC_RCCReset();
                break;
            }
        }
    }
}


int i2c_master_init_1(void)
{
    I2C_InitType i2c1_master;
    GPIO_InitType i2c1_gpio;
    RCC_EnableAPB1PeriphClk(RCC_APB1_PERIPH_I2C1, ENABLE);
    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_AFIO, ENABLE);
    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOB, ENABLE);

#if _TEST_9
    GPIO_InitStruct(&i2c1_gpio);
    i2c1_gpio.Pin               = I2Cx_SCL_PIN;
    i2c1_gpio.GPIO_Slew_Rate    = GPIO_Slew_Rate_High;
    i2c1_gpio.GPIO_Mode         = GPIO_Mode_Out_PP;
    i2c1_gpio.GPIO_Alternate    = GPIO_NO_AF;
    i2c1_gpio.GPIO_Pull         = GPIO_No_Pull;	  
    GPIO_InitPeripheral(SC7A_IIC_PORT, &i2c1_gpio);
    uint8_t i;
    for (i = 0; i < 9; i++)
    {
        GPIO_SetBits(SC7A_IIC_PORT, SC7A_IIC_SCL_PIN);
        delay_us(5);
        GPIO_ResetBits(SC7A_IIC_PORT, SC7A_IIC_SCL_PIN);
        delay_us(5);
    }
#endif
    /*PB6 -- SCL; PB7 -- SDA*/
    GPIO_InitStruct(&i2c1_gpio);
    i2c1_gpio.Pin               = SC7A_IIC_SCL_PIN | SC7A_IIC_SDA_PIN;
    i2c1_gpio.GPIO_Slew_Rate    = GPIO_Slew_Rate_High;
#if USE_SH366_IIC_PUSH_UP
    i2c1_gpio.GPIO_Mode         = GPIO_Mode_AF_PP;
#else
    i2c1_gpio.GPIO_Mode         = GPIO_Mode_AF_OD;
#endif

    i2c1_gpio.GPIO_Alternate    = GPIO_AF1_I2C1;
    i2c1_gpio.GPIO_Pull         = GPIO_Pull_Up;	  
    // i2c1_gpio.GPIO_Current      = GPIO_DC_2mA;
    GPIO_InitPeripheral(SC7A_IIC_PORT, &i2c1_gpio);

    I2C_DeInit(I2C1);
    i2c1_master.BusMode     = I2C_BUSMODE_I2C;
    i2c1_master.FmDutyCycle = I2C_FMDUTYCYCLE_2;
    i2c1_master.OwnAddr1    = 0xff;
    i2c1_master.AckEnable   = I2C_ACKEN;
    i2c1_master.AddrMode    = I2C_ADDR_MODE_7BIT;
    i2c1_master.ClkSpeed    = 50000; // 100K

    I2C_Init(I2C1, &i2c1_master);
    I2C_Enable(I2C1, ENABLE);
    return 0;
}

// uint8_t is_sc7a20_ok = 0;

#define USE_TIMEOUT 1
#if USE_TIMEOUT

#if USE_IIC_RESET
#define TIMEOUT_CHECK              \
    if ((I2CTimeout--) == 0)       \
    {                              \
        IIC_SWReset();             \
        delay_ms(5);              \
        return -1;                 \
    }
#else
#define TIMEOUT_CHECK        \
    if ((I2CTimeout--) == 0) \
    {                        \
        return -1;           \
    }
#endif

#else
#define TIMEOUT_CHECK
#endif

int i2c_master_send_1(uint8_t addr,int len ,uint8_t data)
{   
#ifdef NON_REENTRANT
    if (Mutex_Flag)
        return -1;
    else
        Mutex_Flag = 1;
#endif
    // is_sc7a20_ok = 1;
    I2C_ConfigAck(I2C1, ENABLE);
    I2CTimeout             = I2CT_LONG_TIMEOUT;
    while (I2C_GetFlag(I2C1, I2C_FLAG_BUSY))
    {
        TIMEOUT_CHECK
    }

    if (Comm_Flag == C_READY)
    {
        Comm_Flag = C_START_BIT;
        I2C_GenerateStart(I2C1, ENABLE);
    }
    
    I2CTimeout = I2CT_LONG_TIMEOUT;
    while (!I2C_CheckEvent(I2C1, I2C_EVT_MASTER_MODE_FLAG)) // EV5
    {
        TIMEOUT_CHECK
    }

	I2C_SendData(I2C1, 0xAA);
    I2CTimeout = I2CT_LONG_TIMEOUT;
    while (!I2C_CheckEvent(I2C1, I2C_EVT_MASTER_TXMODE_FLAG)) // EV6
    {
        TIMEOUT_CHECK
    }
	
/*******************************************************************************************/	
	//I2C_SendAddr7bit(I2C1, addr, I2C_DIRECTION_SEND);
	I2C_SendData(I2C1,addr);
    Comm_Flag = C_READY;
/********************************************************************************************/
	
    // send data
    while (len-- > 0)
    {
        I2C_SendData(I2C1, data);
        I2CTimeout = I2CT_LONG_TIMEOUT;
        while (!I2C_CheckEvent(I2C1, I2C_EVT_MASTER_DATA_SENDING)) // EV8
        {
            TIMEOUT_CHECK
        }
    }

    I2CTimeout = I2CT_LONG_TIMEOUT;
    while (!I2C_CheckEvent(I2C1, I2C_EVT_MASTER_DATA_SENDED)) // EV8-2
    {
        TIMEOUT_CHECK
    }
    
    if (Comm_Flag == C_READY)
    {
        Comm_Flag = C_STOP_BIT;
        I2C_GenerateStop(I2C1, ENABLE);
    }
    
    while (I2C_GetFlag(I2C1, I2C_FLAG_BUSY))
    {
        TIMEOUT_CHECK
    }
    Comm_Flag = C_READY;
    
#ifdef NON_REENTRANT
    if (Mutex_Flag)
        Mutex_Flag = 0;
    else
        return -2;
#endif
    // is_sc7a20_ok = 0;
    return 0;
}


int i2c_master_recv_1(uint8_t* data, int len)
{
    uint8_t* recvBufferPtr = data;
    
#ifdef NON_REENTRANT
    if (Mutex_Flag)
        return -1;
    else
        Mutex_Flag = 1;
#endif
    
    I2CTimeout             = I2CT_LONG_TIMEOUT;
    while (I2C_GetFlag(I2C1, I2C_FLAG_BUSY))
    {
        TIMEOUT_CHECK

    }
    I2C_ConfigAck(I2C1, ENABLE);

    // send start
    if (Comm_Flag == C_READY)
    {
        Comm_Flag = C_START_BIT;
        I2C_GenerateStart(I2C1, ENABLE);
    }
    
    I2CTimeout = I2CT_LONG_TIMEOUT;
    while (!I2C_CheckEvent(I2C1, I2C_EVT_MASTER_MODE_FLAG)) // EV5
    {
         TIMEOUT_CHECK
    }

    // send addr
	I2C_SendData(I2C1,0xAB);
    // I2C_SendAddr7bit(I2C1, I2C_SLAVE_ADDR, I2C_DIRECTION_RECV);
    I2CTimeout = I2CT_LONG_TIMEOUT;
    while (!I2C_CheckEvent(I2C1, I2C_EVT_MASTER_RXMODE_FLAG)) // EV6
    {
        TIMEOUT_CHECK

    }
    Comm_Flag = C_READY;

    // recv data
    if (len == 1)
    {
        I2C_ConfigAck(I2C1, DISABLE);
        (void)(I2C1->STS1); /// clear ADDR
        (void)(I2C1->STS2);
        if (Comm_Flag == C_READY)
        {
            Comm_Flag = C_STOP_BIT;
            I2C_GenerateStop(I2C1, ENABLE);
        }
        
        I2CTimeout = I2CT_LONG_TIMEOUT;
        while (!I2C_GetFlag(I2Cx, I2C_FLAG_RXDATNE))
        {
            TIMEOUT_CHECK

        }
        *recvBufferPtr++ = I2C_RecvData(I2C1);
        len--;
    }
    else if (len == 2)
    {
        I2C1->CTRL1 |= 0x0800; /// set ACKPOS
        (void)(I2C1->STS1);
        (void)(I2C1->STS2);
        I2C_ConfigAck(I2C1, DISABLE);
        
        I2CTimeout = I2CT_LONG_TIMEOUT;
        while (!I2C_GetFlag(I2C1, I2C_FLAG_BYTEF))
        {
            TIMEOUT_CHECK

        }
        
        if (Comm_Flag == C_READY)
        {
            Comm_Flag = C_STOP_BIT;
            I2C_GenerateStop(I2C1, ENABLE);
        }
        
        *recvBufferPtr++ = I2C_RecvData(I2C1);
        len--;
        *recvBufferPtr++ = I2C_RecvData(I2C1);
        len--;
    }
    else
    {
        I2C_ConfigAck(I2C1, ENABLE);
        (void)(I2C1->STS1);
        (void)(I2C1->STS2);
        
        while (len)
        {
            if (len == 3)
            {
                I2CTimeout = I2CT_LONG_TIMEOUT;
                while (!I2C_GetFlag(I2C1, I2C_FLAG_BYTEF))
                {
                    TIMEOUT_CHECK
                }
                I2C_ConfigAck(I2C1, DISABLE);
                *recvBufferPtr++ = I2C_RecvData(I2C1);
                len--;
                
                I2CTimeout = I2CT_LONG_TIMEOUT;
                while (!I2C_GetFlag(I2C1, I2C_FLAG_BYTEF))
                {
                    TIMEOUT_CHECK
                }
                
                if (Comm_Flag == C_READY)
                {
                    Comm_Flag = C_STOP_BIT;
                    I2C_GenerateStop(I2C1, ENABLE);
                }
        
                *recvBufferPtr++ = I2C_RecvData(I2C1);
                len--;
                *recvBufferPtr++ = I2C_RecvData(I2C1);
                len--;
                
                break;
            }
            
            I2CTimeout = I2CT_LONG_TIMEOUT;
            while (!I2C_CheckEvent(I2C1, I2C_EVT_MASTER_DATA_RECVD_FLAG)) // EV7
            {
                    TIMEOUT_CHECK
            }
            *recvBufferPtr++ = I2C_RecvData(I2C1);
            len--;
        }
    }
    
    I2CTimeout = I2CT_LONG_TIMEOUT;
    while (I2C_GetFlag(I2C1, I2C_FLAG_BUSY))
    {
         TIMEOUT_CHECK
    }
    Comm_Flag = C_READY;
    
#ifdef NON_REENTRANT
    if (Mutex_Flag)
        Mutex_Flag = 0;
    else
        return -2;
#endif

    return 0;
}


typedef struct
{
    int16_t current;
    uint16_t temp;
    uint16_t vol;
    uint8_t soc;
    //
    uint8_t err_count;
    uint8_t ____________;
    int16_t current_1;
    uint16_t temp_1;
    uint16_t vol_1;
    uint8_t soc_1;
    uint8_t ____________0;
    uint8_t recv_count_1;
    uint8_t recv_count_2;
    uint8_t recv_count_3;
    uint8_t recv_count_4;
    uint8_t ____________1;
    uint8_t ok_count_1;
    uint8_t ok_count_2;
    uint8_t ok_count_3;
    uint8_t ok_count_4;
    uint8_t ____________2;
    uint8_t err_count_1;
    uint8_t err_count_2;
    uint8_t err_count_3;
    uint8_t err_count_4;
    uint8_t ____________3;
    uint8_t enable;
} sh366_data;

sh366_data app_sh366_data;


uint8_t is_sh366_valid()//SUPPORT_SH366
{
    return app_sh366_data.enable;
}

uint8_t get_sh366_soc()
{
    if(app_sh366_data.soc > 100)
    {
        app_sh366_data.soc = 50;
    } 
    return app_sh366_data.soc;
}

uint16_t get_sh366_temp()
{
    if(app_sh366_data.temp > 2000)
    {
        app_sh366_data.temp = 200;
    } 
    return app_sh366_data.temp;
}

int16_t get_sh366_current()
{
    return app_sh366_data.current;
}

uint16_t get_sh366_vol()
{
    return app_sh366_data.vol;
}

#define _WAIT() delay_ms(30)
void sh366_run(void)//SUPPORT_SH366
{
    uint8_t data[2];
    uint8_t ret = 0;
    uint8_t ret_err = 0;
    app_sh366_data.err_count ++;
#if _TEST_7
#else
    if(app_sh366_data.err_count > 4*3)
    {
        // app_sh366_data.err_count = 100;
        app_sh366_data.err_count = 0;
        app_sh366_data.enable = 0;
        // IIC_SWReset();
        // IIC_RCCReset();
        // adc_deinit();
        I2C_Enable(I2C1, DISABLE);
        I2C_DeInit(I2C1);
        SC7A20_dis();
        // NVIC_SystemReset();
        return; //退出不执行
    }
#endif
    // IIC_SWReset();
    // IIC_RCCReset();
    
    Comm_Flag = C_READY;
#if IIC_INIT_ONCE
    static uint8_t once = 1;
    if(once == 1)
    {
        once = 0;
        i2c_master_init_1();
        delay_ms(5);
    }
#else
    i2c_master_init_1();
    delay_ms(5);
#endif

    //---------
    i2c_master_send_1(0x1C, 0, 0x00);
    // delay_ms(5);

        // IIC_SWReset();
	// i2c_master_init_1();
    ret = i2c_master_recv_1(data, 2);
    if(ret == 0)
    {
        uint16_t _dat = data[0] + (data[1] << 8);
        app_sh366_data.soc_1 = _dat;
        app_sh366_data.recv_count_1++;
        if(_dat <= 100 && _dat >=0)
        {
            app_sh366_data.soc = _dat;
            app_sh366_data.ok_count_1 ++;
        }
        _WAIT();	
    }
    else
    {
        app_sh366_data.err_count_1++;
        ret_err++;
    }
    //---------
    i2c_master_send_1(0x1E, 0, 0x00);
	// i2c_master_init_1();
    ret = i2c_master_recv_1(data, 2);
    if (ret == 0)
    {
        uint16_t _dat = data[0] + (data[1] << 8);
        app_sh366_data.temp_1 = _dat;
        app_sh366_data.recv_count_2++;
        if(_dat < (2731+2000) && _dat >2731)
        {
            app_sh366_data.temp = _dat;
            // if(app_sh366_data.temp > 2731)
            // {
            app_sh366_data.temp -= 2731;
            app_sh366_data.ok_count_2 ++;
            // }
        }
        _WAIT();
    }
    else
    {
        app_sh366_data.err_count_2++;
        ret_err++;
    }
    //---------
    i2c_master_send_1(0x10, 0, 0x00);
	// i2c_master_init_1();
    ret = i2c_master_recv_1(data, 2);
    if (ret == 0)
    {
        int16_t _dat = data[0] + (data[1] << 8);
        app_sh366_data.current_1 = _dat;
        app_sh366_data.recv_count_3++;
        if(_dat < 0  && _dat > -300)
        {
            _dat = 0;
        }
        if(_dat > -300)
        {
            app_sh366_data.current = _dat;
            app_sh366_data.ok_count_3 ++;
        }
        _WAIT();
    }
    else
    {
        app_sh366_data.err_count_3++;
        ret_err++;
    }
    //---------
    i2c_master_send_1(0x04, 0, 0x00);
	// i2c_master_init_1();
    ret = i2c_master_recv_1(data,2); 
    if(ret == 0)
    {
        uint16_t _dat = data[0] + (data[1] << 8);
        app_sh366_data.vol_1 = _dat;
        app_sh366_data.recv_count_4++;
        if(_dat <= 6000)
        {
            app_sh366_data.ok_count_4 ++;
            app_sh366_data.vol = _dat;
        }
    }
    else
    {
        app_sh366_data.err_count_4++;
        ret_err++;
    }

    //------------
    if(ret_err < 4)
    {
        app_sh366_data.enable = 1;
        app_sh366_data.err_count = 0;
    }
Err:
#if CLOSE_IIC_EACH_TIME
    // I2C_Enable(I2C1, DISABLE);
    // I2C_DeInit(I2C1);
    // SC7A20_dis();
#endif

}

#if TEST_SH366
void test_update_sh366()
{
	// i2c_master_init_1();
    while(1)
    {
        sh366_run();
        delay_ms(1000);
    }
}
#endif
