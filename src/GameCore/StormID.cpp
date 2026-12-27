#include "GameCore/StormID.hpp"

namespace GameCore {

// Linux XP2 RVA 0x2730490
StormID::StormID(uint objectID)
    : ComponentID(static_cast<PlayerTypes>(-1), objectID, GAME_STORM) {}

// Linux XP2 RVA 0x2973f20
StormID::StormID()
{
    m_eType = GAME_STORM;
}

} // namespace GameCore
