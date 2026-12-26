#pragma once

#include <random>
#include <cstdint>
#include <utility>
#include <algorithm>
#include <cmath>
#include "ApplicationConcept.h"
#include "math/Matrix.h"

class StochasticTerrain{
	public:
		StochasticTerrain(size_t n, size_t m, size_t levels = 10, double p = 0.35):
			m_levels(levels),
			m_p(p), m_q(-std::expm1(-p)),
			m_next(n, m), m_terrain(n, m),
			m_rng(std::random_device{}())
		{
			if(!levels || !std::isfinite(p) || p < 0 || p + m_q > 1)
				throw std::invalid_argument("Invalid levels or transition probability.");
			for(size_t i = 0; i < n; ++i)
				for(size_t j = 0; j < m; ++j)
					m_terrain.set(i, j, static_cast<double>(levels / 2));
		}

		size_t levels() const noexcept { return m_levels; }
		std::uint64_t step() const noexcept { return m_step; }

		void update(){
			const size_t n = m_terrain.rows();
			const size_t m = m_terrain.columns();


			std::uniform_real_distribution<double> dist(0.0, 1.0);

			for(size_t i = 0; i < n; i++){
				for(size_t j = 0; j < m; ++j){
					double sum = 0.0;
					int count = 0;
					if(i > 0){
						sum += m_terrain.get(i - 1, j); count++;
					}
					if(i + 1 < n){
						sum += m_terrain.get(i + 1, j); count++;
					}
					if(j > 0){
						sum += m_terrain.get(i, j - 1); count++;
					}
					if(j + 1< m){
						sum += m_terrain.get(i, j + 1); count++;
					}

					long rounded = (count > 0) ? std::lround(sum/count) : std::lround(m_terrain.get(i, j));

					size_t state = static_cast<size_t>(std::clamp<long>(rounded, 0, static_cast<long>(m_levels - 1)));

					double u = dist(m_rng);

					if(u < m_q){
    					if(state > 0)
        					--state;
					}
					else if(u < m_q + m_p){
    					if(state + 1 < m_levels)
        					++state;
					}

					m_next.set(i, j, static_cast<double>(state));
				}
			}

			std::swap(m_terrain, m_next);
			++m_step;
		}

		const Matrix<double>& getTerrain() const noexcept{
			return m_terrain;
		};

	private:
		size_t m_levels;
		double m_p, m_q;
		std::uint64_t m_step = 0;
		Matrix<double> m_next;
		Matrix<double> m_terrain;
		std::mt19937 m_rng;
};

static_assert(ApplicationConcept<StochasticTerrain>);
