#include "GameCore/DroughtID.hpp"

namespace GameCore {

// Linux XP2 RVA 0x27306a0
DroughtID::DroughtID(uint objectID)
    : ComponentID(PlayerTypes{-1}, objectID, GAME_DROUGHT) {}

// Linux XP2 RVA 0x2973ff0
DroughtID::DroughtID() {
    m_eType = GAME_DROUGHT;
}

} // namespace GameCore
