#pragma once

#include <StateConcept.h>

class StatsState{
	public:
		struct Snapshot{
			
		};

		bool init();
		Snapshot snapshot(const Application&) const;
		void close();
};

#include "StatsState.tpp"

static_assert(StateConcept<StatsState>);
