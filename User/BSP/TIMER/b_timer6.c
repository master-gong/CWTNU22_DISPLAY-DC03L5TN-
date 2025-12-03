#include "gd32f30x_it.h"
#include "b_timer.h"
#include "b_spi.h"   // 为了拿到DISP_GPIO_PORT, DISP_LE_PIN


// 初始化TIM6为1us计数，默认关闭
void b_time6_init(void)
{
    // 1. 使能TIM6时钟
    rcu_periph_clock_enable(RCU_TIMER6);

    // 2. 定时器参数结构体初始化
    timer_parameter_struct timer_initpara;
    timer_deinit(TIMER6);

    // 3. 配置参数
    timer_initpara.prescaler         = 99;                // 100MHz / (99+1) = 1MHz，每us计数1次
    timer_initpara.alignedmode       = TIMER_COUNTER_EDGE;
    timer_initpara.counterdirection  = TIMER_COUNTER_UP;
    timer_initpara.period            = 0;                 // 溢出周期=1us(计数1次)

    timer_initpara.clockdivision     = TIMER_CKDIV_DIV1;
    timer_initpara.repetitioncounter = 0;

    timer_init(TIMER6, &timer_initpara);

    // 4. 清除溢出中断标志并使能中断
    timer_interrupt_flag_clear(TIMER6, TIMER_INT_UP);
    timer_interrupt_flag_clear(TIMER6, TIMER_INT_FLAG_UP);
    timer_interrupt_enable(TIMER6, TIMER_INT_UP);

    // 5. 配置优先级、使能NVIC中断
    nvic_irq_enable(TIMER6_IRQn, 1, 1);

    // 默认不启动
    timer_disable(TIMER6);
}

// 启动1us定时（DMA中断中调用即可）
void b_time6_start_1us(void)
{
    timer_counter_value_config(TIMER6, 0);
    timer_enable(TIMER6);
}

void TIMER6_IRQHandler(void)
{
    // if(timer_interrupt_flag_get(TIMER6, TIMER_INT_FLAG_UP) != RESET){
    //     timer_interrupt_flag_clear(TIMER6, TIMER_INT_FLAG_UP);

    //     //LE/NSS拉高，锁存
    //     gpio_bit_set(DISP_GPIO_PORT, DISP_LE_PIN);

    //     timer_disable(TIMER6);
    //     // timer_counter_value_config(TIMER6, 0); // 可选，如果你要只在中断里清零
    // }

    // 判断中断标志是否为UP，直接读写寄存器
    if (TIMER_INTF(TIMER6) & TIMER_INT_FLAG_UP) {
        // 清除中断标志（写1清零）
        TIMER_INTF(TIMER6) = ~TIMER_INT_FLAG_UP;
        // LE/NSS拉高
        GPIO_BOP(DISP_GPIO_PORT) = DISP_LE_PIN;
        // __NOP();
        // // LE/NSS拉低
        // GPIO_BC(DISP_GPIO_PORT) = DISP_LE_PIN;
        // 关闭定时器
        TIMER_CTL0(TIMER6) &= ~TIMER_CTL0_CEN;
        // 如果需要计数器清零：
        // TIMER_CNT(TIMER6) = 0;
    }
}
