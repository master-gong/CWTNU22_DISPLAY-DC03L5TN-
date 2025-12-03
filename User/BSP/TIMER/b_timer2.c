#include "main.h"

extern void gnss_sync_on_sec_tick(void);


// TIMER2: ms计数，0~999，1s溢出
void b_time2_init(void)
{
    rcu_periph_clock_enable(RCU_TIMER2);

    timer_parameter_struct timer_initpara;
    timer_deinit(TIMER2);

    timer_initpara.prescaler         = 0;                // 100MHz/1000 = 100kHz
    timer_initpara.alignedmode       = TIMER_COUNTER_EDGE;
    timer_initpara.counterdirection  = TIMER_COUNTER_UP;
    timer_initpara.period            = 999;                // 1000次，1ms
    timer_initpara.clockdivision     = TIMER_CKDIV_DIV1;
    timer_initpara.repetitioncounter = 0;

    timer_init(TIMER2, &timer_initpara);

    // 配置为“从模式”，由TIM1事件触发计数
    timer_slave_mode_select(TIMER2, TIMER_SLAVE_MODE_EXTERNAL0);
    timer_input_trigger_source_select(TIMER2, TIMER_SMCFG_TRGSEL_ITI1); // TIM1的ITR1触发

    // 1s溢出时作为TRGO信号输出
    timer_master_output_trigger_source_select(TIMER2, TIMER_TRI_OUT_SRC_UPDATE);

    // 禁用 ARR 预加载
    timer_auto_reload_shadow_disable(TIMER2);
    

    // 使能溢出中断
    timer_interrupt_flag_clear(TIMER2, TIMER_INT_UP);
    timer_interrupt_enable(TIMER2, TIMER_INT_UP);

    nvic_irq_enable(TIMER2_IRQn, 3, 0);


    
}


//开始计时
void b_time2_start(void)
{
 
    timer_enable(TIMER2);
}


void TIMER2_IRQHandler(void)
{
    // if(timer_interrupt_flag_get(TIMER2, TIMER_INT_FLAG_UP)) {
    //     timer_interrupt_flag_clear(TIMER2, TIMER_INT_FLAG_UP);
    //     timestamp++; // 每1秒累加一次
    // }
    
    if (TIMER_INTF(TIMER2) & TIMER_INT_FLAG_UP) {
        TIMER_INTF(TIMER2) = ~TIMER_INT_FLAG_UP;
        gnss_sync_on_sec_tick();

    }
}

