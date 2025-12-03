#include "m_util.h"
#include "gd32e23x.h"
#include "b_clock.h"
#include "b_gpio.h"
#include "b_timer.h"
#include "b_uart_all.h"
//#include "b_spi.h"
#include "st7735.h"
#include "SEGGER_RTT.h"
#include "lcd_ui.h"

#include "b_uart_all.h"
// #include "b_spi.h"
// #include "b_iic.h"
// 
// #include "b_dma.h"
// 
// #include "b_iwdg.h"




//extern void mbi5024_port_init(void);

extern void backlight_control_init(void);


/*
    * @brief  BSP drive initialization
    * @param  None
    * @retval None
*/
void m_bsp_drive_initialization(void)
{
	//uint8_t x,y;	
	
    b_mcu_start_config();           //MCU初始化


    backlight_control_init();


    gnss_uart_init_all();

    //b_system_clock_config();        //系统时钟初始化


    b_gpio_init();                  //GPIO初始化

    //b_time5_init();                 //定时器5初始化
    //b_time6_init();                 //定时器6初始化（1us计数，单次触发）

    //b_time0_init();                 //定时器0初始化
    //b_time1_init();                 //定时器1初始化
    //b_time2_init();                 //定时器2初始化
    //b_time3_init();                 //定时器3初始化
    //b_timer4_pwm_init();            //定时器4初始化
    
    //b_usart0_log_init();            //串口0初始化（用于日志输出）



    //m_log_cache_init();             //日志缓存初始化


     //mbi5024_port_init();

   

    //b_time6_start_1us();            //启动定时器6（1us计数，单次触发）
    //b_time5_start();            //启动定时器5（1ms计数）
    //b_time3_start();            //启动定时器3（1PPS输出）
    //b_time2_start();            //启动定时器2（1s计数）
    //b_time1_start();            //启动定时器1（10ms计数）
    //b_time0_start();            //启动定时器0（10us计数）

    
       
    //b_timer4_set_brightness(20);
   // b_timer4_start();

    //b_spi0_init();              //SPI0初始化（用于MBI5024驱动）



    ST7735_Init();              //初始化LCD屏
    

    

    // 初始化 RTT
    SEGGER_RTT_Init();
	// b_dma_init();					//DMA初始化

    // b_iic_config();                 //IIC初始化

    // b_time1_pwmB_init();             //定时器1初始化
	// //b_time2_pwmB_count_init();		 //
    // b_time3_pwmA_init();             //定时器3初始化
	// b_time5_pwmA_count_init();

    // b_usart1_log_ouput_init();      //串口1初始化
    // b_usart2_config();              //串口2初始化
	// b_uart4_config();				//串口4

    // b_iwdg_init();                //独立看门狗初始化

}
   

//void update_display(void)
//{
//    uint16_t us   = TIMER0->CNT;        // 0~99，每步10ns
//    uint16_t ms   = TIMER1->CNT;        // 0~999
//    uint16_t sec  = TIMER2->CNT;        // 0~999
//    uint16_t min  = TIMER3->CNT / 60;   // 秒/60得分
//    uint16_t s    = TIMER3->CNT % 60;   // 秒%60得当前秒
//    // hour变量为累计小时

//    // 组合显示 hour : min : s . ms . us*10
//}



////上层周期循环调用处理
//void m_cyclic_call_process(void)
//{
//    m_led_control_handle();

//    m_util_input_check(&swReserve1, RESERVE_SW1_READ_VALUE); 
//    m_util_input_check(&swReserve2, RESERVE_SW2_READ_VALUE);
//}








