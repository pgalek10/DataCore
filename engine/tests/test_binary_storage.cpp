#include "datacore/binary_storage.hpp"
#include <gtest/gtest.h>
#include <filesystem>
#include <fstream>
#include <random>

TEST(BinaryStorageTest, WriteAndReadSingleRecord)
{
    datacore::BinaryStorage storage;

    const std::string filename = "binary_storage_test.bin";

    std::filesystem::remove(filename);

    datacore::TripRecord trip{ 101, 2.5, 18.50 };

    storage.write_record(filename, trip);

    const auto records = storage.read_records(filename);

    ASSERT_EQ(records.size(), 1);

    EXPECT_EQ(records[0].trip_record, 101);
    EXPECT_DOUBLE_EQ(records[0].distance, 2.5);
    EXPECT_DOUBLE_EQ(records[0].fare, 18.50);

    std::filesystem::remove(filename);
}
TEST(BinaryStorageTest, WriteAndReadMultipleRecords)
{
    datacore::BinaryStorage storage;

    const std::string filename = "binary_storage_multiple_test.bin";

    std::filesystem::remove(filename);

    datacore::TripRecord trip1{ 101, 2.5, 18.50 };
    datacore::TripRecord trip2{ 102, 5.0, 25.00 };
    datacore::TripRecord trip3{ 103, 7.5, 32.50 };

    storage.write_record(filename, trip1);
    storage.write_record(filename, trip2);
    storage.write_record(filename, trip3);

    const auto records = storage.read_records(filename);

    ASSERT_EQ(records.size(), 3);

    EXPECT_EQ(records[0].trip_record, 101);
    EXPECT_EQ(records[1].trip_record, 102);
    EXPECT_EQ(records[2].trip_record, 103);

    EXPECT_DOUBLE_EQ(records[0].distance, 2.5);
    EXPECT_DOUBLE_EQ(records[1].distance, 5.0);
    EXPECT_DOUBLE_EQ(records[2].distance, 7.5);

    EXPECT_DOUBLE_EQ(records[0].fare, 18.50);
    EXPECT_DOUBLE_EQ(records[1].fare, 25.00);
    EXPECT_DOUBLE_EQ(records[2].fare, 32.50);

    std::filesystem::remove(filename);
}
TEST(BinaryStorageTest, ReadEmptyFile)
{
    datacore::BinaryStorage storage;

    const std::string filename = "binary_storage_empty_test.bin";

    std::filesystem::remove(filename);

    std::ofstream file(filename, std::ios::binary);
    file.close();

    const auto records = storage.read_records(filename);

    EXPECT_TRUE(records.empty());

    std::filesystem::remove(filename);

}
TEST(BinaryStorageTest, WriteEmptyVector)
{
    datacore::BinaryStorage storage;

    const std::string filename = "binary_storage_empty_vector_test.bin";

    std::filesystem::remove(filename);

    const std::vector<datacore::TripRecord> records;

    storage.write_records(filename, records);

    const auto loaded_records = storage.read_records(filename);

    EXPECT_TRUE(loaded_records.empty());

    std::filesystem::remove(filename);
}

TEST(BinaryStorageTest, ReadIncompleteRecordThrowsException)
{

    datacore::BinaryStorage storage;

    const std::string filename = "binary_storage_incomplete_test.bin";

    std::filesystem::remove(filename);

    {
        std::ofstream file(filename, std::ios::binary);

        int trip_id = 101;

        file.write(
            reinterpret_cast<const char*>(&trip_id),
            sizeof(trip_id)
        );
    }

    EXPECT_THROW(
        storage.read_records(filename),
        std::runtime_error
    );

    std::filesystem::remove(filename);

} 
TEST(BinaryStorageTest, ReadRecordsIntoDataTable)
{
    datacore::BinaryStorage storage;
    datacore::DataTable table;

    const std::string filename = "binary_storage_integration_test.bin";

    std::filesystem::remove(filename);

    datacore::TripRecord trip1{ 101, 2.5, 18.50 };
    datacore::TripRecord trip2{ 102, 5.0, 25.00 };
    datacore::TripRecord trip3{ 103, 7.5, 32.50 };

    storage.write_record(filename, trip1);
    storage.write_record(filename, trip2);
    storage.write_record(filename, trip3);

    const auto records = storage.read_records(filename);

    for (const auto& record : records)
    {
        table.add_record(record);
    }

    EXPECT_EQ(table.size(), 3);
    EXPECT_DOUBLE_EQ(table.sum_fare(), 76.00);

    std::filesystem::remove(filename);
}
TEST(BinaryStorageTest, WriteAndReadLargeNumberOfRecords)
{
    datacore::BinaryStorage storage;
    datacore::DataTable table;
    std::vector<datacore::TripRecord> records_to_write;

    const std::string filename = "binary_storage_large_test.bin";

    std::filesystem::remove(filename);

    std::mt19937 generator(12345);
    std::uniform_real_distribution<double> distance_distribution(0.1, 50.0);
    std::uniform_real_distribution<double> fare_distribution(5.0, 200.0);

    for (int i = 0; i < 10000; ++i)
    {
        double distance = distance_distribution(generator);
        double fare = fare_distribution(generator);

        datacore::TripRecord trip{
            i + 1,
            distance,
            fare
        };

        records_to_write.push_back(trip);
        
    }
    storage.write_records(filename, records_to_write);
    const auto records = storage.read_records(filename);
    for (const auto& record : records)
    {
        table.add_record(record);
    }
    EXPECT_EQ(records.size(), 10000);
    EXPECT_EQ(table.size(), 10000);
    EXPECT_GT(table.sum_fare(), 0.0);
    std::filesystem::remove(filename);
}