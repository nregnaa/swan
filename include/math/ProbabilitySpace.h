#pragma once

#include "MeasureSpace.h"
#include "ProbabilityMeasure.h"

template<typename T> class ProbabilitySpace: public MeasureSpace<T, ProbabilityMeasure<T>>{
	public:
		using MeasureSpace<T, ProbabilityMeasure<T>>::MeasureSpace;
};
