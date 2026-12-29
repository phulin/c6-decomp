#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
namespace GameCore::Player {
inline DistrictCreateUnit::DistrictCreateUnit()
    : m_eDistrict(static_cast<decltype(m_eDistrict)>(-1)), m_eUnitTypeHash(Utilities::MakeHash("NO_UNIT")) {}
}
namespace GameCore::Player {
inline AutoVariableString DistrictCreateUnit::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eDistrict=%i, m_eYm_eUnitTypeHashield=%i", m_eDistrict, m_eUnitTypeHash);
    return text;
}
}
