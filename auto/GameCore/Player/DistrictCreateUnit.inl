#pragma once
#include "GameCore/Player/DistrictCreateUnit.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Utilities/Functions.hpp"
namespace GameCore::Player {
inline DistrictCreateUnit::DistrictCreateUnit()
    : m_eDistrict(static_cast<decltype(m_eDistrict)>(-1)), m_eUnitTypeHash(Utilities::MakeHash("NO_UNIT")) {}
}
