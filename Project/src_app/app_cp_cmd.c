
#include "app_cp_cmd.h"
#include "cmsis_armcc.h"
#include <stdio.h>
#include <string.h>

#if SUPPORT_SELF_CP
#define CMD_LIST_MAX 55+3
#else
#define CMD_LIST_MAX 55
#endif

#define CMD_THL

//指令比较不区分大小写
#define CP_CMD_UPPER 1

const cmd_list_t cmd_list[CMD_LIST_MAX] =
{
    {_TSETELPPA, sizeof("TSETELPPA") - 1, "TSETELPPA"},
    {_BSYS_L, sizeof("BSYS-L") - 1, "BSYS-L"},
    {_BSYS_R, sizeof("BSYS-R") - 1, "BSYS-R"},
    {_lid, sizeof("lid") - 1, "lid"},
    {_BOUT_0, sizeof("BOUT-0") - 1, "BOUT-0"},
    {_BOUT_1, sizeof("BOUT-1") - 1, "BOUT-1"},
    {_BATMAN, sizeof("BATMAN") - 1, "BATMAN"},
    {_GG, sizeof("GG") - 1, "GG"},
    {_TORCH_B, sizeof("TORCH-B") - 1, "TORCH-B"},
    {_SCPSV_R, sizeof("SCPSV-R") - 1, "SCPSV-R"},
    {_SCPSV_L, sizeof("SCPSV-L") - 1, "SCPSV-L"},
    {_SR, sizeof("SR") - 1, "SR"},
    {_SV, sizeof("sv") - 1, "sv"},
    {_DM_00000000, sizeof("DM-00000000") - 1, "DM-00000000"},
    {_COUP, sizeof("COUP") - 1, "COUP"},
    {_CCLR_B, sizeof("CCLR-B") - 1, "CCLR-B"},
    {_BHR_L, sizeof("BHR-L") - 1, "BHR-L"},
    {_BHR_R, sizeof("BHR-R") - 1, "BHR-R"},
    {_TM_12, sizeof("TM-12") - 1, "TM-12"},
    {_PAIR_1_L, sizeof("PAIR-1-L") - 1, "PAIR-1-L"},
    {_PAIR_1_R, sizeof("PAIR-1-R") - 1, "PAIR-1-R"},
    {_PAIR_0_L, sizeof("PAIR-0-L") - 1, "PAIR-0-L"},
    {_PAIR_0_R, sizeof("PAIR-0-R") - 1, "PAIR-0-R"},
    {_BROLE_1_R, sizeof("BROLE-1-R") - 1, "BROLE-1-R"},
    {_BROLE_1_L, sizeof("BROLE-1-L") - 1, "BROLE-1-L"},
    {_BROLE_0_R, sizeof("BROLE-0-R") - 1, "BROLE-0-R"},
    {_BROLE_0_L, sizeof("BROLE-0-L") - 1, "BROLE-0-L"},
    {_DFU, sizeof("DFU") - 1, "DFU"},//done fix input DFU\n,return DFU
    {_EAS_1, sizeof("EAS-1") - 1, "EAS-1"},
    {_LINK, sizeof("LINK") - 1, "LINK"},
    {_TTIM, sizeof("TTIM") - 1, "TTIM"},
    {_TUNNEL, sizeof("TUNNEL") - 1, "TUNNEL"},//[TUNNEL-L-2]<tunnel-R-2>
    {_BTH, sizeof("BTH") - 1, "BTH"},
    {_FORCEUP, sizeof("FORCEUP") - 1, "FORCEUP"},
    {_LINK_L, sizeof("LINK-L") - 1, "LINK-L"},
    {_FSN, sizeof("FSN") - 1, "FSN"},
    {_DUT_L_BFSN, sizeof("DUT-L-BFSN") - 1, "DUT-L-BFSN"},
    {_DUT_R_BFSN, sizeof("DUT-R-BFSN") - 1, "DUT-R-BFSN"},
    {_TEST_DFU, sizeof("TEST-DFU") - 1, "TEST-DFU"},
#if SUPPORT_PRO1_CP
    {_BSV_L, sizeof("BSV-L") - 1, "BSV-L"},
    {_BSV_R, sizeof("BSV-R") - 1, "BSV-R"},
    {_PS, sizeof("PS") - 1, "PS"},
    {_CRAP, sizeof("CRAP") - 1, "CRAP"},
    {_MSTAT, sizeof("MSTAT") - 1, "MSTAT"},
    {_DM_, sizeof("DM-?") - 1, "DM-?"},
    {_MSV, sizeof("MSV") - 1, "MSV"},
    {_TORCH, sizeof("TORCH") - 1, "TORCH"},
    {_DM_XX, sizeof("DM-FFFFE2FF") - 1, "DM-FFFFE2FF"},
#if SUPPORT_SELF_CP
    {_SELF_DUT_L_BFSN, sizeof("SELF-L") - 1, "SELF-L"},
    {_SELF_DUT_R_BFSN, sizeof("SELF-R") - 1, "SELF-R"},
    {_START, sizeof("START") - 1, "START"},
#endif

#if SUPPORT_P2_CP_CMD
    {_CP_ON, sizeof("CP-O") - 1, "CP-O"},
    {_CP_OFF, sizeof("CP-F") - 1, "CP-F"},
#endif
#endif
};

bsys_t bsys_l =
{
    .RL = 'L',
    // .ba = {1, 2, 3, 4, 5, 6},
    // .ca = {1, 2, 3, 4, 5, 6},
    // .fv = {1, 2, 3},
    // .fu = {4, 5, 6},
    // .hv = {7, 8, 9},
    .cv = {1, 4, 1},
    .pair = 1,
    .radio = 1,
    .role = "PRI",
    .s0 = 1,
    .s1 = 2,
    .s2 = 3,
    .len = 30,
    .time = 3600,
    .link = 1,
    .scp_fw = {0, 0, 0},
    .scp_arch = {0, 0, 0}
};

bsys_t bsys_r =
{
    .RL = 'R',
    // .ba = {1, 2, 3, 4, 5, 6},
    // .ca = {1, 2, 3, 4, 5, 6},
    // .fv = {1, 2, 3},
    // .fu = {4, 5, 6},
    // .hv = {7, 8, 9},
    .cv = {1, 4, 1},
    .pair = 1,
    .radio = 1,
    .role = "SEC",
    .s0 = 1,
    .s1 = 2,
    .s2 = 3,
    .len = 30,
    .time = 3600,
    .link = 1,
    .scp_fw = {0, 0, 0},
    .scp_arch = {0, 0, 0}
};
batman_t batman =
{
    .case_soc = 55,
    .case_vol = 3300,
    .case_cs = 1,
    .lsoc = 70,
    .lcs = 1,
    .lvol = 4200,
    .lcurrent = 60,
    .llink = 1,
    .rsoc = 50,
    .rcs = 1,
    .rvol = 3600,
    .rcurrent = 50,
    .rlink = 1
};
gg_t gg =
{
    .vol = 3500,
    .current = 66,
    .temp = 253,
    .soc = 66,
    .h = 2,
    .hv = 2,
};
torch_t torch =
{
    .ltemp = 0,
    .rtemp = 0
};
cp_case_status_t cp_case_status=
{
    .lid=1,
    .bout=0,
#if PRO1_VER
    .sv={1,4,1}
#else
#if D1_GF
    .sv={1,9,4}//
#else
    .sv={1,7,7}
#endif
#endif
};
cp_cmd_info_t cp_cmd_info;

