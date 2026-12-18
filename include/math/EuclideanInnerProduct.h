#include "WeightConcepts"

template<typename T, typename W, typename N>
class EuclideanInnerProduct{
	public:
		EuclideanInnerProduct(W Weight) Weight(Weight);
	private:
		W Weight;
}

static_assert(InnerProductConcept<DenseTensor<size_t, 3>, size_t, 3>);

