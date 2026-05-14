
#ifndef __APP_CONFIG_H__
#define __APP_CONFIG_H__


#define USE_COMP_DAC_6bit 1//[默认：1] 1:使用内部比较器
#define CASE_SLEEP_VERY_LONG_UPDATE_ADC 0//[默认：1] 1:长时间休眠，定时刷新电量 (有问题，读不出)
#define NO_WAKE_WHEN_FIRST_SLEEP 1//[默认：1] 1:解决bug-首次会唤醒
#define DEBUG_COMP_ADC 1
//----------------
// 硬件版本选择
//----------------
#define D1_GF 1                         //1:修改灯 G->B B->G
#define D1_GF_V1 0                      //1：高仿 1/2代 首版（200个，左右反/boost由bat提供）
// #define D1_GF_V3 0                   //1: 高仿 小3

#define PRO1_VER 1                      //1:修改灯 R->B B->R
// #define V3_VER 0                     //1:修改灯 R->B B->R

#define USE_CHG_ADC 1                   //[默认：1] 1：使用CHG adc(也是input，分时复用)

//----------------
#define UID_ENCRYPT 0                   //[默认：1] 1：启用UID加密
//----------------
#define DEBUG_NO_CP_MODE 0              //[默认：0]cp mode，否则debug mode
#define DEBUG_MODE_KEEP 1//             //长按复位不会修改调试模式
#if DEBUG_NO_CP_MODE
    #define DEBUG_UART_WHEN_CON_OUT 1     //[默认：0] 1：串口输出，CON没接时候，可以输出串口数据
#endif
#define TEST_DEBUG_UART_921600 0        //[默认：0] 1：测试921600波特率，方便调试cp串口数据
//----------------
#define _TEST_1 0                       //[默认：0]1:测试jtag--方便调试cmd
#define _TEST_2 0                       //[默认：0]1:测试!!!!
#define FAST_UPDATE_IN_CP 1             //[默认：1] 1：充电中，未满时，加速更新cp的电量（关盖时候，原来的要2分钟）
//----------------
#define TEST_SC7A20 0                   //[默认：0]1:测试!!!!
#define TEST_SH366 0                    //[默认：0]1:测试!!!!
#define WIRELESS_CHG_0POWER 1           //[默认：1]1:无线充-0电亮灯（0电上电，双击亮灯--adc_init会重置io中断，需要恢复）
#define SUPPORT_SH366 0                 //[默认：?]1:支持电量计
#define CLOSE_IIC_EACH_TIME 1           //[默认：1]1:每次设置完后，关闭iic    
#define BUD_FULL_JUDGE 1                //[默认：1] 1：bud满电判断  （充满状态3和100%） 
//-----减低待机功耗-----------
#define BUD_FULL_JUDGE_WAKEUP 1         //[默认：1] 1：唤醒重新判断（只要100%就行）（BUD_FULL_JUDGE：1）
#define CASE_SLEEP_LONG 1                //[默认：1] 1：仓休眠时间延长（减低功耗）
//----------------

//-------- CP显示优化 soc 温度 灯--------
#define TEMP_RANGE 1                      //[默认：1] 1：温度范围
#define CP_DATA_SHOW 1                  //[默认：1] 1: 优化cp数据显示


//--------温度 比较器电压--------
#define COMP_ADC 1                        //[默认：0] 1：使用COMP+ adc(也是input，分时复用) (仓/耳机温度)
#define FLASH_TEMP_OFF 1                         //[默认：1] 1：使用flash保存温度

// #define _FIX_BUG_1 1                    //[默认：1] 1： 40升级60卡死问题
#define CMD_DISCONN_TIMEOUT 1           //[默认：1] 1：cp指令断开延时判断（升级时候 cp的显示效果）

#define _TEST_5 1                       //[默认：1]使用，双击中断位置，避免休眠唤醒后出现中断 
#define _TEST_7 0                       //测试连续发送iic (SUPPORT_SH366:1)
#define IIC_INIT_ONCE 0                 //[默认：?] 1：iic初始化一次 (SUPPORT_SH366:1)
#define USE_IIC_RESET 1                 //[默认：1] 1：使用iic复位 (SUPPORT_SH366:1)
#define USE_SH366_IIC_PUSH_UP 0         //[默认：?] 1：
#define _TEST_9 0                       //[默认：0] 1：测试!!!!    

