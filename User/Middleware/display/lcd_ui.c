#include "lcd_ui.h"
#include "st7735.h"
#include <string.h>

extern const uint8_t font8x16_ascii[][16]; 
extern const uint8_t font8x16_num_min[][16];
// extern const uint8_t font8x16_num[][16];


extern const uint8_t font16x16_icon[][32];
extern const uint8_t font16x16[][32];
extern const uint8_t font16x32[][64];

// extern const uint8_t font24x24_week[][72];

extern const uint8_t font16x24_time_num[][48];
extern const uint8_t font28x40_time_num[][160];
extern const uint8_t font8x40_time_num[][40];

// extern const uint8_t font16x32[];    // 需自己提供
// extern const uint8_t chinese16x16[]; // 需自己提供
// extern const uint8_t chinese32x32[]; // 需自己提供


static uint16_t linebuf[28];

void LCD_DrawPoint(uint8_t x, uint8_t y, uint16_t color) {
    ST7735_DrawPixel(x, y, color);
}

// Bresenham画线
void LCD_DrawLine(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1, uint16_t color) {
    int dx = x1 - x0;
    int dy = y1 - y0;
    int dx_abs = dx > 0 ? dx : -dx;
    int dy_abs = dy > 0 ? dy : -dy;
    int sx = dx >= 0 ? 1 : -1;
    int sy = dy >= 0 ? 1 : -1;
    int err = (dx_abs > dy_abs ? dx_abs : -dy_abs) / 2;
    int e2;

    while(1) {
        LCD_DrawPoint(x0, y0, color);
        if (x0 == x1 && y0 == y1) break;
        e2 = err;
        if (e2 > -dx_abs) { err -= dy_abs; x0 += sx; }
        if (e2 < dy_abs) { err += dx_abs; y0 += sy; }
    }
}

// 画矩形
void LCD_DrawRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint16_t color) {
    LCD_DrawLine(x, y, x+w-1, y, color);
    LCD_DrawLine(x, y, x, y+h-1, color);
    LCD_DrawLine(x+w-1, y, x+w-1, y+h-1, color);
    LCD_DrawLine(x, y+h-1, x+w-1, y+h-1, color);
}

// 填充矩形
void LCD_FillRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint16_t color) {
    for(uint8_t i = 0; i < h; i++) {
        LCD_DrawLine(x, y+i, x+w-1, y+i, color);
    }
}

// 画圆（中点法）
void LCD_DrawCircle(uint8_t x0, uint8_t y0, uint8_t r, uint16_t color) {
    int x = 0, y = r;
    int d = 1 - r;
    while(y >= x) {
        LCD_DrawPoint(x0+x, y0+y, color);
        LCD_DrawPoint(x0-x, y0+y, color);
        LCD_DrawPoint(x0+x, y0-y, color);
        LCD_DrawPoint(x0-x, y0-y, color);
        LCD_DrawPoint(x0+y, y0+x, color);
        LCD_DrawPoint(x0-y, y0+x, color);
        LCD_DrawPoint(x0+y, y0-x, color);
        LCD_DrawPoint(x0-y, y0-x, color);
        x++;
        if(d < 0) d += 2*x+1;
        else { y--; d += 2*(x-y)+1; }
    }
}

// 填充圆
void LCD_FillCircle(uint8_t x0, uint8_t y0, uint8_t r, uint16_t color) {
    int x = 0, y = r;
    int d = 1 - r;
    while(y >= x) {
        LCD_DrawLine(x0-x, y0-y, x0+x, y0-y, color);
        LCD_DrawLine(x0-x, y0+y, x0+x, y0+y, color);
        LCD_DrawLine(x0-y, y0-x, x0+y, y0-x, color);
        LCD_DrawLine(x0-y, y0+x, x0+y, y0+x, color);
        x++;
        if(d < 0) d += 2*x+1;
        else { y--; d += 2*(x-y)+1; }
    }
}

