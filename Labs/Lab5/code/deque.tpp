#include <iostream>

template <typename T>
void Deque<T>::print() const {
	std::cout << "The elements of this deque are: ";
	for (int i = 0; i < this->size; i++) {
		std::cout << this->arr[i] << " ";
	}
}

// Write your code here!

template <typename T>
Deque<T>::Deque(){
	size = 0;
	arr = nullptr;
}

template <typename T>
Deque<T>::Deque(const Deque<T>& other){
	size = other.size;
	arr = new T[size];
	for(int i=0; i<size; i++){
		arr[i] = other.arr[i];
	}
}

template <typename T>
Deque<T>::~Deque(){
	delete[] arr;
	arr = nullptr;
	size = 0;
}

template <typename T>
Deque<T>& Deque<T>::push_back(const T& t){
	T* newArr = new T[size+1];

	for(int i=0; i<size; i++){
		newArr[i] = arr[i];
	}
	newArr[size] = t;

	if(arr != nullptr) delete[] arr;
	arr = newArr;
	size++;
	return *this;
}

template <typename T>
T Deque<T>::pop_front(){
	if(size <= 0) throw std::out_of_range("");
	T first = arr[0];

	T* newArr = size == 1 ? nullptr : new T[size-1];

	for(int i=1; i<size; i++){
		newArr[i-1] = arr[i];
	}
	
	if(arr != nullptr) delete[] arr;
	arr = newArr;
	size--;
	return first;
}

template <typename T>
T Deque<T>::pop_back(){
	if(size <= 0) throw std::out_of_range("");
	T last = arr[size-1];

	T* newArr = size == 1 ? nullptr : new T[size-1];

	for(int i=0; i<size-1; i++){
		newArr[i] = arr[i];
	}
	
	if(arr != nullptr) delete[] arr;
	arr = newArr;
	size--;
	return last;
}

template <typename T>
int Deque<T>::get_size() const{
	return size;
}