#pragma once

#include <memory>
#include <concepts>
#include "applications/ApplicationConcept.h"
#include "View.h"

template<ApplicationConcept Application>
class Window{

	public:

		Window(Application&); 

		bool init();
		void update(SDL_Event&);
		void render();
		void close();

		template<std::derived_from<View> V>
		requires std::constructible_from<V, Application&>
		void switchView(){
			activeView = std::make_unique<V>(app);
		}
	
	private:
		Application& app;
		std::unique_ptr<View> activeView;

		SDL_Window* wind = nullptr;
		SDL_Renderer* ren = nullptr;
};

#include "Window.tpp"
