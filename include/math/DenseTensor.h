#pragma once

#include <vector>
#include <cstddef>
#include "TensorConcept.h"

template<typename T, size_t rank>
class DenseTensor{
	public:
		DenseTensor(std::array<size_t, rank>);

		size_t size() const;
		T get(std::array<size_t, rank>) const;
		void set(std::array<size_t, rank>, const T&);

	private:
		std::vector<T> m_storage;

		std::array<size_t, rank> m_domain;

		std::array<size_t, rank> m_strides;
};

#include "DenseTensor.tpp"

static_assert(TensorConcept<DenseTensor<size_t, 3>, size_t, 3>);
