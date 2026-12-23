
#include <iostream>
#include <cmath>
#include <numbers>

template<std::floating_point T>
T standard_sigmoid(const T& x){
	return T{1}/(T{1}+std::exp(-x));
}

template<std::floating_point T>
std::vector<T> softmax(const std::vector<T>& var){
	T sum = T{};

	for(T elem : var)
		sum += std::exp(elem);

	std::vector<T> res(var.size());

	for(size_t i; i < res.size(); i++)
		res[i] = std::exp(var[i]) / sum;

	return res;
}
