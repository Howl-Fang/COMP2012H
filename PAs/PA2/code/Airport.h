#ifndef AIRPORT_H
#define AIRPORT_H

#include "Flight.h"
#include "FlightSeq.h"
#include <iostream>
#include <string>

class Airport {
    private:
        std::string city;
        std::string code;
        std::string name;
        int timeZone;
        FlightSeq arrivals;
        FlightSeq departures;

    public:
        // Getters
        std::string getCity() const;
        std::string getCode() const;
        std::string getName() const;
        int getTimeZone() const;
        FlightSeq& getArrivals();
        FlightSeq& getDepartures();

        // Todo 1.2
        Airport(std::string name, std::string code, std::string city, int timeZone);

        // Todo 2.3
        void addArrivingFlight(Flight* flight);
        void addDepartingFlight(Flight* flight);

        // Todo 2.9
        void removeArrivingFlight(std::string fullCode);
        void removeDepartingFlight(std::string fullCode);
};
#endif
