#ifndef __A_DISPLAY_H__
#define __A_DISPLAY_H__

#include "main.h"
#include <stdint.h>

// 辅助宏：将RGB888转换为RGB565 (方便你后续自己调色)
#define RGB565(r, g, b) ((((r) & 0xF8) << 8) | (((g) & 0xFC) << 3) | ((b) >> 3))

// 1. 图标状态颜色子结构体 (正常状态 / 警告或激活状态)
typedef struct {
    uint16_t normal;   // 正常/未连接/待机 颜色
    uint16_t active;   // 警告/连接中/高亮 颜色
} IconColors;

// 2. 主配色方案结构体
typedef struct {
    // --- 全局背景 ---
    uint16_t bg_color;          // 2. 背景色

    // --- 主时间区 ---
    uint16_t time_hm_color;     // 1. 时:分 颜色
    uint16_t time_sec_color;    // 1. 秒 颜色 (差异化显示)

    // --- 日期区 ---
    uint16_t date_text_color;   // 3. 日期 (12月01日)
    uint16_t week_text_color;   // 3. 星期 (周一)

    // --- 底部数据区 ---
    uint16_t bottom_timer_color;// 4. 倒计时/运行时间 (018H...)
    uint16_t bottom_alarm_color;// 4. 底部闹钟设定值 ((17:00:00))

    // --- 5. 图标组 (包含正常和警告双色) ---
    IconColors icon_alarm;      // 闹钟图标
    IconColors icon_wifi;       // WiFi图标
    IconColors icon_hotspot;    // 热点图标
    IconColors icon_music;      // 音乐图标
} AppTheme;



//bit3:是否显示
//bit2:是否闪烁
//bit1-bit0: 状态
//          0:正常  
//          1:成功
//          2:告警
//          3:错误 
typedef struct {
    uint8_t TIMING  : 4;        //闹钟图标
    uint8_t MUSIC   : 4;        //音乐图标
    uint8_t TF      : 4;        //TF卡图标
    uint8_t USB     : 4;       //U盘图标
    uint8_t ALARM   : 4;       //警告图标
    uint8_t WIFI    : 4;       //WIFI图标
    uint8_t HOTSPOT : 4;       //热点图标

} display_icon_t;


typedef struct {
    uint8_t TIMING  : 2;       //闹钟图标
    uint8_t MUSIC   : 2;       //音乐图标
    uint8_t TF      : 2;       //TF卡图标
    uint8_t USB     : 2;       //U盘图标
    uint8_t ALARM   : 2;       //警告图标
    uint8_t WIFI    : 2;       //WIFI图标
    uint8_t HOTSPOT : 2;       //热点图标

} is_display_icon_t;



extern const AppTheme theme_cyber;
extern const AppTheme theme_retro;
extern const AppTheme theme_ocean;
extern const AppTheme theme_bauhaus;
extern const AppTheme theme_forest;
extern const AppTheme theme_morandi;
extern const AppTheme theme_industrial;

extern const AppTheme theme_matrix;
extern const AppTheme theme_minimal_white;
extern const AppTheme theme_violet;
extern const AppTheme theme_amber;
extern const AppTheme theme_aurora;

extern const AppTheme theme_oracle;
extern const AppTheme theme_arc;
extern const AppTheme theme_holo;
extern const AppTheme theme_bloodred;
extern const AppTheme theme_tron;


// extern const AppTheme theme_morning;
extern const AppTheme theme_matrix1;
// extern const AppTheme theme_icetech;

#endif