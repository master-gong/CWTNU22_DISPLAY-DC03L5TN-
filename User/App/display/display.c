

#include <stdint.h>
#include "display.h"
#include <stdbool.h> // 需要 bool 类型
#include "lcd_ui.h"
#include "st7735.h"
#include "b_gpio.h"
#include "gnss_data.h"
#include "SEGGER_RTT.h"



// 方案 1：赛博霓虹 (Cyber Neon)
// 特点： 黑色背景，高对比度荧光色，秒数跳动感强，适合夜间。
const AppTheme theme_cyber = {
    .bg_color = RGB565(0, 0, 0),             // 纯黑背景

    .time_hm_color = RGB565(0, 255, 255),    // 青色 (时分)
    .time_sec_color = RGB565(0, 255, 0),     // 荧光绿 (秒) - 醒目

    .date_text_color = RGB565(200, 200, 200),// 亮灰 (日期)
    .week_text_color = RGB565(255, 0, 255),  // 品红 (星期) - 区分度高

    .bottom_timer_color = RGB565(255, 255, 0), // 黄色 (倒计时)
    .bottom_alarm_color = RGB565(100, 100, 100), // 暗灰 (设定值) - 次要信息

    // 图标配置 (正常=暗淡, 激活/警告=高亮)
    .icon_alarm   = { .normal = RGB565(80, 80, 80), .active = RGB565(255, 50, 50) },
    .icon_wifi    = { .normal = RGB565(80, 80, 80), .active = RGB565(255, 80, 0) },   
    .icon_hotspot = { .normal = RGB565(80, 80, 80), .active = RGB565(0, 150, 255) },
    .icon_music   = { .normal = RGB565(80, 80, 80), .active = RGB565(255, 0, 255) }
};

// 方案 2：TRON 蓝橙电光 (经典赛博朋克)
const AppTheme theme_tron = {
    .bg_color = RGB565(0, 8, 15),               // 极深蓝黑

    .time_hm_color = RGB565(0, 220, 255),      // TRON 电光蓝
    .time_sec_color = RGB565(255, 120, 0),     // 炙热橙 (秒超跳眼)

    .date_text_color = RGB565(0, 180, 230),
    .week_text_color = RGB565(255, 160, 50),

    .bottom_timer_color = RGB565(255, 180, 0),
    .bottom_alarm_color = RGB565(60, 100, 120),

    .icon_alarm   = { .normal = RGB565(0, 60, 80),   .active = RGB565(255, 80, 0) },
    .icon_wifi    = { .normal = RGB565(0, 60, 80),   .active = RGB565(0, 255, 255) },
    .icon_hotspot = { .normal = RGB565(0, 60, 80),   .active = RGB565(0, 200, 255) },
    .icon_music   = { .normal = RGB565(0, 60, 80),   .active = RGB565(255, 140, 0) }
};

// 方案 3：矩阵绿 (Matrix Green) - 经典黑客风
const AppTheme theme_matrix = {
    .bg_color = RGB565(0, 0, 0),

    .time_hm_color = RGB565(0, 255, 130),      // 经典矩阵绿
    .time_sec_color = RGB565(100, 255, 170),   // 稍浅一点的绿，让秒更跳

    .date_text_color = RGB565(0, 180, 100),
    .week_text_color = RGB565(0, 220, 120),

    .bottom_timer_color = RGB565(0, 255, 180),
    .bottom_alarm_color = RGB565(0, 100, 60),

    .icon_alarm   = { .normal = RGB565(0, 60, 40),   .active = RGB565(255, 50, 50) },
    .icon_wifi    = { .normal = RGB565(0, 60, 40),   .active = RGB565(0, 255, 100) },
    .icon_hotspot = { .normal = RGB565(0, 60, 40),   .active = RGB565(0, 200, 255) },
    .icon_music   = { .normal = RGB565(0, 60, 40),   .active = RGB565(100, 255, 150) }
};

// 方案 4：复古琥珀 (Amber Retro)
// 特点：像老式计算器/电子表那种暖橙+黑对比，怀旧又清晰
const AppTheme theme_amber = {
    .bg_color = RGB565(0, 0, 0),               // 纯黑

    .time_hm_color = RGB565(255, 180, 50),     // 琥珀橙 (时分)
    .time_sec_color = RGB565(255, 100, 0),     // 更深的橙红 (秒，跳动感)

    .date_text_color = RGB565(255, 160, 60),
    .week_text_color = RGB565(255, 200, 100),

    .bottom_timer_color = RGB565(255, 220, 120),
    .bottom_alarm_color = RGB565(120, 80, 40),

    .icon_alarm   = { .normal = RGB565(80, 50, 20),  .active = RGB565(255, 80, 0) },
    .icon_wifi    = { .normal = RGB565(80, 50, 20),  .active = RGB565(255, 180, 50) },
    .icon_hotspot = { .normal = RGB565(80, 50, 20),  .active = RGB565(255, 120, 0) },
    .icon_music   = { .normal = RGB565(80, 50, 20),  .active = RGB565(255, 200, 80) }
};


// 方案 5：全息紫电 (Hologram Purple)
const AppTheme theme_holo = {
    .bg_color = RGB565(5, 0, 15),

    .time_hm_color = RGB565(140, 50, 255),     // 全息紫
    .time_sec_color = RGB565(0, 255, 255),     // 突然跳青色 (超强跳跃感)

    .date_text_color = RGB565(180, 100, 255),
    .week_text_color = RGB565(100, 255, 255),

    .bottom_timer_color = RGB565(0, 255, 200),
    .bottom_alarm_color = RGB565(80, 40, 120),

    .icon_alarm   = { .normal = RGB565(60, 20, 100),  .active = RGB565(255, 0, 255) },
    .icon_wifi    = { .normal = RGB565(60, 20, 100),  .active = RGB565(0, 255, 255) },
    .icon_hotspot = { .normal = RGB565(60, 20, 100),  .active = RGB565(150, 50, 255) },
    .icon_music   = { .normal = RGB565(60, 20, 100),  .active = RGB565(0, 200, 255) }
};


// 方案 6：钢铁侠 HUD (Iron Man Arc Reactor Style)
const AppTheme theme_arc = {
    .bg_color = RGB565(0, 5, 15),

    .time_hm_color = RGB565(0, 180, 255),      // 弧形反应堆蓝
    .time_sec_color = RGB565(0, 255, 255),     // 更亮的天蓝 (秒像能量脉冲)

    .date_text_color = RGB565(0, 200, 255),
    .week_text_color = RGB565(100, 255, 255),

    .bottom_timer_color = RGB565(0, 255, 200),
    .bottom_alarm_color = RGB565(0, 100, 140),

    .icon_alarm   = { .normal = RGB565(0, 60, 100),  .active = RGB565(255, 50, 50) },
    .icon_wifi    = { .normal = RGB565(0, 60, 100),  .active = RGB565(0, 255, 255) },
    .icon_hotspot = { .normal = RGB565(0, 60, 100),  .active = RGB565(0, 220, 255) },
    .icon_music   = { .normal = RGB565(0, 60, 100),  .active = RGB565(100, 255, 255) }
};

