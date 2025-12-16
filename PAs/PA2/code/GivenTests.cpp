#include "Airline.h"
#include "Airport.h"
#include "Flight.h"
#include "FlightManagementSystem.h"
#include "FlightSeq.h"
#include "ScheduledFlight.h"
#include "ScheduledFlightSeq.h"
#include "Time.h"
#include "UI.h"
#include "random"
#include <iomanip>
#include <iostream>

const std::string IDX = "Test Case ";
const std::string NAME = ": ";
const std::string LINE = "--------------------------------------------------";

int main() {

        int test;
		std::cout << "Please enter the test case to run: ";
		std::cin >> test;
                if (test == 1) {
					std::string name = "Todo 1.1 - Testing Airline constructor";
					std::cout << IDX << test << NAME << name << "\n" << LINE << "\n";

                    Airline airline("Air China", "CA");
					std::cout << "The name of the airline: " << airline.getName() << "\n";
					std::cout << "THhe IATA code of the airline: " << airline.getPrefix() << "\n";
                } else if (test == 2) {
					std::string name = "Todo 1.2 - Testing Airport constructor";
					std::cout << IDX << test << NAME << name << "\n" << LINE << "\n";

                    Airport airport("Kansai International Airport", "KIX", "Osaka", 9);

                    std::cout << "The name of the airport: " << airport.getName() << "\n";
                    std::cout << "The IATA code of the airport: " << airport.getCode() << "\n";
                    std::cout << "The city code of the airport: " << airport.getCity() << "\n";
                    std::cout << "The time zone of the airport: UCT" << ((airport.getTimeZone() >= 0) ? "+" : "\0")
                              << airport.getTimeZone() << "\n";
                } else if (test == 3) {
					std::string name = "Todo 1.3 - Testing Flight constructor";
                    std::cout << IDX << test << NAME << name << "\n" << LINE << "\n";

                    Airline airline("United Airlines", "UA");
                    Airport hkg("Hong Kong International Airport", "HKG", "HKSAR", 8);
                    Airport lax("Los Angeles International Airport", "LAX",
                                    "LA", -7);
                    Flight flight("153", &hkg, &lax, &airline, 820);

                    std::cout << "Code" << '\t' << "Origin" << '\t'
                              << "Destination" << '\t' << "Duration" << '\t'
                              << "Airline\n";
                    flight.printFlight();
                } else if (test == 4) {
                    std::string name = "Todo 1.4 - Testing ScheduledFlight constructor";
                    std::cout << IDX << test << NAME << name << "\n" << LINE << "\n";

                    Airline airline("Cathay Pacific", "CX");
                    Airport hkg = Airport("Hong Kong International Airport", "HKG", "HKSAR", 8);
                    Airport jfk("John F. Kennedy International Airport", "JFK", "NYC", -4);
                    Flight flight = Flight("830", &hkg, &jfk, &airline, 970);
                    ScheduledFlight sf(&flight, DateTime(8, 1, 9, 5), 164425);

                    std::cout << "Code" << '\t' << "Origin" << '\t' << "Dest."
                              << '\t' << "Dept. Date" << '\t' << "ETD" << '\t'
                              << "ETA" << '\t' << "Price"
                              << "\t\t" << "Airline\n";
                	sf.printScheduledFlight();
                } else if (test == 5) {
                    std::string name = "Todo 1.5 - Testing FlightSeq::isEmpty / ScheduledFlightSeq::isEmpty";
                    std::cout << IDX << test << NAME << name << "\n" << LINE << "\n";

                    FlightSeq fs;
                    ScheduledFlightSeq sfs;
                    std::cout << std::boolalpha << "Flight sequence is empty: " << fs.isEmpty() << "\n";
                    std::cout << std::boolalpha << "Scheduled flight sequence is empty: " << sfs.isEmpty() << "\n";
                } else if (test == 6) {
                    std::string name = "Todo 1.6 - Testing FlightManagementSystem::addNewAirline / FlightManagementSystem::addNewAirport";
                    std::cout << IDX << test << NAME << name << "\n" << LINE << "\n";

                    FlightManagementSystem fms;
                    fms.addNewAirline("China Airlines", "CI");
                    fms.addNewAirport("Taiwan Taoyuan International Airport", "TPE", "Taipei", 8);
                    fms.addNewAirport("Taipei Songshan Airport", "TSA", "Taipei", 8);

                    fms.printAirlines();
                    fms.printAirports();
                } else if (test == 7) {
                    std::string name = "Todo 1.7 - Testing FlightManagementSystem::getAirline";
                    std::cout << IDX << test << NAME << name << "\n" << LINE << "\n";

                    FlightManagementSystem fms;
                    fms.addNewAirline("Greater Bay Airlines", "HB");

                    std::cout << "Getting the name of airline with code CX: "
                              << (!fms.getAirline("CX") ? "nullptr" : fms.getAirline("CX")->getName())
                              << "\n";
                    std::cout << "Getting the first airline in the system: "
                              << (!fms.getAirline(0) ? "nullptr" : fms.getAirline(0)->getName())
                              << "\n";
                } else if (test == 8) {
                    std::string name = "Todo 1.8 - Testing FlightManagementSystem::getAirport";
                    std::cout << IDX << test << NAME << name << "\n" << LINE << "\n";
                    
					FlightManagementSystem fms;
                    fms.addNewAirport("Alexander S. Pushkin Sheremetyevo International Airport", "SVO", "Moscow", 3);

                    std::cout << "Getting the name of airport with code SVO: "
                              << ((!fms.getAirport("SVO")) ? "nullptr" : fms.getAirport("SVO")->getName())
                              << "\n";
                    std::cout << "Getting the first airport in the system: "
                              << (!fms.getAirport(0) ? "nullptr" : fms.getAirport(0)->getName())
                              << "\n";
                } else if (test == 9) {
                    std::string name = "Todo 2.1 - Testing FlightSeq::addFlight";
                    std::cout << IDX << test << NAME << name << "\n" << LINE << "\n";

                    Airline airline("Jet2", "LS");
                    Airport lhr("Heathrow Airport", "LHR", "London", 1);
                    Airport fco("Rome Fiumicino Airport", "FCO", "Rome", 2);
                    Flight flight("554", &lhr, &fco, &airline, 160);
                    FlightSeq fs;
                    fs.addFlight(&flight);
                    fs.printFlights();
                } else if (test == 10) {
                    std::string name = "Todo 2.2 - Testing Airline::addFlight";
                    std::cout << IDX << test << NAME << name << "\n" << LINE << "\n";

                    Airline airline("STARLUX Airlines", "JX");
                    Airport mfm("Macau International Airport", "MFM", "Macau", 8);
                    Airport rmq("Taichung Ching-Chuan-Kang Airport", "RMQ",
                                    "Taichung", 8);
                    Flight flight("332", &mfm, &rmq, &airline, 110);

                    airline.addFlight(&flight);
                    airline.getFlightSeq().printFlights();
                } else if (test == 11) {
                    std::string name = "Todo 2.3 - Testing Airport::addArrivingFlight / Airport::addDepartingFlight";
                    std::cout << IDX << test << NAME << name << "\n" << LINE << "\n";

                    Airline airline("STARLUX Airlines", "JX");
                    Airport tpe("Taiwan Taoyuan International Airport", "TPE", "Taiepi", 8);
                    Airport cgk("Soekarno–Hatta International Airport", "CGK", "Jakarta", 7);
                    Flight flight("761", &tpe, &cgk, &airline, 320);

                    tpe.addDepartingFlight(&flight);
                    cgk.addArrivingFlight(&flight);

                    tpe.getDepartures().printFlights();
                    cgk.getArrivals().printFlights();
                } else if (test == 12) {
                    std::string name = "Todo 2.4 - Testing FlightSeq::searchFlightFromAirline";
                    std::cout << IDX << test << NAME << name << "\n" << LINE << "\n";

                    Airline airline("All Nippon Airways", "NH");
                    Airport hkg("Hong Kong International Airport", "HKG", "HKSAR", 8);
                    Airport hnd("Tokyo International Airport", "HND", "Tokyo", 9);
                    FlightSeq fs;
                    Flight flight = Flight("860", &hkg, &hnd, &airline, 265);
                    fs.addFlight(&flight);

                    Flight* temp = fs.searchFlightFromAirline("860");

                    std::cout << "Code" << '\t' << "Origin" << '\t'
                              << "Destination" << '\t' << "Duration" << '\t'
                              << "Airline\n";
                    temp->printFlight();
                } else if (test == 13) {
                    std::string name = "Todo 2.5 - Testing FlightManagementSystem::searchFlight";
                    std::cout << IDX << test << NAME << name << "\n" << LINE << "\n";

                    FlightManagementSystem fms;
                	fms.addNewAirline("All Nippon Airways", "NH");
                    fms.addNewAirport("Hong Kong International Airport", "HKG", "Hong Kong", 8);
                    fms.addNewAirport("Narita International Airport", "NRT", "Tokyo", 9);

                    Flight* flight = new Flight("812", fms.getAirport("HKG"), fms.getAirport("NRT"),
                            					fms.getAirline("NH"), 280);
                    fms.getAirline("NH")->addFlight(flight);
                    fms.getAirport("HKG")->addDepartingFlight(flight);
                    fms.getAirport("NRT")->addArrivingFlight(flight);

                    Flight* temp = fms.searchFlight("NH812");

                    std::cout << "Code" << '\t' << "Origin" << '\t'
                              << "Destination" << '\t' << "Duration" << '\t'
                              << "Airline\n";
                    temp->printFlight();
                } else if (test == 14) {
                    std::string name = "Todo 2.6 - Testing FlightManagementSystem::addNewFlight";
                    std::cout << IDX << test << NAME << name << "\n" << LINE << "\n";

                    FlightManagementSystem fms;
                    fms.addNewAirline("Hong Kong Express", "UO");
                    fms.addNewAirport("Hong Kong International Airport",
                                          "HKG", "Hong Kong", 8);
                    fms.addNewAirport("Chubu Centrair International Airport", "NGO", "Nagoya", 9);
                    fms.addNewFlight("690", "HKG", "NGO", "UO", 240);
                    fms.addNewFlight("690", "NGO", "HKG", "UO", 240);

                    Flight* temp = fms.searchFlight("UO690");

                    std::cout << "Code" << '\t' << "Origin" << '\t'
                              << "Destination" << '\t' << "Duration" << '\t'
                              << "Airline\n";
                    temp->printFlight();
                } else if (test == 15) {
                    std::string name = "Todo 2.7 - Testing FlightSeq::removeFlight";
                    std::cout << IDX << test << NAME << name << "\n" << LINE << "\n";

                    Airline airline("China Airlines", "CI");
                    Airport tpe("Taiwan Taoyuan International Airport", "TPE", "Taipei", 8);
                    Airport rmq("Taichung Ching-Chuan-Kang Airport", "RMQ", "Taichung", 8);
                    Airport khh("Kaohsiung Airport", "KHH", "Kaohsiung", 8);
                    
					FlightSeq fs;
                    Flight tpeToRmq("184", &tpe, &rmq, &airline, 60);
                    Flight rmqToKhh("241", &tpe, &khh, &airline, 60);
                    Flight khhToTpe("481", &khh, &rmq, &airline, 90);
                    fs.addFlight(&tpeToRmq);
                    fs.addFlight(&rmqToKhh);
                    fs.addFlight(&khhToTpe);

                    fs.removeFlight("CI241");
                    fs.printFlights();
                } else if (test == 16) {
                    std::string name = "Todo 2.8 - Testing Airline::removeFlight";
                    std::cout << IDX << test << NAME << name << "\n" << LINE << "\n";

                    Airline airline = Airline("China Airlines", "CI");
                    Airport tpe("Taiwan Taoyuan International Airport", "TPE", "Taipei", 8);
                    Airport rmq("Taichung Ching-Chuan-Kang Airport", "RMQ", "Taichung", 8);
                    Airport khh("Kaohsiung Airport", "KHH", "Kaohsiung", 8);
                    Flight tpeToRmq("184", &tpe, &rmq, &airline, 60);
                    Flight rmqToKhh("241", &tpe, &rmq, &airline, 60);
                    Flight khhToTpe("481", &khh, &rmq, &airline, 90);

                    airline.addFlight(&tpeToRmq);
                    airline.addFlight(&rmqToKhh);
                    airline.addFlight(&khhToTpe);

                    airline.removeFlight("CI184");
                    airline.getFlightSeq().printFlights();
                } else if (test == 17) {
                    std::string name = "Todo 2.9 - Testing Airport::removeDepartingFlight / Airport::removeArrivingFlight";
                    std::cout << IDX << test << NAME << name << "\n" << LINE << "\n";

                    Airline airline("China Airlines", "CI");
                    Airport tpe("Taiwan Taoyuan International Airport", "TPE", "Taipei", 8);
                    Airport rmq("Taichung Ching-Chuan-Kang Airport", "RMQ", "Taichung", 8);
                    Airport khh("Kaohsiung Airport", "KHH", "Kaohsiung", 8);

                    Flight tpeToRmq("184", &tpe, &rmq, &airline, 60);
                    Flight rmqToKhh("241", &rmq, &khh, &airline, 60);
                    Flight khhToTpe("481", &khh, &tpe, &airline, 90);

                    tpe.addDepartingFlight(&tpeToRmq);
                    rmq.addArrivingFlight(&tpeToRmq);
                    rmq.addDepartingFlight(&rmqToKhh);
                    khh.addArrivingFlight(&rmqToKhh);
                    khh.addDepartingFlight(&khhToTpe);
                	tpe.addArrivingFlight(&khhToTpe);

                    tpe.removeDepartingFlight("CI184");
                    rmq.removeArrivingFlight("CI241");

                    tpe.getDepartures().printFlights();
                    khh.getArrivals().printFlights();
                } else if (test == 18) {
                    std::string name = "Todo 2.10 - Testing FlightManagementSystem::deleteFlight";
                    std::cout << IDX << test << NAME << name << "\n" << LINE << "\n";

                    FlightManagementSystem fms;
                    fms.addNewAirline("China Airlines", "CI");
                    fms.addNewAirport("Taiwan Taoyuan International Airport", "TPE", "Taipei", 8);
                    fms.addNewAirport("Taichung Ching-Chuan-Kang Airport", "RMQ", "Taichung", 8);
                    fms.addNewAirport("Kaohsiung Airport", "KHH", "Kaohsiung", 8);
                    fms.addNewFlight("184", "TPE", "RMQ", "CI", 60);
                    fms.addNewFlight("241", "RMQ", "KHH", "CI", 60);
                    fms.addNewFlight("481", "KHH", "TPE", "CI", 90);
                    // fms.getAirline("CI")->getFlightSeq().printFlights();

                    fms.deleteFlight("CI481");
                    fms.getAirline("CI")->getFlightSeq().printFlights();
                } else if (test == 19) {
                    std::string name = "Todo 2.11 - Testing FlightSeq copy constructor";
                    std::cout << IDX << test << NAME << name << "\n" << LINE << "\n";

                    Airline airline("Korean Air", "KE");
                    Airport icn("Incheon International Airport", "ICN", "Seoul", 9);
                    Airport pus("Gimhae International Airport", "PUS", "Busan", 9);
                    Airport cju("Jeju International Airport", "CJU", "Jeju", 9);
                    FlightSeq fs;
                    Flight icnToPus("812", &icn, &pus, &airline, 60);
                    Flight pusToCju("894", &pus, &cju, &airline, 60);
                    Flight cjuToIcn("314", &cju, &icn, &airline, 75);
                    fs.addFlight(&icnToPus);
                    fs.addFlight(&pusToCju);
                    fs.addFlight(&cjuToIcn);

                    FlightSeq fs2(fs);
                    fs2.printFlights();
                } else if (test == 20) {
                    std::string name = "Todo 3.1 - Testing ScheduledFlightSeq::insertScheduledFlight";
                    std::cout << IDX << test << NAME << name << "\n" << LINE << "\n";

                    Airline airline("Air France", "AF");
                    Airport cdg("Paris Charles de Gaulle Roissy Airport", "CDG", "Paris", 1);
                    Airport yyz("Toronto Pearson International Airport", "YYZ", "Toronto", -5);

                    ScheduledFlightSeq sfs;
                    Flight flight = Flight("356", &cdg, &yyz, &airline, 490);
                    ScheduledFlight sf(&flight, DateTime(8, 1, 13, 40), 11494);

                    sfs.addScheduledFlight(&sf);
                    sfs.printScheduledFlights();
                } else if (test == 21) {
					std::string name = "Todo 3.2 - Testing FlightManagementSystem::scheduleNewFlight";
					std::cout << IDX << test << NAME << name << "\n" << LINE << "\n";

                    FlightManagementSystem fms;
                    fms.addNewAirline("Air France", "AF");
                    fms.addNewAirport("Paris Charles de Gaulle Roissy Airport", "CDG", "Paris", 1);
                    fms.addNewAirport("Toronto Pearson International Airport", "YYZ", "Toronto", -5);
                    fms.addNewFlight("356", "CDG", "YYZ", "AF", 490);
                    fms.scheduleNewFlight("AF356", DateTime(8, 1, 13, 40), 11494);
                    fms.searchFlight("AF356")->getScheduledFlightSeq().printScheduledFlights();
                } else if (test == 22) {
                    std::string name = "Todo 3.3 - Testing ScheduledFlightSeq::deleteScheduledFlight";
                    std::cout << IDX << test << NAME << name << "\n" << LINE << "\n";

                    Airline* airline = new Airline("Cathay Pacific", "CX");
                    Airport hkg("Hong Kong International Airport", "HKG", "Hong Kong", 8);
                    Airport dxb("Dubai International Airport", "DXB", "Dubai", 4);

                    ScheduledFlightSeq sfs;
                    Flight flight("356", &hkg, &dxb, airline, 500);
                    ScheduledFlight* sf = new ScheduledFlight(&flight, DateTime(8, 20, 17, 15), 3348);

                    sfs.addScheduledFlight(sf);
                    sfs.deleteScheduledFlight(DateTime(8, 20, 17, 15));
                    sfs.printScheduledFlights();
						
					delete airline;
                } else if (test == 23) {
                    std::string name = "Todo 3.4 - Testing FlightManagementSystem::deleteScheduledFlight";
                    std::cout << IDX << test << NAME << name << "\n" << LINE << "\n";

                    FlightManagementSystem fms;
						
					fms.addNewAirline("Cathay Pacific", "CX");
                    fms.addNewAirport("Hong Kong International Airport", "HKG", "Hong Kong", 8);
                    fms.addNewAirport("Dubai International Airport", "DXB", "Dubai", 4);

                    fms.addNewFlight("356", "HKG", "DXB", "CX", 500);

                    fms.scheduleNewFlight("CX356", DateTime(8, 20, 17, 15), 3348);
                    fms.scheduleNewFlight("CX356", DateTime(8, 21, 17, 15), 3412);
                    fms.scheduleNewFlight("CX356", DateTime(8, 22, 17, 15), 3154);
                    fms.scheduleNewFlight("CX356", DateTime(8, 23, 17, 15), 3341);
                    fms.scheduleNewFlight("CX356", DateTime(8, 24, 17, 15), 3412);
                    fms.scheduleNewFlight("CX356", DateTime(8, 25, 17, 15), 3319);
                    fms.scheduleNewFlight("CX356", DateTime(8, 26, 17, 15), 3350);
                    fms.scheduleNewFlight("CX356", DateTime(8, 27, 17, 15), 3410);
                    fms.scheduleNewFlight("CX356", DateTime(8, 28, 17, 15), 3212);

					fms.deleteScheduledFlight("CX356", DateTime(8, 28, 17, 15));
					fms.getAirline(0)->getFlightSeq().searchFlightFromAirline("356")->getScheduledFlightSeq().printScheduledFlights();

                } else if (test == 24) {
					std::string name = "Todo 3.5 - Testing ScheduledFlightSeq::getAtIndex";
                    std::cout << IDX << test << NAME << name << "\n" << LINE << "\n";

                    FlightManagementSystem fms;

                    fms.addNewAirline("Cathay Pacific", "CX");
                    fms.addNewAirport("Hong Kong International Airport", "HKG", "Hong Kong", 8);
                    fms.addNewAirport("Dubai International Airport", "DXB", "Dubai", 4);

                    fms.addNewFlight("356", "HKG", "DXB", "CX", 500);

                    fms.scheduleNewFlight("CX356", DateTime(8, 20, 17, 15), 3348);
                    fms.scheduleNewFlight("CX356", DateTime(8, 21, 17, 15), 3412);
                    fms.scheduleNewFlight("CX356", DateTime(8, 22, 17, 15), 3154);
                    fms.scheduleNewFlight("CX356", DateTime(8, 23, 17, 15), 3341);
                    fms.scheduleNewFlight("CX356", DateTime(8, 24, 17, 15), 3412);
                    fms.scheduleNewFlight("CX356", DateTime(8, 25, 17, 15), 3319);
                    fms.scheduleNewFlight("CX356", DateTime(8, 26, 17, 15), 3350);
                    fms.scheduleNewFlight("CX356", DateTime(8, 27, 17, 15), 3410);
                    fms.scheduleNewFlight("CX356", DateTime(8, 28, 17, 15), 3212);

                    fms.searchFlight("CX356")->getScheduledFlightSeq().getAtIndex(6)->printScheduledFlight();
                } else if (test == 25) {
                    std::string name = "Todo 3.6 - Testing ScheduledFlightSeq copy constructor";
                    std::cout << IDX << test << NAME << name << "\n" << LINE << "\n";

                    Airline airline("Air France", "AF");
                    Airport cdg("Paris Charles de Gaulle Roissy Airport", "CDG", "Paris", 1);
                    Airport yyz("Toronto Pearson International Airport", "YYZ", "Toronto", -5);

                    ScheduledFlightSeq sfs1;
                    Flight flight("356", &cdg, &yyz, &airline, 490);
                    ScheduledFlight sf = ScheduledFlight(&flight, DateTime(8, 1, 13, 40), 11494);

                    sfs1.addScheduledFlight(&sf);

                    ScheduledFlightSeq sfs2(sfs1);
                    sfs2.printScheduledFlights();
                } else if (test == 26) {
                    std::string name = "Todo 4.1 - Testing FlightSeq::filterByDestination";
                    std::cout << IDX << test << NAME << name << "\n" << LINE << "\n";

                    Airline airline("Jet2", "LS");
                    Airport lhr("Heathrow Airport", "LHR", "London", 1);
                    Airport sfo("San Francisco International Airport", "SFO", "San Francisco", -7);
                    Airport iad("Washington Dulles International Airport", "IAD", "Washington", -4);
                    Airport bos("Boston Logan International Airport", "BOS", "Boston", -4);
                    Flight lhrToSfo("287", &lhr, &sfo, &airline, 670);
                    Flight lhrToIad("554", &lhr, &iad, &airline, 160);
                    Flight lhrToBos("217", &lhr, &bos, &airline, 490);
                    
					FlightSeq fs;
                    fs.addFlight(&lhrToSfo);
                    fs.addFlight(&lhrToIad);
                    fs.addFlight(&lhrToBos);

                    FlightSeq* fs2SF = fs.filterByDestination(&sfo);
                    fs2SF->printFlights();
                    delete fs2SF;

                } else if (test == 27) {
                    std::string name = "Todo 4.2 - Testing ScheduledFlightSeq::mergeSeq";
                    std::cout << IDX << test << NAME << name << "\n" << LINE << "\n";

                    Airline airline("British Airways", "BA");
                    Airport lhr("Heathrow Airport", "LHR", "London", 1);
                    Airport iad("San Francisco International Airport", "SFO", "San Francisco", -7);
                    Airport bos("Boston Logan International Airport", "BOS", "Boston", -4);
                    Flight lhrToSfo("287", &lhr, &iad, &airline, 670);
                    Flight lhrToBos("217", &lhr, &bos, &airline, 490);

                    ScheduledFlight sf1 = ScheduledFlight(&lhrToSfo, DateTime(8, 1, 12, 50), 12553);
                    ScheduledFlight sf2 = ScheduledFlight(&lhrToBos, DateTime(8, 1, 8, 55), 13103);

                    ScheduledFlightSeq sfs1;
                    ScheduledFlightSeq sfs2;

                    sfs1.addScheduledFlight(&sf1);
                    sfs2.addScheduledFlight(&sf2);
                    sfs1.mergeSeq(&sfs2);

                    sfs1.printScheduledFlights();
                } else if (test == 28) {
                    std::string name = "Todo 4.3 - Testing ScheduledFlightSeq::getScheduledFlightsBetween";
					std::cout << IDX << test << NAME << name << "\n" << LINE << "\n";

                    FlightManagementSystem fms;
                    fms.addNewAirline("Korean Air", "KE");
                    fms.addNewAirport("Hong Kong International Airport", "HKG", "Hong Kong", 8);
                    fms.addNewAirport("Incheon International Airport", "ICN", "Seoul", 9);
                    fms.addNewFlight("173", "ICN", "HKG", "KE", 235);
                    fms.scheduleNewFlight("KE173", DateTime(9, 3, 7, 45), 1773);
                    fms.scheduleNewFlight("KE173", DateTime(9, 4, 7, 45), 1773);
                    fms.scheduleNewFlight("KE173", DateTime(9, 5, 7, 45), 1773);
                    fms.scheduleNewFlight("KE173", DateTime(9, 6, 7, 45), 1773);

                    ScheduledFlightSeq* result = fms.searchFlight("KE173")->getScheduledFlightSeq()
						.getScheduledFlightsBetween(DateTime(9, 4, 0, 0), DateTime(9, 5, 23, 59));

                    result->printScheduledFlights();

                    delete result;

                } else if (test == 29) {
                    std::string name = "Todo 4.4- Testing FlightSeq::getScheduledFlightsBetween";
                    std::cout << IDX << test << NAME << name << "\n" << LINE << "\n";

                    FlightManagementSystem fms;
                    fms.addNewAirline("Korean Air", "KE");
                    fms.addNewAirline("Hong Kong Express", "UO");
                    fms.addNewAirport("Hong Kong International Airport", "HKG", "Hong Kong", 8);
                    fms.addNewAirport("Incheon International Airport", "ICN", "Seoul", 9);
                    fms.addNewFlight("173", "ICN", "HKG", "KE", 235);
                    fms.addNewFlight("619", "ICN", "HKG", "UO", 230);
                    fms.scheduleNewFlight("KE173", DateTime(9, 3, 7, 45), 1773);
                    fms.scheduleNewFlight("KE173", DateTime(9, 4, 7, 45), 1773);
                    fms.scheduleNewFlight("KE173", DateTime(9, 5, 7, 45), 1773);
                    fms.scheduleNewFlight("KE173", DateTime(9, 6, 7, 45), 1773);
                    fms.scheduleNewFlight("UO619", DateTime(9, 3, 12, 45), 466);
                    fms.scheduleNewFlight("UO619", DateTime(9, 4, 12, 45), 466);
                    fms.scheduleNewFlight("UO619", DateTime(9, 5, 12, 45), 466);
                    fms.scheduleNewFlight("UO619", DateTime(9, 6, 12, 45), 466);

                    ScheduledFlightSeq* result = fms.getAirport("ICN")->getDepartures()
						.getScheduledFlightsBetween(DateTime(9, 4, 0, 0), DateTime(9, 5, 23, 59));

                    result->printScheduledFlights();

                    delete result;

                } else if (test == 30) {
					std::string name = "Todo 4.5 - Testing FlightManagementSystem::searchFlights";
                    std::cout << IDX << test << NAME << name << "\n" << LINE << "\n";

                    FlightManagementSystem fms;
                    fms.addNewAirline("Korean Air", "KE");
                    fms.addNewAirline("Hong Kong Express", "UO");
                    fms.addNewAirport("Hong Kong International Airport", "HKG", "Hong Kong", 8);
                    fms.addNewAirport("Incheon International Airport", "ICN", "Seoul", 9);
                    fms.addNewFlight("173", "ICN", "HKG", "KE", 235);
                    fms.addNewFlight("619", "ICN", "HKG", "UO", 230);
                    fms.scheduleNewFlight("KE173", DateTime(8, 3, 7, 45), 1773);
                    fms.scheduleNewFlight("KE173", DateTime(8, 4, 7, 45), 1773);
                    fms.scheduleNewFlight("KE173", DateTime(8, 5, 7, 45), 1773);
                    fms.scheduleNewFlight("KE173", DateTime(8, 6, 7, 45), 1773);
                    fms.scheduleNewFlight("UO619", DateTime(8, 3, 12, 45), 466);
                    fms.scheduleNewFlight("UO619", DateTime(8, 4, 12, 45), 466);
                    fms.scheduleNewFlight("UO619", DateTime(8, 5, 12, 45), 466);
                    fms.scheduleNewFlight("UO619", DateTime(8, 6, 12, 45), 466);

                    ScheduledFlightSeq* result = fms.searchFlights(nullptr, fms.getAirport("HKG"), fms.getAirport("ICN"));

                    result->printScheduledFlights();

					delete result;
                } else if (test == 31) {
                    std::string name = "Todo 4.6 - Testing ScheduledFlightSeq::sortByEtd / ScheduledFlightSeq::sortByPrice";
                    std::cout << IDX << test << NAME << name << "\n" << LINE << "\n";

                    FlightManagementSystem fms;

                    fms.addNewAirline("China Southern Airlines", "CZ");
                    fms.addNewAirport("Zhuhai Jinwan Airport", "ZUH", "Zhuhai", 8);
                    fms.addNewAirport("Sanya Phoenix International Airport", "SYX", "Sanya", 8);
                    fms.addNewFlight("670", "ZUH", "SYX", "CZ", 85);
                    fms.scheduleNewFlight("CZ670", DateTime(8, 27, 11, 10), 2077);
                    fms.scheduleNewFlight("CZ670", DateTime(8, 28, 11, 10), 2154);
                    fms.scheduleNewFlight("CZ670", DateTime(8, 29, 11, 10), 1999);
                    fms.scheduleNewFlight("CZ670", DateTime(8, 30, 11, 10), 2018);
                    fms.scheduleNewFlight("CZ670", DateTime(8, 31, 11, 10), 2315);
                    fms.scheduleNewFlight("CZ670", DateTime(9, 1, 11, 10), 2146);
                    fms.scheduleNewFlight("CZ670", DateTime(9, 2, 11, 10), 2025);

                    ScheduledFlightSeq sfs = fms.searchFlight("CZ670")->getScheduledFlightSeq();
            		
					sfs.sortByEtd();
					sfs.printScheduledFlights();

					sfs.sortByPrice();
					sfs.printScheduledFlights();

                } else if (test == 32) {
					std::string name = "Todo 4.7 - Testing ScheduledFlightSeq::reverse";
                    std::cout << IDX << test << NAME << name << "\n" << LINE << "\n";

                    FlightManagementSystem fms;

                    fms.addNewAirline("China Southern Airlines", "CZ");
                    fms.addNewAirport("Zhuhai Jinwan Airport", "ZUH", "Zhuhai", 8);
                    fms.addNewAirport("Sanya Phoenix International Airport", "SYX", "Sanya", 8);
                    fms.addNewFlight("670", "ZUH", "SYX", "CZ", 85);
                    fms.scheduleNewFlight("CZ670", DateTime(8, 27, 11, 10), 2077);
                    fms.scheduleNewFlight("CZ670", DateTime(8, 28, 11, 10), 2154);
                    fms.scheduleNewFlight("CZ670", DateTime(8, 29, 11, 10), 1999);
                    fms.scheduleNewFlight("CZ670", DateTime(8, 30, 11, 10), 2018);
                    fms.scheduleNewFlight("CZ670", DateTime(8, 31, 11, 10), 2315);
                    fms.scheduleNewFlight("CZ670", DateTime(9, 1, 11, 10), 2146);
                    fms.scheduleNewFlight("CZ670", DateTime(9, 2, 11, 10), 2025);

                    ScheduledFlightSeq sfs = fms.searchFlight("CZ670")->getScheduledFlightSeq();
                    sfs.reverse();

                    sfs.printScheduledFlights();
                } else if (test == 33) {
					std::string name = "Todo 4.8 - Testing FlightManagementSystem::purchase";
                    std::cout << IDX << test << NAME << name << "\n" << LINE << "\n";

                    FlightManagementSystem fms;

                    fms.addNewAirline("Cathay Pacific", "CX");
                    fms.addNewAirport("Hong Kong International Airport", "HKG", "HKSAR", 8);
                    fms.addNewAirport("Dubai International Airport", "DXB", "Dubai", 4);
                    fms.addNewFlight("356", "HKG", "DXB", "CX", 500);
                    fms.scheduleNewFlight("CX356", DateTime(8, 20, 17, 15), 3348);

                    ScheduledFlightSeq* sfs = new ScheduledFlightSeq();
                    sfs->addScheduledFlight(fms.searchFlight("CX356")->getScheduledFlightSeq().getAtIndex(0));
                    fms.purchase(sfs);
					std::cout << "Successfully purchased flight.\n";
                } else if (test == 34) {
                    std::string name = "Todo 4.9 - Testing FlightManagementSystem::getPurchaseAt";
                    std::cout << IDX << test << NAME << name << "\n" << LINE << "\n";

                    FlightManagementSystem fms;

                    fms.addNewAirline("Cathay Pacific", "CX");
                    fms.addNewAirport("Hong Kong International Airport", "HKG", "HKSAR", 8);
                    fms.addNewAirport("Dubai International Airport", "DXB", "Dubai", 4);
                    fms.addNewFlight("356", "HKG", "DXB", "CX", 500);
                    fms.scheduleNewFlight("CX356", DateTime(8, 20, 17, 15), 3348);

                    ScheduledFlightSeq* sfs = new ScheduledFlightSeq();
                    sfs->addScheduledFlight(fms.searchFlight("CX356")->getScheduledFlightSeq().getAtIndex(0));
                    fms.purchase(sfs);

                    fms.getPurchaseAt(0)->printScheduledFlights();
                } else if (test == 35) {
                    std::string name = "Todo 5 - Testing All destructors";
                    std::cout << IDX << test << NAME << name << "\n" << LINE << "\n";

                    FlightManagementSystem fms;
                    fms.addNewAirline("Flybondi", "FO");
                    fms.addNewAirport("Rio de Janeiro/Galeão–Antonio Carlos Jobim International Airport", "GIG", "Rio de Janeiro", -3);
                    fms.addNewAirport("Ministro Pistarini International Airport", "EZE", "Buenos Aires", -3);
                    fms.addNewFlight("590", "GIG", "EZE", "FO", 105);
                    fms.scheduleNewFlight("FO590", DateTime(8, 28, 14, 30), 2008);
                }
}
