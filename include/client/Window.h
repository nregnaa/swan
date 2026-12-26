#pragma once

#include "ApplicationConcept.h"
#include "StateConcept.h"
#include "RendererConcept.h"

template<ApplicationConcept Application, StateConcept State, typename Renderer>
requires RendererConcept<Renderer, typename State::Snapshot> && std::constructible_from<State, Application&>
class Window{

	public:

		Window(const Application&); 

		bool init();
		void update(SDL_Event&);
		void render();
		void close();
	
	private:
		Application& app;
		State state;
		Renderer renderer;

		SDL_Window* wind = nullptr;
		SDL_Renderer* ren = nullptr;
};

#include "Window.tpp"
