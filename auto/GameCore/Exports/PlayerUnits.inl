#pragma once
#include "GameCore/Exports/PlayerUnits.hpp"
namespace GameCore::Exports {
inline unsigned int PlayerUnits::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int PlayerUnits::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline PlayerUnits::~PlayerUnits() = default;
}
