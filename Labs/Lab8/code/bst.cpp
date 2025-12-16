#include "bst.h"

int DrinkCatalogue::get_num_products() const {
	if (tree == nullptr) {
		return 0;
	} else {
		return tree->get_size();
	}
}

std::vector<Drink> DrinkCatalogue::get_drinks() const {
	if (tree == nullptr) {
		std::vector<Drink> ret;
		return ret;
	} else {
		return tree->get_in_order();
	}
}

// Write your code here!

DrinkCatalogue::DrinkCatalogue(): tree(nullptr){}

DrinkCatalogue::~DrinkCatalogue(){
	if(tree != nullptr) delete tree;
}

int operator-(const std::string& a, const std::string& b){
	if(a > b) return 1;
	if(a < b) return -1;
	else return 0;
}

void DrinkCatalogue::add_drink(const Drink& d){
	if(tree == nullptr){
		std::vector<int (*)(const Drink&, const Drink&)> sort_vec;
		sort_vec.emplace_back([](const Drink& a, const Drink& b) -> int 
			{return -(a.get_price() - b.get_price());});
		sort_vec.emplace_back([](const Drink& a, const Drink& b) -> int 
			// {return a.get_name() == b.get_name() ? 0 : (a.get_name() > b.get_name() ? 1 : -1);});
			{return (a.get_name() - b.get_name());});
		sort_vec.emplace_back([](const Drink& a, const Drink& b) -> int 
			{return -(a.get_volume() - b.get_volume());});
		
		tree = new Bst<Drink>(d, sort_vec);
	}else tree->add_element(d);
}

std::vector<Drink> DrinkCatalogue::get_sorted_drinks(const std::vector<int (*)(const Drink&, const Drink&)>& sort_funcs) const{
	// std::vector<Drink> result;
	// if(tree == nullptr) return result;
	if(tree == nullptr) return std::vector<Drink>();

	if(tree->get_sort_funcs() == sort_funcs) return tree->get_in_order();
	else{
		Bst<Drink> temp(*tree, sort_funcs);
		return temp.get_in_order();
	}
}