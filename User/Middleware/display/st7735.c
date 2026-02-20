

#include "st7735.h"

#define LCD_WIDTH   160
#define LCD_HEIGHT  128

#define X_OFFSET 0
#define Y_OFFSET 0


static void LCD_SPI_Init(void)
{
    /* 1. 使能时钟 */
    rcu_periph_clock_enable(RCU_GPIOA);
    rcu_periph_clock_enable(RCU_SPI0);

    /* 2. 配置引脚复用 */
    gpio_af_set(GPIOA, GPIO_AF_0, GPIO_PIN_5 | GPIO_PIN_7);  // SCK, MOSI
    gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_5 | GPIO_PIN_7);
    gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_5 | GPIO_PIN_7);

    /* 3. CS/A0/RES 保持普通IO */
    gpio_mode_set(GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO_PIN_2 | GPIO_PIN_3 | GPIO_PIN_4);
    gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_2 | GPIO_PIN_3 | GPIO_PIN_4);

    /* 4. SPI 配置 */
    spi_parameter_struct spi_init_struct;
    spi_struct_para_init(&spi_init_struct);
    spi_init_struct.trans_mode           = SPI_TRANSMODE_FULLDUPLEX;
    spi_init_struct.device_mode          = SPI_MASTER;
    spi_init_struct.frame_size           = SPI_FRAMESIZE_8BIT;
    spi_init_struct.clock_polarity_phase = SPI_CK_PL_LOW_PH_1EDGE;
    spi_init_struct.nss                  = SPI_NSS_SOFT;
    spi_init_struct.prescale             = SPI_PSC_8; // 可根据需要调整
    spi_init_struct.endian               = SPI_ENDIAN_MSB;
    spi_init(SPI0, &spi_init_struct);

    spi_enable(SPI0);
}

static void SPI_WriteByte(uint8_t data)
{
    while (RESET == spi_i2s_flag_get(SPI0, SPI_FLAG_TBE)); // 等待发送缓冲区空
    spi_i2s_data_transmit(SPI0, data);
    while (RESET == spi_i2s_flag_get(SPI0, SPI_FLAG_TBE)); // 等待传输完成
}


//// 软件SPI发送1字节
//static void SoftSPI_WriteByte(uint8_t data)
//{
//    for (uint8_t i = 0; i < 8; i++) {
//        if (data & 0x80)
//            LCD_MOSI_HIGH();
//        else
//            LCD_MOSI_LOW();
//        LCD_SCK_HIGH();
//        //__NOP(); __NOP(); 
//        LCD_SCK_LOW();
//        //__NOP(); __NOP();
//        data <<= 1;
//    }
//}

// 写命令
static void LCD_WriteCommand(uint8_t cmd)
{
    LCD_CS_LOW();
    LCD_A0_LOW();
    // SoftSPI_WriteByte(cmd);
    SPI_WriteByte(cmd);
    LCD_CS_HIGH();
}

// 写数据
static void LCD_WriteData(uint8_t data)
{
    LCD_CS_LOW();
    LCD_A0_HIGH();
    //SoftSPI_WriteByte(data);
    SPI_WriteByte(data);
    LCD_CS_HIGH();
}

// 复位
static void LCD_Reset(void)
{
    LCD_RES_LOW();
    delay_1ms(50);
    LCD_RES_HIGH();
    delay_1ms(120);
}

//// GPIO初始化
//static void LCD_GPIO_Init(void)
//{
//    rcu_periph_clock_enable(RCU_GPIOA);
//    gpio_mode_set(LCD_GPIO_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE,
//                  LCD_RES_PIN | LCD_A0_PIN | LCD_CS_PIN | LCD_SCK_PIN | LCD_MOSI_PIN);
//    gpio_output_options_set(LCD_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ,
//                            LCD_RES_PIN | LCD_A0_PIN | LCD_CS_PIN | LCD_SCK_PIN | LCD_MOSI_PIN);
//    LCD_CS_HIGH();
//    LCD_SCK_LOW();
//    LCD_MOSI_LOW();
//    LCD_A0_HIGH();
//    LCD_RES_HIGH();
//}

// void ST7735_Init(void)
// {
//     // LCD_GPIO_Init();
//     LCD_SPI_Init();

//     LCD_Reset();

//     LCD_WriteCommand(0x11); // Sleep out
//     delay_1ms(120);

//     LCD_WriteCommand(0x36); 
//     LCD_WriteData(0x60); // 横屏设置，部分屏幕可能需要0xA0，可尝试

//     LCD_WriteCommand(0x3A); 
//     LCD_WriteData(0x05); // 16位色

//     LCD_WriteCommand(0x29); // Display ON
//     delay_1ms(100);


// }

