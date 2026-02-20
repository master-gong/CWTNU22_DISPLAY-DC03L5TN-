#ifndef BSP_GPIO_H_
#define BSP_GPIO_H_

/* Includes ------------------------------------------------------------------*/
#include "main.h"



//背光PWM( TIMER2_CH3 -> PB1 )
#define BACKLIGHT_CTL_GPIO_PORT       GPIOB
#define BACKLIGHT_CTL_GPIO_PIN        GPIO_PIN_1
#define BACKLIGHT_PWM_TIMER           TIMER2
#define BACKLIGHT_PWM_CHANNEL         TIMER_CH_3
#define BACKLIGHT_PWM_FREQ_HZ         10000U

#define BUTTON1_PIN   GPIO_PIN_0  // PA0
#define BUTTON1_GPIO_PORT  GPIOA
#define BUTTON1_VALUE   gpio_input_bit_get(BUTTON1_GPIO_PORT, BUTTON1_PIN)

#define BUTTON2_PIN   GPIO_PIN_1  // PA1
#define BUTTON2_GPIO_PORT  GPIOA
#define BUTTON2_VALUE   gpio_input_bit_get(BUTTON2_GPIO_PORT, BUTTON2_PIN)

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
extern void backlight_set_percent(uint8_t percent);

#endif /*  */
