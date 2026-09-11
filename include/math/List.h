#pragma once

#include <iostream>

template<typename T> class List{
	public:
		explicit List(size_t);

		List(const List&);
		List& operator=(const List&);
		List(List&&) noexcept;
		List& operator=(List&&) noexcept;
		
		void add(T, size_t index = 0);
		void remove(size_t index = 0);
		void replace(T, size_t);
		T get(size_t) const;
		size_t size() const;

		~List();

	private:
		struct Node{
			explicit Node(T elem): 
				element(std::move(elem)),
				next(nullptr),
				previous(nullptr){}

			T element;
			Node* next;
			Node* previous;
		};
		
		Node* node_at(size_t);
		const Node* node_at(size_t) const;
		void clear() noexcept;

		Node* first;
		Node* last;
		size_t m_size;
};

#include "List.tpp"
