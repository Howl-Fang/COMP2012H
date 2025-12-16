#include "UI.h"
#include <iostream>
#include <limits>

void UI::start(FlightManagementSystem* system) {
    std::string input;
    std::cout << "\n";
    std::cout << "Online Flight Booking System - Main Menu\n";
    std::cout << "[1] Browse Flights By Airline\n";
    std::cout << "[2] Browse Flights By Departure Airport\n";
    std::cout << "[3] Browse Flights By Arrival Airport\n";
    std::cout << "[4] Search Scheduled Flight By Flight Number\n";
    std::cout << "[5] Book a Flight!\n";
    std::cout << "[q] Quit\n";
    std::cout << "Please select an option: ";
    std::cin >> input;
    std::cout << "\n";
	if (input == "1") {
		stage = 10;
	} else if (input == "2") {
		stage = 20;
	} else if (input == "3") {
		stage = 30;
	} else if (input == "4") {
		stage = 40;
	} else if (input == "5") {
		stage = 50;
	} else if (input == "q") {
		stage = -1;
	} else {
		stage = 0;
	}
    if (stage == 0) {
        std::cout << "Invalid option!\n";
	}
    menu(system);
}

void UI::menu(FlightManagementSystem* system) {
    switch (stage) {
    	case 0:
            start(system);
            break;
        case 10:
            viewFlightByAirline(system);
            break;
        case 20:
            viewFlightByAirport(system, departure);
            break;
        case 30:
            viewFlightByAirport(system, arrival);
            break;
        case 40:
            searchFlight(system);
            break;
        case 50:
            bookNewFlight(system);
            break;
        case 55:
            viewPurchasedFlight(system);
            break;
        case -1:
            return;
        }
}

void UI::viewFlightByAirline(FlightManagementSystem* system) {
        system->printAirlines();
		std::string prefix;
		std::cout << "[index] Browse Flights By Airline\n";
		std::cout << "[<] Back To Main Menu\n";
		std::cout << "[q] Quit\n";
    	std::cout << "Please select an option: ";
		std::cin >> prefix;
		std::cout << "\n";
        if (prefix == "<") {
            stage = 0;
            menu(system);
            return;
        }
        if (prefix == "q") {
            stage = -1;
            menu(system);
            return;
        }
        Airline* airline = nullptr;
        try {
            airline = system->getAirline(stoi(prefix) - 1);
        } catch (const std::invalid_argument&) {}
        if (airline == nullptr) {
            std::cout << "Unable to search airline with index: " << prefix << ".\n";
            menu(system);
            return;
        }
		std::cout << "Airline found: " << airline->getName() << "\n";
        if (!(airline->getFlightSeq().isEmpty())) {
            airline->getFlightSeq().printFlights();
            menu(system);
            return;
        } else {
            std::cout << airline->getName() << " does not have any flights\n";
            menu(system);
            return;
        }
}

void UI::viewFlightByAirport(FlightManagementSystem* system, FlightDirection direction) {
    std::string code;
    system->printAirports();
    std::cout << "\n";
    std::cout << "[index] Browse Flights By "
              << ((direction) ? "Departure" : "Arrival") << " Airport\n";
    std::cout << "[<] Back To Main Menu\n";
    std::cout << "[q] Quit\n";
    std::cout << "Please select an option: ";
    std::cin >> code;
    std::cout << "\n";
    if (code == "<") {
        stage = 0;
        menu(system);
        return;
    }
    if (code == "q") {
        stage = -1;
        menu(system);
		return;
    }
    Airport* airport = nullptr;
    try {
        airport = system->getAirport(stoi(code) - 1);
    } catch (const std::invalid_argument&) {
		std::cout << "Unable to search airline with index: " << code << ".\n";
        menu(system);
        return;
	}

    if (airport == nullptr) {
        std::cout << "Unable to search airport with index: " << code << ".\n";
        menu(system);
        return;
    }
    std::cout << "Airport found: " << airport->getName() << "\n";
    switch (direction) {
        case 0: {
            if (!(airport->getArrivals().isEmpty())) {
                airport->getArrivals().printFlights();
            } else {
                std::cout << airport->getName() << " does not have any arriving flights.\n";
            }
            menu(system);
            break;
        }
        case 1: {
            if (!(airport->getDepartures().isEmpty())) {
                airport->getDepartures().printFlights();
            } else {
                std::cout << airport->getCity() << "does not have any departing flights.\n";
            }
            menu(system);
        }
    }
}

