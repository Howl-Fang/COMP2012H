#include <iostream>
#include <cstring>
#include "booking.h"

char* room_schedule[12];

void index_to_time(char* array, int index) {
	switch (index) {
		case 0: strcpy(array, "8 a.m."); break;
		case 1: strcpy(array, "9 a.m."); break;
		case 2: strcpy(array, "10 a.m."); break;
		case 3: strcpy(array, "11 a.m."); break;
		case 4: strcpy(array,  "12 p.m."); break;
		case 5: strcpy(array,  "1 p.m."); break;
		case 6: strcpy(array,  "2 p.m."); break;
		case 7: strcpy(array,  "3 p.m."); break;
		case 8: strcpy(array,  "4 p.m."); break;
		case 9: strcpy(array, "5 p.m."); break;
		case 10: strcpy(array, "6 p.m."); break;
		case 11: strcpy(array, "7 p.m."); break;
		default: std::cout << "Impossible: index < 0 || index > 11?";
	}
}

void print_booking_status(int index) {
	if (room_schedule[index] == nullptr) {
		std::cout << ", available.\n";
	} else {
		std::cout << ", booked by " << room_schedule[index] << ".\n";
	}
}

void print_timeslot_indices(bool print_names) {
	for (int i = 0; i < 4; i++) {
		std::cout << i << " - " << i + 8 << " a.m."; 
		if (print_names) {
			print_booking_status(i);
		} else {
			std::cout << "\n";
		}
	}
	std::cout << "4 - 12 p.m.";
	if (print_names) {
		print_booking_status(4);
	} else {
		std::cout << "\n";
	}
	for (int i = 1; i < 8; i++) {
		std::cout << i + 4 << " - " << i << " p.m.";
		if (print_names) {
			print_booking_status(i + 4);
		} else {
			std::cout << "\n";
		}
	}
}



void handle_selection(int selection) {
	if (selection == 0) {
		return;
	} else if (selection == 1) {
		std::cout << "The current schedule is:\n";
		print_timeslot_indices(true);
		std::cout << "\n";
	} else if (selection == 2) {
		std::cout << "The index to timeslot map is as follows:\n";
		print_timeslot_indices(false);
		std::cout << "Please enter an index to check: ";
		int index;
		std::cin >> index;
		
		if (can_book(index)) {
			std::cout << "You can book this room at this timeslot!\n";
		} else {
			std::cout << "The room has already been booked by " << room_schedule[index] << " at this timeslot.\n";
		}
		std::cout << "\n";
	} else if (selection == 3) {
		std::cout << "The index to timeslot map is as follows:\n";
		print_timeslot_indices(false);
		std::cout << "Please enter an index to book: ";
		int index;
		std::cin >> index;
		std::cout << "Please enter your name (without spaces, and with 20 characters max): ";
		char name[20];
		std::cin >> name;
		
		if (add_booking(index, name)) {
			std::cout << "You have successfully made a booking!\n";
		} else {
			std::cout << "Sorry, the timeslot has already been taken or is invalid.\n";
		}
		std::cout << "\n";
	} else if (selection == 4) {
		std::cout << "The index to timeslot map is as follows:\n";
		print_timeslot_indices(false);
		std::cout << "Please enter an index to delete: ";
		int index;
		std::cin >> index;

		delete_booking(index);
		std::cout << "Deleted the booking at the given index.\n";
		std::cout << "\n";
	} else if (selection == 5) {
		std::cout << "The index to timeslot map is as follows:\n";
		print_timeslot_indices(false);
		std::cout << "Please enter all the indices to exclude from your suggestion one at a time.\nEnter -1 when you are done: ";
		
		int num_excl = 0, in = 0;
		int excl[NUM_TIMESLOTS];
		while (in != -1) {
			std::cin >> in;

			bool is_valid = true;
			for (int i = 0; i < num_excl; i++) {
				if (excl[i] == in) {
					is_valid = false;
					break;
				}
			}
			if (!is_valid) {
				std::cout << "This index has already been excluded from your search!\n";
			} else {
				excl[num_excl] = in;
				num_excl++;
			}
		}
		int suggested = suggest_timeslot(excl, num_excl);
		if (suggested == -1) {
			std::cout << "There are no available timeslots for today.\n";
		} else {
			char output[8];
			index_to_time(output, suggested);
			std::cout << "Your suggested timeslot is " << output << "!\n";
		}
		std::cout << "\n";
	} else {
		std::cout << "Invalid selection! Please try again.\n";
		std::cout << "\n";
	}
}

int main() {
	init_schedule();
	int selection = -1;
	while (selection != 0) {
		std::cout << "Welcome to the room booking system of Room 3543!\n";
		std::cout << "Please make a selection:\n";
		std::cout << "0 - Exit\n";
		std::cout << "1 - Print the current schedule\n";
		std::cout << "2 - Check the availability of the room\n";
		std::cout << "3 - Make a booking\n";
		std::cout << "4 - Delete a booking\n";
		std::cout << "5 - Suggest a timeslot\n";
		std::cout << ">> ";
		std::cin >> selection;
		handle_selection(selection);
	}
	delete_schedule();
	return 0;
}
