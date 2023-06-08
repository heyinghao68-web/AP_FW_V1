#ifndef __APP_CP_CMD_DFU_CASE_H__
#define __APP_CP_CMD_DFU_CASE_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "app_includes.h"








#define DFU_B188_BLOCK_SIZE 128
typedef enum
{
    _dfu_step_none = 0,
    _dfu_step_rx_eas,
    _dfu_step_tx_01_00_step0_bootloader_initialized,//Bootloader initialized
    _dfu_step_rx_01_00_step0_bootloader_initialized,//Bootloader initialized
    _dfu_step_tx_00_01_get_block_size,//Bootloader initialized
    _dfu_step_rx_00_01_get_block_size,//Bootloader initialized
    _dfu_step_tx_01_01_step_01_get_Certificate,//Matadata received
    _dfu_step_rx_01_01_step_01_get_Certificate,//Matadata received//Matadata received
    _dfu_step_tx_04_01_check_01_Certificate_len,//Matadata received
    _dfu_step_rx_04_01_check_01_Certificate_len,//Matadata received
    _dfu_step_tx_02_01_return_01_Certificate_len_ok,//Matadata received
    _dfu_step_rx_02_01_return_01_Certificate_len_ok,//Matadata received
    _dfu_step_tx_05_01_get_00_Certificate_data,//Matadata received
    _dfu_step_rx_05_01_get_00_Certificate_data,//Matadata received
    _dfu_step_tx_01_02_step_02_get_hash,//Certificate received
    _dfu_step_rx_01_02_step_02_get_hash,
    _dfu_step_tx_01_03_step_03_get_sign,
    _dfu_step_rx_01_03_step_03_get_sign,
    _dfu_step_tx_04_02_check_02_sign_len,
    _dfu_step_rx_04_02_check_02_sign_len,
    _dfu_step_tx_02_02_return_02_hash_len_ok,//Certificate validated
    _dfu_step_rx_02_02_return_02_hash_len_ok,
    _dfu_step_tx_05_02_get_02_hash_data,
    _dfu_step_rx_05_02_get_02_hash_data,
    _dfu_step_tx_01_04_step_04_get_sign,
    _dfu_step_rx_01_04_step_04_get_sign,
    _dfu_step_tx_04_03_check_03_sign_len,
    _dfu_step_rx_04_03_check_03_sign_len,
    _dfu_step_tx_02_03_return_02_sign_len_ok,
    _dfu_step_rx_02_03_return_02_sign_len_ok,
    _dfu_step_tx_05_03_get_03_sign_data,
    _dfu_step_rx_05_03_get_03_sign_data,
    _dfu_step_tx_01_05_step_05_finsh,
    _dfu_step_rx_01_05_step_05_finsh,//Signature validated
    _dfu_step_tx_02_00_,//upload something
    _dfu_step_rx_02_00_,//upload something
    _dfu_step_tx_03_00_,//upload something
    _dfu_step_rx_03_00_,//upload something
    _dfu_step_tx_01_06_,//upload something
    _dfu_step_rx_01_06_,//upload something
    _dfu_step_tx_05_00_get_00_fw_data,
    _dfu_step_rx_05_00_get_00_fw_data,
    _dfu_step_tx_01_07_,//upload something
    _dfu_step_rx_01_07_,//upload something
    //_dfu_step_tx_ASCII_,//upload something
    _dfu_step_tx_01_08_,//upload something
    _dfu_step_rx_01_08_,//upload something
    _dfu_step_rx_wait_reboot_01_41,
    _dfu_step_bud_tx_tunnel_close,
} dfu_case_step_t;

typedef enum
{
    _cmd_00                 =0,
    _cmd_01_set_step        =1,
    _cmd_02                 =2,
    _cmd_03                 =3,//none
    _cmd_04_get_block_len   =4,
    _cmd_05_get_block_data  =5,
} dfu_case_cmd1_t;

typedef enum
{
    _dfu_device_case        =1,
    _dfu_device_bud         =2,
} dfu_device_t;

typedef struct
{
    dfu_case_step_t     step;
    dfu_device_t        dfu_device;
    dfu_case_cmd1_t     cmd1_tx;
    uint8_t             cmd2_tx;
    uint16_t            return_code;
    uint16_t            block_len;
    uint16_t            block_id_tx;
    uint16_t            block_id_max;
    uint16_t            cmd_len_tx;
    uint16_t            cmd_load_len_tx;
    dfu_case_cmd1_t     cmd1_rx;
    uint8_t             cmd2_rx;
    uint8_t             *data_rx;
    uint16_t            cmd_len_rx;
    uint16_t            cmd_load_len_rx;
    uint16_t            data_len_rx;
    uint8_t             sum;
    uint8_t             sum_error_counter;
} dfu_case_manage_t;

extern dfu_case_manage_t dfu_case_manage;
void dfu_case_tx(dfu_case_step_t tx_step);
void dfu_case_rx_prase(uint8_t *cmd,uint16_t cmd_len);

#ifdef __cplusplus
}
#endif

#endif /* __H__ */

