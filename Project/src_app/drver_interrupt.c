
#include "drver_interrupt.h"
#include "n32l40x_rtc.h"
#include "User_RTC_Config.h"
#include "n32l40x_dbg.h"
#include "User_Sysclock_Config.h"
#include "log.h"
#include "User_LED_Config.h"
#include "User_RTCBKP_Config.h"

#include "app_config.h"

typedef enum{
    BUTTON_EXIT,
    CHG_PG_L_EXIT,
    LID_DETECT_EXIT,
    CON_DET_MCU_EXIT,
    GP0_EXIT,
#if USE_GF_P1
    GP1_EXIT,
#endif
#if USE_ACC_INPUT
    Acc1Int,
    Acc2Int,
#endif
#if SC7A20_READ_IN_INTR
    DOUBLE_CLICK_EXIT,
#endif
}interrupt_setting_type_t;

typedef struct 
{
    GPIO_Module *GPIOx;
    uint16_t Pin;
    GPIO_PuPdType GPIO_Pull;
    //
    uint8_t PortSource;
    uint8_t PinSource;
    //
    uint32_t EXTI_Line;
    EXTI_TriggerType EXTI_Trigger;
    uint8_t NVIC_IRQChannel;
}interrupt_setting_t;



//有三个参数可以简化 TODO
const interrupt_setting_t interrupt_setting_map[] = {
    // *GPIOx      Pin                      GPIO_Pull,      PortSource              PinSource               EXTI_Line               EXTI_Trigger                NVIC_IRQChannel
    {BUTTON_PORT,   BUTTON_PIN,             GPIO_Pull_Up,   KEY_INPUT_PORT_SOURCE,  KEY_INPUT_PIN_SOURCE,   KEY_INPUT_EXTI_LINE,    EXTI_Trigger_Rising_Falling, KEY_INPUT_IRQn}, // key
    {CHG_PG_L_PORT, CHG_PG_L_PIN,           GPIO_No_Pull,   CHG_PG_PROT_SOURCE,     CHG_PG_PIN_SOURCE,      CHG_PG_EXTI_LINE,       EXTI_Trigger_Rising_Falling, CHG_PG_IRQn},

// {CHG_PG_L_PORT, CHG_PG_L_PIN,            GPIO_No_Pull,   CHG_PG_PROT_SOURCE,     CHG_PG_PIN_SOURCE,      CHG_PG_EXTI_LINE,       EXTI_Trigger_Rising_Falling, CHG_PG_IRQn},
    {LID_DETECT_PORT, LID_DETECT_PIN,       GPIO_No_Pull,   LID_DETECT_PORT_SOURCE, LID_DETECT_PIN_SOURCE,  LID_DETECT_EXTI_LINE,   EXTI_Trigger_Rising_Falling, LID_DETECT_IRQn},

// {CON_DET_MCU_PORT, CON_DET_MCU_PIN,      GPIO_No_Pull,   CON_DET_MCU_PORT_SOURCE,CON_DET_MCU_PIN_SOURCE, CON_DET_MCU_EXTI_LINE,  EXTI_Trigger_Rising_Falling, CON_DET_MCU_IRQn},
    {CON_DET_MCU_PORT, CON_DET_MCU_PIN,     GPIO_Pull_Up,   CON_DET_MCU_PORT_SOURCE,CON_DET_MCU_PIN_SOURCE, CON_DET_MCU_EXTI_LINE,  EXTI_Trigger_Falling, CON_DET_MCU_IRQn},
 #if USE_GF_P1
    {GP0_PORT,          GP0_PIN,            GPIO_No_Pull,   GP0_PORT_SOURCE,        GP0_PIN_SOURCE,         GP0_EXTI_LINE,          EXTI_Trigger_Rising, GP0_IRQn},

#if USE_GP0
#else
    {GP1_PORT,          GP1_PIN,            GPIO_No_Pull,   GP1_PORT_SOURCE,        GP1_PIN_SOURCE,         GP1_EXTI_LINE,          EXTI_Trigger_Rising, GP1_IRQn},
#endif

#endif

#if USE_ACC_INPUT
    {ACC1_ID0_PORT,     ACC1_ID0_PIN,       GPIO_No_Pull,   GPIOC_PORT_SOURCE,      GPIO_PIN_SOURCE15,      ACC1_EXTI_LINE,         EXTI_Trigger_Rising_Falling, EXTI15_10_IRQn},
    {ACC2_ID1_PORT,     ACC2_ID1_PIN,       GPIO_No_Pull,   GPIOC_PORT_SOURCE,      GPIO_PIN_SOURCE13,      ACC2_EXTI_LINE,         EXTI_Trigger_Rising, EXTI15_10_IRQn},
#endif

#if SC7A20_READ_IN_INTR
    {DOUBLE_CLICK_PORT, DOUBLE_CLICK_PIN,   GPIO_No_Pull,   GPIOD_PORT_SOURCE,      GPIO_PIN_SOURCE0,        EXTI_LINE0,            EXTI_Trigger_Rising, EXTI0_IRQn}
#endif
    // {GP0_PORT,          GP0_PIN,            GPIO_No_Pull,   GP0_PORT_SOURCE,        GP0_PIN_SOURCE,         GP0_EXTI_LINE,          EXTI_Trigger_Rising, GP0_IRQn},
    // {CHG_CHARGING_L_PORT,  CHG_CHARGING_L_PIN,            GPIO_Pull_Up,   GP0_PORT_SOURCE,        GP0_PIN_SOURCE,         GP0_EXTI_LINE,          EXTI_Trigger_Falling, GP0_IRQn},
};



// #define KEY_INPUT_EXTI_LINE     interrupt_setting_map[BUTTON_EXIT].EXTI_Line
// #define LID_DETECT_EXTI_LINE    interrupt_setting_map[LID_DETECT_EXIT].EXTI_Line
// #define CHG_PG_EXTI_LINE        interrupt_setting_map[CHG_PG_L_EXIT].EXTI_Line


// void _debug_intr_init(uint8_t _intr)
// {
//     const char *_s[] = {
//     "BUTTON_EXIT",
//     "CHG_PG_L_EXIT",
//     "LID_DETECT_EXIT",
//     "CON_DET_MCU_EXIT",
//     "GP0_EXTI_LINE",
//     };

//     DEBUG_LOG("[intr-init:%s]\n",_s[_intr]);
// }

void InputExtiInit(interrupt_setting_type_t type)
{
    const interrupt_setting_t *p_setting = &interrupt_setting_map[type];
    GPIO_Module *GPIOx = p_setting->GPIOx;
    uint16_t Pin = p_setting->Pin;

    // _debug_intr_init(type);

    GPIO_InitType GPIO_InitStructure;
    EXTI_InitType EXTI_InitStructure;
    NVIC_InitType NVIC_InitStructure;

    /* Check the parameters */
    assert_param(IS_GPIO_ALL_PERIPH(GPIOx));

    /* Enable the GPIO Clock */
    if (GPIOx == GPIOA)
    {
        RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOA | RCC_APB2_PERIPH_AFIO, ENABLE);
    }
    else if (GPIOx == GPIOB)
    {
        RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOB | RCC_APB2_PERIPH_AFIO, ENABLE);
    }
    else if (GPIOx == GPIOC)
    {
        RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOC | RCC_APB2_PERIPH_AFIO, ENABLE);
    }
    else
    {
        if (GPIOx == GPIOD)
        {
            RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOD | RCC_APB2_PERIPH_AFIO, ENABLE);
        }
    }

    /*Configure the GPIO pin as input floating*/
    if (Pin <= GPIO_PIN_ALL)
    {
        GPIO_InitStruct(&GPIO_InitStructure);
        GPIO_InitStructure.Pin        = Pin;
        GPIO_InitStructure.GPIO_Pull  = p_setting->GPIO_Pull;//GPIO_No_Pull;//GPIO_Pull_Up;
        GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
        GPIO_InitPeripheral(GPIOx, &GPIO_InitStructure);
    }
    /*Configure key EXTI Line to key input Pin*/
    GPIO_ConfigEXTILine(p_setting->PortSource, p_setting->PinSource);

    /*Configure key EXTI line*/
    EXTI_InitStructure.EXTI_Line    = p_setting->EXTI_Line;
    EXTI_InitStructure.EXTI_Mode    = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = p_setting->EXTI_Trigger; // EXTI_Trigger_Rising;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_InitPeripheral(&EXTI_InitStructure);

    /*Set key input interrupt priority*/
    NVIC_InitStructure.NVIC_IRQChannel                   = p_setting->NVIC_IRQChannel;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x05;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 0x0F;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}

