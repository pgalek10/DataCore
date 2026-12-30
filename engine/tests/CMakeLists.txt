add_executable(datacore_tests
    test_data_table.cpp
    test_binary_storage.cpp
)

target_link_libraries(datacore_tests
    PRIVATE
        datacore_engine
        GTest::gtest_main
)

include(GoogleTest)

gtest_add_tests(
    TARGET datacore_tests
)