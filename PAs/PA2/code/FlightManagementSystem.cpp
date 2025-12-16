#include "FlightManagementSystem.h"
#include "Airline.h"
#include "Airport.h"
#include "ScheduledFlight.h"
#include "ScheduledFlightSeq.h"

FlightManagementSystem::FlightManagementSystem() : airlines(nullptr), airports(nullptr), purchaseList(nullptr) {}

int FlightManagementSystem::getNumPurchase() const { return numPurchase; }

void FlightManagementSystem::printAirports() {
	std::cout << "List of Airports:\n";

    std::cout << "\tAirport Code" << '\t' << "City" << '\t' << "Airport Name\n";
    for (int i = 0; i < numAirports; i++) {
        std::cout << '[' << i + 1 << "]\t" << airports[i]->getCode() << "\t\t"
                  << airports[i]->getCity() << '\t' << airports[i]->getName() << "\n";
    }
	std::cout << "--------------------------------------------------------------"
                 "--------\n";
}

void FlightManagementSystem::printAirlines() {
    std::cout << "List of Airlines:\n";
    std::cout << "\tAirline Code" << '\t' << "Airline Name\n";
    for (int i = 0; i < numAirlines; i++) {
    	std::cout << '[' << i + 1 << "]\t" << airlines[i]->getPrefix()
                  << "\t\t" << airlines[i]->getName() << "\n";
    }
    std::cout << "-------------------------------------------\n\n";
}

void FlightManagementSystem::printPurchase() {
    std::cout << "List of Purchases:\n";
    std::cout << "\tOrigin\tLast Stop\tDept. Date\tArri. Date\t#Flights\tTotal Price\n";
    for (int i = 0; i < numPurchase; i++) {
        int itemCount = 0;
        while (purchaseList[i]->getAtIndex(itemCount) != nullptr) {
        	itemCount++;
		}
        std::cout << '[' << i + 1 << "]\t" 
				  << purchaseList[i]->getAtIndex(0)->getFlight()->getOrigin()->getCity()
                  << '\t'
                  << purchaseList[i]->getAtIndex(itemCount - 1)->getFlight()->getDestination()->getCity()
                  << "\t\t"
                  << purchaseList[i]->getAtIndex(0)->getETD().getDate()
                  << "\t\t"
                  << purchaseList[i]->getAtIndex(itemCount - 1)->getETA().getDate()
                  << "\t\t" << itemCount << "\t\t";
        int price = 0;
        for (int j = 0; j < itemCount; j++) {
            price += purchaseList[i]->getAtIndex(j)->getPrice();
        }
        std::cout << "HKD $" << price << "\n";
    }
    std::cout << "--------------------------------------------------------------"
                "----------------------------------\n\n";
}

// Start your code here!

void FlightManagementSystem::addNewAirline(std::string name, std::string prefix){
    Airline** newAirlines = new Airline*[numAirlines+1];
    // Airline tmpAirline(name, prefix);
    Airline* tmpAirline = new Airline(name, prefix);

    for(int i=0; i<numAirlines; i++){
        newAirlines[i] = airlines[i];
    }
    newAirlines[numAirlines] = tmpAirline;

    if(airlines != nullptr) delete[] airlines;
    airlines = newAirlines;
    numAirlines++;
}

void FlightManagementSystem::addNewAirport(std::string name, std::string code,
                                           std::string city, int timeZone){
    Airport** newAirports = new Airport*[numAirports+1];
    // Airport tmpAirport(name, code, city, timezone);
    Airport* tmpAirport = new Airport(name, code, city, timeZone);

    for(int i=0; i<numAirports; i++){
        newAirports[i] = airports[i];
    }
    newAirports[numAirports] = tmpAirport;

    if(airports != nullptr) delete[] airports;
    airports = newAirports;
    numAirports++;
}

Airline* FlightManagementSystem::getAirline(std::string prefix) const{
    // Airline* theAirline = nullptr;
    for(int i=0; i<numAirlines; i++){
        if(airlines[i]->getPrefix() == prefix){
            return airlines[i];
        }
    }
    return nullptr;
}

