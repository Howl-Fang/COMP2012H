#ifndef FLIGHT_H
#define FLIGHT_H

#include "ScheduledFlightSeq.h"
#include "Time.h"
#include <iostream>
#include <string>

class Airline;
class Airport;

class Flight {
    private:
        std::string code;
        Airport* origin;
        Airport* destination;
        Airline* airline;
        int duration;
        ScheduledFlightSeq scheduledFlightSeq;

    public:
        // Getters
        std::string getCode() const;
        Airport* getOrigin() const;
        Airport* getDestination() const;
        Airline* getAirline() const;
        int getDuration() const;
        ScheduledFlightSeq& getScheduledFlightSeq();

        // Helper function
        void printFlight();

        // Todo 1.3
        Flight(std::string code, Airport* origin, Airport* destination, Airline* airline, int duration);

        // Todo 5.5
        ~Flight();
};
#endif
