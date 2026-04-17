#include "gnss_data.h"
#include <string.h>
#include "SEGGER_RTT.h"




_time_information   now_time;
sys_info_frame_t    now_sys_info;
state_info_frame_t  now_state_info;
alarm_info_frame_t  now_alarm_info;

//通讯帧收到标志
uint8_t gnss_frame_received = 0;





//变量初始化
void gnss_data_init(void)
{
    memset(&now_time, 0, sizeof(_time_information));
    memset(&now_sys_info, 0, sizeof(sys_info_frame_t));
    memset(&now_state_info, 0, sizeof(state_info_frame_t));
    memset(&now_alarm_info, 0, sizeof(alarm_info_frame_t));
    
    gnss_frame_received = 0;
}


//时间信息解析
// 数据	长度	说明
// 年	1	共7字节,采用BCD编码格式， “2025-10-14 2 23:25:06”对应：0x25 0x10 0x14 0x02 0x23 0x25 0x06 星期1-星期天：0x01-0x07
// 月	1	
// 日	1	
// 星期	1	
// 时	1	
// 分	1	
// 秒	1	
// 秒时间戳	4	从1970年1月1日（UTC/GMT的午夜）开始所经过的秒数（不考虑闰秒）
// 农历月	1	“五月初六”对应：0x05 0x06 
// 农历日	1	
static void time_data_parse(const unsigned char *data)
{
    
    now_time.time.year = data[0];
    now_time.time.month = data[1];
    now_time.time.day = data[2];
    now_time.time.week = data[3];
    now_time.time.hour = data[4];
    now_time.time.minute = data[5];
    now_time.time.second = data[6];

    dispReshow.time = 1;
    // SEGGER_RTT_printf(0, "%X-%X-%x %x %X:%X:%X\r\n",data[0],data[1],data[2],data[3],data[4],data[5],data[6]);
}
// 系统状态解析
// // 工作模式枚举
// typedef enum {
//     WORK_MODE_NORMAL = 0,     // 正常模式
//     WORK_MODE_CONFIG,         // 配置模式
//     WORK_MODE_FACTORY,        // 厂测模式
//     WORK_MODE_OTA,            // OTA升级模式
//     WORK_MODE_ABNORMAL,       // 异常模式
//     WORK_MODE_UNKNOWN,        // 未知模式
// } work_mode_t;
// // 标志位位域结构体
// typedef struct
// {
//     uint16_t u_insert     : 1;  // Bit15: U盘是否插入
//     uint16_t tf_insert    : 1;  // Bit14: TF卡是否插入
//     uint16_t rtc_status   : 1;  // Bit13: RTC状态
//     uint16_t passwd_login : 1;  // Bit12: 密码登录是否开启
//     uint16_t web_access   : 1;  // Bit11: WEB界面是否被访问
//     uint16_t ota_status   : 2; //  Bit10-Bit9: OTA升级状态
//     uint16_t fac_status   : 2; //  Bit7-Bit6: 厂测状态
//     uint16_t reserved     : 6;  // Bit5-Bit0: 预留
// } flag_bits_t;
// // 系统信息帧结构体
// typedef struct
// {
//     work_mode_t  work_mode;          // 工作模式，1字节
//     flag_bits_t flag_bits;           // 标志位，2字节
//     uint8_t  ota_progress;           // OTA进度，1字节（0~100%）
//     uint8_t  factory_progress;       // 厂测进度，1字节
//     char     sw_version[6];          // 软件版本号，6字节ASCII，如"1.0.0"
//     char     new_version[6];         // 新版本号，6字节ASCII，如"2.0.0"
// } sys_info_frame_t;
static void sys_info_parse(const unsigned char *data)
{
    // SEGGER_RTT_printf(0, "\r\n\n");
    // for(uint16_t i=0; i<11; i++)
    // {
    //     SEGGER_RTT_printf(0, "%02x ", data[i]);
    // }
    // SEGGER_RTT_printf(0, "\r\n");
    //工作模式
    if(data[0] < 5){ //
        now_sys_info.work_mode = data[0]; 
    }else{
        now_sys_info.work_mode = WORK_MODE_UNKNOWN;
    }
    
    uint16_t  flag_bits = data[1] | ((uint16_t)data[2]<<8);
    now_sys_info.flag_bits.u_insert = (flag_bits & 0x8000)?1:0; 
    now_sys_info.flag_bits.tf_insert = (flag_bits & 0x4000)?1:0;
    now_sys_info.flag_bits.rtc_status = (flag_bits & 0x2000)?1:0;
    now_sys_info.flag_bits.passwd_login = (flag_bits & 0x1000)?1:0;
    now_sys_info.flag_bits.web_access = (flag_bits & 0x0800)?1:0;
    now_sys_info.flag_bits.ota_status = (flag_bits & 0x0600)>>9;
    now_sys_info.flag_bits.fac_status = (flag_bits & 0x01C0)>>6;
    now_sys_info.flag_bits.is_12H_format = (flag_bits & 0x0020)?1:0;
    // now_sys_info.flag_bits.reserved = (flag_bits & 0x003F);
    now_sys_info.ota_progress = data[3];
    now_sys_info.factory_progress = data[4];
    
    memcpy(now_sys_info.sw_version, &data[5], 6);
    memcpy(now_sys_info.new_version, &data[11], 6);

    now_sys_info.language = data[17]; // 语言信息在第18个字节
    memcpy(now_sys_info.id, &data[18], 5);

    now_sys_info.rtc_type = data[23]; // RTC类型在第24个字节

    // SEGGER_RTT_printf(0,"mode:%d\r\n",now_sys_info.work_mode);
    // SEGGER_RTT_printf(0,"fac_status:%d\r\n",now_sys_info.flag_bits.fac_status);
    // SEGGER_RTT_printf(0,"ota:%d factory:%d\r\n",now_sys_info.ota_progress,now_sys_info.factory_progress);
    // SEGGER_RTT_printf(0,"sw:%s new:%s\r\n",now_sys_info.sw_version,now_sys_info.new_version);
    // SEGGER_RTT_printf(0,"flag_bits:%X\r\n",flag_bits);
    // SEGGER_RTT_printf(0,"is_12H_format:%X\r\n",now_sys_info.flag_bits.is_12H_format);
    // SEGGER_RTT_printf(0,"language:%X\r\n",now_sys_info.language);
    // SEGGER_RTT_printf(0,"rtc_type:%X\r\n",now_sys_info.rtc_type);
}

