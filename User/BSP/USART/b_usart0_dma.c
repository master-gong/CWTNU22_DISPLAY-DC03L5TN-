
#include "b_uart_all.h"
#include <string.h>

// 配置宏定义
#define GNSS_USART               USART0
// #define GNSS_USART_DMA           DMA
#define GNSS_DMA_TX_CH           DMA_CH1      // USART0_TX --> DMA_Channel1
#define GNSS_DMA_RX_CH           DMA_CH2      // USART0_RX --> DMA_Channel2

#define GNSS_USART_TX_GPIO       GPIOA
#define GNSS_USART_TX_PIN        GPIO_PIN_9
#define GNSS_USART_RX_GPIO       GPIOA
#define GNSS_USART_RX_PIN        GPIO_PIN_10

#define GNSS_RX_BUF_SIZE 1024
static uint8_t gnss_rx_buf[GNSS_RX_BUF_SIZE];
static uint8_t frame_buff[GNSS_RX_BUF_SIZE];

#define MIN_FRAME_LEN  20   // 最小帧长度

volatile uint8_t gnss_rx_flag = 0;  // 主循环判断是否有新数据
volatile uint32_t gnss_rx_start = 0;// 当前帧数据的起始
volatile uint32_t gnss_rx_len   = 0;

static uint32_t gnss_rx_last_tail = 0;// 上一次已读取的位置
static volatile uint32_t gnss_rx_head = 0; // 应用层已处理到的位置
static volatile uint32_t gnss_rx_tail = 0; // DMA写到的位置

extern void user_gnss_uart_rx_process(const uint8_t *data, uint32_t len);


extern void gnss_uart_dma_receive_disable(void);
extern void gnss_uart_dma_receive_enable(void);
// =========== 1. 初始化 ===========

// GPIO和AF配置（PA9/PA10，AF1）
static void gnss_usart_gpio_init(void)
{
    /* enable COM GPIO clock */
    rcu_periph_clock_enable(RCU_GPIOA);

    /* connect port to USARTx_Tx */
    gpio_af_set(GPIOA, GPIO_AF_1, GPIO_PIN_9);

    /* connect port to USARTx_Rx */
    gpio_af_set(GPIOA, GPIO_AF_1, GPIO_PIN_10);

    /* configure USART Tx as alternate function push-pull */
    gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_9);
    gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_10MHZ, GPIO_PIN_9);

    /* configure USART Rx as alternate function push-pull */
    gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_10);
    gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_10MHZ, GPIO_PIN_10);
}

// USART0 初始化
static void gnss_usart0_init(uint32_t baudrate)
{
    /* enable USART clock */
    rcu_periph_clock_enable(RCU_USART0);
    /* USART configure */
    usart_deinit(GNSS_USART);
    usart_baudrate_set(GNSS_USART, baudrate);
    usart_word_length_set(GNSS_USART, USART_WL_8BIT);
    usart_stop_bit_set(GNSS_USART, USART_STB_1BIT);
    usart_parity_config(GNSS_USART, USART_PM_NONE);
    usart_transmit_config(GNSS_USART, USART_TRANSMIT_ENABLE);
    usart_receive_config(GNSS_USART, USART_RECEIVE_ENABLE);
    usart_enable(GNSS_USART);
}

// DMA初始化（DMA1/2通道，循环模式）
static void gnss_dma_init(void)
{
    rcu_periph_clock_enable(RCU_DMA);

    dma_channel_disable(GNSS_DMA_RX_CH);
    dma_deinit(GNSS_DMA_RX_CH);

    dma_periph_address_config(GNSS_DMA_RX_CH, (uint32_t)&USART_RDATA(GNSS_USART));
    dma_memory_address_config(GNSS_DMA_RX_CH, (uint32_t)gnss_rx_buf);
    dma_transfer_number_config(GNSS_DMA_RX_CH, GNSS_RX_BUF_SIZE);
    dma_priority_config(GNSS_DMA_RX_CH, DMA_PRIORITY_HIGH);
    dma_memory_width_config(GNSS_DMA_RX_CH, DMA_MEMORY_WIDTH_8BIT);
    dma_periph_width_config(GNSS_DMA_RX_CH, DMA_PERIPHERAL_WIDTH_8BIT);
    dma_memory_increase_enable(GNSS_DMA_RX_CH);
    dma_periph_increase_disable(GNSS_DMA_RX_CH);
    dma_transfer_direction_config(GNSS_DMA_RX_CH, DMA_PERIPHERAL_TO_MEMORY);

    dma_circulation_enable(GNSS_DMA_RX_CH);
    //dma_circulation_disable(GNSS_DMA_RX_CH); // 关闭循环
    dma_interrupt_flag_clear(GNSS_DMA_RX_CH, DMA_INT_FLAG_G);

    // 开启中断
    nvic_irq_enable(USART0_IRQn, 1);
    nvic_irq_enable(DMA_Channel1_2_IRQn, 1);  // CH1/CH2共用
}

