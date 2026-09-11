
template<typename T, typename K, typename Hash>
void Map<T, K, Hash>::add(const T& value, const K& key){
	table.add(Pair{value, key});
};

template<typename T, typename K, typename Hash>
void Map<T, K, Hash>::remove(const K& key){
	table.remove(Pair{T{}, key});
};

template<typename T, typename K, typename Hash>
T* Map<T, K, Hash>::get(const K& key){
	Pair* res = table.get(Pair{T{}, key});

	if(res == nullptr)
		return nullptr;

	return &res->value;
};

template<typename T, typename K, typename Hash>
const T* Map<T, K, Hash>::get(const K& key) const{
	const Pair* res = table.get(Pair{T{}, key});

	if(res == nullptr)
		return nullptr;

	return &res->value;
};