#define RECORD_CURRENT 1                //[默认：1] 1：记录耳机电量，用于判断是否满电
//------------------
#define BUD_CHG_CUTDOWN 1               //[默认：0] 1：bud充电，减少 (USE_3V_BOOST = 0)
#define TEST_BOOST_EN 1                 //[默认：0] 1: 调试boost_en = 0
//------------------
#define BUD_SLEEP_SUCESS 1              //[默认：1] 1：休眠发送确保成功
#define BUD_SLEEP_SUCESS_2 1            //[默认：1] 1：耳机休眠失败，不休眠
#define _TEST_8 0                       //[默认：0] 1：测试!!!! --加速测试
#define INCLUDE_CHARGE_ERR 1            //[默认：1] 1：充电状态判断-包含充电错误--解决低电流充电--导致充电器状态出错
#define NO_SLEEP_IN_WIRELESS_CHG 1      //[默认：1] 1：无线充--耳机不休眠
#define RESET_WHEN_CHARGE_AND_CLOSE 1   //[默认：0] 1：关盖时候，充电状态变化，重置发送（未验证）（解决无线充时候，弹窗）
#define _TEST_6 0                       //con in =0
#define _TEST_10 1                      //[默认：1] 1:无线充，放开限制--uart无法发送
#define BUD_ERR_CHG_IN 1                 //[默认：1] 1：耳机充电--错误，重新发送


//------------休眠时间----------------
#define TEST_BUD_FULL_JUDGE 0           //[默认：0] 1:测试直接让耳机满
#define TEST_NO_SLEEP_SEND 0            //[默认：0] 1：测试 ！！！！ 不发送耳机休眠
#define SLEEP_DET_BUDS_WAIT 1           //[默认：1] 1：耳机休眠检测(死等模式)
#define SLEEP_DET_BUDS_WAIT_ADC 1       //[默认：1] 1：耳机休眠检测(死等模式-adc模式) 0：（io模式）(SLEEP_DET_BUDS_WAIT:1)
#define SLEEP_DET_BUDS_WAIT_ADC_LONG 1  //[默认：1] 1：耳机休眠检测(死等模式-adc模式) 0：(SLEEP_DET_BUDS_WAIT:1)(长时间)
#define SLEEP_DET_BUDS_WAIT_ADC_LONG_P1 1               //[默认：1] 1：适配P1耳机反馈波形
#define SLEEP_DET_BUDS_WAIT_ADC_LONG_PULL_UP 0          //[默认：1] 1：上拉方式
#define TEST_SLEEP_DET_BUDS_WAIT_ADC_LONG_NO_WAKE 0     //[默认：0] 1：测试--不响应耳机的方波
#define NO_COMMU_WHEN_WAKEUP 0          //[默认：0] 1：唤醒后，不发送指令，解决唤醒问题（永久不唤醒，需要更新电量，未测）


#define SLEEP_DET_BUDS_WAIT_ADC_WHEN_LOW_BAT 1//[默认：1] 1：低电时使用adc检测
#define KEEP_SLEEP_WHEN_BAT_EMPTY_AND_TIMEOUT_WAKEUP 1//[默认：1] 1：低电时--定时唤醒-保持休眠
#define CASE_SLEEP_VERY_LONG 1//[默认：1] 1：长休眠 (覆盖CASE_SLEEP_LONG)

//------------------

// #define COMP_ADC 1                        //[默认：0] 1：使用COMP+ adc(也是input，分时复用) 

#define TEST_SLEEP 0                    //[默认：0] 1：休眠测试！！！！

#if DEBUG_NO_CP_MODE
#define TEST_GET_TEMP_CIRCLE 0          //[默认：0] 1：测试,获取温度 (测试用，只在cp模式下)
#endif

#define USE_3V_BOOST 1                  //[默认：0] 1：使用3v boost（在低电量时候使用，减小最后的消耗）
#if BUD_CHG_CUTDOWN
    #define USE_3V_BOOST 1                  //[默认：0] 1：使用3v boost（在低电量时候使用，减小最后的消耗）
    #define USE_3V_BOOST_SAVE 1             //[默认：0] 1：adc初始化-导致3v的io变0，需要做恢复动作
    #define USE_3V_BOOST_SEND_CMD 1         //[默认：0] 1：只用3V通讯（USE_3V_BOOST：1）
#endif

