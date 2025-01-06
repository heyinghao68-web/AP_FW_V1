#include "app_includes.h"



//-----------------------------------------------------
// flash




flash_data_t flash_data;

uint8_t flash_len = sizeof(flash_data)/4;


void flash_data_init()
{
    flash_data.ver = 1;
    flash_data.mode = is_cp_mode();//默认
    flash_data.soc = 0;
    flash_data.full = DEFAULT_FULL_VALUE;
    flash_data.sn_1 = 0;
    flash_data.sn_2 = 0;
    flash_data.sn_3 = 0;
    // flash_data.sn_4 = 0;
    // flash_data.sn_5 = 0;
    flash_data.case_flag = 0;
}

uint32_t get_check(uint32_t *_data, uint8_t len)
{
    // uint32_t chk = CRC32_CalcBufCrc(_data, len);
    uint32_t chk = 0x12345678;
    for (uint8_t i = 0; i < len; i++)
    {
        chk ^= _data[i];
    }
    return chk;
}


void _debug_flash()
{
    DEBUG_LOG("[ver:%d]\n", flash_data.ver);
    DEBUG_LOG("[mode:%d]\n", flash_data.mode);
    DEBUG_LOG("[soc:%d]\n", flash_data.soc);
    DEBUG_LOG("[full:%d]\n", flash_data.full);
#if SAVE_SN_ALONE
#else
    DEBUG_LOG("[sn_1:%08x]\n", flash_data.sn_1);
    DEBUG_LOG("[sn_2:%08x]\n", flash_data.sn_2);
    DEBUG_LOG("[sn_3:%08x]\n", flash_data.sn_3);
    DEBUG_LOG("[sn_4:%08x]\n", flash_data.sn_4);
    DEBUG_LOG("[sn_5:%08x]\n", flash_data.sn_5);
#endif
    DEBUG_LOG("[case_flag:%x]\n", flash_data.case_flag);
}

void flash_erase()
{
    if(FLASH_HSICLOCK_DISABLE == FLASH_ClockInit())
    {
        DEBUG_LOG("[FLASH_ClockInit]\n");
        return;
    }

    FLASH_Unlock();

    if (FLASH_COMPL != FLASH_EraseOnePage(FLASH_WRITE_START_ADDR))
    {
        DEBUG_LOG("[FLASH ERASE ERR]\n");
        return;
    }
    FLASH_Lock();
}

void flash_save(void)
{
    uint32_t i = 0;

    uint32_t *_data = &(flash_data.ver);
    flash_data.check = get_check(_data, flash_len-1);
    uint8_t len = flash_len;
    
    if(FLASH_HSICLOCK_DISABLE == FLASH_ClockInit())
    {
        DEBUG_LOG("[FLASH_ClockInit]\n");
        return;
    }

    FLASH_Unlock();

    if (FLASH_COMPL != FLASH_EraseOnePage(FLASH_WRITE_START_ADDR))
    {
        DEBUG_LOG("[FLASH ERASE ERR]\n");
        return;
    }


    for (i = 0; i < len; i ++)
    {
        if (FLASH_COMPL != FLASH_ProgramWord(FLASH_WRITE_START_ADDR + i*4, _data[i]))
        {
            DEBUG_LOG("[FLASH WARITE ERR]\n");
            return;
        }
    }

    FLASH_Lock();
    _debug_flash();
    DEBUG_LOG("[flash write ok]\n");
}



#define FLASH_READ(num) (*(__IO uint32_t *)(FLASH_WRITE_START_ADDR + num))
uint8_t flash_read(void)
{
    flash_data_t flash_data_read;
    uint32_t _data[10];
    uint8_t len = flash_len;
    uint32_t i = 0;

    for (i = 0; i < len; i ++)
    {
        _data[i] = FLASH_READ(i*4);
    }
    uint32_t chk = get_check(_data, flash_len-1);

    if(chk == _data[flash_len-1])
    {
        flash_data.ver = _data[0];
        flash_data.mode = _data[1];
        flash_data.soc = _data[2];
        flash_data.full = _data[3];
        flash_data.sn_1 = _data[4];
        flash_data.sn_2 = _data[5];
        flash_data.sn_3 = _data[6];
        flash_data.sn_4 = _data[7];
        flash_data.sn_5 = _data[8];
        flash_data.case_flag = _data[9];
        // _debug_flash();
        // DEBUG_LOG("[flash read ok]\n");
        return 0;
    }
    else
    {
        // DEBUG_LOG("[flash chk err]\n");
        flash_data_init();
        // flash_save();
        return 1;
    }
}

#if SAVE_SN_ALONE
flash_data_t flash_data_1;
uint8_t flash_len_1 = sizeof(flash_data_1)/4;
void flash_data_init_1()
{
    // flash_data_1.ver = 1;
    // flash_data_1.mode = is_cp_mode();//默认
    // flash_data_1.soc = 0;
    // flash_data_1.full = DEFAULT_FULL_VALUE;
    flash_data_1.sn_1 = 0;
    flash_data_1.sn_2 = 0;
    flash_data_1.sn_3 = 0;
    // flash_data_1.sn_4 = 0;
    // flash_data_1.sn_5 = 0;
    // flash_data_1.case_flag = 0;
}

