#include <iostream>

// Write your code here!

template <typename T>
List<T>::List():
     // list(new T[1]),
     list(nullptr),
     num_elements(0)
{}

template <typename T>
List<T>::List(const List<T>& other){
     // if(list != nullptr) delete[] list;

     num_elements = other.num_elements;
     list = new T[num_elements];
     for(int i=0; i<num_elements; i++){
          list[i] = other.list[i];
     }
}

template <typename T>
List<T>& List<T>::operator=(const List<T>& other){ // ??
     if(this == &other) return *this;

     if(list != nullptr) delete[] list;

     // delete[] list;
     // List(other);

     num_elements = other.num_elements;
     list = new T[num_elements];
     for(int i=0; i<num_elements; i++){
          list[i] = other.list[i];
     }
     return *this;
}

template <typename T>
List<T>::~List(){
     if(list != nullptr) delete[] list;
}

template <typename T>
void List<T>::add(const T& element){
     T* newList = new T[num_elements+1];
     for(int i=0; i<num_elements; i++){
          newList[i] = list[i];
     }
     newList[num_elements] = element;
     
     if(list != nullptr) delete[] list;
     list = newList;
     num_elements++;
}

template <typename T>
bool List<T>::contains(const T& element) const{
     for(int i=0; i<num_elements; i++){
          if(list[i] == element) return true;
     }
     return false;
}

template <typename T>
int List<T>::index_of(const T& element) const{
     for(int i=0; i<num_elements; i++){
          if(list[i] == element) return i;
     }
     return -1;
}

template <typename T>
void List<T>::remove(int index){
     if(index < 0 || index >= num_elements) throw std::out_of_range("");

     T* newList = new T[num_elements-1];
     for(int i=0; i<num_elements; i++){
          if(i < index) newList[i] = list[i];
          else if(i > index) newList[i-1] = list[i];
          // skip the element at 'index'
     }

     if(list != nullptr) delete[] list;
     list = newList;
     num_elements--;
}

template <typename T>
void List<T>::remove_first(const T& element){
     int index = index_of(element);
     if(index == -1) return;
     remove(index);
}

// template <typename T>
// void List<T>::size() const{}
// ????

template <typename T>
int List<T>::size() const{
     return num_elements;
}

template <typename T>
List<T> List<T>::limit(int num) const{
     if(num < 0) num = num_elements;
     // const int newNumber = num>num_elements ? num_elements : num;
     const int newNumber = std::min(num, num_elements);

     T* newList = new T[newNumber];
     for(int i=0; i<newNumber; i++){
          newList[i] = list[i];
     }
     
     List<T> NewL;
     NewL.list = newList;
     NewL.num_elements = newNumber;
     return NewL;
}

template <typename T>
T& List<T>::operator[](int index){
     // if(index < 0 || index >= num_elements) throw std::out_of_range("");
     // return list[index];
     return const_cast<T&>(static_cast<const List<T>*>(this)->operator[](index));
}

template <typename T>
const T& List<T>::operator[](int index) const{
     if(index < 0 || index >= num_elements) throw std::out_of_range("");
     return list[index];
     // return (T&)this[index];
}

template <typename T>
bool List<T>::operator==(const List<T>& other) const{
     if(num_elements != other.num_elements) return false;
     
     for(int i=0; i<num_elements; i++){
          if(list[i] != other.list[i]) return false;
     }
     return true;
}

template <typename T>
template <typename U>
// note: since the declearation is not made once, the template must write seperately.
List<U> List<T>::map(U (*mapper)(T)) const{
     // List<U> newList;
     // newList.num_elements = num_elements;
     // delete[] newList.list;
     // newList.list = new U[num_elements];

     // for(int i=0; i<num_elements; i++){
     //      newList[i] = mapper(list[i]);
     // }
     // return newList;
     List<U> newList;

     for(int i=0; i<num_elements; i++){
          newList.add(mapper(list[i]));
     }
     return newList;
}

template <typename T>
List<T> List<T>::filter(bool (*predicate)(T)) const{
     List<T> newList;
     
     for(int i=0; i<num_elements; i++){
          if(predicate(list[i])){
               newList.add(list[i]);
          }
     }
     
     return newList;
}

template <typename T>
template <typename U>
U List<T>::reduce(U initial_element, U (*reducer)(U, T)) const{
     U temp = initial_element;
     for(int i=0; i<num_elements; i++){
          temp = reducer(temp, list[i]);
     }

     return temp;
}

template <typename T>
template <typename U>
List<U> List<T>::flat_map(List<U> (*mapper)(T)) const{
     List<U> newList, temp;

     for(int i=0; i<num_elements; i++){
          temp = mapper(this->list[i]);
          for(int j=0; j<temp.num_elements; j++){
               newList.add(temp[j]);
          }
     }
     return newList;
}

template <typename T>
List<T>& List<T>::sort(int (*comparator)(T, T)){ // ?? whether const?
     // List<T> newList(*this);
     List<T>& newList = *this;

     for(int i=0; i<num_elements-1; i++){
          bool swapped = false;
          for(int j=0; j<num_elements-1-i; j++){
               if(comparator(newList[j], newList[j+1]) > 0){ // first is greater than second
                    swapped = true;
                    std::swap(newList[j], newList[j+1]);
               }
          }
          if(swapped == false) break;
     }

     return newList;
}