cmake_minimum_required(VERSION 3.20)
project(Swan LANGUAGES CXX)

add_library(swan INTERFACE)

target_include_directories(swan INTERFACE include)

target_compile_features(swan INTERFACE cxx_std_20)

add_executable(test_qr tests/test_qr.cpp)

target_link_libraries(test_qr PRIVATE swan)

target_compile_options(test_qr PRIVATE -Wall -Wextra -Wpedantic)

enable_testing()

add_test(NAME QR COMMAND test_qr)

add_executable(benchmark_qr benchmarks/benchmark_qr.cpp)

target_link_libraries(benchmark_qr PRIVATE swan)

target_compile_options(benchmark_qr PRIVATE -Wall -Wextra -Wpedantic)

option(SWAN_TERRAIN "Build the SDL2 terrain viewer" OFF)
if(SWAN_TERRAIN)
    find_package(SDL2 2.0.18 REQUIRED CONFIG)
    add_executable(terrain src/terrain.cpp)
    target_link_libraries(terrain PRIVATE swan SDL2::SDL2)
    target_compile_options(terrain PRIVATE -Wall -Wextra -Wpedantic)
    add_test(NAME Terrain COMMAND terrain --test)
    set_tests_properties(Terrain PROPERTIES ENVIRONMENT "SDL_VIDEODRIVER=dummy;SDL_RENDER_DRIVER=software")
endif()
