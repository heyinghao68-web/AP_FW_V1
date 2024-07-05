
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
    
#if USE_NEW_BORAD
    GPIO_InitStructure.Pin       = AD_RIGHT_DET_DIV_PIN;    //
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Analog;
    GPIO_InitPeripheral(AD_RIGHT_DET_DIV_PORT, &GPIO_InitStructure);
    
    GPIO_InitStructure.Pin       = AD_LEFT_DET_DIV_PIN;    //
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Analog;
    GPIO_InitPeripheral(AD_LEFT_DET_DIV_PORT, &GPIO_InitStructure);
#endif
    GPIO_InitStructure.Pin       = AD_BOOST_DIV_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Analog;
    GPIO_InitPeripheral(AD_BOOST_DIV_PORT, &GPIO_InitStructure);
}

void adc_deinit(void)
{
    ADC_DeInit(ADC);
}

void adc_init(void)
{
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

    uint8_t percent = 0;
    uint16_t adc_vol=0;
    uint16_t bat_vol=0;
    __IO uint16_t ADCConvertedValue;

    set_ad_battery_div_en(1);
	ADCConvertedValue = ADC_GetData(ADC_CH_AD_BATTERY_DIV);
    set_ad_battery_div_en(0);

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
	percent = bat_vol/100;

	// case_status.bat.vol = bat_vol;
	// case_status.bat.soc = percent;

	// printf("get_bat_percent, AdcValue:%d, bat_vol: %d, percent: %d.\n", adc_vol, bat_vol, percent);

    // {
    //     static uint8_t _per = 0;
    //     if(_per != percent)
    //     {
    //         _per = percent;
    //     }
    // }

    // printf("[percent:%d]", percent);
    set_case_bat_level(percent);
    
    return percent;
}

uint16_t get_case_charge_current(void)
{
    __IO uint16_t ADCConvertedValue;
    uint16_t bat_voltage;
    ADCConvertedValue = ADC_GetData(ADC_CH_1_PA0);
    
    bat_voltage = ((ADCConvertedValue*2048)/0xfff);//ref=VREFBUF_OUT 2.048
    return bat_voltage;//unit 1200 mV
}

uint16_t get_case_boost_voltage(void)
{
    __IO uint16_t ADCConvertedValue;
    uint16_t bat_voltage;
    // ADCConvertedValue = ADC_GetData(ADC_CH_3_PA2); 
    ADCConvertedValue = ADC_GetData(ADC_CH_AD_BOOST_DIV); 
    
#ifdef USED_VOLT_VREFBUFF  
    //bat_voltage = ((ADCConvertedValue*2048)/0xfff);//ref=VREFBUF_OUT 2.048
    ///voltage = value/0xfff*2.048*130/30 = 2.17*value (ImV);
    bat_voltage = ADCConvertedValue*2.17;
#else
    ///value/0xfff*3.3*130/30 = 
    bat_voltage = ADCConvertedValue * 3.49;
#endif
    printf("get_case_boost_voltage, AdcValue:%d, boost_voltage:%d.\n", ADCConvertedValue, bat_voltage);
    return bat_voltage;
}

// uint16_t get_case_adc_voltage(void)
// {
//     get_bat_percent();
// }

// uint16_t get_case_bat_vol(void)
// {
//     uint16_t adc_vol=0;
//     uint16_t bat_vol=0;
//     __IO uint16_t ADCConvertedValue;
//     ADCConvertedValue = ADC_GetData(ADC_CH_2_PA1);
//     adc_vol = ADCConvertedValue;
// #ifdef USED_VOLT_VREFBUFF
//     //bat_vol = adc_vol*2.048/0xfff*1375/375 = 0.00179*adc_vol= 1.83*adc_vol(mV);
//     //bat_vol = adc_vol*2.048/0xfff*1360/360 = 1.89*adv_vol;
//     bat_vol = adc_vol * 1.89; //mV
// #else
//     //bat_vol = adc_vol*3.3/0xfff*1375/375 = 2.95*adc_vol(mV);
//     //bat_vol = adc_vol*3.3/0xfff*1360/360 = 3.04*adc_vol(mV);
//     bat_vol = adc_vol * 3.04;
// #endif
//     case_status.bat.vol = bat_vol;

//     return bat_vol;
// }


// void get_case_bat_level(void)
// {
//     get_case_adc_voltage();
//     if(case_status.bat.vol <= CASE_BAT_EMPTY)
//         case_status.bat.level = BAT_EMPTY;
//     else if(case_status.bat.vol <= CASE_BAT_LOW)
//         case_status.bat.level = BAT_LOW;
//     else if(case_status.bat.vol <= CASE_BAT_NORMAL)
//         case_status.bat.level = BAT_NORMAL;
//     else
//         case_status.bat.level = BAT_FULL;
// }



// uint16_t get_right_det_adc_value(void)
// {
//     __IO uint16_t ADCConvertedValue;
    
//     // gpio_off(BOOST_EN_PORT,BOOST_EN_PIN);       //BOOST 5V,关闭
//     // gpio_on(LED_BLUE_PORT,LED_GREEN_PIN);       //给ADC检测供电,开发板临时用PB13 
//     // delay_10us(1);
//     ADCConvertedValue = ADC_GetData(ADC_CH_7_PA6);
//     printf("right det ADC:%d.\n", ADCConvertedValue);
//     return ADCConvertedValue;
// }

// uint16_t get_left_det_adc_value(void)
// {
//     __IO uint16_t ADCConvertedValue;

//     // gpio_off(BOOST_EN_PORT,BOOST_EN_PIN);       //BOOST 5V,关闭
//     // gpio_on(LED_BLUE_PORT,LED_GREEN_PIN);       //给ADC检测供电,开发板临时用PB13
//     // delay_10us(1);
//     ADCConvertedValue = ADC_GetData(ADC_CH_8_PA7);
//     printf("left det ADC:%d.\n", ADCConvertedValue);
//     return ADCConvertedValue;
// }


// uint8_t update_bud_in_box(uint8_t bud_id)
// {
//     __IO uint16_t ADCConvertedValue;
//     uint8_t _state = 0;
//     set_boost_en(bud_id, 0);
//     set_io_cricket(bud_id, 1);
//     if (bud_id == BUD_ID_LFET)
//         ADCConvertedValue = ADC_GetData(ADC_CH_AD_LEFT_DET_DIV);
//     else
//         ADCConvertedValue = ADC_GetData(ADC_CH_AD_RIGHT_DET_DIV);
//     _state = ((get_right_det_adc_value() > AD_BUDS_DET_VALUE) ? (0) : (1));
//     return _state ;
// }




// //0---不在盒，1---在盒
// uint8_t ad_right_bud_det(void)
// {
//     return ((get_right_det_adc_value() > AD_BUDS_DET_VALUE) ? (0) : (1));
// }

// uint8_t ad_left_bud_det(void)
// {
//     return ((get_left_det_adc_value() > AD_BUDS_DET_VALUE) ? (0) : (1));
// }


void adc_test(void)
{
    get_adc_voltage();
    get_case_charge_current();
    get_case_boost_voltage();
}
