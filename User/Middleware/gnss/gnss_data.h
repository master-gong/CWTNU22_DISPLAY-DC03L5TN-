#ifndef GNSS_DATA_H
#define GNSS_DATA_H

#include "main.h"
#include <stdint.h>



typedef  union{
	//NC/control2 SEC  MIN  HOUR  WEEK  DAY  MONTH  YEAR
	uint8_t  buff[8];
	struct{
		uint8_t   control2;
		uint8_t   second;
		uint8_t   minute;
		uint8_t   hour;
		uint8_t   week;
		uint8_t   day;
		uint8_t   month;
        uint8_t   year;
	}time;
}_time_information;


// 工作模式枚举
typedef enum {
    WORK_MODE_NORMAL = 0,     // 正常模式
    WORK_MODE_CONFIG,         // 配置模式
    WORK_MODE_FACTORY,        // 厂测模式
    WORK_MODE_OTA,            // OTA升级模式
    WORK_MODE_ABNORMAL,       // 异常模式
    WORK_MODE_UNKNOWN,        // 未知模式
} work_mode_t;
// 标志位位域结构体
typedef struct
{
    uint16_t u_insert     : 1;  // Bit15: U盘是否插入
    uint16_t tf_insert    : 1;  // Bit14: TF卡是否插入
    uint16_t rtc_status   : 1;  // Bit13: RTC状态
    uint16_t passwd_login : 1;  // Bit12: 密码登录是否开启
    uint16_t web_access   : 1;  // Bit11: WEB界面是否被访问
    uint16_t ota_status   : 2; //  Bit10-Bit9: OTA升级状态
    uint16_t fac_status   : 2; //  Bit7-Bit6: 厂测状态
    uint16_t is_12H_format : 1;  // Bit5: 时制 0:24时制  1:12时制
    uint16_t reserved     : 5;  // Bit4-Bit0: 预留
} flag_bits_t;
// 系统信息帧结构体
typedef struct
{
    work_mode_t  work_mode;          // 工作模式，1字节
    flag_bits_t flag_bits;           // 标志位，2字节
    uint8_t  ota_progress;           // OTA进度，1字节（0~100%）
    uint8_t  factory_progress;       // 厂测进度，1字节
    char     sw_version[6];          // 软件版本号，6字节ASCII，如"1.0.0"
    char     new_version[6];         // 新版本号，6字节ASCII，如"2.0.0"
    char     id[5];                  // 设备ID，5字节ASCII 如"x123"
    uint8_t  language;               // 语言 0:中文 1:繁体 2:English 3:日文
    uint8_t  rtc_type;               //0:无 1:BM8563 2:BL5372 3:RX8010 4:RX8025
} sys_info_frame_t;




// 网络状态位域
typedef struct {
    uint16_t reserved1          : 8;  // Bit0~7   预留
    uint16_t ntp_sync_status    : 2;  // Bit8~9   NTP同步状态 0:未开始 1:同步中 2:失败 3:成功
    uint16_t router_conn_status : 2;  // Bit10~11 路由器连接状态 0:未开始 1:连接中 2:失败 3:成功
    uint16_t wifi_scan_status   : 2;  // Bit13~14 WIFI列表扫描状态 0:未开始 1:扫描中 2:失败 3:成功
    uint16_t ap_created         : 1;  // Bit14    AP热点是否已创建
    uint16_t wifi_set           : 1;  // Bit15    是否已设置WiFi信息
} net_status_bits_t;

// 播放状态位域
typedef struct {
    uint8_t reserved            : 6;  // Bit0~5   预留
    uint8_t bell_missing        : 1;  // Bit6     铃音是否丢失 1:丢失
    uint8_t is_playing          : 1;  // Bit7     是否正在播放 1:正在播放
} play_status_bits_t;

// 播放详细状态位域
typedef struct {
    uint16_t reserved1          : 4;  // Bit0~3   预留
    uint16_t play_stop_mode     : 1;  // Bit4     0:按次数 1:按时间
    uint16_t play_content       : 3;  // Bit5~7   0:无 1:语音报时 2:西敏寺钟声 3:指定铃音
    uint16_t play_mode          : 3;  // Bit8~10  0:单次 1:单首循环 2:目录循环 3:随机循环
    uint16_t trigger_source     : 3;  // Bit11~13 0:系统 1:闹钟 2:报时 3:按键 4:设置界面
    uint16_t bell_storage       : 2;  // Bit14~15 0:系统 1:TF卡 2:U盘
} play_detail_bits_t;

