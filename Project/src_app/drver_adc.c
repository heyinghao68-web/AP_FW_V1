
#include "drver_adc.h"
#include "app_includes.h"
#include "n32l40x_rcc.h"


ADC_InitType ADC_InitStructure;

void ADC_Initial(void)
{
    ADC_DeInit(ADC);
    /* ADC configuration ------------------------------------------------------*/
    ADC_InitStructure.MultiChEn      = DISABLE;
    ADC_InitStructure.ContinueConvEn = DISABLE;
    ADC_InitStructure.ExtTrigSelect  = ADC_EXT_TRIGCONV_NONE;
    ADC_InitStructure.DatAlign       = ADC_DAT_ALIGN_R;
    ADC_InitStructure.ChsNumber      = 1;
    ADC_Init(ADC, &ADC_InitStructure);


    // /* ADC enable temperature  */
    // ADC_EnableTempSensorVrefint(ENABLE);
    
    // /* ADC regular ADC_CH_TEMP_SENSOR configuration */
    // ADC_ConfigRegularChannel(ADC, ADC_CH_TEMP_SENSOR, 1, ADC_SAMP_TIME_239CYCLES5);
    
    /* Enable ADC */
    ADC_Enable(ADC, ENABLE);
    /* Check ADC Ready */
    while(ADC_GetFlagStatusNew(ADC,ADC_FLAG_RDY) == RESET)
        ;
    /* Start ADC1 calibration */
    ADC_StartCalibration(ADC);
    /* Check the end of ADC1 calibration */
    while (ADC_GetCalibrationStatus(ADC))
        ;
}

void RCC_Configuration(void)
{
    /* Enable peripheral clocks ------------------------------------------------*/

    /* Enable GPIOC clocks */
    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOA, ENABLE);
    /* Enable ADC clocks */
    RCC_EnableAHBPeriphClk(RCC_AHB_PERIPH_ADC, ENABLE);

    /* RCC_ADCHCLK_DIV16*/
    ADC_ConfigClk(ADC_CTRL3_CKMOD_AHB, RCC_ADCHCLK_DIV16);
    RCC_ConfigAdc1mClk(RCC_ADC1MCLK_SRC_HSI, RCC_ADC1MCLK_DIV8);  //selsect HSE as RCC ADC1M CLK Source		
}


void GPIO_Configuration(void)
{
    GPIO_InitType GPIO_InitStructure;
    GPIO_InitStruct(&GPIO_InitStructure);
    /* Configure adc pin as analog input -------------------------*/
    GPIO_InitStructure.Pin       = AD_BATTERY_DIV_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Analog;
    GPIO_InitPeripheral(AD_BATTERY_DIV_PORT, &GPIO_InitStructure);
    
// #if USE_NEW_BORAD
    GPIO_InitStructure.Pin       = AD_RIGHT_DET_DIV_PIN;    //
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Analog;
    GPIO_InitPeripheral(AD_RIGHT_DET_DIV_PORT, &GPIO_InitStructure);
    
    GPIO_InitStructure.Pin       = AD_LEFT_DET_DIV_PIN;    //
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Analog;
    GPIO_InitPeripheral(AD_LEFT_DET_DIV_PORT, &GPIO_InitStructure);
// #endif
    GPIO_InitStructure.Pin       = AD_BOOST_DIV_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Analog;
    GPIO_InitPeripheral(AD_BOOST_DIV_PORT, &GPIO_InitStructure);

#if USE_CHG_ADC
    if(1)
#else
    if(is_factory_state())
#endif
    {
        EXTI_DeInit();//
        GPIO_InitStructure.Pin = AD_CHG_PG_L_PIN;
        GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Analog;
        GPIO_InitPeripheral(AD_CHG_PG_L_PORT, &GPIO_InitStructure);
    }

}

