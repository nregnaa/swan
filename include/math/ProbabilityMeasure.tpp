
template<typename T> 
ProbabilityMeasure<T>::ProbabilityMeasure(const Set<T>& UnderlyingSet):
	m_count(UnderlyingSet.size())
{
	if(m_count == 0)
		throw std::invalid_argument("Empty sample space");
}

template<typename T>
double ProbabilityMeasure<T>::operator()(const Set<T>& event) const{
	return static_cast<double>(event.size()) / m_count;
}
