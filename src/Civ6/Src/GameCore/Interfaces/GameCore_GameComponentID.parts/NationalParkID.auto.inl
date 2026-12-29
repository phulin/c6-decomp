#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
namespace GameCore {
inline NationalParkID::NationalParkID() {
    m_eType = GAME_NATIONALPARKS;
}
}
namespace GameCore {
inline NationalParkID::NationalParkID(GameCore::PlayerTypes playerID, uint objectID)
    : ComponentID(playerID, objectID, GAME_NATIONALPARKS) {}
}