// 使能DMA接收
void gnss_uart_dma_receive_enable(void)
{
    dma_channel_disable(GNSS_DMA_RX_CH);
    dma_memory_address_config(GNSS_DMA_RX_CH, (uint32_t)gnss_rx_buf);
    dma_transfer_number_config(GNSS_DMA_RX_CH, GNSS_RX_BUF_SIZE);
    dma_circulation_enable(GNSS_DMA_RX_CH);
    dma_channel_enable(GNSS_DMA_RX_CH);
    usart_interrupt_enable(GNSS_USART, USART_INT_IDLE);
    usart_dma_receive_config(GNSS_USART, USART_DENR_ENABLE);
}

void gnss_uart_dma_receive_disable(void)
{
    usart_interrupt_disable(GNSS_USART, USART_INT_IDLE);
    dma_channel_disable(GNSS_DMA_RX_CH);
}

// =========== 2. 启动环形DMA接收 ===========

void gnss_uart_init_all(void)
{
    gnss_usart_gpio_init();
    gnss_usart0_init(115200); // 默认波特率
    gnss_dma_init();
    gnss_uart_dma_receive_disable();

    gnss_rx_head = 0;
    gnss_rx_tail = 0;
}

void gnss_uart_set_baudrate(uint32_t baudrate, uint8_t enable_dma_rx)
{
    usart_disable(GNSS_USART);
    usart_baudrate_set(GNSS_USART, baudrate);
    usart_enable(GNSS_USART);

    if (enable_dma_rx)
        gnss_uart_dma_receive_enable();
    else
        gnss_uart_dma_receive_disable();
}

// =========== 3. USART0空闲中断处理（帧分包） ===========

void USART0_IRQHandler(void)
{
    if(usart_flag_get(GNSS_USART, USART_FLAG_IDLE)){
        volatile uint32_t dummy = USART_RDATA(GNSS_USART);  // 读数据清内部状态
        usart_flag_clear(GNSS_USART, USART_FLAG_IDLE);

        uint32_t dma_remain = dma_transfer_number_get(GNSS_DMA_RX_CH);
        uint32_t dma_pos = GNSS_RX_BUF_SIZE - dma_remain;

        // 计算本次收到的数据长度
        gnss_rx_start = gnss_rx_last_tail;
        uint32_t len;
        if(dma_pos >= gnss_rx_last_tail){
            len = dma_pos - gnss_rx_last_tail;
        }else{
            len = GNSS_RX_BUF_SIZE - gnss_rx_last_tail + dma_pos;
        }

        // 判断长度，不到阈值不处理
        if(len >= MIN_FRAME_LEN){
            gnss_rx_len = len;
            gnss_rx_flag = 1;
            // 关闭IDLE中断，等待主循环处理后再开
            usart_interrupt_disable(GNSS_USART, USART_INT_IDLE);
        }else{
            // 不处理，等待下次数据积累
            // 可以考虑在你主循环定时轮询积累超时后强制处理
        }
    }

    // if(usart_flag_get(GNSS_USART, USART_FLAG_IDLE)){
    //     volatile uint32_t dummy = USART_RDATA(GNSS_USART);// 读数据清内部状态
    //     usart_flag_clear(GNSS_USART, USART_FLAG_IDLE);

    //     uint32_t dma_remain = dma_transfer_number_get(GNSS_DMA_RX_CH);
    //     uint32_t received_len = GNSS_RX_BUF_SIZE - dma_remain;

    //     if(received_len >= MIN_FRAME_LEN){
    //         gnss_uart_dma_receive_disable();
    //         gnss_rx_len = received_len;
    //         gnss_rx_flag = 1;
    //         // // 关闭DMA，准备下一帧
    //         // dma_channel_disable(GNSS_DMA_RX_CH);
    //         // // 关闭IDLE中断，等待主循环处理后再开
    //         // usart_interrupt_disable(GNSS_USART, USART_INT_IDLE);
    //     }
    // }

}

// =========== 4. 应用层回调实现 ===========

