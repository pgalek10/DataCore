#include "datacore/engine.hpp"

namespace datacore
{
    DataEngine::DataEngine() = default;

    void DataEngine::initialize() {
        initialized_ = true;
    }
    bool DataEngine::is_initialized() const {
        return initialized_;
    }
}