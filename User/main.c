/*!
    \file    main.c
    \brief   ADC analog watchdog demo

    \version 2025-08-08, V2.4.0, firmware for GD32E23x
*/

/*
    Copyright (c) 2025, GigaDevice Semiconductor Inc.

    Redistribution and use in source and binary forms, with or without modification,
are permitted provided that the following conditions are met:

    1. Redistributions of source code must retain the above copyright notice, this
       list of conditions and the following disclaimer.
    2. Redistributions in binary form must reproduce the above copyright notice,
       this list of conditions and the following disclaimer in the documentation
       and/or other materials provided with the distribution.
    3. Neither the name of the copyright holder nor the names of its contributors
       may be used to endorse or promote products derived from this software without
       specific prior written permission.

    THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT,
INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT
NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY
OF SUCH DAMAGE.
*/

#include "gd32e23x.h"


#include "gd32e23x.h"
#include "b_clock.h"
#include "b_gpio.h"
#include "b_timer.h"
#include "st7735.h"


#include <stdio.h>
#include <stdbool.h> // 需要 bool 类型
#include "main.h"
#include "m_util.h"
#include "b_uart_all.h"
// #include "sys_user_time.h"
#include "lcd_ui.h"
#include "gnss_data.h" 

#include "display.h"
#include "SEGGER_RTT.h"

#include "param_store.h" 


volatile uint8_t CYCLE_FLAG;
extern volatile uint8_t countMs;

uint8_t flashCount;
uint8_t iconFlashFlag; //图标闪烁显示标志
uint8_t backlight_brightness; //背光亮度

static uint16_t ipDispCount; //IP地址显示计数
// extern bool area3_clear_flag; //区域3清空标志
// static uint8_t last_area3_mode = 0xFF; //上次区域3显示模式


// 定义全局参数变量
SystemParam_t g_sysParam;

//主题
uint8_t dispTheme; //主题
uint16_t write_count; //写入计数

// 1. 选择当前主题
const AppTheme *currentTheme = &theme_cyber; // 比如默认用赛博风

// static _sys_timestamp oldTime;

extern disp_refresh_flags_t dispReshow;
extern sys_info_frame_t  now_sys_info;
extern display_icon_t  iconDispStatus;
extern state_info_frame_t  now_state_info;
extern _time_information   now_time;

//区域3显示模式
extern uint8_t area3_disp_mode; //区域3显示模式 0:闹钟信息 1:IP地址
//0:简体日期 1:繁体日期 2:英文日期 3:日文日期 4:AP连接信息
extern uint8_t area2_date_mode; 
//背景刷屏标志
extern bool is_bg_refresh;

//显示开机界面
extern void display_show_boot_logo(const AppTheme* color);
extern void display_refresh(const AppTheme* color);
//按键处理
extern void b_key_process(void);
//获取按键状态
extern uint8_t b_get_key1_value(void);
extern uint8_t b_get_key2_value(void);

//变量初始化
extern void gnss_data_init(void);




//设置保存延时
static void set_save_delay(void)
{
    write_count = 10*100; //10秒
}


//主题切换选择
static const AppTheme* get_theme_info(void)
{
    currentTheme = &theme_cyber; //赛博霓虹 (Cyber Neon)

    if(dispTheme == 1){
        currentTheme = &theme_tron; //Arc
    }else if(dispTheme == 2){
        currentTheme = &theme_matrix;
    }else if(dispTheme == 3){
        currentTheme = &theme_amber;
    }else if(dispTheme == 4){
        currentTheme = &theme_holo;
    }else if(dispTheme == 5){
        currentTheme = &theme_arc;
    }else if(dispTheme == 6){
        currentTheme = &theme_industrial;
    }else if(dispTheme == 7){
        currentTheme = &theme_minimal_white;
    }
    
    else if(dispTheme == 8){
         //Arc
    }else if(dispTheme == 9){
        // currentTheme = &theme_morning; 
    }else if(dispTheme == 10){
        // currentTheme = &theme_icetech; //莫兰迪风格 (Morandi)
    }else if(dispTheme == 11){
         //工业风 (Industrial)
    }
    else if(dispTheme == 12){
       
    }else if(dispTheme == 13){
        
    }else if(dispTheme == 14){
       
    }else if(dispTheme == 15){
       
    }else if(dispTheme == 16){
        
    }   


	return currentTheme;
}



