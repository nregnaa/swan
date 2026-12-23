
template<typename T> SamplingFunction<T>::SamplingFunction(const ProbabilitySpace<T>& space): m_space(space){}

template<typename T> 
void SamplingFunction<T>::operator()(const ProbabilitySpace<T>& other){
	m_space = other;
}

template<typename T>
T SamplingFunction<T>::operator()(const double u) const{
    Set<T> omega = m_space.UnderlyingSet();

    if (omega.size() == 0)
        throw std::runtime_error("Samplingfunction: Cannot sample from empty state space");

    if (u < 0.0 || u >= 1.0)
        throw std::out_of_range("Samplingfunction: 'u' must satisfy 0 <= u < 1");

    size_t index = static_cast<std::size_t>(u * omega.size());

    auto itr = omega.begin();

    for (std::size_t i = 0; i < index; ++i)
        ++itr;

    return *itr;
}

