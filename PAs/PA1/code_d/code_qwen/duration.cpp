#include "duration.h"
#include "date_time.h"
#include "utils.h"

extern const char* ZERO_DURATION = "P0Y";

// Helper function to check if a character is a digit
bool is_digit(char c) {
    return c >= '0' && c <= '9';
}

// Helper function to extract integer value from duration string
int extract_duration_value(const char* duration, char unit) {
    int value = 0;
    bool found = false;
    
    for (int i = 0; duration[i] != '\0'; i++) {
        if (is_digit(duration[i])) {
            int num = 0;
            while (is_digit(duration[i])) {
                num = num * 10 + (duration[i] - '0');
                i++;
            }
            
            if (duration[i] == unit) {
                value = num;
                found = true;
            }
        }
    }
    
    return found ? value : 0;
}

char* to_duration(int year, int month, int day, int hour, int minute, int second) {
    // Check for zero duration
    if (year == 0 && month == 0 && day == 0 && hour == 0 && minute == 0 && second == 0) {
        int len = get_strlen(ZERO_DURATION);
        char* result = new char[len + 1];
        for (int i = 0; i < len; i++) {
            result[i] = ZERO_DURATION[i];
        }
        result[len] = '\0';
        return result;
    }
    
    // Calculate length of result string
    int len = 2; // "P" + null terminator
    
    if (year != 0) len += 2 + 1; // digits for year + "Y"
    if (month != 0) len += 2 + 1; // digits for month + "M"
    if (day != 0) len += 2 + 1; // digits for day + "D"
    
    bool has_time = (hour != 0 || minute != 0 || second != 0);
    if (has_time) len++; // "T"
    
    if (hour != 0) len += 2 + 1; // digits for hour + "H"
    if (minute != 0) len += 2 + 1; // digits for minute + "M"
    if (second != 0) len += 2 + 1; // digits for second + "S"
    
    char* result = new char[len];
    int idx = 0;
    
    result[idx++] = 'P';
    
    if (year != 0) {
        // Format year with appropriate digits
        if (year < 10) {
            result[idx++] = year + '0';
        } else if (year < 100) {
            result[idx++] = (year / 10) + '0';
            result[idx++] = (year % 10) + '0';
        } else if (year < 1000) {
            result[idx++] = (year / 100) + '0';
            result[idx++] = ((year / 10) % 10) + '0';
            result[idx++] = (year % 10) + '0';
        } else {
            result[idx++] = (year / 1000) + '0';
            result[idx++] = ((year / 100) % 10) + '0';
            result[idx++] = ((year / 10) % 10) + '0';
            result[idx++] = (year % 10) + '0';
        }
        result[idx++] = 'Y';
    }
    
    if (month != 0) {
        if (month < 10) {
            result[idx++] = month + '0';
        } else {
            result[idx++] = (month / 10) + '0';
            result[idx++] = (month % 10) + '0';
        }
        result[idx++] = 'M';
    }
    
    if (day != 0) {
        if (day < 10) {
            result[idx++] = day + '0';
        } else {
            result[idx++] = (day / 10) + '0';
            result[idx++] = (day % 10) + '0';
        }
        result[idx++] = 'D';
    }
    
    if (has_time) {
        result[idx++] = 'T';
    }
    
    if (hour != 0) {
        if (hour < 10) {
            result[idx++] = hour + '0';
        } else {
            result[idx++] = (hour / 10) + '0';
            result[idx++] = (hour % 10) + '0';
        }
        result[idx++] = 'H';
    }
    
    if (minute != 0) {
        if (minute < 10) {
            result[idx++] = minute + '0';
        } else {
            result[idx++] = (minute / 10) + '0';
            result[idx++] = (minute % 10) + '0';
        }
        result[idx++] = 'M';
    }
    
    if (second != 0) {
        if (second < 10) {
            result[idx++] = second + '0';
        } else {
            result[idx++] = (second / 10) + '0';
            result[idx++] = (second % 10) + '0';
        }
        result[idx++] = 'S';
    }
    
    result[idx] = '\0';
    return result;
}

bool is_zero(const char* duration) {
    // Check if duration is "P0Y" or any other zero representation
    return (extract_duration_value(duration, 'Y') == 0 &&
            extract_duration_value(duration, 'M') == 0 &&
            extract_duration_value(duration, 'D') == 0 &&
            extract_duration_value(duration, 'H') == 0 &&
            extract_duration_value(duration, 'M') == 0 && // Note: 'M' is used for both months and minutes
            extract_duration_value(duration, 'S') == 0);
}

// Helper function to get days in a month
int days_in_month(int year, int month) {
    int days[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && is_leap(year)) {
        return 29;
    }
    return days[month];
}

