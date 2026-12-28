#pragma once
#include "GameCore/Exports/GameGreatPeople.hpp"
namespace GameCore::Exports {
inline unsigned int GameGreatPeople::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int GameGreatPeople::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline GameGreatPeople::~GameGreatPeople() = default;
}
