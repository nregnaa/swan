
template<typename T, typename Hash>
HashTable<T, Hash>::HashTable(size_t capacity):
	m_capacity(capacity == 0 ? 8 : capacity), 
	m_count(0),
	table(new Node[m_capacity]),
	hasher() {}

template<typename T, typename Hash>
HashTable<T, Hash>::HashTable(const HashTable& other):
	m_capacity(other.m_capacity),
	m_count(0),
	table(m_capacity == 0 ? nullptr : new Node[m_capacity]),
	hasher(std::move(other.hasher))
{
	for(size_t itr = 0; itr < m_capacity; itr++){
		if(other.table[itr].occupied) 
			insert(other.table[itr].element);
	};
}

template<typename T, typename Hash>
HashTable<T, Hash>&
HashTable<T, Hash>::operator=(const HashTable& other){
	if(this == &other) return *this;

	m_count = 0;
	m_capacity = other.m_capacity;
	delete[] table; table = new Node[m_capacity];
	hasher = std::move(other.hasher);

	for(size_t itr = 0; itr < m_capacity; itr++){
		if(other.table[itr].occupied) 
			insert(other.table[itr].element);
	};

	return *this;
}

template<typename T, typename Hash>
HashTable<T, Hash>::HashTable(HashTable&& other) noexcept:
	m_capacity(other.m_capacity),
	m_count(other.m_count),
	table(other.table),
	hasher(std::move(other.hasher))
{
	other.table = nullptr;
	other.m_count = 0;
	other.m_capacity = 0;
}

template<typename T, typename Hash>
HashTable<T, Hash>&
HashTable<T, Hash>::operator=(HashTable&& other) noexcept{
	if(this == &other) return *this;

	m_count = other.m_count;
	m_capacity = other.m_capacity;
	delete[] table; table = other.table;
	hasher = std::move(other.hasher);

	other.table = nullptr;
	other.m_count = 0;
	other.m_capacity = 0;

	return *this;
}

template<typename T, typename Hash>
void HashTable<T, Hash>::add(const T& element){
	if(has(element)) return;

	if((m_count + 1) * 2 > m_capacity) rehash();

	insert(element);
}

template<typename T, typename Hash>
void HashTable<T, Hash>::remove(const T& element){
	if(m_capacity == 0) return;
	size_t itr_i =  hash(element) % m_capacity;
	for(; table[itr_i].occupied; itr_i = (itr_i + 1) % m_capacity){
		
		if(table[itr_i].element == element){
			
			table[itr_i].element = T{}; 
			table[itr_i].occupied = false; 
			m_count--;
			
			size_t itr_j = (itr_i + 1) % m_capacity;
			for(;table[itr_j].occupied; itr_j = (itr_j + 1) % m_capacity){
				T proxy = table[itr_j].element;
				table[itr_j].element = T{};
				table[itr_j].occupied = false;
				m_count--;

				insert(proxy);
			}

			return;
		};
	
	}

}

template<typename T, typename Hash>
T* HashTable<T, Hash>::get(const T& element){
	size_t itr = hash(element) % m_capacity;

	for(; table[itr].occupied; itr = (itr + 1) % m_capacity){
		if(table[itr].element == element)
			return &table[itr].element;
	}

	return nullptr;
}

template<typename T, typename Hash>
const T* HashTable<T, Hash>::get(const T& element) const{
	size_t itr = hash(element) % m_capacity;

	for(; table[itr].occupied; itr = (itr + 1) % m_capacity){
		if(table[itr].element == element)
			return &table[itr].element;
	}

	return nullptr;
}


template<typename T, typename Hash>
size_t HashTable<T, Hash>::count() const{
	return m_count;
}

template<typename T, typename Hash>
size_t HashTable<T, Hash>::capacity() const{
	return m_capacity;
}

template<typename T, typename Hash>
bool HashTable<T, Hash>::has(const T& element) const{
	if(m_capacity == 0) return false;
	size_t idx = hash(element) % m_capacity;
	
	if(table[idx].occupied && table[idx].element == element) return true;

	size_t itr = (idx + 1) % m_capacity;

	for(; table[itr].occupied; itr = (itr + 1) % m_capacity){
		if(table[itr].element == element) return true;

		if(itr == idx) return false;
	}

	return false;
}

template<typename T, typename Hash>
typename HashTable<T, Hash>::Iterator
HashTable<T, Hash>::begin(){
	size_t itr = 0;

	while(itr < m_capacity && !table[itr].occupied){
		itr++;
	}

	return Iterator(this, itr);
}

template<typename T, typename Hash>
typename HashTable<T, Hash>::Iterator
HashTable<T, Hash>::end(){
	return Iterator(this, m_capacity);
}

template<typename T, typename Hash>
typename HashTable<T, Hash>::Iterator
HashTable<T, Hash>::begin() const{
	size_t itr = 0;

	while(itr < m_capacity && !table[itr].occupied){
		itr++;
	}

	return Iterator(this, itr);
}

template<typename T, typename Hash>
typename HashTable<T, Hash>::Iterator
HashTable<T, Hash>::end() const{
	return Iterator(this, m_capacity);
}
		
template<typename T, typename Hash>
HashTable<T, Hash>::~HashTable(){
	delete[] table;
}

template<typename T, typename Hash>
void HashTable<T, Hash>::insert(const T& element){
	size_t itr = hash(element) % m_capacity;
	for(; table[itr].occupied; itr = (itr + 1) % m_capacity){
		if(table[itr].element == element) return;
	}

	table[itr].element = element;
	table[itr].occupied = true;
	m_count++;
}

template<typename T, typename Hash>
void HashTable<T, Hash>::rehash(){
	Node* old_table = table;
	
	const size_t old_m_capacity = m_capacity; 
    if(m_capacity == 0)
        m_capacity = 8;
    else
		m_capacity *= 2;

	table = new Node[m_capacity];

	m_count = 0;
	for(size_t itr = 0; itr < old_m_capacity; itr++){
		if(old_table[itr].occupied) 
			insert(old_table[itr].element);
	};

	delete[] old_table;
}

template<typename T, typename Hash>
size_t HashTable<T, Hash>::hash(const T& element) const{
	return hasher(element);
}