// 方案 7：工业警告 (Industrial High-Vis)
// 风格： 硬核、施工现场风、高警示度。 设计思路： 模仿工程仪表或卡特彼勒（CAT）设备的风格。黑黄配色是警示度最高的组合，如果你的设备是用在车间、户外或需要一眼看清的场合，这个最合适。
const AppTheme theme_industrial = {
    .bg_color = RGB565(10, 10, 10),          // 沥青黑

    .time_hm_color = RGB565(255, 215, 0),    // 工业黄 (时分)
    .time_sec_color = RGB565(255, 69, 0),    // 警戒橙 (秒)

    .date_text_color = RGB565(128, 128, 128),// 铁灰 (日期)
    .week_text_color = RGB565(255, 255, 0),  // 黄色 (星期)

    .bottom_timer_color = RGB565(255, 255, 255), // 白色 (倒计时 - 强对比)
    .bottom_alarm_color = RGB565(50, 50, 50),    // 深灰背景块效果 (需配合背景绘制)

    // 图标配置 (高反差)
    .icon_alarm   = { .normal = RGB565(60, 60, 0),    .active = RGB565(255, 0, 0) },     // 红色报警
    .icon_wifi    = { .normal = RGB565(60, 60, 0),    .active = RGB565(0, 255, 255) },   // 青色
    .icon_hotspot = { .normal = RGB565(60, 60, 0),    .active = RGB565(255, 140, 0) },   // 深橙
    .icon_music   = { .normal = RGB565(60, 60, 0),    .active = RGB565(255, 255, 255) }  // 白
};


// 方案 8：纯白极简 (Pure Minimal White)
// 特点：接近苹果/小米默认表盘的极简白，最高级感与可读性
const AppTheme theme_minimal_white = {
    .bg_color = RGB565(0, 0, 0),               // 仍然纯黑背景（OLED护眼）

    .time_hm_color = RGB565(255, 255, 255),    // 纯白 (时分)
    .time_sec_color = RGB565(180, 255, 220),   // 极淡薄荷绿 (秒，轻微跳动)

    .date_text_color = RGB565(200, 200, 200),
    .week_text_color = RGB565(220, 220, 220),

    .bottom_timer_color = RGB565(255, 255, 180), // 极淡黄
    .bottom_alarm_color = RGB565(120, 120, 120),

    .icon_alarm   = { .normal = RGB565(90, 90, 90),   .active = RGB565(255, 100, 100) },
    .icon_wifi    = { .normal = RGB565(90, 90, 90),   .active = RGB565(100, 255, 255) },
    .icon_hotspot = { .normal = RGB565(90, 90, 90),   .active = RGB565(100, 180, 255) },
    .icon_music   = { .normal = RGB565(90, 90, 90),   .active = RGB565(180, 255, 180) }
};



display_icon_t     iconDispStatus; //图标显示状态
is_display_icon_t  isIconDisplay;  //图标是否显示状态

extern uint8_t iconFlashFlag; //图标闪烁显示标志
extern _time_information now_time;
extern state_info_frame_t  now_state_info;
extern alarm_info_frame_t  now_alarm_info;
extern sys_info_frame_t    now_sys_info; //系统信息

extern uint8_t gnss_frame_received; //通讯帧收到标志

static uint8_t last_alarm_count = 0; //上次闹钟数量
//static uint8_t oldTimeSec;

disp_refresh_flags_t dispReshow;  //刷新标志

//背景刷屏标志
bool is_bg_refresh = false;




//区域3显示模式
uint8_t area3_disp_mode; //区域3显示模式 0:闹钟信息 1:IP地址 2:正在进入配置模式 3:配置模式IP 
//区域3清空标志
static uint8_t last_area3_mode = 0xFF; //上次区域3显示模式
//闹钟倒计时显示模式
static uint8_t last_alarm_count_disp_mode = 0xFF; 
//闹钟倒计时记录值
static uint8_t last_alarm_count_disp_value = 0xFF; 
//闹钟时间记录值
static uint8_t last_alarm_hour_bcd, last_alarm_min_bcd, last_alarm_sec_bcd; 

//上一次的语言
// uint8_t last_language = 0xFF; //上一次的语言
//区域2 日期显示内容
//0:简体日期 1:繁体日期 2:英文日期 3:日文日期 4:AP连接信息 5:正在进入配置模式 6:升级信息 7:厂测信息 8:异常模式
uint8_t last_area2_date_mode = 0xFF, area2_date_mode; 


//显示模式
//0:开机界面 1:正常模式 2:厂测模式 4:OTA升级模式 5:异常模式
uint8_t dispMode = 0, lastDispMode = 0xFF; 


extern const uint8_t imageLogo[];


