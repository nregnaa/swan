
template<typename T, typename Tensor>
requires TensorConcept<Tensor, T, 2>
bool isSquare(const Matrix<T, Tensor>& A){
	if(A.columns() != A.rows())
		return false;
	return true;
}

template<typename T, typename Tensor>
requires TensorConcept<Tensor, T, 2>
bool hasNonzeroDiagonal(const Matrix<T, Tensor>& A, T tolerance){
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

