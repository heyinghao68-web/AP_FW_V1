#include "app_comm.h"


#define DEBUG_CMD_HEAD1             0xFF
#define DEBUG_CMD_HEAD2             0xA5
// #define DEBUG_CMD_R                 0x01
// #define DEBUG_CMD_W                 0x02
#define DEBUG_CMD_RSP               0x03
#define DEBUG_REPLY_OK              0x00
#define DEBUG_REPLY_ERR             0x01
#define DEBUG_UART_TEST_ON          0x01
#define DEBUG_UART_TEST_OFF         0x00
//#define DEBUG_CMD_POS               0x05


#define DEBUG_POS_HEAD1             0x00
#define DEBUG_POS_HEAD2             0x01
#define DEBUG_POS_LEN_H             0x02
#define DEBUG_POS_LEN_L             0x03
#define DEBUG_POS_RW                0x04
#define DEBUG_POS_RES               0x05
#define DEBUG_POS_CMD               0x06
#define DEBUG_POS_DATA0             0x07
#define DEBUG_POS_DATA1             0x08
#define DEBUG_POS_DATA2             0x09
#define DEBUG_POS_DATA3             0x0A

#define DEBUG_RX_BUFFER_SIZE        100
#define DEBUG_RX_HEAD_BUFFER_LEN    8   //4~(tota_len-1) 实测自收发不丢数据，其他丢失

#define DEBUG_TEST_CMD_ONOFF        0x81
#define DEBUG_TEST_CP_MODE_ONOFF    0x82
#define DEBUG_BOOST_VOL             0x01
#define DEBUG_CASE_BAT_VOL          0x02
#define DEBUG_CASE_SOC              0x03
#define DEBUG_CHARGE_STATUS         0x04
#define DEBUG_CHG_PG_STATUS         0x05
#define DEBUG_WIRELESS_CHG_STATUS   0x06
#define DEBUG_BUDS_POSITION         0x07
#define DEBUG_SW_VERSION            0x08
#define DEBUG_BUDS_COMM             0x09
#define DEBUG_KEY_STATUS            0x0A
#define DEBUG_LID_STATUS            0x0B
#define DEBUG_SET_LED_R             0x0C
#define DEBUG_SET_LED_G             0x0D
#define DEBUG_SET_LED_B             0x0E
#define DEBUG_SET_RGB_ONOFF         0x0F
#define DEBUG_LDO_ONOFF             0x10
#define DEBUG_BOOST_ONOFF           0x11
#define DEBUG_BUD_SELECT            0x12
#define DEBUG_SLEEP_MODE            0x13
#define DEBUG_SW_RESET              0x14
#define DEBUG_FAULT_STATUS          0x15
#define DEBUG_BUDS_COMM01           0x16    //耳机通讯
#define DEBUG_BUDS_CAP              0x17
#define DEBUG_BUDS_CHG              0x18    //充电状态

uint8_t is_factory_running = 0;

uint8_t debug_fw_version[3] ;
uint8_t is_factory_state(void)
{
    return is_factory_running;
}

uint8_t is_cmd_running = 0;

void set_cmd_state(void)
{
    is_cmd_running = 1;
}

uint8_t is_cmd_state(void)
{
    return is_cmd_running;
}

