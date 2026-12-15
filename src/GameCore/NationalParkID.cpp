#include "GameCore/NationalParkID.hpp"

namespace GameCore {

// Linux XP2 RVA 0x2764800
NationalParkID& NationalParkID::operator=(NationalParkID&&) = default;

// Linux XP2 RVA 0x2764b20
NationalParkID& NationalParkID::operator=(const NationalParkID&) = default;

// Linux XP2 RVA 0x2764c90
NationalParkID::NationalParkID(const NationalParkID&) = default;

// Linux XP2 RVA 0x2765120
NationalParkID::NationalParkID(NationalParkID&&) = default;

// Linux XP2 RVA 0x2765280
NationalParkID::NationalParkID() {
    m_eType = GAME_NATIONALPARKS;
}

// Linux XP2 RVA 0x2a08fa0
NationalParkID::NationalParkID(GameCore::PlayerTypes playerID, unsigned int objectID)
    : ComponentID(playerID, objectID, GAME_NATIONALPARKS) {}

} // namespace GameCore