//区域2显示
static void area2_time_disp_refresh(const AppTheme* color)
{
    uint8_t x=140,  y=27, tempData=0;
    // now_time.time.second = 0;
    // now_time.time.minute = 0;
    // now_time.time.hour = 0;
    //时间
    tempData =  now_time.time.second%16;
    LCD_ShowNum16x24(x, y+14, tempData, color->time_sec_color, color->bg_color );
    x-=15;
    tempData =  now_time.time.second/16;
    LCD_ShowNum16x24(x, y+14, tempData, color->time_sec_color, color->bg_color );
    x-=32;
    tempData =  now_time.time.minute%16;
    LCD_ShowTimeNum28x40(x, y, tempData, color->time_hm_color, color->bg_color);
    x-=26;
    tempData =  now_time.time.minute/16;
    LCD_ShowTimeNum28x40(x, y, tempData, color->time_hm_color, color->bg_color);
    x-=12;
    LCD_Show16x32(x, y+1, ICON_16x32_COLON, color->time_hm_color, color->bg_color );
    x-=24;

    if (now_sys_info.flag_bits.is_12H_format) {
        bool is_pm = 0;
        uint8_t tm_hour = now_time.time.hour/16 * 10 + now_time.time.hour%16;
		if(tm_hour > 12){
				tm_hour -= 12;
				is_pm = 1;
		}else if(tm_hour == 12){
				is_pm = 1;
		}else if(tm_hour == 0){
				tm_hour = 12;
				is_pm = 0;
		}else{
				is_pm = 0;
		}
        tempData = tm_hour % 10;
        LCD_ShowTimeNum28x40(x, y, tempData, color->time_hm_color, color->bg_color);
        x -= 26;
        tempData = tm_hour / 10;
        if (tempData == 0) {
                // 不显示十位的0
            ST7735_FillRect(x+20, y, 8, 40, color->bg_color); 
        } else {
                //LCD_ShowTimeNum28x40(x, y, 1, BLACK, color->bg_color);
            LCD_ShowTimeNum8x40(x+20, y, 0, color->time_hm_color, color->bg_color);
        }
        if(is_pm){
                x = 6;
                ST7735_FillRect(x, y+3, 13, 16, color->bg_color); 
                LCD_ShowNum8x16min(x, y+20, 16, color->time_hm_color, color->bg_color); //P
                x += 6;
                LCD_ShowNum8x16min(x, y+20, 17, color->time_hm_color, color->bg_color); //M
                
        }else{
                x = 6;
                ST7735_FillRect(x, y+20, 13, 16, color->bg_color); 
                LCD_ShowNum8x16min(x, y+3, 15, color->time_hm_color, color->bg_color); //A
                x += 6;
                LCD_ShowNum8x16min(x, y+3, 17, color->time_hm_color, color->bg_color); //M
                
        }
            


    } else {
        tempData = now_time.time.hour % 16;
        LCD_ShowTimeNum28x40(x, y, tempData, color->time_hm_color, color->bg_color);
        x -= 26;
        tempData = now_time.time.hour / 16;
        LCD_ShowTimeNum28x40(x, y, tempData, color->time_hm_color, color->bg_color);
    }

}
//区域2 日期显示
static void area2_date_disp_refresh(const AppTheme* color)
{
    uint8_t x=2,  y=77, tempData=0;
    //日期
    if(last_area2_date_mode != area2_date_mode){
        last_area2_date_mode = area2_date_mode;
        //清空日期显示区域
        ST7735_FillRect(0, 75, 159, 35, color->bg_color); 
    }
    switch(area2_date_mode){
        case 0: //简体日期
        case 1: //繁体日期
        case 3: //日文日期
        {
            tempData =  now_time.time.month/16;
            if(tempData){ 
                x=2; y=77;
                LCD_ShowNum16x24(x, y, tempData, color->date_text_color, color->bg_color );
                x+=16;
            }else{ //不显示首位0
                x=8; y=77;
            }
            tempData =  now_time.time.month%16;
            LCD_ShowNum16x24(x, y, tempData, color->date_text_color, color->bg_color );
            x+=18;
                // LCD_ShowNum16x24(x, y, 10, BLACK, color->bg_color );// -
                // x+=13;
            LCD_Show16x16(x, y+7,8, color->date_text_color, color->bg_color); //月
            x+=20;

            tempData =  now_time.time.day/16;
            LCD_ShowNum16x24(x, y, tempData, color->date_text_color, color->bg_color );
            x+=16;
            tempData =  now_time.time.day%16;
            LCD_ShowNum16x24(x, y, tempData, color->date_text_color, color->bg_color );
            x+=18;

            LCD_Show16x16(x, y+7, 14, color->date_text_color, color->bg_color); //日
            x+=24; 
            y+=7;
            tempData = now_time.time.week-1;
            if(now_sys_info.language == 0){ //中文显示
                LCD_Show16x16(x, y,16, color->week_text_color, color->bg_color); //周
                x+=16; 
                LCD_Show16x16(x, y,tempData, color->week_text_color, color->bg_color);
            }else if(now_sys_info.language == 1){ //繁体显示
                LCD_Show16x16(x, y,15, color->week_text_color, color->bg_color); //週
                x+=16; 
                LCD_Show16x16(x, y,tempData, color->week_text_color, color->bg_color);
            }else if(now_sys_info.language == 3){ //日文显示
                // LCD_Show8x16(x, y, 14, BLACK, color->bg_color); //(
                LCD_ShowChar8x16(x, y, '(', color->week_text_color, color->bg_color); 
                x+=9; 
                LCD_Show16x16(x, y,tempData+8, color->week_text_color, color->bg_color);
                x+=16;
                LCD_ShowChar8x16(x, y, ')', color->week_text_color, color->bg_color); //)
                
            }
            break;
        }
        case 2: //英文日期
        {
             x=20; y=80;
            //日
            tempData =  now_time.time.day/16 ;
            LCD_ShowChar8x16(x, y, tempData+'0', color->date_text_color, color->bg_color );
            
            x+=8;
            tempData =  now_time.time.day%16;
            LCD_ShowChar8x16(x, y, tempData+'0', color->date_text_color, color->bg_color );
            x+=12;
            //月份
            if(now_time.time.month == 0x01){ //1月
                LCD_ShowString8x16(x, y, "Jan", color->date_text_color, color->bg_color);
            }else if(now_time.time.month == 0x02){ //2月
                LCD_ShowString8x16(x, y, "Feb", color->date_text_color, color->bg_color);
            }else if(now_time.time.month == 0x03){ //3月
                LCD_ShowString8x16(x, y, "Mar", color->date_text_color, color->bg_color);
            }else if(now_time.time.month == 0x04){ //4月
                LCD_ShowString8x16(x, y, "Apr", color->date_text_color, color->bg_color);
            }else if(now_time.time.month == 0x05){ //5月
                LCD_ShowString8x16(x, y, "May", color->date_text_color, color->bg_color);
            }else if(now_time.time.month == 0x06){ //6月
                LCD_ShowString8x16(x, y, "Jun", color->date_text_color, color->bg_color);
            }else if(now_time.time.month == 0x07){ //7月
                LCD_ShowString8x16(x, y, "Jul", color->date_text_color, color->bg_color);
            }else if(now_time.time.month == 0x08){ //8月
                LCD_ShowString8x16(x, y, "Aug", color->date_text_color, color->bg_color);
            }else if(now_time.time.month == 0x09){ //9月
                LCD_ShowString8x16(x, y, "Sep", color->date_text_color, color->bg_color);
            }else if(now_time.time.month == 0x10){ //10月
                LCD_ShowString8x16(x, y, "Oct", color->date_text_color, color->bg_color);
            }else if(now_time.time.month == 0x11){ //11月
                LCD_ShowString8x16(x, y, "Nov", color->date_text_color, color->bg_color);
            }else if(now_time.time.month == 0x12){ //12月
                LCD_ShowString8x16(x, y, "Dec", color->date_text_color, color->bg_color);
            }
            x+=12;
            //年
            uint16_t year = 2000 + (now_time.time.year/16)*10 + (now_time.time.year%16);
            tempData = year / 1000;
            LCD_ShowChar8x16(x, y, tempData+'0', color->date_text_color, color->bg_color );
            x+=8;
            tempData = (year / 100) % 10;
            LCD_ShowChar8x16(x, y, tempData+'0', color->date_text_color, color->bg_color );
            x+=8;
            tempData = (year / 10) % 10;
            LCD_ShowChar8x16(x, y, tempData+'0', color->date_text_color, color->bg_color );
            x+=8;
            tempData = year % 10;
            LCD_ShowChar8x16(x, y, tempData+'0', color->date_text_color, color->bg_color );
            x+=8;
            LCD_ShowChar8x16(x, y, ',', color->date_text_color, color->bg_color); //,
            x+=12;
            //星期
            if(now_time.time.week == 1){//星期一 Monday
                LCD_ShowString8x16(x, y, "Mon", color->week_text_color, color->bg_color);
            }else if(now_time.time.week == 2){//星期二 Tuesday
                LCD_ShowString8x16(x, y, "Tue", color->week_text_color, color->bg_color);
            }else if(now_time.time.week == 3){//星期三 Wednesday
                LCD_ShowString8x16(x, y, "Wed", color->week_text_color, color->bg_color);
            }else if(now_time.time.week == 4){//星期四 Thursday
                LCD_ShowString8x16(x, y, "Thu", color->week_text_color, color->bg_color);
            }else if(now_time.time.week == 5){//星期五 Friday
                LCD_ShowString8x16(x, y, "Fri", color->week_text_color, color->bg_color);
            }else if(now_time.time.week == 6){//星期六 Saturday
                LCD_ShowString8x16(x, y, "Sat", color->week_text_color, color->bg_color);
            }else if(now_time.time.week == 7){//星期日 Sunday
                LCD_ShowString8x16(x, y, "Sun", color->week_text_color, color->bg_color);
            }
        }
            break;
        case 4: //AP连接信息
        {
            x=8; y=75;
            LCD_ShowString8x16(x, y, "SSID:", color->date_text_color, color->bg_color);
            x+= 8*5;
            LCD_ShowString8x16(x, y, "IOTTIMER_", color->week_text_color, color->bg_color);
            x+= 8*9;
            LCD_ShowString8x16(x, y, (const char *)now_sys_info.id, color->week_text_color, color->bg_color);
            x=8; y=91;
            LCD_ShowString8x16(x, y, "PASS:", color->date_text_color, color->bg_color);
            x+= 8*5;
            LCD_ShowString8x16(x, y, "12345678", color->week_text_color, color->bg_color);
        }
            break;
        case 5: //正在进入配置模式
            x=8; y=80;
            LCD_ShowString8x16(x, y, "Config mode...", color->date_text_color, color->bg_color);
            break;
        case 6: //6:升级信息 
        {
            x=8; y=80;
            //OTA状态  0:未开始 1:正在升级 2:升级成功 3:升级失败
            if(now_sys_info.flag_bits.ota_status == 0){
                LCD_ShowString8x16(x, y, "Upgrading...", color->date_text_color, color->bg_color);

            }else if(now_sys_info.flag_bits.ota_status == 1){
                LCD_ShowString8x16(x, y, "Upgrading: ", color->date_text_color, color->bg_color);
                tempData = now_sys_info.ota_progress/100;
                if(tempData != 0){
                    LCD_ShowChar8x16(x, y, tempData+'0', color->week_text_color, color->bg_color );
                    x+=8;
                }
                tempData = now_sys_info.ota_progress/10%10;
                if(tempData != 0){
                    LCD_ShowChar8x16(x, y, tempData+'0', color->week_text_color, color->bg_color );
                    x+=8;
                }
                tempData = now_sys_info.ota_progress%10;
                LCD_ShowChar8x16(x, y, tempData+'0', color->week_text_color, color->bg_color );
                x+=8;
                LCD_ShowChar8x16(x, y, '%', color->week_text_color, color->bg_color);

            }else if(now_sys_info.flag_bits.ota_status == 2){
                LCD_ShowString8x16(x, y, "Upgrade success", color->date_text_color, color->bg_color);

            }else if(now_sys_info.flag_bits.ota_status == 3){
                LCD_ShowString8x16(x, y, "Upgrade failed", color->date_text_color, color->bg_color);

            }
        }
            break;
        case 7: // 7:厂测信息
        {
            x=8; y=75;
            //0:未开始1:正在厂测 2:厂测成功 3:厂测失败
            if(now_sys_info.flag_bits.fac_status == 0){
                LCD_ShowString8x16(x, y, "Testing...", color->date_text_color, color->bg_color);    
            }else if(now_sys_info.flag_bits.fac_status == 1){
                LCD_ShowString8x16(x, y, "Testing...", color->date_text_color, color->bg_color); 
                x=8; y=91;
                //0:未开始  1:RTC时间显示 2:联网测试 3:系统音播4:TF卡测试 5:U盘测试
                if(now_sys_info.factory_progress == 1){
                    LCD_ShowString8x16(x, y, "RTC Time Test", color->week_text_color, color->bg_color); 
                }else if(now_sys_info.factory_progress == 2){
                    LCD_ShowString8x16(x, y, "Network Test ", color->week_text_color, color->bg_color); 
                }else if(now_sys_info.factory_progress == 3){
                    LCD_ShowString8x16(x, y, "Audio Test   ", color->week_text_color, color->bg_color); 
                }else if(now_sys_info.factory_progress == 4){
                    LCD_ShowString8x16(x, y, "TF Card Test ", color->week_text_color, color->bg_color); 
                }else if(now_sys_info.factory_progress == 5){
                    LCD_ShowString8x16(x, y, "U Disk Test  ", color->week_text_color, color->bg_color); 
                }

            }else if(now_sys_info.flag_bits.fac_status == 2){
                LCD_ShowString8x16(x, y, "All tests passed", color->date_text_color, color->bg_color);  
                if(now_sys_info.factory_progress == 6){
                    x=8; y=91;
                    LCD_ShowString8x16(x, y, "Auth Success ", color->week_text_color, color->bg_color); 
                }else{
                    x=8; y=91;
                    LCD_ShowString8x16(x, y, "             ", color->week_text_color, color->bg_color); 
                }
            }else if(now_sys_info.flag_bits.fac_status == 3){
                LCD_ShowString8x16(x, y, "Test failed     ", color->date_text_color, color->bg_color);   
            }
        }
            break;
        case 8:  //异常模式
            x=8; y=91;
            LCD_ShowString8x16(x, y, "Not certified", color->week_text_color, color->bg_color); 

            break;

    }


}

