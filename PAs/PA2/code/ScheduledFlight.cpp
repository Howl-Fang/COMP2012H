#include "ScheduledFlight.h"
#include "Airline.h"
#include "Airport.h"
#include "Flight.h"
#include "ScheduledFlightSeq.h"

Flight*& ScheduledFlight::getFlight() { 
	return flight; 
}

DateTime ScheduledFlight::getETD() const { 
	return etd; 
}

DateTime ScheduledFlight::getETA() const { 
	return eta; 
}

double ScheduledFlight::getPrice() const { 
	return price; 
}

void ScheduledFlight::printScheduledFlight() {
    std::cout << flight->getAirline()->getPrefix() << flight->getCode() << '\t'
              << flight->getOrigin()->getCity() << '\t'
              << flight->getDestination()->getCity() << "\t" << etd.getDate() << "\t\t"
              << etd.getTime() << '\t' << eta.getTime() << "\tHKD $" << price
              << "\t" << flight->getAirline()->getName() << "\n";
}

// Write your code here!

ScheduledFlight::ScheduledFlight(Flight* flight, DateTime etd, double price){
    this->flight = flight;
    this->etd = etd;
    this->price = price;
    this->eta = etd.addTime(flight->getDestination()->getTimeZone() - flight->getOrigin()->getTimeZone(), flight->getDuration());
    // caution of local time of ETD & ETA
}