#define INORGE_BOOST_WHEN_CMD_SEND 0    //[默认：1] 1：发送指令，忽略boost（用于3v通讯）-（限制在gen1，处理耳机唤醒充电0电流问题）
#define FACTORY_SEND_ID 0               //[默认：1] 1：发送ID

//--------cp串口接收卡顿--------
#define DELAY_WHEN_CP_DFU 0             //[默认：0] 1：升级时候，cp下，延时-防止cp串口接收漏(不用)
#define CORRECT_WHEN_CP_DFU 0           //[默认：0] 1：升级时候，cp下，修改cp的<errer>（暂时无效）
#define NO_LR_UART_INT_WHEN_CP 1        //[默认：1] 1：cp接收时候，禁止LR中断（适用于921600的）
//----------------


#define CMD_DISCONN_TIMEOUT_BUG  1//[默认：1] 1：上电时候CP会变成通的bug    //显示cp缓存问题
//----------------
#define SUPPORT_P2 1                    //[默认：1] 1：使用P2协议（同时兼容P1）
#define SUPPORT_P2_USE_P1 0             //[默认：1] 1：使用1代协议
#define SUPPORT_P2_TEST 1               //[默认：0] 1：--测试P2协议
#define SUPPORT_P2_USE_100ms 0          //[默认：0] 1：测试，100ms发送一次
#define SUPPORT_P2_SEND_ONCE 0          //[默认：0] 1：测试。发送一次
#define SHOW_P2_STATE 1                 //[默认：0] 显示状态未知
#define SUPPORT_P2_TEST_1 1             // 测试
#define SUPPORT_P2_SLEEP_WAKEUP 1       // 测试休眠唤醒
#define SUPPORT_P2_6A_FIRST 1           // 增加6A初始化时候的处理
#define SUPPORT_P2_CMD12 1              // 绑定
#define  SUPPORT_P2_TEST_3V_BUG 1       //3V左右启动相反？

#define SUPPORT_P2_USE_3V_COUPLE 0 // couple时候用3V ？

#define SUPPORT_P2_58_FIRST_0 1 // 配对时候 ，58 03 后面的数据是0
//--------
//P2_FIRST_CONN P2_FIRST_CONN_NO_BLOCK  二选一
#define P2_FIRST_CONN 0         // 等待接收
#define P2_FIRST_CONN_NO_BLOCK 1//不阻塞，连接

#define P2_FIRST_CONN_250MS 1    // 250ms(出错时候，复位后，加速刷新)(耗时太长，会导致500ms触发，并被清除！！！)
#define P2_FIRST_CONN_00 1      // 未连接时候，只发送00 （P2_FIRST_CONN）
#define DEBUG_P2_FIRST_CONN_NO_BLOCK 1
#define P2_FIRST_CONN_NO_BLOCK_90_DELAY 0//按照波形，最开始延时发送
#define P2_FIRST_CONN_NO_BLOCK_90_TRY_RESET 1//90一直不通，重启


#define NO_RESET_OUTSIDE    1//无需复位（在状态机下复位）！！！！

//--------
#define P2_READ_64 0      // 使用64指令，会导致后面的收发失败？？？？？ ，首次读取一次
#define TEST_P2_READ_64 0 // 测试接收64指令（出错后补救）（P2_READ_64=1）
// #define TEST_P2_READ_64_3V 0    // 测试3V（和TEST_P2_READ_64 冲突，影响复位）
// #define TEST_P2_READ_64_3V_1 1    // 测试3V（替换复位操作）

#define TEST_P2_CMD12_RECV 0           //[默认：0] 1：测试：P2指令12接收13
#define SUPPORT_P2_58_03_COUPLE 1      // 未配对的耳机，原来上电时候发送，这里配对时候发送
#define DEBUG_BUD_STATE 1              // 调试耳机状态
#define SUPPORT_P2_UPDATE_WHEN_CLEAR 0 // 清除mac时候，更新5led(效果不好)
#define SUPPORT_P2_NO_WAIT_58_FLAG 1   // 不用等58标志---等待无效

#define SUPPORT_P2_DELAY_COUPLE_WHEN_CLEAR 1 // 清除mac后，延时配对,以便刷新led状态

