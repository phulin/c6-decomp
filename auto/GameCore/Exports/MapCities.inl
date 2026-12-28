#pragma once
#include "GameCore/Exports/MapCities.hpp"
namespace GameCore::Exports {
inline unsigned int MapCities::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int MapCities::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline MapCities::~MapCities() = default;
}
