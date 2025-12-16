#include "ScheduledFlightSeq.h"
#include "ScheduledFlight.h"

void ScheduledFlightSeq::printScheduledFlights() {
    std::cout << "\tCode" << '\t' << "Origin" << '\t' << "Dest." << '\t'
              << "Dept. Date" << '\t' << "ETD" << '\t' << "ETA" << '\t'
              << "Price" << "\t\t" << "Airline\n";
    int counter = 0;
    Node* temp = head;
    // Node* temp1 = nullptr;
    while (temp) {
        std::cout << '[' << ++counter << "]\t";
        temp->scheduled->printScheduledFlight();
        // temp1 = temp;
        temp = temp->next;
    }
    std::cout << "Shows " << counter << " results\n";
	std::cout << "--------------------------------------------------------------"
                "---------------------------------------------\n\n";
    // while (temp1) {
    //     std::cout << '[' << ++counter << "]\t";
    //     temp1->scheduled->printScheduledFlight();
    //     temp1 = temp1->prev;
    // }
}

// Start your code here!

bool ScheduledFlightSeq::isEmpty() const{
    if(head == nullptr) return true;
    return false;
}

// void ScheduledFlightSeq::addScheduledFlight(ScheduledFlight* sf){
//     // ScheduledFlight* sf = new ScheduledFlight(*sf0);
//     Node* newScheduledFlight = new Node(sf);
//     if(isEmpty() == true){
//         head = newScheduledFlight;
//         return;
//     }
//     Node** SeqNode = &head;
//     Node** PreSeqNode = nullptr;
//     // Node newScheduledFlight(sf);

//     // int aa=0;
//     while((*SeqNode) != nullptr){
//         // aa++;
//         // if(aa>10)std::abort();
//         // std::cout << "bcd" << std::endl;

//         if((*SeqNode)->scheduled->getETD() < sf->getETD()){
//             std::cout << "bcd1" << std::endl;
//             PreSeqNode = SeqNode;
//             SeqNode = &((*SeqNode)->next);
//             // continue;
//             if((*SeqNode) != nullptr) continue; // condition except for the last item
//         }

//         // in case of the last
//         if((*SeqNode) == nullptr){
//             std::cout << "bcd2" << std::endl;
//             newScheduledFlight->prev = *PreSeqNode;
//             (*PreSeqNode)->next = newScheduledFlight;
//             break;
//         }

//         // in case of same
//         // doubt whether should be enabled
//         if((*SeqNode)->scheduled == sf) break;

//         // in case of the first
//         if(PreSeqNode == nullptr){
//             std::cout << "bcd3" << std::endl;
//             newScheduledFlight->next = (*SeqNode);
//             (*SeqNode)->prev = newScheduledFlight;
//             head = newScheduledFlight;
//             break;
//         }

//         // common cases
//         if((*SeqNode) != nullptr){
//             std::cout << "bcd4" << std::endl;
//             (*PreSeqNode)->next = newScheduledFlight;
//             (*SeqNode)->prev = newScheduledFlight;
//             newScheduledFlight->next = *SeqNode;
//             newScheduledFlight->prev = *PreSeqNode;
//             break;
//         }
//     }

//     // should be finished
// }

void ScheduledFlightSeq::addScheduledFlight(ScheduledFlight* sf) {
    if(sf == nullptr) return;

    Node* newNode = new Node(sf);
    
    // Case 1: Empty list
    if (isEmpty()) {
        head = newNode;
        return;
    }

    Node* current = head;
    Node* prev = nullptr;

    // Traverse to find insertion point (sorted by ETD ascending)
    while (current != nullptr) {
        // Check for duplicate flight object (pointer comparison)
        if (current->scheduled == sf) {
            delete newNode;  // Avoid memory leak
            return;
        }
        
        if (current->scheduled->getETD() < sf->getETD()) {
            prev = current;
            current = current->next;
        } else {
            break;
        }
    }

    // Case 2: Insert at head
    if (prev == nullptr) {
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }
    // Case 3: Insert at tail
    else if (current == nullptr) {
        prev->next = newNode;
        newNode->prev = prev;
    }
    // Case 4: Insert in middle
    else {
        prev->next = newNode;
        newNode->prev = prev;
        newNode->next = current;
        current->prev = newNode;
    }
}

