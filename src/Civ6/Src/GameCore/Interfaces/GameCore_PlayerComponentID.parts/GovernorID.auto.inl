#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
namespace GameCore::Player {
inline GovernorID::GovernorID() {
    m_eType = GOVERNOR;
}
}
namespace GameCore::Player {
inline GovernorID::GovernorID(GameCore::PlayerTypes playerID, uint objectID)
    : ComponentID(playerID, objectID, GOVERNOR) {}
}
