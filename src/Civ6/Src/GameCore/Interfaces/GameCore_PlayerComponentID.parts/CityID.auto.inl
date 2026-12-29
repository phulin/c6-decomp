#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
namespace GameCore::Player {
inline CityID::CityID(GameCore::PlayerTypes playerID, uint objectID)
    : ComponentID(playerID, objectID, CITY) {}
}
namespace GameCore::Player {
inline CityID::CityID() {
    m_eType = CITY;
}
}
