
template<typename T>
MeasurableSpace<T>::MeasurableSpace(Set<T> UnderlyingSet, Set<Set<T>, SetHash<T>> algebra):
	m_UnderlyingSet(UnderlyingSet),
	m_SigmaAlgebra(std::move(algebra))
{
	if(!m_SigmaAlgebra.has(Set<T>{}))
		m_SigmaAlgebra.add(Set<T>{});

	if(!m_SigmaAlgebra.has(m_UnderlyingSet))
		m_SigmaAlgebra.add(m_UnderlyingSet);

    bool changed = true;

    while (changed) {
        changed = false;

        Set<Set<T>, SetHash<T>> additions;

        for (const Set<T>& A : m_SigmaAlgebra) {
            Set<T> complement;

            for (const T& x : m_UnderlyingSet) {
                if (!A.has(x))
                    complement.add(x);
            }

            if (!m_SigmaAlgebra.has(complement))
                additions.add(complement);
        }

        for (const Set<T>& A : m_SigmaAlgebra) {
            for (const Set<T>& B : m_SigmaAlgebra) {
                Set<T> result = A + B;

                if (!m_SigmaAlgebra.has(result))
                    additions.add(result);
            }
        }

        for (const Set<T>& A : additions) {
            if (!m_SigmaAlgebra.has(A)) {
                m_SigmaAlgebra.add(A);
                changed = true;
            }
        }
    }
};

template<typename T>
const Set<T>& MeasurableSpace<T>::UnderlyingSet() const{
	return m_UnderlyingSet;
};

template<typename T>
const Set<Set<T>, SetHash<T>>& MeasurableSpace<T>::SigmaAlgebra() const{
	return m_SigmaAlgebra;
};
