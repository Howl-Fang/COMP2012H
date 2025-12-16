#ifndef MAP_H
#define MAP_H
#include <utility>
#include "list.h"

/**
 * A container which maps a key to a value. This is also known as a dictionary or an associative array in 
 * other languages.
 *
 * Internally, this class is implemented as two dynamic arrays of equal length, with one array for keys and 
 * the other for values. The index of the value in the value array is equal to the index of its key in the 
 * key array.
 *
 * @tparam K The type of the keys of this map 
 * @tparam V The type of the values of this map
 */
template <typename K, typename V>
class Map {
	private:
		K* keys;
		V* values;
		int pairs;
	public:
		/**
		 * Constructs a new Map instance. You should initialize both arrays.
		 */
		Map();
		/**
		 * Constructs a map from the given key/value pairs.
		 *
		 * @param pairs The list of initial key/value pairs that this Map should contain
		 */
		Map(const List<std::pair<K, V>>& pairs);
		/**
		 * Copies the given map. You should deep copy the data members of the map.
		 *
		 * @param other The map to copy
		 */
		Map(const Map<K, V>& other);
		/**
		 * Assigns the given map to this map. As above, you should deep copy the data members of the map.
		 *
		 * @param other The map to assign to this one
		 */
		Map<K, V>& operator=(const Map<K, V>& other);
		/**
		 * Destructs this map.
		 *
		 * Remember to free all dynamically allocated memory.
		 */
		~Map();

		/**
		 * Checks if a key exists in this map.
		 *
		 * @param key The key to check 
		 * @return True if the key exists in this map, false otherwise
		 */
		bool has_key(const K& key) const;
		/**
		 * Checks if a value exists in this map.
		 *
		 * @param value The value to check 
		 * @return True if the value exists in this map, false otherwise
		 */
		bool has_value(const V& value) const;
		/**
		 * Gets the number of key/value pairs in this map.
		 *
		 * @return The number of entries in this map
		 */
		int size() const;

		/**
		 * Returns a mutable reference to the element in the value array which corresponds to this key.
		 *
		 * If the key already exists in the map, return the corresponding reference. Otherwise, you should throw
		 * `std::out_of_range`.
		 * @param key The key to get the corresponding mutable reference to the value of
		 * @return A mutable reference to the element corresponding to the given key; or an exception if it does
		 *         not exist
		 */
		V& get(const K& key);
		/**
		 * Returns an immutable reference to the element in the value array which corresponds to this key.
		 *
		 * If the key already exists in the map, return the corresponding const reference. Otherwise, you 
		 * should throw `std::out_of_range`.
		 * 
		 * @param key The key to get the correspoding immutable reference to the value of
		 * @return An immutable reference to the element corresponding to the given key; or an exception if it 
		 * does not exist
		 */
		const V& get(const K& key) const;
		/**
		 * Adds or replaces an entry in this map.
		 *
		 * If the given key exists, replace the given value with the one provided. Otherwise, dynamically reallocate 
		 * the key and value arrays, deep copy the existing values, and append the key and value pair respectively.
		 *
		 * @param key The key to add or update
		 * @param value The (new) value to associate with the given key
		 */
		void put(const K& key, const V& value);
		/**
		 * Deletes a key and its corresponding value from the map if it exists. Otherwise, do nothing.
		 *
		 * You should reallocate the key and value arrays such that there is no "gap" in the arrays.
		 *
		 * @param key The key to delete
		 */
		void delete_key(const K& key);

		/**
		 * Converts the map into a list of key/value pairs.
		 *
		 * @return A list of `std::pair` objects, each containing a key/value mapping in this map
		 */
		List<std::pair<K, V>> as_pairs() const;
		/**
		 * Merges two maps, producing a new map with all of the key/value pairs of both maps.
		 *
		 * If there is a key conflict (i.e. the key exists in both maps), apply the given function to generate the final value.
		 *
		 * @param other The map to merge
		 * @param resolving_strategy The function to apply to resolve a key conflict. Accepts the conflicted values
		 *                           as the arguments, and returns a value which will be the value associated with 
		 *                           the key in the returned map.
		 * @return A map containing the merged key/value pairs of both maps
		 */
		Map<K, V> merge(const Map<K, V>& other, V (*resolving_strategy)(V, V)) const;

		/**
		 * Checks if two maps are equal.
		 *
		 * Maps are equal if:
		 * - Both maps have the same number of entries;
		 * - Both maps have the same keys; and 
		 * - Each key maps to the same value.
		 *
		 * In particular, maps may store their entries in different orders but still be equal.
		 *
		 * @param other The map to check equality of
		 * @return True if the given map is equal to this map, false otherwise
		 */
		bool operator==(const Map<K, V>& other) const;
};

#include "map.tpp"
#endif
