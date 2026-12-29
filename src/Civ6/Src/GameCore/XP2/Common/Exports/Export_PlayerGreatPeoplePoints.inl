#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerGreatPeoplePoints.h"
namespace GameCore::Exports {
inline unsigned int PlayerGreatPeoplePoints::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int PlayerGreatPeoplePoints::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline PlayerGreatPeoplePoints::~PlayerGreatPeoplePoints() = default;
}
