#pragma once

#include <climits>
#include <SDL.h>
#include <vector>
#include <stdexcept>
#include "RendererConcept.h"
#include "math/DenseTensor.h"
#include "TerrainSnapshot.h"

double scaleX = 11.0;
double scaleZ = 5.5;
double scaleHeight = 7.0;

double originX = 480;
double originY = 87;

class TerrainRenderer{
	public:
		TerrainRenderer(size_t rows, size_t columns):
			verticles({0, 0}),
			indices({0,0,0}),
			rows(rows),
			columns(columns)
		{
			generateMesh();
		};

		void draw(SDL_Renderer& ren, const TerrainSnapshot& snapshot){
			updateVerticles(snapshot);

			if(SDL_RenderGeometry(&ren, nullptr, verticles.data(), static_cast<int>(verticles.size()), indices.data(), static_cast<int>(indices.size())) < 0)
				throw std::runtime_error(SDL_GetError());
		};
	private:
		SDL_FPoint project(double x, double y, double z) const{
			return{static_cast<float>((x - z)*scaleX + originX),
					static_cast<float>((x + z)*scaleZ - y*scaleHeight + originY)
			};
		}

		void updateVerticles(const TerrainSnapshot& snapshot){
			for(size_t i = 0; i < rows; i++)
				for(size_t j = 0; j < columns; j++){
					double height = snapshot.Context.get(i, j);

					SDL_Vertex vertex{};

					vertex.position = project(j, height, i);
					double normalized = snapshot.levels > 1
    					? height / (snapshot.levels - 1)
    					: 0.0;

					Uint8 u = static_cast<Uint8>(
    					std::clamp(normalized, 0.0, 1.0) * 255.0
					);

					vertex.color = {u, u, u, 255};

					verticles.set({i, j}, vertex);
				}
		}

		void generateMesh(){
			if(rows < 2 || columns < 2)
				throw std::invalid_argument("Insufficient dimensions in TerrainRenderer::generateMesh.");

			verticles = DenseTensor<SDL_Vertex, 2>({rows, columns});

			indices = DenseTensor<int, 3>({
				rows - 1,
				columns - 1,
				6
			});

			size_t max = static_cast<size_t>(INT_MAX);
			if(verticles.size() > max || indices.size() > max)
				throw std::invalid_argument("Mesh too large to generate.");

			for(size_t i = 0; i < rows - 1; i++)
				for(size_t j = 0; j < columns - 1; j++){
					int a = verticles.offset({i, j});
					int b = verticles.offset({i, j + 1});
					int c = verticles.offset({i + 1, j});
					int d = verticles.offset({i + 1, j + 1});

					std::array<int, 6> triangle = {a, b, c, b, d, c};

					for(size_t k = 0; k < 6; k++)
    					indices.set({i, j, k}, triangle[k]);
				}
		};

		DenseTensor<SDL_Vertex, 2> verticles;
		DenseTensor<int, 3> indices;

		size_t rows = 0;
		size_t columns = 0;

		double scale = 10.0;
};

static_assert(RendererConcept<TerrainRenderer, TerrainSnapshot>);
