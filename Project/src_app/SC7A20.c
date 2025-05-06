#include "SC7A20.h"
#include "app_comm.h"

#define TEST_BUFFER_SIZE  100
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
volatile Status test_status      = FAILED;
static __IO uint32_t I2CTimeout;
static CommCtrl_t Comm_Flag = C_READY;
static uint8_t RCC_RESET_Flag = 0;

Status Buffercmp(uint8_t* pBuffer1, uint8_t* pBuffer2, uint16_t BufferLength);
void Memset(void* s, uint8_t c, uint32_t count);
void CommTimeOut_CallBack(ErrCode_t errcode);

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



int i2c_master_init(void)
{
    I2C_InitType i2c1_master;
    GPIO_InitType i2c1_gpio;
    RCC_EnableAPB1PeriphClk(RCC_APB1_PERIPH_I2C1, ENABLE);
    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_AFIO, ENABLE);
    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOB, ENABLE);

    /*PB6 -- SCL; PB7 -- SDA*/
    GPIO_InitStruct(&i2c1_gpio);
    i2c1_gpio.Pin               = SC7A_IIC_SCL_PIN | SC7A_IIC_SDA_PIN;
    i2c1_gpio.GPIO_Slew_Rate    = GPIO_Slew_Rate_High;
#if USE_SC7A20_IIC_PUSH_UP
    i2c1_gpio.GPIO_Mode         = GPIO_Mode_AF_PP;
#else
    i2c1_gpio.GPIO_Mode         = GPIO_Mode_AF_OD;
#endif
    i2c1_gpio.GPIO_Alternate    = GPIO_AF1_I2C1;
    i2c1_gpio.GPIO_Pull         = GPIO_Pull_Up;	  
    // i2c1_gpio.GPIO_Current      = GPIO_DC_12mA;
    GPIO_InitPeripheral(SC7A_IIC_PORT, &i2c1_gpio);

    I2C_DeInit(I2C1);
    i2c1_master.BusMode     = I2C_BUSMODE_I2C;
    i2c1_master.FmDutyCycle = I2C_FMDUTYCYCLE_2;
    i2c1_master.OwnAddr1    = 0xff;
    i2c1_master.AckEnable   = I2C_ACKEN;
    i2c1_master.AddrMode    = I2C_ADDR_MODE_7BIT;
    i2c1_master.ClkSpeed    = 10000; // 100K

    I2C_Init(I2C1, &i2c1_master);
    I2C_Enable(I2C1, ENABLE);
    return 0;
}

uint8_t is_sc7a20_ok = 0;

#define USE_TIMEOUT 1
#if USE_TIMEOUT
#define  TIMEOUT_CHECK\
        if ((I2CTimeout--) == 0)\
        {\
            set_wire_less_charge_mode(0);\
            DEBUG_LOG("[sca20 err]\n");\
            return -1;\
        }
#else
#define TIMEOUT_CHECK
#endif

int i2c_master_send(uint8_t addr,int len ,uint8_t data)
{   
#ifdef NON_REENTRANT
    if (Mutex_Flag)
        return -1;
    else
        Mutex_Flag = 1;
#endif
    is_sc7a20_ok = 1;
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

	I2C_SendData(I2C1, 0x19<<1);//0x32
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
    is_sc7a20_ok = 0;
    return 0;
}

