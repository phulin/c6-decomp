#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameGreatPeople.h"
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
