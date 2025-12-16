#include "Airport.h"
#include "Flight.h"
#include "FlightSeq.h"

std::string Airport::getCity() const { 
	return city; 
}

std::string Airport::getCode() const { 
	return code; 
}

std::string Airport::getName() const { 
	return name; 
}

int Airport::getTimeZone() const { 
	return timeZone; 
}

FlightSeq& Airport::getArrivals() { 
	return arrivals; 
}

FlightSeq& Airport::getDepartures() { 
	return departures; 
}

// Start your code here!

Airport::Airport(std::string name, std::string code, std::string city, int timeZone){
	this->name = name;
	this->code = code;
	this->city = city;
	this->timeZone = timeZone;
}

void Airport::addArrivingFlight(Flight* flight){
	arrivals.addFlight(flight);
}

void Airport::addDepartingFlight(Flight* flight){
	departures.addFlight(flight);
}

void Airport::removeArrivingFlight(std::string fullCode){
	arrivals.removeFlight(fullCode);
}

void Airport::removeDepartingFlight(std::string fullCode){
	departures.removeFlight(fullCode);
}