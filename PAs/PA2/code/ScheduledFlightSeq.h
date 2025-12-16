#ifndef SCHEDULEDFLIGHT_SEQ_H
#define SCHEDULEDFLIGHT_SEQ_H

#include "Time.h"

class ScheduledFlight;

class ScheduledFlightSeq {
     private:
          struct Node {
               ScheduledFlight* scheduled;
               Node* next;
               Node* prev;
               Node(ScheduledFlight* scheduled) : scheduled(scheduled), next(nullptr), prev(nullptr) {}
          };
          Node* head = nullptr;

     public:
          // Helper function
          void printScheduledFlights();
          // Default Constructor
          ScheduledFlightSeq() = default;

          // Todo 1.5
          bool isEmpty() const;

          // Todo 3.1
          void addScheduledFlight(ScheduledFlight* scheduled);
          // Todo 3.3
          void deleteScheduledFlight(DateTime etd);
          // Todo 3.5
          ScheduledFlight* getAtIndex(int index) const;
          // Todo 3.6
          ScheduledFlightSeq(const ScheduledFlightSeq& other);

          // Todo 4.2
          void mergeSeq(ScheduledFlightSeq* seq);
          // Todo 4.3
          ScheduledFlightSeq* getScheduledFlightsBetween(DateTime start, DateTime end) const;
          // Todo 4.6
          void sortByEtd();
          void sortByPrice();
          // Todo 4.7
          void reverse();

          // Todo 5.3
          void deleteScheduledFlights();
          // Todo 5.4
          ~ScheduledFlightSeq();
};
#endif