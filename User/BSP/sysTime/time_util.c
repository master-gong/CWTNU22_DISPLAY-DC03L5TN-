
#include "sys_user_time.h"

#include "date_lunar.h"




#define MIN_PER_HOUR 60
#define SEC_PER_MIN  60



//默认年
static uint16_t default_year = 2025;

/* 判断是否为闰年 */
uint8_t is_leap_year(uint16_t year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

/* 计算一个月的天数 */
uint8_t days_in_month(uint16_t year, uint8_t month)
{
    static const uint8_t days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    uint8_t day;
    if (month > 11) {
        // 打印日志或直接返回一个安全默认值（例如31）以避免后续错误
        // LOG_ERR("Invalid month value: %d\n", month);
        return 31; // 返回一个默认安全值
    }

    day = days[month];
    if (month == 1 && is_leap_year(year)) {
        day = 29; // 闰年2月
    }
    return day;
}
/* 函数：输入标准Unix时间戳（秒），返回年份 */
uint16_t timestamp_to_year(uint32_t timestamp) 
{
    uint16_t year = 1970;
    uint32_t seconds = timestamp;

    /* 计算年份 */
    while (seconds >= (is_leap_year(year) ? 366UL * 24 * 3600 : 365UL * 24 * 3600)) {
        seconds -= is_leap_year(year) ? 366UL * 24 * 3600 : 365UL * 24 * 3600;
        year++;
    }

    /* 可选：验证年份范围（1970-2106，基于uint32_t限制） */
    // if (year > 2106) {
    //     return 0; // 无效年份（超出uint32_t范围）
    // }

    return year;
}
/* 函数1：将时间信息转换为标准Unix时间戳（秒数，1970-01-01 00:00:00 UTC 起） */
uint32_t time_to_timestamp(const _tm *tm) {
    uint16_t y;
    uint8_t m;
    uint32_t seconds = 0;
    uint16_t year = tm->tm_year + 1900; /* 转换为实际年份 */
    uint8_t month = tm->tm_mon;         /* 0-11 */
    uint8_t day = tm->tm_mday;          /* 1-31 */

    /* 验证输入参数 */
    if (month > 11 || day > days_in_month(year, month) || tm->tm_hour > 23 || tm->tm_min > 59 || tm->tm_sec > 59) {
        return 0; // 无效参数
    }

    /* 年份范围限制（1970-2038，考虑uint32_t上限） */
    if (year < 1970 || year > 2038) {
        return 0; // 无效年份
    }

    /* 计算从 1970 年到指定年份的秒数 */
    for (y = 1970; y < year; y++) {
        seconds += is_leap_year(y) ? 366UL * 24 * 3600 : 365UL * 24 * 3600;
    }

    /* 计算从 1 月到指定月份的秒数 */
    for (m = 0; m < month; m++) {
        seconds += days_in_month(year, m) * 24UL * 3600;
    }

    /* 加上当月天数（tm_mday 从 1 开始，减去 1 天） */
    seconds += (day - 1) * 24UL * 3600;

    /* 加上小时、分钟和秒 */
    seconds += tm->tm_hour * 3600UL;
    seconds += tm->tm_min * 60UL;
    seconds += tm->tm_sec;

    return seconds;
}

/* 函数2：将标准Unix时间戳转换回时间信息（1970-01-01 00:00:00 UTC 起） */
void timestamp_to_time(uint32_t timestamp, _tm* tm) {
    uint8_t month;
    uint16_t year;
    uint32_t seconds;

    /* 初始化结构体 */
    tm->tm_sec = 0;
    tm->tm_min = 0;
    tm->tm_hour = 0;
    tm->tm_mday = 1;
    tm->tm_mon = 0;
    tm->tm_year = 1970 - 1900; /* 起始年份 1970 */
    tm->tm_wday = 0;
    tm->timestamp = timestamp;

    seconds = timestamp;

    /* 计算年份 */
    year = 1970;
    while (seconds >= (is_leap_year(year) ? 366UL * 24 * 3600 : 365UL * 24 * 3600)) {
        seconds -= is_leap_year(year) ? 366UL * 24 * 3600 : 365UL * 24 * 3600;
        year++;
    }
    tm->tm_year = year - 1900;

    /* 计算月份 */
    month = 0;
    while (seconds >= days_in_month(year, month) * 24UL * 3600) {
        seconds -= days_in_month(year, month) * 24UL * 3600;
        month++;
    }
    tm->tm_mon = month;

    /* 计算天数 */
    tm->tm_mday = seconds / (24UL * 3600) + 1;
    seconds %= (24UL * 3600);

    /* 计算小时 */
    tm->tm_hour = seconds / 3600UL;
    seconds %= 3600UL;

    /* 计算分钟 */
    tm->tm_min = seconds / 60UL;

    /* 计算秒 */
    tm->tm_sec = seconds % 60UL;

    /* 计算星期（1970-01-01 是星期四，wday=4） */
    uint32_t total_days = timestamp / (24UL * 3600);
    tm->tm_wday = (total_days + 4) % 7; /* 从1970-01-01的星期四开始计算 */
    if (tm->tm_wday == 0) {
        tm->tm_wday = 7; // 将0（星期日）转换为7
    }

}

/**
 * @brief 计算夏令时切换时间的时间戳
 * 
 * @param year 目标年份（必须 >= 1970）
 * @param month 目标月份（0-11）
 * @param week 目标周数（0-3表示第1-4周，4表示最后一周）
 * @param day_of_week 目标星期几（0-6对应周日到周六）
 * @param time_in_minutes 切换时间（分钟数，从0:00开始计算）
 * @param timeStamp 输出参数，用于存储计算出的时间戳
 * @return uint8_t 0表示成功，1表示参数无效
 * 
 * @note 
 */
uint8_t compute_dst_time(uint16_t year, uint8_t month, uint8_t week, uint8_t day_of_week, uint16_t time_in_minutes, uint32_t* timeStamp) {

	uint8_t dst_day;
	uint16_t y;
	uint32_t seconds = 0;

    // 1. 检查年份是否在支持范围内（大于等于 1970）
    if (year < 1970 || month > 11 || week > 4 || day_of_week > 6) {
        return 1; // 错误：参数无效
    }

    // 2. 计算从 1970 年到目标年份的秒数
    for ( y = 1970; y < year; y++) {
        seconds += is_leap_year(y) ? 366UL * 24 * 3600 : 365UL * 24 * 3600;
    }

    // 3. 计算从 1 月到目标月份的秒数
    for ( uint8_t m = 0; m < month; m++) {
        seconds += days_in_month(year, m) * 24UL * 3600;
    }

    // 4. 计算目标月份第一个指定星期几的日期
	uint8_t first_day_of_month = (seconds / (24UL * 3600) + 4) % 7; /* 从1970-01-01的星期四开始计算 */
    uint8_t day_offset = (day_of_week - first_day_of_month + 7) % 7;
    uint8_t first_desired_dow = 1 + day_offset;

    if (week == 4) {
        // 最后一周：从月份最后一天向前寻找
		uint8_t days_in_this_month = days_in_month(year, month);
		uint8_t last_day_of_week = (first_day_of_month + days_in_this_month - 1) % 7;
		uint8_t days_back = (last_day_of_week - day_of_week + 7) % 7;
        dst_day = days_in_this_month - days_back;
    } else {
        // 计算第 (week + 1) 个指定星期几的日期
        dst_day = first_desired_dow + week * 7;
        if (dst_day > days_in_month(year, month)) {
            return 1; // 错误：日期超出范围
        }
    }

    // 5. 加上计算出的日期的秒数
    seconds += (dst_day - 1) * 24UL * 3600;

    // 6. 加上指定时间（小时和分钟）的秒数
    seconds += (time_in_minutes / MIN_PER_HOUR) * 3600UL;
    seconds += (time_in_minutes % MIN_PER_HOUR) * 60UL;

    // 7. 返回计算出的时间戳
    *timeStamp = seconds;
    return 0; // 成功
}




// 时区 夏令时补偿函数
// year : 年份 2025
// nowTime : 当前时间戳
// dstTime : 夏令时补偿后的时间戳
// zoneInfo : 时区信息
void time_main_dst_compensation(uint16_t year, uint32_t nowTime, uint32_t *dstTime, _single_timezone_st* zoneInfo) 
{
    int32_t timezone_offset_sec, dst_offset_sec;
    uint32_t dst_start_time, dst_end_time;
    uint8_t dstRes, dstRes2;
    // 初始化dstTime为当前时间
    *dstTime = nowTime;
    //  LOG_DBG("Time=%u \r\n", *dstTime);
    // 应用标准时区偏移
    timezone_offset_sec = zoneInfo->timezone * SEC_PER_MIN; // 将分钟转换为秒
    *dstTime += timezone_offset_sec;
    // LOG_DBG("Time=%u \r\n", *dstTime);
    // 检查夏令时开关是否开启
    if (zoneInfo->dstTime.BIT.SWITCH) {
        // 计算夏令时开始时间
        dstRes = compute_dst_time(
            year,
            zoneInfo->dstTime.BIT.START_MONTH,
            zoneInfo->dstTime.BIT.START_WEEK,
            zoneInfo->dstTime.BIT.START_DAY,
            zoneInfo->dstTime.BIT.START_TIME,
            &dst_start_time
        );
        // 计算夏令时结束时间
        dstRes2 = compute_dst_time(
            year,
            zoneInfo->dstTime.BIT.END_MONTH,
            zoneInfo->dstTime.BIT.END_WEEK,
            zoneInfo->dstTime.BIT.END_DAY,
            zoneInfo->dstTime.BIT.END_TIME,
            &dst_end_time
        );
        // 如果开始时间或结束时间无效，直接退出
        if (dstRes|| dstRes2
        ) {
            //LOG_ERR("Invalid DST date: %ld %ld %d\r\n",dst_start_time, dst_end_time, year);
            return;
        }
        // 如果开始时间晚于结束时间，说明夏令时跨年，需要调整结束年份
        if (dst_start_time > dst_end_time) {
            // 夏令时跨年，结束时间需要加一年
            dstRes2 = compute_dst_time(
                year + 1,
                zoneInfo->dstTime.BIT.END_MONTH,
                zoneInfo->dstTime.BIT.END_WEEK,
                zoneInfo->dstTime.BIT.END_DAY,
                zoneInfo->dstTime.BIT.END_TIME,
                &dst_end_time
            );
            if (dstRes2) {
                //LOG_ERR("Invalid DST date: %ld %ld %d\r\n",dst_start_time, dst_end_time, year);
                return;
            }
        }
        // **在此处，应用夏令时偏移到 dst_end_time**
        dst_offset_sec = zoneInfo->dstOffset * SEC_PER_MIN; // 将分钟转换为秒
        dst_end_time -= dst_offset_sec; // 因为结束时间是在夏令时结束的瞬间，已经减去偏移
        // 检查当前时间是否在夏令时期间
        if (*dstTime >= dst_start_time && *dstTime < dst_end_time) {
            // 在夏令时期间，应用夏令时偏移
            dst_offset_sec = zoneInfo->dstOffset * SEC_PER_MIN; // 将分钟转换为秒
            *dstTime += dst_offset_sec;
        }
    }
}



//验证输入参数是否正确
//tm_year : 2025/2026   0使用default_year
//返回值：1 错误 0 成功
uint8_t check_dst_time(_dstime_st* dst_time, uint16_t tm_year)
{
    uint32_t dst_end_time;
    uint8_t datRes;
    if(tm_year == 0){
        tm_year = default_year;
    }
    // 计算夏令时结束时间
    datRes = compute_dst_time(
        tm_year,
        dst_time->BIT.END_MONTH,
        dst_time->BIT.END_WEEK,
        dst_time->BIT.END_DAY,
        dst_time->BIT.END_TIME,
        &dst_end_time
    );
    return datRes;
}




//转换当前时间
char convert_current_time(const _sys_timestamp* sourceTime,  _tm *destTime, _single_timezone_st* zoneInfo, int timeOffset)
{
    uint32_t tempTimestamp = sourceTime->tv_sec;
    uint8_t time_buff[5];

    destTime->timestamp_utc = sourceTime->tv_sec;

    // LOG_DBG("%d-%d-%d %d %d:%d:%d\r\n",
    //         sourceTime->tm_year,sourceTime->tm_mon+1,sourceTime->tm_mday,sourceTime->tm_wday,
    //         sourceTime->tm_hour,sourceTime->tm_min,sourceTime->tm_sec);

    // LOG_DBG("sourceTime:%u.%u\n", sourceTime->tv_sec, sourceTime->tv_usec);
    default_year = timestamp_to_year(sourceTime->tv_sec); 
    // LOG_DBG("year:%d\r\n", default_year);
    // 计算时间偏移
    if((timeOffset>=-30)&&(timeOffset<=30)){
        tempTimestamp += timeOffset*60;
    }
    uint32_t desTimestamp = 0;
    time_main_dst_compensation(default_year, tempTimestamp, &desTimestamp, zoneInfo);
    
    timestamp_to_time(desTimestamp, destTime);

    //计算阴历
    GetChinaCalendar(destTime->tm_year, destTime->tm_mon+1,destTime->tm_mday, time_buff);
    destTime->tm_lunar_mday = time_buff[3];  /* day of the month [1-31] */
    destTime->tm_lunar_mon = time_buff[2];   /* months since January [1-12] */

    //记录毫秒
    destTime->tm_usec = sourceTime->tv_usec;
    
    return 0;
}