void adc_deinit(void)
{
#if USE_3V_BOOST || USE_3V_BOOST_SAVE
    bud_3v_state_restore();
#endif
    ADC_DeInit(ADC);

#if USE_CHG_ADC
    if(1)
#else
    if (is_factory_state())
#endif
    {
        // GPIO_InitType GPIO_InitStructure;
        // GPIO_InitStruct(&GPIO_InitStructure);
        // GPIO_InitStructure.Pin = CHG_PG_L_PIN; // 尾插0V
        // GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Input;
        // GPIO_InitPeripheral(CHG_PG_L_PORT, &GPIO_InitStructure);


        // EXTI_DeInit();
        //开启有唤醒中断
        KeyInputExtiInit(BUTTON_PORT,BUTTON_PIN);
        Lid_detect_ExtiInit(LID_DETECT_PORT, LID_DETECT_PIN);
        ChargePlugExtiInit(CHG_PG_L_PORT, CHG_PG_L_PIN);//test
        ConDetMcuExtiInit(CON_DET_MCU_PORT, CON_DET_MCU_PIN);

#if USE_GF_P1
#if USE_GP0
        Gp0ExtiInit(GP0_PORT, GP0_PIN);
#else
        Gp1ExtiInit(GP1_PORT, GP1_PIN);
#endif

#if SC7A20_READ_IN_INTR
        DoubleClickExtiInit(DOUBLE_CLICK_PORT, DOUBLE_CLICK_PIN);
#endif

#endif

        // Gp0ExtiInit(GP0_PORT, GP0_PIN);
        // Gp0ExtiInit(CHG_CHARGING_L_PORT, CHG_CHARGING_L_PIN);

        // GPIO_InitType GPIO_InitStructure;
        // GPIO_InitStruct(&GPIO_InitStructure);
        // GPIO_InitStructure.Pin = CHG_PG_L_PIN; // 尾插0V
        // GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Input;
        // GPIO_InitPeripheral(CHG_PG_L_PORT, &GPIO_InitStructure);
    }
}

#if SLEEP_DET_BUDS_WAIT_ADC_LONG
void GPIO_Configuration_det_buds(void)
{
    GPIO_InitType GPIO_InitStructure;
    GPIO_InitStructure.Pin       = AD_RIGHT_DET_DIV_PIN;    //
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Analog;
    GPIO_InitPeripheral(AD_RIGHT_DET_DIV_PORT, &GPIO_InitStructure);
    
    GPIO_InitStructure.Pin       = AD_LEFT_DET_DIV_PIN;    //
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Analog;
    GPIO_InitPeripheral(AD_LEFT_DET_DIV_PORT, &GPIO_InitStructure);
}
void adc_init_det_buds(void)
{
    RCC_Configuration();
    GPIO_Configuration_det_buds();
    Reference_Voltage_Switch(ADC_REFENCE_Volt_VREFBUFF);//VREFBUFF(2.048V)
    ADC_Initial();
}

void adc_deinit_det_buds(void)
{
    ADC_DeInit(ADC);

#if USE_CHG_ADC
    if(1)
#else
    if (is_factory_state())
#endif
    {

        //开启有唤醒中断
        KeyInputExtiInit(BUTTON_PORT,BUTTON_PIN);
        Lid_detect_ExtiInit(LID_DETECT_PORT, LID_DETECT_PIN);
        ChargePlugExtiInit(CHG_PG_L_PORT, CHG_PG_L_PIN);//test
        ConDetMcuExtiInit(CON_DET_MCU_PORT, CON_DET_MCU_PIN);
    }
}
#endif

void adc_init(void)
{
#if USE_3V_BOOST || USE_3V_BOOST_SAVE
    bud_3v_state_save();
#endif
    RCC_Configuration();
    GPIO_Configuration();
    Reference_Voltage_Switch(ADC_REFENCE_Volt_VREFBUFF);//VREFBUFF(2.048V)
    ADC_Initial();
}

uint16_t ADC_GetData(uint8_t ADC_Channel)
{
    uint16_t dat;
    ADC_ConfigRegularChannel(ADC, ADC_Channel, 1, ADC_SAMP_TIME_55CYCLES5);
    /* Start ADC Software Conversion */
    ADC_EnableSoftwareStartConv(ADC,ENABLE);
    while(ADC_GetFlagStatus(ADC,ADC_FLAG_ENDC)==0){
    }
    ADC_ClearFlag(ADC,ADC_FLAG_ENDC);
    ADC_ClearFlag(ADC,ADC_FLAG_STR);
    dat=ADC_GetDat(ADC);
    return dat;
}

