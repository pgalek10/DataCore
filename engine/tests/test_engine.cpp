#include <gtest/gtest.h>
#include <filesystem>
#include <string>
#include <vector>

#include "datacore/engine.hpp"
#include "datacore/binary_storage.hpp"

TEST(DataEngineTest, LoadDataIntoTable)
{
    datacore::BinaryStorage storage;
    datacore::DataEngine engine;

    const std::string filename = "data_engine_load_test.bin";

    std::filesystem::remove(filename);

    const std::vector<datacore::TripRecord> records{
        {101, 2.5, 18.50},
        {102, 5.0, 25.00},
        {103, 7.5, 32.50}
    };

    storage.write_records(filename, records);

    engine.load_date(filename);
    const auto& table = engine.get_table();

    EXPECT_EQ(table.size(), 3);
    EXPECT_DOUBLE_EQ(table.sum_fare(), 76.00);

    std::filesystem::remove(filename);
}
TEST(DataEngineTest, LoadDataReplacesPreviousTableContents)
{
    datacore::BinaryStorage storage;
    datacore::DataEngine engine;

    const std::string first_filename = "engine_first_test.bin";
    const std::string second_filename = "engine_second_test.bin";

    std::filesystem::remove(first_filename);
    std::filesystem::remove(second_filename);

    const std::vector<datacore::TripRecord> first_records{
        {101, 2.5, 18.50},
        {102, 5.0, 25.00}
    };

    const std::vector<datacore::TripRecord> second_records{
        {201, 7.5, 40.00}
    };

    storage.write_records(first_filename, first_records);
    storage.write_records(second_filename, second_records);

    engine.load_date(first_filename);

    EXPECT_EQ(engine.get_table().size(), 2);

    engine.load_date(second_filename);

    const auto& table = engine.get_table();

    EXPECT_EQ(table.size(), 1);
    EXPECT_DOUBLE_EQ(table.sum_fare(), 40.00);
    EXPECT_EQ(table.at(0).trip_record, 201);

    std::filesystem::remove(first_filename);
    std::filesystem::remove(second_filename);
}