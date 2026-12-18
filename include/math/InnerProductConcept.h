#pragma once

#include <concepts>
#include "WeightConcepts.h"

template<typename InnerProduct, typename Tensor, typename W, typename T>
concept InnerProductConcept = MultivariableOrScalar<W, Tensor> && requires(
	const InnerProduct product,
	const T& zeta,
	const T& x,
	W weight
){
	InnerProduct(weight);
	
	{product(zeta, x)} -> std::same_as<T>;
	{product(zeta)} -> std::same_as<T>;
};

