#pragma once

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

namespace GameCore::City {

// Linux XP2 RVA 0x285f510
inline GameCore::City::Instance & BuildQueue::EditCity() {
    return *m_pCity;
}

// Linux XP2 RVA 0x285f450
inline const GameCore::City::Instance & BuildQueue::GetCity() const {
    return *m_pCity;
}

} // namespace GameCore::City