#if USE_ACC_INPUT
void EXTI_Disable_IMASK(uint32_t EXTI_Line)
{
	EXTI->IMASK &= ~EXTI_Line;
}

void EXTI_Enable_IMASK(uint32_t EXTI_Line)
{
	EXTI->IMASK |= EXTI_Line;
}
#endif

void KeyInputExtiInit(GPIO_Module* GPIOx, uint16_t Pin)
{
    InputExtiInit(BUTTON_EXIT);
}

void ChargePlugExtiInit(GPIO_Module* GPIOx, uint16_t Pin)
{
    InputExtiInit(CHG_PG_L_EXIT);
}

void Lid_detect_ExtiInit(GPIO_Module* GPIOx, uint16_t Pin)
{
    InputExtiInit(LID_DETECT_EXIT);
}

void ConDetMcuExtiInit(GPIO_Module* GPIOx, uint16_t Pin)
{
    InputExtiInit(CON_DET_MCU_EXIT);
}

#if USE_GF_P1
void Gp0ExtiInit(GPIO_Module* GPIOx, uint16_t Pin)
{
    InputExtiInit(GP0_EXIT);
}

void Gp1ExtiInit(GPIO_Module* GPIOx, uint16_t Pin)
{
    InputExtiInit(GP1_EXIT);
}
#endif

#if SC7A20_READ_IN_INTR
void DoubleClickExtiInit(GPIO_Module* GPIOx, uint16_t Pin)
{
    InputExtiInit(DOUBLE_CLICK_EXIT);
}
#endif


// void Gp0ExtiInit(GPIO_Module* GPIOx, uint16_t Pin)
// {
//     InputExtiInit(GP0_EXIT);
// }

// void KeyInputExtiInit(GPIO_Module* GPIOx, uint16_t Pin)
// {
//     GPIO_InitType GPIO_InitStructure;
//     EXTI_InitType EXTI_InitStructure;
//     NVIC_InitType NVIC_InitStructure;

//     /* Check the parameters */
//     assert_param(IS_GPIO_ALL_PERIPH(GPIOx));

//     /* Enable the GPIO Clock */
//     if (GPIOx == GPIOA)
//     {
//         RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOA | RCC_APB2_PERIPH_AFIO, ENABLE);
//     }
//     else if (GPIOx == GPIOB)
//     {
//         RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOB | RCC_APB2_PERIPH_AFIO, ENABLE);
//     }
//     else if (GPIOx == GPIOC)
//     {
//         RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOC | RCC_APB2_PERIPH_AFIO, ENABLE);
//     }
//     else
//     {
//         if (GPIOx == GPIOD)
//         {
//             RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOD | RCC_APB2_PERIPH_AFIO, ENABLE);
//         }
//     }

//     /*Configure the GPIO pin as input floating*/
//     if (Pin <= GPIO_PIN_ALL)
//     {
//         GPIO_InitStruct(&GPIO_InitStructure);
//         GPIO_InitStructure.Pin        = Pin;
//         GPIO_InitStructure.GPIO_Pull  = GPIO_Pull_Up;
//         GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
//         GPIO_InitPeripheral(GPIOx, &GPIO_InitStructure);
//     }
//     /*Configure key EXTI Line to key input Pin*/
//     GPIO_ConfigEXTILine(KEY_INPUT_PORT_SOURCE, KEY_INPUT_PIN_SOURCE);

//     /*Configure key EXTI line*/
//     EXTI_InitStructure.EXTI_Line    = KEY_INPUT_EXTI_LINE;
//     EXTI_InitStructure.EXTI_Mode    = EXTI_Mode_Interrupt;
//     EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising_Falling; // EXTI_Trigger_Rising; //注意 EXTI_Trigger_Rising_Falling
//     EXTI_InitStructure.EXTI_LineCmd = ENABLE;
//     EXTI_InitPeripheral(&EXTI_InitStructure);

//     /*Set key input interrupt priority*/
//     NVIC_InitStructure.NVIC_IRQChannel                   = KEY_INPUT_IRQn;
//     NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x05;
//     NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 0x0F;
//     NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
//     NVIC_Init(&NVIC_InitStructure);
// }


// void ChargePlugExtiInit(GPIO_Module* GPIOx, uint16_t Pin)
// {
//     GPIO_InitType GPIO_InitStructure;
//     EXTI_InitType EXTI_InitStructure;
//     NVIC_InitType NVIC_InitStructure;

//     /* Check the parameters */
//     assert_param(IS_GPIO_ALL_PERIPH(GPIOx));

//     /* Enable the GPIO Clock */
//     if (GPIOx == GPIOA)
//     {
//         RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOA | RCC_APB2_PERIPH_AFIO, ENABLE);
//     }
//     else if (GPIOx == GPIOB)
//     {
//         RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOB | RCC_APB2_PERIPH_AFIO, ENABLE);
//     }
//     else if (GPIOx == GPIOC)
//     {
//         RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOC | RCC_APB2_PERIPH_AFIO, ENABLE);
//     }
//     else
//     {
//         if (GPIOx == GPIOD)
//         {
//             RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOD | RCC_APB2_PERIPH_AFIO, ENABLE);
//         }
//     }

//     /*Configure the GPIO pin as input floating*/
//     if (Pin <= GPIO_PIN_ALL)
//     {
//         GPIO_InitStruct(&GPIO_InitStructure);
//         GPIO_InitStructure.Pin        = Pin;
//         GPIO_InitStructure.GPIO_Pull  = GPIO_No_Pull;//GPIO_Pull_Up;
//         GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
//         GPIO_InitPeripheral(GPIOx, &GPIO_InitStructure);
//     }
//     /*Configure key EXTI Line to key input Pin*/
//     GPIO_ConfigEXTILine(CHG_PG_PROT_SOURCE, CHG_PG_PIN_SOURCE);

//     /*Configure key EXTI line*/
//     EXTI_InitStructure.EXTI_Line    = CHG_PG_EXTI_LINE;
//     EXTI_InitStructure.EXTI_Mode    = EXTI_Mode_Interrupt;
//     EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising_Falling; // EXTI_Trigger_Rising;
//     EXTI_InitStructure.EXTI_LineCmd = ENABLE;
//     EXTI_InitPeripheral(&EXTI_InitStructure);

