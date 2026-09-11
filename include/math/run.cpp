#include <iostream>
#include "SamplingFunction.h"
#include "random"

int main(){
	Set<int> omega{1,2,3,4,5,6};
	Set<Set<int>, SetHash<int>> algebra{{1,3}, {2,3}, {1,4}};
	ProbabilitySpace<int> curlyP(omega, algebra);
	SamplingFunction G(curlyP);

	std::random_device rd;
	std::mt19937 gen(rd());

	std::uniform_real_distribution<double> distrib(0.0, 1.0);

	for(int i = 0; i < 10; i++){
		printf("%d, ", G(distrib(gen)));
	}
};
