#pragma once

#include <stdexcept>
#include "math/ProbabilitySpace.h"

template<typename T> class SamplingFunction{
	public:
		SamplingFunction(const ProbabilitySpace<T>& space);
		void operator()(const ProbabilitySpace<T>& space);

		T operator()(const double) const;
	private:
		ProbabilitySpace<T> m_space;
};

#include "SamplingFunction.tpp"
