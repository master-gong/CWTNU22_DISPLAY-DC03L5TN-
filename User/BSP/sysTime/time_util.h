#ifndef UTIL_TIME_H_
#define UTIL_TIME_H_


#include <stdint.h>

// 标准时间格式（秒时间戳 + 微秒）
typedef struct {
    uint32_t tv_sec;   // Unix 时间戳（从 1970-01-01 00:00:00 UTC）
    uint32_t tv_usec;  // 微秒/毫秒
} _sys_timestamp;


typedef struct {
	  uint8_t tm_sec;   		/* seconds after the minute, 0 to 60
                     		    (0 - 60 allows for the occasional leap second) */
    uint8_t tm_min;   		/* minutes after the hour, 0 to 59 */
    uint8_t tm_hour;  		/* hours since midnight, 0 to 23 */
    uint8_t tm_mday; 	 	  /* day of the month, 1 to 31 */
    uint8_t tm_mon;   		/* months since January, 0 to 11 */
    uint8_t tm_wday;  		/* days since Sunday, 1 to 7 */
    uint8_t tm_lunar_mday; /* day of the month [1-31] */
    uint8_t tm_lunar_mon;  /* months since January [1-12] */
	  uint16_t tm_year;  		 /* years since 1900 */
    uint16_t tm_usec;      /* and microseconds */
    uint32_t timestamp;    /* 各种补偿后的秒数 */
    uint32_t timestamp_utc;    /* UTC时间戳（从 1970-01-01 00:00:00 UTC）*/
    
}_tm;


//------时区设置相关---------
typedef union{
  uint16_t WORD[4];
  struct{
    uint16_t  SWITCH        :  1 ;    /* 夏时令开关*/
    uint16_t  START_MONTH   :  4 ;    /* 夏令时开始月份 0 - 11 */
    uint16_t  END_MONTH     :  4 ;    /* 夏令时结束月份 0 - 11 */
    uint16_t  START_WEEK    :  3 ;    /* 夏令时开始周数 0 - 4 week=4 表示最后一周*/
    uint16_t  END_WEEK      :  3 ;    /* 夏令时结束周数 0 - 4 week=4 表示最后一周 */
    uint16_t  START_DAY     :  3 ;    /* 夏令时开始星期几 0 - 6 */
    uint16_t  END_DAY       :  3 ;    /* 夏令时结束星期几 0 - 6 */
    uint16_t  START_TIME    : 12 ;    /* 夏令时开始时间（分钟） */
    uint16_t  END_TIME      : 12 ;    /* 夏令时结束时间（分钟） */
  }BIT;
}_dstime_st;


typedef struct {
    int  timezone;          //时区 单位min
    int  dstOffset;         //夏令时 时间偏移
    _dstime_st dstTime;     //夏令时 区间
}_single_timezone_st;

typedef struct {
    uint8_t  AutoTimeZone;           //自动时区开关
    _single_timezone_st main;       //主时区
    _single_timezone_st sub;        //副时区
}_timezone_st;



extern char convert_current_time(const _sys_timestamp* sourceTime,  _tm *destTime, _single_timezone_st* zoneInfo, int timeOffset);
extern uint32_t time_to_timestamp(const _tm *tm);

#endif   /* TIME_RTC_H_ */