//     /*Set key input interrupt priority*/
//     NVIC_InitStructure.NVIC_IRQChannel                   = CHG_PG_IRQn;
//     NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x05;
//     NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 0x0F;
//     NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
//     NVIC_Init(&NVIC_InitStructure);

// }

// void ConDetMcuExtiInit(GPIO_Module* GPIOx, uint16_t Pin)
// {
//     GPIO_InitType GPIO_InitStructure;
//     EXTI_InitType EXTI_InitStructure;
//     NVIC_InitType NVIC_InitStructure;

//     /* Check the parameters */
//     assert_param(IS_GPIO_ALL_PERIPH(GPIOx));

//     /* Enable the GPIO Clock */
//     if (GPIOx == GPIOA)
//     {
//         RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOA | RCC_APB2_PERIPH_AFIO, ENABLE);
//     }
//     else if (GPIOx == GPIOB)
//     {
//         RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOB | RCC_APB2_PERIPH_AFIO, ENABLE);
//     }
//     else if (GPIOx == GPIOC)
//     {
//         RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOC | RCC_APB2_PERIPH_AFIO, ENABLE);
//     }
//     else
//     {
//         if (GPIOx == GPIOD)
//         {
//             RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOD | RCC_APB2_PERIPH_AFIO, ENABLE);
//         }
//     }

//     /*Configure the GPIO pin as input floating*/
//     if (Pin <= GPIO_PIN_ALL)
//     {
//         GPIO_InitStruct(&GPIO_InitStructure);
//         GPIO_InitStructure.Pin        = Pin;
//         GPIO_InitStructure.GPIO_Pull  = GPIO_No_Pull;//GPIO_Pull_Up;
//         GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
//         GPIO_InitPeripheral(GPIOx, &GPIO_InitStructure);
//     }
//     /*Configure key EXTI Line to key input Pin*/
//     GPIO_ConfigEXTILine(CON_DET_MCU_PORT_SOURCE, CON_DET_MCU_PIN_SOURCE);

//     /*Configure key EXTI line*/
//     EXTI_InitStructure.EXTI_Line    = CON_DET_MCU_EXTI_LINE;
//     EXTI_InitStructure.EXTI_Mode    = EXTI_Mode_Interrupt;
//     EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising_Falling; // EXTI_Trigger_Rising;
//     EXTI_InitStructure.EXTI_LineCmd = ENABLE;
//     EXTI_InitPeripheral(&EXTI_InitStructure);

//     /*Set key input interrupt priority*/
//     NVIC_InitStructure.NVIC_IRQChannel                   = CON_DET_MCU_IRQn;
//     NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x05;
//     NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 0x0F;
//     NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
//     NVIC_Init(&NVIC_InitStructure);

// }







// void KeyInputExtiInit_sleep(GPIO_Module* GPIOx, uint16_t Pin)
// {
//     GPIO_InitType GPIO_InitStructure;
//     EXTI_InitType EXTI_InitStructure;
//     NVIC_InitType NVIC_InitStructure;

//     /* Check the parameters */
//     assert_param(IS_GPIO_ALL_PERIPH(GPIOx));

//     /* Enable the GPIO Clock */
//     if (GPIOx == GPIOA)
//     {
//         RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOA | RCC_APB2_PERIPH_AFIO, ENABLE);
//     }
//     else if (GPIOx == GPIOB)
//     {
//         RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOB | RCC_APB2_PERIPH_AFIO, ENABLE);
//     }
//     else if (GPIOx == GPIOC)
//     {
//         RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOC | RCC_APB2_PERIPH_AFIO, ENABLE);
//     }
//     else
//     {
//         if (GPIOx == GPIOD)
//         {
//             RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOD | RCC_APB2_PERIPH_AFIO, ENABLE);
//         }
//     }

//     /*Configure the GPIO pin as input floating*/
//     if (Pin <= GPIO_PIN_ALL)
//     {
//         GPIO_InitStruct(&GPIO_InitStructure);
//         GPIO_InitStructure.Pin        = Pin;
//         GPIO_InitStructure.GPIO_Pull  = GPIO_Pull_Up;
//         GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
//         GPIO_InitPeripheral(GPIOx, &GPIO_InitStructure);
//     }
//     /*Configure key EXTI Line to key input Pin*/
//     GPIO_ConfigEXTILine(KEY_INPUT_PORT_SOURCE, KEY_INPUT_PIN_SOURCE);

//     /*Configure key EXTI line*/
//     EXTI_InitStructure.EXTI_Line    = KEY_INPUT_EXTI_LINE;
//     EXTI_InitStructure.EXTI_Mode    = EXTI_Mode_Interrupt;
//     EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling; // EXTI_Trigger_Rising; //注意 EXTI_Trigger_Rising_Falling
//     EXTI_InitStructure.EXTI_LineCmd = ENABLE;
//     EXTI_InitPeripheral(&EXTI_InitStructure);

//     /*Set key input interrupt priority*/
//     NVIC_InitStructure.NVIC_IRQChannel                   = KEY_INPUT_IRQn;
//     NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x05;
//     NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 0x0F;
//     NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
//     NVIC_Init(&NVIC_InitStructure);
// }


// void Lid_detect_ExtiInit(GPIO_Module* GPIOx, uint16_t Pin)
// {
//     GPIO_InitType GPIO_InitStructure;
//     EXTI_InitType EXTI_InitStructure;
//     NVIC_InitType NVIC_InitStructure;

//     /* Check the parameters */
//     assert_param(IS_GPIO_ALL_PERIPH(GPIOx));

//     /* Enable the GPIO Clock */
//     if (GPIOx == GPIOA)
//     {
//         RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOA | RCC_APB2_PERIPH_AFIO, ENABLE);
//     }
//     else if (GPIOx == GPIOB)
//     {
//         RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOB | RCC_APB2_PERIPH_AFIO, ENABLE);
//     }
//     else if (GPIOx == GPIOC)
//     {
//         RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOC | RCC_APB2_PERIPH_AFIO, ENABLE);
//     }
//     else
//     {
//         if (GPIOx == GPIOD)
//         {
//             RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOD | RCC_APB2_PERIPH_AFIO, ENABLE);
//         }
//     }
//     /*Configure the GPIO pin as input floating*/
//     if (Pin <= GPIO_PIN_ALL)
//     {
//         GPIO_InitStruct(&GPIO_InitStructure);
//         GPIO_InitStructure.Pin        = Pin;
//         GPIO_InitStructure.GPIO_Pull  = GPIO_Pull_Up;
//         GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
//         GPIO_InitPeripheral(GPIOx, &GPIO_InitStructure);
//     }
//     /*Configure key EXTI Line to key input Pin*/
//     GPIO_ConfigEXTILine(LID_DETECT_PORT_SOURCE, LID_DETECT_PIN_SOURCE);

//     /*Configure key EXTI line*/
//     EXTI_InitStructure.EXTI_Line    = LID_DETECT_EXTI_LINE;
//     EXTI_InitStructure.EXTI_Mode    = EXTI_Mode_Interrupt;
//     EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising_Falling; // EXTI_Trigger_Rising;
//     EXTI_InitStructure.EXTI_LineCmd = ENABLE;
//     EXTI_InitPeripheral(&EXTI_InitStructure);

//     /*Set key input interrupt priority*/
//     NVIC_InitStructure.NVIC_IRQChannel                  = LID_DETECT_IRQn;
//     NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x05;
//     NVIC_InitStructure.NVIC_IRQChannelSubPriority       = 0x0F;
//     NVIC_InitStructure.NVIC_IRQChannelCmd               = ENABLE;
//     NVIC_Init(&NVIC_InitStructure);
// }