/**
 * @brief 辅助函数：显示一个 IP 地址的字节 (0-255)，正确处理前导零
 * @param x 当前X坐标
 * @param y 当前Y坐标
 * @param octet IP地址的单个字节 (0-255)
 * @param color 字体颜色
 * @param bgcolor 背景颜色
 * @return uint16_t 更新后的 X 坐标
 */
uint16_t DisplayIPPart(uint16_t x, uint16_t y, uint8_t octet, uint16_t color, uint16_t bgcolor)
{
    // 分离数字的每一位
    uint8_t hund = octet / 100;      // 百位
    uint8_t tens = (octet / 10) % 10; // 十位
    uint8_t units = octet % 10;       // 个位
    
    // ---------------------- 修正逻辑 ----------------------
    
    // 1. 显示百位 (只有当数字 >= 100 时才显示)
    if (hund != 0) {
        LCD_ShowChar8x16(x, y, hund+'0', color, bgcolor);
        
        x += 8;
    }
    
    // 2. 显示十位
    // 必须显示的条件：
    // a) 数字 >= 100 (hund != 0) - 例如 102，此时必须显示 0
    // b) 数字 >= 10 (octet >= 10) - 例如 99，此时必须显示 9
    if (hund != 0 || octet >= 10) {
        LCD_ShowChar8x16(x, y, tens+'0', color, bgcolor);
        
        x += 8;
    }
    
    // 3. 显示个位 (必须显示，即使数字是 0)
    LCD_ShowChar8x16(x, y, units+'0', color, bgcolor);
    x += 8;
    
    return x;
}

