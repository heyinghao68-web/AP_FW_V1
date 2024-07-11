
#include "app_cp_cmd_dfu_case.h"

dfu_case_manage_t dfu_case_manage;

void bytes_insert_byte(uint8_t str_old[], uint16_t *old_len, uint8_t byte_insert)
{
    uint16_t i;

    for(i = *old_len; i > 0; i--)
    {
        str_old[i] =  str_old[i - 1];
    }
    str_old[0] = byte_insert;
    *old_len += 1;
}

void bytes_encode(uint8_t pData[], uint16_t *len)
{
    uint16_t i;

    for(i = 1; i < *len; i++)
    {
        if(pData[i] == 0x7E)
        {
            pData[i] = 0x7D;
            bytes_insert_byte(&pData[i + 1], len, 0x5E);
        }
        else if(pData[i] == 0x7D)
        {
            pData[i] = 0x7D;
            bytes_insert_byte(&pData[i + 1], len, 0x5D);
        }
    }
}

uint8_t get_crc(uint8_t pData[], uint16_t len)
{
    uint8_t u8Crc;
    uint16_t i;
    uint16_t j;

    u8Crc = 0;//一个字节均为0
    for(i = 0; i < len; i++) //字节循环
    {
        u8Crc ^= pData[i];//与0异或是自己本身，取得第一个字节
        for(j = 0; j < 8; j++) //计算循环
        {
            if(u8Crc & 0x80)//判断高位是否为1
            {
                u8Crc <<= 1;//对齐与0x11D,低位补0
                u8Crc ^= 0x1D; //Autosar profile 1.原为0X11D舍弃了高位1
            }
            else
            {
                u8Crc <<= 1;//左移一位
            }
        }
    }
    u8Crc ^= 0;//与0异或是自己本身
    return u8Crc;//传回CRC
}

uint16_t byte_to_uint16_t(uint8_t *data)
{
    uint16_t temp;

    temp = (((uint16_t)data[0]) << 8) + data[1];

    return temp;
}

void uint16_t_to_byte(uint16_t num, uint8_t *data)
{
    data[0] = num >> 8;
    data[1] = num;
}

uint8_t dfu_cmd_check_sum(uint8_t *cmd, uint16_t cmd_len)
{
    uint16_t i;
    uint8_t sum = 0;

    for(i = 1; i < cmd_len - 1; i++)
    {
        sum -= cmd[i];
    }


    return sum;
}

const uint8_t _cmd_tx_bytes_00_01[] = {0x7E, 0x00, 0x02, 0x00, 0x01, 0xFD};
const uint8_t _cmd_tx_bytes_01_00[] = {0x7E, 0x00, 0x02, 0x01, 0x00, 0xFD};
const uint8_t _cmd_tx_bytes_01_01[] = {0x7E, 0x00, 0x02, 0x01, 0x01, 0xFC};
const uint8_t _cmd_tx_bytes_01_02[] = {0x7E, 0x00, 0x02, 0x01, 0x02, 0xFB};
const uint8_t _cmd_tx_bytes_01_03[] = {0x7E, 0x00, 0x02, 0x01, 0x03, 0xFA};

const uint8_t _cmd_tx_bytes_02_01[] = {0x7E, 0x00, 0x04, 0x02, 0x01, 0x00, 0x80, 0x79};
const uint8_t _cmd_tx_bytes_02_02[] = {0x7E, 0x00, 0x04, 0x02, 0x02, 0x00, 0x80, 0x78};
const uint8_t _cmd_tx_bytes_02_03[] = {0x7E, 0x00, 0x04, 0x02, 0x03, 0x00, 0x80, 0x77};

const uint8_t _cmd_tx_bytes_04_01[] = {0x7E, 0x00, 0x02, 0x04, 0x01, 0xF9};
const uint8_t _cmd_tx_bytes_04_03[] = {0x7E, 0x00, 0x02, 0x04, 0x03, 0xF7};

const uint8_t _cmd_tx_bytes_05_01[] = {0x7E, 0x00, 0x04, 0x05, 0x01, 0x00, 0x00, 0xF6};