//按键处理函数
static void key_info_handle(void)
{
    b_key_process(); //按键处理key_

    uint8_t key1_value = b_get_key1_value();
    uint8_t key2_value = b_get_key2_value();


    if(key1_value == 1){
        // 循环调节亮度，步进20%
        backlight_brightness += 20;
        if(backlight_brightness == 102){
            backlight_brightness = 100; 
        }else if(backlight_brightness > 102){
            backlight_brightness = 2; 
        }
        backlight_set_percent(backlight_brightness);
    }
    
    if(key2_value == 1){
        ipDispCount = 3*100; //3秒后切回
        
    }else if(key2_value == 2){
        // 循环切换主题
        dispTheme++;
        if(dispTheme >= 8){
            dispTheme = 0;
        }
        is_bg_refresh = 1;
        set_save_delay();
    }
    
}

//区域3显示刷新
static void area3_disp_refresh(void)
{
    // if(now_state_info.net_status.ap_created){
    //     area3_disp_mode = 3; //配网IP显示
    //     return;
    // }

    if(ipDispCount > 0){
        ipDispCount--;
        area3_disp_mode = 1; //显示IP地址
    }else{
        area3_disp_mode = 0; //闹钟信息
        // uint8_t second = now_time.time.second;
        // // 总周期为 7 秒 (4秒 mode 0 + 3秒 mode 2)
        // uint8_t cycle_sec = second % 7; 
        
        // if (cycle_sec < 4) {
        //     // cycle_sec 在 0, 1, 2, 3 时 (共4秒) -> 日期显示
        //     area3_disp_mode = 0;  
        // } else {
        //     // cycle_sec 在 4, 5, 6 时 (共3秒) -> 闹钟信息显示
        //     area3_disp_mode = 2;
        // }
    }

    
}




//图标刷新处理
//          0:正常  
//          1:成功
//          2:告警
//          3:错误 
static void icon_refresh_handle(void)
{
    iconDispStatus.USB = 0;
    // if(now_sys_info.flag_bits.u_insert){
    //     iconDispStatus.USB = 0x08;
    // }
    iconDispStatus.TF = 0;
    // if(now_sys_info.flag_bits.tf_insert){
    //     iconDispStatus.TF = 0x08;
    // }

    iconDispStatus.ALARM = 0;
    if(now_sys_info.work_mode == WORK_MODE_ABNORMAL){
        iconDispStatus.ALARM = 0x08|0x04|0x03; //错误
    }else if(now_sys_info.flag_bits.rtc_status == 1){
        iconDispStatus.ALARM = 0x08|0x02; //告警
    }

    //热点
    iconDispStatus.HOTSPOT = 0;
    if(now_state_info.net_status.ap_created){
        iconDispStatus.HOTSPOT = 0x08;
    }

    //wifi
    iconDispStatus.WIFI = 0;
    if(now_state_info.net_status.wifi_set){//是否配置
        if(now_state_info.net_status.router_conn_status == 1 || //正在连接
           now_state_info.net_status.router_conn_status == 0){  //未开始
            iconDispStatus.WIFI = 0x08|0x04;//黑/白闪烁
        }else if(now_state_info.net_status.router_conn_status == 2){ //连接失败
            iconDispStatus.WIFI = 0x08|0x03;//红色告警
        }else{//连接成功
            iconDispStatus.WIFI = 0x08;
            if(now_state_info.net_status.ntp_sync_status == 1){ //正在同步
                iconDispStatus.WIFI = 0x08|0x04|0x01;//绿色闪烁
            }else if(now_state_info.net_status.ntp_sync_status == 2){ //同步失败
                iconDispStatus.WIFI = 0x08|0x02; //橙色告警
            }else if(now_state_info.net_status.ntp_sync_status == 3){ //同步成功
                iconDispStatus.WIFI = 0x08|0x01;//绿色
            }
        }
    }

    //播放
    iconDispStatus.MUSIC = 0;
    if(now_state_info.play_status.is_playing){ //是否正在播放
        iconDispStatus.MUSIC = 0x08|0x01; //绿色常亮
        if(now_state_info.play_status.bell_missing){ //铃音丢失
            iconDispStatus.MUSIC = 0x08|0x04|0x03;//红色闪烁
        }
        //铃音播放来源
        if(now_state_info.play_detail.bell_storage == 1){//TF卡
            if(now_sys_info.flag_bits.tf_insert){
                iconDispStatus.TF = 0x08;
            }else{
                iconDispStatus.TF = 0x08|0x02; //橙色告警
            }
        }else if(now_state_info.play_detail.bell_storage == 2){//U盘
            if(now_sys_info.flag_bits.u_insert){
                iconDispStatus.USB = 0x08;
            }else{
                iconDispStatus.USB = 0x08|0x02; //橙色告警
            }
        }
    }
}


