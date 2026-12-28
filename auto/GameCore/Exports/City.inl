#pragma once
#include "GameCore/Exports/City.hpp"
namespace GameCore::Exports {
inline unsigned int City::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int City::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline City::~City() = default;
}
