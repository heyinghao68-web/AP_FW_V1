#ifndef __APP_FLASH_H__
#define __APP_FLASH_H__

#include "n32l40x.h"

// 使用flash 35312-40000--0x9C40
// 				+ 0x4000 = 0xDC40
// 					        使用 E000
#define FLASH_WRITE_START_ADDR (0x801E000)//__at_0x0801FFF4
#define FLASH_WRITE_1_START_ADDR (0x801D000)
// #define FLASH_WRITE_START_ADDR (0x800E000)

//简化，对齐32位
typedef struct {
    uint32_t ver;
    uint32_t mode;
    uint32_t soc;
    uint32_t full;
    uint32_t sn_1;
    uint32_t sn_2;
    uint32_t sn_3;
    uint32_t sn_4;
    uint32_t sn_5;
    uint32_t case_flag;
    uint32_t check;
} flash_data_t;


extern flash_data_t flash_data;

void flash_save(void);
uint8_t flash_read(void);


void save_soc(uint8_t soc);
uint8_t get_soc(void);
#endif

