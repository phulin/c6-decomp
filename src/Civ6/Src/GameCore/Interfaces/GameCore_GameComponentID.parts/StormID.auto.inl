#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
namespace GameCore {
inline StormID::StormID(uint objectID)
    : ComponentID(static_cast<PlayerTypes>(-1), objectID, GAME_STORM) {}
}
namespace GameCore {
inline StormID::StormID()
{
    m_eType = GAME_STORM;
}
}