// 状态信息帧解析函数
static void state_info_parse(const unsigned char *data)
{
    // // 打印原始数据
    // for(uint16_t i = 0; i < 15; i++)
    // {
    //     SEGGER_RTT_printf(0, "%02x ", data[i]);
    // }
    // SEGGER_RTT_printf(0, "\r\n");

    // 1. 网络状态
    uint16_t net_status = data[0] | ((uint16_t)data[1] << 8);
    now_state_info.net_status.reserved1          = (net_status & 0x00FF) >> 0;
    now_state_info.net_status.ntp_sync_status    = (net_status & 0x0300) >> 8;
    now_state_info.net_status.router_conn_status = (net_status & 0x0C00) >> 10;
    now_state_info.net_status.wifi_scan_status   = (net_status & 0x7000) >> 12;
    now_state_info.net_status.ap_created         = (net_status & 0x8000) ? 1 : 0;
    now_state_info.net_status.wifi_set           = (net_status & 0x10000) ? 1 : 0; // 注意：0x10000本应是17位，实际应该是0x8000

    // 解析修正
    now_state_info.net_status.ap_created = (net_status & 0x4000) ? 1 : 0;
    now_state_info.net_status.wifi_set   = (net_status & 0x8000) ? 1 : 0;

    // 2. IP地址
    memcpy(now_state_info.clocknet_ip, &data[2], 4);

    // 3. 按键状态
    now_state_info.key_status = data[6];

    // 4. 播放状态
    uint8_t play_status = data[7];
    now_state_info.play_status.reserved     = (play_status & 0x3F);
    now_state_info.play_status.bell_missing = (play_status & 0x40) ? 1 : 0;
    now_state_info.play_status.is_playing   = (play_status & 0x80) ? 1 : 0;

    // 5. 播放详细状态
    uint16_t play_detail = data[8] | ((uint16_t)data[9] << 8);
    now_state_info.play_detail.reserved1      = (play_detail & 0x000F) >> 0;
    now_state_info.play_detail.play_stop_mode = (play_detail & 0x0010) >> 4;
    now_state_info.play_detail.play_content   = (play_detail & 0x00E0) >> 5;
    now_state_info.play_detail.play_mode      = (play_detail & 0x0700) >> 8;
    now_state_info.play_detail.trigger_source = (play_detail & 0x3800) >> 11;
    now_state_info.play_detail.bell_storage   = (play_detail & 0xC000) >> 14;

    // 6. 播放铃音文件夹
    now_state_info.bell_folder = data[10];
    // 7. 播放铃音ID
    now_state_info.bell_id = data[11];
    // 8. 播放剩余次数/秒数
    now_state_info.play_rest = data[12] | ((uint16_t)data[13] << 8);

    // 打印解析结果
    // SEGGER_RTT_printf(0, "net_status: 0x%04X\r\n", net_status);
    // SEGGER_RTT_printf(0, "IP: %d.%d.%d.%d\r\n",
    //                   now_state_info.clocknet_ip[0],
    //                   now_state_info.clocknet_ip[1],
    //                   now_state_info.clocknet_ip[2],
    //                   now_state_info.clocknet_ip[3]);
    // SEGGER_RTT_printf(0, "key: 0x%02X\r\n", now_state_info.key_status);
    // SEGGER_RTT_printf(0, "is_playing:%d, bell_missing:%d\r\n", 
    //                   now_state_info.play_status.is_playing,
    //                   now_state_info.play_status.bell_missing);
    // SEGGER_RTT_printf(0, "play_detail: 0x%04X\r\n", play_detail);
    // SEGGER_RTT_printf(0, "bell_folder: %d, bell_id: %d, play_rest: %d\r\n",
    //                   now_state_info.bell_folder,
    //                   now_state_info.bell_id,
    //                   now_state_info.play_rest);
}