#define SUPPORT_P2_CP_CMD 1 // 支持CP指令
#define P2_ERR_CHECK_COUPLE 1 // 配对时候，检查错误
#define P2_NO_COUPLE_WHEN_DISCONNECT 1 // 配对时候，需要两个耳机都通讯(出现一个耳机连续出错-部分指令正常？，暂不考虑单个耳机的配对)
#define P2_NO_COUPLE_WHEN_DISCONNECT_1 1//加强条件--需要1D接到41  (P2_FIRST_CONN , P2_FIRST_CONN_NO_BLOCK)
#define P2_CLEAR_FLAG_WHEN_SEND_DONE 1//每次发送完，清空90
#define P2_CMD12_CHECK 1//检查cmd12是否成功--退出循环

#define P2_CHECK_COUPLE_DONE 1//检查couple结束
#define BUG_BOOST_CHECK 1//检测不到boost为低压？？？？
// #define TEST_P2_FIRST_3V 1    // 

#define P2_FIRST_RECV_1D 1//通讯出错时候
#define DEBUG_P2_FIRST_RECV_1D 1
#define P2_NO_SEND_UNTILL_FIRST_OK 1//通讯出错时候，不发送指令
#define P2_CMDS_ONLY_ONE 1//只发送一次,00指令/12
#define TEST_BUD_BOOST_BUG 0//boost_en控制有问题（低电压导致boost_en不起作用？）
#define P2_ERR_CHAECK 1//检查错误--加快
#define P2_DELAY_CP 1//延时--兼容cp指令
#define P2_RESET_200MS 1//200ms后，恢复5V（P2_RESET_200MS_WAY_2=0时候有效）
#define P2_RESET_DELAY_TIME 220 //时间
#define P2_UPDATE_5V_WHEN_CONNECT 1//连接时候，更新5V(防止90指令成功，但是00失败，导致无法更新en_charge)
#define DEBUG_SHOW_P2_STATE 1//
#define P2_RESET_200MS_WAY_2 1//200ms后，恢复5V （方式2）（使用250ms的计时周期，使下次的指令更加及时（5V上升后可以立即发送））（使P2_RESET_200MS无效）

#define P2_RESET_IN_BLOCK 1//阻塞中--重启
#define P2_RESET_IN_BLOCK_NO_WAIT 1//重启，不等待(用定时的周期，可能不准)
#define P2_CHECK_00_WHEN_90_OK 1//1D收到41后，仍然检测00

//P2_USE_200MS P2_USE_200MS_1  二选一
#define P2_USE_200MS 1          // 使用200ms的计时周期
#define P2_USE_200MS_1 0          // 使用200ms的计时周期(修改maintimer)

//---------------
#define SUPPORT_3V_SINGLE 1 // 控制单个3V，不控制boost总开关
#define P2_3V_CHECK_INBOX 0 // 3V检测在盒(有问题)
#define TEST_P2_3V_CHECK_INBOX 0



#define P2_DISCONNECT_JUDGE 1//判断是否断开连接(重要！！ 影响到是否在线的判断)
#define P2_DISCONNECT_JUDGE_1 1//00连续断开，认为断线


#define TEST_P2_ERR_WHEN_COUPLE 1//禁止cmd_12时候接收CP串口

#define P2_SHOW_CMD13_TYPE 1
#define P2_HEAD_BUG 1//头部指令位置bug(只有间隔一段时间才发)
#define TEST_RECV_TIMER 1//（测试！！！！！！！）

//-----------------------------

// #define SUPPORT_P2_PRE 1
#if SUPPORT_P2_USE_P1
    #define SUPPORT_P2_DFU 0 
    #define SUPPORT_P2_CMD_TEST 0       //[默认：0] 1：改为P2指令
#else
    #define SUPPORT_P2_CMD_TEST 1       //[默认：0] 1：改为P2指令
    #define SUPPORT_P2_DFU 1            //[默认：1] 1：使用P2协议--升级（SUPPORT_P2_USE_P1：0）
#endif
//----------------
#define NO_SEND_LIST_WHEN_DISCONN 0     //[默认：1] 1：连接失败时候，指令集只发送首个
#define NO_SEND_LIST_WHEN_OUT_BOX 0     //[默认：1] 1：不在盒的指令列表，只发送一次 （有bug）
#define KEEP_SEND_WHEN_ERR 1            //[默认：0] 1：就算发送失败，仍继续发送
//----------------
#define CMD_96_P2 1                     //[默认：1] 1：使用P2协议--96指令