void DisplayIPAddress(uint16_t start_x, uint16_t start_y, uint8_t type, const AppTheme* color)
{
    uint16_t x = start_x; 
    uint16_t y = start_y;

    // 1. 显示 "IP:"
    //x = 8; y = 95 + 7;
    if(type == 0){
        LCD_ShowString8x16(x, y, "IP:", color->date_text_color, color->bg_color);
        x += 24;
    }else{
        LCD_ShowString8x16(x, y, "WEB:", color->date_text_color, color->bg_color);
        x += 32;
    }
    
    // 2. 循环显示四个 IP 段
    for (int i = 0; i < 4; i++)
    {
        // 显示 IP 段数字，并更新 X 坐标
        x = DisplayIPPart(x, y, now_state_info.clocknet_ip[i],  color->week_text_color, color->bg_color);
        
        // 如果不是最后一个段，显示点号 "."
        if (i < 3)
        {
            // 注意：您的原代码中点号占用了 5 像素的宽度，这里保持原逻辑。
            LCD_ShowChar8x16(x, y, '.', color->week_text_color, color->bg_color); // . (假设 10 是点号 '.' 的索引)
            
            x += 5; // 点号显示后，只移动 5 像素，而不是 8
        }
    }
}



//闹钟信息显示
static void alarm_info_disp_refresh(const AppTheme* color)
{
    uint8_t x, y, tempData1, tempData2;
    //1: ≥2天          In 3 days (17:00)
    //2: 1天～<2天     Tomorrow (17:00)
    //3: ≥2小时        In 5 hours (17:00)
    //4: 1小时～<2小时 In 1h 26m (17:00)
    //5: 10～59分钟    In 58 minutes (17:00)
    //6: 10～59秒      In 48 seconds (17:00)
    //7: 正在响铃      Ringing now
    uint8_t alarm_count_disp_mode =0;
    uint8_t alarm_count_disp_value =0;

    uint32_t secs = now_alarm_info.ringing_countdown;  // 总剩余秒数

    uint8_t days, hours, mins, sec;

    // if(now_state_info.play_status.is_playing){ //是否正在播放
    //     alarm_count_disp_mode = 7;      // Ringing now
    // }
    if(secs < 24*3600){ //小于24小时
        hours = (uint8_t)((secs / 3600) % 24);
        mins  = (uint8_t)((secs / 60) % 60);
        sec   = (uint8_t)(secs % 60);
        if (hours >= 2) {
            alarm_count_disp_mode = 3;      // In X hours
            alarm_count_disp_value = hours;
        }else if (hours == 1) {
            alarm_count_disp_mode = 4;      // In 1h XXm
            alarm_count_disp_value = mins;  // 这里的 value 是“分钟数”
        }else if (mins > 0) {
            alarm_count_disp_mode = 5;      // In XX minutes
            alarm_count_disp_value = mins;
        }else if (sec > 0) {              // 10～59秒 或 1～9分钟时的秒
            alarm_count_disp_mode = 6;      // In XX seconds
            alarm_count_disp_value = sec;  // 注意：这里是总剩余秒数！
        }
    }else{ //大于24小时
        //闹钟时间
        uint8_t alarm_hour = now_alarm_info.hour_bcd/16*10 + now_alarm_info.hour_bcd%16;
        uint8_t alarm_min = now_alarm_info.minute_bcd/16*10 + now_alarm_info.minute_bcd%16;
        uint8_t alarm_sec = now_alarm_info.second_bcd/16*10 + now_alarm_info.second_bcd%16;
        uint32_t alarm_all_secs = (uint32_t)alarm_hour*3600 + (uint32_t)alarm_min*60 + alarm_sec;
        //剩余的时间
        uint32_t remain_secs = 0;
        if(alarm_all_secs < 24*3600){
            remain_secs = 24*3600 - alarm_all_secs;
        }
        secs += remain_secs;
        days  = (uint8_t)(secs / (3600*24));
        if (days > 1) {
            alarm_count_disp_mode = 1;      // In X days
            alarm_count_disp_value = days;
        }else{
            alarm_count_disp_mode = 2;      // Tomorrow
            alarm_count_disp_value = days;
        }

    }
    //显示类型变了，要刷新显示
    if(last_alarm_count_disp_mode != alarm_count_disp_mode){
        last_alarm_count_disp_mode = alarm_count_disp_mode;
        last_alarm_count_disp_value = 0xFF;
    }
    //闹钟时间变了
    if((last_alarm_hour_bcd != now_alarm_info.hour_bcd)||
        (last_alarm_min_bcd != now_alarm_info.minute_bcd)||
        (last_alarm_sec_bcd != now_alarm_info.second_bcd)){
            // last_alarm_hour_bcd = now_alarm_info.hour_bcd;
            // last_alarm_min_bcd = now_alarm_info.minute_bcd;
            // last_alarm_sec_bcd = now_alarm_info.second_bcd;
            last_alarm_count_disp_value = 0xFF;
    }

    if(last_alarm_count_disp_value != alarm_count_disp_value){
        last_alarm_count_disp_value = alarm_count_disp_value;
        x=12; y=109;
        if(alarm_count_disp_mode == 1){ // In X days =12+22+8+8+5+48= 103
            LCD_ShowString8x16(x, y, "In ", color->bottom_timer_color, color->bg_color);
            x+=24-2;
            tempData1 = alarm_count_disp_value/10%10;
            if(tempData1>0){
                LCD_ShowChar8x16(x, y, tempData1+'0', color->bottom_timer_color, color->bg_color );
                x+=8;
            }
            tempData2 = alarm_count_disp_value%10;
            LCD_ShowChar8x16(x, y, tempData2+'0', color->bottom_timer_color, color->bg_color );
            x+=8;
            LCD_ShowChar8x16(x, y, ' ', color->bottom_timer_color, color->bg_color );
            x+=5;
            LCD_ShowString8x16(x, y, "days  ", color->bottom_timer_color, color->bg_color);
            x+=8*6;
            if(tempData1==0){
                LCD_ShowChar8x16(x, y, ' ', color->bottom_timer_color, color->bg_color );
            }

        }
        else if(alarm_count_disp_mode == 2){ //Tomorrow =12+8*11=100
            LCD_ShowString8x16(x, y, "Tomorrow   ", color->bottom_timer_color, color->bg_color);

        }
        // else if((alarm_count_disp_mode == 2)|| //Tomorrow
        else if (alarm_count_disp_mode == 3){ //In X hours =12+22+8+8+5+48= 103
            LCD_ShowString8x16(x, y, "In ", color->bottom_timer_color, color->bg_color);
            x+=24-2;
            tempData1 = alarm_count_disp_value/10%10;
            if(tempData1>0){
                LCD_ShowChar8x16(x, y, tempData1+'0', color->bottom_timer_color, color->bg_color );
                x+=8;
            }
            tempData2 = alarm_count_disp_value%10;
            LCD_ShowChar8x16(x, y, tempData2+'0', color->bottom_timer_color, color->bg_color );
            x+=8;
            LCD_ShowChar8x16(x, y, ' ', color->bottom_timer_color, color->bg_color );
            x+=5;
            LCD_ShowString8x16(x, y, "hours ", color->bottom_timer_color, color->bg_color);
            x+=8*6;
            if(tempData1==0){
                LCD_ShowChar8x16(x, y, ' ', color->bottom_timer_color, color->bg_color );
            }

        }else if(alarm_count_disp_mode == 4){ //In 1h XXm =12+46+8+8+24= 98
            LCD_ShowString8x16(x, y, "In 1h ", color->bottom_timer_color, color->bg_color);
            x+=8*6-2;
            tempData1 = alarm_count_disp_value/10%10;
            if(tempData1>0){
                LCD_ShowChar8x16(x, y, tempData1+'0', color->bottom_timer_color, color->bg_color );
                x+=8;
            }
            tempData2 = alarm_count_disp_value%10;
            LCD_ShowChar8x16(x, y, tempData2+'0', color->bottom_timer_color, color->bg_color );
            x+=8;
            LCD_ShowString8x16(x, y, "m  ", color->bottom_timer_color, color->bg_color);
            x+=8*3;
            if(tempData1==0){
                LCD_ShowChar8x16(x, y, ' ', color->bottom_timer_color, color->bg_color);
            }

        }else if(alarm_count_disp_mode == 5){ //In XX minutes 12+22+8+8+5+48= 103
            LCD_ShowString8x16(x, y, "In ", color->bottom_timer_color, color->bg_color);
            x+=24-2;
            tempData1 = alarm_count_disp_value/10%10;
            if(tempData1>0){
                LCD_ShowChar8x16(x, y, tempData1+'0', color->bottom_timer_color, color->bg_color );
                x+=8;
            }
            tempData2 = alarm_count_disp_value%10;
            LCD_ShowChar8x16(x, y, tempData2+'0', color->bottom_timer_color, color->bg_color );
            x+=8;
            LCD_ShowChar8x16(x, y, ' ', color->bottom_timer_color, color->bg_color );
            x+=5;
            LCD_ShowString8x16(x, y, "min   ", color->bottom_timer_color, color->bg_color); 
            x+=8*6;
            if(tempData1==0){
                LCD_ShowChar8x16(x, y, ' ', color->bottom_timer_color, color->bg_color);
            }

        }else if(alarm_count_disp_mode == 6){ //In XX seconds =12+22+8+8+5+48= 103
            LCD_ShowString8x16(x, y, "In ", color->bottom_timer_color, color->bg_color);
            x+=24-2;
            tempData1 = alarm_count_disp_value/10%10;
            if(tempData1>0){
                LCD_ShowChar8x16(x, y, tempData1+'0', color->bottom_timer_color, color->bg_color );
                x+=8;
            }
            tempData2 = alarm_count_disp_value%10;
            LCD_ShowChar8x16(x, y, tempData2+'0', color->bottom_timer_color, color->bg_color );
            x+=8;
            LCD_ShowChar8x16(x, y, ' ', color->bottom_timer_color, color->bg_color );
            x+=5;
            LCD_ShowString8x16(x, y, "sec   ", color->bottom_timer_color, color->bg_color );
            x+=8*6;
            if(tempData1==0){
                LCD_ShowChar8x16(x, y, ' ', color->bottom_timer_color, color->bg_color);
            }
        }else{ //=12+8*11=100
            LCD_ShowString8x16(x, y, "N/A        ", color->bottom_timer_color, color->bg_color);
        }
        // else if(alarm_count_disp_mode == 7){ //Ringing now
        //     ST7735_FillRect(0, 109, 159, 18, color->bg_color); //清空区域3
        //     LCD_ShowString8x16(x, y, "Ringing now", color->bottom_timer_color, color->bg_color);
        //     return;
        // }   
            
        //闹钟时间变了
        if((last_alarm_hour_bcd != now_alarm_info.hour_bcd)||
            (last_alarm_min_bcd != now_alarm_info.minute_bcd)||
            (last_alarm_sec_bcd != now_alarm_info.second_bcd)){
            
            last_alarm_hour_bcd = now_alarm_info.hour_bcd;
            last_alarm_min_bcd = now_alarm_info.minute_bcd;
            last_alarm_sec_bcd = now_alarm_info.second_bcd;

            x=101;
            y -= 1;
            LCD_ShowNum8x16min(x, y, 13, color->bottom_alarm_color, color->bg_color); //(
            x+=5;
            tempData1 = now_alarm_info.hour_bcd/16;
            LCD_ShowNum8x16min(x, y, tempData1, color->bottom_alarm_color, color->bg_color );
            x+=6;
            tempData1 = now_alarm_info.hour_bcd%16;
            LCD_ShowNum8x16min(x, y, tempData1, color->bottom_alarm_color, color->bg_color );
            x+=6;
            LCD_ShowNum8x16min(x, y, 12, color->bottom_alarm_color, color->bg_color); //:
            x+=4;
            tempData1 = now_alarm_info.minute_bcd/16;
            LCD_ShowNum8x16min(x, y, tempData1, color->bottom_alarm_color, color->bg_color );
            x+=6;
            tempData1 = now_alarm_info.minute_bcd%16;
            LCD_ShowNum8x16min(x, y, tempData1, color->bottom_alarm_color, color->bg_color );
            x+=6;
            LCD_ShowNum8x16min(x, y, 12, color->bottom_alarm_color, color->bg_color); //:
            x+=4;
            tempData1 = now_alarm_info.second_bcd/16;
            LCD_ShowNum8x16min(x, y, tempData1, color->bottom_alarm_color, color->bg_color );
            x+=6;
            tempData2 = now_alarm_info.second_bcd%16;
            LCD_ShowNum8x16min(x, y, tempData2, color->bottom_alarm_color, color->bg_color );
            x+=6;
            LCD_ShowNum8x16min(x, y, 14, color->bottom_alarm_color, color->bg_color); //)   
        }
    }
}