// void Lid_detect_ExtiInit_1(GPIO_Module* GPIOx, uint16_t Pin)//test
// {
//     GPIO_InitType GPIO_InitStructure;
//     EXTI_InitType EXTI_InitStructure;
//     NVIC_InitType NVIC_InitStructure;

//     /* Check the parameters */
//     assert_param(IS_GPIO_ALL_PERIPH(GPIOx));

//     /* Enable the GPIO Clock */
//     if (GPIOx == GPIOA)
//     {
//         RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOA | RCC_APB2_PERIPH_AFIO, ENABLE);
//     }
//     else if (GPIOx == GPIOB)
//     {
//         RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOB | RCC_APB2_PERIPH_AFIO, ENABLE);
//     }
//     else if (GPIOx == GPIOC)
//     {
//         RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOC | RCC_APB2_PERIPH_AFIO, ENABLE);
//     }
//     else
//     {
//         if (GPIOx == GPIOD)
//         {
//             RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOD | RCC_APB2_PERIPH_AFIO, ENABLE);
//         }
//     }
//     /*Configure the GPIO pin as input floating*/
//     if (Pin <= GPIO_PIN_ALL)
//     {
//         GPIO_InitStruct(&GPIO_InitStructure);
//         GPIO_InitStructure.Pin        = Pin;
//         GPIO_InitStructure.GPIO_Pull  = GPIO_Pull_Up;
//         GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
//         GPIO_InitPeripheral(GPIOx, &GPIO_InitStructure);
//     }
//     /*Configure key EXTI Line to key input Pin*/
//     GPIO_ConfigEXTILine(LID_DETECT_PORT_SOURCE, LID_DETECT_PIN_SOURCE);

//     /*Configure key EXTI line*/
//     EXTI_InitStructure.EXTI_Line    = LID_DETECT_EXTI_LINE;
//     EXTI_InitStructure.EXTI_Mode    = EXTI_Mode_Interrupt;
//     EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising_Falling; // EXTI_Trigger_Rising;
//     EXTI_InitStructure.EXTI_LineCmd = DISABLE;
//     EXTI_InitPeripheral(&EXTI_InitStructure);

//     /*Set key input interrupt priority*/
//     NVIC_InitStructure.NVIC_IRQChannel                  = LID_DETECT_IRQn;
//     NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x05;
//     NVIC_InitStructure.NVIC_IRQChannelSubPriority       = 0x0F;
//     NVIC_InitStructure.NVIC_IRQChannelCmd               = DISABLE;
//     NVIC_Init(&NVIC_InitStructure);
// }

/**
 * @brief  External lines 5 to 9 interrupt.
 */
// void EXTI9_5_IRQHandler(void)
// {
//     if (RESET != EXTI_GetITStatus(KEY_INPUT_EXTI_LINE))
//     {
//         //key down do something
//         EXTI_ClrITPendBit(KEY_INPUT_EXTI_LINE);
//     }
// }


uint8_t is_lid_event(void)
{
    return event.intr.lid > 0;
}


#if SC7A20_READ_IN_INTR
void EXTI0_IRQHandler(void)
{
    if (EXTI_GetITStatus(EXTI_LINE0) != RESET)
    {
        EXTI_ClrITPendBit(EXTI_LINE0);
        get_SC7A20();
    }
}
#endif


void EXTI15_10_IRQHandler(void)
{
    if (RESET != EXTI_GetITStatus(KEY_INPUT_EXTI_LINE))
    {
        //key down do something
        EXTI_ClrITPendBit(KEY_INPUT_EXTI_LINE);
        if(is_key_press())
        {
            event.intr.key = KEY_INT_EVENT_PRESS;
        }
        else
        {
            event.intr.key = KEY_INT_EVENT_RELEASE;
        }
    }
    if (RESET != EXTI_GetITStatus(LID_DETECT_EXTI_LINE))
    {
        //key down do something
        EXTI_ClrITPendBit(LID_DETECT_EXTI_LINE);
#if USE_ACC_INPUT
        if (0 == gpio_read(ACC1_ID0_PORT, ACC1_ID0_PIN)) // 屏蔽ACC1中断，不触发Lid中断
        {
            // event.con = CON_EVENT_LIGHTNING_CMD_ACC1;
            uint8_t timeout_cout = 0;
            while (0 == gpio_read(ACC1_ID0_PORT, ACC1_ID0_PIN) && timeout_cout < 10) // 等待低电平结束，防止触发上升沿中断
            {
                delay_ms(1); //
                timeout_cout++;
            }

            EXTI_Disable_IMASK(ACC1_EXTI_LINE);
            EXTI_Disable_IMASK(ACC2_EXTI_LINE);

            acc1_en();
            lightning_en_cmd(ACC1_ID0_PORT, ACC1_ID0_PIN);

            delay_ms(2); // 等待数据线命令回复
            acc1_dis();

            EXTI_ClrITPendBit(ACC1_EXTI_LINE);
            EXTI_ClrITPendBit(ACC2_EXTI_LINE);
            EXTI_Enable_IMASK(ACC1_EXTI_LINE);
            EXTI_Enable_IMASK(ACC2_EXTI_LINE);

        }
        else
        {
            if(event.con_in_timer > 1*4*4)//开启ACC中断时候，会有抖动，误入？
            {
                if (is_lid_open())
                {
                    event.intr.lid = LID_INT_EVENT_OPEND;
                }
                else
                {
                    event.intr.lid = LID_INT_EVENT_CLOSE;
                }
            }
        }
#else
        if (is_lid_open())
        {
            event.intr.lid = LID_INT_EVENT_OPEND;
        }
        else
        {
            event.intr.lid = LID_INT_EVENT_CLOSE;
        }
#endif
    }
#if USE_ACC_INPUT
    if (RESET != EXTI_GetITStatus(ACC2_EXTI_LINE))
    {

        EXTI_Disable_IMASK(ACC1_EXTI_LINE);
        EXTI_Disable_IMASK(ACC2_EXTI_LINE);

        // event.con = CON_EVENT_LIGHTNING_CMD_ACC2;
        EXTI_ClrITPendBit(ACC2_EXTI_LINE);
        acc2_en();
        lightning_en_cmd(ACC2_ID1_PORT, ACC2_ID1_PIN);
        delay_ms(2); // 等待数据线命令回复
        acc2_dis();

        EXTI_ClrITPendBit(ACC1_EXTI_LINE);
        EXTI_ClrITPendBit(ACC2_EXTI_LINE);
        EXTI_Enable_IMASK(ACC1_EXTI_LINE);
        EXTI_Enable_IMASK(ACC2_EXTI_LINE);

        //EXTI_ClrITPendBit(LID_DETECT_EXTI_LINE);
    }
#endif

#if USE_GF_P1
    if (RESET != EXTI_GetITStatus(GP1_EXTI_LINE))
    {
        // key down do something
        EXTI_ClrITPendBit(GP1_EXTI_LINE);
        event.intr.gp1 = 1;
    }
#endif
}

// void RTC_init(void)
// {
// //    LEDInit(LED1_PORT,LED1_PIN);
// //    LEDOff(LED1_PORT,LED1_PIN);
// //    LEDInit(LED2_PORT,LED2_PIN);
// //    LEDOff(LED2_PORT,LED2_PIN);
// //    LEDInit(LED3_PORT,LED3_PIN);
// //    LEDOff(LED3_PORT,LED3_PIN);
    