Airline* FlightManagementSystem::getAirline(int index) const{
    // for(int i=0; i<numAirlines; i++){
    //     if(index == i){
    //         return airlines[i];
    //     }
    // }
    if(index<numAirlines) return airlines[index];
    return nullptr;
    // here should consider <=0
}

Airport* FlightManagementSystem::getAirport(std::string code) const{
    for(int i=0; i<numAirports; i++){
        if(airports[i]->getCode() == code){
            return airports[i];
        }
    }
    return nullptr;
}

Airport* FlightManagementSystem::getAirport(int index) const{
    if(index<numAirports) return airports[index];
    return nullptr;
}

Flight* FlightManagementSystem::searchFlight(std::string fullCode) const{
    Flight* theFlight = nullptr;

    if(fullCode[0]<=39){ // just in case, when param is not fullcode
        for(int i=0; i<numAirlines; i++){
            theFlight = airlines[i]->getFlightSeq().searchFlightFromAirline(fullCode);
            if(theFlight != nullptr) return theFlight;
        }
    }else{ // normal case
        std::string prefix = fullCode.substr(0,2);
        std::string code = fullCode.substr(2); // from index 2 to the end
        for(int i=0; i<numAirlines; i++){
            if(airlines[i]->getPrefix() == prefix){
                theFlight = airlines[i]->getFlightSeq().searchFlightFromAirline(code);
                if(theFlight != nullptr) return theFlight;
            }
        }
    }

    return theFlight;
}

void FlightManagementSystem::addNewFlight(std::string code, std::string origin,
                                          std::string destination, std::string airline,
                                          int duration){
    // purchaseList
    int i;

    Airline* theAirline = nullptr;
    for(i=0; i<numAirlines; i++){
        if(airlines[i]->getPrefix() == airline) theAirline = airlines[i];
    }
    if(theAirline == nullptr) return; // in case airline not found
    if(theAirline->getFlightSeq().searchFlightFromAirline(code) != nullptr) return; // in case the same flight code already exists.

    Airport *theOri = nullptr, *theDes = nullptr;
    for(i=0; i<numAirports; i++){
        if(airports[i]->getCode() == origin) theOri = airports[i];
        if(airports[i]->getCode() == destination) theDes = airports[i];
    }
    if(theOri == nullptr || theDes == nullptr) return; // in case one of the airports not found

    // Flight theFlight(code, theOri, theDes, theAirline, duration);
    Flight* theFlight = new Flight(code, theOri, theDes, theAirline, duration);
    theAirline->addFlight(theFlight);
    theOri->addDepartingFlight(theFlight);
    theDes->addArrivingFlight(theFlight);
}

void FlightManagementSystem::deleteFlight(std::string fullCode){
    int i;
    Flight* toDelete = nullptr;
    
    for(i=0; i<numAirlines; i++){
        if(airlines[i]->getPrefix() == fullCode.substr(0,2)){
            toDelete =  airlines[i]->getFlightSeq().searchFlightFromAirline(fullCode.substr(2));
            airlines[i]->removeFlight(fullCode);
            if(toDelete != nullptr){
                // delete toDelete;
                // toDelete = nullptr;
                break;
            }
        }
        return; // in case not found
    }
    for(i=0; i<numAirports; i++){
        airports[i]->removeArrivingFlight(fullCode);
        airports[i]->removeDepartingFlight(fullCode);
    }
    if(toDelete != nullptr){
        delete toDelete;
        toDelete = nullptr;
    }
}

void FlightManagementSystem::scheduleNewFlight(std::string fullCode, DateTime etd, double price){ // ???? where to put the flight?
    Flight* theFlight = searchFlight(fullCode);
    if(theFlight == nullptr) return; // in case not exist

    // ScheduledFlight theScheduledFlight(theFlight, etd, price);
    ScheduledFlight* theScheduledFlight = new ScheduledFlight(theFlight, etd, price);
    // ScheduledFlightSeq theScheduledFlightSequence;
    // theScheduledFlightSequence.addScheduledFlight(&theScheduledFlight);
    // theFlight->getScheduledFlightSeq().addScheduledFlight(&theScheduledFlight);
    theFlight->getScheduledFlightSeq().addScheduledFlight(theScheduledFlight);
}

