#include "GameCore/NationalParkID.hpp"

namespace GameCore {

// Linux XP2 RVA 0x2765280
NationalParkID::NationalParkID() {
    m_eType = GAME_NATIONALPARKS;
}

// Linux XP2 RVA 0x2a08fa0
NationalParkID::NationalParkID(GameCore::PlayerTypes playerID, uint objectID)
    : ComponentID(playerID, objectID, GAME_NATIONALPARKS) {}

} // namespace GameCore
