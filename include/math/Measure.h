#pragma once

#include "Set.h"
#include "HashMap.h"

template<typename T, typename Hash = std::hash<T>> class Measure{
	public:
		double operator()(const T&) const;

		virtual ~Measure() = default;
	protected:
		Measure() = default;

		HashMap<T, double, Hash> measures;
};

#include "Measure.tpp"
