#pragma once

#include <concepts>
#include <cmath>
#include "math/Matrix.h"
#include "math/L2InnerProduct.h"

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

//template<std::floating_point T, typename Tensor>
//requires TensorConcept<Tensor, T, 2>
//std::pair<Matrix<T, Tensor>, Matrix<T, Tensor>> Cholesky(const Matrix<T, Tensor>& A, T tolerance){
//	if(!isSquare(A))
//		throw std::invalid_argument("Matrix is not square.");

//	size_t n = A.columns();

//	Matrix<T, Tensor> A_(A);
//	Matrix<T, Tensor> D = identity<T, Tensor>(n);
//	Matrix<T, Tensor> L = identity<T, Tensor>(n);

//	for(size_t k = 0; k < n; k++){
//		if(std::abs(A_.get(k,k)) <= tolerance)
//			throw std::invalid_argument("Zero or small pivot, LU requires pivoting.");
//		for(size_t i = k + 1; i < n; i++){
//			T phi = A_.get(i,k)/A_.get(k,k);
//			L.set(i,k, phi);

//			for(size_t j = k + 1; j < n; j++)
//				U.set(i,j,U.get(i,j) - phi * U.get(k,j));

//			U.set(i, k, T{}); 
//		}
//	}
//
//	return {L, D};
//}

template<std::floating_point T, typename Tensor>
requires TensorConcept<Tensor, T, 2>
std::pair<Matrix<T, Tensor>, Matrix<T, Tensor>> QR(const Matrix<T, Tensor>& A, T tolerance){
	if(A.rows() < A.columns())
		throw std::invalid_argument("Matrix invalid proportions.");
	
	if(tolerance < T{})
		throw std::invalid_argument("Negative tolerance.");

	size_t m = A.columns();

	Matrix<T, Tensor> Q(A);
	Matrix<T, Tensor> R(m, m);

	L2InnerProduct<Column<Matrix<T, Tensor>>, T> product;

	for(size_t i = 0; i < m; i++){
		Column q(Q, i);
		
		for(size_t k = 0; k < i; k++){
			Column p(Q, k);
			T Maeda = product(p, q);
			R.set(k, i, Maeda);
			q -= Maeda*p;
		}

		T norm = std::sqrt(product(q));

		if(norm <= tolerance)
			throw std::invalid_argument("Matrix rank deficient.");
		
		R.set(i, i, norm);

		for(size_t j = 0; j < q.size(); j++)
			q.set(j, q.get(j) / norm);
	}

	return {Q, R};
}
