#pragma once

#include <concepts>
#include <cstddef>
#include <array>

template<typename Tensor, typename T, size_t rank>
concept TensorConcept = requires(
	Tensor tensor,
	const Tensor const_tensor,
	std::array<size_t, rank> index,
	std::array<size_t, rank> domain,
	const T& element
){
	Tensor(domain);

	{const_tensor.size()} -> std::same_as<size_t>;
	{const_tensor.get(index)} -> std::convertible_to<T>;
	{tensor.set(index, element)} -> std::same_as<void>;
};
