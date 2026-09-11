#pragma once

#include <cstddef>
#include <functional>
#include <utility>

using std::size_t;

template<typename T, typename Hash = std::hash<T>> 
class HashTable{
	private:
		struct Node;

	public:
		explicit HashTable(size_t capacity = 8);

		HashTable(const HashTable&);
		HashTable& operator=(const HashTable&);
		HashTable(HashTable&&) noexcept;
		HashTable& operator=(HashTable&&) noexcept;
		
		void add(const T&);
		void remove(const T&);
		T* get(const T&);
		const T* get(const T&) const;
		size_t count() const;
		size_t capacity() const;
		bool has(const T&) const;

		struct Iterator{
			Iterator(const HashTable* master, size_t index)
				: m_master(master), m_index(index){}

			const T& operator*() const {
				return m_master->table[m_index].element;
			}

			const T* operator->() const{
				return &m_master->table[m_index].element;
			}

			Iterator& operator++(){
				size_t itr = m_index + 1;
				while(itr < m_master->m_capacity && !m_master->table[itr].occupied){
					itr++;
				}
				m_index = itr;
				return *this;
			}

			Iterator operator++(int){
				Iterator proxy = *this;
				++(*this);
				return proxy;
			}

			friend bool operator==(const Iterator& x, const Iterator& y){
				return x.m_master == y.m_master && 
				   	   x.m_index == y.m_index;
			}
			friend bool operator!=(const Iterator& x, const Iterator& y){
				return !(x == y);
			}

			private:		
				const HashTable* m_master;
				size_t m_index;
		};
	

		Iterator begin();
		Iterator end();
		Iterator begin() const;
		Iterator end() const;
		
		~HashTable();

	private:
		
		void insert(const T&);
		void rehash();

		struct Node{
			T element;
			bool occupied = false;
		};

		size_t hash(const T&) const;

		size_t m_capacity;
		size_t m_count;
		Node* table;
		Hash hasher;
};

#include "HashTable.tpp"
