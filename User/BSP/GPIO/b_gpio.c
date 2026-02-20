#include "b_gpio.h"
#include "gd32e23x_timer.h"


typedef  struct{
	uint8_t    value;        //0未按下 1-5  连续短按1-3次  0xFF:长按
    uint8_t    status;       //1按下  2抬起  滤波确定后的状态
    uint16_t   down_conut;   //按下计数
    uint16_t   up_conut;     //抬起计数
    uint16_t   press_conut;  //短按计数
}_button_check_st;

#define LONG_PRESS_COUNT   (1500/10)    //长按计数
#define DOWN_FILTER_COUNT  (50/10)     //按下滤波计数
#define UP_FILTER_COUNT    (150/10)     //抬起滤波计数

static _button_check_st  KEY_INFO1, KEY_INFO2;

static uint16_t s_backlight_period = 0U;


//按键滤波计数
static void m_util_input_check(_button_check_st* checkInfo, uint8_t inValue)
{
    if(0 == inValue){
        checkInfo->up_conut = 0;
		if(checkInfo->down_conut<= LONG_PRESS_COUNT){ //按下滤波计数
			checkInfo->down_conut++;
		}   
	    if(checkInfo->down_conut == DOWN_FILTER_COUNT){
			checkInfo->status = 1;
			checkInfo->press_conut++;
		}else if(checkInfo->down_conut == LONG_PRESS_COUNT){
			//LOG_DBG("Press the key: long\r\n");
			checkInfo->down_conut = LONG_PRESS_COUNT;
			checkInfo->press_conut = 80;
			checkInfo->value = 0xFF;
		}
	}else{
		checkInfo->down_conut = 0;
		if(checkInfo->up_conut <= UP_FILTER_COUNT){
            checkInfo->up_conut++;
        }   
	    if(checkInfo->up_conut == UP_FILTER_COUNT){
			checkInfo->status = 2;
			if(checkInfo->press_conut == 1){
				checkInfo->value = 1;
	    	   // LOG_DBG("short\r\n");
	    	}else if((checkInfo->press_conut == 2)){
                checkInfo->value = 2;
	    	    //LOG_DBG("2 times short.\r\n");
			}else if((checkInfo->press_conut == 3)){
				checkInfo->value = 3;
	    	   // LOG_DBG("3 times short.\r\n");    
			}else if((checkInfo->press_conut == 4)){
				checkInfo->value = 4;
	    	    //LOG_DBG("4 times short.\r\n");    
			}else if((checkInfo->press_conut == 5)){
				checkInfo->value = 5;
	    	    //LOG_DBG("5 times short.\r\n");    
			}
			checkInfo->press_conut = 0;
	    }
	}
}

//按键处理
void b_key_process(void)
{
    m_util_input_check(&KEY_INFO1, BUTTON1_VALUE);
    m_util_input_check(&KEY_INFO2, BUTTON2_VALUE);
}

//获取按键状态
uint8_t b_get_key1_value(void)
{
    uint8_t ret = KEY_INFO1.value;
    if(ret != 0){
        KEY_INFO1.value = 0;
    }
    return ret;
}

uint8_t b_get_key2_value(void)
{
    uint8_t ret = KEY_INFO2.value;
    if(ret != 0){
        KEY_INFO2.value = 0;
    }
    return ret;
}

//extern void gnss_sync_on_1pps(void); // 1PPS中断回调



//static void disp_gpio_init(void)
//{

//  2. 配置PA4、PA5、PA7为推挽输出 50MHz
//  gpio_init(DISP_GPIO_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, 
//              DISP_SDI_PIN | DISP_CLK_PIN | DISP_LE_PIN);

//  // 可选：初始化输出电平
//  gpio_bit_reset(DISP_GPIO_PORT, DISP_SDI_PIN | DISP_CLK_PIN | DISP_LE_PIN);
//}

//void gnss_1pps_exti_init(void)
//{
//    /* 1. 使能GPIOB和AFIO时钟 */
//    rcu_periph_clock_enable(RCU_GPIOB);
//    rcu_periph_clock_enable(RCU_AF);

//    /* 2. 配置PB2为浮空输入/上拉输入 */
//    gpio_init(GPIOB, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, GPIO_PIN_2);
//    // 或用上拉输入（可选，根据硬件）
//    // gpio_init(GPIOB, GPIO_MODE_IPU, GPIO_OSPEED_50MHZ, GPIO_PIN_2);

//    /* 3. 连接EXTI2线到PB2 */
//    gpio_exti_source_select(GPIO_PORT_SOURCE_GPIOB, GPIO_PIN_SOURCE_2);

//    /* 4. 配置EXTI2为上升沿触发 */
//    exti_init(EXTI_2, EXTI_INTERRUPT, EXTI_TRIG_RISING);

//    /* 5. 清除中断标志 */
//    exti_interrupt_flag_clear(EXTI_2);