void UI::searchFlight(FlightManagementSystem* system) {
	std::string flightCode;
    std::cout << "[Flight Code] Search for a SCHEDULED Flights By Code\n";
    std::cout << "[<] Back To Main Menu";
    std::cout << "[q] Quit\n";
	std::cout << "Please select an option: ";
    std::cin >> flightCode;
    std::cout << "\n";

    if (flightCode == "<") {
        stage = 0;
    } else if (flightCode == "q") {
        stage = -1;
    } else {
        Flight* flight = system->searchFlight(flightCode);
        if (flight) {
            if (!(flight->getScheduledFlightSeq().isEmpty())) {
                std::cout << "The following scheduled flight for " << flightCode << ".\n";
                flight->getScheduledFlightSeq().printScheduledFlights();
            } else {
                std::cout << "There are no scheduled flight for " << flightCode << ".\n";
            }
        } else {
            std::cout << "Unable to search flight code:" << flightCode << "\n";
        }
    }
    menu(system);
}

void UI::bookNewFlight(FlightManagementSystem* system) {
	std::string input;
    std::cout << "[1] Book Flights\n";
    std::cout << "[2] View Purchase Histories\n";
    std::cout << "[<] Back To Main Menu\n";
    std::cout << "[q] Quit\n";
	std::cout << "Please select an option: ";
    std::cin >> input;
    if (input == "<") {
        stage = 0;
    } else if (input == "q") {
        stage = -1;
    } else if (input == "1") {
        int opt;
        Airport* departureAirport = nullptr;
        bool first = true;
        while (departureAirport == nullptr) {
            if (!first) {
                std::cout << "Invalid index, please try again.\n\n";
			}
            first = false;
            system->printAirports();
            std::cout << "Select your departure airport:";
            if (!(std::cin >> opt)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }
            std::cout << "\n";

            departureAirport = system->getAirport(opt - 1);
        }
        std::cout << "You are departing from " << departureAirport->getName() << ".\n";
        Airport* arrivalAirport = nullptr;
        first = true;
        while (arrivalAirport == nullptr) {
            if (!first) {
                std::cout << "Invalid index, please try again.\n\n";
			}
            first = false;
            system->printAirports();
            std::cout << "Select your destination:";
            if (!(std::cin >> opt)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }
            arrivalAirport = system->getAirport(opt - 1);
        	if (arrivalAirport == departureAirport) {
                arrivalAirport = nullptr;
                std::cout << "Depature airport and arrival airport should not be the same!\n";
            }
        }
        ScheduledFlight* nextDestination;
        ScheduledFlightSeq* shoppingList = new ScheduledFlightSeq();
        ScheduledFlightSeq* filteredResult = system->searchFlights(nullptr, arrivalAirport, departureAirport);
        int round = 1;
        while (true) {
            if (round != 1) {
                departureAirport = arrivalAirport;
                std::cout << "You are departing from " << departureAirport->getName() << ".\n";
                arrivalAirport = nullptr;
                bool showErr = false;
                while (arrivalAirport == nullptr) {
                	if (showErr) {
                        showErr = false;
                        std::cout << "Invalid index, please try again.\n\n";
                    }
                    system->printAirports();
                	std::cout << "[index]Select your destination\n";
                    std::cout << "[b]Purchase the flight\n";
                    std::cout << "Please select an option: ";
                    std::cin >> input;
                    std::cout << "\n";
                    try {
                        opt = (input == "b") ? -1 : stoi(input);
                    } catch (const std::invalid_argument& e) {
                        showErr = true;
                        continue;
                    }
                    if (opt == -1) {
						break;
					}
                    arrivalAirport = system->getAirport(opt - 1);
                    if (arrivalAirport == nullptr) {
						showErr = true;
					}
                    if (arrivalAirport == departureAirport) {
                        arrivalAirport = nullptr;
                        std::cout << "Depature airport and arrival airport should not be the same!\n";
                    }
                }
                if (opt == -1) {
					break;
				}
                filteredResult = system->searchFlights(nextDestination, arrivalAirport);
            }
			filteredResult->sortByEtd();
        	input = "t";
            int oldInput = 0;
            bool showErr = false;
            while (input == "t" || input == "p") {
                if (showErr) {
                    showErr = false;
                    std::cout << "Invalid input!\n";
                }
                std::cout << "\n";
                std::cout << "Schduled Flights from " << departureAirport->getName() << " to "
					      << arrivalAirport->getName() << ":\n";
                filteredResult->printScheduledFlights();
                if (filteredResult->isEmpty()) {
                    if (round == 1) {
                        std::cout << "No scheduled flight available.\n\n";
                        delete filteredResult;
                        menu(system);
                        return;
                    } else {
                        while (input != "b") {
                        	std::cout << "No scheduled flight available any more.\n\n";
                            std::cout << "[b]Purchse the flight\n";
                        	std::cout << "Please select an option: ";
                            std::cin >> input;
                    	}
                        opt = -1;
                        break;
                    }
                }

                if (opt == -1) {
					break;
				}
                std::cout << "[index] Add To Shopping List\n";
                std::cout << "[t/p] Soft by departure time/ price\n";
                std::cout << "Please select an option: ";
				std::cin >> input;
            	std::cout << "\n";
                if (input == "t" && oldInput == 0) {
                    filteredResult->reverse();
                } else if (input == "t" && oldInput == 1) {
                    oldInput = 0;
                    filteredResult->sortByEtd();
                }
                if (input == "p" && oldInput == 0) {
                    oldInput = 1;
        			filteredResult->sortByPrice();
                } else if (input == "p" && oldInput == 1) {
                    filteredResult->reverse();
				}
                try {
                    opt = stoi(input);
                } catch (const std::invalid_argument& e) {
                    showErr = true;
                    input = "t";
                    oldInput = 0;
                    continue;
                }
                nextDestination = filteredResult->getAtIndex(opt - 1);
                if (nextDestination == nullptr) {
                	showErr = true;
                    input = "t";
                    oldInput = 0;
                    continue;
                }
            }
            if (opt == -1) {
            	delete filteredResult;
				break;
			}
            shoppingList->addScheduledFlight(nextDestination);
            std::cout << "Thank you for selecting "
                      << nextDestination->getFlight()->getAirline()->getPrefix()
                      << nextDestination->getFlight()->getCode() << ".\n";
            delete filteredResult;
            round++;
        }
        std::cout << "Here are all the items you have purchased:\n";
        shoppingList->printScheduledFlights();
    	system->purchase(shoppingList);
    } else if (input == "2") {
    	stage = 55;
    } else {
        std::cout << "Incorrect input!\n";
    }
    menu(system);
}

