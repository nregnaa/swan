#pragma once

#include"HashTable.h"

template<typename K, typename T, typename Hash = std::hash<K>> class HashMap{
	public:
		void set(const K&, const T&);
		void remove(const K&);
		T* get(const K&);
		const T* get(const K&) const;
		size_t count() const;
		size_t capacity() const;
	private:
		struct Pair{
			K key;
			T value;

			Pair() = default;
			Pair(const Pair&) = default;
			Pair(const K& key, const T& value): key(key), value(value){}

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

#include "HashMap.tpp"
