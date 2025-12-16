#include "Airline.h"
std::string Airline::getName() const { 
	return name; 
}

std::string Airline::getPrefix() const { 
	return prefix; 
}

FlightSeq& Airline::getFlightSeq() { 
	return flightSeq; 
}

// Start your code here!

Airline::Airline(std::string name, std::string prefix){
	this->name = name;
	this->prefix = prefix;
}

void Airline::addFlight(Flight* flight){
	flightSeq.addFlight(flight);
}

void Airline::removeFlight(std::string fullCode){
	std::string thePrefix = fullCode.substr(0,2);
	if(prefix != thePrefix) return;
	flightSeq.removeFlight(fullCode);
}