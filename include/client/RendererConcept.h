#pragma once

#include <concepts>
#include <SDL.h>

template<typename Renderer, typename Snapshot>
concept RendererConcept = requires(
	Renderer& renderer,
	SDL_Renderer& ren,
	const Snapshot& snapshot
){
	{renderer.draw(ren, snapshot)} -> std::same_as<void>;
};
