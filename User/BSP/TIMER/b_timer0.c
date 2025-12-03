#include "main.h"

// TIMER0: 10ns分辨率，1us溢出，PA8高电平门控（外部时钟模式1）
//void b_time0_init(void)
//{
//    rcu_periph_clock_enable(RCU_TIMER0);
//    rcu_periph_clock_enable(RCU_GPIOA);

//    gpio_init(GPIOA, GPIO_MODE_IPU, GPIO_OSPEED_50MHZ, GPIO_PIN_8); // PA8上拉输入

//    timer_deinit(TIMER0);

//    timer_ic_parameter_struct icpara;
//    icpara.icpolarity  = TIMER_IC_POLARITY_RISING;
//    icpara.icselection = TIMER_IC_SELECTION_DIRECTTI;
//    icpara.icprescaler = TIMER_IC_PSC_DIV1;
//    icpara.icfilter    = 0x0;
//    timer_channel_input_struct_para_init(&icpara);
//    timer_input_capture_config(TIMER0, TIMER_CH_0, &icpara);

//    // 外部时钟模式1（EXTERNAL0），PA8高电平门控
//    timer_slave_mode_select(TIMER0, TIMER_SLAVE_MODE_PAUSE);
//    timer_input_trigger_source_select(TIMER0, TIMER_SMCFG_TRGSEL_CI0FE0);

//    // 禁用 ARR 预加载
//    timer_auto_reload_shadow_disable(TIMER0);

//    // 如果后级有同步，建议加主输出触发
//    timer_master_output_trigger_source_select(TIMER0, TIMER_TRI_OUT_SRC_UPDATE);

//    timer_parameter_struct timer_initpara;
//    timer_initpara.prescaler         = 0;
//    timer_initpara.alignedmode       = TIMER_COUNTER_EDGE;
//    timer_initpara.counterdirection  = TIMER_COUNTER_UP;
//    timer_initpara.period            = 99;
//    timer_initpara.clockdivision     = TIMER_CKDIV_DIV1;
//    timer_initpara.repetitioncounter = 0;
//    timer_init(TIMER0, &timer_initpara);

//    // 不需要使能中断
//   // timer_interrupt_flag_clear(TIMER0, TIMER_INT_UP);
//   // timer_interrupt_enable(TIMER0, TIMER_INT_UP);
//   // nvic_irq_enable(TIMER0_UP_IRQn, 1, 0);
//}

// 开始计时
void b_time0_start(void)
{
    timer_enable(TIMER0); // 允许计数，由PA8门控决定是否实际计数
}