void dfu_make_tx_str_cmd_05(uint8_t *cmd)
{
    cmd[0] = 0x7E;
    cmd[3] = dfu_case_manage.cmd1_tx;
    cmd[4] = dfu_case_manage.cmd2_tx;
    if(dfu_case_manage.cmd1_tx == _cmd_05_get_block_data)
    {
        dfu_case_manage.cmd_load_len_tx = 4;
        uint16_t_to_byte(dfu_case_manage.block_id_tx, &cmd[5]);
    }
    else if(dfu_case_manage.cmd1_tx == _cmd_02)
    {
        dfu_case_manage.return_code = 0x0080;
        dfu_case_manage.cmd_load_len_tx = 4;
        uint16_t_to_byte(dfu_case_manage.return_code, &cmd[5]);
    }
    else if(dfu_case_manage.cmd1_tx == _cmd_03)
    {
        dfu_case_manage.return_code = 0x0000;
        dfu_case_manage.cmd_load_len_tx = 5;
        cmd[5] = 0;
        cmd[6] = 0;
        cmd[7] = 0;
    }
    else
    {
        dfu_case_manage.cmd_load_len_tx = 2;
    }
    uint16_t_to_byte(dfu_case_manage.cmd_load_len_tx, &cmd[1]);
    dfu_case_manage.cmd_len_tx = dfu_case_manage.cmd_load_len_tx + 4;
    cmd[dfu_case_manage.cmd_len_tx - 1] = dfu_cmd_check_sum(cmd, dfu_case_manage.cmd_len_tx );
}

void dfu_case_init(void)
{
    dfu_case_manage.block_id_tx = 0;
    dfu_case_manage.sum_error_counter = 0;
}

