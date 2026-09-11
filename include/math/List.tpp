
template<typename T>
List<T>::List(size_t size): 
	first(nullptr), last(nullptr), m_size(0){
	for(size_t i = 0; i < size; i++){
		add(T{});
	};
};

template<typename T>
List<T>::List(const List& other)
    : first(nullptr), last(nullptr), m_size(0) {
    for (const Node* itr = other.first; itr != nullptr; itr = itr->next) {
        add(itr->element, m_size);
    }
}

template<typename T>
List<T>& List<T>::operator=(const List& other) {
    if (this == &other) {
        return *this;
    }

    List copy(other);
    std::swap(first, copy.first);
    std::swap(last, copy.last);
    std::swap(m_size, copy.m_size);
    return *this;
}

template<typename T>
List<T>::List(List&& other) noexcept
    : first(other.first), last(other.last), m_size(other.m_size) {
    other.first = nullptr;
    other.last = nullptr;
    other.m_size = 0;
}

template<typename T>
List<T>& List<T>::operator=(List&& other) noexcept {
    if (this == &other) {
        return *this;
    }

    clear();
    first = other.first;
    last = other.last;
    m_size = other.m_size;

    other.first = nullptr;
    other.last = nullptr;
    other.m_size = 0;
    return *this;
}

template<typename T>
void List<T>::add(T elem, size_t index){
	if(index > m_size) index = m_size;

	Node* phi = new Node(std::move(elem));
	
	if(m_size == 0){

		first = last = phi;

		m_size++; return;

	}

	if(index == m_size){
		last->next = phi;
		phi->previous = last;
		last = phi;

		m_size++; return;
	}

	if (index == 0) {
    	phi->next = first;
    	first->previous = phi;
    	first = phi;
    	
		m_size++; return;
	}

	Node* itr = node_at(index);

	if(itr->previous){
		itr->previous->next = phi;
		phi->previous = itr->previous;
	}

	phi->next = itr;
	itr->previous = phi;

	m_size++;
};

template<typename T>
void List<T>::remove(size_t index){
	if(index >= m_size) index = m_size-1;

	if(m_size == 0) return;

	if(first == last){
		delete first;

		first = nullptr;
		last = nullptr;

		m_size = 0; return;

	};

	Node* itr = node_at(index);

	if(itr->next)
		itr->next->previous = itr->previous;
	else
		last = itr->previous;
	if(itr->previous)
		itr->previous->next = itr->next;
	else
		first = itr->next;
	
	delete itr; m_size--;
};

template<typename T>
void List<T>::replace(T elem, size_t index){
	if(index > m_size-1) throw std::out_of_range("List::replace index our of range");

	node_at(index)->element = std::move(elem);
};

template<typename T>
T List<T>::get(size_t index) const{
	if(index > m_size-1) throw std::out_of_range("List::get index our of range");

	return node_at(index)->element;
};

template<typename T>
typename List<T>::Node* List<T>::node_at(size_t index){
	if(index > m_size-1) throw std::out_of_range("List::node_at index our of range");

	Node* itr;
	if(index < m_size/2){

		itr = first;

		for(size_t i = 0; i < index; i++){
			itr = itr->next;
		}

	}else{

		itr = last; 

		for(size_t i = m_size-index-1; i > 0; i--){
			itr = itr->previous;
		}

	};

	return itr;
};

template<typename T>
const typename List<T>::Node* List<T>::node_at(size_t index) const{
	if(index > m_size-1) throw std::out_of_range("List::node_at index our of range");

	if(index < m_size/2){

		const Node* itr = first;

		for(size_t i = 0; i < index; i++){
			itr = itr->next;
		}

		return itr;

	}else{

		const Node* itr = last; 

		for(size_t i = m_size-index-1; i > 0; i--){
			itr = itr->previous;
		}

		return itr;

	};
};

template<typename T>
size_t List<T>::size() const{
	return m_size;
};

template<typename T>
void List<T>::clear() noexcept{
	for(Node* itr = first; itr != nullptr;){
		Node* next = itr->next;
		delete itr;
		itr = next;
	}

	first = nullptr;
	last = nullptr;
	m_size = 0;
}

template<typename T>
List<T>::~List(){
	clear();
};
