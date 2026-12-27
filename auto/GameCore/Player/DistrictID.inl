#pragma once
#include "GameCore/Player/DistrictID.hpp"
namespace GameCore::Player {
inline DistrictID::DistrictID(GameCore::PlayerTypes playerID, uint objectID)
    : ComponentID(playerID, objectID, DISTRICT) {}
}
namespace GameCore::Player {
inline DistrictID::DistrictID() {
    m_eType = DISTRICT;
}
}
