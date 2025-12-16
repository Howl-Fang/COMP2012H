#include "Flight.h"
#include "Airline.h"
#include "Airport.h"
#include "ScheduledFlight.h"
#include <iomanip>

std::string Flight::getCode() const { 
	return code; 
}

Airport* Flight::getOrigin() const { 
	return origin; 
}

Airport* Flight::getDestination() const { 
	return destination; 
}

Airline* Flight::getAirline() const { 
	return airline; 
}

int Flight::getDuration() const { 
	return duration; 
}

ScheduledFlightSeq& Flight::getScheduledFlightSeq() {
    return scheduledFlightSeq;
}

void Flight::printFlight() {
	std::cout << airline->getPrefix() << code << '\t' << origin->getCity()
         << '\t' << destination->getCity() << "\t\t" << std::setw(2)
         << std::setfill('0') << duration / 60 << ':' << std::setw(2) << std::setfill('0')
         << duration % 60 << "\t\t" << airline->getName() << std::endl;
}

// Start your code here!

Flight::Flight(std::string code, Airport* origin, Airport* destination,
               Airline* airline, int duration){
	this->code = code;
	this->origin = origin;
	this->destination = destination;
	this->airline = airline;
	this->duration = duration;
	// this->code
}

Flight::~Flight(){
	scheduledFlightSeq.deleteScheduledFlights();
	scheduledFlightSeq.~ScheduledFlightSeq();
}