#include "utils.h"

bool is_leap(int year) {
    // Leap year is divisible by 4
    // If divisible by 100, must also be divisible by 400
    if (year % 4 == 0) {
        if (year % 100 == 0) {
            return (year % 400 == 0);
        }
        return true;
    }
    return false;
}

int get_strlen(const char* ptr) {
    int length = 0;
    while (ptr[length] != '\0') {
        length++;
    }
    return length;
}

char* concat(const char* one, const char* two) {
    int len1 = get_strlen(one);
    int len2 = get_strlen(two);
    int total_len = len1 + len2 + 1; // +1 for null terminator
    
    char* result = new char[total_len];
    
    // Copy first string
    for (int i = 0; i < len1; i++) {
        result[i] = one[i];
    }
    
    // Copy second string
    for (int i = 0; i < len2; i++) {
        result[len1 + i] = two[i];
    }
    
    // Add null terminator
    result[total_len - 1] = '\0';
    
    return result;
}