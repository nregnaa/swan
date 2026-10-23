#include <cstddef>
#include "TensorConcept.h"

template<typename T, size_t rank>
class DenseTensor{
	public:
		DenseTensor(std::array<size_t, rank>);

		size_t size();
		T get(std::array<size_t, rank>);
		void set(std::array<size_t, rank>, T);

	private:
		HashMap<size_t, T> m_tensor;
}

static_assert(TensorConcept<DenseTensor<size_t>>, size_t)