void _debug_flash_1()
{
    // DEBUG_LOG("[ver:%d]\n", flash_data_1.ver);
    // DEBUG_LOG("[mode:%d]\n", flash_data_1.mode);
    // DEBUG_LOG("[soc:%d]\n", flash_data_1.soc);
    // DEBUG_LOG("[full:%d]\n", flash_data_1.full);
    DEBUG_LOG("[sn_1:%08x]\n", flash_data_1.sn_1);
    DEBUG_LOG("[sn_2:%08x]\n", flash_data_1.sn_2);
    DEBUG_LOG("[sn_3:%08x]\n", flash_data_1.sn_3);
    DEBUG_LOG("[sn_4:%08x]\n", flash_data_1.sn_4);
    DEBUG_LOG("[sn_5:%08x]\n", flash_data_1.sn_5);
    // DEBUG_LOG("[case_flag:%x]\n", flash_data_1.case_flag);
}
void flash_save_1(void)
{
    uint32_t i = 0;

    uint32_t *_data = &(flash_data_1.ver);
    flash_data_1.check = get_check(_data, flash_len_1-1);
    uint8_t len = flash_len_1;
    
    if(FLASH_HSICLOCK_DISABLE == FLASH_ClockInit())
    {
        DEBUG_LOG("[FLASH_ClockInit-1]\n");
        return;
    }

    FLASH_Unlock();

    if (FLASH_COMPL != FLASH_EraseOnePage(FLASH_WRITE_1_START_ADDR))
    {
        DEBUG_LOG("[FLASH ERASE ERR-1]\n");
        return;
    }


    for (i = 0; i < len; i ++)
    {
        if (FLASH_COMPL != FLASH_ProgramWord(FLASH_WRITE_1_START_ADDR + i*4, _data[i]))
        {
            DEBUG_LOG("[FLASH WARITE ERR-1]\n");
            return;
        }
    }

    FLASH_Lock();
    _debug_flash_1();
    DEBUG_LOG("[flash write ok-1]\n");
}

#define FLASH_READ_1(num) (*(__IO uint32_t *)(FLASH_WRITE_1_START_ADDR + num))
uint8_t flash_read_1(void)
{
    flash_data_t flash_data_read;
    uint32_t _data[10];
    uint8_t len = flash_len_1;
    uint32_t i = 0;

    for (i = 0; i < len; i ++)
    {
        _data[i] = FLASH_READ_1(i*4);
    }
    uint32_t chk = get_check(_data, flash_len_1-1);

    if(chk == _data[flash_len_1-1])
    {
        // flash_data.ver = _data[0];
        // flash_data.mode = _data[1];
        // flash_data.soc = _data[2];
        // flash_data.full = _data[3];
        flash_data_1.sn_1 = _data[4];
        flash_data_1.sn_2 = _data[5];
        flash_data_1.sn_3 = _data[6];
        flash_data_1.sn_4 = _data[7];
        flash_data_1.sn_5 = _data[8];
        // flash_data.case_flag = _data[9];
        // _debug_flash();
        // DEBUG_LOG("[flash read ok]\n");
        return 0;
    }
    else
    {
        // DEBUG_LOG("[flash chk err]\n");
        flash_data_init_1();
        // flash_save();
        return 1;
    }
}
#endif

// void flash_test()
// {
//     DEBUG_LOG("[flash cerase]\n");
//     flash_erase();
//     DEBUG_LOG("[flash read]\n");
//     flash_read();
//     flash_read();

//     flash_data.ver = 0x11223344;
//     flash_data.mode = 0x55667788;
//     DEBUG_LOG("[flash save]\n");
//     flash_save();
// }


void save_case_flag(uint32_t flag)
{
    flash_data.case_flag = flag;
    flash_save();
}

uint32_t get_case_flag(uint8_t *flag)
{
    return flash_data.case_flag;
}


void save_soc(uint8_t soc)
{
    static uint8_t soc_old = 0;
    if(soc != soc_old)
    {
        soc_old = soc;
        flash_data.soc = soc;
        flash_save();
    }
}


uint8_t get_soc(void)
{
    return flash_data.soc;
}

void save_full(uint16_t full)
{
    flash_data.full = full;
    flash_save();
}


uint16_t get_full(void)
{
    return flash_data.full;
}

void flash_save_cp_mode(uint8_t mode)
{
    flash_data.mode = mode;
    flash_save();
}

uint8_t flash_get_cp_mode(void)
{
    return flash_data.mode;
}


uint32_t bytes_to_int(uint8_t *p)
{
    return (p[0] << 24) + (p[1] << 16) + (p[2] << 8) + (p[3]);
}


