#include "main.h"


// extern void gnss_sync_on_t1_tick(void);

// TIMER1: us计数，0~999，1ms溢出
void b_time1_init(void)
{
    rcu_periph_clock_enable(RCU_TIMER1);

    timer_parameter_struct timer_initpara;
    timer_deinit(TIMER1);

    timer_initpara.prescaler         = 0;                 // 100 MHz / (0+1) = 100 MHz (T0触发计数)
    timer_initpara.alignedmode       = TIMER_COUNTER_EDGE;
    timer_initpara.counterdirection  = TIMER_COUNTER_UP;
    timer_initpara.period            = 999;               // 重载值：1000us=1ms
    timer_initpara.clockdivision     = TIMER_CKDIV_DIV1;
    timer_initpara.repetitioncounter = 0;

    timer_init(TIMER1, &timer_initpara);

    // 配置为“从模式”，由TIM0事件触发计数
    timer_slave_mode_select(TIMER1, TIMER_SLAVE_MODE_EXTERNAL0);
    timer_input_trigger_source_select(TIMER1, TIMER_SMCFG_TRGSEL_ITI0); // TIM0的ITR0触发

    // 保留原功能：T1更新事件触发输出
    timer_master_output_trigger_source_select(TIMER1, TIMER_TRI_OUT_SRC_UPDATE);

    // 禁用 ARR 预加载
    timer_auto_reload_shadow_disable(TIMER1);

    // 比较通道0：只用于产生比较中断，不需要输出
    timer_channel_output_mode_config(TIMER1, TIMER_CH_0, TIMER_OC_MODE_TIMING); // 普通定时/比较模式
    timer_channel_output_pulse_value_config(TIMER1, TIMER_CH_0, 99);           // 比较值=99
    // 不需要配置输出使能、极性、影子、快速等
    // 不使能通道输出，只需要中断
    // timer_channel_output_state_config(TIMER1, TIMER_CH_0, TIMER_CCX_DISABLE);

    // 使能通道0比较中断
    timer_interrupt_flag_clear(TIMER1, TIMER_INT_CH0);
    timer_interrupt_enable(TIMER1, TIMER_INT_CH0);

    // 保留原功能：清除更新中断标志（可选启用更新中断）
    timer_interrupt_flag_clear(TIMER1, TIMER_INT_UP);
    timer_interrupt_enable(TIMER1, TIMER_INT_UP); // 根据需要可启用

    // 启用NVIC中断（优先级保持不变）
    nvic_irq_enable(TIMER1_IRQn, 2, 0);
}


//开始计时
void b_time1_start(void)
{
 
    timer_enable(TIMER1);
}

// void TIMER1_IRQHandler(void)
// {
//    if (TIMER_INTF(TIMER1) & TIMER_INT_FLAG_UP) {
//        TIMER_INTF(TIMER1) = ~TIMER_INT_FLAG_UP;
//        gnss_sync_on_t1_tick();
//    }
// }


// void TIMER1_IRQHandler(void)
// {
//    // if(timer_interrupt_flag_get(TIMER2, TIMER_INT_FLAG_UP)) {
//    //     timer_interrupt_flag_clear(TIMER2, TIMER_INT_FLAG_UP);
//    //     timestamp++; // 每1秒累加一次
//    // }

   
//    if (TIMER_INTF(TIMER1) & TIMER_INT_FLAG_UP) {
//        TIMER_INTF(TIMER1) = ~TIMER_INT_FLAG_UP;
//        sysTimestamp++; // 每1秒累加一次
//    }
// }
