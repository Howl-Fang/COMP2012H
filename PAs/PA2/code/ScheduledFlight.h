#ifndef SCHEDULEDFLIGHT_H
#define SCHEDULEDFLIGHT_H

#include "Time.h"
class Flight;
class ScheduledFlight {
    private:
        Flight* flight;
        DateTime etd;
        DateTime eta;
        double price;

    public:
        // Getters
        Flight*& getFlight();
        DateTime getETD() const;
        DateTime getETA() const;
        double getPrice() const;

        // Helper function
        void printScheduledFlight();

        // Todo 1.4
        ScheduledFlight(Flight* flight, DateTime etd, double price);
};
#endif