// 区域刷新的8x16数字显示
void LCD_ShowNum8x16min(uint16_t x, uint16_t y, uint8_t num_index, uint16_t color, uint16_t bgcolor)
{
    const uint8_t *p = font8x16_num_min[num_index];
    //uint16_t linebuf[8];
    ST7735_SetAddress(x, y, x+7, y+15);
    for(uint8_t row = 0; row < 16; row++) {
        uint8_t byte = p[row];
        for(uint8_t col = 0; col < 8; col++) {
            linebuf[col] = (byte & (0x80 >> col)) ? color : bgcolor;
        }
        ST7735_PushColors(linebuf, 8);
    }
}

// // 区域刷新的8x16显示
// void LCD_Show8x16(uint16_t x, uint16_t y, uint8_t num_index, uint16_t color, uint16_t bgcolor)
// {
//     const uint8_t *p = font8x16_num[num_index];
//     //uint16_t linebuf[8];
//     ST7735_SetAddress(x, y, x+7, y+15);
//     for(uint8_t row = 0; row < 16; row++) {
//         uint8_t byte = p[row];
//         for(uint8_t col = 0; col < 8; col++) {
//             linebuf[col] = (byte & (0x80 >> col)) ? color : bgcolor;
//         }
//         ST7735_PushColors(linebuf, 8);
//     }
// }


// 区域刷新的ASCII字符显示（8x16）
void LCD_ShowChar8x16(uint8_t x, uint8_t y, char chr, uint16_t color, uint16_t bgcolor)
{
    if(chr < 32 || chr > 122) return;
    const uint8_t *font = font8x16_ascii[chr - 32];
    //uint16_t linebuf[8];
    ST7735_SetAddress(x, y, x+7, y+15);
    for(uint8_t i = 0; i < 16; i++) {
        uint8_t row = font[i];
        for(uint8_t j = 0; j < 8; j++) {
            linebuf[j] = (row & (0x80 >> j)) ? color : bgcolor;
        }
        ST7735_PushColors(linebuf, 8);
    }
}


void LCD_ShowString8x16(uint8_t x, uint8_t y, const char *str, uint16_t color, uint16_t bgcolor)
{
    while(*str) {
        LCD_ShowChar8x16(x, y, *str, color, bgcolor);
        x += 8; // 每个字符宽8像素
        str++;
    }
}


// 区域刷新的16x16图标显示
void LCD_ShowIcon16x16(uint16_t x, uint16_t y, uint8_t icon_index, uint16_t color, uint16_t bgcolor)
{
    const uint8_t *icon = font16x16_icon[icon_index];
    //uint16_t linebuf[16]; // 一行缓存
    ST7735_SetAddress(x, y, x+15, y+15);
    for(uint8_t row = 0; row < 16; row++) {
        uint8_t byte1 = icon[row*2];
        uint8_t byte2 = icon[row*2+1];
        for(uint8_t col=0; col<8; col++) {
            linebuf[col] = (byte1 & (0x80 >> col)) ? color : bgcolor;
        }
        for(uint8_t col=0; col<8; col++) {
            linebuf[8+col] = (byte2 & (0x80 >> col)) ? color : bgcolor;
        }
        ST7735_PushColors(linebuf, 16);
    }
}
// 区域刷新的16x16 通用显示
void LCD_Show16x16(uint16_t x, uint16_t y, uint8_t icon_index, uint16_t color, uint16_t bgcolor)
{
    const uint8_t *icon = font16x16[icon_index];
    //uint16_t linebuf[16]; // 一行缓存
    ST7735_SetAddress(x, y, x+15, y+15);
    for(uint8_t row = 0; row < 16; row++) {
        uint8_t byte1 = icon[row*2];
        uint8_t byte2 = icon[row*2+1];
        for(uint8_t col=0; col<8; col++) {
            linebuf[col] = (byte1 & (0x80 >> col)) ? color : bgcolor;
        }
        for(uint8_t col=0; col<8; col++) {
            linebuf[8+col] = (byte2 & (0x80 >> col)) ? color : bgcolor;
        }
        ST7735_PushColors(linebuf, 16);
    }
}


