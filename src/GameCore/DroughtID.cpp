#include "GameCore/DroughtID.hpp"

namespace GameCore {

// Linux XP2 RVA 0x27306a0
DroughtID::DroughtID(unsigned int objectID) : ComponentID(PlayerTypes{-1}, objectID, GAME_DROUGHT) {}

// Linux XP2 RVA 0x273bb30
DroughtID& DroughtID::operator=(const DroughtID&) = default;

// Linux XP2 RVA 0x273bc30
DroughtID::DroughtID(const DroughtID&) = default;

// Linux XP2 RVA 0x273c5e0
DroughtID::DroughtID(DroughtID&&) = default;

// Linux XP2 RVA 0x273c710
DroughtID& DroughtID::operator=(DroughtID&&) = default;

// Linux XP2 RVA 0x2973ff0
DroughtID::DroughtID() {
    m_eType = GAME_DROUGHT;
}

} // namespace GameCore
