#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameReligion.h"
namespace GameCore::Exports {
inline unsigned int GameReligion::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int GameReligion::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline GameReligion::~GameReligion() = default;
}
