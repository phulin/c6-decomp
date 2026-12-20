#include "GameCore/Player/GovernorID.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x242fdb0
GovernorID::GovernorID() {
    m_eType = GOVERNOR;
}

// Linux XP2 RVA 0x243d320
GovernorID::GovernorID(GameCore::PlayerTypes playerID, uint objectID)
    : ComponentID(playerID, objectID, GOVERNOR) {}

} // namespace GameCore::Player
