add_executable(datacore_tests
    test_data_table.cpp
)

target_link_libraries(datacore_tests
    PRIVATE
        datacore_engine
        GTest::gtest_main
)

add_test(
    NAME datacore_tests
    COMMAND datacore_tests
)