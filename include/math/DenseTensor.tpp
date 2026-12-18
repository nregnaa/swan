
template<typename T, size_t rank>
DenseTensor<T, rank>::DenseTensor(std::array<size_t, rank> domain):
	m_domain(domain)
{
	size_t count = 1;

	for(size_t i = rank; i > 0; i--){
		m_strides[i - 1] = count;
		
		const size_t dim = m_domain[i - 1];
		if(dim != 0 && count > std::numeric_limits<size_t>::max() / dim)
			throw std::overflow_error("Tensor dimensions overflow.");

		count *= dim;
	}

	m_storage.resize(count);
};

template<typename T, size_t rank>
size_t DenseTensor<T, rank>::size() const{
	return m_storage.size();
};

template<typename T, size_t rank>
T DenseTensor<T, rank>::get(std::array<size_t, rank> index) const{
	guard(index);

	size_t offset = 0;

	for(size_t i = 0; i < index.size(); i++)
		offset += m_strides[i]*index[i];

	return m_storage[offset];
};

template<typename T, size_t rank>
void DenseTensor<T, rank>::set(std::array<size_t, rank> index, const T& element){
	guard(index);

	size_t offset = 0;

	for(size_t i = 0; i < index.size(); i++)
		offset += m_strides[i]*index[i];

	m_storage[offset] = element;
};
