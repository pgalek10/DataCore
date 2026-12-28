#ifndef DATACORE_BINARY_STORAGE_HPP
#define DATACORE_BINARY_STORAGE_HPP

#include <string>
#include "datacore/data_table.hpp"

namespace datacore
{
    class BinaryStorage
    {
    public:
        void write_record(
            const std::string& filename,
            const TripRecord& record
        );
    };
}

#endif