//     /* Initialize USART,TX: PC10 RX: PC11*/
//     log_init();
//     log_info("\r\n RTC Init \r\n");
//     /* RTC date time alarm default value*/
//     RTC_DateAndTimeDefaultVale();
//     /* Enable the PWR clock */
//     RCC_EnableAPB1PeriphClk(RCC_APB1_PERIPH_PWR, ENABLE);
//     /* Allow access to RTC */
//     PWR_BackupAccessEnable(ENABLE);
//     //if (USER_WRITE_BKP_DAT1_DATA != BKP_ReadBkpData(BKP_DAT1) )
//     {
//         BKP_ReadBkpData(BKP_DAT1);
//         /* RTC clock source select */
//         //if(SUCCESS==RTC_CLKSourceConfig(RTC_CLK_SRC_TYPE_LSI, true))
//         {
//            RTC_CLKSourceConfig(RTC_CLK_SRC_TYPE_LSI, true);
//            RTC_PrescalerConfig();
//            /* Adjust time by values entered by the user on the hyperterminal */
//            RTC_DateRegulate();
//            RTC_TimeRegulate();
//            /* wake up clock select */
//            //RTC_ConfigWakeUpClock(RTC_WKUPCLK_RTCCLK_DIV16);// 1=488us
//            RTC_ConfigWakeUpClock(RTC_WKUPCLK_CK_SPRE_17BITS);// CK_SPRE 1=1s
//            /* wake up timer value */
//            RTC_SetWakeUpCounter(0);//interrupt time = RTC_WakeUpCounter + 1
//            BKP_WriteBkpData(BKP_DAT1, USER_WRITE_BKP_DAT1_DATA);
            
            
            
//            /* ALRMASS Value(128) = 500ms / (1 / (32768/128)) */
//            //RTC_AlarmRegulate(RTC_A_ALARM);
//            RTC_ConfigAlarmSubSecond(RTC_A_ALARM, 128, RTC_SUBS_MASK_SS14_7);
            
//            log_info("\r\n RTC Init Success\r\n");
//         }
//     }
    
//     RTC_ClrIntPendingBit(RTC_INT_ALRA);
//     EXTI18_RTCAlarm_Configuration(ENABLE);
    
//     EXTI_ClrITPendBit(EXTI_LINE20);
//     EXTI20_RTCWKUP_Configuration(ENABLE);
//     /* Enable the RTC Wakeup Interrupt */
//     // RTC_ClrIntPendingBit(RTC_INT_WUT);
//     // RTC_ConfigInt(RTC_INT_WUT, ENABLE);
//     // RTC_EnableWakeUp(ENABLE);
//     // DBG_ConfigPeriph(DBG_STOP, ENABLE);
// }


uint8_t get_gp0_inir()
{
   uint8_t ret = event.intr.gp0;
   return ret;
}

#if USE_GF_P1
uint8_t get_gp1_inir()
{
   uint8_t ret = event.intr.gp1;
   return ret;
}
#endif


#if (CON_IN_ACC || USE_ACC_INPUT)
uint8_t con_in_acc_en_send = 0;
uint8_t con_in_acc_send_count = 0;
void start_timer_con_in()
{
    con_in_acc_en_send = 1;
    con_in_acc_send_count = 0;
}

void con_in_acc_handle()
{
#if USE_ACC_INPUT
    if (con_in_acc_en_send)
    {
        if (con_in_acc_send_count++ > 6)
        {
            con_in_acc_en_send = 0;
            Lid_detect_ExtiInit(LID_DETECT_PORT, LID_DETECT_PIN);
        }
    }
#endif

#if CON_IN_ACC
    if (con_in_acc_en_send)
    {
#if CON_IN_ACC_UPDATE_MAIN//在main中连续发送
        if (con_in_acc_send_count++ < 100)
#else
        if (con_in_acc_send_count++ < 3)
#endif
        {
            lightning_cmd();
        }
        else
        {
            con_in_acc_en_send = 0;
        }
    }
#endif
}
#endif

/**
 * @brief  External lines 5 to 9 interrupt.
 */
void EXTI9_5_IRQHandler(void)
{
    if (RESET != EXTI_GetITStatus(CHG_PG_EXTI_LINE))
    {
        EXTI_ClrITPendBit(CHG_PG_EXTI_LINE);

#if CON_IN_ACC
        start_timer_con_in();
        TIM_SetCnt(TIM2,0);
#endif
        if (is_chg_in())
        {
            event.intr.chg = CHG_INT_EVENT_IN;
            event.con_in_timer = 0;
        }
        else
        {
            event.intr.chg = CHG_INT_EVENT_OUT;
        }
    }
    if (RESET != EXTI_GetITStatus(GP0_EXTI_LINE))
    {
        EXTI_ClrITPendBit(GP0_EXTI_LINE);
        event.intr.gp0 = 1;
    }
     

}

void EXTI3_IRQHandler()
{
    if (RESET != EXTI_GetITStatus(CON_DET_MCU_EXTI_LINE))
    {
        EXTI_ClrITPendBit(CON_DET_MCU_EXTI_LINE);

        if (is_con_in())
        {
            event.intr.con = CON_INT_EVENT_IN;
#if USE_ACC_INPUT
#if USE_GF_P1
            event.con_in_timer = 0;//预防开启acc，导致误触lid
            reset_led_pre_chg_limit();
#endif
            InputExtiInit(Acc1Int);
            InputExtiInit(Acc2Int);
#endif
#if CON_IN_ACC
            start_timer_con_in();
            TIM_SetCnt(TIM2, 0);
#endif
        }
        else
        {
            // event.intr.con = CON_INT_EVENT_OUT;
        }
    }
}


// void RTC_init(void)
// {
//     /*!< At this stage the microcontroller clock setting is already configured,
//          this is done through SystemInit() function which is called from startup
//          file (startup_n32l40x_xx.s) before to branch to application main.
//          To reconfigure the default setting of SystemInit() function, refer to
//          system_n32l40x.c file
//        */
//     /* Initialize LEDs on n32l40x-EVAL board */

//     /* Initialize USART,TX: PC10 RX: PC11*/
//     log_init();
//     log_info("RTC Init");
//     /* RTC date time alarm default value*/
//     RTC_DateAndTimeDefaultVale();

//     /* RTC clock source select 1:HSE/128 2:LSE 3:LSI*/
//     //RTC_CLKSourceConfig(3, 0, 1);
//     RTC_CLKSourceConfig(RTC_CLK_SRC_TYPE_LSI, true);
//     RTC_PrescalerConfig();
//     log_info("\r\n RTC configured....");

//     /* Adjust time by values entered by the user on the hyperterminal */
//     RTC_DateRegulate();
//     RTC_TimeRegulate();
//     /* wake up clock select */
//     //WakeUpClockSelect(2);// 40KHZ/8
//     // RTC_ConfigWakeUpClock(RTC_WKUPCLK_RTCCLK_DIV8);//500ms
//     RTC_ConfigWakeUpClock(RTC_WKUPCLK_RTCCLK_DIV4);//250ms
//     // RTC_ConfigWakeUpClock(RTC_WKUPCLK_RTCCLK_DIV16);//1s

//     /* wake up timer value */
//     //500               -- 100ms
//     //500*2.5 = 1250    -- 250ms 定时中断
//     // RTC_SetWakeUpCounter(500);// (499 + 1) / (40KHZ/8) = 100ms 
//     RTC_SetWakeUpCounter(1250);

//     /* Enable PWR clock */
//     RCC_EnableAPB1PeriphClk(RCC_APB1_PERIPH_PWR, ENABLE);