uint16_t get_adc_voltage(void)
{
    __IO uint16_t ADCConvertedValue;
    uint16_t bat_voltage;
    // ADCConvertedValue = ADC_GetData(ADC_CH_2_PA1);
    ADCConvertedValue = ADC_GetData(ADC_CH_AD_BATTERY_DIV);
    
    bat_voltage = ((ADCConvertedValue*2048)/0xfff);//ref=VREFBUF_OUT 2.048
    return bat_voltage;
}


#if COMP_ADC
void GPIO_Configuration_comp(void)
{
    GPIO_InitType GPIO_InitStructure;
    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.Pin       = COMP_INP_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Analog;
    GPIO_InitPeripheral(COMP_INP_PORT, &GPIO_InitStructure);
}
#define USE_VREFBUFF_COMP_ADC 0
void adc_init_comp(void)
{
    RCC_Configuration();
    GPIO_Configuration_comp();
#if USE_VREFBUFF_COMP_ADC
    Reference_Voltage_Switch(ADC_REFENCE_Volt_VREFBUFF);//VREFBUFF(2.048V)
#else
    Reference_Voltage_Switch(ADC_REFENCE_Volt_VREF);//VREFBUFF(2.048V)
#endif
    ADC_Initial();
}

void adc_deinit_comp(void)
{
    ADC_DeInit(ADC);
}

uint16_t get_adc_voltage_comp(void)
{
    __IO uint16_t ADCConvertedValue;
    uint16_t bat_voltage;
    ADCConvertedValue = ADC_GetData(ADC_CH_AD_COMP_PLUS);
    
#if USE_VREFBUFF_COMP_ADC
    bat_voltage = ((ADCConvertedValue*2048)/0xfff);//ref=VREFBUF_OUT 2.048
#else
    bat_voltage = ADCConvertedValue*3000/4096;
#endif
    return bat_voltage;
}



uint16_t get_adc_comp(void)
{
    ldo_en();
    delay_ms(10);
    adc_init_comp();
    // get_adc_voltage_comp();
    // delay_ms(10);
    __IO uint16_t comp_adc = get_adc_voltage_comp();
    Reference_Voltage_Switch(ADC_REFENCE_Volt_VREF); // 降低功耗
    adc_deinit_comp();
    DEBUG_LOG("[comp-adc:%d]", comp_adc);
    return comp_adc;
}
#endif

#if 0
//获取soc，主流程中不使用
uint8_t get_bat_percent(void)
{
    // uint8_t percent = 0;
    // uint16_t adc_vol=0;
    // uint16_t bat_vol=0;
    
    // adc_vol = get_adc_voltage();
    // //bat_vol = adc_vol*1375/375;
    // bat_vol = adc_vol;
    // percent = bat_vol/100;
    
    // return percent;

    uint8_t soc = 0;
    uint16_t adc_vol=0;
    uint16_t bat_vol=0;
    __IO uint16_t ADCConvertedValue;

    // set_ad_battery_div_en(1);
    // delay_ms(250);
	ADCConvertedValue = ADC_GetData(ADC_CH_AD_BATTERY_DIV);

	// ADCConvertedValue = ADC_GetData(ADC_CH_2_PA1);
	adc_vol = ADCConvertedValue;
    //adc_vol = get_adc_voltage();
    //bat_vol = adc_vol*1375/375;
    //bat_vol = adc_vol;
    //percent = bat_vol/100;
#ifdef USED_VOLT_VREFBUFF    
    //bat_vol = adc_vol*2.048/0xfff*1375/375 = 0.00179*adc_vol= 1.83*adc_vol(mV);
    //bat_vol = adc_vol*2.048/0xfff*1360/360 = 1.89*adv_vol;
    bat_vol = adc_vol * 1.89; //mV
#else
    //bat_vol = adc_vol*3.3/0xfff*1375/375 = 2.95*adc_vol(mV);
    //bat_vol = adc_vol*3.3/0xfff*1360/360 = 3.04*adc_vol(mV);
    bat_vol = adc_vol * 3.04;
#endif
	soc = bat_vol/100;

	// case_status.bat.vol = bat_vol;
	// case_status.bat.soc = percent;

	printf("get_bat_percent, AdcValue:%d, bat_vol: %d, soc: %d.\n", adc_vol, bat_vol, soc);

    // {
    //     static uint8_t _per = 0;
    //     if(_per != percent)
    //     {
    //         _per = percent;
    //     }
    // }

    // printf("[percent:%d]", percent);
    set_case_bat_soc(soc);
    
    return soc;
}
#endif

