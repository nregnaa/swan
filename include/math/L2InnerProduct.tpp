
template<typename T, typename K>
K L2InnerProduct<T, K>::operator()(const T& zeta) const{
	return (*this)(zeta, zeta);
}

template<typename T, typename K>
K L2InnerProduct<T, K>::operator()(const T& zeta, const T& x) const{
	if constexpr(requires {zeta.size();}){
		K res{};

		if(zeta.size() != x.size())
			throw std::invalid_argument("");

		for(size_t i = 0; i < zeta.size(); i++)
			res += conjugate(elem(zeta, i))*elem(x, i);
		
		return res;
	}else{
		return conjugate(zeta)*x;
	}
};