void dfu_case_tx(dfu_case_step_t tx_step)
{
    switch(tx_step)
    {
    case _dfu_step_none:
        break;
    case _dfu_step_rx_eas:
        dfu_case_manage.step++;
        break;
    case _dfu_step_tx_01_00_step0_bootloader_initialized:
        dfu_case_init();
        dfu_case_manage.cmd1_tx = _cmd_01_set_step;
        dfu_case_manage.cmd2_tx = 0;
        dfu_make_tx_str_cmd_05(buffer_uart_debug_tx);
        uart_debug_send((uint8_t *)buffer_uart_debug_tx, dfu_case_manage.cmd_len_tx);
        dfu_case_manage.step++;
        break;
    case _dfu_step_tx_00_01_get_block_size:
        dfu_case_manage.cmd1_tx = _cmd_00;
        dfu_case_manage.cmd2_tx = 1;
        dfu_make_tx_str_cmd_05(buffer_uart_debug_tx);
        uart_debug_send((uint8_t *)buffer_uart_debug_tx, dfu_case_manage.cmd_len_tx);
        dfu_case_manage.step++;
        break;
    case _dfu_step_tx_01_01_step_01_get_Certificate:
        dfu_case_manage.cmd1_tx = _cmd_01_set_step;
        dfu_case_manage.cmd2_tx = 1;
        dfu_make_tx_str_cmd_05(buffer_uart_debug_tx);
        uart_debug_send((uint8_t *)buffer_uart_debug_tx, dfu_case_manage.cmd_len_tx);
        dfu_case_manage.step++;
        break;
    case _dfu_step_tx_04_01_check_01_Certificate_len:
        dfu_case_manage.cmd1_tx = _cmd_04_get_block_len;
        dfu_case_manage.cmd2_tx = 1;
        dfu_make_tx_str_cmd_05(buffer_uart_debug_tx);
        uart_debug_send((uint8_t *)buffer_uart_debug_tx, dfu_case_manage.cmd_len_tx);
        dfu_case_manage.step++;
        break;
    case _dfu_step_tx_02_01_return_01_Certificate_len_ok:
        dfu_case_manage.cmd1_tx = _cmd_02;
        dfu_case_manage.cmd2_tx = 1;
        dfu_make_tx_str_cmd_05(buffer_uart_debug_tx);
        uart_debug_send((uint8_t *)buffer_uart_debug_tx, dfu_case_manage.cmd_len_tx);
        dfu_case_manage.step++;
        break;
    case _dfu_step_tx_05_01_get_00_Certificate_data:
        dfu_case_manage.cmd1_tx = _cmd_05_get_block_data;
        dfu_case_manage.cmd2_tx = 1;
        dfu_make_tx_str_cmd_05(buffer_uart_debug_tx);
        bytes_encode(buffer_uart_debug_tx, &dfu_case_manage.cmd_len_tx);
        uart_debug_send((uint8_t *)buffer_uart_debug_tx, dfu_case_manage.cmd_len_tx);
        break;
    case _dfu_step_tx_01_02_step_02_get_hash:
        dfu_case_manage.cmd1_tx = _cmd_01_set_step;
        dfu_case_manage.cmd2_tx = 2;
        dfu_make_tx_str_cmd_05(buffer_uart_debug_tx);
        uart_debug_send((uint8_t *)buffer_uart_debug_tx, dfu_case_manage.cmd_len_tx);
        dfu_case_manage.step++;
        break;
    case _dfu_step_tx_01_03_step_03_get_sign:
        dfu_case_manage.cmd1_tx = _cmd_01_set_step;
        dfu_case_manage.cmd2_tx = 3;
        dfu_make_tx_str_cmd_05(buffer_uart_debug_tx);
        uart_debug_send((uint8_t *)buffer_uart_debug_tx, dfu_case_manage.cmd_len_tx);
        dfu_case_manage.step++;
        break;
    case _dfu_step_tx_04_02_check_02_sign_len:
        dfu_case_manage.cmd1_tx = _cmd_04_get_block_len;
        dfu_case_manage.cmd2_tx = 2;
        dfu_make_tx_str_cmd_05(buffer_uart_debug_tx);
        uart_debug_send((uint8_t *)buffer_uart_debug_tx, dfu_case_manage.cmd_len_tx);
        dfu_case_manage.step++;
        break;
    case _dfu_step_tx_02_02_return_02_hash_len_ok:
        dfu_case_manage.cmd1_tx = _cmd_02;
        dfu_case_manage.cmd2_tx = 2;
        dfu_make_tx_str_cmd_05(buffer_uart_debug_tx);
        dfu_make_tx_str_cmd_05(buffer_uart_debug_tx);
        uart_debug_send((uint8_t *)buffer_uart_debug_tx, dfu_case_manage.cmd_len_tx);
        dfu_case_manage.step++;
        break;
    case _dfu_step_tx_05_02_get_02_hash_data:
        dfu_case_manage.cmd1_tx = _cmd_05_get_block_data;
        dfu_case_manage.cmd2_tx = 2;
        dfu_make_tx_str_cmd_05(buffer_uart_debug_tx);
        bytes_encode(buffer_uart_debug_tx, &dfu_case_manage.cmd_len_tx);
        uart_debug_send((uint8_t *)buffer_uart_debug_tx, dfu_case_manage.cmd_len_tx);
        break;
    case _dfu_step_tx_01_04_step_04_get_sign:
        dfu_case_manage.cmd1_tx = _cmd_01_set_step;
        dfu_case_manage.cmd2_tx = 4;
        dfu_make_tx_str_cmd_05(buffer_uart_debug_tx);
        uart_debug_send((uint8_t *)buffer_uart_debug_tx, dfu_case_manage.cmd_len_tx);
        dfu_case_manage.step++;
        break;
    case _dfu_step_tx_04_03_check_03_sign_len:
        dfu_case_manage.cmd1_tx = _cmd_04_get_block_len;
        dfu_case_manage.cmd2_tx = 3;
        dfu_make_tx_str_cmd_05(buffer_uart_debug_tx);
        uart_debug_send((uint8_t *)_cmd_tx_bytes_04_03, sizeof(_cmd_tx_bytes_04_03));
        dfu_case_manage.step++;
        break;
    case _dfu_step_tx_02_03_return_02_sign_len_ok:
        dfu_case_manage.cmd1_tx = _cmd_02;
        dfu_case_manage.cmd2_tx = 3;
        dfu_make_tx_str_cmd_05(buffer_uart_debug_tx);
        dfu_make_tx_str_cmd_05(buffer_uart_debug_tx);
        uart_debug_send((uint8_t *)buffer_uart_debug_tx, dfu_case_manage.cmd_len_tx);
        dfu_case_manage.step++;
        break;
    case _dfu_step_tx_05_03_get_03_sign_data:
        dfu_case_manage.cmd1_tx = _cmd_05_get_block_data;
        dfu_case_manage.cmd2_tx = 3;
        dfu_make_tx_str_cmd_05(buffer_uart_debug_tx);
        uart_debug_send((uint8_t *)buffer_uart_debug_tx, dfu_case_manage.cmd_len_tx);
        break;
    case _dfu_step_tx_01_05_step_05_finsh:
        dfu_case_manage.cmd1_tx = _cmd_01_set_step;
        dfu_case_manage.cmd2_tx = 5;
        dfu_make_tx_str_cmd_05(buffer_uart_debug_tx);
        uart_debug_send((uint8_t *)buffer_uart_debug_tx, dfu_case_manage.cmd_len_tx);
        dfu_case_manage.step++;
        break;
    case _dfu_step_tx_02_00_:
        dfu_case_manage.cmd1_tx = _cmd_02;
        dfu_case_manage.cmd2_tx = 0;
        dfu_make_tx_str_cmd_05(buffer_uart_debug_tx);
        uart_debug_send((uint8_t *)buffer_uart_debug_tx, dfu_case_manage.cmd_len_tx);
        dfu_case_manage.step++;
        break;
    case _dfu_step_tx_03_00_:
        dfu_case_manage.cmd1_tx = _cmd_03;
        dfu_case_manage.cmd2_tx = 0;
        dfu_make_tx_str_cmd_05(buffer_uart_debug_tx);
        uart_debug_send((uint8_t *)buffer_uart_debug_tx, dfu_case_manage.cmd_len_tx);
        dfu_case_manage.step++;
        break;
    case _dfu_step_tx_01_06_:
        dfu_case_manage.cmd1_tx = _cmd_01_set_step;
        dfu_case_manage.cmd2_tx = 6;
        dfu_make_tx_str_cmd_05(buffer_uart_debug_tx);
        uart_debug_send((uint8_t *)buffer_uart_debug_tx, dfu_case_manage.cmd_len_tx);
        dfu_case_manage.step++;
        if(dfu_case_manage.dfu_device == _dfu_device_case)
        {
            dfu_case_manage.block_id_max = 0x300; //mcu fix size}
        }
        else if(dfu_case_manage.dfu_device == _dfu_device_bud)
        {
            dfu_case_manage.block_id_max = 0x700; //mcu fix size}
        }
        dfu_case_manage.block_id_tx = 0;
        break;
    case _dfu_step_tx_05_00_get_00_fw_data:
        dfu_case_manage.cmd1_tx = _cmd_05_get_block_data;
        dfu_case_manage.cmd2_tx = 0;
        dfu_make_tx_str_cmd_05(buffer_uart_debug_tx);
        bytes_encode(buffer_uart_debug_tx, &dfu_case_manage.cmd_len_tx);
        uart_debug_send((uint8_t *)buffer_uart_debug_tx, dfu_case_manage.cmd_len_tx);
        break;
    case _dfu_step_tx_01_07_:
        dfu_case_manage.cmd1_tx = _cmd_01_set_step;
        dfu_case_manage.cmd2_tx = 7;
        dfu_make_tx_str_cmd_05(buffer_uart_debug_tx);
        uart_debug_send((uint8_t *)buffer_uart_debug_tx, dfu_case_manage.cmd_len_tx);
        dfu_case_manage.step++;
        break;
    case _dfu_step_tx_01_08_:
        dfu_case_manage.cmd1_tx = _cmd_01_set_step;
        dfu_case_manage.cmd2_tx = 8;
        dfu_make_tx_str_cmd_05(buffer_uart_debug_tx);
        uart_debug_send((uint8_t *)buffer_uart_debug_tx, dfu_case_manage.cmd_len_tx);
        dfu_case_manage.step++;
        break;
    case _dfu_step_rx_wait_reboot_01_41:
        NVIC_SystemReset();
        break;
    case _dfu_step_bud_tx_tunnel_close:
        sprintf((char *)buffer_uart_debug_tx, "[00054516] TUNNEL: CLOSED\n");
        uart_debug_send(buffer_uart_debug_tx, strlen((char *)buffer_uart_debug_tx));
        dfu_case_manage.step = _dfu_step_none;
        break;
    default:
        sprintf((char *)buffer_uart_debug_tx, "\ndfu_case_step = %d, stop\n", dfu_case_manage.step);
        uart_debug_send(buffer_uart_debug_tx, strlen((char *)buffer_uart_debug_tx));
        dfu_case_manage.step = _dfu_step_none;
        break;
    }
}