void factory_mode_handle(void)
{
    uint16_t rx_len;
    uint8_t buffer_uart_debug_rx[32];
    uint8_t buffer_uart_debug_tx[32];

    if (is_case_power_supply() == 0)
    {
        is_cmd_running = 0;
        is_factory_running = 0;
        return;
    }

    if (is_cmd_running || is_factory_running)
        rx_len = uart_debug_receive_timeout(buffer_uart_debug_rx, sizeof(buffer_uart_debug_rx), 8);//延时影响主程序速度
    else
        rx_len = uart_debug_receive_timeout(buffer_uart_debug_rx, sizeof(buffer_uart_debug_rx), 0);
        
    if(rx_len)
    {
        if (buffer_uart_debug_rx[DEBUG_POS_HEAD1] != DEBUG_CMD_HEAD1 && buffer_uart_debug_rx[DEBUG_POS_HEAD2] != DEBUG_CMD_HEAD2)
        {
            cmd_handler(buffer_uart_debug_rx, rx_len);
        }
        //uart_debug_send(buffer_uart_debug_rx,rx_len);
        else if (buffer_uart_debug_rx[DEBUG_POS_HEAD1] == DEBUG_CMD_HEAD1 && buffer_uart_debug_rx[DEBUG_POS_HEAD2] == DEBUG_CMD_HEAD2)
        {
            bytes_copy(&(buffer_uart_debug_tx[0]), &(buffer_uart_debug_rx[0]), rx_len);
            if(buffer_uart_debug_rx[DEBUG_POS_CMD] == DEBUG_TEST_CMD_ONOFF)
            {
                is_factory_running = buffer_uart_debug_rx[DEBUG_POS_DATA0];
            }

            if(buffer_uart_debug_rx[DEBUG_POS_CMD] == DEBUG_TEST_CP_MODE_ONOFF)//0x82 切换cp模式
            {
                uint8_t mode_1 = buffer_uart_debug_rx[DEBUG_POS_DATA0]>0?1:0; //变成debug，不保存，复位恢复
                set_cp_mode(mode_1);
                DEBUG_LOG_EN(mode_1==0);
                if(mode_1 == 0)
                {
                    is_cmd_running = 0; // 退出
                    is_factory_running = 0;//退出，否则不能打印全？
                }
                //
                uint8_t mode = buffer_uart_debug_rx[DEBUG_POS_DATA1]>0?1:0;//变成debug，保存，复位有效
                flash_save_cp_mode(mode);//复位起效
            }

            if(is_factory_running == 1)
            {
                switch (buffer_uart_debug_rx[DEBUG_POS_CMD])
                {
//                case DEBUG_TEST_CMD_ONOFF:
//                    is_factory_running = buffer_uart_debug_rx[DEBUG_POS_DATA0];
//                    break;
                case DEBUG_BOOST_VOL:
                    // bytes_copy(&(buffer_uart_debug_tx[0]), &(buffer_uart_debug_rx[0]), DEBUG_RX_HEAD_BUFFER_LEN);
                    adc_init(); // 800ua
                    uint16ouint8_t(get_case_boost_voltage(), &buffer_uart_debug_tx[DEBUG_POS_DATA0], &buffer_uart_debug_tx[DEBUG_POS_DATA1]);
                    Reference_Voltage_Switch(ADC_REFENCE_Volt_VREF); // 降低功耗
                    adc_deinit();
                    break;
                case DEBUG_CASE_BAT_VOL:
                    adc_init(); // 800ua
                    uint16ouint8_t(get_case_bat_vol(), &buffer_uart_debug_tx[DEBUG_POS_DATA0], &buffer_uart_debug_tx[DEBUG_POS_DATA1]);
                    Reference_Voltage_Switch(ADC_REFENCE_Volt_VREF); // 降低功耗
                    adc_deinit();
                    break;
                case DEBUG_CASE_SOC:

                    adc_init(); // 800ua

                    buffer_uart_debug_tx[DEBUG_POS_DATA0] = get_case_bat_soc();
                    Reference_Voltage_Switch(ADC_REFENCE_Volt_VREF); // 降低功耗
                    adc_deinit();

                    break;
                case DEBUG_CHARGE_STATUS:
                    buffer_uart_debug_tx[DEBUG_POS_DATA0] = get_charger_state(); //

                    break;
                case DEBUG_CHG_PG_STATUS:
                    buffer_uart_debug_tx[DEBUG_POS_DATA0] = is_con_in() || is_chg_in();
                    break;
                case DEBUG_WIRELESS_CHG_STATUS:
                    buffer_uart_debug_tx[DEBUG_POS_DATA0] = get_charger_state();
                    break;
                case DEBUG_BUDS_POSITION:
                    buffer_uart_debug_tx[DEBUG_POS_DATA0] = app_bud_is_inbox(BUD_ID_LFET);
                    buffer_uart_debug_tx[DEBUG_POS_DATA1] = app_bud_is_inbox(BUD_ID_RIGHT);
                    break;
                case DEBUG_SW_VERSION:
                    uint8_t *ver = VERSION_SHOW();
                    bytes_copy(&(buffer_uart_debug_tx[0]), ver, 13);

                    // buffer_uart_debug_tx[DEBUG_POS_DATA0] = ver[0];
                    // buffer_uart_debug_tx[DEBUG_POS_DATA0] = ver[1];
                    // buffer_uart_debug_tx[DEBUG_POS_DATA2] = ver[2];
                    rx_len = 0x0a+13;
                    // total_len = 0x0B;
                    break;
                case DEBUG_KEY_STATUS:
                    buffer_uart_debug_tx[DEBUG_POS_DATA0] = is_key_press();
                    break;
                case DEBUG_LID_STATUS:
                    buffer_uart_debug_tx[DEBUG_POS_DATA0] = is_lid_open();
                    break;
                case DEBUG_SET_LED_R:
                    if (0x01 == buffer_uart_debug_rx[DEBUG_POS_DATA0]) // 打开
                        cp_mode_set(RGB_CH_R); // 白色

                    else if (0x00 == buffer_uart_debug_rx[DEBUG_POS_DATA0])
                        led_display_off(); // 

                    break;
                case DEBUG_SET_LED_G:
                    if (0x01 == buffer_uart_debug_rx[DEBUG_POS_DATA0])
                        cp_mode_set(RGB_CH_G); // 白色
                    else if (0x00 == buffer_uart_debug_rx[DEBUG_POS_DATA0])
                        led_display_off(); // 
                    break;
                case DEBUG_SET_LED_B:
                    if (0x01 == buffer_uart_debug_rx[DEBUG_POS_DATA0])
                        cp_mode_set(RGB_CH_B); // 白色
                    else if (0x00 == buffer_uart_debug_rx[DEBUG_POS_DATA0])
                        led_display_off(); // 
                    break;
                case DEBUG_SET_RGB_ONOFF:
                    break;

                case DEBUG_LDO_ONOFF:
                    if (0x01 == buffer_uart_debug_rx[DEBUG_POS_DATA0])
                        gpio_on(DEAD_CASE_L_PORT, DEAD_CASE_L_PIN);
                    else if (0x00 == buffer_uart_debug_rx[DEBUG_POS_DATA0])
                        gpio_off(DEAD_CASE_L_PORT, DEAD_CASE_L_PIN);

                    break;
                case DEBUG_BOOST_ONOFF:
                    if (0x01 == buffer_uart_debug_rx[DEBUG_POS_DATA0])
                        gpio_on(BOOST_EN_PORT, BOOST_EN_PIN);
                    else if (0x00 == buffer_uart_debug_rx[DEBUG_POS_DATA0])
                        gpio_off(BOOST_EN_PORT, BOOST_EN_PIN);

                    break;
                case DEBUG_BUD_SELECT:
                    if (0x01 == buffer_uart_debug_rx[DEBUG_POS_DATA0])
                        gpio_on(BUD_EN_LEFT_RIGHT_PORT, BUD_EN_LEFT_RIGHT_PIN); // 左右耳选择，1右
                    else if (0x00 == buffer_uart_debug_rx[DEBUG_POS_DATA0])
                        gpio_off(BUD_EN_LEFT_RIGHT_PORT, BUD_EN_LEFT_RIGHT_PIN); // 左右耳选择，0左

                    break;
                case DEBUG_SLEEP_MODE:
                    buffer_uart_debug_tx[DEBUG_POS_DATA1] = DEBUG_REPLY_OK; // ok
                    set_power_mode(POWER_MODE_SLEEP);
                    break;
                case DEBUG_SW_RESET:
                    buffer_uart_debug_tx[DEBUG_POS_DATA1] = DEBUG_REPLY_OK; // ok
                    NVIC_SystemReset();
                    break;
                case DEBUG_FAULT_STATUS:
                    break;
                case DEBUG_BUDS_COMM01:
                    app_uart_ping();
                    buffer_uart_debug_tx[DEBUG_POS_DATA0] = bud_uart_is_connect(BUD_ID_LFET);
                    buffer_uart_debug_tx[DEBUG_POS_DATA1] = bud_uart_is_connect(BUD_ID_RIGHT);
                    break;
                case DEBUG_BUDS_CAP:
                    app_uart_54();
                    buffer_uart_debug_tx[DEBUG_POS_DATA0] = bud_info[BUD_ID_LFET][BUD_INFO_LEN - 2];
                    buffer_uart_debug_tx[DEBUG_POS_DATA1] = bud_info[BUD_ID_RIGHT][BUD_INFO_LEN - 2];
                    break;
                case DEBUG_BUDS_CHG:
                    app_uart_54();
                    buffer_uart_debug_tx[DEBUG_POS_DATA0] = bud_info[BUD_ID_LFET][BUD_INFO_LEN - 1];
                    buffer_uart_debug_tx[DEBUG_POS_DATA1] = bud_info[BUD_ID_RIGHT][BUD_INFO_LEN - 1];
                    break;
                }
            }
            delay_ms(10);
            uart_debug_send(buffer_uart_debug_tx,rx_len);
        }
    }
}
