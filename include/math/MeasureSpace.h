#pragma once

#include "MeasurableSpace.h"
#include "Measure.h"

template<typename T, typename M>
class MeasureSpace : public MeasurableSpace<T>{
	public:
		MeasureSpace(Set<T>, Set<Set<T>, SetHash<T>>);
		explicit MeasureSpace(Set<T>);

		double measure(const Set<T>&) const;
	protected:
		M m_measure;
};

#include "MeasureSpace.tpp"