void FlightManagementSystem::deleteScheduledFlight(std::string fullCode, DateTime etd){
    Flight* theFlight = searchFlight(fullCode);
    if(theFlight == nullptr) return; // in case not exist

    // ScheduledFlight* theSchFlight = 

    // theFlight->getScheduledFlightSeq().deleteScheduledFlight(etd);

    theFlight->getScheduledFlightSeq().deleteScheduledFlight(etd);
}

// void helper_inPlaceSelectByOri(ScheduledFlightSeq* theSeq, Airport* origin){
//     ScheduledFlightSeq::Node* const* SeqNode = theSeq->deleteScheduledFlight()
// }

ScheduledFlightSeq* FlightManagementSystem::searchFlights(ScheduledFlight* prevFlight, Airport* destination, Airport* origin){
    DateTime EarliestETD(8, 1, 0, 0), LatestETD(8, 15, 0, 0);
    // ScheduledFlightSeq* theSFlightSeq = new ScheduledFlightSeq;

    if(prevFlight != nullptr && origin == nullptr){
        origin = prevFlight->getFlight()->getDestination();
        EarliestETD = prevFlight->getETA().addTime(3, 0);
        LatestETD = prevFlight->getETA().addTime(336, 0);
    }else if(origin != nullptr){
        // LatestETD = 
    }else if(prevFlight == nullptr && origin == nullptr) return nullptr;

    // for(int i=0; i<numPurchase; i++){
    //     theSFlightSeq->mergeSeq(purchaseList[i]->getScheduledFlightsBetween(EarliestETD, LatestETD));
    // }
    // airlines[1]->getFlightSeq().filterByDestination
    // for(int i=0; i<numAirlines; i++){
    //     FlightSeq filteredFlights = *airlines[i]->getFlightSeq().filterByDestination(destination);

    // }

    // FlightSeq& depart = origin->getDepartures();
    // FlightSeq* filteredFlights = depart.filterByDestination(destination);
    FlightSeq* filteredFlights = origin->getDepartures().filterByDestination(destination);
    ScheduledFlightSeq* theSFlightSeq = filteredFlights->getScheduledFlightsBetween(EarliestETD, LatestETD);

    delete filteredFlights;
    return theSFlightSeq;
}

void FlightManagementSystem::purchase(ScheduledFlightSeq* sequence){
    if(sequence == nullptr) return;

    ScheduledFlightSeq** newPurchaseList = new ScheduledFlightSeq*[numPurchase+1];

    int i;
    for(i=0; i<numPurchase; i++){
        newPurchaseList[i] = purchaseList[i];
    }
    newPurchaseList[i] = sequence;

    if(purchaseList != nullptr) delete[] purchaseList;
    numPurchase++;
    purchaseList = newPurchaseList;
}

ScheduledFlightSeq* FlightManagementSystem::getPurchaseAt(int index){
    if(index >= numPurchase) return nullptr;
    return purchaseList[index];
}

FlightManagementSystem::~FlightManagementSystem(){
    int i;

    if(airlines != nullptr){
        for(i=0; i<numAirlines; i++){
            if(airlines[i] != nullptr){
                airlines[i]->getFlightSeq().deleteFlights();
                delete airlines[i];
                // airlines[i] = nullptr;
            }
        }
        // delete []* airlines;
        delete [] airlines;
    }

    if(airports != nullptr){
        for(i=0; i<numAirports; i++){
            if(airports[i] != nullptr){
                // airports[i]->getArrivals().deleteFlights();
                // airports[i]->getDepartures().deleteFlights();
                delete airports[i];
                // airports[i] = nullptr;
            }
        }
        // delete []* airports;
        delete [] airports;
    }

    if(purchaseList != nullptr){
        for(i=0; i<numPurchase; i++){
            if(purchaseList[i] != nullptr){
                // purchaseList[i]->deleteScheduledFlights();
                delete purchaseList[i];
                // purchaseList[i] = nullptr;
            }
        }
        // delete []* purchaseList;
        delete [] purchaseList;
    }
}