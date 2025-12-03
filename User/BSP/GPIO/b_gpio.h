#ifndef BSP_GPIO_H_
#define BSP_GPIO_H_

/* Includes ------------------------------------------------------------------*/
#include "main.h"



//测试管脚
#define BACKLIGHT_CTL_GPIO_PORT       GPIOB
#define BACKLIGHT_CTL_GPIO_PIN        GPIO_PIN_1
// 测试管脚操作宏
#define BACKLIGHT_CTL_ON      gpio_bit_set(BACKLIGHT_CTL_GPIO_PORT, BACKLIGHT_CTL_GPIO_PIN)
#define BACKLIGHT_CTL_OFF     gpio_bit_reset(BACKLIGHT_CTL_GPIO_PORT, BACKLIGHT_CTL_GPIO_PIN)


#define BUTTON_PIN   GPIO_PIN_0  // PF0
#define BUTTON_GPIO_PORT  GPIOF
#define BUTTON_VALUE   gpio_input_bit_get(BUTTON_GPIO_PORT, BUTTON_PIN)


// // 端口与引脚定义
// #define DISP_GPIO_PORT      GPIOA
// #define DISP_SDI_PIN        GPIO_PIN_7
// #define DISP_CLK_PIN        GPIO_PIN_5
// #define DISP_LE_PIN         GPIO_PIN_4

// // 简单操作宏
// #define DIS_SDI_H     gpio_bit_set(DISP_GPIO_PORT, DISP_SDI_PIN)
// #define DIS_SDI_L     gpio_bit_reset(DISP_GPIO_PORT, DISP_SDI_PIN)

// #define DIS_CLK_H     gpio_bit_set(DISP_GPIO_PORT, DISP_CLK_PIN)
// #define DIS_CLK_L     gpio_bit_reset(DISP_GPIO_PORT, DISP_CLK_PIN)

// #define DIS_LE_H      gpio_bit_set(DISP_GPIO_PORT, DISP_LE_PIN)
// #define DIS_LE_L      gpio_bit_reset(DISP_GPIO_PORT, DISP_LE_PIN)
                      



// //测试管脚
// #define TEST_GPIO_PORT       GPIOB
// #define TEST_GPIO_PIN        GPIO_PIN_6
// // 测试管脚操作宏
// #define TEST_GPIO_H     gpio_bit_set(TEST_GPIO_PORT, TEST_GPIO_PIN)
// #define TEST_GPIO_L     gpio_bit_reset(TEST_GPIO_PORT, TEST_GPIO_PIN)


extern void b_gpio_init(void);

extern void backlight_control_init(void);

#endif /*  */
