// Write your code here!

template <typename K, typename V>
Map<K, V>::Map():
     // keys(new K[1]),
     // values(new V[1]),
     keys(nullptr),
     values(nullptr),
     pairs(0)
{}

template <typename K, typename V>
Map<K, V>::Map(const List<std::pair<K, V>>& pairs){
     // this->pairs = pairs.num_elements; // test whether works
     this->pairs = pairs.size();
     keys = new K[this->pairs];
     values = new V[this->pairs];

     for(int i=0; i<this->pairs; i++){
          keys[i] = pairs[i].first;
          values[i] = pairs[i].second;
     }
}

template <typename K, typename V>
Map<K, V>::Map(const Map<K, V>& other){
     pairs = other.pairs;
     keys = new K[pairs];
     values = new V[pairs];

     for(int i=0; i<pairs; i++){
          keys[i] = other.keys[i];
          values[i] = other.values[i];
     }
}

template <typename K, typename V>
Map<K, V>& Map<K, V>::operator=(const Map<K, V>& others){
     if(this == &others) return *this;

     if(keys != nullptr) delete[] keys;
     if(values != nullptr) delete[] values;

     pairs = others.pairs;
     keys = new K[pairs];
     values = new V[pairs];

     for(int i=0; i<pairs; i++){
          keys[i] = others.keys[i];
          values[i] = others.values[i];
     }
     return *this;
}

template <typename K, typename V>
Map<K, V>::~Map(){
     if(keys != nullptr) delete[] keys;
     if(values != nullptr) delete[] values;
}

template <typename K, typename V>
bool Map<K, V>::has_key(const K& key) const{
     for(int i=0; i<pairs; i++){
          if(keys[i] == key) return true;
     }
     return false;
}

template <typename K, typename V>
bool Map<K, V>::has_value(const V& value) const{
     for(int i=0; i<pairs; i++){
          if(values[i] == value) return true;
     }
     return false;
}

template <typename K, typename V>
int Map<K, V>::size() const{
     return pairs;
}

template <typename K, typename V>
V& Map<K, V>::get(const K& key){
     // for(int i=0; i<pairs; i++){
     //      if(keys[i] == key) return values[i];
     // }

     // throw std::out_of_range("");
     return const_cast<V&>(static_cast<const Map<K, V>*>(this)->get(key));
     // try to use const_cast and satatic cast in here.
     // this will restrict to call const.ver. of get().
     // const_cast removes 'const' mark on return value;
     // static_cast makes sure 'this' is const, so to call const ver.
}

template <typename K, typename V>
const V& Map<K, V>::get(const K& key) const{
     for(int i=0; i<pairs; i++){
          if(keys[i] == key) return values[i];
     }

     throw std::out_of_range("");
     // return (V&)get(key);
}

template <typename K, typename V>
void Map<K, V>::put(const K& key, const V& value){
     for(int i=0; i<pairs; i++){
          if(keys[i] == key){
               values[i] = value;
               return;
          }
     }

     K* newKeys = new K[pairs+1];
     V* newValues = new V[pairs+1];
     for(int i=0; i<pairs; i++){
          newKeys[i] = keys[i];
          newValues[i] = values[i];
     }
     newKeys[pairs] = key;
     newValues[pairs] = value;
     delete[] keys;
     delete[] values;
     keys = newKeys;
     values = newValues;
     pairs++;
}

template <typename K, typename V>
void Map<K, V>::delete_key(const K& key){
     if(not has_key(key)) return;
     if(pairs <= 0 || (pairs == 1 && keys[0] == key)){ // null case
          if(keys != nullptr) delete[] keys;
          if(keys != nullptr) delete[] values;
          pairs = 0;
          keys = nullptr;
          values = nullptr;
          return;
     }

     K* newKeys = new K[pairs-1];
     V* newValues = new V[pairs-1];

     bool deleted = false;
     for(int i=0; i<pairs; i++){
          // std::cout << i << std::endl;
          if(keys[i] == key){
               // std::cout << 1 << std::endl;
               deleted = true;
               continue;
          }
          
          if(deleted == false && i<pairs-1){
               // std::cout << 2 << std::endl;
               newKeys[i] = keys[i];
               newValues[i] = values[i];
          }else{
               // std::cout << 3 << std::endl;
               newKeys[i-1] = keys[i];
               newValues[i-1] = values[i];
          }
     }

     if(deleted == false){
          delete[] newValues;
          delete[] newKeys;
     }else{
          delete[] keys;
          delete[] values;
          keys = newKeys;
          values = newValues;
          pairs--;
     }
}

template <typename K, typename V>
List<std::pair<K, V>> Map<K, V>::as_pairs() const{
     List<std::pair<K, V>> newList;

     for(int i=0; i<pairs; i++){
          newList.add(std::pair<K, V>(keys[i], values[i]));
     }

     return newList;
}

template <typename K, typename V>
Map<K, V> Map<K, V>::merge(const Map<K, V>& other, V (*resolving_strategy)(V, V)) const{
     // for(int i=0; i<other.size(); i++){
     //      if(this->has_key(other.keys[i])){
     //           this->get(other.keys[i]) = resolving_strategy((V&)this->get(other.keys[i]), (V&)other.values[i]);
     //      }else{
     //           this->put(other.keys[i], other.values[i]);
     //      }
     // }

     Map<K, V> newMap(*this);
     for(int i=0; i<other.size(); i++){
          if(newMap.has_key(other.keys[i])){
               newMap.get(other.keys[i]) = resolving_strategy(newMap.get(other.keys[i]), other.values[i]);
          }else{
               newMap.put(other.keys[i], other.values[i]);
          }
     }
     return newMap;
}

template <typename K, typename V>
bool Map<K, V>::operator==(const Map<K, V>& other) const{
     if(this->pairs != other.pairs) return false;

     for(int i=0; i<pairs; i++){
          if(other.has_key(keys[i]) == false) return false;
          if(other.get(keys[i]) != values[i]) return false;
     }
     return true;
}