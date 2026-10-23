#pragma once

#include <iostream>

#include "SetHash.h"

template<typename T> class MeasurableSpace{
	public:
		MeasurableSpace(Set<T>, Set<Set<T>, SetHash<T>>);
		MeasurableSpace(Set<T>);

		bool isMeasurable(const Set<T>&) const;
		
		const Set<T>& UnderlyingSet() const;
		const Set<Set<T>, SetHash<T>>& SigmaAlgebra() const;
	protected:
		bool m_AllSubsets = false;

		Set<T> m_UnderlyingSet;
		Set<Set<T>, SetHash<T>> m_SigmaAlgebra;
};

#include "MeasurableSpace.tpp"
