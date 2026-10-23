
template<typename T, typename Tensor>
requires TensorConcept<Tensor, T, 2>
Matrix<T, Tensor>::Matrix(char type, int size):
    Matrix(static_cast<size_t>(size), static_cast<size_t>(size))
{
    if(type == 'i' || type == 'I'){
        for(size_t i = 0; i < m_row_c; ++i)
            set(i, i, T{1});
    }
}

template<typename T, typename Tensor>
requires TensorConcept<Tensor, T, 2>
Matrix<T, Tensor>::Matrix(size_t rows, size_t columns):
    m_tensor(std::array<size_t, 2>{rows, columns}),
    m_row_c(rows),
    m_column_c(columns)
{}

template<typename T, typename Tensor>
requires TensorConcept<Tensor, T, 2>
Matrix<T, Tensor>::Matrix(std::initializer_list<T> values):
	Matrix(values.size(), size_t{1})
{
	size_t i = 0;

	for(const T& value : values)
		set(i++, 0, value);
}

template<typename T, typename Tensor>
requires TensorConcept<Tensor, T, 2>
Matrix<T, Tensor>::Matrix(std::initializer_list<std::initializer_list<T>> values):
	Matrix(values.size(), [&]{
		size_t columns = 1;
		for(const auto &row : values){
			if(row.size() > columns)
				columns = row.size();
		}
		return columns;
	}())
{
	size_t i = 0;

	for(const auto& row : values){
		size_t j = 0;

		for(const T& value : row)
			set(i, j++, value);
		i++;
	}
}

template<typename T, typename Tensor>
requires TensorConcept<Tensor, T, 2>
T Matrix<T, Tensor>::get(const size_t& n, const size_t& m) const{
	if(n >= m_row_c || m >= m_column_c) throw std::invalid_argument("Matrix dimensions do not match");;

	return m_tensor.get({n, m});
}

template<typename T, typename Tensor>
requires TensorConcept<Tensor, T, 2>
void Matrix<T, Tensor>::set(const size_t& n, const size_t& m, const T& element){
	if(n >= m_row_c || m >= m_column_c) throw std::invalid_argument("Matrix dimensions do not match");

	m_tensor.set({n, m}, element);
}

template<typename T, typename Tensor>
requires TensorConcept<Tensor, T, 2>
std::string Matrix<T, Tensor>::toString() const {
    std::ostringstream out;

    for (size_t i = 0; i < m_row_c; i++) {
        for (size_t j = 0; j < m_column_c; j++) {
            out << get(i, j) << ' ';
        }
        out << '\n';
    }

    return out.str();
}

template<typename T, typename Tensor>
requires TensorConcept<Tensor, T, 2>
size_t Matrix<T, Tensor>::rows() const {
	return m_row_c;
}

template<typename T, typename Tensor>
requires TensorConcept<Tensor, T, 2>
size_t Matrix<T, Tensor>::columns() const {
	return m_column_c;
}

template<typename T, typename Tensor>
requires TensorConcept<Tensor, T, 2>
void Matrix<T, Tensor>::zeroSmallEntries(const T& threshold){
	if(threshold < T{})
		throw std::invalid_argument("Threshold must be nonnegative.");

	for(size_t i = 0; i < m_row_c; i++){
		for(size_t j = 0; j < m_column_c; j++){
			if(std::abs(get(i, j)) < threshold)
				set(i, j, T{});
		}
	}
}

template<typename T, typename Tensor>
requires TensorConcept<Tensor, T, 2>
Matrix<T, Tensor> Matrix<T, Tensor>::transpose() const{
	Matrix<T, Tensor> res(m_column_c, m_row_c);

	for(size_t i = 0; i < m_row_c; i++){
		for(size_t j = 0; j < m_column_c; j++){
			res.set(j, i, get(i, j));
		}
	}

	return res;
}

template<typename T, typename Tensor>
requires TensorConcept<Tensor, T, 2>
Matrix<T, Tensor> Matrix<T, Tensor>::operator+(const Matrix& other) const{
	Matrix<T, Tensor> res = *this;

	for(size_t i = 0; i < m_row_c; i++){
		for(size_t j = 0; j < m_column_c; j++){
			T harris = get(i, j) + other.get(i, j);
			res.set(i, j, harris);
		}
	}

	return res;
}

template<typename T, typename Tensor>
requires TensorConcept<Tensor, T, 2>
Matrix<T, Tensor> Matrix<T, Tensor>::operator-(const Matrix& other) const{
	Matrix<T, Tensor> res = *this;

	for(size_t i = 0; i < m_row_c; i++){
		for(size_t j = 0; j < m_column_c; j++){
			T harris = get(i, j) - other.get(i, j);
			res.set(i, j, harris);
		}
	}

	return res;
}

template<typename T, typename Tensor>
requires TensorConcept<Tensor, T, 2>
Matrix<T, Tensor> Matrix<T, Tensor>::operator*(const Matrix& other) const
	requires MultiplicableElement<T>
{
	size_t n = this->m_row_c;
	size_t m = this->m_column_c;
	size_t k = other.columns();

	if(m != other.rows())
		throw std::invalid_argument("incompatible matrix dimensions.");

	Matrix<T, Tensor> res(n, k);

	for(size_t i = 0; i < n; i++){
		for(size_t j = 0; j < k; j++){
			T val{};
			
			for(size_t l = 0; l < m; l++){
				val += this->get(i, l)*other.get(l, j);
			}

			res.set(i, j, val);
		}
	}

	return res;
}

template<typename T, typename Tensor>
requires TensorConcept<Tensor, T, 2>
Matrix<T, Tensor> Matrix<T, Tensor>::operator*(const T& scalar) const
	requires MultiplicableElement<T>
{
	Matrix<T, Tensor> res = *this;
	
	for(size_t i = 0; i < m_row_c; i++){
		for(size_t j = 0; j < m_column_c; j++){
			T harris = get(i, j) * scalar;
			res.set(i, j, harris);
		}
	}

	return res;
}

template<typename T, typename Tensor>
requires TensorConcept<Tensor, T, 2>
Matrix<T, Tensor> Matrix<T, Tensor>::operator/(const T& scalar) const
	requires DivisableElement<T>
{
	Matrix<T, Tensor> res = *this;

	if(scalar == T{})
		throw std::invalid_argument("Not divisbable by 0/null or equivalent.");

	for(size_t i = 0; i < m_row_c; i++){
		for(size_t j = 0; j < m_column_c; j++){
			T harris = get(i, j) / scalar;
			res.set(i, j, harris);
		}
	}

	return res;
}
