#pragma once

#include <vector>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include "TensorConcept.h"

template<typename T, size_t rank>
class DenseTensor{
	public:
		DenseTensor(std::array<size_t, rank>);

		size_t size() const;
		T get(std::array<size_t, rank>) const;
		void set(std::array<size_t, rank>, const T&);

		size_t offset(std::array<size_t, rank> index) const;

		T* data() noexcept;

		const T* data() const noexcept;

	private:
		void guard(const std::array<size_t, rank>& index) const {
			for(size_t i = 0; i < rank; i++){
				if(index[i] >= m_domain[i])
					throw std::out_of_range("Tensor index out of range.");
			}
		}

		std::vector<T> m_storage;

		std::array<size_t, rank> m_domain;

		std::array<size_t, rank> m_strides;
};

#include "DenseTensor.tpp"

static_assert(TensorConcept<DenseTensor<size_t, 3>, size_t, 3>);
