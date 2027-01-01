
#ifndef DATACORE_ENGINE_HPP
#define DATACORE_ENGINE_HPP
#include "datacore/data_table.hpp"
#include "datacore/binary_storage.hpp"
#include <string>

namespace datacore
{
	class DataEngine {
		private:
			bool initialized_{ false };
			BinaryStorage storage_;
			DataTable table_;
		public:
			DataEngine();

			void initialize();
			void load_date(const std::string& filename);
			[[nodiscard]] const DataTable& get_table() const;

			[[nodiscard]] bool is_initialized() const;

	};
}


#endif