void bytes_remove_first_byte(uint8_t pdata[], uint16_t *data_len, uint16_t rm_index)
{
    uint16_t i;

    if((rm_index + 1) > *data_len)
    {
        return;
    }

    for(i = 0; i < ((*data_len) - rm_index); i++)
    {
        pdata[rm_index + i] = pdata[rm_index + i + 1];
    }

    *data_len -= 1;
}

void bytes_decode(uint8_t *cmd, uint16_t *cmd_len)
{
    uint16_t i;

    for(i = 0; i < *cmd_len; i++)
    {
        if((cmd[i] == 0x7D) && (cmd[i + 1] == 0x5E))
        {
            cmd[i] = 0x7E;
            bytes_remove_first_byte(cmd, cmd_len, i + 1);

        }
        if((cmd[i] == 0x7D) && (cmd[i + 1] == 0x5D))
        {
            cmd[i] = 0x7D;
            bytes_remove_first_byte(cmd, cmd_len, i + 1);
        }
    }
}

void dfu_case_rx_prase(uint8_t *cmd, uint16_t cmd_len)
{

    bytes_decode(cmd, &cmd_len);

    dfu_case_manage.cmd_load_len_rx = byte_to_uint16_t(&cmd[1]);
    dfu_case_manage.data_len_rx = dfu_case_manage.cmd_load_len_rx + 4;

    dfu_case_manage.sum = dfu_cmd_check_sum(cmd, dfu_case_manage.data_len_rx);
    if(dfu_case_manage.sum != cmd[dfu_case_manage.data_len_rx - 1] )
    {
        //something wrong,don't care
        dfu_case_manage.sum_error_counter++;
        if(dfu_case_manage.sum_error_counter >= 10)
        {
            dfu_case_manage.step = _dfu_step_none;
        }
        dfu_case_tx(dfu_case_manage.step);
        return;
    }
    else
    {
        dfu_case_manage.sum_error_counter = 0;
    }
    dfu_case_manage.cmd1_rx = (dfu_case_cmd1_t)cmd[3];
    dfu_case_manage.cmd2_rx = cmd[4];
    if(dfu_case_manage.block_id_tx == 0x0079)
    {
#pragma diag_suppress 174// disable __NOP warning 174-D
        __NOP;
    }
    if(dfu_case_manage.cmd1_rx == (0x41))
    {

    }
    if(dfu_case_manage.cmd1_rx == (dfu_case_manage.cmd1_tx | 0x80))
    {
        if(dfu_case_manage.cmd1_tx == _cmd_04_get_block_len)
        {
            dfu_case_manage.block_len = byte_to_uint16_t(&cmd[7]);
            dfu_case_manage.block_id_max = dfu_case_manage.block_len / DFU_B188_BLOCK_SIZE;
            if(dfu_case_manage.block_len % DFU_B188_BLOCK_SIZE)
            {
                dfu_case_manage.block_id_max++;
            }
        }

        if(dfu_case_manage.cmd1_tx == _cmd_05_get_block_data)
        {
            dfu_case_manage.block_id_tx++;
            if(dfu_case_manage.block_id_tx >= dfu_case_manage.block_id_max)
            {
                dfu_case_manage.block_id_tx = 0;
                dfu_case_manage.step += 2;
            }
            dfu_case_tx(dfu_case_manage.step);
            return;
        }
        if(dfu_case_manage.cmd1_tx == _cmd_03)
        {
            __NOP;
        }
        dfu_case_manage.step++;

        if(dfu_case_manage.dfu_device == _dfu_device_bud)
        {
            if(dfu_case_manage.cmd2_tx == 7)
            {
                dfu_case_manage.step = _dfu_step_bud_tx_tunnel_close;
            }
        }
        dfu_case_tx(dfu_case_manage.step);
    }
}
