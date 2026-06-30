cmake_minimum_required(VERSION 3.22)
project(natska_ull_engine_CPP20 CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Configure ultra-low latency native compiler directives
add_compile_options(-O3 -march=native -Wall -Wextra)

# Define exact include directories location mapping
include_directories(include)

# Track clean non-inlined compilation arrays
add_executable(natska_engine 
    src/main.cpp 
    src/natska_queue.cpp
)

# Connect to core threading interfaces
find_package(Threads REQUIRED)
target_link_libraries(natska_engine PRIVATE Threads::Threads)