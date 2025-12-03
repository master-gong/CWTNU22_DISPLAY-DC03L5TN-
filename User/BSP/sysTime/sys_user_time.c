
#include "sys_user_time.h"

volatile uint32_t sysTimestamp;
volatile uint16_t sysMicroseconds;
volatile int16_t sysPreSecUs; //当前每秒需要补偿的微秒数
volatile int16_t nowOffsetUs; //当前需要补偿的微秒数

//时间大于0就是要加快
typedef struct {
    uint8_t   setState; // 0: 调整完毕  1: 调整开始   2: 调整中
    int16_t   ms;    // 毫秒  
    int64_t   sec;   // 秒的补偿值
    // uint8_t   dir;   // 方向  0不调整 1：加快 2：调慢
} _set_time_t;

 _set_time_t offsetTime;

void timer_callback(void)
{
    // precise_task_run=0;
    //正常的秒计数
    sysMicroseconds++;
    if (sysMicroseconds > 999) {
        sysMicroseconds= 0;
        sysTimestamp++;
        nowOffsetUs += sysPreSecUs;
        if(nowOffsetUs>=1000){
            nowOffsetUs -= 1000;
            sysMicroseconds+=1;
        }else if(nowOffsetUs<=-1000){
            nowOffsetUs += 1000;
            sysMicroseconds = 999;
            sysTimestamp-=1;
        }
    }

    // //守时补偿
    // if((nowOffsetUs!=0)||
    //     (frc1.load.data != FRC1_1MS_RELOAD)){
    //     if(nowOffsetUs > 0){ 
    //         frc1.load.data = FRC1_1MS_RELOAD - FRC1_TICKS_PER_US;
    //         nowOffsetUs --;
    //     }else if(nowOffsetUs < 0){ 
    //         frc1.load.data = FRC1_1MS_RELOAD + FRC1_TICKS_PER_US;
    //         nowOffsetUs ++;
    //     }else{
    //         frc1.load.data = FRC1_1MS_RELOAD;
    //     }
    // }

    // 动态补偿（offsetTime）
    if (offsetTime.setState == 1) { //开始调整
        if(offsetTime.ms > 0){ //时间偏慢
            if(sysMicroseconds < 998){
                sysMicroseconds +=1;
                offsetTime.ms--;
            }
        }else if(offsetTime.ms < 0){  //时间偏快
            if(sysMicroseconds > 1){
                sysMicroseconds -=1;
                offsetTime.ms++;
            }
        }else{
           offsetTime.setState = 0; //调整完毕
           sysTimestamp += offsetTime.sec;
        }
        //return; //补偿期间不做后续其他处理
    }


    // //信号触发
    // if(sysMicroseconds==0){
    //     OUT_1PPS_H;
    //     xSemaphoreGiveFromISR(precise_run_sema, NULL);
    //     portYIELD_FROM_ISR();
        
    // }else if(sysMicroseconds==100){
    //     OUT_1PPS_L;

    // }
    // // else if(sysMicroseconds==500){
    // //     xSemaphoreGiveFromISR(precise_run_sema, NULL);
    // //     portYIELD_FROM_ISR();
    // // }
}



int get_system_time_ms(_sys_timestamp *tv)
{
    if (tv) {
        tv->tv_sec = sysTimestamp;
        tv->tv_usec = (uint32_t)sysMicroseconds;
    }
    return 0;
}