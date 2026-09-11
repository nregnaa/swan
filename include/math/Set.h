#pragma once

#include <cstddef>
#include <functional>
#include "HashTable.h"

using std::size_t;

template<typename T, typename Hash = std::hash<T>> 
class Set{
	public:
		Set();
		Set(std::initializer_list<T>);
		Set& operator+=(const Set&);
		Set operator+(const Set&) const;

		void add(const T&);
		void remove(const T&);
		bool has(const T&) const;
		size_t size() const;

		using Iterator = typename HashTable<T, Hash>::Iterator;

		bool operator==(const Set<T, Hash>&) const;
		bool operator!=(const Set<T, Hash>&) const;

		Iterator begin();
		Iterator end();
		Iterator begin() const;
		Iterator end() const;

	private:
		HashTable<T, Hash> hashtable;
};

#include "Set.tpp"