uint8_t addres;
int i2c_master_recv(uint8_t addr, int len, uint8_t* data)
{
     uint8_t* recvBufferPtr = data;
#ifdef NON_REENTRANT
    if (Mutex_Flag)
        return -1;
    else
        Mutex_Flag = 1;
#endif
	I2C_ConfigAck(I2C1, ENABLE);
    I2CTimeout             = I2CT_LONG_TIMEOUT;
    while (I2C_GetFlag(I2C1, I2C_FLAG_BUSY))
    {
        TIMEOUT_CHECK

    }	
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

	I2C_SendData(I2C1,0x32);
	Comm_Flag = C_READY;
    I2CTimeout = I2CT_LONG_TIMEOUT;
    while (!I2C_CheckEvent(I2C1, I2C_EVT_MASTER_RXMODE_FLAG)) // EV6
    {
        TIMEOUT_CHECK

    }
	I2C_SendData(I2C1,addr);

	Comm_Flag = C_READY;
	I2C_GenerateStart(I2C1, ENABLE);
	I2CTimeout = I2CT_LONG_TIMEOUT;
    while (!I2C_CheckEvent(I2C1, I2C_EVT_MASTER_MODE_FLAG)) // EV5
    {
        TIMEOUT_CHECK

    }
	I2C_SendData(I2C1,0x33);

	I2CTimeout = I2CT_LONG_TIMEOUT;
    while (!I2C_CheckEvent(I2C1, I2C_EVT_MASTER_RXMODE_FLAG)) // EV6
    {
        TIMEOUT_CHECK

    }
	I2C_ConfigAck(I2C1, DISABLE);
    if(len == 1)
	  { 		

		I2CTimeout = I2CT_LONG_TIMEOUT;
		(void)(I2C1->STS1); /// clear ADDR
        (void)(I2C1->STS2);
		I2CTimeout = I2CT_LONG_TIMEOUT;
        while (!I2C_GetFlag(I2Cx, I2C_FLAG_RXDATNE))
        {
        TIMEOUT_CHECK

        }

        *recvBufferPtr++ = I2C_RecvData(I2C1);
		len--;
	  }

   if (Comm_Flag == C_READY)
  {
     Comm_Flag = C_STOP_BIT;                          
     I2C_GenerateStop(I2C1, ENABLE);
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

#define HI_POWER_MODE 1

void SC7A20_dis();

void SC7A20_run_Init(void)
{
#if HI_POWER_MODE
#if SINGLE_CLICK_SC7A20
    i2c_master_send(0x1F, 1, 0x00); //数据更新速率控制位 ODR/0;工作模式:低功耗/正常模式使能
    i2c_master_send(0x20, 1, 0x7F); //全工作模式(400Hz)；低功耗模式 ;XYZ轴使能
    i2c_master_send(0x21, 1, 0x78); //经过内部ADC后的原始数据；高通滤波器截止频率0.5hz；；内部高通滤波以后的数据输出到数据寄存器
    i2c_master_send(0x22, 1, 0x80); //CLICK中断在INT1上
    i2c_master_send(0x23, 1, 0x00); //输出数据寄存器连续更新，量程+/-2G
    i2c_master_send(0x24, 1, 0x00); //不锁存中断信号
    i2c_master_send(0x25, 1, 0x00); //
    i2c_master_send(0x38, 1, 0x17); //：输出中断必须满足设置的敲击阈值个数才能输出中断，否则无中断输出
    i2c_master_send(0x3A, 1, 0x7F); //ODR计数阈值为8、16、32；敲击前数据稳定阈值：24LSB；敲击时识别有效时的数据阈值1：30LSB；
    i2c_master_send(0x3B, 1, 0xd2); //敲击前必须保证数据平稳的最小时间：16；敲击时识别有效时的数据阈值2设置：16LSB；敲击过程中数据大于SCTH1阈值的时间上限设置：8
    i2c_master_send(0x3C, 1, 0x06); //满足敲击事件前数据平静条件后，允许数据大于数据噪声阈值的最大时长:5;敲击事件后所允许的最大恢复平静时长设置：160
    i2c_master_send(0x3D, 1, 0x01); 
#else
    i2c_master_send(0x1f,1,0x00);   //模式控制寄存器，低功耗设置
	i2c_master_send(0x20,1,0x7f);   //控制寄存器，200HZ工作模式，三轴使能
	i2c_master_send(0x21,1,0x78);	//高通滤波器截止频率1hz,内部高通滤波器以后的数据输入到数据寄存器
	i2c_master_send(0x22,1,0x80);	//CLICK中断在INT1上
	i2c_master_send(0x23,1,0x00);	//输出数据寄存器连续更新，量程+/-4G
	i2c_master_send(0x24,1,0x00);	//不锁存中断信号
	i2c_master_send(0x25,1,0x00);	
	i2c_master_send(0x2e,1,0x9f);	//Stream 模式（缓存满后，最早数据丢弃，添加新数据），AOI1中断作为FIFO触发模式中断事件输入；
	i2c_master_send(0x38,1,0x17);	//敲击事件满足设置的阈值时输出中断，不锁存中断信号；使能XYZ轴参与敲击检测
	i2c_master_send(0x3a,1,0x2c);	//ODR计数值阈值为4,8,16；敲击前数据稳定阈值设置：4LSB；敲击时有效的数据阈值1：10LSB-----------该数据相比较的等效条件：±4g 量程、12bits 数据、相当于 1lsb=32mg
	i2c_master_send(0x3b,1,0x8a);	//ODR 计数阈值设置为 8（ODR=200Hz）；敲击时识别有效时的数据阈值 8LSB; 敲击过程中数据大于 SCTH1 阈值的时间上限设置：8 ----  1LSB=1/ODR，此阈值保证敲击过程数据脉冲的宽度上限；
	i2c_master_send(0x3c,1,0x04);	//满足敲击事件前数据平静条件后，允许数据大于数据噪声阈值的最大时长：10LSB
	i2c_master_send(0x3d,1,0x32);	//单击检测的最大允许时长： （3*64+20）/ODR = 1.06S   最大敲击次数为2
#endif
#else
    i2c_master_send(0x1f,1,0x00);   //模式控制寄存器，低功耗设置
	i2c_master_send(0x20,1,0x7f);   //控制寄存器，200HZ工作模式，三轴使能
	i2c_master_send(0x21,1,0x78);	//高通滤波器截止频率1hz,内部高通滤波器以后的数据输入到数据寄存器
	i2c_master_send(0x22,1,0x80);	//CLICK中断在INT1上
	i2c_master_send(0x23,1,0x10);	//输出数据寄存器连续更新，量程+/-4G
	i2c_master_send(0x24,1,0x00);	//不锁存中断信号
	i2c_master_send(0x25,1,0x00);	
	i2c_master_send(0x2e,1,0x9f);	//Stream 模式（缓存满后，最早数据丢弃，添加新数据），AOI1中断作为FIFO触发模式中断事件输入；
	i2c_master_send(0x38,1,0x17);	//敲击事件满足设置的阈值时输出中断，不锁存中断信号；使能XYZ轴参与敲击检测
	i2c_master_send(0x3a,1,0x2c);	//ODR计数值阈值为4,8,16；敲击前数据稳定阈值设置：4LSB；敲击时有效的数据阈值1：10LSB-----------该数据相比较的等效条件：±4g 量程、12bits 数据、相当于 1lsb=32mg
	i2c_master_send(0x3b,1,0x8a);	//ODR 计数阈值设置为 8（ODR=200Hz）；敲击时识别有效时的数据阈值 8LSB; 敲击过程中数据大于 SCTH1 阈值的时间上限设置：8 ----  1LSB=1/ODR，此阈值保证敲击过程数据脉冲的宽度上限；
	i2c_master_send(0x3c,1,0x04);	//满足敲击事件前数据平静条件后，允许数据大于数据噪声阈值的最大时长：10LSB
	i2c_master_send(0x3d,1,0x32);	//单击检测的最大允许时长： （3*64+20）/ODR = 1.06S   最大敲击次数为2
#endif

#if CLOSE_IIC_EACH_TIME
    I2C_Enable(I2C1, DISABLE);
    I2C_DeInit(I2C1);
    SC7A20_dis();
#endif
}
#if SC7A20_EN_CLOSE_DOULBLE_CLICK
void SCA20_stop()
{
    DEBUG_LOG("[sca20 stop]\n");
	i2c_master_init();
	i2c_master_send(0x20,1,0);   //控制寄存器，200HZ工作模式，三轴使能
#if CLOSE_IIC_EACH_TIME
    I2C_Enable(I2C1, DISABLE);
    I2C_DeInit(I2C1);
    SC7A20_dis();
#endif
}
#endif

void SC7A20_Init(void)
{
    DEBUG_LOG("[sca20 init]\n");
	i2c_master_init();
	SC7A20_run_Init();
}

#if TEST_SC7A20
void test_update_sc7a20()
{
	i2c_master_init();
	SC7A20_run_Init();
}
#endif

void SC7A20_input_en(void)
{
	// NVIC_InitType  NVIC_InitStructure;
	// EXTI_InitType  EXTI_InitStructure;
	GPIO_InitType GPIO_InitStructure;

    // RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOB | RCC_APB2_PERIPH_AFIO, ENABLE);
	// RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOD, ENABLE);
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = DOUBLE_CLICK_PIN;
    GPIO_InitStructure.GPIO_Pull  = GPIO_Pull_Down;
    GPIO_InitStructure.GPIO_Mode  =  GPIO_Mode_Input;
    GPIO_InitPeripheral(DOUBLE_CLICK_PORT, &GPIO_InitStructure);

#if SC7A20_READ_IN_INTR
    DoubleClickExtiInit(DOUBLE_CLICK_PORT, DOUBLE_CLICK_PIN);
    DEBUG_LOG("[sca20 click-intr]\n");
#endif
	
	// GPIO_InitStruct(&GPIO_InitStructure);
    // GPIO_InitStructure.Pin        = GPIO_PIN_13;
    // GPIO_InitStructure.GPIO_Pull  = GPIO_Pull_Up;
    // GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    // GPIO_InitPeripheral(GPIOB, &GPIO_InitStructure);

}


void SC7A20_dis()
{
    DEBUG_LOG("[sca20 dis]\n");
    I2C_Enable(I2C1, DISABLE);
    I2C_DeInit(I2C1);

    GPIO_InitType GPIO_InitStructure;
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = SC7A_IIC_SCL_PIN|SC7A_IIC_SDA_PIN;//AD_BATTERY_DIV_EN
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Analog;
    GPIO_InitPeripheral(SC7A_IIC_PORT, &GPIO_InitStructure);
}

#if IIC_LOW_WHEN_SLEEP
void SC7A20_low()
{
    I2C_Enable(I2C1, DISABLE);
    I2C_DeInit(I2C1);

    GPIO_InitType GPIO_InitStructure;
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin        = SC7A_IIC_SCL_PIN|SC7A_IIC_SDA_PIN;//AD_BATTERY_DIV_EN
    // GPIO_InitStructure.GPIO_Current = GPIO_DC_2mA;
    GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitPeripheral(SC7A_IIC_PORT, &GPIO_InitStructure);

    gpio_off(SC7A_IIC_PORT,SC7A_IIC_SCL_PIN);
    gpio_off(SC7A_IIC_PORT,SC7A_IIC_SDA_PIN);

  	// // GPIO_InitType GPIO_InitStructure;
    // GPIO_InitStruct(&GPIO_InitStructure);
    // GPIO_InitStructure.Pin        = GPIO_PIN_6|GPIO_PIN_7;
    // GPIO_InitStructure.GPIO_Mode  =  GPIO_Mode_Analog;
    // GPIO_InitPeripheral(GPIOB, &GPIO_InitStructure);  
}
#endif

uint8_t get_SC7A20_input(void)
{
	return GPIO_ReadInputDataBit(DOUBLE_CLICK_PORT, DOUBLE_CLICK_PIN);
}

uint8_t senser_old = 0;
#if SC7A20_READ_IN_INTR

void get_SC7A20(void)
{
            DEBUG_LOG("[sca20 double_click %d-%d]\n",get_wire_less_charge_mode(),event.con_in_timer);
    if (get_wire_less_charge_mode())
    {
        if(event.con_in_timer > 2*4*4)
        {
            event.double_click = 1;
            DEBUG_LOG("[sca20 double_click]\n");
            // DEBUG_LOG("[double_click\n]");
        }
    }
    if (is_factory_state())
    {
        set_factory_bud_info_double_click();
    }
}

void update_SC7A20(void)
{
    if (get_wire_less_charge_mode())
    {
        if (event.double_click)
        {
            led_state_handle(event);
            event.double_click = 0;
        }
    }
}

#else

void update_SC7A20(void)
{
    if (get_wire_less_charge_mode())
    {
        uint8_t senser = get_SC7A20_input();
        if ((senser_old != senser) && senser)
        {
            event.double_click = 1;
            led_state_handle(event);
            event.double_click = 0;
        }
        senser_old = senser;
    }
}
#endif