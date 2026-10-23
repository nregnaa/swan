
template<typename T, typename M>
MeasureSpace<T, M>::MeasureSpace(Set<T> UnderlyingSet, Set<Set<T>, SetHash<T>> algebra): 
	MeasurableSpace<T>(std::move(UnderlyingSet), 
	std::move(algebra)), 
	m_measure(this->m_UnderlyingSet)
{}

template<typename T, typename M>
MeasureSpace<T, M>::MeasureSpace(Set<T> UnderlyingSet):
	MeasurableSpace<T>(std::move(UnderlyingSet)),
	m_measure(this->m_UnderlyingSet)
{}

template<typename T, typename M>
double MeasureSpace<T, M>::measure(const Set<T>& set) const{
	if(!this->isMeasurable(set))
		throw std::invalid_argument("Event is not measurable.");

	return m_measure(set);
};