//     // DBG_ConfigPeriph(DBG_STOP, ENABLE);

//     EXTI20_RTCWKUP_Configuration(ENABLE);
//     /* Enable the RTC Wakeup Interrupt */
//     RTC_ConfigInt(RTC_INT_WUT, ENABLE);
//     RTC_EnableWakeUp(ENABLE);
// }


//1-65535
//8分频，数字500 --> (499 + 1) / (40KHZ/8) = 100ms 
//_time :500 -- 100ms,
//-----------------------------
//16分频，500 --> (499 + 1) / (40KHZ/16) = 200ms 
//_time :65500 --  26s (65500) / (40KHZ/16) = 26.2s
//_time :62500 --  25s 
//_time :25000 --  10s 
void RTC_init_1(uint32_t _time)
{
    /*!< At this stage the microcontroller clock setting is already configured,
         this is done through SystemInit() function which is called from startup
         file (startup_n32l40x_xx.s) before to branch to application main.
         To reconfigure the default setting of SystemInit() function, refer to
         system_n32l40x.c file
       */
    /* Initialize LEDs on n32l40x-EVAL board */

    /* Initialize USART,TX: PC10 RX: PC11*/
    log_init();
    log_info("RTC Init");
    /* RTC date time alarm default value*/
    RTC_DateAndTimeDefaultVale();

    /* RTC clock source select 1:HSE/128 2:LSE 3:LSI*/
    //RTC_CLKSourceConfig(3, 0, 1);
    RTC_CLKSourceConfig(RTC_CLK_SRC_TYPE_LSI, true);
    RTC_PrescalerConfig();
    log_info("\r\n RTC configured....");

    /* Adjust time by values entered by the user on the hyperterminal */
    RTC_DateRegulate();
    RTC_TimeRegulate();
    /* wake up clock select */
    //WakeUpClockSelect(2);// 40KHZ/8
    RTC_ConfigWakeUpClock(RTC_WKUPCLK_RTCCLK_DIV16);//1s     2500
    // RTC_ConfigWakeUpClock(RTC_WKUPCLK_RTCCLK_DIV8);//500ms   5000
    // RTC_ConfigWakeUpClock(RTC_WKUPCLK_RTCCLK_DIV4);//250ms      10000

    /* wake up timer value */
    //RTC_WKUPCLK_RTCCLK_DIV4
    //500               -- 100ms
    //500*2.5 = 1250    -- 250ms 定时中断
    // RTC_SetWakeUpCounter(500);// (499 + 1) / (40KHZ/8) = 100ms 
    RTC_SetWakeUpCounter(_time);


    EXTI_ClrITPendBit(EXTI_LINE20);
    RTC_ClrIntPendingBit(RTC_INT_WUT);


    /* Enable PWR clock */
    RCC_EnableAPB1PeriphClk(RCC_APB1_PERIPH_PWR, ENABLE);

    // DBG_ConfigPeriph(DBG_STOP, ENABLE);

    EXTI20_RTCWKUP_Configuration(ENABLE);
    /* Enable the RTC Wakeup Interrupt */
    RTC_ConfigInt(RTC_INT_WUT, ENABLE);
    RTC_EnableWakeUp(ENABLE);
}



/**
 * @brief  This function handles RTC WakeUp interrupt request.
 */
void RTC_WKUP_IRQHandler(void)
{
    //    LEDBlink(LED3_PORT,LED3_PIN);
    EXTI_ClrITPendBit(EXTI_LINE20);
    if (RTC_GetITStatus(RTC_INT_WUT) != RESET)
    {
        RTC_ClrIntPendingBit(RTC_INT_WUT);
        event.rtc_timer_event = 1;
        RTC_ConfigInt(RTC_INT_WUT, DISABLE);
    }
    event.rtc_timer_event = 1;//TODO 
    RTC_EnableWakeUp(DISABLE);
}

/**
 * @brief  This function handles RTC Alarms interrupt request.
 */
// void RTCAlarm_IRQHandler(void)
// {
// //    LEDBlink(LED2_PORT,LED2_PIN);
//     if (RTC_GetITStatus(RTC_INT_ALRA) != RESET)
//     {
//        RTC_ClrIntPendingBit(RTC_INT_ALRA); 
//        EXTI_ClrITPendBit(EXTI_LINE18);
//     }
// }

typedef struct 
{
    uint8_t para;
    uint8_t *s;
}reset_reason_t;

reset_reason_t reset_reason_map[] =
{
    {RCC_CTRLSTS_FLAG_IWDGRSTF, "IWDG Reset"},
    {RCC_CTRLSTS_FLAG_PORRSTF, "POR Reset"},
    {RCC_CTRLSTS_FLAG_SFTRSTF, "Software Reset"},
    {RCC_CTRLSTS_FLAG_LPWRRSTF, "Low Power Reset"},
    {RCC_CTRLSTS_FLAG_PINRSTF, "pin Reset"},
    {RCC_LDCTRL_FLAG_LDEMCRSTF, "Low Power Emc Reset"},
};

void reset_reason(void)
{
    for (uint8_t i = 0; i < sizeof(reset_reason_map)/sizeof(reset_reason_map[0]); i++)
    {
        reset_reason_t reset_reason = reset_reason_map[i];
        if(RCC_GetFlagStatus(reset_reason.para) != RESET)
        {
            DEBUG_LOG("[%s ]\n", reset_reason.s);
            RCC_ClrFlag();
            break;
        }
    }
}

// #define SYSCLK_FREQ 480000
// __IO uint32_t LsiFreq     = 40000;
void IWDG_Init(void)
{
    DBG_ConfigPeriph(DBG_IWDG_STOP,ENABLE);
    // if (SysTick_Config(SYSCLK_FREQ / 1000))
    // {
    //    /* Capture error */
    //    DEBUG_LOG("\r\n IWDG Reset! \r\n");
    // //    while (1);
    // }
    /* Check if the system has resumed from IWDG reset */
    // if (RCC_GetFlagStatus(RCC_CTRLSTS_FLAG_IWDGRSTF) != RESET)
    // {
    //    /* IWDGRST flag set */
    //    DEBUG_LOG("\r\n IWDG Reset! \r\n");
    //    /* Clear reset flags */
    //    RCC_ClrFlag();
    // }
    // else
    // { 
    //    /* IWDGRST flag is not set */
    //    DEBUG_LOG("\r\n IWDG Not Reset! \r\n");
    // }
    
    /* Enable write access to IWDG_PR and IWDG_RLR registers */
    IWDG_WriteConfig(IWDG_WRITE_ENABLE);
    /* IWDG counter clock: LSI/256 */
    IWDG_SetPrescalerDiv(IWDG_PRESCALER_DIV256);
    /* Set counter reload value to obtain 250ms IWDG TimeOut.
    
       Counter Reload Value = T /IWDG counter clock period
                            = T / (40Khz /DIV)
                            DIV4 = 0.1ms  DIV256=6.4ms   */
    IWDG_CntReload(0x0FFF);// 10s/6.4ms    max 0xFFF 26214.4ms  26s
    // IWDG_CntReload(LsiFreq / 128);
    /* Reload IWDG counter */
    IWDG_ReloadKey();
    /* Enable IWDG (the LSI oscillator will be enabled by hardware) */
    IWDG_Enable();
}