// 区域刷新的16x16清空
void LCD_ClearIcon16x16(uint16_t x, uint16_t y, uint16_t bgcolor)
{
    //uint16_t linebuf[16];
    for(uint8_t col=0; col<16; col++) linebuf[col] = bgcolor;
    ST7735_SetAddress(x,y,x+15,y+15);
    for(uint8_t row=0; row<16; row++) {
        ST7735_PushColors(linebuf, 16);
    }
}



void LCD_ShowNum16x24(uint16_t x, uint16_t y, uint8_t num_index, uint16_t color, uint16_t bgcolor)
{
    const uint8_t *p = font16x24_time_num[num_index];
    //uint16_t linebuf[16];
    ST7735_SetAddress(x, y, x + 15, y + 23);
    for(uint8_t row = 0; row < 24; row++)
    {
        uint8_t byteH = p[row * 2];      // 高8位
        uint8_t byteL = p[row * 2 + 1];  // 低8位
        for(uint8_t col = 0; col < 8; col++)
        {
            linebuf[col] = (byteH & (0x80 >> col)) ? color : bgcolor;      // 0~7列
            linebuf[8 + col] = (byteL & (0x80 >> col)) ? color : bgcolor;  // 8~15列
        }
        ST7735_PushColors(linebuf, 16);
    }
}




// void LCD_ShowWeek24x24(uint16_t x, uint16_t y, uint8_t week_index, uint16_t color, uint16_t bgcolor)
// {
//     const uint8_t *p = font24x24_week[week_index];
//     //uint16_t linebuf[24];
//     ST7735_SetAddress(x, y, x + 23, y + 23);
//     for(uint8_t row = 0; row < 24; row++)
//     {
//         uint8_t byte0 = p[row * 3 + 0]; // 高8位
//         uint8_t byte1 = p[row * 3 + 1];
//         uint8_t byte2 = p[row * 3 + 2]; // 低8位
//         for(uint8_t col = 0; col < 8; col++)
//         {
//             linebuf[col] = (byte0 & (0x80 >> col)) ? color : bgcolor;       // 0~7
//             linebuf[8 + col] = (byte1 & (0x80 >> col)) ? color : bgcolor;   // 8~15
//             linebuf[16 + col] = (byte2 & (0x80 >> col)) ? color : bgcolor;  // 16~23
//         }
//         ST7735_PushColors(linebuf, 24);
//     }
// }

void LCD_ShowTimeNum28x40(uint16_t x, uint16_t y, uint8_t num_index, uint16_t color, uint16_t bgcolor)
{
    const uint8_t *dat = font28x40_time_num[num_index];
    
    ST7735_SetAddress(x, y, x + 27, y + 39);
    for (uint8_t row = 0; row < 40; row++)
    {
        uint8_t byte0 = dat[row * 4 + 0];
        uint8_t byte1 = dat[row * 4 + 1];
        uint8_t byte2 = dat[row * 4 + 2];
        uint8_t byte3 = dat[row * 4 + 3];

        // 0~7列
        for (uint8_t col = 0; col < 8; col++)
            linebuf[col] = (byte0 & (0x80 >> col)) ? color : bgcolor;
        // 8~15
        for (uint8_t col = 0; col < 8; col++)
            linebuf[8 + col] = (byte1 & (0x80 >> col)) ? color : bgcolor;
        // 16~23
        for (uint8_t col = 0; col < 8; col++)
            linebuf[16 + col] = (byte2 & (0x80 >> col)) ? color : bgcolor;
        // 24~27（byte3高4位）
        for (uint8_t col = 0; col < 4; col++)
            linebuf[24 + col] = (byte3 & (0x80 >> col)) ? color : bgcolor;

        ST7735_PushColors(linebuf, 28);
    }
}

