#pragma once

#include <stdexcept>
#include <sstream>
#include "HashTensor.h"
#include "List.h"
#include "MatrixConcepts.h"

template<typename T, typename Tensor = DenseTensor<T, 2>> 
requires TensorConcept<Tensor, T, 2>
class Matrix{
	public:
		Matrix(char, int);
		Matrix(size_t, size_t);
		Matrix(std::initializer_list<T> values);
		Matrix(std::initializer_list<std::initializer_list<T>> values);
		
		T get(const size_t&, const size_t&) const;
		void set(const size_t&, const size_t&, const T&);
		std::string toString() const;
		size_t rows() const;
		size_t columns() const;
		void zeroSmallEntries(const T&);
		
		Matrix<T, Tensor> inverse() const;
		Matrix<T, Tensor> transpose() const;
		Matrix<T, Tensor> operator+(const Matrix&) const;
		Matrix<T, Tensor> operator-(const Matrix&) const;
		Matrix<T, Tensor> operator*(const Matrix&) const
			requires MultiplicableElement<T>;
		Matrix<T, Tensor> operator*(const T&) const
			requires MultiplicableElement<T>;
		Matrix<T, Tensor> operator/(const T&) const
			requires DivisableElement<T>;
	private:
		Tensor m_tensor;

		size_t m_row_c;
		size_t m_column_c;
};

#include "Matrix.tpp"
#include "MatrixFunctions.tpp"
