#pragma once
#include <concepts>

template<typename State>
concept StateConcept = requires(State& state, const State& view, const typename State::Application& app){
    {state.init()} -> std::same_as<bool>;
    {view.snapshot(app) } -> std::same_as<typename State::Snapshot>;
    {state.close()} -> std::same_as<void>;
};
