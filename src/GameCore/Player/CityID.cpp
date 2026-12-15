#include "GameCore/Player/CityID.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x1fe6b20
CityID::CityID(GameCore::PlayerTypes playerID, unsigned int objectID)
    : ComponentID(playerID, objectID, CITY) {}

// Linux XP2 RVA 0x1ff21d0
CityID::CityID(CityID&&) = default;

// Linux XP2 RVA 0x1ff21e0
CityID::CityID(const CityID&) = default;

// Linux XP2 RVA 0x2002820
CityID::CityID() {
    m_eType = CITY;
}

// Linux XP2 RVA 0x2002e10
CityID& CityID::operator=(CityID&&) = default;

// Linux XP2 RVA 0x20b3ce0
CityID& CityID::operator=(const CityID&) = default;

} // namespace GameCore::Player
