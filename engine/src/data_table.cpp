#include "datacore/data_table.hpp"
#include <algorithm>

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
	DataTable::const_iterator DataTable::begin() const {
		return records_.begin(); 
	}
	DataTable::const_iterator DataTable::end() const {
		return records_.end();
	}
	DataTable DataTable::filter(const std::function<bool(const TripRecord&)>& condition)const
	{
		DataTable result;

		for (const auto& record : records_) {
			if (condition(record)) {

				result.add_record(record);
			}

		}

		return result;
	}
	DataTable DataTable::sort(const std::function<bool(const TripRecord&, const TripRecord&)>& comparator) const
	{
		DataTable result;

		for (const auto& record : records_)
		{
			result.add_record(record);
		}
		std::sort(result.records_.begin(), result.records_.end(), comparator);

		return result;

	}
	double DataTable::sum_fare() const {

		double total = 0.0;
		for (const auto& record : records_) {
			
			total += record.fare;
		}
		return total;

	}
	double DataTable::average_fare() const {

		if (empty()) {
			return 0.0;
		}
		double total = 0.0;

		for (const auto& record : records_) {
			total += record.fare;
		}
		
		return total / size();

	}

	


}