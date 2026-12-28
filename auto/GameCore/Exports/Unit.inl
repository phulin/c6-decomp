#pragma once
#include "GameCore/Exports/Unit.hpp"
namespace GameCore::Exports {
inline unsigned int Unit::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int Unit::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline Unit::~Unit() = default;
}