void IWDG_Init_1(void)
{
    DBG_ConfigPeriph(DBG_IWDG_STOP,ENABLE);

    /* Enable write access to IWDG_PR and IWDG_RLR registers */
    IWDG_WriteConfig(IWDG_WRITE_ENABLE);
    /* IWDG counter clock: LSI/256 */
    IWDG_SetPrescalerDiv(IWDG_PRESCALER_DIV256);
    /* Set counter reload value to obtain 250ms IWDG TimeOut.
    
       Counter Reload Value = T /IWDG counter clock period
                            = T / (40Khz /DIV)
                            DIV4 = 0.1ms  DIV256=6.4ms   */
    IWDG_CntReload(1200);// 10s/6.4ms    max 0xFFF 26214.4ms  26s //8S
    // IWDG_CntReload(LsiFreq / 128);
    /* Reload IWDG counter */
    IWDG_ReloadKey();
    /* Enable IWDG (the LSI oscillator will be enabled by hardware) */
    IWDG_Enable();
}

//5ms定时
void TIM7_Configuration(void)
{
    RCC_EnableAPB1PeriphClk(RCC_APB1_PERIPH_TIM7, ENABLE);

    //Configure the nested vectored interrupt controller.
    NVIC_InitType NVIC_InitStructure;
    /* Enable the TIM2 global Interrupt */
    NVIC_InitStructure.NVIC_IRQChannel                   = TIM7_IRQn;//TIM7_IRQHandler
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStructure);


    uint16_t PrescalerValue = 0;
    TIM_TimeBaseInitType TIM_TimeBaseStructure;

    /* Compute the prescaler value */
    PrescalerValue = 4; //(uint16_t) (SystemCoreClock / 12000000) - 1;
    /* Time base configuration */
    TIM_InitTimBaseStruct(&TIM_TimeBaseStructure);
#if USE_48MHZ_SYSCLK
    TIM_TimeBaseStructure.Period    = 24576;    //48M--
#else
    TIM_TimeBaseStructure.Period    = 32768;    ///32768---10ms,10_PrescalerValue
#endif
    TIM_TimeBaseStructure.Prescaler = 0;
    TIM_TimeBaseStructure.ClkDiv    = 0;
    TIM_TimeBaseStructure.CntMode   = TIM_CNT_MODE_UP;

    TIM_InitTimeBase(TIM7, &TIM_TimeBaseStructure);
    /* Prescaler configuration */
    TIM_ConfigPrescaler(TIM7, PrescalerValue, TIM_PSC_RELOAD_MODE_IMMEDIATE);
    /* TIM7 enable update irq */
    TIM_ConfigInt(TIM7, TIM_INT_UPDATE, ENABLE);
    /* TIM7 enable counter */
    //TIM_Enable(TIM7, ENABLE);

}


// void buds_detect_timer_enable(void)
// {
//     TIM_Enable(TIM7, ENABLE);
// }

// void buds_detect_timer_diable(void)
// {
//     TIM_Enable(TIM7, DISABLE);
// }

//static volatile uint16_t tim7_cnt = 0;
void TIM7_IRQHandler(void)
{
    if (TIM_GetIntStatus(TIM7, TIM_INT_UPDATE) != RESET)
    {
        TIM_ClrIntPendingBit(TIM7, TIM_INT_UPDATE);

        // buds_detect_timer_diable();
        // set_buds_detection_windows_flag();
        // event.wait_det = 1;
        ///printf("TIM7_IRQ int. 5ms.\n");
    }
}


//-----------------------------------------------------------------------
//按键消抖定时 10ms
void TIM6_Configuration(void)
{
    //Configures the different system clocks.
    /* PCLK1 = HCLK/4 */
    ///RCC_ConfigPclk1(RCC_HCLK_DIV4);
    /* TIM6 clock enable */
    RCC_EnableAPB1PeriphClk(RCC_APB1_PERIPH_TIM6, ENABLE);


    //Configure the nested vectored interrupt controller.
    NVIC_InitType NVIC_InitStructure;
    /* Enable the TIM2 global Interrupt */
    NVIC_InitStructure.NVIC_IRQChannel                   = TIM6_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStructure);


    uint16_t PrescalerValue = 0;
    TIM_TimeBaseInitType TIM_TimeBaseStructure;

    /* Compute the prescaler value */
    PrescalerValue = 9; //(uint16_t) (SystemCoreClock / 12000000) - 1;
    /* Time base configuration */
    TIM_InitTimBaseStruct(&TIM_TimeBaseStructure);
#if USE_48MHZ_SYSCLK
    TIM_TimeBaseStructure.Period    = 24576;    //48M--
#else
    TIM_TimeBaseStructure.Period    = 32768;    ///32768---10ms,10_PrescalerValue
#endif
    TIM_TimeBaseStructure.Prescaler = 0;
    TIM_TimeBaseStructure.ClkDiv    = 0;
    TIM_TimeBaseStructure.CntMode   = TIM_CNT_MODE_UP;

    TIM_InitTimeBase(TIM6, &TIM_TimeBaseStructure);
    /* Prescaler configuration */
    TIM_ConfigPrescaler(TIM6, PrescalerValue, TIM_PSC_RELOAD_MODE_IMMEDIATE);
    /* TIM6 enable update irq */
    TIM_ConfigInt(TIM6, TIM_INT_UPDATE, ENABLE);
    /* TIM6 enable counter */
    //TIM_Enable(TIM6, ENABLE);
}


void TIM6_IRQHandler(void)
{
    if (TIM_GetIntStatus(TIM6, TIM_INT_UPDATE) != RESET)
    {
        TIM_ClrIntPendingBit(TIM6, TIM_INT_UPDATE);
        // DEBUG_LOG("TIM6");
       
    }
}
//-----------------------------------------------------------------------

void TIM2_Configuration(void)
{
    //Configures the different system clocks.
    /* PCLK1 = HCLK/4 */
    ///RCC_ConfigPclk1(RCC_HCLK_DIV4);
    /* TIM6 clock enable */
    RCC_EnableAPB1PeriphClk(RCC_APB1_PERIPH_TIM2, ENABLE);


    //Configure the nested vectored interrupt controller.
    NVIC_InitType NVIC_InitStructure;
    /* Enable the TIM2 global Interrupt */
    NVIC_InitStructure.NVIC_IRQChannel                   = TIM2_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStructure);


    uint16_t PrescalerValue = 0;
    TIM_TimeBaseInitType TIM_TimeBaseStructure;

    /* Compute the prescaler value */
    // PrescalerValue = 249; //(uint16_t) (SystemCoreClock / 12000000) - 1;
    PrescalerValue = 49; //(uint16_t) (SystemCoreClock / 12000000) - 1;
    /* Time base configuration */
    TIM_InitTimBaseStruct(&TIM_TimeBaseStructure);
#if USE_48MHZ_SYSCLK
    TIM_TimeBaseStructure.Period    = 24576;    //48M--
#else
    TIM_TimeBaseStructure.Period    = 32768;    ///32768---10ms,10_PrescalerValue
#endif
    TIM_TimeBaseStructure.Prescaler = 0;
    TIM_TimeBaseStructure.ClkDiv    = 0;
    TIM_TimeBaseStructure.CntMode   = TIM_CNT_MODE_UP;

    TIM_InitTimeBase(TIM2, &TIM_TimeBaseStructure);
    /* Prescaler configuration */
    TIM_ConfigPrescaler(TIM2, PrescalerValue, TIM_PSC_RELOAD_MODE_IMMEDIATE);
    /* TIM6 enable update irq */
    TIM_ConfigInt(TIM2, TIM_INT_UPDATE, ENABLE);
    /* TIM2 enable counter */
    TIM_Enable(TIM2, ENABLE);
}

