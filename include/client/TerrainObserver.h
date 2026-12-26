#pragma once
#include "StateConcept.h"
#include "applications/StochasticTerrain.h"

template<ApplicationConcept Application>
class TerrainObserver{
	public:
		explicit TerrainObserver(Application& app):
    		app(app)
		{}

    	struct Snapshot{
        	std::uint64_t step;
        	Matrix<double> Context; 
			size_t levels;
    	};

    	Snapshot snapshot() const{
        	return {app.step(), app.getTerrain(), app.levels()};
    	}

	private:
		const Application& app;
};

static_assert(StateConcept<TerrainObserver<StochasticTerrain>>);
