#pragma once
#include "StateConcept.h"
#include "applications/StochasticTerrain.h"

template<ApplicationConcept Application>
class TerrainObserver {
public:
    struct Snapshot{
        std::uint64_t step;
        Matrix<double> Context; 
		size_t levels;
    };

    bool init(){ 
		return true; 
	}
    Snapshot snapshot(const Application& app) const{
        return {app.step(), app.getTerrain(), app.levels()};
    }
    void close(){}
};

static_assert(StateConcept<TerrainObserver>);
