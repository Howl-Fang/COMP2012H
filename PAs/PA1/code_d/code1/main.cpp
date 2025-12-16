#include <iostream>

#include "utils.h"
#include "date_time.h"
#include "duration.h"

const int MAX_STRLEN = 1000;

void print_menu() {
	std::cout << "\n"
			  << "Welcome to the testing menu of the date-time library!\n"
			  << "0  - Exit\n"
			  << "1  - Test bool is_leap(int)\n"
			  << "2  - Test int get_strlen(const char*)\n"
			  << "3  - Test char* concat(const char*, const char*)\n"
			  << "4  - Test char* to_date(int, int, int)\n"
			  << "5  - Test char* to_time(int, int int)\n"
			  << "6  - Test char* to_datetime(const char*, const char*)\n"
			  << "7  - Test void split_date_time(const char*, char*&, char*&)\n"
			  << "8  - Test int compare_date(const char*, const char*)\n"
			  << "9  - Test int compare_time(const char*, const char*)\n"
			  << "10 - Test int compare_datetime(const char*, const char*)\n"
			  << "11 - Test char* to_duration(int, int, int, int, int, int)\n"
			  << "12 - Test bool is_zero(const char*)\n"
			  << "13 - Test char* get_duration_between(const char*, const char*)\n"
			  << "14 - Test char* add_duration_to(const char*, const char*)\n"
			  << "15 - Test char* subtract_duration_from(const char*, const char*)\n"
			  << "16 - Test char* simplify_duration(const char*)\n"
			  << "17 - Test char* multiply_duration(const char*, int)\n"
			  << "18 - Test char** generate_duration_seq(const char*, const char*, int)\n"
			  << "> ";
}

