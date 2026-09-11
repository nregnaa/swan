#pragma once

#include"HashTable.h"

template<typename T, typename K, typename Hash = std::hash<K>> class Map{
	public:
		void add(const T&, const K&);
		void remove(const K&);
		T* get(const K&);
		const T* get(const K&) const;
	private:
		struct Pair{
			T value;
			K key;

			Pair() = default;
			Pair(const Pair&) = default;
			Pair(const T& value, const K& key): value(value), key(key){}

			bool operator==(const Pair& other) const{
				return key == other.key;
			}
		};

		struct PairHash{
			size_t operator()(const Pair& pair) const{
				return Hash{}(pair.key);
			}
		};

		HashTable<Pair, PairHash> table;
};

#include "Map.tpp"
