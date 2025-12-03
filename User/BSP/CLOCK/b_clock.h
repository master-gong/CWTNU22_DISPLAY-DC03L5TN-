#ifndef __B_CLOCK_H__
#define __B_CLOCK_H__


extern void b_mcu_start_config(void);       //MCU初始化
extern void b_system_clock_config(void);     //系统时钟初始化
extern void b_system_clock_config_irc8m_100m(void);


#endif // __B_CLOCK_H__
