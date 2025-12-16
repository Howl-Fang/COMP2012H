#ifndef BST_H
#define BST_H
#include <vector>

#include "drink.h"

/**
 * Class representing a binary search tree.
 * You may assume that all drinks are unique.
 */
template <typename T>
class Bst {
	private:
		T val;
		Bst* left;
		Bst* right;
		std::vector<int (*)(const T&, const T&)> sort_funcs;
	public:
		/**
		 * Constructs a BST with the given value as the root node.
		 * The array of function pointers are used as the comparison function for comparing the values to store.
		 * 
		 * Each function in the sort function vector should return:
		 * - a negative value if the first input is "less than" the second input;
		 * - a positive value if the first input is "greater than" the second input; and
		 * - zero otherwise.
		 * 
		 * To compare elements, apply each function in the sort function vector in sequence.
		 * You should apply the functions until a nonzero value is produced for the given pair of elements,
		 * then use that value to determine which element is less than or greater than the other.
		 * 
		 * This class assumes that after applying all functions, there will be no ties during insertion.
		 *
		 * @param val The value to use as the root node
		 * @param sort_funcs The function(s) used to compare the elements of the binary search tree.
		 */
		Bst(const T& val, const std::vector<int (*)(const T&, const T&)>& sort_funcs);
		/**
		 * Copies the given BST by first copying the root, then inserting all non-root elements in the order of an in-order traversal.
		 *
		 * The array of function pointers are used as the comparison function for comparing the values to store.
		 * 
		 * Each function in the sort function vector should return:
		 * - a negative value if the first input is "less than" the second input;
		 * - a positive value if the first input is "greater than" the second input; and
		 * - zero otherwise.
		 * 
		 * To compare elements, apply each function in the sort function vector in sequence.
		 * You should apply the functions until a nonzero value is produced for the given pair of elements,
		 * then use that value to determine which element is less than or greater than the other.
		 * 
		 * This class assumes that after applying all functions, there will be no ties during insertion.
		 *
		 * @param other The BST to copy 
		 * @param sort_funcs The function(s) used to compare the elements of the binary search tree.
		 */
		Bst(const Bst<T>& other, const std::vector<int (*)(const T&, const T&)>& sort_funcs);

		/**
		 * Destructs this BST.
		 */
		~Bst();
		/**
		 * Gets the left subtree of the BST.
		 *
		 * @return The left subtree of the BST; or `nullptr` if the left subtree does not exist
		 */
		Bst* get_left();
		/**
		 * Gets the right subtree of the BST.
		 *
		 * @return The right subtree of the BST; or `nullptr` if the right subtree does not exist
		 */
		Bst* get_right();
		/**
		 * Gets the value stored in this BST node.
		 *
		 * @return The stored value in this BST node
		 */
		T get_val() const;
		/**
		 * Gets the sort functions used to order the elements of this BST.
		 *
		 * @return The sort functions of this BST
		 */
		const std::vector<int(*)(const T&, const T&)>& get_sort_funcs() const;
		/**
		 * Gets the size of this BST recursively.
		 *
		 * @return The size of the BST
		 */
		int get_size() const;
		/**
		 * Adds an element to this BST.
		 *
		 * @param val The element to add
		 */
		void add_element(const T& val);
		/**
		 * Gets the element of this BST by in-order traversal.
		 * 
		 * @return A vector of the elements stored by this BST
		 */
		std::vector<T> get_in_order() const;
};

/**
 * Class storing a catalogue of drinks.
 * The drink catalogue, by default, sorts its elements with:
 * - Price descending; then
 * - Name ascending; then
 * - Volume descending.
 */
class DrinkCatalogue {
	private:
		Bst<Drink>* tree;
	public:
		/**
		 * Constructs a DrinkCatalogue.
		 * You should initialize the BST with `nullptr`.
		 */
		DrinkCatalogue();
		/**
		 * Destructs this DrinkCatalogue.
		 */
		~DrinkCatalogue();
		/**
		 * Gets the number of drinks stored in the BST.
		 *
		 * @return The size of the drink catalogue
		 */
		int get_num_products() const;
		/**
		 * Adds a drink to the drink catalogue.
		 * If the `tree` is `nullptr`, allocate a new BST.
		 * Otherwise, add the element to the stored BST.
		 *
		 * @param d The drink to add
		 */
		void add_drink(const Drink& d);
		/**
		 * Gets the drinks stored in this catalogue, in order of the in-order traversal of the BST.
		 *
		 * @return A vector storing the added drinks, in order of the in-order traversal of the BST.
		 */
		std::vector<Drink> get_drinks() const;
		/**
		 * Gets the stored drinks, sorted by the given comparison functions (similar to the BST constructor).
		 *
		 * @param sort_funcs The sort functions to use
		 * @return A sorted list of drinks according to the given sort functions
		 */
		std::vector<Drink> get_sorted_drinks(const std::vector<int (*)(const Drink&, const Drink&)>& sort_funcs) const;
};

#include "bst.tpp"
#endif