#define TEST_FACTORY_MODE 0             //[默认：0] 1：开始就进入工厂模式
#define TEST_CP_MODE_PASS_UART 0        //[默认：0] 1：测试CP模式，使用uart (注意，开启串口会影响快速充电器适配)
#define BREATH_MODE_2 1                 //[默认：1] 1：灯呼吸模式
#define SUPPORT_SC7A20_FACTORY 1        //[默认：1] 1：测试SC7A20--产测
#define SUPPORT_SELF_CP 1               //[默认：1] 1：量产-支持自己CP指令
#define TEST_ACC_VOL 0                  //[默认：0] 1：利用acc测试（上电时候）
#define TEST 0                          //[默认：0] 1：测试
#define TEST_BREATH_MAP 0               //[默认：0] 1：测试breath_map
#define BREATH_LED_ADJUST 1             //[默认：1] 1：breath led调节（定时增加一帧）
#define KEY_FIRST_PRESS 1               //[默认：1] 1：按键按下事件

#define CLEAR_CMD_UART 0                //[默认：0] 1：清除cmd的uart-便于调试

//----------------
#define FAST_BUD_OUT_LED 1              //[默认：1] 1：拿出耳机快速亮灯
#define BUD_CHECK_LED_FAST 1            //[默认：1] 1：耳机拿出，快速闪灯
//----------------


#if D1_GF

#define ACC_RECV 1                      //[默认：1] 1：acc协议分析
#define DEBUG_BUD_SN 0                  //[默认：0] 1：调试bud的sn
#define CHARGE_AUTO_TO_100 1            //[默认：1] 1: 充电自动到100%
#define BUD_CHECK_BY_ADC 0              //[默认：0] 1：使用bud adc判断耳机在盒（时间间隔，不是死等）效果稍差 
#define USE_UART_IDLE 1                 //[默认：0] 1：使用uart的ide接收
#define DEBUG_CP_DFU 1                  //[默认：0] 1：cp下看dfu debug日志
#define DFU_NO_LIMIT 1                  //[默认：1] 1：升级不限制条件--开盖/接cp等
#define RESEND_DFU_CMD 0                //[默认：0] 1：补发请求固件指令
#define TEST_DFU 0                      //[默认：0] 1：测试DFU,使用错误数据
#define BUD_SLEEP_WHEN_TIMEOUT 0        //[默认：0] 1：关盖超时时候，耳机休眠 0:正常通讯，等耳机满后才休眠
#define TEST_FACTORY_NO_LED 0           //[默认：0] 1：产测关闭led，用于测试开启时候的led
#define GEN1_SLEEP_SUPPORT 0            //[默认：1] 1：支持1代休眠
#define TWO_IWDG_TIMER 1                //[默认：1] 1：两种开门时间，平时8秒，休眠26秒
#define SEND_WITHOUT_BOOST 0            //[默认：0] 1：发送时候不打开boost
#define SUPPORT_SPLITE_UART 1           //[默认：1] 1：支持发包的uart
#define DELAY_LID_CLOSE 1               //[默认：1] 1：延时关盖
#define TEST_VER 0                      //[默认：0] 1：测试版本差异
#define RUN_CMD_WHEN_COUPLE 1           //[默认：1] 1：在配对时，运行cmd

#define SAVE_LED_STATE 0                //[默认：0] 1：保存灯的状态
#define LED_STATE_KEY_WAKEUP 1          //[默认：0] 1：灯的状态--按键唤醒时候

#define TEST_VER_NEW 0                  //[默认：0] 1：测试版本-设置一边为new
#define TEST_UNCOUPLE 0                 //[默认：0] 1：解绑
#define DELAY_CLOSE_BT_WHEN_PAIRING 1   //[默认：1] 1：配对时延时关闭蓝牙
#define KEEP_RADIO_ON_WHEN_BUD_IN 0     //[默认：0] 1：耳机进入后，保持蓝牙打开 --已有代码支持
#define SAVE_PAIR_STATE 0               //[默认：1] 1：休眠-保存配对状态
#define USE_ACC_CMD_1 0                 //[默认：0] 1：使用?苹果线协议
#define PAIR_ONLY_WHEN_KEY_RELEASE 0    //[默认：0] 1：按键释放后，才配对(长按重新配对时候，可能在中间会自动配对)

