#include "gd32f30x.h"

// TIMER3: 输出1PPS，整秒同步T2
void b_time3_init(void)
{
    rcu_periph_clock_enable(RCU_TIMER3);
    rcu_periph_clock_enable(RCU_GPIOB);

    // PB9复用推挽输出
    gpio_init(GPIOB, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_9);

    timer_parameter_struct timer3_initpara;
    timer3_initpara.prescaler         = 9999;   // 10kHz
    timer3_initpara.alignedmode       = TIMER_COUNTER_EDGE;
    timer3_initpara.counterdirection  = TIMER_COUNTER_UP;
    timer3_initpara.period            = 9999;   // 1s
    timer3_initpara.clockdivision     = TIMER_CKDIV_DIV1;
    timer3_initpara.repetitioncounter = 0;
    timer_init(TIMER3, &timer3_initpara);

    // 配置CH3为PWM1，脉冲宽度=100个tick=10ms
    timer_oc_parameter_struct ocpara;
    timer_channel_output_struct_para_init(&ocpara);
    ocpara.outputstate  = TIMER_CCX_ENABLE;
    ocpara.outputnstate = TIMER_CCXN_DISABLE;
    ocpara.ocpolarity   = TIMER_OC_POLARITY_LOW;
    ocpara.ocnpolarity  = TIMER_OC_POLARITY_LOW;
    ocpara.ocidlestate  = TIMER_OC_IDLE_STATE_HIGH;
    ocpara.ocnidlestate = TIMER_OC_IDLE_STATE_HIGH;
    timer_channel_output_config(TIMER3, TIMER_CH_3, &ocpara);

    timer_channel_output_pulse_value_config(TIMER3, TIMER_CH_3, 1000); // 100ms高电平
    timer_channel_output_mode_config(TIMER3, TIMER_CH_3, TIMER_OC_MODE_PWM1);
    timer_channel_output_shadow_config(TIMER3, TIMER_CH_3, TIMER_OC_SHADOW_DISABLE);
    timer_channel_output_state_config(TIMER3, TIMER_CH_3, TIMER_CCX_ENABLE);

    // 关键：配置为从模式（EVENT，复位），由T2溢出TRGO（ITR2）触发
    timer_slave_mode_select(TIMER3, TIMER_SLAVE_MODE_RESTART);
    timer_input_trigger_source_select(TIMER3, TIMER_SMCFG_TRGSEL_ITI2);

    //   // 使能溢出中断
    // timer_interrupt_flag_clear(TIMER2, TIMER_INT_UP);
    // timer_interrupt_enable(TIMER2, TIMER_INT_UP);

    // nvic_irq_enable(TIMER2_IRQn, 3, 0);

}

// 启动TIMER3（仅需使能一次即可，后续由T2同步）
void b_time3_start(void)
{
    timer_enable(TIMER3);
}
