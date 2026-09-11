#pragma once

#include "Set.h"
#include "Map.h"

template<typename T, typename Hash = std::hash<T>> class Measure{
	public:
		double operator()(const T&) const;

		virtual ~Measure() = default;
	protected:
		Measure() = default;

		Map<double, T, Hash> measures;
};

#include "Measure.tpp"