// void ScheduledFlightSeq::deleteScheduledFlight(DateTime etd){
//     Node** SeqNode = &head;
//     Node** PreSeqNode = nullptr;
//     Node* tmp = nullptr;
    
//     while((*SeqNode) != nullptr){
//         if((*SeqNode)->scheduled->getETD() == etd){

//             // in case of the first
//             if(PreSeqNode == nullptr){
//                 tmp = head;
//                 head = head->next;
//                 head->next->prev = nullptr;
//                 delete tmp;
//                 break;
//             }

//             if((*SeqNode)->next != nullptr){
//                 tmp = *SeqNode;
//                 (*PreSeqNode)->next = tmp->next;
//                 tmp->next->prev = *PreSeqNode;
//                 delete tmp;
//                 break;
//             }

//             if((*SeqNode)->next == nullptr){
//                 tmp = *SeqNode;
//                 (*PreSeqNode)->next = nullptr;
//                 delete tmp;
//             }

//             PreSeqNode = SeqNode;
//             SeqNode = &((*SeqNode)->next);
//         }
//     }
// }

void ScheduledFlightSeq::deleteScheduledFlight(DateTime etd){
    Node** SeqNode = &head;
    Node* toDelete = nullptr;
    while(*SeqNode != nullptr){
        if((*SeqNode)->scheduled->getETD() == etd){
            toDelete = *SeqNode;
            *SeqNode = (*SeqNode)->next;
            if (*SeqNode != nullptr) {
                (*SeqNode)->prev = toDelete->prev;
            }
            delete toDelete->scheduled;
            delete toDelete;
            break;
        }else{
            SeqNode = &((*SeqNode)->next);
        }
    }
}

ScheduledFlight* ScheduledFlightSeq::getAtIndex(int index) const{
    // ScheduledFlight* theScheduledFlight = nullptr;
    Node* const* SeqNode = &head;
    
    for(int i=0; *SeqNode != nullptr;i++){
        if(i == index){
            // theScheduledFlight = (*SeqNode)->scheduled;
            return (*SeqNode)->scheduled;
        }
        SeqNode = &((*SeqNode)->next);
    }

    return nullptr; // if not found
}

ScheduledFlightSeq::ScheduledFlightSeq(const ScheduledFlightSeq& other): ScheduledFlightSeq(){
    head = nullptr;
    Node* const* SeqNodeOther = &other.head;

    while(*SeqNodeOther != nullptr){
        addScheduledFlight((*SeqNodeOther)->scheduled);
        SeqNodeOther = &((*SeqNodeOther)->next);
    }
}

void ScheduledFlightSeq::mergeSeq(ScheduledFlightSeq* seq){
    if(seq == nullptr) return;
    Node* const* SeqNode = &(seq->head);

    while((*SeqNode) != nullptr){
        // std::cout << "bb" << std::endl;
        addScheduledFlight((*SeqNode)->scheduled);
        // std::cout << "bbbbbbbb" << std::endl;
        SeqNode = &((*SeqNode)->next);
    }
}

ScheduledFlightSeq* ScheduledFlightSeq::getScheduledFlightsBetween(DateTime start, DateTime end) const{
    ScheduledFlightSeq* theNewSchFlightSeq = new ScheduledFlightSeq();
    DateTime tmp;

    if(start > end){ // in case
        tmp = start;
        start = end;
        end = tmp;
    }

    Node* const* SeqNode = &head;
    while(*SeqNode != nullptr){
        tmp = (*SeqNode)->scheduled->getETD();
        if(tmp >= start && tmp <= end){
            theNewSchFlightSeq->addScheduledFlight((*SeqNode)->scheduled);
        }
        SeqNode = &((*SeqNode)->next);
    }

    return theNewSchFlightSeq;
}

// void swap2Flights(ScheduledFlightSeq* theSeq, int firstIndex, int numSFlight){
//     theSeq->head;
// }

// void ScheduledFlightSeq::sortByEtd(){
//     int numSFlight = 0;
//     Node* SeqNode = head;
//     Node* tmp[4];
//     while(SeqNode != nullptr){
//         numSFlight++;
//         SeqNode = SeqNode->next;
//     }

