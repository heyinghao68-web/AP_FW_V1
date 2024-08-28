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