// uint16_t get_case_charge_current(void)
// {
//     __IO uint16_t ADCConvertedValue;
//     uint16_t bat_voltage;
//     ADCConvertedValue = ADC_GetData(ADC_CH_1_PA0);
    
//     bat_voltage = ((ADCConvertedValue*2048)/0xfff);//ref=VREFBUF_OUT 2.048
//     return bat_voltage;//unit 1200 mV
// }


// #define BOOST_ADC_HI  6000 //TODO  5.5
// #define BOOST_ADC_LOW  1000 // 4.5

uint16_t get_case_boost_voltage(void)
{
    __IO uint16_t ADCConvertedValue;
    uint16_t bat_voltage;
    // ADCConvertedValue = ADC_GetData(ADC_CH_3_PA2); 
    ADCConvertedValue = ADC_GetData(ADC_CH_AD_BOOST_DIV); 
    
#ifdef USED_VOLT_VREFBUFF  
    //bat_voltage = ((ADCConvertedValue*2048)/0xfff);//ref=VREFBUF_OUT 2.048
    ///voltage = value/0xfff*2.048*130/30 = 2.17*value (ImV);
    //bat_vol = adc_vol*2.048/0xfff*1360/360 = 1.89*adv_vol;
    bat_voltage = ADCConvertedValue*1.89;

#else
    ///value/0xfff*3.3*130/30 = 
    //bat_voltage = ADCConvertedValue * 3.49;
//bat_vol = adc_vol*3.3/0xfff*1360/360 = 3.04*adc_vol(mV);
    bat_voltage = ADCConvertedValue * 3.04;
#endif
    // printf("[get_case_boost_voltage, AdcValue:%d, boost_voltage:%d]\n", ADCConvertedValue, bat_voltage);

    // boost_level_t boost_level = BOOST_LEVEL_OK;
    // if (bat_voltage > BOOST_ADC_HI)
    // {
    //     boost_level = BOOST_LEVEL_HI;
    // }
    // else if (bat_voltage < BOOST_ADC_LOW)
    // {
    //     boost_level = BOOST_LEVEL_LOW;
    // }
    
    set_boost_vol(bat_voltage);

    return bat_voltage;
}

// uint16_t get_case_adc_voltage(void)
// {
//     get_bat_percent();
// }

uint16_t get_case_bat_vol(void)
{
#if SUPPORT_SH366
    if(is_sh366_valid())
    {
        return get_sh366_vol();
    }
#endif

    uint16_t adc_vol=0;
    uint16_t bat_vol=0;
    __IO uint16_t ADCConvertedValue;
    // ADCConvertedValue = ADC_GetData(ADC_CH_2_PA1);
    ADCConvertedValue = ADC_GetData(ADC_CH_AD_BATTERY_DIV);
    adc_vol = ADCConvertedValue;
#ifdef USED_VOLT_VREFBUFF
    //bat_vol = adc_vol*2.048/0xfff*1375/375 = 0.00179*adc_vol= 1.83*adc_vol(mV);
    //bat_vol = adc_vol*2.048/0xfff*1360/360 = 1.89*adv_vol;
    // bat_vol = adc_vol * 1.94; //mV --ad（1M）
    bat_vol = adc_vol * 1.957; //mV -ad（7300K）根据实际的电压倒推
    // bat_vol = adc_vol * 2; //mV
    
    // bat_vol = adc_vol * 1.89; //mV
#else
    //bat_vol = adc_vol*3.3/0xfff*1375/375 = 2.95*adc_vol(mV);
    //bat_vol = adc_vol*3.3/0xfff*1360/360 = 3.04*adc_vol(mV);
    bat_vol = adc_vol * 3.04;
#endif
    //case_status.bat.vol = bat_vol;
#if DEBUG_LOW_BAT
    bat_vol = 3800;
#endif

    return bat_vol;
}

