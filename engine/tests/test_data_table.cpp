#include "datacore/data_table.hpp"
#include <gtest/gtest.h>

TEST(DataTableTest, AddRecordIncreasesSize)
{
    datacore::DataTable table;
    datacore::TripRecord trip{ 101, 2.5, 18.50 };

    table.add_record(trip);

    EXPECT_EQ(table.size(), 1);
}

TEST(DataTableTest, AtReturnsCorrectRecord)
{
    datacore::DataTable table;
    datacore::TripRecord trip{ 101, 2.5, 18.50 };

    table.add_record(trip);

    const auto& result = table.at(0);

    EXPECT_EQ(result.trip_record, 101);
    EXPECT_DOUBLE_EQ(result.distance, 2.5);
    EXPECT_DOUBLE_EQ(result.fare, 18.50);
}
TEST(DataTableTest, AtThrowsExceptionForInvalidIndex)
{
    datacore::DataTable table;

    EXPECT_THROW(table.at(0), std::out_of_range);
}