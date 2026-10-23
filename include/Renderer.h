#pragma once

#include<iostream>
#include<SDL.h>
#include<SDL_image.h>

class Renderer{

	public:

		Renderer(SDL_Window* wind){
			ren = SDL_CreateRenderer(wind, -1, SDL_RENDERER_ACCELERATED); 

			SDL_SetRenderDrawColor(ren, 0xFF, 0xFF, 0xFF, 0xFF);
		};

		~Renderer(){
			SDL_DestroyRenderer(ren); ren = nullptr;
		};

	private:

		SDL_Renderer* ren=nullptr;

};
