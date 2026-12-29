#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
namespace GameCore::Player {
inline DistrictID::DistrictID(GameCore::PlayerTypes playerID, uint objectID)
    : ComponentID(playerID, objectID, DISTRICT) {}
}
namespace GameCore::Player {
inline DistrictID::DistrictID() {
    m_eType = DISTRICT;
}
}
