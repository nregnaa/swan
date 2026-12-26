#pragma once

#include <StateConcept.h>
#include <vector>
#include "math/Matrix.h"

class ObserverState{
	public:
		struct Snapshot{
			std::uint64_t step;
			Matrix<uint8_t> Context;
		};

		bool init();
		Snapshot snapshot(const Application&) const;
		void close();
	private:

};

#include "ObserverState.tpp"

static_assert(StateConcept<ObserverState>);
