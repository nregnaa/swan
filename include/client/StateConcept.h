#pragma once
#include <concepts>

template<typename State>
concept StateConcept = requires(State& state){
    {state.snapshot(app) } -> std::same_as<typename State::Snapshot>;
};
