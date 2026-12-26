#include <chrono>
#include <algorithm>
#include <random>
#include "numerics/Factorizations.h"

struct SamplePoint{
	Matrix<double> Q;
	Matrix<double> R;
	std::chrono::duration<double> time;
};

std::vector<double> vector_rv(size_t size, int min, int max){
	static std::mt19937 gen(std::random_device{}());
	std::uniform_int_distribution<int> dist(min, max);
	std::vector<double> res(size);
	std::generate(res.begin(), res.end(), [&](){return dist(gen);});
	return res;
}

Matrix<double> matrix_rv(size_t size, int min, int max){
	std::vector<std::vector<double>> haedris(size);
	for(size_t i = 0; i < haedris.size(); i++){
		haedris[i] = vector_rv(size, min, max);
	}
	return Matrix<double>(haedris);
}

int main(int argv, char* argc[]){
	
	std::array<size_t, 4> sizes = {64, 128, 256, 512};
	size_t samples = 10;

	using Clock = std::chrono::steady_clock;
	using Duration = std::chrono::duration<double, std::micro>;

	for(size_t size : sizes){
		Duration time;

		for(size_t i = 0; i < samples; i++){
			auto sample_point = matrix_rv(size, 1, 100);
			auto start = Clock::now();
			QR(sample_point, 1e-10);
			auto end = Clock::now();
			time += end - start;
		}
        std::cout << size << "x" << size
                  << " | Mean: "
                  << time.count() / samples
                  << " us\n";
	}

	return 0;
};

//:!./build/benchmark_qr
//64x64 | Mean: 1768.64 us
//128x128 | Mean: 12539.1 us
//256x256 | Mean: 101589 us
//512x512 | Mean: 1.04652e+06 us
