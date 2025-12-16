#include "utils.h"

int power10(int ind){
     int j, r=1;
     for(j=1; j<=ind; j++){
          r*=10;
     }
     return r;
}

bool is_leap(int year){
     if (year % 400 == 0) return true;
     if (year % 100 == 0) return false;
     return year % 4 == 0;
}

int get_strlen(const char* ptr){
     if(ptr == nullptr) return 0;
     int len = 0;
     while (ptr[len] != '\0'){
          len++;
     }
     return len;
}

char* concat(const char* one, const char* two){
     int len1 = get_strlen(one);
     int len2 = get_strlen(two);
     char *result = new char[len1 + len2 + 1];
     
     for (int i = 0; i < len1; i++) {
          result[i] = one[i];
     }
     for (int i = 0; i < len2; i++) {
          result[len1 + i] = two[i];
     }
     result[len1 + len2] = '\0';
     
     return result;
}