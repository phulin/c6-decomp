#pragma once
#include "GameCore/Player/CityID.hpp"
namespace GameCore::Player {
inline CityID::CityID(GameCore::PlayerTypes playerID, uint objectID)
    : ComponentID(playerID, objectID, CITY) {}
}
namespace GameCore::Player {
inline CityID::CityID() {
    m_eType = CITY;
}
}
