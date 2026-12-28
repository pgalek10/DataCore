
# DataCore C++ Engine

add_library(datacore_engine STATIC
    src/engine.cpp
    src/data_table.cpp
    src/binary_storage.cpp
)

target_include_directories(datacore_engine
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(datacore_engine PUBLIC cxx_std_20)

# DataCore executable
add_executable(datacore src/main.cpp)

target_link_libraries(datacore PRIVATE datacore_engine)


# Unit tests
add_subdirectory(tests)