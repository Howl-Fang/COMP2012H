#ifndef DRINK_H
#define DRINK_H
#include <string>

/**
 * Class representing a purchasable drink from the drink catalogue.
 */
class Drink {
	private:
		double price;
		std::string name;
		int volume;
		bool sold_out;
	public:
		/**
		 * Constructs a drink with the specified attributes.
		 *
		 * @param price The price of the drink
		 * @param name The name of the drink
		 * @param volume The volume of the drink
		 * @param sold_out Whether the drink is sold out
		 */
		Drink(double price, const std::string& name, int volume, bool sold_out);
		/**
		 * Default-initializes a drink.
		 */
		Drink();
		/**
		 * Gets the price of the drink.
		 *
		 * @return The price of the drink
		 */
		double get_price() const;
		/**
		 * Gets the name of the drink;
		 *
		 * @return The name of the drink
		 */
		const std::string& get_name() const;
		/**
		 * Gets the volume of the drink.
		 *
		 * @return The volume of the drink
		 */
		int get_volume() const;
		/**
		 * Checks whether the drink is sold out.
		 *
		 * @return The inventory status of the drink
		 */
		bool is_sold_out() const;
		/**
		 * Checks whether the input drink is equal to this one.
		 *
		 * Two drinks are equal if all its data members are equal.
		 *
		 * @param other The other drink to check
		 * @return True if the input drink is equal to this drink; false otherwise
		 */
		bool operator==(const Drink& other) const;
};
#endif
