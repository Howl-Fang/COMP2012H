#include "transport.h"

PublicTransport::PublicTransport(const std::string& name, int capacity) : name(name), capacity(capacity) {}

PublicTransport::~PublicTransport() {}

const std::string& PublicTransport::get_name() const {
	return this->name;
}

int PublicTransport::get_capacity() const {
	return this->capacity;
}

std::string PublicTransport::get_full_name() const {
	return this->name;
}

std::string Bus::get_full_name() const {
	return "Bus " + get_name();
}

bool Bus::can_operate_in(Region region) const {
	return true;
}

Taxi::Taxi(const std::string& name, int capacity, const std::string& license) : PublicTransport(name, capacity) {
	this->license = license;
}

std::string Taxi::get_full_name() const {
	return "Taxi " + get_name() + " (" + this->license + ")";
}

UrbanTaxi::UrbanTaxi(const std::string& name, int capacity, const std::string& license) : Taxi(name, capacity, license) {}

NtTaxi::NtTaxi(const std::string& name, int capacity, const std::string& license) : Taxi(name, capacity, license) {}

LantauTaxi::LantauTaxi(const std::string& name, int capacity, const std::string& license) : Taxi(name, capacity, license) {}





// Write your code here!

// std::string PublicTransport::get_full_name() const{
// 	return name;
// }

double PublicTransport::compute_profit(Region start_region, Region end_region, double distance) const{
	return distance;
}

Bus::Bus(const std::string& name, int capacity, const std::vector<double>& sectional_fare):
	PublicTransport(name, capacity),
	sectional_fare(sectional_fare)
{}

double Bus::compute_profit(Region start_region, Region end_region, double distance) const{
	double profit;

	// int index = std::max(0, std::min<int>(sectional_fare.size()-1, distance/10));
	int index = distance/10 >= sectional_fare.size() || distance/10 < 0 ? sectional_fare.size() - 1 : int(distance/10);
	profit = sectional_fare[index];

	if(start_region != end_region) profit *= 1.5;
	
	return profit;
}

// Taxi::Taxi(const std::string& name, int capacity, const std::string& license):
// 	PublicTransport(name, capacity),
// 	license(license)
// {}

std::string UrbanTaxi::get_full_name() const{
	return "Urban " + Taxi::get_full_name();
}

bool UrbanTaxi::can_operate_in(Region region) const{
	return true;
}

double UrbanTaxi::compute_profit(Region start_region, Region end_region, double distance) const{
	double profit;

	profit = distance * 2;
	if(start_region != end_region) profit *= 1.5;
	return profit;
}

std::string NtTaxi::get_full_name() const{
	return "New Territories " + Taxi::get_full_name();
}

bool NtTaxi::can_operate_in(Region region) const{
	if(region == KOWLOON || region == NEW_TERRITORIES) return true;
	return false;
}

double NtTaxi::compute_profit(Region start_region, Region end_region, double distance) const{
	if(!(can_operate_in(start_region) && can_operate_in(end_region))) return 0;

	double profit;
	profit = distance * 1.25;

	if(start_region != end_region) profit *= 1.5;
	return profit;
}

std::string LantauTaxi::get_full_name() const{
	return "Lantau " + Taxi::get_full_name();
}

bool LantauTaxi::can_operate_in(Region region) const{
	if(region == LANTAU) return true;
	return false;
}

double LantauTaxi::compute_profit(Region start_region, Region end_region, double distance) const{
	if(!(can_operate_in(start_region) && can_operate_in(end_region))) return 0;

	double profit;
	profit = distance * 0.75;

	if(start_region != end_region) profit *= 1.5;
	return profit;
}