uint8_t run_timer_1s = 0;

uint8_t check_run_timer(void)
{
    return run_timer_1s;
}


// 定时器
void TIM2_IRQHandler(void)
{
    if (TIM_GetIntStatus(TIM2, TIM_INT_UPDATE) != RESET)
    {
        TIM_ClrIntPendingBit(TIM2, TIM_INT_UPDATE);
        {
            static uint8_t _count_2 = 0;
            static uint8_t _count = 0;
            static uint8_t _count_1 = 0;


#if WAIT_5V
            if (is_waiting_5v() == 0)
                charger_gp0_intr();
#else
            charger_gp0_intr();
#endif

#if USE_CHARGE_ERR_CHECK
            check_charge_err();
#endif

#if P2_HEAD_BUG
            if (++event.p2_head_count > 10)
            {
                event.p2_head_count == 10;
            }
#endif

            event.timer_50ms = 1;
            check_in_timer();

#if (CON_IN_ACC && (CON_IN_ACC_UPDATE_MAIN == 0))
            con_in_acc_handle();
#endif

            update_lid_close_delay_timer();
            // update_cmd_recv_timer();
            event.dfu_cp_intr_timer++;
            event.con_in_timer++;
            if(event.con_in_timer > (3*4*4))
            {
                event.con_in_timer = 50;
            }
            
#if SUPPORT_P2_USE_100ms
            event.timer_100ms = 1;
#endif

#if P2_3V_CHECK_INBOX
            app_bud_update_disconnect_timeout(BUD_ID_LFET);
            app_bud_update_disconnect_timeout(BUD_ID_RIGHT);
#endif

#if P2_USE_200MS
            static uint8_t _count_3 = 0;
            if (_count_3++ >= 3) // 50ms - 200ma
            {
                _count_3 = 0;
                event.timer_200ms = 1;
            }
#endif
#if P2_USE_200MS_1
            static uint8_t _count_3 = 0;
            if (_count_3++ >= 3) // 50ms - 200ma
            {
                _count_3 = 0;
                event.main_timer = 1;
            }
#endif

            if (_count_2++ >= 4) // 50ms - 250ma
            {

#if FACTORY_MODE_LED
                factory_mode_led();
#endif

#if BUD_CHECK_BY_ADC
                boost_en_LR_out_box_update();
#endif

#if SUPPORT_P2_DELAY_COUPLE_WHEN_CLEAR 
                event.delay_couple_timer++;       // 
#endif
                _count_2 = 0;
#if P2_USE_200MS_1==0
                event.main_timer = 1;
#endif
                event.main_timer_1 ++;
                event.sleep_wakeup_timer++;
                event.keep_led_state_timer++;
                if(event.keep_led_state_timer > 200)
                {
                    event.keep_led_state_timer = 200;
                }
                if(event.sleep_wakeup_timer > 100)
                {
                    event.sleep_wakeup_timer = 100;
                }
                event.dfu_cp_timer ++;
                if(event.dfu_cp_timer > 250)
                {
                    event.dfu_cp_timer = 250;
                }
                // add_cp_timer();

                if (_count++ >= 4)
                {
                    _count = 0;
                    event.timer_1s = 1;
                    dfu_count_timer_update();
                    run_timer_1s++;
                    if(run_timer_1s>100)
                    {
                        run_timer_1s = 100;
                    }
                }
                if(_count_1++ == 1)
                {
                    _count_1 = 0;
                    event.timer_500ms = 1;
                }
            }

        }
    }
}

//----------------------------------------------------------
// void BudDetectExtiInit(void)
// {
// #if DEBUG_NO_USE_BUD_DET
//     return;
// #endif

//     GPIO_InitType GPIO_InitStructure;
//     EXTI_InitType EXTI_InitStructure;
//     NVIC_InitType NVIC_InitStructure;



//     RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOB | RCC_APB2_PERIPH_AFIO, ENABLE);

//     GPIO_InitStruct(&GPIO_InitStructure);
//     GPIO_InitStructure.Pin        = BUD_DET_RET_LEFT_PIN;//耳机识别
//     GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
//     GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
//     GPIO_InitPeripheral(BUD_DET_RET_LEFT_PORT, &GPIO_InitStructure);
    
//     GPIO_InitStruct(&GPIO_InitStructure);
//     GPIO_InitStructure.Pin        = BUD_DET_RET_RIGHT_PIN;//耳机识别
//     GPIO_InitStructure.GPIO_Pull    = GPIO_No_Pull;
//     GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Input;
//     GPIO_InitPeripheral(BUD_DET_RET_RIGHT_PORT, &GPIO_InitStructure);
    
//     //budL
//     /*Configure key EXTI Line to key input Pin*/
//     GPIO_ConfigEXTILine(BUDL_DET_PORT_SOURCE, BUDL_DET_PIN_SOURCE);
//     /*Configure key EXTI line*/
//     EXTI_InitStructure.EXTI_Line    = BUDL_DET_EXTI_LINE;
//     EXTI_InitStructure.EXTI_Mode    = EXTI_Mode_Interrupt;
//     EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
//     EXTI_InitStructure.EXTI_LineCmd = DISABLE;
//     EXTI_InitPeripheral(&EXTI_InitStructure);
//     /*Set key input interrupt priority*/
//     NVIC_InitStructure.NVIC_IRQChannel                   = BUDL_DET_IRQn;
//     NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x05;
//     NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 0x0F;
//     NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
//     NVIC_Init(&NVIC_InitStructure);

//     //budR
//     /*Configure key EXTI Line to key input Pin*/
//     GPIO_ConfigEXTILine(BUDR_DET_PORT_SOURCE, BUDR_DET_PIN_SOURCE);
//     /*Configure key EXTI line*/
//     EXTI_InitStructure.EXTI_Line    = BUDR_DET_EXTI_LINE;
//     EXTI_InitStructure.EXTI_Mode    = EXTI_Mode_Interrupt;
//     EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
//     EXTI_InitStructure.EXTI_LineCmd = DISABLE;
//     EXTI_InitPeripheral(&EXTI_InitStructure);
//     /*Set key input interrupt priority*/
//     NVIC_InitStructure.NVIC_IRQChannel                   = BUDR_DET_IRQn;
//     NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x05;
//     NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 0x0F;
//     NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
//     NVIC_Init(&NVIC_InitStructure);
// }


void IntInit(void)
{
#if TWO_IWDG_TIMER
    IWDG_Init_1();
#else
    IWDG_Init();
#endif
    
    KeyInputExtiInit(BUTTON_PORT,BUTTON_PIN);
    Lid_detect_ExtiInit(LID_DETECT_PORT, LID_DETECT_PIN);
    ChargePlugExtiInit(CHG_PG_L_PORT, CHG_PG_L_PIN);//test
    ConDetMcuExtiInit(CON_DET_MCU_PORT, CON_DET_MCU_PIN);
    // BudDetectExtiInit();
    TIM2_Configuration();
    // TIM6_Configuration();
    // TIM7_Configuration();
    // RTC_init();
}

void int_test(void)
{
    LEDInit(LED2_PORT,LED2_PIN);
    while (1)
    {
        IWDG_ReloadKey();
        delay_ms(1000);
			// delay_ms(1000);
        //PWR_EnterSTOP2Mode(PWR_STOPENTRY_WFI,PWR_CTRL3_RAM1RET|PWR_CTRL3_RAM2RET);
        LEDBlink(LED2_PORT, LED2_PIN);
    }
}

