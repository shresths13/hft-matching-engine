cmake_minimum_required(VERSION 3.20)

project(hft_matching_engine VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(hft_engine src/main.cpp)

target_include_directories(hft_engine PRIVATE include)
target_compile_options(hft_engine PRIVATE -Wall -Wextra -Wpedantic)

target_sources(hft_engine PRIVATE src/order_book.cpp)

enable_testing()

add_executable(order_book_tests
    tests/test_order_book.cpp
    src/order_book.cpp
)

target_include_directories(order_book_tests PRIVATE include)
target_compile_options(order_book_tests PRIVATE -Wall -Wextra -Wpedantic)

add_test(NAME order_book_tests COMMAND order_book_tests)

add_executable(engine_benchmark
    benchmarks/benchmark_engine.cpp
    src/order_book.cpp
)

target_include_directories(engine_benchmark PRIVATE include)
target_compile_options(engine_benchmark PRIVATE -Wall -Wextra -Wpedantic)

add_executable(cancel_benchmark
    benchmarks/benchmark_cancel.cpp
    src/order_book.cpp
)

target_include_directories(cancel_benchmark PRIVATE include)
target_compile_options(cancel_benchmark PRIVATE -Wall -Wextra -Wpedantic)

add_executable(market_simulator
    simulation/market_simulator.cpp
    src/order_book.cpp
)

target_include_directories(market_simulator PRIVATE include)
target_compile_options(market_simulator PRIVATE -Wall -Wextra -Wpedantic)
