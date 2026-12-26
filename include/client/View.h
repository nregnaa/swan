#pragma once

#include <concepts>
#include <SDL.h>

//template<typename Application>
class View{
	public:
		virtual void render(SDL_Renderer&) = 0;
		virtual void handleEvent(const SDL_Event&) = 0;

		virtual ~View() = default;
};
