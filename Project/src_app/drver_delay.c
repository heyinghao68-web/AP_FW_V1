
#include "drver_delay.h"

#include "app_config.h"

#if USE_48MHZ_SYSCLK

// delay(100);// 14.3us
// delay(25);// 4.4us
// delay(75);// 
// delay(100);// 14.3us
// delay(10);// 1.7us
// delay(52);// 8us
// delay(46);// 6.75us
// delay(18);// 2.975us

//1-860ns  2-1080ns（200ns） 3-1260ns   10-2580ns（约每增加150ns）
void delay(__IO uint32_t nCount)
{
    for (; nCount != 0; nCount--)
        ;
}

// 
void delay_us(__IO uint32_t nCount)
{
    nCount = nCount * 5;

    for (; nCount != 0; nCount--)
        ;
}

// 
void delay_10us(uint32_t time_us)
{
    uint32_t i = 0;

    for (i = 0; i < time_us * 81; i++)
    {
    }
}

// 
void delay_ms(uint32_t time_ms)
{
    uint32_t i = 0;

    for (i = 0; i < time_ms * 8050; i++)
    {
    }
}
#else

// 1 = 475ns  10 = 1.75us 100= 14.35us
void delay(__IO uint32_t nCount)
{
    for (; nCount != 0; nCount--)
        ;
}

// us 不是很准，1us实际2us左右，10us实际14.6us左右
void delay_us(__IO uint32_t nCount)
{
    nCount = nCount * 10;

    for (; nCount != 0; nCount--)
        ;
}

// 比较准确的10us, 10us实际10.4us , 1000ms实际998.4ms
void delay_10us(uint32_t time_us)
{
    uint32_t i = 0;

    for (i = 0; i < time_us * 107; i++)
    {
    }
}

// 比较准确的1ms. 0.1%
void delay_ms(uint32_t time_ms)
{
    uint32_t i = 0;

    for (i = 0; i < time_ms * 10719; i++)
    {
    }
}
#endif