#if SAVE_SN_ALONE
void flash_save_sn(uint8_t *sn)
{
    // flash_data.sn_1 = bytes_to_int(sn);
    // flash_data.sn_2 = bytes_to_int(sn+4);
    // flash_data.sn_3 = bytes_to_int(sn+8);
    // flash_data.sn_4 = bytes_to_int(sn+12);
    // flash_data.sn_5 = bytes_to_int(sn+16);

    flash_data_1.sn_1 = (sn[0] << 24) + (sn[1] << 16) + (sn[2] << 8) + (sn[3]);
    flash_data_1.sn_2 = (sn[4] << 24) + (sn[5] << 16) + (sn[6] << 8) + (sn[7]);
    flash_data_1.sn_3 = (sn[8] << 24) + (sn[9] << 16) + (sn[10] << 8) + (sn[11]);
    flash_data_1.sn_4 = (sn[12] << 24) + (sn[13] << 16) + (sn[14] << 8) + (sn[15]);
    flash_data_1.sn_5 = (sn[16] << 24) + (sn[17] << 16) + (sn[18] << 8) + (sn[19]);
    flash_save_1();
}

uint8_t flash_get_sn(uint8_t *sn_temp)
{
    if(flash_data_1.sn_1 != 0 && flash_data_1.sn_2 != 0 && flash_data_1.sn_3 != 0 )
    {
        sn_temp[0] = flash_data_1.sn_1>>24;
        sn_temp[1] = flash_data_1.sn_1>>16;
        sn_temp[2] = flash_data_1.sn_1>>8;
        sn_temp[3] = flash_data_1.sn_1;

        sn_temp[4] = flash_data_1.sn_2 >> 24;
        sn_temp[5] = flash_data_1.sn_2 >> 16;
        sn_temp[6] = flash_data_1.sn_2 >> 8;
        sn_temp[7] = flash_data_1.sn_2;

        sn_temp[8] = flash_data_1.sn_3 >> 24;
        sn_temp[9] = flash_data_1.sn_3 >> 16;
        sn_temp[10] = flash_data_1.sn_3 >> 8;
        sn_temp[11] = flash_data_1.sn_3;

        sn_temp[12] = flash_data_1.sn_4 >> 24;
        sn_temp[13] = flash_data_1.sn_4 >> 16;
        sn_temp[14] = flash_data_1.sn_4 >> 8;
        sn_temp[15] = flash_data_1.sn_4;
        sn_temp[16] = flash_data_1.sn_5 >> 24;
        sn_temp[17] = flash_data_1.sn_5 >> 16;
        sn_temp[18] = flash_data_1.sn_5 >> 8;
        sn_temp[19] = flash_data_1.sn_5;
        return 1;
    }
    else
    {
        return 0;
    }
}

#else
void flash_save_sn(uint8_t *sn)
{
    // flash_data.sn_1 = bytes_to_int(sn);
    // flash_data.sn_2 = bytes_to_int(sn+4);
    // flash_data.sn_3 = bytes_to_int(sn+8);
    // flash_data.sn_4 = bytes_to_int(sn+12);
    // flash_data.sn_5 = bytes_to_int(sn+16);

    flash_data.sn_1 = (sn[0] << 24) + (sn[1] << 16) + (sn[2] << 8) + (sn[3]);
    flash_data.sn_2 = (sn[4] << 24) + (sn[5] << 16) + (sn[6] << 8) + (sn[7]);
    flash_data.sn_3 = (sn[8] << 24) + (sn[9] << 16) + (sn[10] << 8) + (sn[11]);
    flash_data.sn_4 = (sn[12] << 24) + (sn[13] << 16) + (sn[14] << 8) + (sn[15]);
    flash_data.sn_5 = (sn[16] << 24) + (sn[17] << 16) + (sn[18] << 8) + (sn[19]);
    flash_save();
}

uint8_t flash_get_sn(uint8_t *sn_temp)
{
    if(flash_data.sn_1 != 0 && flash_data.sn_2 != 0 && flash_data.sn_3 != 0)
    {
        sn_temp[0] = flash_data.sn_1>>24;
        sn_temp[1] = flash_data.sn_1>>16;
        sn_temp[2] = flash_data.sn_1>>8;
        sn_temp[3] = flash_data.sn_1;

        sn_temp[4] = flash_data.sn_2 >> 24;
        sn_temp[5] = flash_data.sn_2 >> 16;
        sn_temp[6] = flash_data.sn_2 >> 8;
        sn_temp[7] = flash_data.sn_2;

        sn_temp[8] = flash_data.sn_3 >> 24;
        sn_temp[9] = flash_data.sn_3 >> 16;
        sn_temp[10] = flash_data.sn_3 >> 8;
        sn_temp[11] = flash_data.sn_3;

        sn_temp[12] = flash_data.sn_4 >> 24;
        sn_temp[13] = flash_data.sn_4 >> 16;
        sn_temp[14] = flash_data.sn_4 >> 8;
        sn_temp[15] = flash_data.sn_4;

        sn_temp[16] = flash_data.sn_5 >> 24;
        sn_temp[17] = flash_data.sn_5 >> 16;
        sn_temp[18] = flash_data.sn_5 >> 8;
        sn_temp[19] = flash_data.sn_5;
        return 1;
    }
    else
    {
        return 0;
    }
}
#endif