//     if(numSFlight <= 1) return;
//     if(numSFlight == 2){
//         if(head->scheduled->getETD() > head->next->scheduled->getETD()){
//             head->prev = head->next;
//             head->next->next = head;
//             head = head->next;
//             head->prev = nullptr;
//             head->next->next = nullptr;
//         }
//         return;
//     }
//     for(int i=0; i<numSFlight; i++){
//         for(int j=0; j<numSFlight-i-1; j++){
//             if(getAtIndex(j)->getETD() > getAtIndex(j+1)->getETD()){
//                 // swap2Flights(this, j, numSFlight);

//                 if(j!=0) tmp[0] = (SeqNode)->prev;
//                 tmp[1] = SeqNode;
//                 tmp[2] = (SeqNode)->next;
//                 if(j!=numSFlight-2) tmp[3] = (SeqNode)->next->next;

//                 if(j==0) head = tmp[3]; else tmp[0]->next = tmp[3];
//                 if(j==0) tmp[3]->prev = nullptr; else tmp[3]->prev = tmp[0];
//                 tmp[3]->next = tmp[2];
//                 tmp[2]->prev = tmp[3];
//                 if(j!=numSFlight-2) tmp[2]->next = nullptr; else tmp[2]->next = tmp[3];
//                 if(j!=numSFlight-2) tmp[3]->prev = tmp[2];

//                 // if(j == 0){ // in case of the first
//                 //     // head = head->next;
//                 //     // head->next->prev->next = head->next->next;
//                 //     // tmp[0] = (*SeqNode)->prev;
//                 //     tmp[1] = *SeqNode;
//                 //     tmp[2] = (*SeqNode)->next;
//                 //     tmp[3] = (*SeqNode)->next->next;

//                 //     head = tmp[3];
//                 //     tmp[3]->prev = nullptr;
//                 //     tmp[3]->next = tmp[2];
//                 //     tmp[2]->prev = tmp[3];
//                 //     tmp[2]->next = tmp[3];
//                 //     tmp[3]->prev = tmp[2];
//                 // }else if(j == numSFlight-2){
//                 //     tmp[0] = (*SeqNode)->prev;
//                 //     tmp[1] = *SeqNode;
//                 //     tmp[2] = (*SeqNode)->next;
//                 //     // tmp[3] = (*SeqNode)->next->next;

//                 //     tmp[0]->next = tmp[3];
//                 //     tmp[3]->prev = tmp[0];
//                 //     tmp[3]->next = tmp[2];
//                 //     tmp[2]->prev = tmp[3];
//                 //     tmp[2]->next = nullptr;
//                 //     // tmp[3]->prev = tmp[2];
//                 // }else{
//                 //     tmp[0] = (*SeqNode)->prev;
//                 //     tmp[1] = *SeqNode;
//                 //     tmp[2] = (*SeqNode)->next;
//                 //     tmp[3] = (*SeqNode)->next->next;

//                 //     tmp[0]->next = tmp[3];
//                 //     tmp[3]->prev = tmp[0];
//                 //     tmp[3]->next = tmp[2];
//                 //     tmp[2]->prev = tmp[3];
//                 //     tmp[2]->next = tmp[3];
//                 //     tmp[3]->prev = tmp[2];
//                 // }
//             }
//             SeqNode = SeqNode->next;
//         }
//         SeqNode = head;
//     }
// }

void ScheduledFlightSeq::sortByEtd() {
    if(head == nullptr || head->next == nullptr) return;

    bool swapped = true;
    Node* end = nullptr;

    while(swapped){
        swapped = false;
        Node* current = head;
        Node* prevNode = nullptr;
        Node* nextNode = nullptr;
        Node* nextNext = nullptr;

        while(current->next != end){
            nextNode = current->next;

            if(current->scheduled->getETD() > nextNode->scheduled->getETD()){
                prevNode = current->prev;
                nextNext = nextNode->next;

                if(prevNode != nullptr){
                    prevNode->next = nextNode;
                }else{
                    head = nextNode;
                }

                if(nextNext != nullptr){
                    nextNext->prev = current;
                }

                nextNode->prev = prevNode;
                nextNode->next = current;
                current->prev = nextNode;
                current->next = nextNext;

                swapped = true;
                // printScheduledFlights();
            }else{
                prevNode = current;
                current = current->next;
            }
            // prevNode = current;
            // current = current->next;
        }
        end = current;
    }
}

