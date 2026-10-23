#pragma once

#include "Measure.h"

template<typename T> class ProbabilityMeasure: public Measure<Set<T>, SetHash<T>>{
	public:
		explicit ProbabilityMeasure(const Set<T>&);
		double operator()(const Set<T>& event) const;
	private:
		size_t m_count;
};

#include "ProbabilityMeasure.tpp"
