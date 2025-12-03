#include "b_clock.h"
#include "gd32e23x.h"

/*
    * @brief  System clock configuration
    * @param  None
    * @retval None  
*/
//void b_system_clock_config(void)
//{
//    // 0. 必须先使能有源时钟旁路模式
//    rcu_osci_bypass_mode_enable(RCU_HXTAL);
//    // 1. 使能外部25MHz有源晶振
//    rcu_osci_on(RCU_HXTAL);
//    if(rcu_osci_stab_wait(RCU_HXTAL) != SUCCESS) {
//        while(1){} // 外部晶振启动失败
//    }

//    // 2. LDO输出高性能模式以支持高频率
//    rcu_periph_clock_enable(RCU_PMU);
//    PMU_CTL |= PMU_CTL_LDOVS;

//    // 3. 分频、倍频设置
//    rcu_ahb_clock_config(RCU_AHB_CKSYS_DIV1);         // AHB = SYSCLK/1 = 100MHz
//    rcu_apb1_clock_config(RCU_APB1_CKAHB_DIV2);        // APB1 = AHB/2 = 50MHz（≤60MHz）
//    rcu_apb2_clock_config(RCU_APB2_CKAHB_DIV1);        // APB2 = AHB/1 = 100MHz

//    // 4. 配置PLL，选择HXTAL为时钟源，4倍频
//    //rcu_pll_config(RCU_PLLSRC_HXTAL, RCU_PLL_MUL4);    // 25MHz × 4 = 100MHz
//    // rcu_pll_config(RCU_PLLSRC_HXTAL_DIV2, RCU_PLL_MUL8); // (25MHz/2) × 8 = 100MHz
//    
//    rcu_pllpresel_config(RCU_PLLPRESRC_HXTAL);   // <--- 建议加上，明确选HXTAL
//    // 4. 配置PLL，选择HXTAL为时钟源，4倍频
//    rcu_pll_config(RCU_PLLSRC_HXTAL_IRC48M, RCU_PLL_MUL4);    // 25MHz × 4 = 100MHz

//    // 5. 使能PLL并等待
//    rcu_osci_on(RCU_PLL_CK);
//    rcu_osci_stab_wait(RCU_PLL_CK);

//    // 6. 高驱动能力（>108MHz时需使能，这里100MHz可不使能，但保留以兼容高频率）
//    PMU_CTL |= PMU_CTL_HDEN;
//    while(0U == (PMU_CS & PMU_CS_HDRF)){}
//    PMU_CTL |= PMU_CTL_HDS;
//    while(0U == (PMU_CS & PMU_CS_HDSRF)){}

//    // 7. 切换到PLL工作
//    rcu_system_clock_source_config(RCU_CKSYSSRC_PLL);
//    while(rcu_system_clock_source_get() != RCU_SCSS_PLL) {}

//    // 8. 更新全局变量
//    //SystemCoreClock = __SYSTEM_CLOCK_100M_PLL_HXTAL;
//    // 8. 更新SystemCoreClock
//    SystemCoreClockUpdate(); // 建议用这个
//}


//void b_system_clock_config_irc8m_100m(void)
//{
//    // 1. 使能内部8MHz振荡器
//    rcu_osci_on(RCU_IRC8M);
//    if(rcu_osci_stab_wait(RCU_IRC8M) != SUCCESS) {
//        while(1){} // IRC8M启动失败
//    }

//    // 2. LDO输出高性能模式以支持高频率
//    rcu_periph_clock_enable(RCU_PMU);
//    PMU_CTL |= PMU_CTL_LDOVS;

//    // 3. 分频、倍频设置
//    rcu_ahb_clock_config(RCU_AHB_CKSYS_DIV1);         // AHB = SYSCLK/1 = 100MHz
//    rcu_apb1_clock_config(RCU_APB1_CKAHB_DIV2);        // APB1 = AHB/2 = 50MHz（≤60MHz）
//    rcu_apb2_clock_config(RCU_APB2_CKAHB_DIV1);        // APB2 = AHB/1 = 100MHz

//    // 4. 配置PLL，选择IRC8M/2为时钟源，25倍频
//    // IRC8M = 8MHz，/2后=4MHz，4MHz * 25 = 100MHz
//    rcu_pll_config(RCU_PLLSRC_IRC8M_DIV2, RCU_PLL_MUL25);    // IRC8M/2 × 25 = 100MHz

//    // 5. 使能PLL并等待
//    rcu_osci_on(RCU_PLL_CK);
//    rcu_osci_stab_wait(RCU_PLL_CK);

//    // 6. 高驱动能力（>108MHz时需使能，这里100MHz可不使能，但保留以兼容高频率）
//    PMU_CTL |= PMU_CTL_HDEN;
//    while(0U == (PMU_CS & PMU_CS_HDRF)){}
//    PMU_CTL |= PMU_CTL_HDS;
//    while(0U == (PMU_CS & PMU_CS_HDSRF)){}

//    // 7. 切换到PLL工作
//    rcu_system_clock_source_config(RCU_CKSYSSRC_PLL);
//    while(rcu_system_clock_source_get() != RCU_SCSS_PLL) {}

//    // 8. 更新SystemCoreClock
//    SystemCoreClockUpdate();
//}

/*  
    * @brief  MCU 基础外设配置
    * @param  None
    * @retval None
*/
void b_mcu_start_config(void)
{
//    // 1. 使能 AFIO (Alternate Function IO) 和 PMU (Power) 时钟
//    //rcu_periph_clock_enable(RCU_AF);
//    rcu_periph_clock_enable(RCU_PMU);

//    // 2. 设置中断优先级分组为4
//    SCB->AIRCR = (0x5FA << SCB_AIRCR_VECTKEY_Pos) | (0x3 << 8);

//    // 3. PendSV 和 SysTick 优先级编码 (抢占优先级15，响应优先级0)
//    uint32_t priority_group = (SCB->AIRCR & (7 << 8)) >> 8;
//    uint32_t priority = (15 << (8 - priority_group));
//    NVIC->IP[PendSV_IRQn + 16] = priority;
//    NVIC->IP[SysTick_IRQn + 16] = priority;

//    // 4. 关闭JTAG，只保留SWD
//    gpio_pin_remap_config(GPIO_SWJ_SWDPENABLE_REMAP, ENABLE);
}
