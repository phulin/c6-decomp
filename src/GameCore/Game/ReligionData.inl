#pragma once

#include "GameCore/Game/ReligionData.hpp"

namespace GameCore::Game {

// Linux XP2 RVA 0x2d9e7b0
inline bool ReligionData::IsAutoSpreadsToNewCities() const {
    return m_bAutoSpreadsToNewCities;
}

} // namespace GameCore::Game
