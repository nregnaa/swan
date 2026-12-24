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
