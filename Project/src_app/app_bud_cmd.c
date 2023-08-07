
#include "app_bud_cmd.h"

#define bud_num_left 0
#define bud_num_right 1
#define bud_str_load_len_base 3
#define bud_str_total_len_base 6

const uint8_t case_fw_versino[3]={1,9,4};
const uint8_t case_hw_versino[3]={0,0,1};

typedef struct _bud_cmd
{
    uint8_t head1;//0xFF
    uint8_t head2;//0xBC
    uint8_t total_len_h;
    uint8_t total_len_l;
    uint8_t seq;
    uint8_t cmd;
    uint8_t load_len_h;
    uint8_t load_len_l;
    uint8_t load[BUD_TX_LOAD_SIZE];
    uint8_t crc;
    uint8_t total_len;// load_en + 6
    uint8_t load_len;//cmd + load_en(2) + load
    uint8_t rx_buffer[BUD_RX_BUFFER_SIZE];
    uint16_t rx_total_len;// load_en + 6
    uint16_t rx_buffer_counter;// load_en + 6
} BUD_CMD_T;

void uint16ouint8_t(uint16_t data16,uint8_t *datah,uint8_t *datal)
{
    *datah=data16>>8;
    *datal=data16;
}

void uint8touint16(uint16_t *data16,uint8_t datah,uint8_t datal)
{
    *data16= (((uint16_t)datah)<<8) + datal;
}

BUD_CMD_T bud_str_left;
BUD_CMD_T bud_str_right;
void bud_cmd_init(void)
{
    bud_str_left.head1 = BUD_CMD_HEAD1;
    bud_str_left.head2 = BUD_CMD_HEAD2;
    bud_str_left.seq = 2;
    bud_str_left.rx_total_len = 0;
    bud_str_left.rx_buffer_counter=0;
    
    bud_str_right.head1 = BUD_CMD_HEAD1;
    bud_str_right.head2 = BUD_CMD_HEAD2;
    bud_str_right.seq = 2;
    bud_str_right.rx_total_len = 0;
    bud_str_right.rx_buffer_counter=0;
}

