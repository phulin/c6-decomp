#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"

namespace GameCore::Game {

// Linux XP2 RVA 0x2d9e7b0
inline bool ReligionData::IsAutoSpreadsToNewCities() const {
    return m_bAutoSpreadsToNewCities;
}

} // namespace GameCore::Game
