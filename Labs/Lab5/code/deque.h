#ifndef DEQUE_H
#define DEQUE_H
/**
 * Class representing a double-ended queue (also known as a deque), 
 * internally implemented as an array.
 * 
 * As a recap, elements can be inserted in the back of a queue and removed from the front.
 * For a deque, you can also remove elements from the back.
 * The front of a deque is defined as the first element in the backing array,
 * and the back of a deque is defined as the last element of the array.
 *
 * While usual implementations also allow for insertion of elements from the front,
 * this is unnecessary for our use-case and thus is not included in our class.
 */
template <typename T>
class Deque {
	private:
		T* arr;
		int size;
	public:
		/**
		 * Constructs a deque.
		 *
		 * You should initialize `arr` to `nullptr` and `size` to an appropriate value.
		 */
		Deque();
		/**
		 * Copies this deque.
		 *
		 * You are required to copy the array. 
		 * You can assume that the elements support `operator=`.
		 */
		Deque(const Deque<T>& other);
		/**
		 * Destructs the deque.
		 */
		~Deque();
		/**
		 * Adds an element to the end of the deque.
		 * Resizes the array to be the same size as the number of elements in the deque.
		 * Returns the deque itself to allow `push_back` to be chained together.
		 *
		 * @param t The element to insert into the deque
		 * 
		 * @return A reference to this deque
		 */
		Deque<T>& push_back(const T& t);

		/**
		 * Removes the first element in the deque.
		 * Resizes the array to be the same size as the number of elements in the deque.
		 * If there are no more elements, you should throw a `std::out_of_range` exception.
		 *
		 * @return The first element of the deque
		 */
		T pop_front();
		/**
		 * Removes the last element in the deque.
		 * Resizes the array to be the same size as the number of elements in the deque.
		 * If there are no more elements, you should throw a `std::out_of_range` exception.
		 *
		 * @return The last element of the deque
		 */
		T pop_back();
		/**
		 * Gets the number of elements in the deque.
		 *
		 * @return The size of the deque
		 */
		int get_size() const;
		/**
		 * Prints the current elements of the deque.
		 * This has already been implemented for you.
		 */
		void print() const;
};
#include "deque.tpp"
#endif