uint16_t get_chg_adc_vol(void)
{
    uint16_t adc_vol=0;
    uint16_t bat_vol=0;
    __IO uint16_t ADCConvertedValue;
#if USE_CHG_ADC
#else
    if(is_factory_state())
#endif
    {

        // ADCConvertedValue = ADC_GetData(ADC_CH_2_PA1);
        Reference_Voltage_Switch(ADC_REFENCE_Volt_VREF);//降低功耗
        ADCConvertedValue = ADC_GetData(ADC_CH_AD_CHG_DIV);
        adc_vol = ADCConvertedValue;
// #ifdef USED_VOLT_VREFBUFF
//         // bat_vol = adc_vol*2.048/0xfff*250/150 = 1.89*adv_vol;
//         bat_vol = adc_vol * 0.83; // mV
// #else
        // bat_vol = adc_vol * 1.34;
        bat_vol = adc_vol * 1.24;
// #endif
        // case_status.bat.vol = bat_vol;
    }

    return bat_vol;
}

uint16_t get_bud_det_adc_value(uint8_t bud_id)
{
    __IO uint16_t ADCConvertedValue;
    if(bud_id == BUD_ID_LFET)
    {
        ADCConvertedValue = ADC_GetData(ADC_CH_AD_LEFT_DET_DIV);
    }
    else if(bud_id == BUD_ID_RIGHT)
    {
        ADCConvertedValue = ADC_GetData(ADC_CH_AD_RIGHT_DET_DIV);
    }
    return ADCConvertedValue;
}




/*****************  获取芯片温度   ***********************/

/*Vc0 is the ADC compensation value*/
#define Vc0        0    //X
/*Tc1 is the temprature compensation value*/
#define Tc1        1.5f
/*V30 is the voltage value at 30 degree Celsius by factory default*/ 
uint16_t  V30 = 0; 
uint16_t  ADvalue = 0;
uint32_t  temp = 0;
#define AVG_SLOPE  0.004f
float Temperate;


void RCC_Configuration_temp(void)
{
    /* Enable peripheral clocks ------------------------------------------------*/
    /* Enable DMA clocks */
    // RCC_EnableAHBPeriphClk(RCC_AHB_PERIPH_DMA, ENABLE);

    /* Enable GPIOC clocks */
    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOC, ENABLE);
    /* Enable ADC clocks */
    RCC_EnableAHBPeriphClk(RCC_AHB_PERIPH_ADC, ENABLE);

    /* RCC_ADCHCLK_DIV16*/
    ADC_ConfigClk(ADC_CTRL3_CKMOD_AHB, RCC_ADCHCLK_DIV16);
    RCC_ConfigAdc1mClk(RCC_ADC1MCLK_SRC_HSI, RCC_ADC1MCLK_DIV16);  //selsect HSE as RCC ADC1M CLK Source		
}


