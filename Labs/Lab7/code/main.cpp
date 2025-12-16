#include <iostream>

#include "transport.h"

int main() {
	std::cout << "Please enter the test case number.\n";
	std::cout << ">> ";
	
	int in;
	std::cin >> in;
	if (in == 1) {
		std::vector<double> sectional_fare{6.8, 19.9, 35.6, 41.9};
		PublicTransport* bus = new Bus("A11", 80, sectional_fare);
		std::cout << "The full name of the bus is: " << bus->get_full_name() << "\n";
		std::cout << "The profit for a ride from HK Island to Lantau (100 km) is: "
			<< bus->compute_profit(HK_ISLAND, LANTAU, 100.0) << "\n";
		std::cout << "The profit for a ride from HK Island to Kowloon (12 km) is: "
			<< bus->compute_profit(HK_ISLAND, KOWLOON, 12.0) << "\n";
		delete bus;
	} else if (in == 2) {
		PublicTransport* urban_taxi = new UrbanTaxi("Central", 4, "UO647");
		std::cout << "The full name of the taxi is: " << urban_taxi->get_full_name() << "\n";
		std::cout << "The profit for a ride from HK Island to Lantau (100 km) is: "
			<< urban_taxi->compute_profit(HK_ISLAND, LANTAU, 100.0) << "\n";
		std::cout << "The profit for a ride from HK Island to Kowloon (12 km) is: "
			<< urban_taxi->compute_profit(HK_ISLAND, KOWLOON, 12.0) << "\n";
		delete urban_taxi;
	} else if (in == 3) {
		PublicTransport* nt_taxi = new NtTaxi("Sha Tin", 6, "UO894");
		std::cout << "The full name of the taxi is: " << nt_taxi->get_full_name() << "\n";
		std::cout << "The profit for a ride from HK Island to Lantau (100 km) is: "
			<< nt_taxi->compute_profit(HK_ISLAND, LANTAU, 100.0) << "\n";
		std::cout << "The profit for a ride from New Territories to Kowloon (34 km) is: "
			<< nt_taxi->compute_profit(NEW_TERRITORIES, KOWLOON, 34.0) << "\n";
		delete nt_taxi;
	} else if (in == 4) {
		PublicTransport* lantau_taxi = new UrbanTaxi("Tung Chung", 6, "CX 5894");
		std::cout << "The full name of the taxi is: " << lantau_taxi->get_full_name() << "\n";
		std::cout << "The profit for a ride from HK Island to Lantau (100 km) is: "
			<< lantau_taxi->compute_profit(HK_ISLAND, LANTAU, 100.0) << "\n";
		std::cout << "The profit for a ride from Lantau to Lantau (12 km) is: "
			<< lantau_taxi->compute_profit(LANTAU, LANTAU, 12.0) << "\n";
		delete lantau_taxi;
	} else {
		std::cout << "The test case number is invalid!\n";
	}
	return 0;
}
