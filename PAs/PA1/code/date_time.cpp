#include <iostream>
#include "utils.h"
#include "date_time.h"


char* number2string(int num, int length){
     char *num_string = new char [length+1];
     // int* base = new int [length];
     // int i, j, base;
     // int i, j;
     int i, base;

     /* for(i=length-1; i>=0; i--){
          // if (i==0) base[length-1] = 1;
          j = 1;
          for (j=1; )
     } */

     for(i=length; i>0; i--){
          // base = 1;
          // for (j=1; j<=length-i; j++){
          //      base *= 10;
          // }
          base = power10(i-1);
          num_string[length-i] = num / base + 48; // ascii of 0 is 48, and so on
          num = num % base;
     }
     num_string[length] = '\0';
     return num_string;
}

char* to_date(int year, int month, int day){
     // format ISO8610: yyyy-mm-dd 

     if (month >= 13 || month <=0) return nullptr;
     // if (MONTH_DAYS[month - 1] < day || day <=0) return nullptr;
     if (day <=0) return nullptr;
     if (year < 0) return nullptr;
     // check if invalid

     // char *result = new char [10]; // create new string
     char *str_year = number2string(year, 4);
     char *str_month = number2string(month, 2);
     // char *str_day = number2string(day, 2);
     char *str_day = NULL;
     if(day < 0){
          char *str_day1 = number2string(-day, 2);
          str_day = concat("-", str_day1);
          delete[] str_day1;
     }else str_day = number2string(day, 2);


     char *result1 = concat(str_year, "-");
     char *result2 = concat(result1, str_month);
     char *result3 = concat(result2, "-");
     char *result = concat(result3, str_day);

     delete [] str_year;
     delete [] str_month;
     delete [] str_day;
     delete [] result1;
     delete [] result2;
     delete [] result3; // release

     return result;
}

char* to_time(int hour, int minute, int second){
     // format ISO8610: THH:MM:SS

     if (hour >= 25 || hour <0) return nullptr;
     if (minute >= 60 || minute <0) return nullptr;
     if (second >= 60 || second < 0) return nullptr;
     // check if invalid

     // char *result = new char [10]; // create new string
     char *str_hour = number2string(hour, 2);
     char *str_minute = number2string(minute, 2);
     char *str_second = number2string(second, 2);

     char *result0 = concat("T", str_hour);
     char *result1 = concat(result0, ":");
     char *result2 = concat(result1, str_minute);
     char *result3 = concat(result2, ":");
     char *result = concat(result3, str_second);

     delete [] str_hour;
     delete [] str_minute;
     delete [] str_second;
     delete [] result1;
     delete [] result2;
     delete [] result3;
     delete [] result0; // release

     return result;
}

char* to_datetime(const char* date, const char* time){
     return concat(date, time);
}

void split_date_time(const char* datetime, char*& date, char*& time){
     int len = get_strlen(datetime);
     int i, positionT=len;

     for(i=0; i<len; i++){
          if(datetime[i] == 'T'){
               positionT = i;
               break;
          }
     } // split for date, use 'T' as seperation.

     date = new char[positionT+1];
     // for(i=0; datetime[i]!='T'; i++){
     //      date[i] = datetime[i];
     // } 
     for(i=0; i<positionT; i++){
          date[i] = datetime[i];
     }
     date[i] = '\0';

     time = new char[len-positionT+1];
     // int j = i; // make sure fill in time from the beginning.
     // for(; i<len; i++){
     //      time[i-j] = datetime[i];
     // }
     if(len != positionT){ // in case only date exist
          for(i=positionT; i<len; i++){
               time[i-positionT] = datetime[i];
          }
          time[i-positionT] = '\0';
     }
}

int compare_date(const char* time_one, const char* time_two){
     if (time_one == time_two) return 0;
     int i, len = get_strlen(time_one);
     
     // compare every digit
     for(i=0;i<len;i++){
          if (time_one[i] > time_two[i]){
               return 1;
          }else if(time_one[i] < time_two[i]){
               return -1;
          }
     }

     return 0;
}

int compare_time(const char* time_one, const char* time_two){
     if (time_one == time_two) return 0;
     int i, len = get_strlen(time_one);
     
     // compare every digit
     for(i=0;i<len;i++){
          if (time_one[i] > time_two[i]){
               return 1;
          }else if(time_one[i] < time_two[i]){
               return -1;
          }
     }
     
     return 0;
}

int compare_datetime(const char* dt_one, const char* dt_two){

     // define seperated date & time
     // char *d1 = new char [10], *d2 = new char [10];
     // char *t1 = new char [9], *t2 = new char [9];
     char *d1, *d2;
     char *t1, *t2;

     split_date_time(dt_one, d1, t1);
     split_date_time(dt_two, d2, t2);

     int result;
     // if (compare_date(d1, d2) != 0) return compare_date(d1, d2); // First compare dates
     // return compare_time(t1, t2); // Compare times when dates are equal

     if (compare_date(d1, d2) != 0) result = compare_date(d1, d2); // First compare dates
     else result = compare_time(t1,t2); // Compare times when dates are equal

     delete[] d1;
     delete[] d2;
     delete[] t1;
     delete[] t2;
     return result;
}