char* get_duration_between(const char* dt_one, const char* dt_two) {
    // Determine chronological order
    int cmp = compare_datetime(dt_one, dt_two);
    const char* earlier = (cmp <= 0) ? dt_one : dt_two;
    const char* later = (cmp <= 0) ? dt_two : dt_one;
    
    // Extract components from earlier datetime
    int e_year = extract_int(earlier, 0, 4);
    int e_month = extract_int(earlier, 5, 2);
    int e_day = extract_int(earlier, 8, 2);
    int e_hour = extract_int(earlier, 11, 2);
    int e_minute = extract_int(earlier, 14, 2);
    int e_second = extract_int(earlier, 17, 2);
    
    // Extract components from later datetime
    int l_year = extract_int(later, 0, 4);
    int l_month = extract_int(later, 5, 2);
    int l_day = extract_int(later, 8, 2);
    int l_hour = extract_int(later, 11, 2);
    int l_minute = extract_int(later, 14, 2);
    int l_second = extract_int(later, 17, 2);
    
    // Calculate differences
    int years = l_year - e_year;
    int months = l_month - e_month;
    int days = l_day - e_day;
    int hours = l_hour - e_hour;
    int minutes = l_minute - e_minute;
    int seconds = l_second - e_second;
    
    // Adjust for negative values
    if (seconds < 0) {
        seconds += 60;
        minutes--;
    }
    
    if (minutes < 0) {
        minutes += 60;
        hours--;
    }
    
    if (hours < 0) {
        hours += 24;
        // Handle days: use days in the earlier month
        days--;
        if (days < 0) {
            e_month--;
            if (e_month < 1) {
                e_month = 12;
                e_year--;
            }
            days += days_in_month(e_year, e_month);
        }
    }
    
    // Adjust months and years
    if (days < 0) {
        // Use days in the earlier month
        days += days_in_month(e_year, e_month);
        months--;
    }
    
    if (months < 0) {
        months += 12;
        years--;
    }
    
    return to_duration(years, months, days, hours, minutes, seconds);
}

char* simplify_duration(const char* duration) {
    // Extract all components
    int years = extract_duration_value(duration, 'Y');
    int months = extract_duration_value(duration, 'M'); // Months
    int days = extract_duration_value(duration, 'D');
    int hours = extract_duration_value(duration, 'H');
    int minutes = extract_duration_value(duration, 'M'); // Minutes (same letter as months)
    int seconds = extract_duration_value(duration, 'S');
    
    // Simplify months (12 months = 1 year)
    if (months >= 12) {
        years += months / 12;
        months = months % 12;
    }
    
    // Simplify hours (24 hours = 1 day)
    if (hours >= 24) {
        days += hours / 24;
        hours = hours % 24;
    }
    
    // Simplify minutes (60 minutes = 1 hour)
    if (minutes >= 60) {
        hours += minutes / 60;
        minutes = minutes % 60;
    }
    
    // Simplify seconds (60 seconds = 1 minute)
    if (seconds >= 60) {
        minutes += seconds / 60;
        seconds = seconds % 60;
    }
    
    // Handle potential cascading simplifications
    if (minutes >= 60) {
        hours += minutes / 60;
        minutes = minutes % 60;
    }
    
    if (hours >= 24) {
        days += hours / 24;
        hours = hours % 24;
    }
    
    return to_duration(years, months, days, hours, minutes, seconds);
}

// Helper function to parse datetime string into components
void parse_datetime(const char* datetime, int& year, int& month, int& day, 
                   int& hour, int& minute, int& second) {
    year = extract_int(datetime, 0, 4);
    month = extract_int(datetime, 5, 2);
    day = extract_int(datetime, 8, 2);
    hour = extract_int(datetime, 11, 2);
    minute = extract_int(datetime, 14, 2);
    second = extract_int(datetime, 17, 2);
}

// Helper function to create datetime string from components
char* create_datetime(int year, int month, int day, int hour, int minute, int second) {
    char* year_str = format_with_zeros(year, 4);
    char* month_str = format_with_zeros(month, 2);
    char* day_str = format_with_zeros(day, 2);
    char* hour_str = format_with_zeros(hour, 2);
    char* minute_str = format_with_zeros(minute, 2);
    char* second_str = format_with_zeros(second, 2);
    
    char* hyphen1 = new char[2];
    hyphen1[0] = '-';
    hyphen1[1] = '\0';
    
    char* hyphen2 = new char[2];
    hyphen2[0] = '-';
    hyphen2[1] = '\0';
    
    char* colon1 = new char[2];
    colon1[0] = ':';
    colon1[1] = '\0';
    
    char* colon2 = new char[2];
    colon2[0] = ':';
    colon2[1] = '\0';
    
    char* t_str = new char[2];
    t_str[0] = 'T';
    t_str[1] = '\0';
    
    char* date_part = concat(concat(concat(concat(year_str, hyphen1), month_str), hyphen2), day_str);
    char* time_part = concat(concat(concat(concat(t_str, hour_str), colon1), minute_str), colon2);
    time_part = concat(time_part, second_str);
    
    char* result = concat(date_part, time_part);
    
    // Clean up
    delete[] year_str;
    delete[] month_str;
    delete[] day_str;
    delete[] hour_str;
    delete[] minute_str;
    delete[] second_str;
    delete[] hyphen1;
    delete[] hyphen2;
    delete[] colon1;
    delete[] colon2;
    delete[] t_str;
    delete[] date_part;
    delete[] time_part;
    
    return result;
}