uint8_t bud_crc(uint8_t pData[], uint16_t len)
{
    uint8_t u8Crc;	
    uint16_t i;
    uint16_t j;	
    u8Crc = 0;//一个字节均为0
    for(i=0; i<len; i++)//字节循环
    {  
        u8Crc ^= pData[i];//与0异或是自己本身，取得第一个字节
        for(j=0;j<8;j++)//计算循环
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

uint8_t get_case_bat(void)
{
    return 50;
}

uint8_t get_case_charge_status(void)
{
    return 1;
}

uint8_t get_bud_charge_status(uint8_t bud)
{
    uint8_t bud_charge_status;
    if(bud_num_left == bud)
    {
        bud_charge_status =1;
    }
    else
    {
        bud_charge_status =1;
    }
    return bud_charge_status;
}

uint8_t get_case_lid_status(void)
{
    return 1;//1 open,0 close
}

void bud_cmd(uint8_t bud,bud_cmd_t cmd)
{
    BUD_CMD_T *bud_str;
    
    if(bud_num_left == bud)
    {
        bud_str=&bud_str_left;
    }
    else
    {
        bud_str=&bud_str_right;
    }
    bud_str->head1 = BUD_CMD_HEAD1;
    bud_str->head2 = BUD_CMD_HEAD2;
    bud_str->seq += 1;
    bud_str->cmd = cmd;
    switch(cmd)
    {
        case cmd_bat:
            bud_str->load[0] = get_case_bat();
            bud_str->load[1] = get_case_charge_status();
            bud_str->load[2] = get_bud_charge_status(bud);
            bud_str->load_len= bud_str_load_len_base + 3;
            break;
        case cmd_case_lid:
            bud_str->load[0] = get_case_lid_status();
            bud_str->load_len= bud_str_load_len_base + 1;
            break;
        case cmd_case_ver:
            bud_str->load[0] = case_fw_versino[0];
            bud_str->load[1] = case_fw_versino[1];
            bud_str->load[2] = case_fw_versino[2];
            bud_str->load[3] = case_hw_versino[0];
            bud_str->load[4] = case_hw_versino[1];;
            bud_str->load[5] = case_hw_versino[2];;
            bud_str->load_len= bud_str_load_len_base + 6;
            break;
        case cmd_ping:
        case cmd_reset:
        default://无参数命令集合，直接发送
            bud_str->load_len= bud_str_load_len_base;
            break;
    }
    bud_str->total_len = bud_str->load_len + bud_str_total_len_base;
    bud_str->crc = bud_crc((uint8_t *)bud_str,bud_str->total_len -1);
    uint16ouint8_t(bud_str->total_len,&(bud_str->total_len_h),&(bud_str->total_len_l));
    uint16ouint8_t(bud_str->load_len,&(bud_str->load_len_h),&(bud_str->load_len_l));
    if(bud_num_left == bud)
    {
        uart_budL_send((uint8_t *)bud_str,(bud_str->total_len) - 1);
        uart_budL_send((uint8_t *)&bud_str->crc,1);
    }
    else
    {
        uart_budR_send((uint8_t *)bud_str,(bud_str->total_len) - 1);
        uart_budR_send((uint8_t *)&bud_str->crc,1);
    }
}

void buffer_remove_head(uint8_t *buffer,uint16_t buffer_len)
{
    uint16_t i;
    
    for(i=0;i<buffer_len;i++)
    {
        buffer[i]=buffer[i+1];
    }
}

void bud_cmd_rx(uint8_t bud)
{
    uint16_t rx_left;
    uint16_t rx_right;
    uint16_t i;
    uint16_t temp;
    
    if(bud_num_left == bud)
    {
        if( bud_str_left.rx_buffer_counter < BUD_RX_HEAD_BUFFER_LEN)
        {
            //每次固定接收6(BUD_RX_HEAD_BUFFER_LEN)字节，FF BC必须在此长度字节以内，如果FF BC被分割开，会接收失败
            //连续同时串口收发，会丢数据，需避免同时收发，未来考虑是否增加DMA，加快收发效率
            rx_left = uart_budL_receive_timeout(&(bud_str_left.rx_buffer[bud_str_left.rx_buffer_counter]),BUD_RX_HEAD_BUFFER_LEN,100);
            bud_str_left.rx_buffer_counter += rx_left;
            temp = bud_str_left.rx_buffer_counter;
            for(i=0;i<temp;i++)
            {
                if((bud_str_left.rx_buffer[0]==BUD_CMD_HEAD1)&&(bud_str_left.rx_buffer[1]==BUD_CMD_HEAD2))
                {
                }
                else
                {
                    //寻找FF BC固定头，删除buffer无用字节
                    bud_str_left.rx_buffer_counter -= 1;
                    buffer_remove_head(bud_str_left.rx_buffer,bud_str_left.rx_buffer_counter);
                }
            }
            if((bud_str_left.rx_buffer[0]==BUD_CMD_HEAD1)&&(bud_str_left.rx_buffer[1]==BUD_CMD_HEAD2))
            {
            }
            else
            {
                bud_str_left.rx_buffer_counter = 0;
            }
        }
        if( bud_str_left.rx_buffer_counter >= BUD_RX_HEAD_BUFFER_LEN)
        {
            uint8touint16(&(bud_str_left.rx_total_len),bud_str_left.rx_buffer[2],bud_str_left.rx_buffer[3]);
            if(bud_str_left.rx_total_len > BUD_RX_BUFFER_SIZE)
            {
                bud_str_left.rx_buffer_counter = 0;
                memset(bud_str_left.rx_buffer,0,sizeof(bud_str_left.rx_buffer));
                return;
            }
            if(bud_str_left.rx_total_len > BUD_RX_HEAD_BUFFER_LEN)
            {
                rx_left = uart_budL_receive_timeout(&(bud_str_left.rx_buffer[bud_str_left.rx_buffer_counter]),bud_str_left.rx_total_len-BUD_RX_HEAD_BUFFER_LEN,100);
                bud_str_left.rx_buffer_counter += rx_left;
            }
            if(bud_str_left.rx_buffer_counter >= bud_str_left.rx_total_len)
            {
                if(bud_crc(bud_str_left.rx_buffer,bud_str_left.rx_buffer_counter-1)==bud_str_left.rx_buffer[bud_str_left.rx_buffer_counter-1])
                {
                    uart_budL_send(bud_str_left.rx_buffer,bud_str_left.rx_total_len);//for debug,测试接收成功
                }
                uart_budL_rx_flush();
                bud_str_left.rx_buffer_counter = 0;
                bud_str_left.rx_total_len = 0;
            }
        }
    }
    else
    {
        if( bud_str_right.rx_buffer_counter < BUD_RX_HEAD_BUFFER_LEN)
        {
            //每次固定接收6(BUD_RX_HEAD_BUFFER_LEN)字节，FF BC必须在此长度字节以内，如果FF BC被分割开，会接收失败
            //连续同时串口收发，会丢数据，需避免同时收发，未来考虑是否增加DMA，加快收发效率
            rx_right = uart_budR_receive_timeout(&(bud_str_right.rx_buffer[bud_str_right.rx_buffer_counter]),BUD_RX_HEAD_BUFFER_LEN,100);
            bud_str_right.rx_buffer_counter += rx_right;
            temp = bud_str_right.rx_buffer_counter;
            for(i=0;i<temp;i++)
            {
                if((bud_str_right.rx_buffer[0]==BUD_CMD_HEAD1)&&(bud_str_right.rx_buffer[1]==BUD_CMD_HEAD2))
                {
                }
                else
                {
                    //寻找FF BC固定头，删除buffer无用字节
                    bud_str_right.rx_buffer_counter -= 1;
                    buffer_remove_head(bud_str_right.rx_buffer,bud_str_right.rx_buffer_counter);
                }
            }
            if((bud_str_right.rx_buffer[0]==BUD_CMD_HEAD1)&&(bud_str_right.rx_buffer[1]==BUD_CMD_HEAD2))
            {
            }
            else
            {
                bud_str_right.rx_buffer_counter = 0;
            }
        }
        if( bud_str_right.rx_buffer_counter >= BUD_RX_HEAD_BUFFER_LEN)
        {
            uint8touint16(&(bud_str_right.rx_total_len),bud_str_right.rx_buffer[2],bud_str_right.rx_buffer[3]);
            if(bud_str_right.rx_total_len > BUD_RX_BUFFER_SIZE)
            {
                bud_str_right.rx_buffer_counter = 0;
                return;
            }
            if(bud_str_right.rx_total_len > BUD_RX_HEAD_BUFFER_LEN)
            {
                rx_right = uart_budR_receive_timeout(&(bud_str_right.rx_buffer[bud_str_right.rx_buffer_counter]),bud_str_right.rx_total_len-BUD_RX_HEAD_BUFFER_LEN,100);
                bud_str_right.rx_buffer_counter += rx_right;
            }
            if(bud_str_right.rx_buffer_counter >= bud_str_right.rx_total_len)
            {
                if(bud_crc(bud_str_right.rx_buffer,bud_str_right.rx_buffer_counter-1)==bud_str_right.rx_buffer[bud_str_right.rx_buffer_counter-1])
                {
                    uart_debug_send(bud_str_right.rx_buffer,bud_str_right.rx_total_len);//for debug,测试接收成功
                }
                uart_budR_rx_flush();
                bud_str_right.rx_buffer_counter = 0;
                bud_str_right.rx_total_len = 0;
            }
        }
    }
}

void debugtobudL(void)
{
    uint16_t rx_len;
    uint8_t buffer[50];
    
    gpio_on(DEAD_CASE_L_PORT,DEAD_CASE_L_PIN);//LDO
    gpio_on(BOOST_EN_PORT,BOOST_EN_PIN);//BOOST 5V
    gpio_on(BOOST_EN_LEFT_PORT,BOOST_EN_LEFT_PIN);//boost en loadswitch
    gpio_on(BUD_PRECHG_LEFT_PORT,BUD_PRECHG_LEFT_PIN);//pre charge
    gpio_on(BUD_EN_LEFT_PORT,BUD_EN_LEFT_PIN);//bud en
    while(1)
    {
        rx_len = uart_debug_receive_timeout(buffer, sizeof(buffer), 10);
        if(rx_len)
        {
            uart_budL_send(buffer,rx_len);
        }
        rx_len = uart_budL_receive_timeout(buffer, sizeof(buffer), 10);
        if(rx_len)
        {
            uart_debug_send(buffer,rx_len);
        }
    }
}

void debugtobudR(void)
{
    uint16_t rx_len;
    uint8_t buffer[50];
    
    gpio_on(DEAD_CASE_L_PORT,DEAD_CASE_L_PIN);//LDO
    gpio_on(BOOST_EN_PORT,BOOST_EN_PIN);//BOOST 5V
    gpio_on(BOOST_EN_RIGHT_PORT,BOOST_EN_RIGHT_PIN);//boost en loadswitch
    gpio_on(BUD_PRECHG_RIGHT_PORT,BUD_PRECHG_RIGHT_PIN);//pre charge
    gpio_on(BUD_EN_RIGHT_PORT,BUD_EN_RIGHT_PIN);//bud en
    while(1)
    {
        rx_len = uart_debug_receive_timeout(buffer, sizeof(buffer), 10);
        if(rx_len)
        {
            uart_budR_send(buffer,rx_len);
        }
        rx_len = uart_budR_receive_timeout(buffer, sizeof(buffer), 10);
        if(rx_len)
        {
            uart_debug_send(buffer,rx_len);
        }
    }
}

void bud_cmd_test(void)
{
    uint8_t test_str[]={0xFF, 0xBC, 0x00, 0x09, 0x02, 0x5E, 0x00, 0x03 ,0xB6 };
    uint8_t test_str_bat[]={0xFF,0xBC,0x00,0x0C,0x45,0x54,0x00,0x06,0x0F,0x02,0x01,0xD5};
    __IO uint8_t crc;
		uint16_t det_coutn=0;
		
    crc = bud_crc(test_str,8);
//    debugtobudL();
    debugtobudR();
    while(1)
    {
        delay_ms(500);
        gpio_on(DEAD_CASE_L_PORT,DEAD_CASE_L_PIN);//LDO
        gpio_on(BOOST_EN_PORT,BOOST_EN_PIN);//BOOST 5V
        gpio_on(BOOST_EN_LEFT_PORT,BOOST_EN_LEFT_PIN);//boost en loadswitch
        gpio_on(BUD_PRECHG_LEFT_PORT,BUD_PRECHG_LEFT_PIN);//pre charge
        gpio_on(BUD_EN_LEFT_PORT,BUD_EN_LEFT_PIN);//bud en
        bud_cmd(bud_num_left,cmd_ping);
        bud_cmd_rx(bud_num_left);
    }
    while(1)
    {        
        delay_ms(500);
        gpio_on(DEAD_CASE_L_PORT,DEAD_CASE_L_PIN);//LDO
        gpio_on(BOOST_EN_PORT,BOOST_EN_PIN);//BOOST 5V
        gpio_on(BOOST_EN_RIGHT_PORT,BOOST_EN_RIGHT_PIN);//boost en loadswitch
        gpio_on(BUD_PRECHG_RIGHT_PORT,BUD_PRECHG_RIGHT_PIN);//pre charge
        gpio_on(BUD_EN_RIGHT_PORT,BUD_EN_RIGHT_PIN);//bud en
        bud_cmd(bud_num_right,cmd_ping);
        bud_cmd_rx(bud_num_right);
    }
    while(1)
    {
        lightning_en_cmd(ACC1_ID0_PORT,ACC1_ID0_PIN);
        lightning_en_cmd(ACC2_ID1_PORT,ACC2_ID1_PIN);
        
//        gpio_toggle(LED_RED_PORT,LED_RED_PIN);
//        gpio_toggle(LED_BLUE_PORT,LED_BLUE_PIN);
//        gpio_toggle(LED_GREEN_PORT,LED_GREEN_PIN);

        gpio_on(DEAD_CASE_L_PORT,DEAD_CASE_L_PIN);//LDO
        gpio_on(BOOST_EN_PORT,BOOST_EN_PIN);//BOOST 5V
        gpio_on(BOOST_EN_RIGHT_PORT,BOOST_EN_RIGHT_PIN);//boost en loadswitch
        gpio_on(BUD_PRECHG_RIGHT_PORT,BUD_PRECHG_RIGHT_PIN);//pre charge
        gpio_on(BUD_EN_RIGHT_PORT,BUD_EN_RIGHT_PIN);//bud en
        delay_ms(500);
//        uart_debug_send(test_str,9);
        //bud_cmd(bud_num_right,cmd_ping);
        uart_budL_send(test_str_bat,12);
        bud_cmd_rx(bud_num_right);
        
        
        lightning_en_cmd(ACC1_ID0_PORT,ACC1_ID0_PIN);
        lightning_en_cmd(ACC2_ID1_PORT,ACC2_ID1_PIN);
        
//        gpio_toggle(LED_RED_PORT,LED_RED_PIN);
//        gpio_toggle(LED_BLUE_PORT,LED_BLUE_PIN);
//        gpio_toggle(LED_GREEN_PORT,LED_GREEN_PIN);

        gpio_on(DEAD_CASE_L_PORT,DEAD_CASE_L_PIN);//LDO
        gpio_on(BOOST_EN_PORT,BOOST_EN_PIN);//BOOST 5V
        gpio_on(BOOST_EN_LEFT_PORT,BOOST_EN_LEFT_PIN);//boost en loadswitch
        gpio_on(BUD_PRECHG_LEFT_PORT,BUD_PRECHG_LEFT_PIN);//pre charge
        gpio_on(BUD_EN_LEFT_PORT,BUD_EN_LEFT_PIN);//bud en
//        delay_ms(500);
//        uart_debug_send(test_str,9);
        //bud_cmd(bud_num_left,cmd_ping);
        uart_budR_send(test_str_bat,12);
        bud_cmd_rx(bud_num_left);
    }
    while(1)
    {
        lightning_en_cmd(ACC1_ID0_PORT,ACC1_ID0_PIN);
        lightning_en_cmd(ACC2_ID1_PORT,ACC2_ID1_PIN);
        
//        gpio_toggle(LED_RED_PORT,LED_RED_PIN);
//        gpio_toggle(LED_BLUE_PORT,LED_BLUE_PIN);
//        gpio_toggle(LED_GREEN_PORT,LED_GREEN_PIN);

        gpio_on(DEAD_CASE_L_PORT,DEAD_CASE_L_PIN);//LDO
        gpio_on(BOOST_EN_PORT,BOOST_EN_PIN);//BOOST 5V
        gpio_on(BOOST_EN_LEFT_PORT,BOOST_EN_LEFT_PIN);//boost en loadswitch
        gpio_on(BUD_PRECHG_LEFT_PORT,BUD_PRECHG_LEFT_PIN);//pre charge
        gpio_on(BUD_EN_LEFT_PORT,BUD_EN_LEFT_PIN);//bud en
//        delay_ms(500);
//        uart_debug_send(test_str,9);
//        bud_cmd(bud_num_left,cmd_ping);
        bud_cmd_rx(bud_num_left);
    }
    while(1)
    {
        gpio_on(BUD_PRECHG_LEFT_PORT,BUD_PRECHG_LEFT_PIN);
        gpio_on(BUD_PRECHG_RIGHT_PORT,BUD_PRECHG_RIGHT_PIN);
			
        delay_10us(30);//300us
        while(GPIO_ReadInputDataBit(BUD_DET_RET_LEFT_PORT,BUD_DET_RET_LEFT_PIN)==1)
        {
                det_coutn++;
                delay_ms(1);
        }
        if(det_coutn>=2)
        {
            while(GPIO_ReadInputDataBit(BUD_DET_RET_LEFT_PORT,BUD_DET_RET_LEFT_PIN)==0)
            {
                gpio_on(BUD_PRECHG_LEFT_PORT,BUD_PRECHG_LEFT_PIN);
                gpio_on(BUD_PRECHG_RIGHT_PORT,BUD_PRECHG_RIGHT_PIN);
                delay_ms(100);
                uart_debug_send(test_str,9);
                bud_cmd(bud_num_left,cmd_ping);
                bud_cmd_rx(bud_num_left);
            }
        }
        det_coutn = 0;
//			
//				delay_ms(20);
//				while(GPIO_ReadInputDataBit(BUD_DET_RET_LEFT_PORT,BUD_DET_RET_LEFT_PIN)==0)
//				{
//						gpio_on(BUD_PRECHG_LEFT_PORT,BUD_PRECHG_LEFT_PIN);
//						gpio_on(BUD_PRECHG_RIGHT_PORT,BUD_PRECHG_RIGHT_PIN);
//						delay_ms(100);
//						uart_debug_send(test_str,9);
//						bud_cmd(bud_num_left,cmd_ping);
//						bud_cmd_rx(bud_num_left);
//				}
        gpio_off(BUD_PRECHG_LEFT_PORT,BUD_PRECHG_LEFT_PIN);
        gpio_off(BUD_PRECHG_RIGHT_PORT,BUD_PRECHG_RIGHT_PIN);
        delay_ms(250);
    }
}
