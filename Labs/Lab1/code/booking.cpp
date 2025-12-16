#include <cstring>
#include "booking.h"

void init_schedule(){
     for(int i=0;i<NUM_TIMESLOTS;i++){
          room_schedule[i] = nullptr;
     }
}

void delete_schedule(){
     // delete[] room_schedule;
     for(int i=0; i<NUM_TIMESLOTS; i++){
          delete[] room_schedule[i];
     }
}

bool can_book(int index){
     if(room_schedule[index] == nullptr){
          return 1;
     }else{
          return 0;
     }
}

int get_strlen(const char* ptr){
     // return strlen(ptr);
     int len = 0;
     while (ptr[len] != '\0'){
          len++;
     }
     return len;
}

bool add_booking(int index, const char* name){
     if (index >= NUM_TIMESLOTS || index < 0) return 0;

     if (!can_book(index)){
          return 0;
     }else{
          // char* name_dy = *name;
          // room_schedule[index] = *name;

          int len = get_strlen(name);
          char* name_dy = new char[len+1];
          for(int i=0;i<=len;i++){
               name_dy[i] = name[i];
          }
          room_schedule[index] = name_dy;
          return 1;
     }
}

void delete_booking(int index){
     if(room_schedule[index] != nullptr){
          delete[] room_schedule[index];
     }
     room_schedule[index] = nullptr;
}

int suggest_timeslot(int* exclusions, int num_exclusions){
     int i, j;
     for(i=0;i<NUM_TIMESLOTS;i++){
          if(room_schedule[i] == nullptr){
               for(j=0;j<num_exclusions;j++){
                    if(i == exclusions[j]){
                         break;
                    }
                    if(j == num_exclusions-1){
                         // delete[] exclusions;
                         return i;
                    }
               }
          }
     }
     // delete[] exclusions;
     return -1;
}

#define suggest_booking suggest_timeslot