// Helper function to simplify day component of a datetime
void simplify_day(int& year, int& month, int& day) {
    while (day > days_in_month(year, month)) {
        day -= days_in_month(year, month);
        month++;
        if (month > 12) {
            month = 1;
            year++;
        }
    }
    
    while (day < 1) {
        month--;
        if (month < 1) {
            month = 12;
            year--;
        }
        day += days_in_month(year, month);
    }
}

char* add_duration_to(const char* datetime, const char* duration) {
    // Parse datetime
    int year, month, day, hour, minute, second;
    parse_datetime(datetime, year, month, day, hour, minute, second);
    
    // Parse duration
    int years = extract_duration_value(duration, 'Y');
    int months = extract_duration_value(duration, 'M'); // Months
    int days = extract_duration_value(duration, 'D');
    int hours = extract_duration_value(duration, 'H');
    int minutes = extract_duration_value(duration, 'M'); // Minutes
    int seconds = extract_duration_value(duration, 'S');
    
    // Add components
    year += years;
    month += months;
    day += days;
    hour += hours;
    minute += minutes;
    second += seconds;
    
    // Simplify time components first
    if (second >= 60) {
        minute += second / 60;
        second %= 60;
    }
    
    if (minute >= 60) {
        hour += minute / 60;
        minute %= 60;
    }
    
    if (hour >= 24) {
        day += hour / 24;
        hour %= 24;
    }
    
    // Simplify day component
    simplify_day(year, month, day);
    
    return create_datetime(year, month, day, hour, minute, second);
}

char* subtract_duration_from(const char* datetime, const char* duration) {
    // Parse datetime
    int year, month, day, hour, minute, second;
    parse_datetime(datetime, year, month, day, hour, minute, second);
    
    // Parse duration
    int years = extract_duration_value(duration, 'Y');
    int months = extract_duration_value(duration, 'M'); // Months
    int days = extract_duration_value(duration, 'D');
    int hours = extract_duration_value(duration, 'H');
    int minutes = extract_duration_value(duration, 'M'); // Minutes
    int seconds = extract_duration_value(duration, 'S');
    
    // Subtract components
    year -= years;
    month -= months;
    day -= days;
    hour -= hours;
    minute -= minutes;
    second -= seconds;
    
    // Handle negative values
    if (second < 0) {
        second += 60;
        minute--;
    }
    
    if (minute < 0) {
        minute += 60;
        hour--;
    }
    
    if (hour < 0) {
        hour += 24;
        day--;
    }
    
    // Simplify day component
    simplify_day(year, month, day);
    
    return create_datetime(year, month, day, hour, minute, second);
}

char* multiply_duration(const char* duration, int factor) {
    // Extract all components
    int years = extract_duration_value(duration, 'Y');
    int months = extract_duration_value(duration, 'M'); // Months
    int days = extract_duration_value(duration, 'D');
    int hours = extract_duration_value(duration, 'H');
    int minutes = extract_duration_value(duration, 'M'); // Minutes
    int seconds = extract_duration_value(duration, 'S');
    
    // Multiply each component
    years *= factor;
    months *= factor;
    days *= factor;
    hours *= factor;
    minutes *= factor;
    seconds *= factor;
    
    // Simplify the duration
    return simplify_duration(to_duration(years, months, days, hours, minutes, seconds));
}

char** generate_duration_seq(const char* beginning_dt, const char* duration, int n) {
    // Create array of n datetimes
    char** result = new char*[n];
    
    // First element is the beginning datetime
    int len = get_strlen(beginning_dt);
    result[0] = new char[len + 1];
    for (int i = 0; i < len; i++) {
        result[0][i] = beginning_dt[i];
    }
    result[0][len] = '\0';
    
    // Generate subsequent elements
    for (int i = 1; i < n; i++) {
        // Add duration to the previous datetime
        result[i] = add_duration_to(result[i-1], duration);
    }
    
    return result;
}