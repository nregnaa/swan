
template<typename T, size_t rank>
HashTensor<T, rank>::HashTensor(std::array<size_t, rank> domain):
	m_domain(domain)
{
	m_size = 1;

	for(size_t itr : m_domain)
		m_size *= itr;
}

template<typename T, size_t rank>
size_t HashTensor<T, rank>::size() const {
	return m_size;
}

template<typename T, size_t rank>
T HashTensor<T, rank>::get(std::array<size_t, rank> index) const {
	guard(index);

	const T* res = m_map.get(index);

	return res ? *res : T{};
}

template<typename T, size_t rank>
void HashTensor<T, rank>::set(std::array<size_t, rank> index, const T& element){
	guard(index);

	m_map.set(index, element);
}
