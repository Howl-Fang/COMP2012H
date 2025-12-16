#ifndef UI_H
#define UI_H

#include "Airline.h"
#include "Airport.h"
#include "Flight.h"
#include "FlightManagementSystem.h"
#include "FlightSeq.h"
#include "ScheduledFlight.h"
#include "ScheduledFlightSeq.h"

enum FlightDirection { arrival, departure };

class UI {
    public:
        int stage = 0;
        void start(FlightManagementSystem* FMS);
        void menu(FlightManagementSystem* FMS);
        void viewFlightByAirline(FlightManagementSystem* FMS);
        void viewFlightByAirport(FlightManagementSystem* FMS, FlightDirection direction);
        void searchFlight(FlightManagementSystem* FMS);
        void bookNewFlight(FlightManagementSystem* FMS);
        void viewPurchasedFlight(FlightManagementSystem* FMS);
        void printFlightInfo(FlightSeq* head);
        void printScheduledFlightInfo(ScheduledFlightSeq* head);
};
#endif
