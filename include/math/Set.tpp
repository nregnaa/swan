
template<typename T, typename Hash>
Set<T, Hash>::Set(): hashtable(){
}

template<typename T, typename Hash>
Set<T, Hash>::Set(std::initializer_list<T> elements): 
	hashtable()
{
    for(const T& element : elements)
        hashtable.add(element);
}

template<typename T, typename Hash>
Set<T, Hash>& Set<T, Hash>::operator+=(const Set<T, Hash>& other){
    for(const T& element : other){
        add(element);
    }

    return *this;
}

template<typename T, typename Hash>
Set<T, Hash> Set<T, Hash>::operator+(const Set<T, Hash>& other) const{
    Set<T, Hash> result(*this);
    result += other;
    return result;
}

template<typename T, typename Hash>
void Set<T, Hash>::add(const T& element){
	hashtable.add(element);
}

template<typename T, typename Hash>
void Set<T, Hash>::remove(const T& element){
	hashtable.remove(element);
}

template<typename T, typename Hash>
bool Set<T, Hash>::has(const T& element) const{
	return hashtable.has(element);
}

template<typename T, typename Hash>
size_t Set<T, Hash>::size() const{
	return hashtable.count();
}

template<typename T, typename Hash>
bool Set<T, Hash>::operator==(const Set<T, Hash>& other) const{
	if(hashtable.count() != other.hashtable.count()) 
		return false;

	for(const T& element : *this){
		if(!other.has(element))
			return false;
	}

	return true;
};

template<typename T, typename Hash>
bool Set<T, Hash>::operator!=(const Set<T, Hash>& other) const {
    return !(*this == other);
}

template<typename T, typename Hash>
typename Set<T, Hash>::Iterator Set<T, Hash>::begin() {
    return hashtable.begin();
}

template<typename T, typename Hash>
typename Set<T, Hash>::Iterator Set<T, Hash>::end() {
    return hashtable.end();
}

template<typename T, typename Hash>
typename Set<T, Hash>::Iterator Set<T, Hash>::begin() const{
    return hashtable.begin();
}

template<typename T, typename Hash>
typename Set<T, Hash>::Iterator Set<T, Hash>::end() const{
    return hashtable.end();
}