void gnss_uart_main_process(void)
{
    if(gnss_rx_flag)
    {
        // 处理数据，不会越界
        if((gnss_rx_start + gnss_rx_len) <= GNSS_RX_BUF_SIZE){
            // 数据未回绕，直接处理
            memcpy(frame_buff, &gnss_rx_buf[gnss_rx_start], gnss_rx_len);
        }else{
            // 数据回绕，拆分两段处理
            uint32_t len1 = GNSS_RX_BUF_SIZE - gnss_rx_start;
            memcpy(frame_buff, &gnss_rx_buf[gnss_rx_start], len1);
            memcpy(&frame_buff[len1], &gnss_rx_buf[0], gnss_rx_len - len1);
        }
        user_gnss_uart_rx_process((const uint8_t*)&frame_buff, gnss_rx_len);
        // 更新已读取指针
        gnss_rx_last_tail = (gnss_rx_start + gnss_rx_len) % GNSS_RX_BUF_SIZE;

        // 清空标志，重开IDLE中断
        gnss_rx_flag = 0;
        usart_interrupt_enable(GNSS_USART, USART_INT_IDLE);
    }

    // if(gnss_rx_flag)
    // {
    //     // 清空标志，重开IDLE中断
    //     gnss_rx_flag = 0;
    //     // 只需处理一次，不用分段
    //     user_gnss_uart_rx_process(gnss_rx_buf, gnss_rx_len);
    //     gnss_uart_dma_receive_enable();
    // }
}

// =========== 5. 发送DMA接口 ===========

static volatile uint8_t gnss_dma_tx_busy = 0;

static void gnss_usart0_dma_send(uint8_t *data, uint16_t len)
{
    if(gnss_dma_tx_busy){
        return;
    }
    gnss_dma_tx_busy = 1;
    dma_channel_disable(GNSS_DMA_TX_CH);

    dma_periph_address_config(GNSS_DMA_TX_CH, (uint32_t)&USART_TDATA(GNSS_USART));
    dma_memory_address_config(GNSS_DMA_TX_CH, (uint32_t)data);
    dma_transfer_number_config(GNSS_DMA_TX_CH, len);
    dma_priority_config(GNSS_DMA_TX_CH, DMA_PRIORITY_HIGH);
    dma_memory_width_config(GNSS_DMA_TX_CH, DMA_MEMORY_WIDTH_8BIT);
    dma_periph_width_config(GNSS_DMA_TX_CH, DMA_PERIPHERAL_WIDTH_8BIT);
    dma_memory_increase_enable(GNSS_DMA_TX_CH);
    dma_periph_increase_disable(GNSS_DMA_TX_CH);
    dma_transfer_direction_config(GNSS_DMA_TX_CH, DMA_MEMORY_TO_PERIPHERAL);

    dma_interrupt_flag_clear(GNSS_DMA_TX_CH, DMA_INT_FLAG_G);
    dma_interrupt_enable(GNSS_DMA_TX_CH, DMA_INT_FTF);

    usart_dma_transmit_config(GNSS_USART, USART_DENT_ENABLE);

    dma_channel_enable(GNSS_DMA_TX_CH);
}

// =========== 6. DMA发送完成中断 ===========

// DMA1/2共用一个IRQ
void DMA_Channel1_2_IRQHandler(void)
{
    // TX完成
    if(dma_interrupt_flag_get(GNSS_DMA_TX_CH, DMA_INT_FLAG_FTF))
    {
        dma_interrupt_flag_clear(GNSS_DMA_TX_CH, DMA_INT_FLAG_G);
        dma_channel_disable(GNSS_DMA_TX_CH);
        usart_dma_transmit_config(GNSS_USART, USART_DENT_DISABLE);
        gnss_dma_tx_busy = 0;
    }

    // 接收完成（仅在单次模式下有意义，循环模式一般不用）
    if(dma_interrupt_flag_get(GNSS_DMA_RX_CH, DMA_INT_FLAG_FTF))
    {
        dma_interrupt_flag_clear(GNSS_DMA_RX_CH, DMA_INT_FLAG_G);
        dma_channel_disable(GNSS_DMA_RX_CH);

        // 这里你可以置标志位，主循环里处理接收到的数据
        gnss_rx_len = GNSS_RX_BUF_SIZE;
        gnss_rx_flag = 1;

        // 如果需要继续接收，重启DMA
        // dma_transfer_number_config(GNSS_DMA_RX_CH, GNSS_RX_BUF_SIZE);
        // dma_channel_enable(GNSS_DMA_RX_CH);
    }
}

// =========== 7. 查询未读长度 ===========

uint32_t gnss_uart_get_unread_len(void)
{
    uint32_t dma_remain = dma_transfer_number_get(GNSS_DMA_RX_CH);
    uint32_t dma_pos = GNSS_RX_BUF_SIZE - dma_remain;
    if(dma_pos >= gnss_rx_tail)
        return dma_pos - gnss_rx_tail;
    else
        return GNSS_RX_BUF_SIZE - gnss_rx_tail + dma_pos;
}

// =========== 8. 发送接口 ===========

void gnss_uart_dma_send(uint8_t *data, uint16_t len)
{
    gnss_usart0_dma_send(data, len);
}