//----------------------
//  贴片使用
#define FACTORY_MODE_LED 0              //[默认：0] 1：工厂模式LED，用于贴片组装测试，不能使用
//----------------------
#define SAVE_SN_ALONE 1                 //[默认：1] 1：保存SN到独立flash
#define UPDATE_PAIR_STATE 1             //[默认：1] 1：开盖时候，根据reset更新pair状态
#define SEND_WHEN_BUD_SLEEP 1           //[默认：1] 1：耳机休眠时候，发送数据唤醒


#define USE_GF_P1 1                     //[默认：1] 1：pro设配
#define WAIT_5V 1                       //[默认：1] 1：5v检测时候等待
#define USE_GP0 0                       //[默认：0] 1：使用gp0中断（pro1）
#define LED_CHECK_CHARGE_EVENT 0        //[默认：0] 1：led显示使用charge事件 //太慢
#define USE_LED_CHG_EVENT_IN 1          //[默认：0] 1：使用event in(led)
#define DEBUG_BAT_SOC 0                 //[默认：0] xx：测试battery soc :xx
#define USE_CHARGE_ERR_CHECK 0          //[默认：0] 1：充电器错误检测
#define FAST_PRE_CHARGE_CLOSE 0         //[默认：1] 1：加快--预充电-关闭判断
#define DELAY_LED_ON_WHEN_CHAGER 1      //[默认：1] 1：插入充电，延时led on
#define CHECK_KEY_IN_50MS 1             //[默认：1] 1：50ms检测按键
#define LED_EVENT_LIMIT_WHEN_CON_IN 1   //[默认：1] 1：在con in的时候,led事件限制pre-chg
#define BUD_ROLE_CHG 0                  //[默认：0] 1：耳机角色切换(待测试--会出现 蓝牙升级时候，pending左右变动的问题)
#define BUD_SLEEP_LONG 1                //[默认：1] 1：cmd下休眠60s

//----------SC7A20-------------------
#define SC7A20_READ_IN_INTR 1           //[默认：1] 1：使用中断读取SC7A20
#define SC7A20_EN_CLOSE_DOULBLE_CLICK 1 //[默认：1] 1：双击关闭 ??
#define SC7A20_EN_CLOSE_IN_SLEEP 0      //[默认：0] 1：休眠-关闭SC7A20 --可以不用，因为ldo会关闭
#define TEST_SC7A20_CLICK 0             //[默认：0] 1：测试SC7A20的充电时候就可以触发
#define WIRE_SC7A20_CLICK 1             //[默认：1] 1：有线双击亮灯 （实测pro1有线线双击灯无反应--延续旧的产品做法，需要时候再修改）
#define USE_SC7A20_IIC_PUSH_UP 1        //[默认：1] 1：使用SC7A20的iic内部上拉--(用于去除外部上拉，解决外部上拉耗电问题)(和SH366共用)
                                        //（不用有时也能使用IIC，但是休眠唤醒后，可能IIC初始化失败）
#define SINGLE_CLICK_SC7A20 1           //[默认：1] 1：单击

#define COUPLE_WDG 1                    //[默认：1] 1：重置开启Watchdog


#define DISSCHARGE_400MAH_4350_MODE_1 1 //[默认：1/2] 1：放电曲线 2:平滑曲线

#define TODO_TEST 1 //!! （灯逻辑相关）
//-----------
//以下 -- 二选一
#define CON_IN_ACC 0                    //[默认：1] 1：插入电线，立即发送acc（解决原装线的问题，需要配合延时启动充电器）
#define USE_ACC_INPUT 1                 //[默认：0] 1：使用acc中断（苹果原装线，只对ACC1）
//
#define CON_IN_ACC_UPDATE_MAIN 0        //[默认：0] 1：在main里面更新,否则在定时器（有问题）
//-----------
#define SUPPORT_PRO1_CP 1               //[默认：1] 1：支持pro1的cp协议
#define SAVE_LAST_LED_FOR_BUD_IN 1       //[默认：1] 1：保存last led状态，耳机插入时用



#if SUPPORT_PRO1_CP
    #define USE_DEBUG_UART_921600 1     //921600
#else
    #define USE_DEBUG_UART_921600 0     //230400
#endif
// #define USE_DEBUG_UART_921600 0         //[默认：1] 1：使用debug uart 921600

#define SUPPORT_AUTO_CHANGE_CP_FACTORY 0 //[默认：1] 1：支持自动切换CP和量产波特率
#define FIRST_CONN_CMD 1                 //[默认：1] 1：首次连接，发送cmd
#define TEST_NO_DFU 0                    // 跳开DFU 测试

