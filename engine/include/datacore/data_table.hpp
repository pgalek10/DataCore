#ifndef  DATACORE_DATA_TABLE_HPP
#define DATACORE_DATA_TABLE_HPP
#include <vector>
#include <cstddef>
#include <functional>
#include <unordered_map>
namespace datacore {
	struct TripRecord {
		int trip_record;
		double distance;
		double fare;
	};
	class DataTable {
		private:
			std::vector<TripRecord> records_;
		public:
			using const_iterator = std::vector<TripRecord>::const_iterator;
			[[nodiscard]] const_iterator begin() const;
			[[nodiscard]] const_iterator end() const;

			void add_record(const TripRecord& record);
			[[nodiscard]] std::size_t size() const;
			[[nodiscard]] bool empty() const;

			void clear();
			[[nodiscard]] const TripRecord& at(std::size_t index) const;
			
			[[nodiscard]] DataTable filter(const std::function<bool(const TripRecord&)>& condition)const;
			[[nodiscard]] DataTable sort(const std::function<bool(const TripRecord&, const TripRecord&)>& comparator) const;
	
			[[nodiscard]] double sum_fare() const;
			[[nodiscard]] double average_fare() const;
			[[nodiscard]] double min_fare() const;
			[[nodiscard]] double max_fare() const;

			[[nodiscard]] std::unordered_map<double, double> group_by(const std::function<double(const TripRecord&)>& key_selector) const;



	};
}
#endif
