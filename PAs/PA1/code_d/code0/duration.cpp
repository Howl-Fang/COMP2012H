#include "utils.h"
#include "date_time.h"
#include "duration.h"
#include <iostream>

const int datetime_base[6] = {0, 12, 30, 24, 60, 60};

int numDigits(int n) {
    if (n == 0) return 1;
    int digits = 0;
    int temp = n;
    while (temp > 0) {
        digits++;
        temp /= 10;
    }
    return digits;
}

void appendInt(char* str, int& index, int n) {
    int digits = numDigits(n);
    int pos = index + digits - 1;
    int temp = n;
    while (temp > 0) {
        str[pos] = '0' + (temp % 10);
        temp /= 10;
        pos--;
    }
    index += digits;
}

char* to_duration(int year, int month, int day, int hour, int minute, int second) {
    if (year == 0 && month == 0 && day == 0 && hour == 0 && minute == 0 && second == 0) {
        char* zero_str = new char[get_strlen(ZERO_DURATION) + 1];
        for (int i = 0; i <= get_strlen(ZERO_DURATION); i++) {
            zero_str[i] = ZERO_DURATION[i];
        }
        return zero_str;
    }

    int len = 2; // 'P' and '\0'
    if (year > 0) len += numDigits(year) + 1;
    if (month > 0) len += numDigits(month) + 1;
    if (day > 0) len += numDigits(day) + 1;
    if (hour > 0 || minute > 0 || second > 0) {
        len++; // 'T'
        if (hour > 0) len += numDigits(hour) + 1;
        if (minute > 0) len += numDigits(minute) + 1;
        if (second > 0) len += numDigits(second) + 1;
    }

    char* result_str = new char[len];
    int index = 0;
    result_str[index++] = 'P';

    if (year > 0) {
        appendInt(result_str, index, year);
        result_str[index++] = 'Y';
    }
    if (month > 0) {
        appendInt(result_str, index, month);
        result_str[index++] = 'M';
    }
    if (day > 0) {
        appendInt(result_str, index, day);
        result_str[index++] = 'D';
    }

    if (hour > 0 || minute > 0 || second > 0) {
        result_str[index++] = 'T';
        if (hour > 0) {
            appendInt(result_str, index, hour);
            result_str[index++] = 'H';
        }
        if (minute > 0) {
            appendInt(result_str, index, minute);
            result_str[index++] = 'M';
        }
        if (second > 0) {
            appendInt(result_str, index, second);
            result_str[index++] = 'S';
        }
    }

    result_str[index] = '\0';
    return result_str;
}

bool is_zero(const char* duration) {
    return get_strlen(duration) == get_strlen(ZERO_DURATION) && 
           compare_date(duration, ZERO_DURATION) == 0;
}

// 其他duration.cpp中的函数需要类似修改，但由于篇幅限制，这里只展示了部分关键修改