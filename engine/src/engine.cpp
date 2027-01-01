#include "datacore/engine.hpp"

namespace datacore
{
    DataEngine::DataEngine() = default;

    void DataEngine::initialize() {
        initialized_ = true;
    }
    void DataEngine::load_date(const std::string& filename) {

        const auto records = storage_.read_records(filename);

        table_.clear();

        for (const auto& record : records) {
            
            table_.add_record(record);
        }

    }
    const DataTable& DataEngine::get_table() const {

        return table_;
    }
    bool DataEngine::is_initialized() const {
        return initialized_;
    }
}