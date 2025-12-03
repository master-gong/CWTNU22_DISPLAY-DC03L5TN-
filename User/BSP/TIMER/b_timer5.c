
#include "gd32f30x_it.h"
#include "b_timer.h"


void b_time5_init(void)
{

    // 1. 使能TIM5时钟
    rcu_periph_clock_enable(RCU_TIMER5);

    // 2. 定时器参数结构体初始化
    timer_parameter_struct timer_initpara;
    timer_deinit(TIMER5);

    // 3. 配置参数
    timer_initpara.prescaler         = 99;                // 100MHz / (99+1) = 1MHz，每us计数1次
    timer_initpara.alignedmode       = TIMER_COUNTER_EDGE;
    timer_initpara.counterdirection  = TIMER_COUNTER_UP;
    timer_initpara.period            = 999;               // 

    timer_initpara.clockdivision     = TIMER_CKDIV_DIV1;
    timer_initpara.repetitioncounter = 0;

    timer_init(TIMER5, &timer_initpara);

    // 4. 清除溢出中断标志并使能中断（如需中断）
    timer_interrupt_flag_clear(TIMER5, TIMER_INT_UP);
    timer_interrupt_flag_clear(TIMER5, TIMER_INT_FLAG_UP);
    timer_interrupt_enable(TIMER5, TIMER_INT_UP);

    /* 5. 配置优先级、使能NVIC中断 */
    nvic_irq_enable(TIMER5_IRQn, 1, 1);


    

}

//开始计时
void b_time5_start(void)
{
  // 5. 启动定时器
    timer_enable(TIMER5);
}


void TIMER5_IRQHandler(void)
{
    // if(timer_interrupt_flag_get(TIMER5, TIMER_INT_FLAG_UP) != RESET){
    //     timer_interrupt_flag_clear(TIMER5, TIMER_INT_FLAG_UP);

    //     // 用户代码：定时事件
    //     // ...
    // }

    if (TIMER_INTF(TIMER5) & TIMER_INT_FLAG_UP) {
        TIMER_INTF(TIMER5) = ~TIMER_INT_FLAG_UP;
        // 用户代码：定时事件
        // ...
        disp_refresh_flag = 1; // 设置刷新标志位
    }

}



