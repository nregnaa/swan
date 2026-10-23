#pragma once

#include <concepts>

template<typename T>
concept MultiplicableElement = requires(T a, T b){
	T{};
	a += a * b;
};

template<typename T>
concept DivisableElement = requires(T a, T b){
	T{};
	{a / b} -> std::convertible_to<T>;
	{a == b} -> std::convertible_to<bool>;
};