// 按键状态枚举
typedef enum {
    KEY_NONE        = 0x00, // 未按下
    KEY_SHORT_1     = 0x01, // 短按1次
    KEY_SHORT_2     = 0x02, // 短按2次(双击)
    KEY_SHORT_3     = 0x03, // 连续短按3次
    KEY_SHORT_4     = 0x04, // 连续短按4次
    KEY_SHORT_5     = 0x05, // 连续短按5次
    KEY_LONG        = 0xFF  // 长按
} key_status_t;

// 状态信息帧结构体
typedef struct {
    net_status_bits_t   net_status;         // 网络状态 2字节
    uint8_t             clocknet_ip[4];     // 时钟联网IP 4字节
    key_status_t        key_status;         // 按键状态 1字节，用key_status_t枚举
    play_status_bits_t  play_status;        // 播放状态 1字节
    play_detail_bits_t  play_detail;        // 播放详细状态 2字节
    uint8_t             bell_folder;        // 播放铃音文件夹 1字节
    uint8_t             bell_id;            // 播放铃音ID 1字节
    uint16_t            play_rest;          // 剩余次数/剩余秒数 2字节
} state_info_frame_t;




//n闹钟信息帧结构体
// 1. 其他设置位域结构体（总共 16 位，即 2 字节）
// 对应协议中的“其他设置”字段
typedef struct
{
    // Bit15-Bit13: 闹钟模式 (5种模式需要 3 bits)
    uint16_t alarm_mode      : 3;  
    
    // Bit12-Bit11: 铃音存储位置 (3种位置需要 2 bits)
    uint16_t storage_location: 2;  
    
    // Bit10: 播放模式 (0=持续响铃, 1=单次提示)
    uint16_t play_mode       : 1;  
    
    // Bit9: 是否跳过法定节假日 (0=否, 1=是)
    uint16_t skip_holiday    : 1;  
    
    // Bit8: 是否跳过法定工作日 (0=否, 1=是)
    uint16_t skip_workday    : 1;  
    
    // Bit7-Bit4: 铃音文件夹 (5~10，需要 4 bits)
    uint16_t ringtone_folder : 4;  
    
    // Bit3-Bit0: 预留位 (Reserved)
    uint16_t reserved        : 4; 
} alarm_settings_t;


// 2. 闹钟信息帧主结构体 (对应帧类型 0x03)
typedef struct
{
    // 1. 闹钟数 (1 字节)
    uint8_t alarm_count; 
    
    // 2. 以下为最近一个/正在响铃的闹钟信息
    // 注意：协议要求 BCD 编码，在应用层需要进行 BCD <-> 十进制转换。
    // 时 (1 字节, BCD)
    uint8_t hour_bcd;     
    // 分 (1 字节, BCD)
    uint8_t minute_bcd;   
    // 秒 (1 字节, BCD)
    uint8_t second_bcd;   
    
    // 3. 响铃倒计时 (4 字节)
    // 距离当前时间的秒时间差
    uint32_t ringing_countdown; 
    
    // 4. 播放音量 (1 字节, 1-30 级)
    uint8_t volume_level;     
    
    // 5. 其他设置 (2 字节)
    alarm_settings_t settings; 
    
    // 6. 铃音 ID (1 字节, 1-200)
    uint8_t ringtone_id; 
    
    // 7. 播放时长/次数 (2 字节)
    // 根据 play_mode 的不同表示时长或次数
    uint16_t duration_or_count;
    
} alarm_info_frame_t;

// 3. 闹钟模式枚举 (对应 settings.alarm_mode)
typedef enum {
    ALARM_MODE_MONTHLY = 0, // 0:每月
    ALARM_MODE_WEEKLY,      // 1:每周
    ALARM_MODE_NON_WORKDAY, // 2:非工作日
    ALARM_MODE_WORKDAY,     // 3:工作日
    ALARM_MODE_ONCE,        // 4:单次
    // 只需要 3 个位（0~7）就可以表示 0~4
} alarm_mode_e;

// 4. 铃音存储位置枚举 (对应 settings.storage_location)
typedef enum {
    STORAGE_SYSTEM = 0,     // 0:系统
    STORAGE_TF_CARD,        // 1:TF卡
    STORAGE_U_DISK,         // 2:U盘
} storage_location_e;

#endif