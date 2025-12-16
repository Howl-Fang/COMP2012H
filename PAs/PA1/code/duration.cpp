#include "utils.h"
#include "date_time.h"
#include "duration.h"

#include <iostream>

const int datetime_base[6] = {0, 12, 30, 24, 60, 60};

int numDigits(int n){
     int digits = 0;
     int temp = n;
     while (temp > 0) {
          digits++;
          temp /= 10;
     }
     return digits;
}

void appendInt(char* str, int& index, int n){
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


char* to_duration(int year, int month, int day, int hour, int minute, int second){
     // check if zero
     // if (year == 0 && month == 0 && day == 0 && hour == 0 && minute == 0 && second == 0) {
     //      char* zeroduration = new char[get_strlen(ZERO_DURATION)];
     //      zeroduration = ZERO_DURATION;
     //      return zeroduration;
     // }
     if (year <= 0 && month <= 0 && day <= 0 && hour <= 0 && minute <= 0 && second <= 0) {
          char* zero_str = new char[get_strlen(ZERO_DURATION)+1];
          int i;
          for(i=0; i<=get_strlen(ZERO_DURATION); i++){
               zero_str[i] = ZERO_DURATION[i];
          }
          return zero_str;
     }

     // calculate the length for new string
     int len = 1;

     if (year > 0) len += numDigits(year) +1;
     if (month > 0) len += numDigits(month) +1;
     if (day > 0) len += numDigits(day) +1;

     if ((hour > 0) || (minute > 0) || (second > 0)){
          len++; // for 'T'
          if (hour > 0) len += numDigits(hour) +1;
          if (minute > 0) len += numDigits(minute) +1;
          if (second > 0) len += numDigits(second) +1;
     }

     len++; // for '\0'

     char* result_str = new char[len];
     int i = 0;

     result_str[i++] = 'P';

     // Append date parts
     if (year > 0) {
          appendInt(result_str, i, year);
          result_str[i++] = 'Y';
     }
     if (month > 0) {
          appendInt(result_str, i, month);
          result_str[i++] = 'M';
     }
     if (day > 0) {
          appendInt(result_str, i, day);
          result_str[i++] = 'D';
     }

     // Append time parts if any
     if ((hour > 0) || (minute > 0) || (second > 0)) {
          result_str[i++] = 'T';
          if (hour > 0) {
               appendInt(result_str, i, hour);
               result_str[i++] = 'H';
          }
          if (minute > 0) {
               appendInt(result_str, i, minute);
               result_str[i++] = 'M';
          }
          if (second > 0) {
               appendInt(result_str, i, second);
               result_str[i++] = 'S';
          }
     }

     // Null terminate the string
     result_str[i] = '\0';

     // char* duration = new char[];

     return result_str;
}

bool is_zero(const char* duration){
     // if (duration == ZERO_DURATION) return 1;
     // else return 0;
     for(int i=0; i<5; i++){
          if(duration[i] != ZERO_DURATION[i]) return 0;
     }
     return 1;
}

// int ReadDigit(int position, const char* dt){
//      return dt[position] - 48;
// }

int ReadDigitDifference(const char* dt_one, const char* dt_two, int position){
     return dt_one[position] - dt_two[position];
}

char* get_duration_between(const char* dt_one, const char* dt_two){

     // compare and makesure dt_one >= dt_two
     if (compare_datetime(dt_one, dt_two) < 0){
          const char* temp = dt_one;
          dt_one = dt_two;
          dt_two = temp;
     }

     // lambda func
     // auto ReadDigitOne = [&dt_one] (int position) -> int {return dt_one[position] - 48;};
     // auto ReadDigitTwo = [&dt_two] (int position) -> int {return dt_two[position] - 48;};
     // auto ReadDigitDifference = [&dt_two, &dt_one] (int position) -> 
     //      int {return dt_one[position] - dt_two[position];};

     int datetime[6] = {0};

     datetime[0] = 1000 * ReadDigitDifference(dt_one,dt_two,0) + 100 * ReadDigitDifference(dt_one,dt_two,1) + 
          10 * ReadDigitDifference(dt_one,dt_two,2) + ReadDigitDifference(dt_one,dt_two,3);

     int i;
     
     // datetime[1] = 10 * ReadDigitDifference(5) + ReadDigitDifference(6);

     // datetime[2] = 10 * ReadDigitDifference(8) + ReadDigitDifference(9);

     // datetime[3] = 10 * ReadDigitDifference(11) + ReadDigitDifference(12);

     for(i=1; i<6; i++){
          datetime[i] = 10 * ReadDigitDifference(dt_one,dt_two,3*i+2) + ReadDigitDifference(dt_one,dt_two,3*i+3);
     } // saves time

     // in case item < 0
     // int datetime_base[6] = {0, 12, 30, 24, 60, 60};
     for(i=5; i>0; i--){
          // special for day
          if(i == 2 && datetime[2] < 0){
               datetime[2] += MONTH_DAYS[-1 + 10*(dt_two[5]-48) + (dt_two[6]-48)] - 30;
          }

          while(datetime[i] < 0){
               datetime[i-1]--;
               datetime[i] += datetime_base[i];
          }
     }

     return to_duration(datetime[0], datetime[1], datetime[2], datetime[3], datetime[4], datetime[5]);
}

// int power10(int ind){
//      int j, r=1;
//      for(j=1; j<=ind; j++){
//           r*=10;
//      }
//      return r;
// }

int string2number(const char* string, int len = -1){
     int i, num=0;
     if(len == -1) len = get_strlen(string); // find the length if not given

     // auto power10 = [] (int ind) -> int {int j, r=1; for(j=1;j<=ind;j++){r*=10;} return r;};
     for(i=0; i<len; i++){
          num += power10(len-i-1) * (string[i] - 48);
     }
     return num;
}

int PositionOfCertainLetter(const char* string, char letter, int start=0, int end=0){
     //start should be positive, end should be negative
     int i;
     int len = get_strlen(string);
     if(start <= len + end) return -1;

     for(i=start; i<len+end; i++){
          if(string[i] == letter){
               return i;
          }
     }
     return -1;
}

// void duration2datetimenum(const char* duration, int* datetime){
//      int i;
//      for(i=0; i<6; i++) datetime[i] = 0; // initialize datetime, 0 represents missing
//      int positionT = PositionOfCertainLetter(duration, 'T'), temp_position;

//      if(positionT > 1 || (positionT == -1 && get_strlen(duration) > 1)){
//           temp_position = PositionOfCertainLetter(duration, 'Y');
//           if(temp_position != -1){
//                datetime[0] = string2number(&duration[temp_position-4], 4);
//           } // year

//           temp_position = PositionOfCertainLetter(duration, 'M');
//           if(temp_position != -1 && temp_position < positionT){
//                datetime[1] = string2number(&duration[temp_position-2], 2);
//           } // month

//           temp_position = PositionOfCertainLetter(duration, 'D');
//           if(temp_position != -1){
//                datetime[2] = string2number(&duration[temp_position-2], 2);
//           } // day
//      } // date

//      if(positionT != -1){
//           temp_position = PositionOfCertainLetter(duration, 'H');
//           if(temp_position != -1){
//                datetime[3] = string2number(&duration[temp_position-2], 2);
//           } // hour

//           temp_position = PositionOfCertainLetter(duration, 'M', positionT);
//           if(temp_position != -1){
//                datetime[4] = string2number(&duration[temp_position-2], 2);
//           } // minute

//           temp_position = PositionOfCertainLetter(duration, 'S');
//           if(temp_position != -1){
//                datetime[5] = string2number(&duration[temp_position-2], 2);
//           } // second
//      } // time
// }

void duration2datetimenum(const char* duration, int* datetime) {
     // for(int i = 0; i < 6; i++) datetime[i] = 0; // initialize datetime, 0 represents missing
     
     int len = get_strlen(duration);
     if(len == 0 || duration[0] != 'P') return;
     
     int current_value = 0;
     bool in_time = 0;
     
     // from P
     for(int i = 1; i < len; i++){
          char c = duration[i];
          
          if(c >= '0' && c <= '9'){
               // accumulate
               current_value = current_value * 10 + (c - '0');
          }else{
               switch(c){
                    case 'Y':
                         if(!in_time) datetime[0] = current_value;
                         break;
                    case 'M':
                         if(!in_time) datetime[1] = current_value;
                         else datetime[4] = current_value;
                         break;
                    case 'D':
                         if(!in_time) datetime[2] = current_value;
                         break;
                    case 'T':
                         in_time = 1; // to time part
                         break;
                    case 'H':
                         if(in_time) datetime[3] = current_value;
                         break;
                    case 'S':
                         if(in_time) datetime[5] = current_value;
                         break;
               }
               current_value = 0; // reset
          }
     }
}

void datetime2datetimenum(const char* datetime, int* datetimenum){
     datetimenum[0] = string2number(&datetime[0], 4);

     for(int i=1; i<6; i++){
          datetimenum[i] = string2number(&datetime[3*i+2], 2);
     } // saves time
}

char* simplify_duration(const char* duration){
     int i;
     int datetime[6] = {0};

     // for(i=0; i<6; i++) datetime[i] = 0; // initialize datetime, 0 represents missing
     // int positionT = PositionOfCertainLetter(duration, 'T'), temp_position;

     // if(positionT > 1 || (positionT == -1 && get_strlen(duration) > 1)){
     //      temp_position = PositionOfCertainLetter(duration, 'Y');
     //      if(temp_position != -1){
     //           datetime[0] = string2number(&duration[temp_position-4], 4);
     //      } // year

     //      temp_position = PositionOfCertainLetter(duration, 'M');
     //      if(temp_position != -1 && temp_position < positionT){
     //           datetime[1] = string2number(&duration[temp_position-2], 2);
     //      } // month

     //      temp_position = PositionOfCertainLetter(duration, 'D');
     //      if(temp_position != -1){
     //           datetime[2] = string2number(&duration[temp_position-2], 2);
     //      } // day
     // } // date

     // if(positionT != -1){
     //      temp_position = PositionOfCertainLetter(duration, 'H');
     //      if(temp_position != -1){
     //           datetime[3] = string2number(&duration[temp_position-2], 2);
     //      } // hour

     //      temp_position = PositionOfCertainLetter(duration, 'M', positionT);
     //      if(temp_position != -1){
     //           datetime[4] = string2number(&duration[temp_position-2], 2);
     //      } // minute

     //      temp_position = PositionOfCertainLetter(duration, 'S');
     //      if(temp_position != -1){
     //           datetime[5] = string2number(&duration[temp_position-2], 2);
     //      } // second
     // } // time
     duration2datetimenum(duration, datetime);
     
     // for(i=5; i>=0; i--){ // to ensure well carry
     //      if(i == 2 || i == 0) continue;
     //      while(datetime[i] >= datetime_base[i]){
     //           datetime[i] -= datetime_base[i];
     //           datetime[i-1]++;
     //      }
     // }

     for(i=5; i>=0; i--){ // to ensure well carry
          if(i >=3 && i <= 5){
               while(datetime[i] >= datetime_base[i]){
                    datetime[i] -= datetime_base[i];
                    datetime[i-1]++;
               }
          }else if(i == 1){
               while(datetime[i] > datetime_base[i]){
                    datetime[i] -= datetime_base[i];
                    datetime[i-1]++;
               }
          }
     }

     return to_duration(datetime[0], datetime[1], datetime[2], datetime[3], datetime[4], datetime[5]);
}

char* add_duration_to(const char* datetime, const char* duration){
     // read
     int DurationNum[6] = {0};
     duration2datetimenum(duration, DurationNum);

     // for(int i=0; i<6; i++){
     //      printf("%d\n", DurationNum[i]);
     // }
     
     int dt[6] = {0};
     datetime2datetimenum(datetime, dt);

     // for(int i=0; i<6; i++){
     //      printf("%d\n", dt[i]);
     // }

     int i;
     for(i=5; i>=0; i--){ // to ensure well carry
          dt[i] += DurationNum[i];
          if(i >=3 && i <= 5){
               while(dt[i] >= datetime_base[i]){
                    dt[i] -= datetime_base[i];
                    dt[i-1]++;
               }
          }else if(i == 1){
               while(dt[i] > datetime_base[i]){
                    dt[i] -= datetime_base[i];
                    dt[i-1]++;
               }
          }
     }

     // for(i=0; i<6; i++){
     //      if(i != 0 && i != 2){
     //           while(dt[i] >= datetime_base[i]){
     //                dt[i] -= datetime_base[i];
     //                dt[i-1]++;
     //           }
     //      }
     // }

     char* result_date = to_date(dt[0], dt[1], dt[2]);
     char* result_time = to_time(dt[3], dt[4], dt[5]);
     char* result = to_datetime(result_date, result_time);
     delete[] result_date;
     delete[] result_time;

     // char* result = new char[MAX_INPUT];
     // result = new char[MAX_INPUT];
     return result;
}

char* subtract_duration_from(const char* datetime, const char* duration){
     // modified from char* add_duration_to(const char* datetime, const char* duration)

     // read
     int DurationNum[6] = {0};
     duration2datetimenum(duration, DurationNum);
     
     int dt[6] = {0};
     datetime2datetimenum(datetime, dt);

     int i;
     for(i=5; i>=0; i--){ // to ensure well carry
          dt[i] -= DurationNum[i];
          if(i != 0 && i != 2){
               while(dt[i] >= datetime_base[i]){
                    dt[i] -= datetime_base[i];
                    dt[i-1]++;
               }
          }

          // in case of negative numbers
          if(i != 0 && i != 2){
               while(dt[i] < 0){
                    dt[i] += datetime_base[i];
                    dt[i-1]--;
               }
          }
     }

     char* result_date = to_date(dt[0], dt[1], dt[2]);
     char* result_time = to_time(dt[3], dt[4], dt[5]);
     char* result = to_datetime(result_date, result_time);
     delete[] result_date;
     delete[] result_time;

     return result;
}

char* multiply_duration(const char* duration, int factor){
     int DurationNum[6] = {0};
     duration2datetimenum(duration, DurationNum);

     int i;

     // int (*dt)[6] = &DurationNum;
     for(i=0; i<6; i++) DurationNum[i] *= factor;

     for(i=5; i>=0; i--){ // to ensure well carry
          // if(i != 0 && i != 2){
          //      while(DurationNum[i] >= datetime_base[i]){
          //           DurationNum[i] -= datetime_base[i];
          //           DurationNum[i-1]++;
          //      }
          // }
          if(i >=3 && i <= 5){
               while(DurationNum[i] >= datetime_base[i]){
                    DurationNum[i] -= datetime_base[i];
                    DurationNum[i-1]++;
               }
          }else if(i == 1){
               while(DurationNum[i] > datetime_base[i]){
                    DurationNum[i] -= datetime_base[i];
                    DurationNum[i-1]++;
               }
          }

          // in case of negative numbers
          if(i != 0 && i != 2){
               while(DurationNum[i] < 0){
                    DurationNum[i] += datetime_base[i];
                    DurationNum[i-1]--;
               }
          }
     }

     // for(i=0;i<6;i++) printf("%d\n", DurationNum[i]);

     return to_duration(DurationNum[0], DurationNum[1], DurationNum[2], DurationNum[3], DurationNum[4], DurationNum[5]);
}

char* generate_duration_seq_single_step(const char* beginning_dt, const char* duration, int index){
     int DurationNum[6] = {0};
     duration2datetimenum(duration, DurationNum);

     if(index == 0){
          int len = get_strlen(beginning_dt);
          char* result = new char[len+1];
          for (int i=0; i<len; i++){
               result[i] = beginning_dt[i];
          }
          result[len] = '\0';
          return result;
     }

     char* new_duration = multiply_duration(duration, index);
     char* new_datetime = add_duration_to(beginning_dt, new_duration);
     delete[] new_duration;
     return new_datetime;
}

char** generate_duration_seq(const char* beginning_dt, const char* duration, int n){
     if(n <= 0) return nullptr;

     char** sequence = new char*[n];

     int i;
     for(i=0; i<n; i++){
          sequence[i] = generate_duration_seq_single_step(beginning_dt, duration, i);
     }

     return sequence;
}