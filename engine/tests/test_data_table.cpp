#include "datacore/data_table.hpp"
#include <gtest/gtest.h>

TEST(DataTableTest, AddRecordIncreasesSize)
{
    datacore::DataTable table;
    datacore::TripRecord trip{ 101, 2.5, 18.50 };

    table.add_record(trip);

    EXPECT_EQ(table.size(), 1);
}