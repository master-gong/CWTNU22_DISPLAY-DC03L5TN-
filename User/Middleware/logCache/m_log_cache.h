#ifndef  _M_LOG_CACHE_H_
#define  _M_LOG_CACHE_H_


#include "main.h"


// #define  LOG_CACHE_BUFF_SDRAM_SIZE  0x200000   //2M
#define  LOG_CACHE_BUFF_SINGLE_LEN  128 //单条日志缓存长度
#define  LOG_CACHE_BUFF_NUM         10



typedef  struct{
    char buff[LOG_CACHE_BUFF_SINGLE_LEN];   //数据位置信息
    uint8_t    lenght  ;    //数据长度
}log_cache_st;


typedef  struct{
    uint8_t        writePC;             //数据写入位置
    uint8_t        readPC;              //数据读取位置
    log_cache_st   cache[LOG_CACHE_BUFF_NUM];         
}log_queue_st;

typedef  struct{
    uint32_t        writePC;             //写入位置
    uint32_t        readUartPC;           //读取位置  UART
    uint32_t        readEthPC;            //读取位置  网口
}log_sdram_pc_st;



extern void m_log_cache_init(void);             //初始化日志缓存
extern void m_log_info_to_uart_poll(void);  //日志通过UART输出
#endif

