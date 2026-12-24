#pragma once

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "InnerProductConcept.h"

template<typename T, typename K>
class L2InnerProduct{
	public:		
		using scalar_type = K;
		using real_type = decltype(std::abs(K{}));

		K operator()(const T&) const;
		K operator()(const T&, const T&) const;
	private:
		static auto elem(const T& Maeda, size_t i){
			if constexpr(requires {Maeda.get(i);})
				return Maeda.get(i);
			else
				return Maeda[i];
		}
};

#include "L2InnerProduct.tpp"

static_assert(InnerProductConcept<L2InnerProduct<std::vector<double>, double>, std::vector<double>>);

static_assert(InnerProductConcept<L2InnerProduct<std::vector<std::complex<double>>, std::complex<double>>, std::vector<std::complex<double>>>);
