/**
* @file      log_console.h
* @brief     debug Module APIs.
* @author    gongjunhui
* @date      2020-07-29
* @version   001
* @copyright -
*/
#ifndef DEBUG_LOG_CONSOLE_H_
#define DEBUG_LOG_CONSOLE_H_
// #include "bsp_systick.h"
#include <stdio.h>
#include <string.h>
// #include "SEGGER_RTT.h"
// typedef void    SemaphoreHandle_t;


/** Define the debugging switch: on */
#define LOG_ON                  1
/** Define the debugging switch: off */
#define LOG_OFF                 0


/** Debugging switch */
#define LOG_SWITCH   LOG_ON

/* output log's level */
#define   LOG_LVL_ERROR                  0
#define   LOG_LVL_WARN                   1
#define   LOG_LVL_INFO                   2
#define   LOG_LVL_DEBUG                  3


/**
 * log API  definition
 * NOTE: The `LOG_TAG` and `LOG_LVL` must defined before including the "log_console.h" when you want to use LOG_x API.
 */
#if !defined(LOG_TAG)
    #define LOG_TAG          "NO_TAG"
#endif
#if !defined(LOG_LVL)
    #define LOG_LVL          LOG_LVL_DEBUG
#endif

extern void m_log_output_to_cache(const char *format, ...);

#define __TLS_DBGPRT_INFO(fmt, ...)				     \
do {									             \
        m_log_output_to_cache("\033[1;32m[I]%4.4s->%04d: "fmt"\033[0m", LOG_TAG, __LINE__, ##__VA_ARGS__); \
} while (0)

#define __TLS_DBGPRT_WARNING(fmt, ...)				  \
do {									              \
        m_log_output_to_cache("\033[1;33m[W] %4.4s->%04d: "fmt"\033[0m",  LOG_TAG,__LINE__, ##__VA_ARGS__); \
} while (0)

#define __TLS_DBGPRT_ERR(fmt, ...)				     \
do {									             \
        m_log_output_to_cache("\033[1;31m[E] %4.4s->%04d: "fmt"\033[0m" , LOG_TAG,__LINE__, ##__VA_ARGS__); \
} while (0)

#define __TLS_DBGPRT_DBG(fmt, ...)				     \
do {									             \
        m_log_output_to_cache("\033[1;37m[D] %4.4s->%04d: "fmt"\033[0m",  LOG_TAG,__LINE__, ##__VA_ARGS__); \
} while (0)


#define __TLS_DBGPRT_RAW(fmt, ...)				     \
do {									             \
       printf(fmt,##__VA_ARGS__);                    \
} while (0)


#if ((LOG_LVL >= LOG_LVL_ERROR) && LOG_SWITCH)
    #define LOG_ERR(f,a...)      __TLS_DBGPRT_ERR(f,##a)
#else
    #define LOG_ERR(f,a...)
#endif
#if ((LOG_LVL >= LOG_LVL_WARN) && LOG_SWITCH)
    #define LOG_WARN(f,a...)     __TLS_DBGPRT_WARNING(f,##a)
#else
    #define LOG_WARN(f,a...)
#endif
#if ((LOG_LVL >= LOG_LVL_INFO) && LOG_SWITCH)
    #define LOG_INFO(f,a...)     __TLS_DBGPRT_INFO(f,##a)
#else
    #define LOG_INFO(f,a...)
#endif
#if ((LOG_LVL >= LOG_LVL_DEBUG) && LOG_SWITCH)
    #define LOG_DBG(f,a...)      __TLS_DBGPRT_DBG(f,##a)
#else
    #define LOG_DBG(f,a...)
#endif

#define LOG_RAW(f,a...)      __TLS_DBGPRT_RAW(f,##a)


#endif /* DEBUG_LOG_CONSOLE_H_ */


/*
设置打印信息的字体颜色，在终端类型为"linux"下测试通过。
格式：<ESC>[{attr};{fg}此处为打印信息<ESC>[{gb}m
另一种格式
<ESC>[{attr};{fg};{bg}m
此处为打印信息
<ESC>[RESET;{fg};{bg}m <--此处是复位属性，否则会影响后面的输出信息
0x1b为转义字符"^[" {attr}为字体属性 {fg}为字体颜色 "[0m"为黑色背景

前景色(字体)
30      Black
31      Red
32      Green
33      Yellow
34      Blue
35      Magenta
36      Cyan
37      White
背景色
bg:
40      Black
41      Red
42      Green
43      Yellow
44      Blue
45      Magenta
46      Cyan
47      White

*/

