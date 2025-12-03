#ifndef BSP_TIMER_H_
#define BSP_TIMER_H_

/* Includes ------------------------------------------------------------------*/
#include "main.h"




extern void b_time5_init(void);
extern void b_time5_start(void);
extern void b_time6_init(void);
extern void b_time6_start_1us(void);

extern void b_time0_init(void);
extern void b_time0_start(void);
extern void b_time1_init(void);
extern void b_time1_start(void);
extern void b_time2_init(void);
extern void b_time2_start(void);
extern void b_time3_init(void);
extern void b_time3_start(void);



extern void b_timer4_pwm_init(void);
// 设置亮度：0=灭，100=最亮
extern void b_timer4_set_brightness(uint8_t level);
// 启动PWM输出
extern void b_timer4_start(void);
// 停止输出（可选）
extern void b_timer4_stop(void);


#endif /*  */