void handle_selection(int select) {
	if (select == 1) {
		int year;
		std::cout << "Please input the year to check: ";
		std::cin >> year;
		bool leap = is_leap(year);
		
		std::cout << "Year " << year << (leap ? " is" : " is not") << " a leap year.\n";
	} else if (select == 2) {
		char str[MAX_STRLEN];
		std::cout << "Please input the string (max 999 characters): ";
		std::cin.ignore(MAX_STRLEN, '\n');
		std::cin.getline(str, MAX_STRLEN, '\n');
		
		std::cout << "The string length is: " << get_strlen(str) << "\n";
	} else if (select == 3) {
		char one[MAX_STRLEN], two[MAX_STRLEN];
		std::cout << "Please input the first string to concatenate (max 999 characters): ";
		std::cin.ignore(MAX_STRLEN, '\n');
		std::cin.getline(one, MAX_STRLEN, '\n');
		std::cout << "Please input the second string to concatenate (max 999 characters): ";
		std::cin.getline(two, MAX_STRLEN, '\n');

		char* joined = concat(one, two);
		std::cout << "The joined string is " << joined << "\n";
		delete[] joined;
	} else if (select == 4) {
		int year, month, day;
		std::cout << "Enter the year of the date: ";
		std::cin >> year;
		std::cout << "Enter the month of the date: ";
		std::cin >> month;
		std::cout << "Enter the day of the date: ";
		std::cin >> day;

		char* date_string = to_date(year, month, day);
		if (date_string == nullptr) {
			std::cout << "The date is invalid.\n";
		} else {
			std::cout << "The date string is: " << date_string << "\n";
		}
		delete[] date_string;
	} else if (select == 5) {
		int hour, minute, second;
		std::cout << "Enter the hour of the time: ";
		std::cin >> hour;
		std::cout << "Enter the minute of the time: ";
		std::cin >> minute;
		std::cout << "Enter the second of the time: ";
		std::cin >> second;

		char* time_string = to_time(hour, minute, second);
		if (time_string == nullptr) {
			std::cout << "The time is invalid.\n";
		} else {
			std::cout << "The time string is: " << time_string << "\n";
		}
		delete[] time_string;
	} else if (select == 6) {
		char date[MAX_STRLEN], time[MAX_STRLEN];
		std::cout << "Enter the formatted date string: ";
		std::cin >> date;
		std::cout << "Enter the formatted time string: ";
		std::cin >> time;

		char* dt = to_datetime(date, time);
		std::cout << "The datetime string is: " << dt << "\n";
		delete[] dt;
	} else if (select == 7) {
		char dt[MAX_STRLEN];
		char* date;
		char* time;
		std::cout << "Enter the formatted datetime string: ";
		std::cin >> dt;

		split_date_time(dt, date, time);
		std::cout << "The date component is: " << date << "\n";
		std::cout << "The time component is: " << time << "\n";
		delete[] date;
		delete[] time;
	} else if (select == 8) {
		char one[MAX_STRLEN], two[MAX_STRLEN];
		std::cout << "Enter the first date to compare: ";
		std::cin >> one;
		std::cout << "Enter the second date to compare: ";
		std::cin >> two;

		int result = compare_date(one, two);
		if (result < 0) {
			std::cout << "The first date is chronologically before the second date.\n";
		} else if (result > 0) {
			std::cout << "The first date is chronologically after the second date.\n";
		} else {
			std::cout << "Both dates are the same.\n";
		}
	} else if (select == 9) {
		char one[MAX_STRLEN], two[MAX_STRLEN];
		std::cout << "Enter the first time to compare: ";
		std::cin >> one;
		std::cout << "Enter the second time to compare: ";
		std::cin >> two;

		int result = compare_time(one, two);
		if (result < 0) {
			std::cout << "The first time is chronologically before the second time.\n";
		} else if (result > 0) {
			std::cout << "The first time is chronologically after the second time.\n";
		} else {
			std::cout << "Both times are the same.\n";
		}
	} else if (select == 10) {
		char one[MAX_STRLEN], two[MAX_STRLEN];
		std::cout << "Enter the first datetime to compare: ";
		std::cin >> one;
		std::cout << "Enter the second datetime to compare: ";
		std::cin >> two;

		int result = compare_datetime(one, two);
		if (result < 0) {
			std::cout << "The first datetime is chronologically before the second datetime.\n";
		} else if (result > 0) {
			std::cout << "The first datetime is chronologically after the second datetime.\n";
		} else {
			std::cout << "Both datetimes are the same.\n";
		}
	} else if (select == 11) {
		int year, month, day, hour, minute, second;
		std::cout << "Enter the year component of this duration: ";
		std::cin >> year;
		std::cout << "Enter the month component of this duration: ";
		std::cin >> month;
		std::cout << "Enter the day component of this duration: ";
		std::cin >> day;
		std::cout << "Enter the hour component of this duration: ";
		std::cin >> hour;
		std::cout << "Enter the minute component of this duration: ";
		std::cin >> minute;
		std::cout << "Enter the second component of this duration: ";
		std::cin >> second;
		
		char* duration = to_duration(year, month, day, hour, minute, second);
		std::cout << "The duration string is: " << duration << "\n";
		delete[] duration;
	} else if (select == 12) {
		char duration[MAX_STRLEN];
		std::cout << "Please enter the duration to check: ";
		std::cin >> duration;

		std::cout << "The duration " << (is_zero(duration) ? "is" : "is not") << " zero.";
	} else if (select == 13) {
		char one[MAX_STRLEN], two[MAX_STRLEN];
		std::cout << "Please enter the first date: ";
		std::cin >> one;
		std::cout << "Please enter the second date: ";
		std::cin >> two;
	
		char* duration = get_duration_between(one, two);
		std::cout << "The duration between " << one << " and " << two << " is: " << duration << "\n";
		delete[] duration;
	} else if (select == 14) {
		char dt[MAX_STRLEN], duration[MAX_STRLEN];
		std::cout << "Please enter the datetime to add to: ";
		std::cin >> dt;
		std::cout << "Please enter the duration to add: ";
		std::cin >> duration;

		char* added = add_duration_to(dt, duration);
		std::cout << "The result of adding " << duration << " to " << dt << " is: " << added << "\n";
		delete[] added;
	} else if (select == 15) {
		char dt[MAX_STRLEN], duration[MAX_STRLEN];
		std::cout << "Please enter the datetime to subtract from: ";
		std::cin >> dt;
		std::cout << "Please enter the duration to subtract: ";
		std::cin >> duration;

		char* difference = subtract_duration_from(dt, duration);
		std::cout << "The result of subtracting " << duration << " from " << dt << " is: " << difference << "\n";
		delete[] difference;
	} else if (select == 16) {
		char duration[MAX_STRLEN];
		std::cout << "Please enter the duration to simplify: ";
		std::cin >> duration;

		char* simplified = simplify_duration(duration);
		std::cout << "The simplified duration is: " << simplified << "\n";
		delete[] simplified;
	} else if (select == 17) {
		char duration[MAX_STRLEN];
		int factor;
		std::cout << "Please enter the duration to multiply: ";
		std::cin >> duration;
		std::cout << "Please enter the factor to multiply the duration with: ";
		std::cin >> factor;

		char* product = multiply_duration(duration, factor);
		std::cout << "The result of multiplying " << duration << " with factor " << factor << " is " << product << "\n";
		delete[] product;
	} else if (select == 18) {
		char init_dt[MAX_STRLEN], step[MAX_STRLEN];
		int size;
		std::cout << "Please enter the initial datetime of the sequence: ";
		std::cin >> init_dt;
		std::cout << "Please enter the step duration between each element of the sequence: ";
		std::cin >> step;
		std::cout << "Please enter the number of elements to generate: ";
		std::cin >> size;

		char** seq = generate_duration_seq(init_dt, step, size);
		for (int i = 0; i < size; i++) {
			std::cout << "The value of the element at position " << i << " is " << *(seq + i) << "\n";
		}
		for (int i = 0; i < size; i++) {
			delete[] *(seq + i);
		}
		delete[] seq;
	} else if (select != 0) {
		std::cout << "Invalid selection. Please try again.\n";
	}
}

/**
 * The main function.
 *
 * @return The exit code of the application
 */
int main() {
	int select = -1;
	while (select != 0) {
		print_menu();
		std::cin >> select;
		handle_selection(select);	
	}
	return 0;
}
