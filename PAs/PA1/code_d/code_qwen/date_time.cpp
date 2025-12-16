#include "date_time.h"
#include "utils.h"

// Helper function to check if a date is valid
bool is_valid_date(int year, int month, int day) {
    if (month < 1 || month > 12) return false;
    
    // Days in each month (non-leap year)
    int days_in_month[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    
    // Adjust February for leap year
    if (month == 2 && is_leap(year)) {
        days_in_month[2] = 29;
    }
    
    return (day >= 1 && day <= days_in_month[month]);
}

// Helper function to check if a time is valid
bool is_valid_time(int hour, int minute, int second) {
    return (hour >= 0 && hour <= 23 &&
            minute >= 0 && minute <= 59 &&
            second >= 0 && second <= 59);
}

// Helper function to format a number with leading zeros
char* format_with_zeros(int value, int width) {
    int len = 0;
    int temp = value;
    while (temp > 0) {
        len++;
        temp /= 10;
    }
    
    // Handle zero case
    if (value == 0) len = 1;
    
    // Calculate how many zeros to add
    int zeros = width - len;
    if (zeros < 0) zeros = 0;
    
    // Total length: value + zeros + null terminator
    int total_len = width + 1;
    char* result = new char[total_len];
    
    // Add zeros
    for (int i = 0; i < zeros; i++) {
        result[i] = '0';
    }
    
    // Add the value
    char* value_str = new char[len + 1];
    int i = len - 1;
    while (value > 0) {
        value_str[i--] = (value % 10) + '0';
        value /= 10;
    }
    if (len == 0) { // Handle zero case
        value_str[0] = '0';
    }
    
    // Copy value part
    for (int j = 0; j < len; j++) {
        result[zeros + j] = value_str[j];
    }
    
    // Add null terminator
    result[total_len - 1] = '\0';
    
    delete[] value_str;
    return result;
}

char* to_date(int year, int month, int day) {
    if (!is_valid_date(year, month, day)) {
        return nullptr;
    }
    
    // Format: YYYY-MM-DD (10 characters + null terminator)
    char* year_str = format_with_zeros(year, 4);
    char* month_str = format_with_zeros(month, 2);
    char* day_str = format_with_zeros(day, 2);
    
    char* hyphen1 = new char[2];
    hyphen1[0] = '-';
    hyphen1[1] = '\0';
    
    char* hyphen2 = new char[2];
    hyphen2[0] = '-';
    hyphen2[1] = '\0';
    
    char* result = concat(concat(concat(concat(year_str, hyphen1), month_str), hyphen2), day_str);
    
    // Clean up temporary strings
    delete[] year_str;
    delete[] month_str;
    delete[] day_str;
    delete[] hyphen1;
    delete[] hyphen2;
    
    return result;
}

char* to_time(int hour, int minute, int second) {
    if (!is_valid_time(hour, minute, second)) {
        return nullptr;
    }
    
    // Format: THH:MM:SS (9 characters + null terminator)
    char* t_str = new char[2];
    t_str[0] = 'T';
    t_str[1] = '\0';
    
    char* colon1 = new char[2];
    colon1[0] = ':';
    colon1[1] = '\0';
    
    char* colon2 = new char[2];
    colon2[0] = ':';
    colon2[1] = '\0';
    
    char* hour_str = format_with_zeros(hour, 2);
    char* minute_str = format_with_zeros(minute, 2);
    char* second_str = format_with_zeros(second, 2);
    
    char* result = concat(concat(concat(concat(concat(t_str, hour_str), colon1), minute_str), colon2), second_str);
    
    // Clean up temporary strings
    delete[] t_str;
    delete[] colon1;
    delete[] colon2;
    delete[] hour_str;
    delete[] minute_str;
    delete[] second_str;
    
    return result;
}

char* to_datetime(const char* date, const char* time) {
    // The time string already includes the 'T' prefix
    return concat(date, time + 1); // Skip the 'T' in time string
}

void split_date_time(const char* datetime, char*& date, char*& time) {
    // Date is first 10 characters: "YYYY-MM-DD"
    date = new char[11]; // 10 chars + null terminator
    for (int i = 0; i < 10; i++) {
        date[i] = datetime[i];
    }
    date[10] = '\0';
    
    // Time is remaining characters, but need to add 'T' prefix
    int len = get_strlen(datetime);
    int time_len = len - 10 + 1; // +1 for 'T' prefix
    time = new char[time_len + 1]; // +1 for null terminator
    
    time[0] = 'T';
    for (int i = 10; i < len; i++) {
        time[i - 9] = datetime[i];
    }
    time[time_len] = '\0';
}

// Helper function to extract integer from string at given position
int extract_int(const char* str, int start, int length) {
    int value = 0;
    for (int i = 0; i < length; i++) {
        value = value * 10 + (str[start + i] - '0');
    }
    return value;
}

int compare_date(const char* date_one, const char* date_two) {
    // Format: YYYY-MM-DD
    int year1 = extract_int(date_one, 0, 4);
    int month1 = extract_int(date_one, 5, 2);
    int day1 = extract_int(date_one, 8, 2);
    
    int year2 = extract_int(date_two, 0, 4);
    int month2 = extract_int(date_two, 5, 2);
    int day2 = extract_int(date_two, 8, 2);
    
    if (year1 != year2) return year1 - year2;
    if (month1 != month2) return month1 - month2;
    return day1 - day2;
}

int compare_time(const char* time_one, const char* time_two) {
    // Format: THH:MM:SS
    int hour1 = extract_int(time_one, 1, 2);
    int minute1 = extract_int(time_one, 4, 2);
    int second1 = extract_int(time_one, 7, 2);
    
    int hour2 = extract_int(time_two, 1, 2);
    int minute2 = extract_int(time_two, 4, 2);
    int second2 = extract_int(time_two, 7, 2);
    
    if (hour1 != hour2) return hour1 - hour2;
    if (minute1 != minute2) return minute1 - minute2;
    return second1 - second2;
}

int compare_datetime(const char* dt_one, const char* dt_two) {
    // First compare the date part
    int date_compare = compare_date(dt_one, dt_two);
    if (date_compare != 0) return date_compare;
    
    // If dates are equal, compare the time part
    char* time1;
    char* time2;
    char* dummy_date;
    
    split_date_time(dt_one, dummy_date, time1);
    split_date_time(dt_two, dummy_date, time2);
    
    int time_compare = compare_time(time1, time2);
    
    // Clean up temporary strings
    delete[] time1;
    delete[] time2;
    
    return time_compare;
}