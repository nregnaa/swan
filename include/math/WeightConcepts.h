#pragma once

#include <concepts>

template<typename T, typename Tensor>
concept MultivariableOrScalar =
	std::convertible_to<W, double> ||
	std::invocable<W, Tensor> && 
	std::convertible_to<std::invoke_result_t<T, Tensor>, double>;

template<typename InnerProduct, typename W>
bool isHermitian(const InnerProduct product, const W& weight){
	if constexpr(requires {typename RawT::value_type; obj.real(); obj.imag();} && std::is_same_v<RawT, std::complex<typename RawT::value_type>>)
		return std::abs(obj.imag()) <= 1e-10;

	for()
}
