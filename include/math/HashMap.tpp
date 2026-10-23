
template<typename K, typename T, typename Hash>
void HashMap<K, T, Hash>::set(const K& key, const T& value){
	table.remove(Pair{key, T{}});
	table.add(Pair{key, value});
};

template<typename K, typename T, typename Hash>
void HashMap<K, T, Hash>::remove(const K& key){
	table.remove(Pair{key, T{}});
};

template<typename K, typename T, typename Hash>
T* HashMap<K, T, Hash>::get(const K& key){
	Pair* res = table.get(Pair{key, T{}});

	if(res == nullptr)
		return nullptr;

	return &res->value;
};

template<typename K, typename T, typename Hash>
const T* HashMap<K, T, Hash>::get(const K& key) const{
	const Pair* res = table.get(Pair{key, T{}});

	if(res == nullptr)
		return nullptr;

	return &res->value;
};

template<typename K, typename T, typename Hash>
size_t HashMap<K, T, Hash>::count() const{
	return table.count();
}

template<typename K, typename T, typename Hash>
size_t HashMap<K, T, Hash>::capacity() const{
	return table.capacity();
}
