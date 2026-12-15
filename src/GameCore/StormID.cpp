#include "GameCore/StormID.hpp"

namespace GameCore {

// Linux XP2 RVA 0x2730490
StormID::StormID(unsigned int objectID) : ComponentID(PlayerTypes{-1}, objectID, GAME_STORM) {}

// Linux XP2 RVA 0x273b510
StormID& StormID::operator=(const StormID&) = default;

// Linux XP2 RVA 0x273b610
StormID::StormID(const StormID&) = default;

// Linux XP2 RVA 0x273c1f0
StormID::StormID(StormID&& rhs) : Player::ComponentID(rhs) {}

// Linux XP2 RVA 0x273c320
StormID& StormID::operator=(StormID&& rhs) {
    Player::ComponentID::operator=(rhs);
    return *this;
}

// Linux XP2 RVA 0x2973f20
StormID::StormID() : StormID(UINT32_MAX) {}

} // namespace GameCore
