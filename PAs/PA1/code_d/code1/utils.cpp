#include "utils.h"

int power10(int ind){
     int j, r=1;
     for(j=1; j<=ind; j++){
          r*=10;
     }
     return r;
}

bool is_leap(int year){
     bool result = 0;
     if (year % 4 == 0){
          result = 1;
          if (year % 100 == 1){
               result = 0;
               if (year % 400 == 0){
                    result = 1;
               }
          }
     }
     return result;
}

int get_strlen(const char* ptr){
     // return strlen(ptr);
     int len = 0;
     while (ptr[len] != '\0'){
          len++;
     }
     return len;
}

char* concat(const char* one, const char* two){
     int length[3] = {0, get_strlen(one), get_strlen(two)}, i;
     length[0] = length[1] + length[2] + 1; // length[0] is the length of the new string

     // char result[1000] = {'\0'}; 

     char *result = new char[length[0]]; // new dynamic array
     for(i=0; i<length[0]; i++){
          result[i] = 0;
     } // initialize

     for(i=0; i<length[1]; i++){
          result[i] = one[i];
     }
     for(i=0; i<length[2]; i++){
          result[i+length[1]] = two[i];
     }

     return result;
}