#if D1_GF_V1

#else
    //----------------
    //   高仿 1代    
    //----------------
    #define USE_USB 1                   //[默认：1] 1：使用USB
    #define USE_USB_CDC 1               //[默认：1] 1：USB枚举为CDC虚拟串口，与上位机通过虚拟COM口通讯；
                                        //         0：关闭CDC数据通路（USB枚举仍是CDC，但收发不挂入项目逻辑）
                                        //         切换：USB类层文件(usb_desc/prop/endp/conf)需要git checkout回退到HID
    #define LR_REVERSE 0                //[默认：0] 1：左右灯反转
    #define LOW_USB_VOL_NO_BOOST 1      //[默认：1] 1：USB低电压不启动boost(比如ACC失败时候，供电不够)  
                                            //插线时候，只有usb供电。用3v供电调试的话，需要设置为0 
                                          
    #define LOW_POWER_CONTROLL 0        //[默认：0] 1：低电量控制（5%以下）
    #define LOW_BAT_VOL_NO_BOOST 0      //[默认：0] 1：电池低电量不启动boost（3.1V以下）
    #define USE_BOOST_ADC 1             //[默认：1] 测试，使用BOOST-ADC
    
//----------------//1-2D  GF
    #define OCP_6280 1
    #define USE_400MAH_HI 1
    // #define STR_SN "H0GFGD1N21A"
    #define STR_SN "F99VTYCQG7"
    #define STR_USB_SN \
        'H', 0, '6', 0, 'R', 0, 'F', 0, 'Q', 0, 'J', 0, 'C', 0, '2', 0, '0', 0, 'C', 0, '6', 0, 'L', 0    \
        , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0


    #define VERSION_SHOW()\
        "XM-P1-GF V1.1.26 (" ##__DATE__ ##"-" ##__TIME__ ##")\n"           
#endif
#endif

// #else
// //----------------//1-2D
//     #define OCP_6280 0
//     #define USE_400MAH_HI 0
//     #define STR_SN "H04CGQD1N20A"
//     #define VERSION_SHOW()\
//         "XM-D1-CP V1.0.20 (" ##__DATE__ ##"-" ##__TIME__ ##")\n"    

//     #define TEST_AUTO_SEND 1           //[默认：0]1：测试自动发送，用于没有串口接收功能的旧板子
//     #if TEST_AUTO_SEND
//         #define VERSION_SHOW()\
//             "XM-D1-CP*1K V1.0.20(" ##__DATE__ ##"-" ##__TIME__ ##")\n"        
//     #endif
// #endif
//----------------

//----------------
// 数据显示
//----------------
#define DEBUG_UART_DATA 1               //[默认：0] 1: 串口数据字符串格式
#define DEBUG_UART_CMD_FILTER 0         //[默认：0] 1：过滤串口数据，只显示CP的串口数据

#define DEBUG_UART_FULL 0               //[默认：1] 1：通讯debug数据 --
#define DEBUG_MASTER 1                  //[默认：0] 显示耳机主从
#define DEBUG_SHOW_LAST_CMD 1           //[默认：0] 1：显示指令号（多个指令一起，只显示最后一个），方便调试
//----------------
#define PAIR_BUG_1 1                    //[默认：1] 配对时候耳机主从
#define COUPLE_BUG 0                    //[默认：1] 重置只用新的
#define SNED_SUCESS_BUG_1 1             //[默认：1] 确保发送成功部分--修复

#if DEBUG_NO_CP_MODE
    #define DEBUG_NO_ACC_CHECK 1         //[默认：0] 1：不检查ACC,使能串口
    #define DEBUG_FORBIT_JTAG 0        //[默认：1] 1：禁止JTAG
    // #define DEBUG_UART_WHEN_CON_OUT 1     //[默认：0] 1：串口输出，CON没接时候，可以输出串口数据
    // #define ACC_RECV 0
#else
    #define DEBUG_NO_ACC_CHECK 0         //[默认：0] 1：不检查ACC,使能串口
    #define DEBUG_FORBIT_JTAG 1        //[默认：1] 
    // #define DEBUG_UART_WHEN_CON_OUT 0     //[默认：0] 1：串口输出，CON没接时候，可以输出串口数据