void UI::viewPurchasedFlight(FlightManagementSystem* system) {
        system->printPurchase();
		std::string input;
		std::cout << "[index] View Flight Detail\n";
		std::cout << "[<] Back To Main Menu\n";
		std::cout << "[<<] Back To Previous Page\n";
		std::cout << "[q] Quit\n";
		std::cout << "Please select an option: ";
		std::cin >> input;
        if (input == "<") {
			stage = 0;
		} else if (input == "<<") {
			stage = 50;
		} else if (input == "q") {
			stage = -1;
		} else {
            try {
                int index = std::stoi(input);
                std::cout << "\nShows detailed information of your flight.\n";
                ScheduledFlightSeq* temp = system->getPurchaseAt(index - 1);
                if (!temp) {
					std::cout << "Invalid input!\n";
				} else {
					temp->printScheduledFlights();
				}
            } catch (const std::invalid_argument& e) {
            	std::cout << "Invalid input!\n";
            } catch (const std::out_of_range& e) {
            	std::cout << "Invalid input!\n";
            }
        }
        menu(system);
}

void UI::printScheduledFlightInfo(ScheduledFlightSeq* head) {
    std::cout << "\tCode" << '\t' << "Origin" << '\t' << "Dest." << '\t'
              << "Dept. Date" << '\t' << "ETD" << '\t' << "ETA" << '\t'
              << "Price"
             << "\t\t" << "Airline\n";
    head->printScheduledFlights();
    std::cout << "--------------------------------------------------------------"
                "---------------------------------------------\n\n";
}
