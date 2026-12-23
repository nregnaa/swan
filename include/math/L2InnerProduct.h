#pragma once

#include <cstddef>
#include <iostream>
#include <stdexcept>

template<typename T, typename K>
class L2InnerProduct{
	public:
		K operator()(const T&, const T&) const;
}

#include "L2InnerProduct.tpp"

static_assert(InnerProductConcept<L2InnerProduct<std::vector<double>, double>, std::vector<double>>);

static_assert(InnerProductConcept<L2InnerProduct<std::vector<std::complex<double>>, std::complex<double>>, std::vector<std::complex<double>>>);
