#ifndef PARAM_STORE_H
#define PARAM_STORE_H

#include "gd32e23x.h"

/* * GD32E230 64KB Flash map 
 * Base: 0x08000000
 * Size: 64KB (0x10000)
 * Page Size: 1KB (0x400)
 * Last Page Address: 0x08000000 + 0x10000 - 0x400 = 0x0800FC00
 */
#define PARAM_FLASH_ADDR    ((uint32_t)0x0800FC00) 
#define PARAM_MAGIC_NUM     0xA55A0001              // 用于校验数据是否已初始化的魔数

/* 用户自定义参数结构体 */
/* 使用 4字节对齐，方便 Flash 写入操作 */
typedef struct {
    uint32_t magic;         // 头部魔数，用于校验

    
    // --- 下面是你的用户数据 ---
    uint8_t dispTheme;   // 显示主题配置
    // uint8_t  device_id;
    // uint8_t  volume;
    // uint8_t  brightness;
    // uint8_t  reserved;      // 保留字节，用于对齐(可选)
    // uint32_t run_count;     // 运行次数
    // float    sensor_calib;  // 传感器校准值
    
    // // 你可以在这里继续添加变量，总大小建议不超过 1KB
    
} SystemParam_t;

/* 对外函数接口 */
void Param_Init(SystemParam_t *pParam); // 初始化/读取参数
void Param_Save(SystemParam_t *pParam); // 保存参数

#endif