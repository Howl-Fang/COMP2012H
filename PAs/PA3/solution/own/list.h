#ifndef LIST_H
#define LIST_H
/**
 * Class representing a dynamically sized list. Internally, this class is implemented in terms of a dynamically
 * allocated array.
 *
 * In addition to the usual add, delete and query operations, this class also supplies some functional operations
 * such as map, reduce, and filter.
 *
 * @tparam T The type of the elements of this list
 */
template <typename T>
class List {
	private:
		T* list;
		int num_elements;
	public:
		/**
		 * Constructs an empty list. You should initialize all data members.
		 */
		List();
		/**
		 * Deep copies the given list.
		 *
		 * @param other The list to copy
		 */
		List(const List<T>& other);
		/**
		 * Assigns the given list to this list.
		 *
		 * @param other The list to assign from
		 */
		List<T>& operator=(const List<T>& other);
		/**
		 * Destructs the list. Remember to free all dynamic memory.
		 */
		~List();

		/**
		 * Adds an item to the end of this list. You should dynamically resize (and copy) the array.
		 *
		 * @param element A const reference to copy to the end of this list
		 */
		void add(const T& element);
		/**
		 * Checks if an element is in the list by using the equals operator (operator==).
		 *
		 * @param element The element to check if it exists
		 * @return True if the element exists in the list, false otherwise
		 */
		bool contains(const T& element) const;
		/**
		 * Gets the index of the given element in the list. Returns `-1` if the element does not
		 * exist in the list. If an element exists multiples times in the list, return the index of the 
		 * first occurrence only.
		 *
		 * @param element The element to find the index of
		 * @return The index of the first occurrence of an element in the list; -1 if it does not exist
		 */
		int index_of(const T& element) const;
		/**
		 * Removes the element in the specific index. If the index does not exist, throw an `out_of_range` 
		 * error.
		 *
		 * @param index The index to remove an element at 
		 */
		void remove(int index);
		/**
		 * Removes the first occurrence of a given element in the list. If the element does not exist, 
		 * do nothing.
		 *
		 * @param element The element to remove
		 */
		void remove_first(const T& element);
		/**
		 * Gets the number of elements of this list.
		 *
		 * @return The size of this list
		 */
		int size() const;
		/**
		 * Returns a list which only contains the first `num` elements.
		 *
		 * @param num The number of elements to copy from this list 
		 * @return A list consisting of the first `num` elements
		 */
		List<T> limit(int num) const;

		/**
		 * Gets a mutable reference to the specific index. This can be used to read or write to the 
		 * specific index, and is not defined for `const` lists.
		 *
		 * If the index does not exist (i.e. the list is not that long), throw an `out_of_range` error.
		 *
		 * @param idx The index to get a mutable reference to
		 * @return A mutable reference to the element at the specific index
		 */
		T& operator[](int idx);
		/**
		 * Returns a const reference to the specific index. This can only be used for read access to 
		 * the element at the given index. If the index is out of range, throw `std::out_of_range`.
		 *
		 * @param idx The index to get a const reference to
		 * @return A const reference to the element at the specific index
		 */
		const T& operator[](int idx) const;
		/**
		 * Checks if two lists are equal.
		 *
		 * Two lists are equal if they have the same number of elements, and if the elements with the same index are equal 
		 * to each other.
		 *
		 * @param other The list to check equality of
		 * @return True if the lists are equal, false otherwise
		 */
		bool operator==(const List<T>& other) const;

	
		/**
		 * Applies the given function to each element in this list. Returns a new list containing the results.
		 *
		 * @tparam U The type of the elements of the returned list
		 * @param mapper The mapping function to apply to each element
		 *
		 * @return A newly allocated list holding the results
		 */
		template <typename U>
		List<U> map(U (*mapper)(T)) const;
		/**
		 * Returns a list containing all elements which match the given predicate (that is, `predicate(element)` returns `true`).
		 *
		 * @param predicate The function to filter with
		 * @return A newly allocated list holding the results after filtering
		 */
		List<T> filter(bool (*predicate)(T)) const;
		/**
		 * Condenses a list into a single result by repeatedly applying the given operation from the first element
		 * to the last element. This is also known as a [left fold](https://en.wikipedia.org/wiki/Fold_(higher-order_function)) operation.
		 * 
		 * For example, given a list `l = {1, 2, 3, 4}`, `l.reduce(0, [](int left, int right) { return left + right; }` does 
		 * the following in sequence:
		 * - `l(0, 1)` (processed `1`)
		 * - `l(l(0, 1), 2)` (processed `2`)
		 * - `l(l(l(0, 1), 2), 3)` (processed `3`)
		 * - `l(l(l(l(0, 1), 2), 3), 4)` (processed `4` and terminates since this is the end of the list)
		 *
		 * After evaluating the expression above, we have `0 + 1 + 2 + 3 + 4 = 10`.
		 *
		 * @tparam U The type of the initial element and the returned value
		 * @param initial_element The original element to start the reduction with; must be of type `U`
		 * @param reducer The reducing function, which takes in the value which is the result of calling the function on 
		 *                all previous elements and the current element to process
		 * @return The resulting value after applying the given function repeatedly
		 */
		template <typename U>
		U reduce(U initial_element, U (*reducer)(U, T)) const;
		/**
		 * Converts each element in the list into a list of zero or more elements, then flattens the result into a single list 
		 * by appending the results together in order.
		 *
		 * @tparam U The type of the elements in the returned list and the lists produced by applying the function
		 * @param mapper The function which converts an element in the list to a list of elements
		 * @return A new list consisting of all elements in the resulting lists after applying the given function, in 
		 *         insertion order
		 */
		template <typename U>
		List<U> flat_map(List<U> (*mapper)(T)) const;
		/**
		 * Sorts this list. The sort should be stable.
		 *
		 * A stable sort is sort which places "equal elements" in the same order as the input. Since equality (and comparison
		 * operators such as "less than" or "equal than") may not be defined for custom types, the method takes in a function 
		 * pointer (a *comparator*) which "imposes an ordering" (gives an order) to the elements of the list.
		 *
		 * There is no restriction on the time complexity of this operation.
		 *
		 * @param comparator The comparison function for the elements in this list; it should return:
		 * 					 a negative number (`<0`) if the first argument is "less than" the second argument; 
		 * 					 a positive number (`>0`) if the first argument is "greater than" the second argument; and 
		 * 					 zero if the elements are "equal".
		 * @return A reference to this list, with all the elements sorted according to the given comparator
		 */
		List<T>& sort(int (*comparator)(T, T));
};

#include "list.tpp"

#endif
