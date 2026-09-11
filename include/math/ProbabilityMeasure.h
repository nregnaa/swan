#pragma once

#include "Measure.h"

template<typename T> class ProbabilityMeasure: public Measure<Set<T>, SetHash<T>>{
	public:
		ProbabilityMeasure(const Set<T>&, const Set<Set<T>, SetHash<T>>&);
};

#include "ProbabilityMeasure.tpp"
