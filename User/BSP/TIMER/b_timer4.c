#include "gd32f30x.h"

#define TIMER4_PWM_ARR    49    // 2MHz, 100MHz/(49+1)
#define TIMER4_PWM_MAX    100   // 亮度等级数


extern void b_timer4_set_brightness(uint8_t level);

// 初始化TIMER4_CH2(PA2) PWM输出，低电平有效
void b_timer4_pwm_init(void)
{
    rcu_periph_clock_enable(RCU_TIMER4);
    rcu_periph_clock_enable(RCU_GPIOA);

    gpio_init(GPIOA, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_2);

    // 定时器参数
    timer_parameter_struct timer4_initpara;
    timer4_initpara.prescaler         = 0;
    timer4_initpara.alignedmode       = TIMER_COUNTER_EDGE;
    timer4_initpara.counterdirection  = TIMER_COUNTER_UP;
    timer4_initpara.period            = TIMER4_PWM_ARR;
    timer4_initpara.clockdivision     = TIMER_CKDIV_DIV1;
    timer4_initpara.repetitioncounter = 0;
    timer_init(TIMER4, &timer4_initpara);

    // PWM2模式（低有效），注意ocpolarity为LOW
    timer_oc_parameter_struct ocpara;
    timer_channel_output_struct_para_init(&ocpara);
    ocpara.outputstate  = TIMER_CCX_ENABLE;
    ocpara.outputnstate = TIMER_CCXN_DISABLE;
    ocpara.ocpolarity   = TIMER_OC_POLARITY_HIGH; // 低有效
    ocpara.ocnpolarity  = TIMER_OCN_POLARITY_HIGH;
    ocpara.ocidlestate  = TIMER_OC_IDLE_STATE_LOW;
    ocpara.ocnidlestate = TIMER_OCN_IDLE_STATE_LOW;
    timer_channel_output_config(TIMER4, TIMER_CH_2, &ocpara);

    timer_channel_output_mode_config(TIMER4, TIMER_CH_2, TIMER_OC_MODE_PWM1); // PWM2是低有效
    timer_channel_output_shadow_config(TIMER4, TIMER_CH_2, TIMER_OC_SHADOW_DISABLE);

    // 默认熄灭
    b_timer4_set_brightness(0);

    // 使能输出
    timer_channel_output_state_config(TIMER4, TIMER_CH_2, TIMER_CCX_ENABLE);
}

// 设置亮度：0=灭，100=最亮
void b_timer4_set_brightness(uint8_t level)
{
    if(level == 0) {
        // 全高电平（熄灭）
        timer_channel_output_pulse_value_config(TIMER4, TIMER_CH_2, 0); 
    } else if(level >= TIMER4_PWM_MAX) {
        // 全低电平（最亮）
        timer_channel_output_pulse_value_config(TIMER4, TIMER_CH_2, TIMER4_PWM_ARR + 1); 
    } else {
        // 线性映射：level=1时，低电平宽度最小；level=99时接近全低
        uint32_t pulse = ((TIMER4_PWM_ARR + 1) * level) / TIMER4_PWM_MAX;
        timer_channel_output_pulse_value_config(TIMER4, TIMER_CH_2, pulse);
    }
}

// 启动PWM输出
void b_timer4_start(void)
{
    timer_enable(TIMER4);
}

// 停止输出（可选）
void b_timer4_stop(void)
{
    timer_disable(TIMER4);
}
