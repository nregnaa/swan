#pragma once

#include <concepts>
#include <cmath>

template<typename T>
bool singular(){
	return true;
}

template<typename T, typename Tensor>
requires TensorConcept<Tensor, T, 2>
bool isSquare(const Matrix<T, Tensor>& A){
	if(A.columns() != A.rows())
		return false;
	return true;
}

template<typename T, typename Tensor>
requires TensorConcept<Tensor, T, 2>
bool nonzeroDiagonal(const Matrix<T, Tensor>& A, T tolerance){
	size_t n;
	if(A.rows() < A.columns())
		n = A.rows();
	else
		n = A.columns();
	for(int i = 0; i < n; i++){
		if(A.get(n,n) <= tolerance)
			return false;
	return true;
}

template<typename T, typename Tensor = HashTensor<T, 2>>
	requires TensorConcept<Tensor, T, 2> && requires{T{}; T{1};}
Matrix<T, Tensor> identity(size_t n){
	Matrix<T, Tensor> res(n,n);

	for(size_t i = 0; i < n; i++)
		res.set(i,i,T{1});
	
	return res;
}

template<std::floating_point T, typename Tensor>
requires TensorConcept<Tensor, T, 2>
std::pair<Matrix<T, Tensor>, Matrix<T, Tensor>> LU(const Matrix<T, Tensor>& A, T tolerance){
	if(!isSquare(A))
		throw std::invalid_argument("Matrix is not square.");

	size_t n = A.columns();

	Matrix<T, Tensor> U(A);
	Matrix<T, Tensor> L = identity<T, Tensor>(n);

	for(size_t k = 0; k < n; k++){
		if(std::abs(U.get(k,k)) <= tolerance)
			throw std::invalid_argument("Zero or small pivot, LU requires pivoting.");
		for(size_t i = k + 1; i < n; i++){
			T phi = U.get(i,k)/U.get(k,k);
			L.set(i,k, phi);

			for(size_t j = k + 1; j < n; j++)
				U.set(i,j,U.get(i,j) - phi * U.get(k,j));

			U.set(i, k, T{}); 
		}
	}

	return {L, U};
}

template<std::floating_point T, typename Tensor>
requires TensorConcept<Tensor, T, 2>
std::pair<Matrix<T, Tensor>, Matrix<T, Tensor>> Cholesky(const Matrix<T, Tensor>& A, T tolerance){
	if(!isSquare(A))
		throw std::invalid_argument("Matrix is not square.");

	size_t n = A.columns();

	Matrix<T, Tensor> A_(A);
	Matrix<T, Tensor> D = identity<T, Tensor>(n);
	Matrix<T, Tensor> L = identity<T, Tensor>(n);

	for(size_t k = 0; k < n; k++){
		if(std::abs(U.get(k,k)) <= tolerance)
			throw std::invalid_argument("Zero or small pivot, LU requires pivoting.");
		for(size_t i = k + 1; i < n; i++){
			T phi = U.get(i,k)/U.get(k,k);
			L.set(i,k, phi);

			for(size_t j = k + 1; j < n; j++)
				U.set(i,j,U.get(i,j) - phi * U.get(k,j));

			U.set(i, k, T{}); 
		}
	}

	return {L, D};
}

template<std::floating_point T, typename Tensor>
requires TensorConcept<Tensor, T, 2>
std::pair<Matrix<T, Tensor>, Matrix<T, Tensor>> QR(const Matrix<T, Tensor>& A, T tolerance){
	if(!isSquare(A))
		throw std::invalid_argument("Matrix is not square.");

	size_t n = A.rows();
	size_t m = A.columns();

	Matrix<T, Tensor> Q(A);
	Matrix<T, Tensor> R(m, m);

	for(size_t i = 0; i < n; i++){
		for(size_t k = 0; k < m; k++){

		}
	}

	return {Q, R};
}
