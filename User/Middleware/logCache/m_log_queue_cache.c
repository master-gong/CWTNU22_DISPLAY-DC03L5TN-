#include "m_log_cache.h"

#include "gd32f30x.h"

/*
初始化日志缓存队列
*/
void m_init_log_cache_queue(log_queue_st *q) {
    q->writePC = q->readPC = 0;
}

/*
0:buffer not empty
1:buffer is empty
*/
uint8_t m_is_log_cache_queue_empty(log_queue_st *q) {
    if(q->writePC == q->readPC){
        return 1;
    }
    return 0;   
}

/*
0:buffer not full
1:buffer is full
*/
uint8_t m_is_log_cache_queue_full(log_queue_st *q) {
    if((q->writePC + 1) % LOG_CACHE_BUFF_NUM == q->readPC){
        return 1;
    }
    return 0;
}

/*
获取空闲的数据缓存区地址
1:获取成功
0:获取失败
*/
uint8_t m_get_log_cache_address(log_queue_st *q, char** pBuff)
{
    if (m_is_log_cache_queue_full(q)) {
        return 0;
    }
    *pBuff = q->cache[q->writePC].buff;
    return 1;
}

/*
写入数据长度日志缓存队列
1:写入成功
0:写入失败
*/
uint8_t m_write_log_cache_len_info(log_queue_st *q, uint8_t logLen)
{
    // if (m_is_log_cache_queue_full(q)) {
    //     return 0;
    // }
    q->cache[q->writePC].lenght = logLen;
    q->writePC = (q->writePC + 1) % LOG_CACHE_BUFF_NUM;
    return 1;
}

/*
读取日志数据
1:读取成功
0:读取失败
*/
uint8_t m_read_log_cache_info(log_queue_st *q, char **pBuff, uint8_t *logLen)
{
    if (m_is_log_cache_queue_empty(q)) {
        return 0;
    }
    *pBuff = q->cache[q->readPC].buff;
    *logLen = q->cache[q->readPC].lenght;
    q->readPC = (q->readPC + 1) % LOG_CACHE_BUFF_NUM;
    return 1;
}


