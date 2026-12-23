#pragma once

#include <concepts>
#include <complex>
#include <vector>

template<std::floating_point T>
constexpr T conjugate(T zeta) noexcept{
	return zeta;
};

template<std::floating_point T>
constexpr std::complex<T> conjugate(const std::complex<T>& zeta) noexcept{
	return std::conj(zeta);
};

template<typename Product, typename T>
concept InnerProductConcept = requires(
	const Product& product,
	const T& zeta,
	const T& x
){
	typename Product::scalar_type;
	typename Product::real_type;
	
	{product(zeta)} -> std::same_as<typename Product::scalar_type>;
	{conjugate(product(zeta, x))} -> std::same_as<typename Product::scalar_type>;
};
