
template<typename T, typename K>
K L2InnerProduct<T, K>::operator()(const T& zeta, const T& x) const{
	if constexpr(requires {zeta.size();}){
		K res{};

		if(zeta.size() != x.size())
			throw std::invalid_argument("");

		if constexpr(requires(size_t i) {zeta.get({i});})
			for(size_t i = 0; i < zeta.size(); i++)
				res += conjugate(zeta.get(i))*x.get(i);
		else if constexpr(requires(size_t i) {zeta[i];})
			for(size_t i = 0; i < zeta.size(); i++)
				res += conjugate(zeta[i])*x[i];
		else
			static_assert(false, "");
		
		return res;
	}else{
		return conjugate(zeta)*x;
	}
};