uint8_t toupper(uint8_t c);

uint32_t bytes_equal_num(uint8_t *souce, const uint8_t *targe, uint32_t len) //return the num of equal bytes
{
    uint32_t i = 0;

    for(i = 0; i < len; i++)
    {
#if CP_CMD_UPPER
        if (toupper(*(souce + i)) != toupper(*(targe + i)))
#else
        if (*(souce + i) != *(targe + i))
#endif
        {
            break;
        }
    }

    return i;
}

uint32_t str_find(uint8_t *str,uint8_t byte_x,uint32_t limit_len)
{
    uint32_t i=0;
    uint32_t position=0;
    
    for(i=0;i<limit_len;i++)
    {
        if(byte_x==str[i])
        {
            position = i+1;
            break;
        }
    }
    
    return position;//0 faile ,>0 is position
}

cmd_id_t cmd_fix_and_get_id(uint8_t *cmd, uint32_t *cmd_len)
{
    uint32_t i = 0;
    uint32_t compare_start_char_position = 0;
    uint32_t compare_end_char_position = 0;

    cp_cmd_info.cmd_id = _CMD_ERROR;
    compare_start_char_position = str_find(cmd, '[', *cmd_len);
    cp_cmd_info.pare_char_position = str_find(cmd, '-', *cmd_len);
    compare_end_char_position = str_find(cmd, ']', *cmd_len);
    cp_cmd_info.cmd_len = compare_end_char_position;

    if((compare_start_char_position > 0)
            && (compare_end_char_position > compare_start_char_position))
    {
        if(cp_cmd_info.pare_char_position > compare_start_char_position)
        {
            cp_cmd_info.cmd_id = _CMD_UNKNOWN_WITH_PARA;
        }
        else
        {
            cp_cmd_info.cmd_id = _CMD_UNKNOWN_WITHOUT_PARA;
        }
        
        for(i = 0; i < CMD_LIST_MAX; i++)
        {
            if( (cmd_list[i].cmd_len > 0)
                    && (cmd_list[i].cmd_len == bytes_equal_num(cmd + compare_start_char_position, cmd_list[i].cmd_str, cmd_list[i].cmd_len)))
            {
                if(*cmd_len > compare_end_char_position)//fix str,set memory 0 after ']',not belong cmd
                {
                    *cmd_len= compare_end_char_position;
                }
                cp_cmd_info.cmd_id = cmd_list[i].cmd_id;
            }
        }
    }

    return cp_cmd_info.cmd_id;
}

uint8_t toupper(uint8_t c)//大写
{
    if ((c >= 'a') && (c <= 'z'))
        return c + ('A' - 'a');
    return c;
}

uint8_t tolower(uint8_t c)//小写
{
    if ((c >= 'A') && (c <= 'Z'))
        return c + ('a' - 'A');
    return c;
}


void str_lower(uint8_t *str,uint16_t len)
{
    uint16_t i=0;
    

    for (i=0; i<len; i++)
    {
        str[i] = tolower(str[i]);
    }
}

void str_copy(uint8_t *str1,uint16_t str1_len,uint8_t *str2,uint16_t str2_len)
{
    uint16_t i=0;
    if(str2_len>str1_len)
    {
        return;
    }
    for (i=0; i<str2_len; i++)
    {
        str1[i] = str2[i];
    }
}

torch_t torch_none;
bsys_t bsys_none;
bsys_t *bsys;
extern uint8_t case_sn[CASE_SN_LEN];


