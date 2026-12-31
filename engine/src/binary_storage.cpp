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
	void BinaryStorage::write_records(const std::string& filename, const std::vector<TripRecord>& records)
	{
		std::ofstream file(filename, std::ios::binary | std::ios::app);

		if (!file.is_open()) {
			throw std::runtime_error("Could not open binary file.");
		}

		for (const auto& record : records)
		{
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

			if (!file) {
				throw std::runtime_error("Could not write records to file.");
			}
		}
	}

	std::vector<TripRecord> BinaryStorage::read_records(const std::string& filename) {

		std::ifstream file(filename, std::ios::binary);
		if (!file.is_open()) {
			throw std::runtime_error("Could not open binary file.");
		}
		std::vector<TripRecord> records;
		TripRecord record;
		while (file) {
			
			file.read(reinterpret_cast<char*>(&record.trip_record), sizeof(record.trip_record));
			if (!file)
			{
				if (file.eof() && file.gcount() == 0)
				{
					break;
				}

				throw std::runtime_error("Could not read trip record ID.");
			}
			file.read(reinterpret_cast<char*>(&record.distance),sizeof(record.distance));
			file.read(reinterpret_cast<char*>(&record.fare), sizeof(record.fare));
			if (!file)
			{
				throw std::runtime_error("Could not read complete trip record.");
			}
			records.push_back(record);
		

		}
		return records;
	}
}