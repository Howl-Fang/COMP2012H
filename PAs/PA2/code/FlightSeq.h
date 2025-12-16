#ifndef FLIGHT_SEQ_H
#define FLIGHT_SEQ_H

#include "Time.h"
#include <iostream>
#include <string>

class Flight;
class Airport;
class ScheduledFlightSeq;

class FlightSeq {
    private:
        struct Node {
            Flight* flight;
            Node* next;
            Node(Flight* flight) : flight(flight), next(nullptr) {}
        };
    	Node* head = nullptr;

    public:
    	// Helper function
        void printFlights();
        // Default constructor
        FlightSeq() = default;

        // Todo 1.5
        bool isEmpty() const;

        // Todo 2.1
        void addFlight(Flight* flight);
        // Todo 2.4
        Flight* searchFlightFromAirline(std::string code) const;
        // Todo 2.7
        void removeFlight(std::string fullCode);
        // Todo 2.11
        FlightSeq(const FlightSeq& other);

        // Todo 4.1
        FlightSeq* filterByDestination(Airport* airport) const;
        // Todo 4.4
        ScheduledFlightSeq* getScheduledFlightsBetween(DateTime start, DateTime end) const;

        // Todo 5.1
        void deleteFlights();
        // Todo 5.2
        ~FlightSeq();
};
#endif