void adc_temp(void)
{

    RCC_Configuration_temp();
    Reference_Voltage_Switch(ADC_REFENCE_Volt_VREF); // 降低功耗
    
    ADC_DeInit(ADC);
    /* ADC1 configuration ------------------------------------------------------*/
    ADC_InitStructure.MultiChEn      = DISABLE;
    ADC_InitStructure.ContinueConvEn = DISABLE;
    ADC_InitStructure.ExtTrigSelect  = ADC_EXT_TRIGCONV_NONE;
    ADC_InitStructure.DatAlign       = ADC_DAT_ALIGN_R;
    ADC_InitStructure.ChsNumber      = 1;
    ADC_Init(ADC, &ADC_InitStructure);
    /* ADC1 enable temperature  */
    ADC_EnableTempSensorVrefint( ENABLE);
    
    /* ADC1 regular ADC_CH_TEMP_SENSOR configuration */
    ADC_ConfigRegularChannel(ADC, ADC_CH_TEMP_SENSOR, 1, ADC_SAMP_TIME_239CYCLES5);
    /* Enable ADC DMA */
    // ADC_EnableDMA(ADC, ENABLE);

    /* Enable ADC */
    ADC_Enable(ADC, ENABLE);
    /* Check ADC Ready */
    while(ADC_GetFlagStatusNew(ADC,ADC_FLAG_RDY) == RESET)
        ;
    /* Start ADC1 calibration */
    ADC_StartCalibration(ADC);
    /* Check the end of ADC1 calibration */
    while (ADC_GetCalibrationStatus(ADC))
        ;

    /* Start ADC1 Software Conversion */
    ADC_EnableSoftwareStartConv(ADC, ENABLE);
    
	V30 = *(__IO uint32_t*)((uint32_t)0x1FFFF7D0);

        __IO uint16_t  dat;
    // ADC_ConfigRegularChannel(ADC, ADC_Channel, 1, ADC_SAMP_TIME_55CYCLES5);
    /* Start ADC Software Conversion */
    // ADC_EnableSoftwareStartConv(ADC,ENABLE);
    while(ADC_GetFlagStatus(ADC,ADC_FLAG_ENDC)==0){
    }
    ADC_ClearFlag(ADC,ADC_FLAG_ENDC);
    ADC_ClearFlag(ADC,ADC_FLAG_STR);
    dat=ADC_GetDat(ADC);
#if TEMP_RANGE
    dat -= 142;
#else
    if (dat > 142)
    {
        dat -= 142;
    }
#endif
    
    Temperate=((V30+Vc0-dat)*3.3/4095)/AVG_SLOPE+30.0f-Tc1;
    Temperate*=10;

    ADC_DeInit(ADC);
}

uint16_t Temperate_buff;
// #define ABS(x) ((x) < 0 ? -(x) : (x))

uint16_t get_adc_temp()
{
    // uint16_t Temperate_temp = Temperate;
    // // uint16_t up = Temperate_buff - Temperate_temp;
    // // if(up > 2 && up< 200)
    // // {

    // // }
    // if(Temperate_buff-Temperate_temp ==2)
    // {
    //     Temperate_buff --;
    // }
    // else if(Temperate_temp-Temperate_buff ==2)
    // {
    //     Temperate_buff ++;
    // }
    // else
    // {
    //     Temperate_buff = Temperate_temp;
    // }

    return Temperate;
}


// /*****************  获取芯片温度   ***********************/

// /*Vc0 is the ADC compensation value*/
// #define Vc0        0    //X
// /*Tc1 is the temprature compensation value*/
// #define Tc1        1.5f
// /*V30 is the voltage value at 30 degree Celsius by factory default*/ 
// uint16_t  V30 = 0; 
// uint16_t  ADvalue = 0;
// uint32_t  temp = 0;
// #define AVG_SLOPE  0.004f
// float Temperate;
// void adc_temp(void)
// {
// 	V30 = *(__IO uint32_t*)((uint32_t)0x1FFFF7D0);
// 	float TempAdVal;
// 	ADC_EnableSoftwareStartConv(ADC,ENABLE);
// 	TempAdVal = ADC_GetDat(ADC);
//     Temperate=((V30+Vc0-TempAdVal)*3.3/4095)/AVG_SLOPE+30.0f-Tc1;
// }

// /**************************************************/


/**************************************************/

// /*Vc0 is the ADC compensation value*/
// #define Vc0        0    //X
// /*Tc1 is the temprature compensation value*/
// #define Tc1        1.5f
// /*V30 is the voltage value at 30 degree Celsius by factory default*/ 
// uint16_t  V30 = 0; 
// uint16_t  ADvalue = 0;
// uint32_t  temp = 0;

// /*xx mv per degree Celsius  by datasheet define*/
// #define AVG_SLOPE  0.004f
// __IO float TempValue;

// float TempCal(uint16_t TempAdVal)
// {
//     float Temperate;
// 	V30 = *(__IO uint32_t*)((uint32_t)0x1FFFF7D0);
//     /* Get the temperature inside the chip */
//     Temperate=((V30+Vc0-TempAdVal)*3.3/4095)/AVG_SLOPE+30.0f-Tc1;
//     return Temperate;
// }


void adc_test(void)
{
    get_adc_voltage();
    // get_case_charge_current();
    get_case_boost_voltage();
}
