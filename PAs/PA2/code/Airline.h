#ifndef AIRLINE_H
#define AIRLINE_H

#include "Flight.h"
#include "FlightSeq.h"
#include <iostream>
#include <string>

class FlightSeq;

class Airline {
    private:
        std::string name;
        std::string prefix;
        FlightSeq flightSeq;

    public:
        // Getters
        std::string getName() const;
        std::string getPrefix() const;
        FlightSeq& getFlightSeq();

        // Todo 1.1
        Airline(std::string name, std::string prefix);

        // Todo 2.2
        void addFlight(Flight* flight);
        // Todo 2.8
        void removeFlight(std::string fullcode);
};
#endif
