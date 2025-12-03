#include    "main.h"
#include    "m_log_cache.h"
#include    "b_uart_all.h"
#include    "gd32f30x.h"


#include    <stdio.h>
#include    <stdarg.h>
#include    <string.h>




//------------------- 触发DMA发送一条log（由poll函数调用） -------------------
extern void b_usart0_log_dma_start(char *data, uint8_t len);



//------------------- 全局变量 -------------------
static log_queue_st logCache;  // 日志缓存队列（如需多文件共用可extern）

volatile uint8_t log_dma_busy = 0;
static char *g_dma_curr_buf = NULL;
static uint8_t g_dma_curr_len = 0;




extern void m_init_log_cache_queue(log_queue_st *q);
extern uint8_t m_get_log_cache_address(log_queue_st *q, char** pBuff);
extern uint8_t m_write_log_cache_len_info(log_queue_st *q, uint8_t logLen);
extern uint8_t m_read_log_cache_info(log_queue_st *q, char **pBuff, uint8_t *logLen);



//初始化日志缓存
void m_log_cache_init(void)
{
    log_dma_busy = 0;
    //日志缓存初始化
    m_init_log_cache_queue(&logCache);
}

//------------------- 日志DMA发送轮询函数，建议主循环定时调用 -------------------
void m_log_info_to_uart_poll(void)
{
    if(log_dma_busy)  return; // 正在DMA中，直接返回

    char *log_buff = NULL;
    uint8_t logLen = 0;
    // 读取一条log
    if(m_read_log_cache_info(&logCache, &log_buff, &logLen)){
        g_dma_curr_buf = log_buff;
        g_dma_curr_len = logLen;
        log_dma_busy = 1;
        b_usart0_log_dma_start(g_dma_curr_buf, g_dma_curr_len);
        
    }
}




//------------------- 提供给log_console.h的log写入接口 -------------------
void m_log_output_to_cache(const char *format, ...)
{
    int num = 0;
    char *log_buff = NULL;
    va_list args;

    if(m_get_log_cache_address(&logCache, &log_buff) == 0){
        // 缓冲区满，丢弃/覆盖最后一条
        return;
    }
    va_start(args, format);
    num = vsnprintf(log_buff, LOG_CACHE_BUFF_SINGLE_LEN, format, args);
    va_end(args);
    if(num > 0){
        m_write_log_cache_len_info(&logCache, num);
    }
}

