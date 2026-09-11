
template<typename T, typename Hash>
double Measure<T, Hash>::operator()(const T& element) const{
	const double* res = measures.get(element);

	if(res != nullptr)
		return *res;
	
	return 0;
}
