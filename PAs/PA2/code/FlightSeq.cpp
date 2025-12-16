#include "FlightSeq.h"
#include "Airline.h"
#include "Airport.h"
#include "Flight.h"

void FlightSeq::printFlights() {
	std::cout << "\tCode" << '\t' << "Origin" << '\t' << "Destination" << '\t'
         << "Duration" << '\t' << "Airline\n";
    int counter = 0;
    Node* temp = head;
    while (temp) {
        std::cout << '[' << ++counter << "]\t";
        temp->flight->printFlight();
        temp = temp->next;
    }
    std::cout << "Shows " << counter << " results\n";
    std::cout << "--------------------------------------------------------------"
                 "--------------\n\n";
}

// Start your code here!

bool FlightSeq::isEmpty() const{
    if(head == nullptr) return true;
    return false;
}

// bool ScheduledFlightSeq::isEmpty() const{
//     if(head == nullptr) return true;
//     return false;
// }

void FlightSeq::addFlight(Flight* flight){
    // Node newFlight(flight);
    // Node* newFlight = new Node(flight);
    // Flight* flight = new Flight(*flight1);
    Node* newFlight = new Node(flight);

    // doubt here
    // if(head == nullptr){
    //     head = &newFlight;
    // }
    Node** SeqNode = &head;
    while(*SeqNode != nullptr){
        SeqNode = &((*SeqNode)->next); // -> is higher than *(get value)
    }
    *SeqNode = newFlight; // change the value of the pointer 
}

Flight* FlightSeq::searchFlightFromAirline(std::string code) const{
    Node* const* SeqNode = &head; // only first pointer is constant.
    while(*SeqNode != nullptr){
        if((*SeqNode)->flight->getCode() == code) return (*SeqNode)->flight;
        SeqNode = &((*SeqNode)->next);
    }
    return nullptr;
}

void FlightSeq::removeFlight(std::string fullCode){
    std::string prefix = fullCode.substr(0,2);
    std::string code = fullCode.substr(2); // from index 2 to the end

    Flight* theFlight = searchFlightFromAirline(code);
    if(theFlight == nullptr) return;
    if(theFlight->getAirline()->getPrefix() != prefix) return;

    Node** SeqNode = &head;
    Node* toDelete = nullptr;
    while(*SeqNode != nullptr){
        if((*SeqNode)->flight == theFlight){
            // *SeqNode = (*SeqNode)->next;
            toDelete = *SeqNode;
            *SeqNode = (*SeqNode)->next;
            // delete toDelete->flight;
            delete toDelete;
            break;
        }
        SeqNode = &((*SeqNode)->next); // quite confusing here, note if error occur
    }
}

FlightSeq::FlightSeq(const FlightSeq& other): FlightSeq(){
    // why do you say "You should consider whether Flight objects should be copied."
    // if(head != nullptr) return;
    head = nullptr;

    // head = other.head;
    Node* const* SeqNodeOther = &other.head;
    // FlightSeq theFlightSeq = FlightSeq();
    while(*SeqNodeOther != nullptr){
        this->addFlight((*SeqNodeOther)->flight);
        SeqNodeOther = &((*SeqNodeOther)->next);
    }

    // this = theFlightSeq;
    // return theFlightSeq;
    // ????
}

FlightSeq* FlightSeq::filterByDestination(Airport* airport) const{
    FlightSeq* theFilteredSeq = new FlightSeq();
    if(airport == nullptr) return theFilteredSeq;

    // Node* const* newSeqNode = &theFilteredSeq->head;
    Node* const* SeqNode = &this->head;

    while((*SeqNode) != nullptr){
        if((*SeqNode)->flight->getDestination() == airport){
            theFilteredSeq->addFlight((*SeqNode)->flight);
        }
        SeqNode = &((*SeqNode)->next);
    }

    return theFilteredSeq;
}

ScheduledFlightSeq* FlightSeq::getScheduledFlightsBetween(DateTime start, DateTime end) const{
    // int numFlight = 0, i;
    Node* const* SeqNode = &this->head;
    // while(*SeqNode != nullptr){
    //     numFlight++;
    //     SeqNode = &((*SeqNode)->next);
    // }

    // ScheduledFlightSeq** theSFlightSeq = new ScheduledFlightSeq*[numSFlight]; // not initialized
    ScheduledFlightSeq* theSFlightSeq = new ScheduledFlightSeq();
    ScheduledFlightSeq* tmpSeq = nullptr;
    SeqNode = &this->head;
    // for(i=0; i<numFlight; i++){
    while(*SeqNode != nullptr){
        // theSFlightSeq[i] = (*SeqNode)->flight->getScheduledFlightSeq().getScheduledFlightsBetween(start, end);
        tmpSeq = (*SeqNode)->flight->getScheduledFlightSeq().getScheduledFlightsBetween(start, end);
        // tmpSeq = (*SeqNode)->flight->getScheduledFlightSeq();
        // std::cout << "aaaaaaaa" << std::endl;
        theSFlightSeq->mergeSeq(tmpSeq);
        SeqNode = &((*SeqNode)->next);
        delete tmpSeq;
    }

    return theSFlightSeq; // doubt whether to delete
}

void FlightSeq::deleteFlights(){
    Node** SeqNode = &head;
    while(*SeqNode != nullptr){
        if((*SeqNode)->flight != nullptr){
            delete (*SeqNode)->flight;
            (*SeqNode)->flight = nullptr;
            // *(*SeqNode)->flight = NULL;
        }
        SeqNode = &((*SeqNode)->next);
    }
    // head = nullptr;
}

FlightSeq::~FlightSeq(){
    Node* SeqNode = head;
    head = nullptr;
    Node* tmp = nullptr;
    
    // deleteFlights(); // doubt here
    while(true){
        if(SeqNode != nullptr){
            tmp = SeqNode->next;
            delete SeqNode;
            SeqNode = tmp;
        }else break;
    }
}