
cmake_minimum_required(VERSION 3.20)

project(DataCore
    VERSION 0.1.0
    LANGUAGES CXX
)
include(CTest)

include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
)

FetchContent_MakeAvailable(googletest)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Core C++ engine
add_subdirectory(engine)
