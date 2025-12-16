#include "drink.h"

Drink::Drink(double price, const std::string& name, int volume, bool sold_out) :
	price(price), name(name), volume(volume), sold_out(sold_out) {}

Drink::Drink() : price(0), name("Temporary Drink"), volume(0), sold_out(true) {}

double Drink::get_price() const {
	return price;
}

const std::string& Drink::get_name() const {
	return name;
}

int Drink::get_volume() const {
	return volume;
}

bool Drink::is_sold_out() const {
	return sold_out;
}

bool Drink::operator==(const Drink& other) const {
	return price == other.price && name == other.name && volume == other.volume && sold_out == other.sold_out;
}
