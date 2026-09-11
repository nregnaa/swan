
template<typename T, typename M>
MeasureSpace<T, M>::MeasureSpace(Set<T> UnderlyingSet, Set<Set<T>, SetHash<T>> algebra): MeasurableSpace<T>(std::move(UnderlyingSet), std::move(algebra)), m_measure(this->m_UnderlyingSet, this->m_SigmaAlgebra){
}

template<typename T, typename M>
double MeasureSpace<T, M>::measure(const Set<T>& set) const{
	return m_measure(set);
};