//区域3显示
static void area3_disp_refresh(const AppTheme* color)
{
    uint8_t x=0, y=109;

    //区域3清空处理
    if(last_area3_mode != area3_disp_mode){
        last_area3_mode = area3_disp_mode;
        ST7735_FillRect(0, 109, 159, 18, color->bg_color); //清空区域3
        last_alarm_count_disp_mode = 0xFF;
        last_alarm_count_disp_value = 0xFF;
        last_alarm_hour_bcd = 0xFF;
        last_alarm_min_bcd = 0xFF;
        last_alarm_sec_bcd = 0xFF;
    }

    if(area3_disp_mode == 0){ //闹钟信息显示
        if(now_alarm_info.alarm_count > 0){
            alarm_info_disp_refresh(color);
            // x=12; y=109;
            // // LCD_ShowIcon16x16(x, y, ICON_16x16_TIMING, BLACK, color->bg_color); //闹钟图标
            // // x+=20;
            // uint16_t playHour = now_alarm_info.ringing_countdown/3600;
            // uint16_t playSec = now_alarm_info.ringing_countdown%3600;
            // tempData = playHour/100%10;
            // //if(tempData!=0){
            //     LCD_ShowChar8x16(x, y, tempData+'0', color->bottom_timer_color, color->bg_color );
            //     x+=8;
            // //}
            // tempData = (playHour/10)%10;
            // LCD_ShowChar8x16(x, y, tempData+'0', color->bottom_timer_color, color->bg_color );
            // x+=8;
            // tempData = playHour%10;
            // LCD_ShowChar8x16(x, y, tempData+'0', color->bottom_timer_color, color->bg_color );
            // x+=8;
            // LCD_ShowNum8x16min(x, y, 10, color->bottom_timer_color, color->bg_color); //H
            // x+=10;
            // tempData = playSec/1000%10;
            // LCD_ShowChar8x16(x, y, tempData+'0', color->bottom_timer_color, color->bg_color );
            // x+=8;
            // tempData = (playSec/100)%10;
            // LCD_ShowChar8x16(x, y, tempData+'0', color->bottom_timer_color, color->bg_color );
            // x+=8;
            // tempData = (playSec/10)%10;
            // LCD_ShowChar8x16(x, y, tempData+'0', color->bottom_timer_color, color->bg_color );
            // x+=8;
            // tempData = playSec%10;
            // LCD_ShowChar8x16(x, y, tempData+'0', color->bottom_timer_color, color->bg_color );
            // x+=8;
            // LCD_ShowNum8x16min(x, y, 11, color->bottom_timer_color, color->bg_color); //S
            // x+=12;
            // // LCD_Show8x16(x, y, 13, BLACK, color->bg_color); //:
            // // x+=8;
            // y -= 1;
            // LCD_ShowNum8x16min(x, y, 13, color->bottom_alarm_color, color->bg_color); //(
            // x+=5;
            // tempData = now_alarm_info.hour_bcd/16;
            // LCD_ShowNum8x16min(x, y, tempData, color->bottom_alarm_color, color->bg_color );
            // x+=6;
            // tempData = now_alarm_info.hour_bcd%16;
            // LCD_ShowNum8x16min(x, y, tempData, color->bottom_alarm_color, color->bg_color );
            // x+=6;
            // LCD_ShowNum8x16min(x, y, 12, color->bottom_alarm_color, color->bg_color); //:
            // x+=4;
            // tempData = now_alarm_info.minute_bcd/16;
            // LCD_ShowNum8x16min(x, y, tempData, color->bottom_alarm_color, color->bg_color );
            // x+=6;
            // tempData = now_alarm_info.minute_bcd%16;
            // LCD_ShowNum8x16min(x, y, tempData, color->bottom_alarm_color, color->bg_color );
            // x+=6;
            // LCD_ShowNum8x16min(x, y, 12, color->bottom_alarm_color, color->bg_color); //:
            // x+=4;
            // tempData = now_alarm_info.second_bcd/16;
            // LCD_ShowNum8x16min(x, y, tempData, color->bottom_alarm_color, color->bg_color );
            // x+=6;
            // tempData = now_alarm_info.second_bcd%16;
            // LCD_ShowNum8x16min(x, y, tempData, color->bottom_alarm_color, color->bg_color );
            // x+=6;
            // LCD_ShowNum8x16min(x, y, 14, color->bottom_alarm_color, color->bg_color); //)
        }else{
            ST7735_FillRect(0, 109, 159, 18, color->bg_color); //清空区域3
        }
    }else if(area3_disp_mode == 1){ //IP地址显示
        //TODO
        x=12; y=109;
        // now_state_info.clocknet_ip[0] = 192;
        // now_state_info.clocknet_ip[1] = 10;    
        // now_state_info.clocknet_ip[2] = 0;
        // now_state_info.clocknet_ip[3] = 1;
        DisplayIPAddress(x, y,0, color);
    }else if(area3_disp_mode == 2){ //正在进入配置模式

    }else if(area3_disp_mode == 3){ //配网IP显示
        x=8; y=109;
        now_state_info.clocknet_ip[0] = 192;
        now_state_info.clocknet_ip[1] = 147;    
        now_state_info.clocknet_ip[2] = 10;
        now_state_info.clocknet_ip[3] = 1;
        DisplayIPAddress(x, y,1, color);
    }else if(area3_disp_mode == 4){ //显示RTC类型
         //0:无 1:BM8563 2:BL5372 3:RX8010 4:RX8025
        x=8; y=109;
        if(now_sys_info.rtc_type == 0){
            LCD_ShowString8x16(x, y, "RTC: None    ", color->date_text_color, color->bg_color);
        }else if(now_sys_info.rtc_type == 1){
            LCD_ShowString8x16(x, y, "RTC: BM8563  ", color->date_text_color, color->bg_color);
        }else if(now_sys_info.rtc_type == 2){
            LCD_ShowString8x16(x, y, "RTC: BL5372  ", color->date_text_color, color->bg_color);
        }else if(now_sys_info.rtc_type == 3){
            LCD_ShowString8x16(x, y, "RTC: RX8010  ", color->date_text_color, color->bg_color);
        }else if(now_sys_info.rtc_type == 4){
            LCD_ShowString8x16(x, y, "RTC: RX8025  ", color->date_text_color, color->bg_color);
        }else{
            LCD_ShowString8x16(x, y, "RTC: Unknown ", color->date_text_color, color->bg_color);
        }
       
    }
}

