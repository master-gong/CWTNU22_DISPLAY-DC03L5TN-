#ifndef __ST7735_H
#define __ST7735_H

#include "main.h"

// 引脚定义
#define LCD_RES_PIN    GPIO_PIN_2  // PA2
#define LCD_A0_PIN     GPIO_PIN_3  // PA3
#define LCD_CS_PIN     GPIO_PIN_4  // PA4
#define LCD_SCK_PIN    GPIO_PIN_5  // PA5
#define LCD_MOSI_PIN   GPIO_PIN_7  // PA7

#define LCD_GPIO_PORT  GPIOA

// GPIO快捷操作
#define LCD_RES_HIGH()   gpio_bit_set(LCD_GPIO_PORT, LCD_RES_PIN)
#define LCD_RES_LOW()    gpio_bit_reset(LCD_GPIO_PORT, LCD_RES_PIN)
#define LCD_A0_HIGH()    gpio_bit_set(LCD_GPIO_PORT, LCD_A0_PIN)
#define LCD_A0_LOW()     gpio_bit_reset(LCD_GPIO_PORT, LCD_A0_PIN)
#define LCD_CS_HIGH()    gpio_bit_set(LCD_GPIO_PORT, LCD_CS_PIN)
#define LCD_CS_LOW()     gpio_bit_reset(LCD_GPIO_PORT, LCD_CS_PIN)
#define LCD_SCK_HIGH()   gpio_bit_set(LCD_GPIO_PORT, LCD_SCK_PIN)
#define LCD_SCK_LOW()    gpio_bit_reset(LCD_GPIO_PORT, LCD_SCK_PIN)
#define LCD_MOSI_HIGH()  gpio_bit_set(LCD_GPIO_PORT, LCD_MOSI_PIN)
#define LCD_MOSI_LOW()   gpio_bit_reset(LCD_GPIO_PORT, LCD_MOSI_PIN)



extern void ST7735_Init(void);
extern void ST7735_Fill(uint16_t color);
extern void ST7735_DrawPixel(uint8_t x, uint8_t y, uint16_t color);
extern void ST7735_SetAddress(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2);
extern void Draw_Coordinate_Axis(void);

extern void ST7735_PushColors(const uint16_t *colors, uint32_t len);
// 新增：区域填充
extern void ST7735_FillRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint16_t color);


extern void LCD_DrawMonochromeImage_V2(uint16_t x, uint16_t y, 
                                uint16_t width, uint16_t height,
                                const uint8_t *data_ptr, 
                                uint16_t fg_color, uint16_t bg_color);

#endif