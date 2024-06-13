#ifndef __DRVER_ADC_H__
#define __DRVER_ADC_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "n32l40x.h"

#define USED_VOLT_VREFBUFF 1


void adc_init(void);
void adc_deinit(void);
uint16_t ADC_GetData(uint8_t ADC_Channel);
uint16_t get_adc_voltage(void);
uint8_t get_bat_percent(void);
uint16_t get_case_charge_current(void);
uint16_t get_case_boost_voltage(void);
void adc_test(void);


#ifdef __cplusplus
}
#endif

#endif /* __H__ */

