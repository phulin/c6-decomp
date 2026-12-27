#pragma once
#include "GameCore/NationalParkID.hpp"
namespace GameCore {
inline NationalParkID::NationalParkID() {
    m_eType = GAME_NATIONALPARKS;
}
}
namespace GameCore {
inline NationalParkID::NationalParkID(GameCore::PlayerTypes playerID, uint objectID)
    : ComponentID(playerID, objectID, GAME_NATIONALPARKS) {}
}
