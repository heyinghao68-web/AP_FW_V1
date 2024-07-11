#ifndef __APP_FLASH_H__
#define __APP_FLASH_H__

#include "n32l40x.h"

// 使用flash 35312-40000--0x9C40
// 				+ 0x4000 = 0xDC40
// 					        使用 E000
#define FLASH_WRITE_START_ADDR (0x800E000)

//简化，对齐32位
typedef struct {
    uint32_t ver;
    uint32_t adc_cali;
    uint32_t check;
} flash_data_t;


extern flash_data_t flash_data;

void flash_save(void);
void flash_read(void);
#endif

