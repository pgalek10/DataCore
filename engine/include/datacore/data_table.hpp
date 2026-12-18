#ifndef  DATACORE_DATA_TABLE_HPP
#define DAYACORE_DATA_TABLE_HPP
#include <vector>
#include <cstddef>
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

			void add_record(const TripRecord& record);
			[[nodiscard]] std::size_t size() const;
			[[nodiscard]] bool empty() const;
			[[nodiscard]] const TripRecord& at(std::size_t index) const;
			void clear();
	};
}
#endif
