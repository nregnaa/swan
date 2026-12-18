#pragma once

#include <iostream>
#include <SDL.h>
#include <SDL_image.h>
#include <concepts>
#include <cstddef>

template<typename State>
concept StateConcept = requires(
	const State& state, 
	const Application& app
){
	{state.init()} -> std::same_as<bool>;
	{const_state.snapshot(app)} -> std::same_as<typename::States::Snapshot>;
	{state.close()} -> std::same_as<void>;
};
