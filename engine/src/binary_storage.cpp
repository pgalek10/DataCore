#include "datacore/binary_storage.hpp"
#include <fstream>
#include <stdexcept>

namespace datacore {
	void BinaryStorage::write_record(const std::string& filename, const TripRecord& record) {

		std::ofstream file(filename, std::ios::binary | std::ios::app);

		if (!file.is_open()) {
			throw std::runtime_error("Could not open binary file.");
		}
		file.write(
			reinterpret_cast<const char*>(&record.trip_record),
			sizeof(record.trip_record)
		);
		file.write(
			reinterpret_cast<const char*>(&record.distance),
			sizeof(record.distance)
		);
		file.write(
			reinterpret_cast<const char*>(&record.fare),
			sizeof(record.fare)
		);
		if (!file)
		{
			throw std::runtime_error("Could not write record to file.");
		}

	}
}