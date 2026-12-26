#pragma once
#include "View.h"
#include "applications/StochasticTerrain.h"
#include "TerrainSnapshot.h"
#include "TerrainRenderer.h"

template<ApplicationConcept Application>
class TerrainView : public View{
	public:
		explicit TerrainView(Application& app):
    		app(app),
			renderer(app.getTerrain().rows(), app.getTerrain().columns())
		{}

    	TerrainSnapshot snapshot() const{
        	return {app.step(), app.getTerrain(), app.levels()};
    	}

		void render(SDL_Renderer& ren) override{
			renderer.draw(ren, snapshot());
		}

		void handleEvent(const SDL_Event& event) override{
		}

	private:
		const Application& app;
		TerrainRenderer renderer;
};
