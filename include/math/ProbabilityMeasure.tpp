
template<typename T> ProbabilityMeasure<T>::ProbabilityMeasure(const Set<T>& UnderlyingSet, const Set<Set<T>, SetHash<T>>& SigmaAlgebra){
	for(const Set<T>& itr : SigmaAlgebra){
		this->measures.add(static_cast<double>(itr.size())/UnderlyingSet.size(), itr);
	}
}
