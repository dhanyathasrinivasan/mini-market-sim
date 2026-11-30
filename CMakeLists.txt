cmake_minimum_required(VERSION 3.20)
project(MiniMarketSim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(sim_core src/PriceSimulator.cpp)
target_include_directories(sim_core PUBLIC include)
target_compile_options(sim_core PRIVATE -Wall -Wextra)

add_executable(simulator src/main.cpp)
target_link_libraries(simulator PRIVATE sim_core)

enable_testing()
add_executable(sim_tests tests/test_main.cpp)
target_link_libraries(sim_tests PRIVATE sim_core)
add_test(NAME sim_tests COMMAND sim_tests)
