#ifndef __DRVER_DELAY_H__
#define __DRVER_DELAY_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "n32l40x.h"

void delay(__IO uint32_t nCount);
void delay_us(__IO uint32_t nCount);
void delay_10us(uint32_t time_us);
void delay_ms(uint32_t time_ms);

#ifdef __cplusplus
}
#endif

#endif /* __H__ */

