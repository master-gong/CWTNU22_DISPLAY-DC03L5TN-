#include "b_gpio.h"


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

static _button_check_st  KEY_INFO;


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
    m_util_input_check(&KEY_INFO, BUTTON_VALUE);
}

//获取按键状态
uint8_t b_get_key_value(void)
{
    uint8_t ret = KEY_INFO.value;
    if(ret != 0){
        KEY_INFO.value = 0;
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
   rcu_periph_clock_enable(RCU_GPIOB);
   gpio_mode_set(BACKLIGHT_CTL_GPIO_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, BACKLIGHT_CTL_GPIO_PIN);
   gpio_output_options_set(BACKLIGHT_CTL_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, BACKLIGHT_CTL_GPIO_PIN);
   BACKLIGHT_CTL_OFF;

}

void b_gpio_init(void)
{
    //按键
    rcu_periph_clock_enable(RCU_GPIOF);
    gpio_mode_set(BUTTON_GPIO_PORT, GPIO_MODE_INPUT, GPIO_PUPD_PULLUP, BUTTON_PIN);
    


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
