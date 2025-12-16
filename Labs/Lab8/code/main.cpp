#include <iostream>

#include "bst.h"

int main() {
	std::cout << "Please enter the test case number.\n";
	std::cout << ">> ";
	
	int in;
	std::cin >> in;
	if (in == 1) {
		std::cout << "Testing Bst<T>::Bst(const T&, vector<int (*)(const T&, const T&)>) / Bst<T>::~Bst()\n";
		std::vector<int (*)(const int&, const int&)> v{
			[](const int& a, const int& b) { return a < b ? -1 : (a > b ? 1 : 0); }
		};
		Bst<int> bst(1, v);
	} else if (in == 2) {
		std::cout << "Testing Bst<T>::Bst(const Bst<T>&, vector<int (*)(const T&, const T&)>) / Bst<T>::~Bst()\n";
		std::vector<int (*)(const int&, const int&)> v{
			[](const int& a, const int& b) { return a < b ? -1 : (a > b ? 1 : 0); }
		};
		std::vector<int (*)(const int&, const int&)> v2{
			[](const int& a, const int& b) { return a < b ? 1 : (a > b ? -1 : 0); }
		};
		Bst<int> bst(1, v);
		Bst<int> other(bst, v2);
	} else if (in == 3) {
		std::cout << "Testing Bst<T>::add_element\n";
		std::vector<int (*)(const int&, const int&)> v{
			[](const int& a, const int& b) { return a < b ? -1 : (a > b ? 1 : 0); }
		};
		Bst<int> bst(4, v);
		bst.add_element(3);
		bst.add_element(1);
		bst.add_element(2);
		bst.add_element(10);
	} else if (in == 4) {
		std::cout << "Testing Bst<T>::get_in_order\n";
		std::vector<int (*)(const int&, const int&)> v{
			[](const int& a, const int& b) { return a < b ? -1 : (a > b ? 1 : 0); }
		};
		Bst<int> bst(4, v);
		bst.add_element(3);
		bst.add_element(1);
		bst.add_element(2);
		bst.add_element(10);
		std::vector<int> vec = bst.get_in_order();
		std::cout << "The elements (from in-order traversal) are:\n";
		for (const int& i : vec) {
			std::cout << i << " ";
		}
		std::cout << "\n";
	} else if (in == 5) {
		std::cout << "Testing DrinkCatalogue::DrinkCatalogue / DrinkCatalogue::~DrinkCatalogue\n";
		DrinkCatalogue catalogue;
	} else if (in == 6) {
		std::cout << "Testing DrinkCatalogue::add_drink\n";
		Drink martini(48.0, "Martini", 40, false);
		Drink mojito(56.0, "Mojito", 32, true);
		Drink bloody_mary(42.0, "Bloody Mary", 29, false);
		Drink pina_colada(42.0, "Pina Colada", 29, false);
		DrinkCatalogue catalogue;
		catalogue.add_drink(martini);
		catalogue.add_drink(mojito);
		catalogue.add_drink(bloody_mary);
		catalogue.add_drink(pina_colada);
		std::cout << "The sorted drinks in default order are:\n";
		std::vector<Drink> vec = catalogue.get_drinks();
		for (size_t i = 0; i < vec.size(); i++) {
			std::cout << vec[i].get_name() << " ($" << vec[i].get_price() << ") " << vec[i].get_volume() << "mL, " << (vec[i].is_sold_out() ? "Sold out :(" : "Available!") << "\n";
		}

	} else if (in == 7) {
		std::cout << "Testing DrinkCatalogue::get_sorted_drinks\n";
		Drink martini(48.0, "Martini", 40, false);
		Drink mojito(56.0, "Mojito", 32, true);
		Drink bloody_mary(42.0, "Bloody Mary", 29, false);
		Drink pina_colada(42.0, "Pina Colada", 29, false);
		DrinkCatalogue catalogue;
		catalogue.add_drink(martini);
		catalogue.add_drink(mojito);
		catalogue.add_drink(bloody_mary);
		catalogue.add_drink(pina_colada);
		std::cout << "The sorted drinks in order of name are:\n";
		std::vector<Drink> vec = catalogue.get_sorted_drinks({[](const Drink& a, const Drink& b) { return a.get_name() < b.get_name() ? -1 : (a.get_name() > b.get_name() ? 1 : 0);}});
		for (size_t i = 0; i < vec.size(); i++) {
			std::cout << vec[i].get_name() << " ($" << vec[i].get_price() << ") " << vec[i].get_volume() << "mL, " << (vec[i].is_sold_out() ? "Sold out :(" : "Available!") << "\n";
		}
	} else {
		std::cout << "The test case number is invalid!\n";
	}
	return 0;
}
