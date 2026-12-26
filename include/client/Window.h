#pragma once

#include "ApplicationConcept.h"
#include "StateConcept.h"
#include "RendererConcept.h"

template<ApplicationConcept Application, StateConcept State, typename Renderer>
requires RendererConcept<Renderer, typename State::Snapshot> && std::same_as<Application, typename State::Application>
class Window{

	public:

		Window(const Application&);

		bool init(), update(SDL_Event&);
		void close();
	
	private:
		Application& app;
		State state;
		Renderer renderer;

		SDL_Window* wind = nullptr;
		SDL_Renderer* ren = nullptr;
};

#include "Window.tpp"
