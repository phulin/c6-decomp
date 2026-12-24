#include "GameCore/Player/DistrictID.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x206f2f0
DistrictID::DistrictID(GameCore::PlayerTypes playerID, uint objectID)
    : ComponentID(playerID, objectID, DISTRICT) {}

// Linux XP2 RVA 0x242fcc0
DistrictID::DistrictID() {
    m_eType = DISTRICT;
}

} // namespace GameCore::Player
