#include "app_comm.h"



app_comm_event_t event;


void set_gpio(GPIO_Module *GPIOx, uint16_t Pin, uint8_t on_off)
{
    if (on_off)
        gpio_on(GPIOx, Pin);
    else
        gpio_off(GPIOx, Pin);
}

void set_boost(uint8_t on_off)
{
    set_gpio(BOOST_EN_PORT, BOOST_EN_PIN, on_off);
}

void set_boost_en(uint8_t bud_id, uint8_t on_off)
{
    if (bud_id == BUD_ID_LFET)
        set_gpio(BOOST_EN_LEFT_PORT, BOOST_EN_LEFT_PIN, on_off);
    else
        set_gpio(BOOST_EN_RIGHT_PORT, BOOST_EN_RIGHT_PIN, on_off);
}

void set_prechg(uint8_t bud_id, uint8_t on_off)
{
    if (bud_id == BUD_ID_LFET)
        set_gpio(BUD_PRECHG_LEFT_PORT, BUD_PRECHG_LEFT_PIN, on_off);
    else
        set_gpio(BUD_PRECHG_RIGHT_PORT, BUD_PRECHG_RIGHT_PIN, on_off);
}

void set_bud_en(uint8_t bud_id, uint8_t on_off)
{
    if (bud_id == BUD_ID_LFET)
        set_gpio(BUD_EN_LEFT_PORT, BUD_EN_LEFT_PIN, on_off);
    else
        set_gpio(BUD_EN_RIGHT_PORT, BUD_EN_RIGHT_PIN, on_off);
}

uint8_t get_det(uint8_t bud_id)
{
    uint8_t ret = -1;
    if (bud_id == BUD_ID_LFET)
        ret = GPIO_ReadInputDataBit(BUD_DET_RET_LEFT_PORT, BUD_DET_RET_LEFT_PIN);
    else
        ret = GPIO_ReadInputDataBit(BUD_DET_RET_RIGHT_PORT, BUD_DET_RET_RIGHT_PIN);
    return ret;
}

void set_ldo(uint8_t on_off)
{
    set_gpio(DEAD_CASE_L_PORT, DEAD_CASE_L_PIN, on_off);
}


//---------------------------

uint8_t is_key_press()
{
    return get_key() == 0;
}

uint8_t is_lid_open()
{
    return get_lid() == 1;
}



//----------------------------------
#define WAKEUP_COUNT 4//结合刷新时钟
typedef enum
{
    APP_WAKEUP_STATE_IDLE,
    APP_WAKEUP_STATE_STEP1,
    APP_WAKEUP_STATE_STEP2,
    APP_WAKEUP_STATE_STEP3,
    APP_WAKEUP_STATE_STEP4,
    // APP_WAKEUP_STATE_DONE,
} app_wakeup_state_t;

typedef struct
{
    app_wakeup_state_t _state_old;
    app_wakeup_state_t state;
    uint8_t timer_count;//不精准 可能是250/500ms
}app_bud_wakeup_t;

app_bud_wakeup_t app_bud_wakeup[2];

//时钟刷新（定时）
void app_wakeup_update_timer(uint8_t bud_id)
{
    app_bud_wakeup_t *p_bud_wakeup = &app_bud_wakeup[bud_id];
    if(p_bud_wakeup->timer_count > 0)
    {
        p_bud_wakeup->timer_count--;
    }
}

void app_wakeup_start(uint8_t bud_id)
{
    app_bud_wakeup_t *p_bud_wakeup = &app_bud_wakeup[bud_id];
    p_bud_wakeup->state = APP_WAKEUP_STATE_STEP1;
}

uint8_t app_wakeup_is_running(uint8_t bud_id)
{
    app_bud_wakeup_t *p_bud_wakeup = &app_bud_wakeup[bud_id];
    return p_bud_wakeup->state != APP_WAKEUP_STATE_IDLE;
}

void _debug_wakeup_state(uint8_t bud_id)
{
    app_bud_wakeup_t *p_bud_wakeup = &app_bud_wakeup[bud_id];
    if(p_bud_wakeup->_state_old != p_bud_wakeup->state)
    {
        DEBUG_LOG("[%s wakeup step:%d]", bud_id == BUD_ID_LFET ? "Left" : "Right", p_bud_wakeup->state);
        p_bud_wakeup->_state_old = p_bud_wakeup->state;
    }
}

//wakeup状态机（定时）
void app_wakeup_handle(uint8_t bud_id)
{
    app_bud_wakeup_t *p_bud_wakeup = &app_bud_wakeup[bud_id];

    _debug_wakeup_state(bud_id);

    switch (p_bud_wakeup->state)
    {
    case APP_WAKEUP_STATE_IDLE:
        break;

    case APP_WAKEUP_STATE_STEP1:
        set_boost_en(bud_id, 0);
        set_prechg(bud_id, 0);
        set_bud_en(bud_id, 0);
        p_bud_wakeup->timer_count = WAKEUP_COUNT;
        p_bud_wakeup->state = APP_WAKEUP_STATE_STEP2;
        break;

    case APP_WAKEUP_STATE_STEP2:
        if(p_bud_wakeup->timer_count == 0)
        {
            p_bud_wakeup->state = APP_WAKEUP_STATE_STEP3;
        }
        break;

    case APP_WAKEUP_STATE_STEP3:
        set_ldo(1);
        set_boost(1);
        set_boost_en(bud_id, 1);
        set_prechg(bud_id, 1);
        set_bud_en(bud_id, 1);

        set_prechg(bud_id, 0);//关闭prechg
        p_bud_wakeup->timer_count = WAKEUP_COUNT;
        p_bud_wakeup->state = APP_WAKEUP_STATE_STEP4;
        break;

    case APP_WAKEUP_STATE_STEP4:
        if(p_bud_wakeup->timer_count == 0)
        {
            p_bud_wakeup->state = APP_WAKEUP_STATE_IDLE;
        }
        break;

    default:
        break;
    }
}

//----------------------------------


char* hex_array_to_string(const unsigned int* hex_array, size_t length) {
    char* hex_str = malloc((length * 2) + 1); // 每个16进制数字需要2个字符，加上末尾的空字符
    if (hex_str == NULL) {
        printf("Memory allocation failed.\n");
        return NULL;
    }

    for (size_t i = 0; i < length; i++) {
        sprintf(&hex_str[i * 2], "%02X", hex_array[i]); // 格式化每个16进制数
    }
    hex_str[length * 2] = '\0'; // 添加末尾的空字符

    return hex_str;
}

