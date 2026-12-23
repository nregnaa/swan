#pragma once

#include "Application.h"

class Window{

	public:

		Window(const Application&);

		bool init(), update(SDL_Event&);
		void close();
	
	private:
		Application& app;

		SDL_Window* wind = nullptr;
		SDL_Renderer* ren = nullptr;
};

#include "Window.tpp"
