#pragma once

#include "GameCore/DroughtID.hpp"

namespace GameCore {

// Linux XP2 RVA 0x27306a0
inline DroughtID::DroughtID(uint objectID)
    : ComponentID(static_cast<PlayerTypes>(-1), objectID, GAME_DROUGHT) {}

} // namespace GameCore
