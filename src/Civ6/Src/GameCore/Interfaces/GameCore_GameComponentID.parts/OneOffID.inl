#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"

namespace GameCore {

// Linux XP2 RVA 0x2973d80
inline OneOffID::OneOffID(uint objectID)
    : ComponentID(static_cast<PlayerTypes>(-1), objectID, GAME_ONEOFF_EVENT) {}

} // namespace GameCore
