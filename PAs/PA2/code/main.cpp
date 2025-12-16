#include "UI.h"
#include <iostream>
int main() {
    FlightManagementSystem fms;
    fms.addNewAirline("All Nippon Airways", "NH");
    fms.addNewAirport("Hong Kong International Airport", "HKG", "HKSAR", 8);
    fms.addNewAirport("New Chitose Airport", "CTS", "Sapporo", 9);
    fms.addNewAirport("Kansai International Airport", "KIX", "Osaka", 9);
    fms.addNewFlight("168", "HKG", "CTS", "NH", 310);
    fms.addNewFlight("571", "HKG", "KIX", "NH", 210);
    fms.addNewFlight("684", "CTS", "HKG", "NH", 310);
    fms.addNewFlight("584", "KIX", "HKG", "NH", 210);
    fms.addNewFlight("861", "HKG", "CTS", "NH", 310);
    fms.addNewFlight("175", "HKG", "KIX", "NH", 210);
    fms.addNewFlight("486", "CTS", "HKG", "NH", 310);
    fms.addNewFlight("485", "KIX", "HKG", "NH", 210);
    fms.scheduleNewFlight("NH168", DateTime(8, 5, 12, 0), 3211);
    fms.scheduleNewFlight("NH571", DateTime(8, 5, 12, 0), 3511);
    fms.scheduleNewFlight("NH684", DateTime(8, 5, 12, 0), 3111);
    fms.scheduleNewFlight("NH861", DateTime(8, 5, 12, 0), 3711);
    fms.scheduleNewFlight("NH168", DateTime(8, 15, 12, 1), 3510);
    fms.scheduleNewFlight("NH571", DateTime(8, 15, 12, 2), 2560);
    fms.scheduleNewFlight("NH684", DateTime(8, 15, 12, 3), 3102);
    fms.scheduleNewFlight("NH584", DateTime(8, 15, 12, 4), 2560);
    fms.scheduleNewFlight("NH861", DateTime(8, 5, 15, 0), 2011);
    fms.scheduleNewFlight("NH175", DateTime(8, 5, 15, 0), 2012);
    fms.scheduleNewFlight("NH486", DateTime(8, 5, 15, 0), 2211);
    fms.scheduleNewFlight("NH485", DateTime(8, 5, 15, 0), 2711);
    fms.scheduleNewFlight("NH485", DateTime(8, 6, 15, 0), 2712);
    fms.scheduleNewFlight("NH485", DateTime(8, 9, 15, 0), 2713);
    fms.scheduleNewFlight("NH485", DateTime(9, 9, 15, 0), 2715);
    fms.scheduleNewFlight("NH485", DateTime(10, 7, 15, 0), 2714);

    UI ui;
    ui.start(&fms);
    return 0;
}
