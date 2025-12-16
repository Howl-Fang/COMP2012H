#ifndef TIME_H
#define TIME_H

#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <tuple>

class DateTime {
	private:
		int month;
    	int day;
    	int hour;
    	int minute;
	public:
    	DateTime() {}
    	DateTime(int m, int d, int h, int mi) : month(m), day(d), hour(h), minute(mi) {}

		int getMonth() { return month; }
		int getDay() { return day; }
		int getHour() { return hour; }
		int getMinute() { return minute; }

    	DateTime(const DateTime& dt) {
        	month = dt.month;
        	day = dt.day;
        	hour = dt.hour;
        	minute = dt.minute;
    	}

    	DateTime addTime(int h, int m) {
        	DateTime temp(*this);
        	temp.minute += m;
        	temp.hour += h + temp.minute / 60;
        	temp.minute %= 60;

        	temp.day += temp.hour / 24;
        	temp.hour %= 24;

        	while (temp.day > daysInMonth(temp.month)) {
            	temp.day -= daysInMonth(temp.month);
            	temp.month++;
            	if (temp.month > 12) {
                	temp.month = 1;
            	}
        	}
        	return temp;
    	}

    	int daysInMonth(int m) const {
        	if (m == 2) {
            	return 28;
        	}
        	return (m == 4 || m == 6 || m == 9 || m == 11) ? 30 : 31;
    	}

    	bool operator<(const DateTime& other) const {
        	return std::tie(month, day, hour, minute) < std::tie(other.month, other.day, other.hour, other.minute);
    	}
        
		bool operator>(const DateTime& other) const { 
			return other < *this; 
		}

    	bool operator==(const DateTime& other) const {
        	return !(*this < other) && !(other < *this);
    	}

   		bool operator<=(const DateTime& other) const {
        	return *this < other || *this == other;
    	}

		bool operator>=(const DateTime& other) const {
        	return *this > other || *this == other;
    	}

		std::string getDate() const {
        	std::ostringstream oss;
        	oss << std::setw(2) << std::setfill('0') << month << "/" << std::setw(2) << std::setfill('0') << day;
        	return oss.str();
    	}

		std::string getTime() const {
        	std::ostringstream oss;
        	oss << std::setw(2) << std::setfill('0') << hour << ":" << std::setw(2) << std::setfill('0') << minute;
        	return oss.str();
    	}
	};
#endif