//显示数据处理
static void displa_data_handle(void)
{
    flashCount++;
    if(flashCount < 30){
        iconFlashFlag = 1;
    }else if(flashCount < 50){
        iconFlashFlag = 0;
    }else{
        flashCount = 0;
    }
    icon_refresh_handle();
    area3_disp_refresh();

    //区域2 日期显示内容处理
    if(now_sys_info.work_mode == WORK_MODE_CONFIG){ //配置模式
        if(now_state_info.net_status.ap_created){ //热点已创建
            area2_date_mode = 4; //显示AP连接信息
            area3_disp_mode = 3; //配网IP显示
        }else{
            area2_date_mode = 5; //正在进入配置模式
            area3_disp_mode = 2; //正在进入配置模式
        }
    }else if(now_sys_info.work_mode == WORK_MODE_FACTORY){//厂测模式
        area2_date_mode = 7;
        area3_disp_mode = 4;   //显示RTC类型
    }else if(now_sys_info.work_mode == WORK_MODE_OTA){//OTA模式   
        area2_date_mode = 6;
    }else if(now_sys_info.work_mode == WORK_MODE_ABNORMAL){//异常模式   
        area2_date_mode = 8;
    }else{ //非配置模式 
        area2_date_mode = now_sys_info.language; 
    }
}    

//数据保存处理
static void data_save_handle(void)
{
    if(write_count == 0){
        return;
    }
    write_count--;
    if(write_count == 0){
        g_sysParam.dispTheme = dispTheme;

        Param_Save(&g_sysParam);
        // if (eeprom_write(&g_eeprom_data) == SUCCESS) {
        //     SEGGER_RTT_printf(0,"New data saved successfully.\n");
        // } else {
        //     SEGGER_RTT_printf(0,"Error: Failed to save data to Flash.\n");
        // }
    }
}


/*!
    \brief      初始化自由看门狗 (FWDGT)，超时时间约 512ms
    \param[in]  none
    \param[out] none
    \retval     none
*/
void fwdgt_init(void)
{
    /* GD32E23x FWDGT 使用 IRC40K (~40kHz)
       配置：256分频，Reload=2047
       超时时间 = (256 / 40000) * 2048 = 512ms */

#if defined(FWDGT_CFG_DEBUG_ENABLE)
    /* 如果你在调试时希望看门狗不复位系统（比如SWD冻结时不复位），可以启用调试冻结 */
    dbg_periph_disable(DBG_FWDGT_HOLD);
#else
    /* 正常运行时启用看门狗，调试时可冻结（根据需要选择） */
    dbg_periph_enable(DBG_FWDGT_HOLD);  // 调试时暂停FWDGT计数（推荐）
#endif

    /* 配置看门狗：512ms 超时 */
    fwdgt_config(0x7FF, FWDGT_PSC_DIV16);

    /* 启用看门狗 */
    fwdgt_enable();
}

/*!
    \brief      喂狗函数（刷新看门狗计数器）
    \param[in]  none
    \param[out] none
    \retval     none
*/
void fwdgt_feed(void)
{
    fwdgt_counter_reload();  // 写入重载密钥，刷新计数器
}

/*******************************************
函数名称：cycle_delay
功    能：10ms周期实现函数
参    数：无
返回值  ：无
********************************************/
static void cycle_delay(void)
{
   while(CYCLE_FLAG == 0){
    
   }
   CYCLE_FLAG=0;
}

int main(void)
{
//    uint8_t count=0;
    ipDispCount = 0;
    dispTheme = 0; //主题
    write_count = 0;//主题写入计数
    backlight_brightness = 80; //初始亮度
    gnss_data_init();


	systick_config();
    // 1. 上电后，读取参数
    Param_Init(&g_sysParam);

    // // m_bsp_drive_initialization();
    // if (eeprom_read(&g_eeprom_data) == SUCCESS) {
    //     // 成功读取到Flash中最新的数据
    //     SEGGER_RTT_printf(0,"Theme:%d\r\n",g_eeprom_data.data.dispTheme);
       
    // } else {
    //     g_eeprom_data.data.dispTheme=0;
    //     SEGGER_RTT_printf(0,"Loading default configuration.\n");
    // }
    SEGGER_RTT_printf(0,"Theme:%d\r\n",g_sysParam.dispTheme);
    dispTheme = g_sysParam.dispTheme; //主题
    if(dispTheme > 7){
        dispTheme = 0;
    }

    b_gpio_init();               //GPIO初始化
    backlight_control_init();
    ST7735_Init();               //初始化LCD屏

  
    display_show_boot_logo(get_theme_info());
    delay_1ms(2000);


    gnss_uart_init_all();
    gnss_uart_set_baudrate(115200, 1); // 切到115200并打开DMA

    fwdgt_init();

    while(1) {

        cycle_delay(); //10ms周期处理
       
        gnss_uart_main_process();

        key_info_handle();
        displa_data_handle();
        display_refresh(get_theme_info());


        data_save_handle();


        fwdgt_feed();
        

        // SEGGER_RTT_printf(0, "2Ms:%d\r\n",countMs);
        
    }
}


