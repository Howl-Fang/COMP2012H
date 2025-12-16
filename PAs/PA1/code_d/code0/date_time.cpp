#include <iostream>
#include "utils.h"
#include "date_time.h"

char* number2string(int num, int length) {
    if (num < 0) return nullptr;
    
    char *num_string = new char[length + 1];
    int temp = num;
    
    for (int i = length - 1; i >= 0; i--) {
        num_string[i] = '0' + (temp % 10);
        temp /= 10;
    }
    num_string[length] = '\0';
    
    return num_string;
}

char* to_date(int year, int month, int day) {
    if (month >= 13 || month <= 0) return nullptr;
    if (year < 0) return nullptr;
    
    bool leap = is_leap(year);
    int max_days = MONTH_DAYS[month - 1];
    if (month == 2 && leap) max_days++;
    if (day <= 0 || day > max_days) return nullptr;

    char *str_year = number2string(year, 4);
    char *str_month = number2string(month, 2);
    char *str_day = number2string(day, 2);

    char *result1 = concat(str_year, "-");
    char *result2 = concat(result1, str_month);
    char *result3 = concat(result2, "-");
    char *result = concat(result3, str_day);

    delete[] str_year;
    delete[] str_month;
    delete[] str_day;
    delete[] result1;
    delete[] result2;
    delete[] result3;

    return result;
}

char* to_time(int hour, int minute, int second) {
    if (hour >= 24 || hour < 0) return nullptr;
    if (minute >= 60 || minute < 0) return nullptr;
    if (second >= 60 || second < 0) return nullptr;

    char *str_hour = number2string(hour, 2);
    char *str_minute = number2string(minute, 2);
    char *str_second = number2string(second, 2);

    char *result0 = concat("T", str_hour);
    char *result1 = concat(result0, ":");
    char *result2 = concat(result1, str_minute);
    char *result3 = concat(result2, ":");
    char *result = concat(result3, str_second);

    delete[] str_hour;
    delete[] str_minute;
    delete[] str_second;
    delete[] result0;
    delete[] result1;
    delete[] result2;
    delete[] result3;

    return result;
}

char* to_datetime(const char* date, const char* time) {
    return concat(date, time);
}

void split_date_time(const char* datetime, char*& date, char*& time) {
    int len = get_strlen(datetime);
    int t_pos = -1;
    
    for (int i = 0; i < len; i++) {
        if (datetime[i] == 'T') {
            t_pos = i;
            break;
        }
    }
    
    if (t_pos == -1) {
        date = nullptr;
        time = nullptr;
        return;
    }
    
    date = new char[t_pos + 1];
    for (int i = 0; i < t_pos; i++) {
        date[i] = datetime[i];
    }
    date[t_pos] = '\0';
    
    int time_len = len - t_pos;
    time = new char[time_len + 1];
    for (int i = 0; i < time_len; i++) {
        time[i] = datetime[t_pos + i];
    }
    time[time_len] = '\0';
}

int compare_date(const char* date_one, const char* date_two) {
    for (int i = 0; i < 10; i++) {
        if (date_one[i] != date_two[i]) {
            return date_one[i] - date_two[i];
        }
    }
    return 0;
}

int compare_time(const char* time_one, const char* time_two) {
    for (int i = 0; i < 9; i++) {
        if (time_one[i] != time_two[i]) {
            return time_one[i] - time_two[i];
        }
    }
    return 0;
}

int compare_datetime(const char* dt_one, const char* dt_two) {
    char *date1, *time1;
    char *date2, *time2;
    
    split_date_time(dt_one, date1, time1);
    split_date_time(dt_two, date2, time2);
    
    int date_compare = compare_date(date1, date2);
    if (date_compare != 0) {
        delete[] date1;
        delete[] time1;
        delete[] date2;
        delete[] time2;
        return date_compare;
    }
    
    int time_compare = compare_time(time1, time2);
    delete[] date1;
    delete[] time1;
    delete[] date2;
    delete[] time2;
    return time_compare;
}