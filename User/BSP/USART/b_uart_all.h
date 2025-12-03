#ifndef BSP_UART_H_
#define BSP_UART_H_
#include "main.h"



extern void gnss_uart_main_process(void);
extern void gnss_uart_init_all(void);
extern void gnss_uart_set_baudrate(uint32_t baudrate, uint8_t enable_dma_rx);
extern void gnss_uart_dma_send(uint8_t *data, uint16_t len);



#endif /*  */