/**
 * @brief 闹钟信息帧解析函数 (帧类型 0x03)
 * @param data 指向闹钟信息帧数据部分的指针
 * * 帧结构数据长度 (14字节):
 * [0] 闹钟数 (1B)
 * [1] 时 (1B BCD)
 * [2] 分 (1B BCD)
 * [3] 秒 (1B BCD)
 * [4]-[7] 响铃倒计时 (4B)
 * [8] 播放音量 (1B)
 * [9]-[10] 其他设置 (2B)
 * [11] 铃音 ID (1B)
 * [12]-[13] 播放时长/次数 (2B)
 */
static void alarm_info_parse(const unsigned char *data)
{
    // 假设闹钟信息帧数据的起始索引从 0 开始
    SEGGER_RTT_printf(0, "\r\n");
    // 打印原始数据
    for(uint16_t i = 0; i < 14; i++)
    {
        SEGGER_RTT_printf(0, "%02x ", data[i]);
    }
    SEGGER_RTT_printf(0, "\r\n");
    
    memset(&now_alarm_info, 0, sizeof(alarm_info_frame_t));
    // 1. 闹钟数 (1B)
    now_alarm_info.alarm_count = data[0];
    if(now_alarm_info.alarm_count == 0 ){
        // SEGGER_RTT_printf(0, "No alarm set.\r\n");
        return;
    }
    // 2. 时间 (3B, BCD 编码)
    now_alarm_info.hour_bcd   = data[1];
    now_alarm_info.minute_bcd = data[2];
    now_alarm_info.second_bcd = data[3];

    // 3. 响铃倒计时 (4B) - 假设为 Little-Endian
    // 将 data[4] 到 data[7] 组合成 uint32_t
    now_alarm_info.ringing_countdown = data[4] | 
                                       ((uint32_t)data[5] << 8) | 
                                       ((uint32_t)data[6] << 16) | 
                                       ((uint32_t)data[7] << 24);

    // 4. 播放音量 (1B)
    now_alarm_info.volume_level = data[8];

    // 5. 其他设置 (2B)
    uint16_t settings = data[9] | ((uint16_t)data[10] << 8);

    // 赋值给位域结构体 now_alarm_info.settings
    // Bit15-Bit13: 闹钟模式 (ALARM_MODE)
    now_alarm_info.settings.alarm_mode        = (settings & 0xE000) >> 13;
    // Bit12-Bit11: 铃音存储位置 (STORAGE_LOCATION)
    now_alarm_info.settings.storage_location  = (settings & 0x1800) >> 11;
    // Bit10: 播放模式 (PLAY_MODE)
    now_alarm_info.settings.play_mode         = (settings & 0x0400) >> 10;
    // Bit9: 是否跳过法定节假日 (SKIP_HOLIDAY)
    now_alarm_info.settings.skip_holiday      = (settings & 0x0200) >> 9;
    // Bit8: 是否跳过法定工作日 (SKIP_WORKDAY)
    now_alarm_info.settings.skip_workday      = (settings & 0x0100) >> 8;
    // Bit7-Bit4: 铃音文件夹 (RINGTONE_FOLDER)
    now_alarm_info.settings.ringtone_folder   = (settings & 0x00F0) >> 4;
    // Bit3-Bit0: 预留位 (RESERVED)
    now_alarm_info.settings.reserved          = (settings & 0x000F) >> 0; 
    
    // 6. 铃音 ID (1B)
    now_alarm_info.ringtone_id = data[11];

    // 7. 播放时长/次数 (2B) - 假设为 Little-Endian
    now_alarm_info.duration_or_count = data[12] | ((uint16_t)data[13] << 8);

    // 可选：打印解析结果进行验证 (请根据您的环境启用)
    SEGGER_RTT_printf(0, "Alarm Count: %d\r\n", now_alarm_info.alarm_count);
    SEGGER_RTT_printf(0, "Time (BCD): %02X:%02X:%02X\r\n", 
                      now_alarm_info.hour_bcd, now_alarm_info.minute_bcd, now_alarm_info.second_bcd);
    SEGGER_RTT_printf(0, "Countdown: %u s\r\n", now_alarm_info.ringing_countdown);
    SEGGER_RTT_printf(0, "Volume: %d\r\n", now_alarm_info.volume_level);
    SEGGER_RTT_printf(0, "Mode: %d, Storage: %d, Folder: %d\r\n", 
                      now_alarm_info.settings.alarm_mode, 
                      now_alarm_info.settings.storage_location, 
                      now_alarm_info.settings.ringtone_folder);
    SEGGER_RTT_printf(0, "Ringtone ID: %d, Dur/Count: %d\r\n", 
                      now_alarm_info.ringtone_id, now_alarm_info.duration_or_count);
}

