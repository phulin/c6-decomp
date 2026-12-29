#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameNationalParks.h"
namespace GameCore::Exports {
inline unsigned int GameNationalParks::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int GameNationalParks::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline GameNationalParks::~GameNationalParks() = default;
}
