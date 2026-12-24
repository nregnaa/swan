#include "numerics/Factorizations.h"

int main(int argv, char* argc[]){
	Matrix<double> A({{1,1,1},{1,2,3},{1,4,9}});
	auto [Q, R] = QR(A, 1e-10);

	printf("%s", Q.toString().c_str());
}
