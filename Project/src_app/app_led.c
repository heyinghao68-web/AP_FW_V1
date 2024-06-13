
#include "app_includes.h"

typedef enum
{
    LED_MODE_BLINK,
    LED_MODE_NOR_ON,
    LED_MODE_PAIR_PREPARE_ON,
    LED_MODE_PAIR_BLINK,
    LED_MODE_OFF,
} led_mode_t;

typedef enum
{
    LED_STATE_NORMAL,
    LED_STATE_PAIR,
} led_state_t;


typedef struct
{
    led_mode_t mode;
    led_state_t state;
}led_t;
led_t led;

uint32_t _timer_250ms;
uint32_t _timer_1s;//秒计时
uint16_t led_on_sec;//亮灯时间



#if  DEBUG_STATE
void _debug_led_mode(led_mode_t mode, uint8_t _time_sec)
{
    static led_mode_t _mode_old = -1;
    const char *_s[] = {
    "LED_MODE_BLINK",
    "LED_MODE_NOR_ON",
    "LED_MODE_PAIR_PREPARE_ON",
    "LED_MODE_PAIR_BLINK",
    "LED_MODE_OFF",
    };
    if(_mode_old != led.mode)
    {
        DEBUG_LOG("\n[led mode:%s sec:%d]\n",  _s[mode], _time_sec);
        _mode_old = led.mode;
    }
}
#else
#define  _debug_led_mode(x,y)
#endif

void _led_set_mode(led_mode_t _mode, uint8_t _time_sec)
{
    led.mode = _mode;
    _timer_250ms = 0;
    _timer_1s = 0;
    led_on_sec = _time_sec;
    
}

typedef enum
{
    COLOR_OFF,
    COLOR_R,
    COLOR_G,
    COLOR_B,
    COLOR_WHITE,
}led_color_t;


void led_on(led_color_t _color)
{
    switch (_color)
    {
    case COLOR_R:
        gpio_on(LED_RED_PORT, LED_RED_PIN);
        gpio_off(LED_BLUE_PORT, LED_BLUE_PIN);
        gpio_off(LED_GREEN_PORT, LED_GREEN_PIN);
        break;
    case COLOR_G:
        gpio_off(LED_RED_PORT, LED_RED_PIN);
        gpio_off(LED_BLUE_PORT, LED_BLUE_PIN);
        gpio_on(LED_GREEN_PORT, LED_GREEN_PIN);
        break;
    case COLOR_B:
        gpio_off(LED_RED_PORT, LED_RED_PIN);
        gpio_on(LED_BLUE_PORT, LED_BLUE_PIN);
        gpio_off(LED_GREEN_PORT, LED_GREEN_PIN);
        break;
    case COLOR_WHITE:
        gpio_on(LED_RED_PORT, LED_RED_PIN);
        gpio_on(LED_BLUE_PORT, LED_BLUE_PIN);
        gpio_on(LED_GREEN_PORT, LED_GREEN_PIN);
        break;
    case COLOR_OFF:
        gpio_off(LED_RED_PORT, LED_RED_PIN);
        gpio_off(LED_BLUE_PORT, LED_BLUE_PIN);
        gpio_off(LED_GREEN_PORT, LED_GREEN_PIN);
        break;
    }
}

void led_on_case_bat_level()
{
    switch (get_case_bat_level())
    {
    case BAT_FULL:
        led_on(COLOR_G);          
        break;
    
    case BAT_NORMAL:
        led_on(COLOR_B);          
        break;

    case BAT_LOW:
    case BAT_EMPTY:
        led_on(COLOR_R);          
        break;
    }
}

void _led_mode_update()
{         
    _debug_led_mode(led.mode, led_on_sec);
    switch (led.mode)
    {
    case LED_MODE_NOR_ON:
        led_on_case_bat_level();
        break;
    case LED_MODE_PAIR_PREPARE_ON:
        led_on(COLOR_WHITE);
        break;
    case LED_MODE_PAIR_BLINK:
        if(_timer_1s % 2 == 0)
            led_on(COLOR_WHITE);
        else
            led_on(COLOR_OFF);
        break;
    }

    if(_timer_1s >= led_on_sec)
    {
        led.mode = LED_MODE_OFF;
    }

    if(led.mode == LED_MODE_OFF)
    {
        led_on(COLOR_OFF);          
    }
}

//led 状态机
void led_state_handle(app_event_t _event)
{
    if(is_case_open())
    {
        if(_event.key == KEY_EVENT_SHORT_PRESS)
        {
            _led_set_mode(LED_MODE_NOR_ON, 3);
        }
        else if(_event.key == KEY_EVENT_PAIRE_PREPARE)
        {
            _led_set_mode(LED_MODE_PAIR_PREPARE_ON, 3);
        }
        else if(_event.key == KEY_EVENT_PAIRE)
        {
            _led_set_mode(LED_MODE_PAIR_BLINK, 10);
            // led.state = LED_STATE_PAIR;
        }
    }
    else
    {

    }

    _led_mode_update();

    if(_event.rtc_timer_event)
    {
        _timer_250ms ++;
        if(_timer_250ms >= 4)
        {
           _timer_250ms = 0; 
           _timer_1s ++; 
        }
    }
}


