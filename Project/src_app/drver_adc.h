#ifndef __DRVER_ADC_H__
#define __DRVER_ADC_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "n32l40x.h"
#include "app_config.h"


#define CASE_BAT_EMPTY      3300
#define CASE_BAT_LOW        3600
#define CASE_BAT_NORMAL     4100
#define CASE_BAT_FULL       4200    //701540-400电池---4200mV; 黑色电池---4350

//#define AD_BUDS_DET_VALUE   3300    /// defined USED_VOLT_VREFBUFF---3300
#if OCP_6280 
// 700/3500
#if SUPPORT_P2_TEST
#define AD_BUDS_DET_VALUE 3400//3600 （出现3410-不在）// ---P2出现2900，out时候是满值4095 //左耳在，右边空（3390）//左耳空（3900），右耳在 //测试有出现在盒3516
#else
#define AD_BUDS_DET_VALUE 2000//1500 ---高仿有时候出现1780的，out时候是满值4095
#endif

#else
// 使用133K下拉后，平时1.5V，插入耳机后0.15V
#define AD_BUDS_DET_VALUE 1000 
#endif

#if LR_REVERSE
#define ADC_CH_AD_LEFT_DET_DIV      ADC_CH_8_PA7
#define ADC_CH_AD_RIGHT_DET_DIV     ADC_CH_7_PA6
#else
#define ADC_CH_AD_LEFT_DET_DIV      ADC_CH_7_PA6
#define ADC_CH_AD_RIGHT_DET_DIV     ADC_CH_8_PA7
#endif
#define ADC_CH_AD_BATTERY_DIV       ADC_CH_2_PA1
#define ADC_CH_AD_BOOST_DIV         ADC_CH_3_PA2
#define ADC_CH_AD_CHG_DIV           ADC_CH_6_PA5

#if COMP_ADC
#define ADC_CH_AD_COMP_PLUS         ADC_CH_1_PA0
#endif

#define USED_VOLT_VREFBUFF 1


void adc_init(void);
void adc_deinit(void);
uint16_t ADC_GetData(uint8_t ADC_Channel);
uint16_t get_adc_voltage(void);
uint8_t get_bat_percent(void);
// uint8_t is_get_first_bat(void);
// uint16_t get_case_charge_current(void);
uint16_t get_case_boost_voltage(void);
void adc_test(void);
uint16_t get_bud_det_adc_value(uint8_t bud_id);


#ifdef __cplusplus
}
#endif

#endif /* __H__ */

