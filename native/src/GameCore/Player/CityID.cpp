#include "GameCore/Player/CityID.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x1fe6b20
CityID::CityID(GameCore::PlayerTypes playerID, uint objectID)
    : ComponentID(playerID, objectID, CITY) {}

// Linux XP2 RVA 0x2002820
CityID::CityID() {
    m_eType = CITY;
}

} // namespace GameCore::Player
