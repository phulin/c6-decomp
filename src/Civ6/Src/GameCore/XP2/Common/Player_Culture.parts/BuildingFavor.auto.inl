#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
namespace GameCore::Player {
inline BuildingFavor::BuildingFavor()
    : m_eBuilding(BuildingTypes(-1)), m_iFavorPerTurn(0) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString BuildingFavor::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eBuilding: %i, m_iFavorPerTurn: %i", m_eBuilding, m_iFavorPerTurn);
    return text;
}
}
