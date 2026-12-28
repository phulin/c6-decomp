#pragma once
#include "GameCore/Exports/CityPower.hpp"
namespace GameCore::Exports {
inline unsigned int CityPower::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int CityPower::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline CityPower::~CityPower() = default;
}