void ST7735_Init(void)
{
    // LCD_GPIO_Init();
    LCD_SPI_Init();

    LCD_Reset();

    delay_1ms(120);

    LCD_WriteCommand(0x11); // Sleep out
    delay_1ms(120);

    LCD_WriteCommand(0xF0);
    LCD_WriteData(0x11);

    LCD_WriteCommand(0xD6);
    LCD_WriteData(0xCB);

    LCD_WriteCommand(0xB1);
    LCD_WriteData(0x01);
    LCD_WriteData(0x04);
    LCD_WriteData(0x01);

    LCD_WriteCommand(0xB2);
    LCD_WriteData(0x05);
    LCD_WriteData(0x3C);
    LCD_WriteData(0x3C);

    LCD_WriteCommand(0xB3);
    LCD_WriteData(0x05);
    LCD_WriteData(0x3C);
    LCD_WriteData(0x3C);
    LCD_WriteData(0x05);
    LCD_WriteData(0x3C);
    LCD_WriteData(0x3C);

    LCD_WriteCommand(0xB4); // Dot inversion
    LCD_WriteData(0x03);
    LCD_WriteData(0x02);

    LCD_WriteCommand(0xC0);
    LCD_WriteData(0x64);
    LCD_WriteData(0x04);
    LCD_WriteData(0x84);

    LCD_WriteCommand(0xC1);
    LCD_WriteData(0xC4);

    LCD_WriteCommand(0xC2);
    LCD_WriteData(0x0D);
    LCD_WriteData(0x00);

    LCD_WriteCommand(0xC3);
    LCD_WriteData(0x8D);
    LCD_WriteData(0x2A);

    LCD_WriteCommand(0xC4);
    LCD_WriteData(0x8D);
    LCD_WriteData(0xEE);

    LCD_WriteCommand(0xC5);
    LCD_WriteData(0x01);

    LCD_WriteCommand(0xE0);
    LCD_WriteData(0x08);
    LCD_WriteData(0x19);
    LCD_WriteData(0x1B);
    LCD_WriteData(0x1E);
    LCD_WriteData(0x3F);
    LCD_WriteData(0x38);
    LCD_WriteData(0x30);
    LCD_WriteData(0x32);
    LCD_WriteData(0x2E);
    LCD_WriteData(0x29);
    LCD_WriteData(0x30);
    LCD_WriteData(0x38);
    LCD_WriteData(0x00);
    LCD_WriteData(0x09);
    LCD_WriteData(0x00);
    LCD_WriteData(0x10);

    LCD_WriteCommand(0xE1);
    LCD_WriteData(0x07);
    LCD_WriteData(0x16);
    LCD_WriteData(0x13);
    LCD_WriteData(0x14);
    LCD_WriteData(0x36);
    LCD_WriteData(0x2F);
    LCD_WriteData(0x29);
    LCD_WriteData(0x2A);
    LCD_WriteData(0x2A);
    LCD_WriteData(0x28);
    LCD_WriteData(0x2F);
    LCD_WriteData(0x3D);
    LCD_WriteData(0x00);
    LCD_WriteData(0x04);
    LCD_WriteData(0x02);
    LCD_WriteData(0x10);

    LCD_WriteCommand(0x2A);
    LCD_WriteData(0x00);
    LCD_WriteData(0x00);
    LCD_WriteData(0x00);
    LCD_WriteData(0x7F);

    LCD_WriteCommand(0x2B);
    LCD_WriteData(0x00);
    LCD_WriteData(0x00);
    LCD_WriteData(0x00);
    LCD_WriteData(0x9F);

    LCD_WriteCommand(0x35);
    LCD_WriteData(0x00);

    LCD_WriteCommand(0x3A); // 65k mode
    LCD_WriteData(0x05);

    LCD_WriteCommand(0x36);
    LCD_WriteData(0x60); //横屏 + BGR，修正颜色顺序

    LCD_WriteCommand(0x21); // Display inversion off

    LCD_WriteCommand(0x29); // Display on

    LCD_WriteCommand(0x2C);

    delay_1ms(100);
}

void ST7735_SetAddress(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2)
{
    LCD_WriteCommand(0x2A);
    LCD_WriteData(0x00); LCD_WriteData(x1 + X_OFFSET);
    LCD_WriteData(0x00); LCD_WriteData(x2 + X_OFFSET);

    LCD_WriteCommand(0x2B);
    LCD_WriteData(0x00); LCD_WriteData(y1 + Y_OFFSET);
    LCD_WriteData(0x00); LCD_WriteData(y2 + Y_OFFSET);

    LCD_WriteCommand(0x2C);
}

