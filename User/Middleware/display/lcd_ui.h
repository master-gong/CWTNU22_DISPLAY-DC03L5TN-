#ifndef __LCD_UI_H
#define __LCD_UI_H

#include <stdint.h>
#include "main.h"








typedef enum{
    ICON_16x16_WIFI = 0 ,  // WIFI
    ICON_16x16_HOTSPOT  ,  // 热点
    ICON_16x16_ALARM    ,  // 报警
    ICON_16x16_MUSIC    ,  // 音乐  
    ICON_16x16_TIMING   ,  // 闹钟
    ICON_16x16_TF       ,  // TF卡
    ICON_16x16_USB      ,  // U盘 


}_ui_icon16x16_type;

typedef enum{
    ICON_16x32_COLON = 0 ,  //冒号
}_ui_icon16x32_type;

// 常用颜色 (16位RGB565格式)
#define BLACK     0x0000  // 黑色
#define NAVY      0x000F  // 藏青色
#define DARKGREEN 0x03E0  // 深绿色
#define DARKCYAN  0x03EF  // 深青色
#define MAROON    0x7800  // 栗色
#define PURPLE    0x780F  // 紫色
#define OLIVE     0x7BE0  // 橄榄色
#define LIGHTGREY 0xC618  // 浅灰色
#define DARKGREY  0x7BEF  // 深灰色
#define BLUE      0x001F  // 纯蓝色
#define GREEN     0x07E0  // 纯绿色
#define CYAN      0x07FF  // 青色(蓝绿)
#define RED       0xF800  // 纯红色
#define MAGENTA   0xF81F  // 洋红/品红
#define YELLOW    0xFFE0  // 纯黄色
#define WHITE     0xFFFF  // 白色
#define ORANGE    0xFD20  // 橙色
#define GREENYELLOW 0xAFE5 // 黄绿色
#define PINK      0xF81F  // 粉色（同品红，可按需自定义）

// 也可以自定义其它颜色
#define BROWN     0x9A60  // 棕色
#define GOLD      0xFEA0  // 金色
#define SILVER    0xC618  // 银色（同浅灰）
#define SKYBLUE   0x867D  // 天蓝色
#define VIOLET    0x915C  // 紫罗兰

// 画点
void LCD_DrawPoint(uint8_t x, uint8_t y, uint16_t color);

// 画线（Bresenham算法）
void LCD_DrawLine(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1, uint16_t color);

// 画矩形（可选填充）
void LCD_DrawRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint16_t color);
void LCD_FillRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint16_t color);

// 画圆（可选填充）
void LCD_DrawCircle(uint8_t x0, uint8_t y0, uint8_t r, uint16_t color);
void LCD_FillCircle(uint8_t x0, uint8_t y0, uint8_t r, uint16_t color);


// // ASCII字母数字（自动识别8x16/16x32等，需自己提供字模文件）
// void LCD_ShowChar(uint8_t x, uint8_t y, char chr, uint8_t font_w, uint8_t font_h, uint16_t color, uint16_t bgcolor);

// // 字符串显示
// void LCD_ShowString(uint8_t x, uint8_t y, const char *str, uint8_t font_w, uint8_t font_h, uint16_t color, uint16_t bgcolor);

// // 汉字显示（支持16x16、32x32，需自己提供字模文件）
// void LCD_ShowChinese(uint8_t x, uint8_t y, const uint8_t *hanzi, uint8_t font_size, uint16_t color, uint16_t bgcolor);


void LCD_ShowNum8x16min(uint16_t x, uint16_t y, uint8_t num_index, uint16_t color, uint16_t bgcolor);
//void LCD_Show8x16(uint16_t x, uint16_t y, uint8_t num_index, uint16_t color, uint16_t bgcolor);

void LCD_ShowChar8x16(uint8_t x, uint8_t y, char chr, uint16_t color, uint16_t bgcolor);
void LCD_ShowString8x16(uint8_t x, uint8_t y, const char *str, uint16_t color, uint16_t bgcolor);


void LCD_ShowIcon16x16(uint16_t x, uint16_t y, uint8_t icon_index, uint16_t color, uint16_t bgcolor);
void LCD_Show16x16(uint16_t x, uint16_t y, uint8_t icon_index, uint16_t color, uint16_t bgcolor);
void LCD_ClearIcon16x16(uint16_t x, uint16_t y, uint16_t bgcolor);
void LCD_Show16x32(uint16_t x, uint16_t y, uint8_t icon_index, uint16_t color, uint16_t bgcolor);

void LCD_ShowNum16x24(uint16_t x, uint16_t y, uint8_t num_index, uint16_t color, uint16_t bgcolor);
//void LCD_ShowNum10x20(uint16_t x, uint16_t y, uint8_t num_index, uint16_t color, uint16_t bgcolor);
//void LCD_ShowWeek24x24(uint16_t x, uint16_t y, uint8_t week_index, uint16_t color, uint16_t bgcolor);
void LCD_ShowTimeNum28x40(uint16_t x, uint16_t y, uint8_t num_index, uint16_t color, uint16_t bgcolor);
void LCD_ShowTimeNum8x40(uint16_t x, uint16_t y, uint8_t num_index, uint16_t color, uint16_t bgcolor);

// 图片显示（支持单色/彩色点阵）
void LCD_ShowImage(uint8_t x, uint8_t y, uint8_t width, uint8_t height, const uint16_t *img); // 彩色
// void LCD_ShowMonoImage(uint8_t x, uint8_t y, uint8_t width, uint8_t height, const uint8_t *img, uint16_t color, uint16_t bgcolor); // 单色

#endif