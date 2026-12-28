#pragma once
#include "GameCore/Exports/UnitExperience.hpp"
namespace GameCore::Exports {
inline unsigned int UnitExperience::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int UnitExperience::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline UnitExperience::~UnitExperience() = default;
}
