#pragma once

#include <cstddef>
#include <functional>
#include "Set.h"

template<typename T>
struct SetHash{
	size_t operator()(const Set<T>& set) const{
		size_t res = 0;

		for(const T& element : set){
			size_t h = std::hash<T>{}(element);

			h ^= h >> 16;
			h *= 0x85ebca6b;
			h ^= h >> 13;

			res += h;
		}

		return res;
	}
};
