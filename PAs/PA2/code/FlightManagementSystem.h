#ifndef FLIGHT_MANAGEMENT_SYSTEM_H
#define FLIGHT_MANAGEMENT_SYSTEM_H

#include "Time.h"
#include <string>

class Airline;
class Airport;
class Flight;
class ScheduledFlightSeq;
class ScheduledFlight;

const int CURRENT_MONTH = 8;

class FlightManagementSystem {
    private:
        Airline** airlines;
        Airport** airports;
		ScheduledFlightSeq** purchaseList;

        int numAirlines = 0;
        int numAirports = 0;
        int numPurchase = 0;

    public:
		// Constructors
		FlightManagementSystem();
        // Getters
        int getNumPurchase() const;

        // Helper functions
        void printAirports();
        void printAirlines();
        void printPurchase();

        // Todo 1.6
        void addNewAirline(std::string name, std::string prefix);
        void addNewAirport(std::string name, std::string code, std::string city, int timeZone);
        // Todo 1.7
        Airline* getAirline(std::string prefix) const;
        Airline* getAirline(int index) const;
        // Todo 1.8
        Airport* getAirport(std::string code) const;
        Airport* getAirport(int index) const;

        // Todo 2.4
        Flight* searchFlight(std::string code) const;
        // Todo 2.6
        void addNewFlight(std::string code, std::string origin, std::string destination, std::string airline, int duration);
        // Todo 2.10
        void deleteFlight(std::string fullCode);

        // Todo 3.2
        void scheduleNewFlight(std::string fullCode, DateTime etd, double price);
        // Todo 3.4
        void deleteScheduledFlight(std::string fullCode, DateTime etd);

        // Todo 4.5
        ScheduledFlightSeq* searchFlights(ScheduledFlight* prevFlight, Airport* destination,
                             			  Airport* origin = nullptr); // Todo 4.2.3
        // Todo 4.8
        void purchase(ScheduledFlightSeq* sequence);
        // Todo 4.9
        ScheduledFlightSeq* getPurchaseAt(int index);

        // Todo 5.6
        ~FlightManagementSystem();
};
#endif
