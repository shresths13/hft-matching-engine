cmake_minimum_required(VERSION 3.20)

project(hft_matching_engine VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(hft_engine src/main.cpp)

target_include_directories(hft_engine PRIVATE include)
target_compile_options(hft_engine PRIVATE -Wall -Wextra -Wpedantic)

target_sources(hft_engine PRIVATE src/order_book.cpp)
