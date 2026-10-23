#pragma once

#include <cstddef>
#include <stdexcept>
#include "HashMap.h"
#include "TensorConcept.h"

template<typename T, size_t rank>
class HashTensor{
	public:
		HashTensor(std::array<size_t, rank>);

		size_t size() const;
		T get(std::array<size_t, rank>) const;
		void set(std::array<size_t, rank>, const T&);

	private:
		struct IndexHash{
			size_t operator()(const std::array<size_t, rank>& index) const {
				size_t res = 0;

				for(size_t itr : index){
					res ^= m_hash(itr)
						+ size_t{0x9e3779b9}
						+ (res << 6)
						+ (res >> 2);
				}

				return res;
			};

			std::hash<size_t> m_hash;
		};

		void guard(const std::array<size_t, rank>& index) const {
			for(size_t i = 0; i < rank; i++){
				if(index[i] >= m_domain[i])
					throw std::out_of_range("Tensor index out of range.");
			}
		}

		HashMap<std::array<size_t, rank>, T, IndexHash> m_map;

		std::array<size_t, rank> m_domain;

		size_t m_size;
};

#include "HashTensor.tpp"

static_assert(TensorConcept<HashTensor<size_t, 3>, size_t, 3>);
