#pragma once

#include <StateConcept.h>
#include <vector>
#include "math/Matrix.h"
#include "Creature.h"

class ObserverState{
	public:
		struct Snapshot{
			std::uint64_t step;
			std::vector<Creature> creatures;
			Matrix<uint8_t> terrain;
		};

		bool init();
		Snapshot snapshot(const Application&) const;
		void close();
	private:

};

#include "ObserverState.tpp"

static_assert(StateConcept<ObserverState>);
