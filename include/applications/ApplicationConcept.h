#pragma once
#include <concepts>

template<typename App>
concept ApplicationConcept = requires(App& app){
    {app.update()} -> std::same_as<void>;
};