//    /* 6. 配置NVIC，允许EXTI2中断 */
//    nvic_irq_enable(EXTI2_IRQn, 2, 0); // 优先级可调
//}
//背光控制引脚初始化 
void backlight_control_init(void)
{
   uint32_t timer_clock;
   uint32_t prescaler;
   uint32_t period;
   timer_parameter_struct timer_initpara;
   timer_oc_parameter_struct ocpara;

   rcu_periph_clock_enable(RCU_GPIOB);
   rcu_periph_clock_enable(RCU_TIMER2);

   gpio_mode_set(BACKLIGHT_CTL_GPIO_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, BACKLIGHT_CTL_GPIO_PIN);
   gpio_output_options_set(BACKLIGHT_CTL_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, BACKLIGHT_CTL_GPIO_PIN);
   gpio_af_set(BACKLIGHT_CTL_GPIO_PORT, GPIO_AF_1, BACKLIGHT_CTL_GPIO_PIN);

   timer_deinit(BACKLIGHT_PWM_TIMER);

   timer_clock = rcu_clock_freq_get(CK_APB1);
   if (0U == timer_clock) {
       timer_clock = SystemCoreClock;
   }

   period = 1000U - 1U;
   prescaler = (timer_clock / (BACKLIGHT_PWM_FREQ_HZ * (period + 1U)));
   if (prescaler == 0U) {
       prescaler = 1U;
   }
   prescaler -= 1U;

   timer_struct_para_init(&timer_initpara);
   timer_initpara.prescaler         = (uint16_t)prescaler;
   timer_initpara.alignedmode       = TIMER_COUNTER_EDGE;
   timer_initpara.counterdirection  = TIMER_COUNTER_UP;
   timer_initpara.period            = period;
   timer_initpara.clockdivision     = TIMER_CKDIV_DIV1;
   timer_initpara.repetitioncounter = 0U;
   timer_init(BACKLIGHT_PWM_TIMER, &timer_initpara);
   timer_auto_reload_shadow_enable(BACKLIGHT_PWM_TIMER);

   timer_channel_output_struct_para_init(&ocpara);
   ocpara.outputstate  = TIMER_CCX_ENABLE;
   ocpara.outputnstate = TIMER_CCXN_DISABLE;
   ocpara.ocpolarity   = TIMER_OC_POLARITY_HIGH;
   ocpara.ocnpolarity  = TIMER_OCN_POLARITY_HIGH;
   ocpara.ocidlestate  = TIMER_OC_IDLE_STATE_LOW;
   ocpara.ocnidlestate = TIMER_OCN_IDLE_STATE_LOW;
   timer_channel_output_config(BACKLIGHT_PWM_TIMER, BACKLIGHT_PWM_CHANNEL, &ocpara);
   timer_channel_output_mode_config(BACKLIGHT_PWM_TIMER, BACKLIGHT_PWM_CHANNEL, TIMER_OC_MODE_PWM0);
   timer_channel_output_shadow_config(BACKLIGHT_PWM_TIMER, BACKLIGHT_PWM_CHANNEL, TIMER_OC_SHADOW_ENABLE);

   s_backlight_period = (uint16_t)period;
   backlight_set_percent(0U);

   timer_enable(BACKLIGHT_PWM_TIMER);

}

void backlight_set_percent(uint8_t percent)
{
    uint32_t pulse;
    uint32_t period;

    if (percent > 100U) {
        percent = 100U;
    }

    if (0U == s_backlight_period) {
        s_backlight_period = 1000U - 1U;
    }

    period = s_backlight_period;
    pulse = ((period + 1U) * percent) / 100U;
    if (pulse > period) {
        pulse = period;
    }

    timer_channel_output_pulse_value_config(BACKLIGHT_PWM_TIMER, BACKLIGHT_PWM_CHANNEL, pulse);
}

void b_gpio_init(void)
{
    //按键
    rcu_periph_clock_enable(RCU_GPIOA);
    gpio_mode_set(BUTTON1_GPIO_PORT, GPIO_MODE_INPUT, GPIO_PUPD_PULLUP, BUTTON1_PIN);
    gpio_mode_set(BUTTON2_GPIO_PORT, GPIO_MODE_INPUT, GPIO_PUPD_PULLUP, BUTTON2_PIN);
    


    /* GPIO Ports Clock Enable */
    // rcu_periph_clock_enable(RCU_GPIOB);// 1. 使能GPIOA时钟

    // gpio_init(TEST_GPIO_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, TEST_GPIO_PIN);

    // gpio_bit_reset(TEST_GPIO_PORT, TEST_GPIO_PIN);

   // disp_gpio_init(); // 显示相关GPIO初始化

  // gnss_1pps_exti_init(); // 1PPS外部中断初始化


    // gpio_led_init();                //LED指示灯
    // gpio_dac_init();                //DAC
    // gpio_dc_motor_init();           //直流DC电机
    // gpio_input_switch_init();       //输入开关
    // gpio_step_motor_init();         //步进电机
    // gpio_uart485_init();            //通讯485端口
    // gpio_ray_switch_init();         //光管开关初始化

}

void EXTI2_IRQHandler(void)
{
    if(exti_interrupt_flag_get(EXTI_2) != RESET)
    {
        // ==== 你的1PPS处理代码（比如计数、同步等） ====
        // sysTimestamp = gnssInfo.timestamp+1; // GNSS数据结构体
        
        //gnss_sync_on_1pps();
        exti_interrupt_flag_clear(EXTI_2); // 清除中断标志
    }
}