uint8_t is_valid_char(char c) {
    return (c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') ;
}

uint8_t is_update_sn_mode = 0;


void last_remove(uint8_t *sn, uint8_t *len)
{
    for (uint8_t i = 0; i < 3; i++)    
    {                                  
        if (*len > 0)                   
        {                              
            if (sn[*len - 1] == '\r' || 
                sn[*len - 1] == '\n' || 
                sn[*len - 1] == ']')    
            {                          
                sn[*len - 1] = 0;       
                *len -= 1;              
            }                          
        }                              
    }  
}


uint8_t is_sn_valid(uint8_t *_sn, uint8_t len)
{
    uint8_t count = 0;
    for (uint8_t i = 0; i < len; i++)
    {
        if (_sn[i])
            count++;
    }
    return count > 0;
}


uint8_t is_bud_reset_flag = 0;


#if CP_DATA_SHOW
uint16_t get_cp_vol()
{
    uint16_t _vol = get_case_vol();
    if (_vol > 4350)
    {
        _vol = 4350;
    }
    return _vol;
}

const uint16_t soc_cp_cur[] = {
    //84% .................. 100%
    305, 
    264, 251, 240, 229, 216, 202, 190, 175, 160, 144, 127, 110, 93, 74, 54, 20
};

uint16_t get_soc_cp_cur(uint8_t soc)
{
    uint16_t _cur = 0;
    if(soc>100)
    {
        soc=100;
    }
    if(soc<=84)
    {
        _cur = soc_cp_cur[0];
    }
    else
    {
        _cur = soc_cp_cur[soc-84];
    }
    //随机
    // if(soc<90)
    {
       _cur += gg.vol%3; 
    }
    return _cur;
}

#endif



void cmd_handler(uint8_t *cmd, uint32_t cmd_len)
{
    // uint8_t is_handle = 0;
    // uint8_t is_handle_1 = 0;
    cmd_id_t cmd_id = _CMD_ERROR;

    if(dfu_case_manage.step != _dfu_step_none)
    {
        if(cmd[0]==0x7E)
        {
            dfu_case_rx_prase(cmd,cmd_len);
            return;
        }
    }
    cmd_id = cmd_fix_and_get_id(cmd, &cmd_len);

#if SUPPORT_PRO1_CP
    if(cmd_id == _TORCH_B && cmd_len == 7)
    {
        cmd_id = _TORCH;
    }
    if(cmd_id == _TORCH && cmd_len == 9)
    {
        cmd_id = _TORCH_B;
    }
#endif

    if(cmd_id != _CMD_ERROR)
    {
        if(cmd_id == _CMD_UNKNOWN_WITH_PARA || cmd_id == _CMD_UNKNOWN_WITHOUT_PARA)//符合格式,没有指令
        {

        }
        else
        {
            if(check_recv_one_frame())
                uart_debug_send(cmd, cmd_len);
        }
        // set_cmd_state();
    }
    else
    {
        uint8_t feed_back = 1;
        if(memcmp(cmd, "syscfg add SrNm ", 16) == 0)
        {
            uint8_t sn[20];
            uint8_t is_all_char = 1;
            uint8_t len = cmd_len - 16;
            memset(sn, 0, 20);
            bytes_copy(sn, cmd + 16, len);
            last_remove(sn, &len);
            if (len >= 12 && len <= 20)
            {
                for (uint8_t i = 0; i < len; i++)
                {
                    if (is_valid_char(sn[i]) == 0)
                    {
                        is_all_char = 0;
                        break;
                    }
                }
                if (is_all_char)
                {
                    flash_save_sn(sn);
                    update_sn_from_flash();
                    // is_handle = 1;
                }
            }
        }
        else if(memcmp(cmd, "ft seset", 8) == 0)
        {
                update_sn_from_flash();
                uart_debug_send("sfft seriald ", 13);
                uart_debug_send(case_sn, 20);
                feed_back = 0;
                // is_handle = 1;
        }
        if(is_update_sn_mode)
        {
            if(memcmp(cmd, "syscfg add MLB ", 15) == 0)
            {
                uint8_t sn[20];
                uint8_t is_all_char = 1;
                uint8_t len = cmd_len-15;
                memset(sn, 0, 20);
                bytes_copy(sn, cmd + 15, len);
                last_remove(sn, &len);
                if (len >= 12 && len <= 20)
                {
                    for (uint8_t i = 0; i < len; i++)
                    {
                        if (is_valid_char(sn[i]) == 0)
                        {
                            is_all_char = 0;
                            break;
                        }
                    }
                    if (is_all_char)
                    {
                        flash_save_sn(sn);
                        update_sn_from_flash();
                        // is_handle = 1;
                    }
                }
            }    
            else if(memcmp(cmd, "syscfg get sn", 13) == 0)
            {
                // uint8_t *sn = get_sn();
                // bytes_copy(sn, get_cur_sn(), 12);
                update_sn_from_flash();
                uart_debug_send("sn:", 3);
                uart_debug_send(case_sn, 20);
                feed_back = 0;
                        // is_handle = 1;
            }

            // if (cmd_len > 10 && feed_back > 0)
            //     uart_debug_send(cmd, cmd_len);
        }
        if (feed_back > 0)
            uart_debug_send(cmd, cmd_len);
    }
    // is_handle_1 = 1;
    memset(buffer_uart_debug_tx, 0, sizeof(buffer_uart_debug_tx));

#if CORRECT_WHEN_CP_DFU
    if (cmd_id == _CMD_UNKNOWN_WITH_PARA || cmd_id == _CMD_UNKNOWN_WITHOUT_PARA)
    {
        // [lid]
        // [BSYS-L]
        // [BSYS-R]
        // [BATMAN]
        // [GG]
        // [TORCH-B]
        // [SCPSV-R]
        // [SCPSV-L]
        static uint8_t count = 0;
        const uint8_t cmd_list[] = {
            _lid,
            _BSYS_L,
            _BSYS_R,
            _BATMAN,
            _GG,
            _TORCH_B,
            _SCPSV_R,
            _SCPSV_L,
        };
        count++;
        count %= sizeof(cmd_list);
        cmd_id = cmd_list[count];
    }
#endif

    switch(cmd_id)
    {
    case _TSETELPPA:
        break;
    case _BSYS_L:
        if (bud_uart_is_connect(BUD_ID_LFET) == 0 || is_bud_sleep_when_close())
        {
            // memset(&bsys, 0, sizeof(bsys));
            bsys = &bsys_none;
            str_copy(bsys->role, 3, "SEC", 3);
        }
        else
        {
            bsys = &bsys_l;

            if (bud_info[BUD_ID_LFET][BUD_FLAG_B1_POS] & BUD_FLAG_B1_MASTER)
                str_copy(bsys->role, 3, "PRI", 3);
            else
                str_copy(bsys->role, 3, "SEC", 3);

            if (bud_info[BUD_ID_LFET][BUD_FLAG_B1_POS] & BUD_FLAG_B1_PAIRING)
                bsys->pair = 1;
            else
                bsys->pair = 0;
            if (bud_info[BUD_ID_LFET][BUD_FLAG_B2_POS] & BUD_FLAG_B2_BLE_AD)
                bsys->radio = 1;
            else
                bsys->radio = 0;

            if (bud_info[BUD_ID_LFET][BUD_FLAG_B1_POS] & BUD_FLAG_B1_BLE_DFU)
                bsys->s2 = 1;
            else
                bsys->s2 = 0;

            // bsys->role = (bud_info[BUD_ID_LFET][BUD_FLAG_B1_POS]&BUD_FLAG_B1_MASTER)?"PRI":"SEC";
            // memcpy(&bsys, &bsys_l, sizeof(bsys_l));
            // bytes_copy(&(bsys),&(bsys_l),sizeof(bsys_l));
        }
#if SUPPORT_P2_TEST
        sprintf((char *)buffer_uart_debug_tx,
                "<bsys-L-BA:%02X%02X%02X%02X%02X%02X-CA:%02X%02X%02X%02X%02X%02X-\
FV:%1X.%1X.%1X-FU:%1X.%1X.%1X-HV:%1x.%1x.%1x-CV:%1d.%1d.%1d\
-P%1d-R%1d-%s-S0:0x%02X-S1:0x%02X-S2:0x%02X-L:%02d-T:%05d-%1d>\n",
                bsys->ba[0], bsys->ba[1], bsys->ba[2], bsys->ba[3], bsys->ba[4], bsys->ba[5],
                bsys->ca[0], bsys->ca[1], bsys->ca[2], bsys->ca[3], bsys->ca[4], bsys->ca[5],
                bsys->fv[0], bsys->fv[1], bsys->fv[2],
                bsys->fu[0], bsys->fu[1], bsys->fu[2],
                bsys->hv[0], bsys->hv[1], bsys->hv[2],
                bsys->cv[0], bsys->cv[1], bsys->cv[2],
                bsys->pair, bsys->radio, bsys->role, bsys->s0, bsys->s1, bsys->s2, bsys->len, bsys->time, bsys->link
               );
#else
        sprintf((char *)buffer_uart_debug_tx,
                "<bsys-L-BA:%02X%02X%02X%02X%02X%02X-CA:%02X%02X%02X%02X%02X%02X-\
FV:%1X.%1X.%1X-FU:%1X.%1X.%1X-HV:%1d.%1d.%1d-CV:%1d.%1d.%1d\
-P%1d-R%1d-%s-S0:0x%02X-S1:0x%02X-S2:0x%02X-L:%02d-T:%05d-%1d>\n",
                bsys->ba[0], bsys->ba[1], bsys->ba[2], bsys->ba[3], bsys->ba[4], bsys->ba[5],
                bsys->ca[0], bsys->ca[1], bsys->ca[2], bsys->ca[3], bsys->ca[4], bsys->ca[5],
                bsys->fv[0], bsys->fv[1], bsys->fv[2],
                bsys->fu[0], bsys->fu[1], bsys->fu[2],
                bsys->hv[0], bsys->hv[1], bsys->hv[2],
                bsys->cv[0], bsys->cv[1], bsys->cv[2],
                bsys->pair, bsys->radio, bsys->role, bsys->s0, bsys->s1, bsys->s2, bsys->len, bsys->time, bsys->link
               );
#endif
        break;
    case _BSYS_R:
        // bsys_t bsys;
        if (bud_uart_is_connect(BUD_ID_RIGHT) == 0 || is_bud_sleep_when_close())
        {
            // memset(&bsys, 0, sizeof(bsys));
            bsys = &bsys_none;
            str_copy(bsys->role, 3, "SEC", 3);
            // memset(&bsys_r, 0, sizeof(bsys_r));
        }
        else
        {
            bsys = &bsys_r;
            if (bud_info[BUD_ID_RIGHT][BUD_FLAG_B1_POS] & BUD_FLAG_B1_MASTER)
                str_copy(bsys->role, 3, "PRI", 3);
            else
                str_copy(bsys->role, 3, "SEC", 3);
            if (bud_info[BUD_ID_RIGHT][BUD_FLAG_B1_POS] & BUD_FLAG_B1_PAIRING)
                bsys->pair = 1;
            else
                bsys->pair = 0;
            if (bud_info[BUD_ID_RIGHT][BUD_FLAG_B2_POS] & BUD_FLAG_B2_BLE_AD)
                bsys->radio = 1;
            else
                bsys->radio = 0;
            if (bud_info[BUD_ID_RIGHT][BUD_FLAG_B1_POS] & BUD_FLAG_B1_BLE_DFU)
                bsys->s2 = 1;
            else
                bsys->s2 = 0;
            // bsys->role = (bud_info[BUD_ID_RIGHT][BUD_FLAG_B1_POS]&BUD_FLAG_B1_MASTER)?"PRI":"SEC";
            // memcpy(&bsys, &bsys_r, sizeof(bsys_r));
            // bytes_copy(&(bsys),&(bsys_l),sizeof(bsys_l));
        }
#if SUPPORT_P2_TEST
        sprintf((char *)buffer_uart_debug_tx, 
                "<bsys-R-BA:%02X%02X%02X%02X%02X%02X-CA:%02X%02X%02X%02X%02X%02X-\
FV:%1X.%1X.%1X-FU:%1X.%1X.%1X-HV:%1x.%1x.%1x-CV:%1d.%1d.%1d\
-P%1d-R%1d-%s-S0:0x%02X-S1:0x%02X-S2:0x%02X-L:%02d-T:%05d-%1d>\n",
                bsys->ba[0], bsys->ba[1], bsys->ba[2], bsys->ba[3], bsys->ba[4], bsys->ba[5],
                bsys->ca[0], bsys->ca[1], bsys->ca[2], bsys->ca[3], bsys->ca[4], bsys->ca[5],
                bsys->fv[0], bsys->fv[1], bsys->fv[2],
                bsys->fu[0], bsys->fu[1], bsys->fu[2],
                bsys->hv[0], bsys->hv[1], bsys->hv[2],
                bsys->cv[0], bsys->cv[1], bsys->cv[2],
                bsys->pair, bsys->radio, bsys->role, bsys->s0, bsys->s1, bsys->s2, bsys->len, bsys->time, bsys->link
               );
#else
        sprintf((char *)buffer_uart_debug_tx, 
                "<bsys-R-BA:%02X%02X%02X%02X%02X%02X-CA:%02X%02X%02X%02X%02X%02X-\
FV:%1X.%1X.%1X-FU:%1X.%1X.%1X-HV:%1d.%1d.%1d-CV:%1d.%1d.%1d\
-P%1d-R%1d-%s-S0:0x%02X-S1:0x%02X-S2:0x%02X-L:%02d-T:%05d-%1d>\n",
                bsys->ba[0], bsys->ba[1], bsys->ba[2], bsys->ba[3], bsys->ba[4], bsys->ba[5],
                bsys->ca[0], bsys->ca[1], bsys->ca[2], bsys->ca[3], bsys->ca[4], bsys->ca[5],
                bsys->fv[0], bsys->fv[1], bsys->fv[2],
                bsys->fu[0], bsys->fu[1], bsys->fu[2],
                bsys->hv[0], bsys->hv[1], bsys->hv[2],
                bsys->cv[0], bsys->cv[1], bsys->cv[2],
                bsys->pair, bsys->radio, bsys->role, bsys->s0, bsys->s1, bsys->s2, bsys->len, bsys->time, bsys->link
               );
#endif
        break;
    case  _lid:
#if SUPPORT_PRO1_CP
        static uint8_t count_1 = 0;
        if(count_1++ < 5)
        {
            if (is_first_in_cmd() == 0)
            {
                set_is_first_in_cmd(1);
            }
        }
        else
        {
            count_1 = 5;
            set_is_first_in_cmd(0);
        }
#endif
        set_cmd_state();
        cp_case_status.lid = is_lid_open();
#if SUPPORT_PRO1_CP
        sprintf((char *)buffer_uart_debug_tx, "<lid-SW:%d,HW:%d>\n", cp_case_status.lid, cp_case_status.lid);
#else
        sprintf((char *)buffer_uart_debug_tx, "<lid-%d>\n", cp_case_status.lid);
#endif

        break;
    case _BOUT_0:
        sprintf((char *)buffer_uart_debug_tx, "<bout-0>\n");
        break;
    case _BOUT_1:
        sprintf((char *)buffer_uart_debug_tx, "<bout-1>\n");
        break;
    case _BATMAN:
        timer_start_bat_adc_prechg();

        uint8_t lsoc = 0;
        uint8_t lcs = 0;
        uint16_t lvol = 0;
        uint16_t lcurrent = 0;
        uint8_t llink = 0;

        uint8_t rsoc = 0;
        uint8_t rcs = 0;
        uint16_t rvol = 0;
        uint16_t rcurrent = 0;
        uint8_t rlink = 0;

        if (bud_uart_is_connect(BUD_ID_LFET) && is_bud_sleep_when_close() == 0)
        {
            lsoc = batman.lsoc;
            lcs = batman.lcs;
            lvol = batman.lvol;
            lcurrent = batman.lcurrent;
            llink = batman.llink;
        }
        if (bud_uart_is_connect(BUD_ID_RIGHT) && is_bud_sleep_when_close() == 0)
        {
            rsoc = batman.rsoc;
            rcs = batman.rcs;
            rvol = batman.rvol;
            rcurrent = batman.rcurrent;
            rlink = batman.rlink;
        }
        batman.case_soc = get_case_bat_soc();
#if CP_DATA_SHOW
        batman.case_vol = get_cp_vol();
#else
        batman.case_vol = get_case_vol();
#endif
        batman.case_vol = get_case_vol();
        batman.case_cs =  get_case_charge_status();
        batman.lsoc = get_bud_bat_percent(BUD_ID_LFET);
        sprintf((char *)buffer_uart_debug_tx,
                "<batman-%03d%%-V:%04d-CS:%02d-L-%03d%%-CS:%02d-V:%04d-I:%04d-%01d-R-%03d%%-CS:%02d-V:%04d-I:%04d-%01d>\n",
                batman.case_soc, batman.case_vol, batman.case_cs,
                lsoc, lcs, lvol, lcurrent, llink,
                rsoc, rcs, rvol, rcurrent, rlink
               );
        break;
    case _GG:
        gg.soc = get_case_bat_soc();
#if CP_DATA_SHOW
        gg.vol = get_cp_vol();
        gg.current = get_soc_cp_cur(gg.soc);
#else
        gg.vol = get_case_vol();
        gg.current = 100 - (gg.vol/100) 
        + (is_case_open()?2:0) 
        + (app_bud_is_inbox(BUD_ID_LFET)?3:0)
        + (app_bud_is_inbox(BUD_ID_RIGHT)?3:0);
#endif
        gg.temp = get_adc_temp();
        gg.h = 2;
        gg.hv = 2;

#if SUPPORT_SH366
        if(is_sh366_valid())
        {
            gg.temp = get_sh366_temp();
            gg.current = get_sh366_current();
            // gg.vol = get_sh366_vol();
            // gg.soc = get_sh366_soc();
        }
#endif

#if SUPPORT_PRO1_CP
        sprintf((char *)buffer_uart_debug_tx,
                "<gg-v=%d, i=%d, t=%d, SOC=%d, rawSOC=%d>\n",
                gg.vol, gg.current, (gg.temp), gg.soc, gg.soc);//TODO
#else
        sprintf((char *)buffer_uart_debug_tx,
                "<gg-v=%04d, i=%04d, t=%02.1f, c=%03d, h=%03d, hv=%03d>\n",
                gg.vol, gg.current, (gg.temp / 10.0), gg.soc, gg.h, gg.hv);
#endif
        break;
    case _TORCH_B:
        torch_t _torch;
        _torch.ltemp = 0;
        _torch.rtemp = 0;
        if(bud_uart_is_connect(BUD_ID_LFET) && is_bud_sleep_when_close()==0)
        {
            _torch.ltemp = torch.ltemp;

        }
        if(bud_uart_is_connect(BUD_ID_RIGHT) && is_bud_sleep_when_close()==0)
        {
            _torch.rtemp = torch.rtemp;
        }
        sprintf((char *)buffer_uart_debug_tx,
                "<torch-L-%03d-R-%03d>\n",
                _torch.ltemp, _torch.rtemp);
        break;
    case _SCPSV_R:
        if(bud_uart_is_connect(BUD_ID_RIGHT) || is_bud_sleep_when_close())
        {
            // memset(&bsys_r, 0, sizeof(bsys_r));
            bsys = &bsys_r; 
        }
        else
        {
            bsys = &bsys_none; 
        }
        // sprintf((char *)buffer_uart_debug_tx,
        //         "<scpsv-%d.%d.%d-%d-%d-%d-R>\n",
        //         bsys_r.scp_fw[0],bsys_r.scp_fw[1],bsys_r.scp_fw[2],
        // bsys_r.scp_arch[0],bsys_r.scp_arch[1],bsys_r.scp_arch[2]);
        sprintf((char *)buffer_uart_debug_tx,
                "<scpsv-%X.%X.%X-%X-%X-%X-R>\n",
                bsys->scp_fw[0], bsys->scp_fw[1], bsys->scp_fw[2],
                bsys->scp_arch[0], bsys->scp_arch[1], bsys->scp_arch[2]);
        break;
    case _SCPSV_L:
        if (bud_uart_is_connect(BUD_ID_LFET) || is_bud_sleep_when_close())
        {
            bsys = &bsys_l; 
            // memset(&bsys_l, 0, sizeof(bsys_l));
        }
        else
        {
            bsys = &bsys_none; 
        }
        // sprintf((char *)buffer_uart_debug_tx,
        //         "<scpsv-%d.%d.%d-%d-%d-%d-L>\n",
        //         bsys_l.scp_fw[0],bsys_l.scp_fw[1],bsys_l.scp_fw[2],
        // bsys_l.scp_arch[0],bsys_l.scp_arch[1],bsys_l.scp_arch[2]);
        sprintf((char *)buffer_uart_debug_tx,
                "<scpsv-%X.%X.%X-%X-%X-%X-L>\n",
                bsys->scp_fw[0], bsys->scp_fw[1], bsys->scp_fw[2],
                bsys->scp_arch[0], bsys->scp_arch[1], bsys->scp_arch[2]);
        break;
    case _SR:
#if USE_GF_P1
        //不用重启，可能会导致乱码
        sprintf((char *)buffer_uart_debug_tx,
                // "FP: EEPROM param block 4 updated\n[00022996] B\nB427 HW EVT FW ver 1.4.1 Application\n");
                "\nB427 HW EVT FW ver 1.4.1 Application\n");
#else
        //连续按下，后面都是重启
        // if(is_cp_timer_timeout())
        if(event.main_timer_1 > 10*4)
        {
            delay_us(200);
            __set_FAULTMASK(1);
            NVIC_SystemReset();
        }
        else
        {
            sprintf((char *)buffer_uart_debug_tx,
                    "\nB235 HW EVT FW ver 1.9.4 Application\n");


            // printf("\nB235 HW EVT FW ver 1.9.4 Application\n");
        }
#endif
        // reset_cp_timer();
        break;
    case _SV:
        sprintf((char *)buffer_uart_debug_tx,
                "<sv-%d.%d.%d>\n",
        cp_case_status.sv[0],cp_case_status.sv[1],cp_case_status.sv[2]);
        break;
    case _DM_00000000:
        sprintf((char *)buffer_uart_debug_tx,
                "DebugPrintFlags = 0<dm-xxxxxxxx>\n");
        break;
    case _COUP:
        sprintf((char *)buffer_uart_debug_tx,
                "<coup-s>\n");
        app_uart_couple();
        break;
    case _CCLR_B:
        sprintf((char *)buffer_uart_debug_tx,
                "<cclr-B>\n\n");
        clear_bud_mac();
#if SUPPORT_P2_UPDATE_WHEN_CLEAR
        delay_ms(100);
        app_uart_send_one_cmd_LR(cmd_00);
        app_uart_send_one_cmd_LR(cmd_00);
        // app_uart_first(BUD_ID_LFET);
        // app_uart_first(BUD_ID_RIGHT);
        app_uart_send_one_cmd_LR(cmd_6A);
        app_uart_send_one_cmd_LR(cmd_6A);
        app_uart_send_one_cmd_LR(cmd_6A);
        app_uart_send_one_cmd_LR(cmd_6A);
        // bud_send_until_sucess(BUD_ID_LFET, cmd_6A);
        // bud_send_until_sucess(BUD_ID_RIGHT, cmd_6A);
        led_state_handle(event);//等待到连接时候
#endif
#if SUPPORT_P2_DELAY_COUPLE_WHEN_CLEAR 
        event.delay_couple_timer = 0; 
#endif
        break;
    case _BHR_L:    
        sprintf((char *)buffer_uart_debug_tx,
                "<bhr-l>\n\n");
        // app_reset_bud(BUD_ID_LFET);
        is_bud_reset_flag = 1;
        break;
    case _BHR_R:
        sprintf((char *)buffer_uart_debug_tx,
                "<bhr-r>\n\n");
        // app_reset_bud(BUD_ID_RIGHT);
        is_bud_reset_flag = 2;
        break;
    case _TM_12:
        sprintf((char *)buffer_uart_debug_tx,
                "<tm-xx>\n");
        break;
    case _PAIR_1_L:
        sprintf((char *)buffer_uart_debug_tx,
                "<pair-1-L>\n");
        app_uart_couple_x(BUD_ID_LFET);
        break;
    case _PAIR_1_R:
        sprintf((char *)buffer_uart_debug_tx,
                "<pair-1-R>\n");
        app_uart_couple_x(BUD_ID_RIGHT);
        break;
    case _PAIR_0_L:
        sprintf((char *)buffer_uart_debug_tx,
                "<pair-0-L>\n");
        break;
    case _PAIR_0_R:
        sprintf((char *)buffer_uart_debug_tx,
                "<pair-0-R>\n");
        break;
    case _BROLE_1_R:
        sprintf((char *)buffer_uart_debug_tx,
                "<brole-1-R>\n");
        break;
    case _BROLE_1_L:
        sprintf((char *)buffer_uart_debug_tx,
                "<<brole-1-L>\n");
        break;
    case _BROLE_0_R:
        sprintf((char *)buffer_uart_debug_tx,
                "<brole-0-R>\n");
        break;
    case _BROLE_0_L:
        sprintf((char *)buffer_uart_debug_tx,
                "<brole-0-L>\n");
        break;
    case _DFU:
        delay_ms(1);
        sprintf((char *)buffer_uart_debug_tx,
                "\nB235 HW EVT FW ver 1.9.4 Bootloader\n");
        break;
    case _EAS_1:
        delay_ms(1);
        dfu_case_manage.step = _dfu_step_rx_eas;
        dfu_case_manage.dfu_device = _dfu_device_case;
        sprintf((char *)buffer_uart_debug_tx,
                "<eas-1>\n");
        break;
    case _LINK:
        sprintf((char *)buffer_uart_debug_tx,
                "<link-1-1>\n\n");
        break;
    case _TTIM:
        delay_ms(1);
        sprintf((char *)buffer_uart_debug_tx,
                "<ttim-05>\n\n");
        break;
    case _TUNNEL:
        str_copy(buffer_uart_debug_tx,UART_DEBUG_RX_BUFFER_ZIZE,cmd,cp_cmd_info.cmd_len);
        str_lower(buffer_uart_debug_tx,cp_cmd_info.pare_char_position);
        buffer_uart_debug_tx[0]='<';
        buffer_uart_debug_tx[cp_cmd_info.cmd_len-1]='>';
        buffer_uart_debug_tx[cp_cmd_info.cmd_len]='\n';
        buffer_uart_debug_tx[cp_cmd_info.cmd_len+1]='\n';
        buffer_uart_debug_tx[cp_cmd_info.cmd_len+2]=0;
        break;
    case _BTH:
        sprintf((char *)buffer_uart_debug_tx,
                "<bft-b>\n\n");
        break;
    case _FORCEUP:
        sprintf((char *)buffer_uart_debug_tx,
            "FWUP Apply L - 1\n");
        uart_debug_send(buffer_uart_debug_tx, strlen((char *)buffer_uart_debug_tx));
        sprintf((char *)buffer_uart_debug_tx,
            "FWUP Apply R - 1\nTest: BAFWUP: Sending command\n<forceup>\n\n");
        break;
    case _CMD_UNKNOWN_WITHOUT_PARA:
        // str_copy(buffer_uart_debug_tx,UART_DEBUG_RX_BUFFER_ZIZE,cmd,cp_cmd_info.cmd_len);
        // str_lower(buffer_uart_debug_tx,cp_cmd_info.cmd_len);
        // buffer_uart_debug_tx[0]='<';
        // buffer_uart_debug_tx[cp_cmd_info.cmd_len-1]='>';
        // buffer_uart_debug_tx[cp_cmd_info.cmd_len]='\n';
        // buffer_uart_debug_tx[cp_cmd_info.cmd_len+1]='\n';
        // buffer_uart_debug_tx[cp_cmd_info.cmd_len+2]=0;
        // break;
    case _CMD_UNKNOWN_WITH_PARA:

        sprintf((char *)buffer_uart_debug_tx,
                "<error>\n\n");
        // str_copy(buffer_uart_debug_tx,UART_DEBUG_RX_BUFFER_ZIZE,cmd,cp_cmd_info.cmd_len);
        // str_lower(buffer_uart_debug_tx,cp_cmd_info.pare_char_position);
        // buffer_uart_debug_tx[0]='<';
        // buffer_uart_debug_tx[cp_cmd_info.cmd_len-1]='>';
        // buffer_uart_debug_tx[cp_cmd_info.cmd_len]='\n';
        // buffer_uart_debug_tx[cp_cmd_info.cmd_len+1]='\n';
        // buffer_uart_debug_tx[cp_cmd_info.cmd_len+2]=0;
        break;

    case _LINK_L:
        set_cmd_state();//用于修改序列号
        is_update_sn_mode = 1;
        sprintf((char *)buffer_uart_debug_tx,
                "<link-1-1>\n\n");
        break;
    
    case _FSN:
        // str_lower(cmd+1, 3);//转小写
        if (bytes_equal_num(cmd, "[fsn-", 5) == 5)
        // if (memcmp(cmd, "[fsn-", 5) == 0)
        {
            uint8_t sn[20];
            uint8_t is_all_char = 1;
            uint8_t len = cmd_len - 5;
            memset(sn, 0, 20);
            bytes_copy(sn, cmd + 5, len);
            last_remove(sn, &len);
            if (len >= 12 && len <= 20)
            {
                for (uint8_t i = 0; i < len; i++)
                {
                    sn[i] = toupper(sn[i]);
                    if (is_valid_char(sn[i]) == 0)
                    {
                        is_all_char = 0;
                        break;
                    }
                }
                if (is_all_char)
                {
                    flash_save_sn(sn);
                    update_sn_from_flash();
                }
            }
        }

        // case_sn[19] = 0;
        sprintf((char *)buffer_uart_debug_tx,
                "<fsn-%s-ok>\n\n",case_sn);
        break;

        //[DUT-R-BFSN]<dut-R-BFSN-013-GKXYQXZ3JJNW>
    case _DUT_L_BFSN:
#if SUPPORT_SELF_CP
    case _SELF_DUT_L_BFSN:
#endif
        sprintf((char *)buffer_uart_debug_tx,
            "<dut-L-BFSN-noresponse-er>\n\n");
        if (bud_uart_is_connect(BUD_ID_LFET))
        {
						set_cmd_state();
            memset(&(bsys_l.sn[0]), 0, 20);
            app_uart_send_one_cmd_1(BUD_ID_LFET, cmd_70_bud_sn);
            if(is_sn_valid(&(bsys_l.sn[0]), 20))
            {
                sprintf((char *)buffer_uart_debug_tx,
                        "<dut-L-BFSN-013-%s>\n\n", bsys_l.sn);
            }
        }
        break;

    case _DUT_R_BFSN:
#if SUPPORT_SELF_CP
    case _SELF_DUT_R_BFSN:
#endif
        sprintf((char *)buffer_uart_debug_tx,
                "<dut-R-BFSN-noresponse-er>\n\n");
        if (bud_uart_is_connect(BUD_ID_RIGHT))
        {
						set_cmd_state();
            memset(&(bsys_r.sn[0]), 0, 20);
            app_uart_send_one_cmd_1(BUD_ID_RIGHT, cmd_70_bud_sn);
            if(is_sn_valid(&(bsys_r.sn[0]), 20))
            {
                sprintf((char *)buffer_uart_debug_tx,
                        "<dut-R-BFSN-013-%s>\n\n", bsys_r.sn);
            }
        }
        break;
    
    case _TEST_DFU:
        set_test_dfu();
        sprintf((char *)buffer_uart_debug_tx,
                        "<test-dfu>\n\n");
        break;
#if SUPPORT_P2_CP_CMD
    case _CP_ON:
        sprintf((char *)buffer_uart_debug_tx,
                        "<cp-on>\n\n");
        set_cp_mode(1);
        flash_save_cp_mode(1);//复位起效
        break;
    case _CP_OFF:
        sprintf((char *)buffer_uart_debug_tx,
                        "<cp-off>\n\n");
        set_cp_mode(0);
        flash_save_cp_mode(0);//复位起效
        break;
#endif

#if SUPPORT_PRO1_CP
    case _BSV_L:
        if (bud_uart_is_connect(BUD_ID_LFET))
        {
            uint16_t dat[2];
            dat[1] = bsys_l.fv[0]+10;
            dat[2] = (bsys_l.fv[1] * 256 + bsys_l.fv[2])>>4;
            sprintf((char *)buffer_uart_debug_tx,
                    "[%08d] BDATA: Get SysInfo2 sent:1\n<bsv-L-Act:%X.%03d.00-Pen:0A.000.00>\n", event.main_timer_cp, dat[1], dat[2]);

            // if (bsys_l.fv[0] == 0x65)//65.1.50
            // {
            //     sprintf((char *)buffer_uart_debug_tx,
            //             "[%08d] BDATA: Get SysInfo2 sent:1\n<bsv-L-Act:6F.021.00-Pen:0A.000.00>\n", event.main_timer_cp);
            // }
            // else if (bsys_l.fv[0] == 0x34)//34-2E-F0
            // {
            //     sprintf((char *)buffer_uart_debug_tx,
            //             "[%08d] BDATA: Get SysInfo2 sent:1\n<bsv-L-Act:3E.751.00-Pen:0A.000.00>\n", event.main_timer_cp);
            // }
            // else//60.14.10
            // {
            //     sprintf((char *)buffer_uart_debug_tx,
            //             "[%08d] BDATA: Get SysInfo2 sent:1\n<bsv-L-Act:6A.326.00-Pen:0A.000.00>\n", event.main_timer_cp);
            // }
        }
        else
        {
            sprintf((char *)buffer_uart_debug_tx,
                    "[%08d] BDATA: Get SysInfo2 sent:0\n<bsv-L-Act:0.0.0-Pen:0.0.0>\n", event.main_timer_cp);
        }
        break;
    case _BSV_R:
        if (bud_uart_is_connect(BUD_ID_RIGHT))
        {
            uint16_t dat[2];
            dat[1] = bsys_r.fv[0] + 10;
            dat[2] = (bsys_r.fv[1] * 256 + bsys_r.fv[2])>>4;
            // dat[2] = bsys_l.fv[1] * 256 + bsys_l.fv[2];
            sprintf((char *)buffer_uart_debug_tx,
                    "[%08d] BDATA: Get SysInfo2 sent:1\n<bsv-R-Act:%X.%03d.00-Pen:0A.000.00>\n", event.main_timer_cp, dat[1], dat[2]);

            // if (bsys_r.fv[0] == 0x65)
            // {
            //     sprintf((char *)buffer_uart_debug_tx,
            //             "[%08d] BDATA: Get SysInfo2 sent:1\n<bsv-R-Act:6F.021.00-Pen:0A.000.00>\n", event.main_timer_cp);
            // }
            // else if (bsys_l.fv[0] == 0x34)//34-2E-F0
            // {
            //     sprintf((char *)buffer_uart_debug_tx,
            //             "[%08d] BDATA: Get SysInfo2 sent:1\n<bsv-R-Act:3E.751.00-Pen:0A.000.00>\n", event.main_timer_cp);
            // }
            // else
            // {
            //     sprintf((char *)buffer_uart_debug_tx,
            //             "[%08d] BDATA: Get SysInfo2 sent:1\n<bsv-R-Act:6A.326.00-Pen:0A.000.00>\n", event.main_timer_cp);
            // }
        }
        else
        {
            sprintf((char *)buffer_uart_debug_tx,
                    "[%08d] BDATA: Get SysInfo2 sent:0\n<bsv-R-Act:0.0.0-Pen:0.0.0>\n", event.main_timer_cp);
        }
        break;
    case _PS:
        sprintf((char *)buffer_uart_debug_tx,
                "<ps-SW:1-ok>\n");
        break;
    case _CRAP:
        uint8_t chip[12];
        GetUID(chip);
        for (uint8_t i = 0; i < sizeof(chip); i++)
        {
            chip[i] ^= (i + 5);
        }

        sprintf((char *)buffer_uart_debug_tx,
                "<crap-%d,00,%d,E8,%d,8A,%d,AC,%d,3A,%d,%d,-ok>\n", chip[0], chip[1], chip[2], chip[3], chip[4], chip[5], chip[6]);
        break;
    case _MSTAT:
        if (is_first_in_cmd())
        {
            sprintf((char *)buffer_uart_debug_tx,
                    "<mstat-010602C0-00000090-ok>\n");
        }
        else
        {
            sprintf((char *)buffer_uart_debug_tx,
                    "<mstat-00000000-00000000-er>\n");
        }
    // <mstat-00000000-00000000-er>
    // <mstat-010602C0-00000090-ok>
        break;
    case _DM_:
        sprintf((char *)buffer_uart_debug_tx,
                "DebugPrintFlags = 0<dm-xxxxxxxx>\n");
        break;

    case _DM_XX:
        sprintf((char *)buffer_uart_debug_tx,
                "DebugPrintFlags = FFFFE2FF<dm-xxxxxxxx>\n");
        break;
    case _MSV:
        if (is_first_in_cmd())
        {
            sprintf((char *)buffer_uart_debug_tx,
                    "<msv-0002040C-ok>\n");
        }
        else
        {
            sprintf((char *)buffer_uart_debug_tx,
                    "<msv-00000000-ok>\n");
        }
        break;
    case _TORCH:
        static uint8_t count = 1;
        uint16_t temp1 = 257;
        uint16_t temp2 = 232;
        uint16_t temp3 = 267;
        count++;
        count %= 5;
        if (gg.temp)
        {
            temp1 = gg.temp + 3 + count;
            temp2 = gg.temp + 2 + count;
            temp3 = gg.temp + 4 + count;
        }
        sprintf((char *)buffer_uart_debug_tx,
                "<torch-C-mlbNTC:%d-bmuNTC:%d-bmuDie:%d-mcuDie:264>\n", temp1, temp2, temp3);
        break;
    case _START:
        if (bytes_equal_num(cmd, "[start-", 7) == 7)
        {
            uint8_t sn[20];
            if(cmd_len > 7)
            {
                uint8_t len = cmd_len - 7;
                memset(sn, 0, 20);
                bytes_copy(sn, cmd + 5, len);
                last_remove(sn, &len);
            }
        }
        sprintf((char *)buffer_uart_debug_tx,
            "<start-00000000-ok>\n");
        break;

#endif

    default:
        // is_handle_1 = 0;
        break;
    };


// #if SUPPORT_PRO1_CP
//     if (cmd_id == _BSV_L || cmd_id == _BSV_R )
//     {
//         sprintf((char *)buffer_uart_debug_tx,
//                 "[%08d] BDATA: Get SysInfo2 sent:1\n", event.main_timer_cp);
//         uart_debug_send(buffer_uart_debug_tx, strlen((char *)buffer_uart_debug_tx));
//     }
// #endif

                    
    uart_debug_send(buffer_uart_debug_tx, strlen((char *)buffer_uart_debug_tx));

#if SUPPORT_PRO1_CP
    {
        #define CMD_LEN 6
        const uint8_t* _cmd[CMD_LEN] = {" GG: V:4255, I:309, SoC:35, RawSOC:36, bState:2, tMLB:306, tBatt:256, boostCtrl:0, ppChgIn:4694mV\n",
                                "PM: VBUS 1, iLim 400, fc 300, temp 256, rateTarget 300 | Case PB:0 CL:0 | R bud PB:0 CL:0 EC:0 | L bud PB:0 CL:0 EC:0\n",
                                "[00007891] BMAN: Headroom R: Session Active: 121889 120890\n",
                                "[00007891] BMAN: Headroom R: Target: 4409mV Compensation Proposed: 0mV\n",
                                "BMU: FCC: 507, Flags: 0, Rem_cap: 177, True_rem_cap: 177, charge Accum: 65530\n",
                                "BMU: DoD0: 12736, Present Dod: 10139, PassedChg: 65448, Res Scale:1000 ItMisc :14850, Qstart: 418\n"};

// [%08d] BMAN: Headroom R: Session Active: 121889 120890
// [%08d] BMAN: Headroom R: Headroom Error: 32mV vbatvss: 4129mV vdd_main: 4272mV vmid: 4386mV vchgin: 4426mV
// [%08d] BMAN: Headroom R: Target: 4409mV Compensation Proposed: 0mV
// [%08d] BMAN: Headroom L: Session Active: 121890 120889
// [%08d] BMAN: Headroom L: Headroom Error: 33mV vbatvss: 4134mV vdd_main: 4279mV vmid: 4384mV vchgin: 4432mV
// [%08d] BMAN: Headroom L: Target: 4409mV Compensation Proposed: 0mV
// [%08d] BMAN: Headroom: Session status: R : 2, L : 2 Ibatt L : 4, Ibatt R : 3
// [%08d] BMAN: Headroom: targetBoost:4409mV, measuredBoost:4409mV, ppChgIn:4959mV
// event.main_timer_cp,event.main_timer_cp,event.main_timer_cp,event.main_timer_cp,event.main_timer_cp

        static uint8_t count = 0;
        if (cmd_id == _BSV_L || cmd_id == _BSV_R)
        {
            uint8_t count_1 = (count++) % (CMD_LEN);//循环发送数据
            sprintf((char *)buffer_uart_debug_tx, _cmd[count_1]);

            // [00007891] BDATA: Get SysI<bsys-R-BA:6083738A10AF-CA:6CB1338FE51E-FV:65.1.50-FU:0.0.0-HV:2M: UpdFrom N, or Apply N, or Err N [FUMAct 0, BM_FEL 1, VBUS 1, SOC 100, BudsStable 0]
            // [00007939] TRISTAR: id = 20 00 00 00
            // [00007939] RP: Bottom/Acc1 ID: 20 00 00 00 00 00
            // [00007940[00007945] RP: DP (DN source on): 0000
            // [00007947] RP: ADC BID: 0, Orient: 1, voltage: 0, 0
            // [00007947] PM: BRICK ID 0
            // [00007947] PM: Check USB
            // [00007947] BRD: USected!
            // [00007947] FP: eParamGetFn 1
            // [00008000] RP: USB init, bcen=1

            uart_debug_send(buffer_uart_debug_tx, strlen((char *)buffer_uart_debug_tx));
        }
    }
#endif

    if(cmd_id==_TUNNEL)
    {
        delay_ms(1);
        sprintf((char *)buffer_uart_debug_tx,"[00015234] TUNNEL: OPEN\n");
        uart_debug_send(buffer_uart_debug_tx, strlen((char *)buffer_uart_debug_tx));
        dfu_case_manage.step = _dfu_step_tx_01_00_step0_bootloader_initialized;
        dfu_case_manage.dfu_device = _dfu_device_bud;
        dfu_case_tx(dfu_case_manage.step);
        // is_handle_1 = 1;
    }
    if(cmd_id == _EAS_1)
    {
        dfu_case_manage.step = _dfu_step_tx_01_00_step0_bootloader_initialized;
        dfu_case_tx(dfu_case_manage.step);
        // is_handle_1 = 1;
    }

    // if(is_handle_1 || is_handle)
    // {
    //     // stop_cmd_recv_timer();
    // }
}




