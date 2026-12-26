#pragma once

#include <climits>
#include <SDL.h>
#include <vector>
#include "TerrainObserver.h"
#include "RendererConcept.h"

class TerrainRenderer{
	public:
		void draw(SDL_Renderer&, const TerrainObserver::Snapshot&);
	private:
		void generateMesh(size_t rows, size_t columns);
		SDL_Color getColor() const;
};

static_assert(RendererConcept<TerrainRenderer, TerrainObserver::Snapshot>);