#endif
// #define DEBUG_NO_ACC_CHECK 1         //[默认：0] 1：不检查ACC,使能串口
#if _TEST_1
    // #define USE_DEBUG_UART_921600 0     //230400
    #define DEBUG_FORBIT_JTAG 0        //[默认：1] 
#endif
    // #define DEBUG_FORBIT_JTAG 0        //[默认：1] 


#define IGNORE_EMPTY_WHEN_CHG_IN 1   //[默认：1] 1：仓低电量时候，插电可以给耳机充电
#define DFU_TO_LOW 0                 //[默认：0] 1：测试降级
#define CMD_DELAY_SHORT 1            //[默认：0] 1：通讯间隔10us（关注通讯问题）
//----------------
#define DEBUG_LED_RGB_JUDGE 0        //[默认：0] 1:开启led的颜色判断
#define DEBUG_DFU 1                  //[默认：0] 1：D8/D9
#define DEBUG_DFU_D9 0               //[默认：0] 1：D9数据

#define TEST_NO_SLEEP_DELAY 0        //[默认：0] 1：加速测试，休眠后唤醒，不做延时
#define TEST_SLEEP_SHORT 0           //[默认：0] 1：缩短长休眠时间




#define USE_DELAY_SEND_WHEN_5V_OFF 1 //[默认：1]发送前检测到boost-en关闭时候，先开启en，然后延时发送
#define USE_WAKEUP_DELAY 1           //[默认：1]使用唤醒延时
//----------------
// 二选一
#define MCO_MODE_1 0 //[默认：0]发送时候才开 - 需要延时 -失败率高点
#define MCO_MODE_2 1 //[默认：1]发送接收开启
//----------------

#define TEST_BAT_AD_ON 0            //[默认：0] 1：电池的ad常开，用于测试ad值
#define TEST_LED_BAT_FULL 0         //[默认：0] 测试，1:显示电池满电量
#define DEBUG_LED_DATA 1            //[默认：1] 1：DEBUG灯数据
#define DEBUG_LED_DATA_DRIVER 0     //[默认：0] 1：调试led的全部数据

#define DEBUG_BUD_ADC 1               // 调试，显示耳机adc
#define KEEP_SEND_WITHOUT_BUD_CHECK 1 //[默认：1] 每次发送，不用检测耳机在盒
#define TEST_CASE_NO_SUPPLY 0         // 测试，不检测尾插
#define DEBUG_CHG_SUCC 0              // 跳过chg检测
#define DEBUG_CON_SUCC 0              // 跳过con检测
#define DEBUG_BUD_SUCC 0              // 测试，跳过耳机检测
#define DEBUG_FAULT_SUCC 1            // 测试，跳过耳机出错检测

#define TEST_BAT_DETECT 0    //[默认：0] 测试，加快adc检测
#define TEST_OLD_BOARD 0     //[默认：0] 测试，旧版板子，开启boost相关的IO
#define DEBUG_FULL_BAT 0     //[默认：0] 测试，电池满电量
#define DEBUG_LOW_BAT 0      //[默认：0] 测试，电池low电量
#define USE_48MHZ_SYSCLK 1   //[默认：1] 1：使用48Mhz 0:64Mhz
#define USE_LPUART 0         //[默认：0] 使用lpuasrt
#define DEBUG_54_CMD 1       //[默认：0] 显示54命令
#define DEBUG_MAC 0          //[默认：0] 显示mac

// #define DEBUG_NO_USE_BUD_DET 1 //[默认：0] 禁止bud det部分，（硬件不稳定，影响调试）
#define DEBUG_STATE 1          //[默认：0] 调试-显示灯状态
#define USE_NEW_BORAD 1        //[默认：1] 新版子 1：使用
#define DEBUG_UART_SHORT 0     //[默认：0] 1：通讯debug数据缩短
#define DEBUG_BUD_BAT 1        //[默认：0] 1：调试耳机电量
#define DEBUG_IN_SLEEP 1       //[默认：0] 休眠模式下jlnk调试




extern unsigned char _debug;
#define DEBUG_LOG_EN(x) _debug = x;

#define DEBUG_LOG(s, ...)         \
    if (_debug)                   \
    {                             \
        printf(s, ##__VA_ARGS__); \
    }

#endif

#if DEBUG_CP_DFU
#define DEBUG_LOG_CP(s, ...)         \
    {                             \
        printf(s, ##__VA_ARGS__); \
    }
#endif