/**
 * @brief 在LCD上显示一个8x40大小的数字字符
 * * @param x 起始X坐标
 * @param y 起始Y坐标
 * @param num_index 要显示的数字索引 (0-9)
 * @param color 字体颜色
 * @param bgcolor 背景颜色
 */
void LCD_ShowTimeNum8x40(uint16_t x, uint16_t y, uint8_t num_index, uint16_t color, uint16_t bgcolor)
{
    // font8x40_time_num 是一个二维数组，每个字符占 40 字节 (40 行 * 1 字节/行)
    const uint8_t *dat = font8x40_time_num[num_index];
    
    // 8x40 缓冲区，用于存储一行的像素颜色（8个像素点）
    // uint16_t linebuf[8]; 
    
    // 1. 设置LCD的显示区域 (8x40)
    // 宽度是 8 像素 (x 到 x + 7)，高度是 40 像素 (y 到 y + 39)
    ST7735_SetAddress(x, y, x + 7, y + 39);
    
    // 2. 逐行扫描和绘图 (共 40 行)
    for (uint8_t row = 0; row < 40; row++)
    {
        // 获取当前行的字体数据（只需要 1 个字节）
        uint8_t byte0 = dat[row]; 

        // 3. 解析字节，生成 8 个像素点的颜色数据
        // 0~7列 (8个像素)
        for (uint8_t col = 0; col < 8; col++)
        {
            // 使用位掩码 (0x80 >> col) 检查字节中的每一位
            if (byte0 & (0x80 >> col))
            {
                // 如果位为 1，使用字体颜色
                linebuf[col] = color;
            }
            else
            {
                // 如果位为 0，使用背景颜色
                linebuf[col] = bgcolor;
            }
        }

        // 4. 将一行的 8 个像素颜色数据推送到LCD
        ST7735_PushColors(linebuf, 8); 
    }
}


void LCD_Show16x32(uint16_t x, uint16_t y, uint8_t icon_index, uint16_t color, uint16_t bgcolor)
{
    const uint8_t *dat = font16x32[icon_index];
    //uint16_t linebuf[16];
    ST7735_SetAddress(x, y, x + 15, y + 31);
    for (uint8_t row = 0; row < 32; row++)
    {
        uint8_t byte1 = dat[row * 2 + 0];
        uint8_t byte2 = dat[row * 2 + 1];
        for (uint8_t col = 0; col < 8; col++)
            linebuf[col] = (byte1 & (0x80 >> col)) ? color : bgcolor;
        for (uint8_t col = 0; col < 8; col++)
            linebuf[8 + col] = (byte2 & (0x80 >> col)) ? color : bgcolor;
        ST7735_PushColors(linebuf, 16);
    }
}

// 区域刷新的图片显示
void LCD_ShowImage(uint8_t x, uint8_t y, uint8_t width, uint8_t height, const uint16_t *img) {
    ST7735_SetAddress(x, y, x+width-1, y+height-1);
    for(uint8_t row=0; row<height; row++) {
        ST7735_PushColors(&img[row*width], width);
    }
}

// // 区域刷新的单色图片显示
// void LCD_ShowMonoImage(uint8_t x, uint8_t y, uint8_t width, uint8_t height, const uint8_t *img, uint16_t color, uint16_t bgcolor) {
//     uint16_t linebuf[128]; // 最大支持128列
//     uint16_t byte_width = (width+7)/8;
//     ST7735_SetAddress(x, y, x+width-1, y+height-1);
//     for(uint8_t row=0; row<height; row++) {
//         for(uint8_t col=0; col<width; col++) {
//             uint8_t byte = img[row*byte_width + col/8];
//             uint8_t pixel = (byte & (0x80>>(col%8))) ? 1 : 0;
//             linebuf[col] = pixel ? color : bgcolor;
//         }
//         ST7735_PushColors(linebuf, width);
//     }
// }