void user_gnss_uart_rx_process(const unsigned char *data, unsigned int len)
{
    // //打印收到的数据
    // SEGGER_RTT_printf(0, "GNSS RX Data (%d bytes): \r\n", len);
    // for(uint16_t i=0; i<len; i++)
    // {
    //     SEGGER_RTT_printf(0, "%02x ", data[i]);
    // }
    // SEGGER_RTT_printf(0, "\r\n");

    uint16_t  pos = 0;
    uint8_t* pBuff = NULL;
    while(pos < len){
        pBuff = (uint8_t*)data + pos;

        if(pBuff[0]!=0x5A || pBuff[1]!=0xA5){ 
            SEGGER_RTT_printf(0, "frame head err:%X %X\r\n",pBuff[0], pBuff[1]);
            pos+=1;
            continue;
        }
        
        uint16_t frame_length = (pBuff[4] | ((uint16_t)pBuff[5]<<8)) + 7;  
        if(frame_length > len){
            SEGGER_RTT_printf(0, "frame length err:%d != len:%d\r\n",frame_length, len);
            pos+=frame_length;
            continue;
        }
        uint16_t checkSum = 0;
        for(uint8_t i=4;i<frame_length;i++){
            checkSum += pBuff[i];
        }
        uint16_t recCheckSum = pBuff[2]|((uint16_t)pBuff[3]<<8);
        if(checkSum != recCheckSum){
            SEGGER_RTT_printf(0, "checkSum err %X!=%X\r\n", checkSum, recCheckSum);
            pos+=frame_length;
            continue;
        }

        // 帧类型	值	数据长度	说明
        // 系统信息	0x01	24	系统信息，包括工作模式、版本号等
        // 时间信息	0x02	20	包含当前时间信息
        // 闹钟信息	0x03	10	包含当前有效闹钟数量、最近一个要响铃的闹钟时间、距离闹钟响铃还需要多久（秒）。
        // 状态信息	0x04	21	包括模式、联网信息、授时信息、按键信息、存储状态等信息。
        uint8_t frame_type =  pBuff[6];
        if(frame_type == 0x01){ //系统信息  
            //SEGGER_RTT_printf(0, "system info\r\n");
            sys_info_parse(&pBuff[7]);
            gnss_frame_received |= 0x01; //系统信息帧收到标志
        }else if(frame_type == 0x02){ //时间信息
            // SEGGER_RTT_printf(0, "time info\r\n");
            time_data_parse(&pBuff[7]);
            gnss_frame_received |= 0x02; //时间信息帧收到标志
        }else if(frame_type == 0x03){ //闹钟信息
            //SEGGER_RTT_printf(0, "alarm info\r\n");
            alarm_info_parse(&pBuff[7]);
            gnss_frame_received |= 0x04; //闹钟信息帧收到标志
        }else if(frame_type == 0x04){ //状态信息
            //SEGGER_RTT_printf(0, "status info\r\n");
            state_info_parse(&pBuff[7]);
            gnss_frame_received |= 0x08; //状态信息帧收到标志
        }else{
            SEGGER_RTT_printf(0, "frame type err:%X\r\n",frame_type);
        }

        pos+=frame_length;

        // if(frame_length != len){
        //     SEGGER_RTT_printf(0, "frame_length:%d != len:%d\r\n",frame_length, len);
        //     for(uint16_t i=0; i<len; i++){
        //         SEGGER_RTT_printf(0, "%02x ", data[i]);
        //     }
        //     SEGGER_RTT_printf(0, "\r\n");
        // }
        // for(uint16_t i=0; i<len; i++)
        // {
        //     SEGGER_RTT_printf(0, "%02x ", data[i]);
        // }
        // SEGGER_RTT_printf(0, "\r\n");

    }


}