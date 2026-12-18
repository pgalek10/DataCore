#include "datacore/data_table.hpp"

namespace datacore {
	void DataTable::add_record(const TripRecord& record) {

		records_.push_back(record);
	}
	std::size_t DataTable::size() const {
		
		return records_.size();
	}
	bool DataTable::empty() const {
		return records_.empty();
	}

	const TripRecord& DataTable::at(std::size_t index) const {
		return records_.at(index);
	}
	void DataTable::clear() {
		records_.clear();
	}
}