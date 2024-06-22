
#include "app_bud_cmd.h"


void cmd_send_byte(uint8_t send_byte,GPIO_Module* GPIOx, uint16_t Pin)
{
    uint8_t i = 0;
    for(;i<8;i++)
    {
        if((send_byte>>i)&(0x01))
        {
            GPIOx->PBC = Pin;//write 0 
            delay(10);// 1.7us
            GPIOx->PBSC = Pin;// write 1
            delay(52);// 8us
        }
        else
        {
            GPIOx->PBC = Pin;//write 0 
            delay(46);// 6.75us
            GPIOx->PBSC = Pin;// write 1
            delay(18);// 2.975us
        }
    }
}

const uint8_t _74_cmd_str[] = {0x74,0x00,0x07,0x20};

void lightning_en_cmd(GPIO_Module* GPIOx, uint16_t Pin)
{
    GPIOx->PBC = Pin;//write 0 
    delay(100);// 14.3us
    GPIOx->PBSC = Pin;// write 1
    delay(25);// 4.4us
    for(uint8_t i=0;i<sizeof(_74_cmd_str);i++)
    {
        cmd_send_byte(_74_cmd_str[i],GPIOx,Pin);
        delay(75);// 
    }
    GPIOx->PBC = Pin;//write 0 
    delay(100);// 14.3us
    GPIOx->PBSC = Pin;// write 1
}
