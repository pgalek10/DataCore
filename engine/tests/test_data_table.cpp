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
TEST(DataTableTest, FilterReturnsOnlyMatchingRecords)
{
    datacore::DataTable table;

    table.add_record({ 101, 2.5, 18.50 });
    table.add_record({ 102, 8.0, 35.00 });
    table.add_record({ 103, 12.0, 50.00 });

    const auto filtered = table.filter(
        [](const datacore::TripRecord& record)
        {
            return record.distance > 5.0;
        }
    );

    EXPECT_EQ(filtered.size(), 2);
    EXPECT_EQ(filtered.at(0).trip_record, 102);
    EXPECT_EQ(filtered.at(1).trip_record, 103);
}

TEST(DataTableTest, FilterReturnsEmptyTableWhenNoRecordsMatch)
{
    datacore::DataTable table;

    table.add_record({ 101, 2.5, 18.50 });
    table.add_record({ 102, 3.0, 25.00 });

    const auto filtered = table.filter(
        [](const datacore::TripRecord& record)
        {
            return record.distance > 10.0;
        }
    );

    EXPECT_TRUE(filtered.empty());
    EXPECT_EQ(filtered.size(), 0);
}
TEST(DataTableTest, SortReturnsRecordsInAscendingOrder)
{
    datacore::DataTable table;

    table.add_record({ 101, 12.0, 50.00 });
    table.add_record({ 102, 2.5, 18.50 });
    table.add_record({ 103, 8.0, 35.00 });

    const auto sorted = table.sort(
        [](const datacore::TripRecord& a, const datacore::TripRecord& b)
        {
            return a.distance < b.distance;
        }
    );

    EXPECT_EQ(sorted.at(0).trip_record, 102);
    EXPECT_EQ(sorted.at(1).trip_record, 103);
    EXPECT_EQ(sorted.at(2).trip_record, 101);
}
TEST(DataTableTest, SortDoesNotModifyOriginalTable)
{
    datacore::DataTable table;

    table.add_record({ 101, 12.0, 50.00 });
    table.add_record({ 102, 2.5, 18.50 });
    table.add_record({ 103, 8.0, 35.00 });

    const auto sorted = table.sort(
        [](const datacore::TripRecord& a, const datacore::TripRecord& b)
        {
            return a.distance < b.distance;
        }
    );

    EXPECT_EQ(table.at(0).trip_record, 101);
    EXPECT_EQ(table.at(1).trip_record, 102);
    EXPECT_EQ(table.at(2).trip_record, 103);
}
TEST(DataTableTest, SumFareReturnsCorrectTotal)
{
    datacore::DataTable table;

    table.add_record({ 101, 2.5, 18.50 });
    table.add_record({ 102, 8.0, 35.00 });
    table.add_record({ 103, 12.0, 50.00 });

    EXPECT_DOUBLE_EQ(table.sum_fare(), 103.50);
}
TEST(DataTableTest, AverageFareReturnsCorrectAverage)
{
    datacore::DataTable table;

    table.add_record({ 101, 2.5, 18.50 });
    table.add_record({ 102, 8.0, 35.00 });
    table.add_record({ 103, 12.0, 50.00 });

    EXPECT_DOUBLE_EQ(table.average_fare(), 34.50);
}
TEST(DataTableTest, MinFareReturnsSmallestValue)
{
    datacore::DataTable table;

    table.add_record({ 101, 2.5, 18.50 });
    table.add_record({ 102, 8.0, 35.00 });
    table.add_record({ 103, 12.0, 50.00 });

    EXPECT_DOUBLE_EQ(table.min_fare(), 18.50);
}
TEST(DataTableTest, MaxFareReturnsLargestValue)
{
    datacore::DataTable table;

    table.add_record({ 101, 2.5, 18.50 });
    table.add_record({ 102, 8.0, 35.00 });
    table.add_record({ 103, 12.0, 50.00 });

    EXPECT_DOUBLE_EQ(table.max_fare(), 50.00);
}
TEST(DataTableTest, GroupByDistanceSumsFares)
{
    datacore::DataTable table;

    table.add_record({ 101, 2.5, 18.50 });
    table.add_record({ 102, 2.5, 20.00 });
    table.add_record({ 103, 8.0, 35.00 });

    const auto grouped = table.group_by(
        [](const datacore::TripRecord& record)
        {
            return record.distance;
        }
    );

    EXPECT_EQ(grouped.size(), 2);
    EXPECT_DOUBLE_EQ(grouped.at(2.5), 38.50);
    EXPECT_DOUBLE_EQ(grouped.at(8.0), 35.00);
}