#pragma once
#include "GameCore/Exports/MapCityPlots.hpp"
namespace GameCore::Exports {
inline unsigned int MapCityPlots::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int MapCityPlots::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline MapCityPlots::~MapCityPlots() = default;
}
