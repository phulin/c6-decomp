#include "GameCore/StormID.hpp"

namespace GameCore {

// Linux XP2 RVA 0x2730490
StormID::StormID(uint objectID)
    : ComponentID(PlayerTypes{-1}, objectID, GAME_STORM) {}

// Linux XP2 RVA 0x2973f20
StormID::StormID()
    : StormID(UINT32_MAX) {}

} // namespace GameCore