void ST7735_DrawPixel(uint8_t x, uint8_t y, uint16_t color)
{
    if (x >= LCD_WIDTH || y >= LCD_HEIGHT) return;
    ST7735_SetAddress(x, y, x, y);
    LCD_WriteData(color >> 8);
    LCD_WriteData(color & 0xFF);
}

void ST7735_Fill(uint16_t color)
{
    ST7735_SetAddress(0, 0, LCD_WIDTH - 1, LCD_HEIGHT - 1);
    for (uint32_t i = 0; i < (uint32_t)LCD_WIDTH * LCD_HEIGHT; i++) {
        LCD_WriteData(color >> 8);
        LCD_WriteData(color & 0xFF);
    }
}

// 高速批量/区域推送像素
void ST7735_PushColors(const uint16_t *colors, uint32_t len)
{
    LCD_CS_LOW();
    LCD_A0_HIGH();
    for(uint32_t i=0; i<len; i++) {
        SPI_WriteByte(colors[i] >> 8);
        SPI_WriteByte(colors[i] & 0xFF);
    }
    LCD_CS_HIGH();
}
// 新增：区域填充
void ST7735_FillRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint16_t color)
{
    ST7735_SetAddress(x, y, x + w - 1, y + h - 1);
    LCD_CS_LOW();
    LCD_A0_HIGH();
    for (uint32_t i = 0; i < (uint32_t)w * h; i++) {
        SPI_WriteByte(color >> 8);
        SPI_WriteByte(color & 0xFF);
    }
    LCD_CS_HIGH();
}





/**
 * @brief 在LCD上显示一个通用的单色图片 (1bpp)
 * * 自动计算每行字节数，并使用低位在前 (LSB First) 方式解析。
 * * @param x 起始X坐标
 * @param y 起始Y坐标
 * @param width 图片宽度 (像素)
 * @param height 图片高度 (像素)
 * @param data_ptr 指向图片数据的指针 (const uint8_t*)
 * @param fg_color 前景颜色 (位为 1 的像素颜色)
 * @param bg_color 背景颜色 (位为 0 的像素颜色)
 */
void LCD_DrawMonochromeImage_V2(uint16_t x, uint16_t y, 
                                uint16_t width, uint16_t height,
                                const uint8_t *data_ptr, 
                                uint16_t fg_color, uint16_t bg_color)
{
    // 动态计算每行所需的字节数 (向上取整: (width + 7) / 8)
    const uint8_t calc_bytes_per_row = (width + 7) / 8;
    
    uint32_t data_index = 0; // 用于追踪数据指针的当前偏移量
    
    // 1. 设置LCD的显示区域
    ST7735_SetAddress(x, y, x + width - 1, y + height - 1);
    
    // 2. 开启高速像素写入模式 
    LCD_CS_LOW(); 
    LCD_A0_HIGH();
    
    // 3. 逐行扫描和绘图
    for (uint16_t row = 0; row < height; row++)
    {
        uint16_t pixel_count = 0; // 追踪当前行已处理的像素数

        // 4. 逐字节解析当前行的数据
        for (uint8_t byte_idx = 0; byte_idx < calc_bytes_per_row; byte_idx++)
        {
            uint8_t current_byte = data_ptr[data_index++]; // 读取当前字节
            
            // 5. 逐位解析当前字节 (使用 LSB-First 逻辑)
            for (uint8_t bit_idx = 0; bit_idx < 8; bit_idx++)
            {
                // 检查是否已达到本行图片的宽度
                if (pixel_count >= width)
                {
                    // 宽度已满，跳出内层循环
                    break; 
                }
                
                uint16_t color_data;
                // LSB-First 解析：从 0x01 (最低位) 开始检查
                if (current_byte & (0x01 << bit_idx)) // 检查 (1 << 0) 到 (1 << 7)
                {
                    color_data = fg_color; // 位为 1，前景颜色
                }
                else
                {
                    color_data = bg_color; // 位为 0，背景颜色
                }
                
                // *** 替换为实际的 16 位颜色写入 SPI 函数调用 ***
                // 写入高字节
                while (RESET == spi_i2s_flag_get(SPI0, SPI_FLAG_TBE)); 
                spi_i2s_data_transmit(SPI0, color_data >> 8);
                while (RESET == spi_i2s_flag_get(SPI0, SPI_FLAG_TBE));
                // 写入低字节
                while (RESET == spi_i2s_flag_get(SPI0, SPI_FLAG_TBE)); 
                spi_i2s_data_transmit(SPI0, color_data & 0xFF);
                while (RESET == spi_i2s_flag_get(SPI0, SPI_FLAG_TBE));

                pixel_count++;
            }
        }
    }
    
    // 6. 关闭SPI传输
    LCD_CS_HIGH();
}