//显示刷新
static void time_disp_refresh(const AppTheme* color)
{
    
    if(dispReshow.time){
        dispReshow.time = 0;
        area2_time_disp_refresh(color);
        
        area3_disp_refresh(color);

        area2_date_disp_refresh(color);
        
    }
}



/*  status    bit3:是否显示
              bit2:是否闪烁
              bit1-bit0: 状态
    lastStatus: 上次状态
    iconColor:  图标颜色
    
    返回: 是否刷新
*/
static uint8_t  get_icon_display(uint8_t status, uint8_t lastStatus, uint16_t *iconColor, uint8_t *isDisplay, const IconColors* color)
{
    *isDisplay = 0;
    *iconColor = color->normal;

    if(status & 0x08){
            if(status & 0x04){//闪烁
                if(iconFlashFlag){
                   *isDisplay = 1;
                }else{
                   *isDisplay = 0;
                }
            }else{//常亮
                *isDisplay = 1;
            }
            //颜色
            uint8_t colorState = status & 0x03;
            if(colorState == 0){
                *iconColor = color->normal;
            }else if(colorState == 1){
                *iconColor = color->normal;   
            }else if(colorState == 2){
                *iconColor = color->active;   
            }else if(colorState == 3){
                *iconColor = color->active;   
            }else{
                *iconColor = color->normal;
            }
    } 

    if(lastStatus == 3){
        return 1;
    }
    if(lastStatus !=*isDisplay){
        return 1;
    }
    return 0;
}

