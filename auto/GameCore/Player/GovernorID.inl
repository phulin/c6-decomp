#pragma once
#include "GameCore/Player/GovernorID.hpp"
namespace GameCore::Player {
inline GovernorID::GovernorID() {
    m_eType = GOVERNOR;
}
}
namespace GameCore::Player {
inline GovernorID::GovernorID(GameCore::PlayerTypes playerID, uint objectID)
    : ComponentID(playerID, objectID, GOVERNOR) {}
}
