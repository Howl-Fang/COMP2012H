#include <iostream>
#include "deque.h"

void handle_input(int in, Deque<std::string>& room_deque, Deque<int>& checking_deque) {
	if (in == 1) {
		std::cout << "There are " << room_deque.get_size() << " office hour bookings.\n";
		room_deque.print();
		std::cout << "\n";
	} else if (in == 2) {
		std::cout << "There are " << checking_deque.get_size() << " exam paper check booking.\n";
		checking_deque.print();
		std::cout << "\n";
	} else if (in == 3) {
		std::cout << "Please enter your name for booking an office hour timeslot: ";
		std::string name;
		std::cin >> name;
		room_deque.push_back(name);
		std::cout << "Your office hour booking has been added!\n";
	} else if (in == 4) {
		std::cout << "Please enter your seat number for booking an exam paper check: ";
		int seat_number;
		std::cin >> seat_number;
		checking_deque.push_back(seat_number);
	} else if (in == 5) {
		std::cout << "Processing an office hour booking from the front.\n";
		try {
			std::string cur_name = room_deque.pop_front();
			std::cout << "Meeting with " << cur_name << ".\n";
		} catch(std::out_of_range& ex) {
			std::cout << "No more students in the queue :(\n";
		}
	} else if (in == 6) {
		std::cout << "Processing an office hour booking from the back.\n";
		try {
			std::string cur_name = room_deque.pop_back();
			std::cout << "Meeting with " << cur_name << ".\n";
		} catch(std::out_of_range& ex) {
			std::cout << "No more students in the queue :(\n";
		}
	} else if (in == 7) {
		std::cout << "Processing a paper checking request from the front.\n";
		try {
			int cur_seat = checking_deque.pop_front();
			std::cout << "Checking paper with student in seat " << cur_seat << ".\n";
		} catch (std::out_of_range& ex) {
			std::cout << "No more seat numbers in the queue.\n";
		}
	} else if (in == 8) {
		std::cout << "Processing a paper checking request from the back.\n";
		try {
			int cur_seat = checking_deque.pop_back();
			std::cout << "Checking paper with student in seat " << cur_seat << ".\n";
		} catch (std::out_of_range& ex) {
			std::cout << "No more seat numbers in the queue.\n";
		}
	} else if (in != 0) {
		std::cout << "Invalid input. Please try again.\n";
	}
	std::cout << "\n";
}

int main() {
	Deque<std::string> room_deque;
	Deque<int> checking_deque;
	int input = -1;
	do {
		std::cout << "Welcome to the office hour and exam paper check booking system!\n";
		std::cout << "0 - Exit\n";
		std::cout << "1 - Print the office hour queue\n";
		std::cout << "2 - Print the exam paper check queue\n";
		std::cout << "3 - Add an office hour booking\n";
		std::cout << "4 - Add an exam paper check booking\n";
		std::cout << "5 - Process an office hour booking from the front\n";
		std::cout << "6 - Process an office hour check booking from the back\n";
		std::cout << "7 - Process an exam paper check booking from the front\n";
		std::cout << "8 - Process an exam paper check booking from the back\n";
		std::cout << ">> ";
		std::cin >> input;
		handle_input(input, room_deque, checking_deque);
	} while (input != 0);
	return 0;
}
