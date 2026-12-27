#pragma once
#include "GameCore/Player/BuildingFavor.hpp"
namespace GameCore::Player {
inline BuildingFavor::BuildingFavor()
    : m_eBuilding(BuildingTypes(-1)), m_iFavorPerTurn(0) {}
}