// void ScheduledFlightSeq::sortByPrice(){
//     int numSFlight = 0;
//     Node* SeqNode = head;
//     Node* tmp[4];
//     while(SeqNode != nullptr){
//         numSFlight++;
//         SeqNode = SeqNode->next;
//     }

//     if(numSFlight <= 1) return;
//     if(numSFlight == 2){
//         if(head->scheduled->getPrice() > head->next->scheduled->getPrice()){
//             head->prev = head->next;
//             head->next->next = head;
//             head = head->next;
//             head->prev = nullptr;
//             head->next->next = nullptr;
//         }
//         return;
//     }
//     for(int i=0; i<numSFlight; i++){
//         for(int j=0; j<numSFlight-i-1; j++){
//             if(getAtIndex(j)->getPrice() > getAtIndex(j+1)->getPrice()){
//                 if(j!=0) tmp[0] = (SeqNode)->prev;
//                 tmp[1] = SeqNode;
//                 tmp[2] = (SeqNode)->next;
//                 if(j!=numSFlight-2) tmp[3] = (SeqNode)->next->next;

//                 if(j==0) head = tmp[3]; else tmp[0]->next = tmp[3];
//                 if(j==0) tmp[3]->prev = nullptr; else tmp[3]->prev = tmp[0];
//                 tmp[3]->next = tmp[2];
//                 tmp[2]->prev = tmp[3];
//                 if(j!=numSFlight-2) tmp[2]->next = nullptr; else tmp[2]->next = tmp[3];
//                 if(j!=numSFlight-2) tmp[3]->prev = tmp[2];
//             }
//             SeqNode = SeqNode->next;
//         }
//         SeqNode = head;
//     }
// }

void ScheduledFlightSeq::sortByPrice() {
    if(head == nullptr || head->next == nullptr) return;

    bool swapped = true;
    Node* end = nullptr;

    while(swapped){
        swapped = false;
        Node* current = head;
        Node* prevNode = nullptr;
        Node* nextNode = nullptr;
        Node* nextNext = nullptr;

        while(current->next != end){
            nextNode = current->next;

            if(current->scheduled->getPrice() > nextNode->scheduled->getPrice()){
                prevNode = current->prev;
                nextNext = nextNode->next;

                if(prevNode != nullptr){
                    prevNode->next = nextNode;
                }else{
                    head = nextNode;
                }

                if(nextNext != nullptr){
                    nextNext->prev = current;
                }

                nextNode->prev = prevNode;
                nextNode->next = current;
                current->prev = nextNode;
                current->next = nextNext;

                swapped = true;
                // printScheduledFlights();
            }else{
                prevNode = current;
                current = current->next;
            }
            // prevNode = current;
            // current = current->next;
        }
        end = current;
    }
} // note: swap only porinter of 'ScheduledFlight' Objects will be better.

void ScheduledFlightSeq::reverse(){
    if(head == nullptr) return;

    // int numSFlight = 0;
    Node* SeqNode = head;
    Node* tmp;

    while(true){
        // numSFlight++;
        tmp = SeqNode->next;
        SeqNode->next = SeqNode->prev;
        SeqNode->prev = tmp;

        if(tmp == nullptr){
            head = SeqNode;
            break;
        }
        SeqNode = tmp;
    }
}

void ScheduledFlightSeq::deleteScheduledFlights(){
    Node** SeqNode = &head;
    while(*SeqNode != nullptr){
        if((*SeqNode)->scheduled != nullptr){
            delete (*SeqNode)->scheduled;
            (*SeqNode)->scheduled = nullptr;
        }
        SeqNode = &((*SeqNode)->next);
    }
    // head = nullptr;
}

ScheduledFlightSeq::~ScheduledFlightSeq(){
    Node* SeqNode = head;
    Node* tmp = nullptr;

    // deleteScheduledFlights();
    head = nullptr;
    
    while(true){
        if(SeqNode != nullptr){
            tmp = SeqNode->next;
            delete SeqNode;
            SeqNode = tmp;
        }else break;
    }
}