#ifndef DATACORE_BINARY_STORAGE_HPP
#define DATACORE_BINARY_STORAGE_HPP

#include <string>
#include "datacore/data_table.hpp"
#include <vector>

namespace datacore
{
    class BinaryStorage
    {
    public:
        void write_record(const std::string& filename, const TripRecord& record);
        void write_records(const std::string& filename, const std::vector<TripRecord>& records);

        [[nodiscard]] std::vector<TripRecord> read_records(const std::string& filename);
    };
}

#endif