#pragma once
#include "GameCore/Exports/Calendar.hpp"
#include "GameCore/Game/Calendar.hpp"
namespace GameCore::Exports {
inline unsigned int Calendar::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int Calendar::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline Calendar::~Calendar() = default;
}