static void icon_disp_refresh(const AppTheme* color)
{
    uint8_t isDisplay, isRefresh;
    uint16_t iconColor;
    uint8_t x=22, y=4, tempData;
    //闹钟
	iconDispStatus.TIMING = 0x08;
    isRefresh = get_icon_display(iconDispStatus.TIMING, isIconDisplay.TIMING, 
                                &iconColor, &isDisplay, &color->icon_alarm);
    isIconDisplay.TIMING = isDisplay;
    if(last_alarm_count != now_alarm_info.alarm_count){
        isRefresh = 1;
        last_alarm_count = now_alarm_info.alarm_count;
        isIconDisplay.TIMING = 1; //强制刷新
    }
    if(isRefresh){
        if(isDisplay){
            LCD_ShowIcon16x16(6, 4, ICON_16x16_TIMING, iconColor, color->bg_color); //闹钟图标
            //闹钟数量
            x=22; y=4;
            tempData = now_alarm_info.alarm_count/100%10;
            if(tempData!=0){
                LCD_ShowNum8x16min(x, y, tempData, iconColor, color->bg_color );
                x+=6;
                tempData = (now_alarm_info.alarm_count/10)%10;
                LCD_ShowNum8x16min(x, y, tempData, iconColor, color->bg_color );
                x+=6;
                tempData = now_alarm_info.alarm_count%10;
                LCD_ShowNum8x16min(x, y, tempData, iconColor, color->bg_color );
            }else{
                tempData = (now_alarm_info.alarm_count/10)%10;
                if(tempData!=0){
                    LCD_ShowNum8x16min(x, y, tempData, iconColor, color->bg_color);
                    x+=6;
                }
                tempData = now_alarm_info.alarm_count%10;
                LCD_ShowNum8x16min(x, y, tempData, iconColor, color->bg_color);
            }
        }else{
            LCD_ClearIcon16x16(6, 4, color->bg_color);
            LCD_ClearIcon16x16(22, 4, color->bg_color);
            LCD_ClearIcon16x16(28, 4, color->bg_color);
            LCD_ClearIcon16x16(34, 4, color->bg_color);
        }
    }
    //音乐
    isRefresh = get_icon_display(iconDispStatus.MUSIC, isIconDisplay.MUSIC,
                                &iconColor, &isDisplay, &color->icon_music);
    isIconDisplay.MUSIC = isDisplay;
    if(isRefresh){
        if(isDisplay){
            LCD_ShowIcon16x16(35, 4, ICON_16x16_MUSIC, iconColor, color->bg_color);
        }else{
            LCD_ClearIcon16x16(35, 4, color->bg_color);
        }
    }
    //TF卡
    isRefresh = get_icon_display(iconDispStatus.TF, isIconDisplay.TF, 
                                &iconColor, &isDisplay, &color->icon_music);
    isIconDisplay.TF = isDisplay;
    if(isRefresh){
        if(isDisplay){
            LCD_ShowIcon16x16(58, 5, ICON_16x16_TF, iconColor, color->bg_color);
        }else{
            LCD_ClearIcon16x16(58, 5, color->bg_color);
        }
    }
    //U盘
    isRefresh = get_icon_display(iconDispStatus.USB, isIconDisplay.USB,
                                &iconColor, &isDisplay, &color->icon_music);
    isIconDisplay.USB = isDisplay;
    if(isRefresh){
        if(isDisplay){
            LCD_ShowIcon16x16(76, 4, ICON_16x16_USB, iconColor, color->bg_color);
        }else{
            LCD_ClearIcon16x16(76, 4, color->bg_color);
        }
    }
    //警告
    isRefresh = get_icon_display(iconDispStatus.ALARM, isIconDisplay.ALARM, 
                                 &iconColor, &isDisplay, &color->icon_wifi);
    isIconDisplay.ALARM = isDisplay;
    if(isRefresh){
        // SEGGER_RTT_printf(0," alarm icon refresh:%d ALARM:%X\r\n", isRefresh, iconDispStatus.ALARM);
        if(isDisplay){
            LCD_ShowIcon16x16(94, 4, ICON_16x16_ALARM, iconColor, color->bg_color);
        }else{
            LCD_ClearIcon16x16(94, 4, color->bg_color);
        }
    }
    //热点
    isRefresh = get_icon_display(iconDispStatus.HOTSPOT, isIconDisplay.HOTSPOT, 
                                &iconColor, &isDisplay, &color->icon_hotspot);
    isIconDisplay.HOTSPOT = isDisplay;
    if(isRefresh){
        if(isDisplay){
            LCD_ShowIcon16x16(115, 4, ICON_16x16_HOTSPOT, iconColor, color->bg_color);
        }else{
            LCD_ClearIcon16x16(115, 4, color->bg_color);
        }
    }
    //WIFI
    isRefresh = get_icon_display(iconDispStatus.WIFI, isIconDisplay.WIFI,
                                &iconColor, &isDisplay, &color->icon_wifi);
    isIconDisplay.WIFI = isDisplay;
    if(isRefresh){
        if(isDisplay){
            LCD_ShowIcon16x16(136, 3, ICON_16x16_WIFI, iconColor, color->bg_color);
            
        }else{
            LCD_ClearIcon16x16(136, 3, color->bg_color);
        }
    }
   
}




void display_refresh(const AppTheme* color)
{
    //确定显示模式
    if(gnss_frame_received == 0x0F){
        if(now_sys_info.work_mode == 0){
            dispMode = 1; //正常模式
        }else if(now_sys_info.work_mode == 1){ 
            dispMode = 1; //正常模式（配置模式同正常模式显示）
        }else if(now_sys_info.work_mode == 2){
            dispMode = 2; //厂测模式
        }else if(now_sys_info.work_mode == 3){
            dispMode = 4; //OTA升级模式
        }else{
            dispMode = 5; //异常模式
        }
    }else{
        dispMode = 0; //开机界面
    }


    if((dispMode != lastDispMode) || is_bg_refresh){
        lastDispMode = dispMode;
        is_bg_refresh = false;
        //切换显示模式，全部重绘
        ST7735_Fill(color->bg_color);

        //强制刷新图标
        isIconDisplay.TIMING = 3; 
        isIconDisplay.MUSIC = 3; 
        isIconDisplay.TF = 3; 
        isIconDisplay.USB = 3; 
        isIconDisplay.ALARM = 3; 
        isIconDisplay.WIFI = 3; 
        isIconDisplay.HOTSPOT = 3; 

        last_alarm_count_disp_mode = 0xFF;
        last_alarm_count_disp_value = 0xFF;
        last_alarm_hour_bcd = 0xFF;
        last_alarm_min_bcd = 0xFF;
        last_alarm_sec_bcd = 0xFF;
        return;
    }

    
    switch(dispMode){
        case 0: //开机界面
            break;
        case 1: //正常模式
        case 2: //厂测模式
        case 4: //OTA升级模式
        case 5: //异常模式
            time_disp_refresh(color);
            icon_disp_refresh(color);
  
        default:
            break;
    }
}


//显示开机界面
void display_show_boot_logo(const AppTheme* color)
{
    ST7735_Fill(color->bg_color);
    backlight_set_percent(80); //打开背光
    //显示LOGO
    LCD_DrawMonochromeImage_V2(
                10,             // x
                50,             // y
                140,            // width (140)
                21,             // height (21)
                imageLogo,      // data_ptr
                color->time_hm_color,   // fg_color
                color->bg_color         // bg_color
            );
}