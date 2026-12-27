#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/DistrictTypes.hpp"
#include "GameCore/UnitAbilityTypes.hpp"
#include "GameCore/UnitPromotionClassTypes.hpp"

namespace GameCore::Player {

struct DistrictAndBuildingsCreateUnitWithAbilityByClass {
    GameCore::UnitAbilityTypes m_eAbility;
    GameCore::DistrictTypes m_eDistrict;
    GameCore::UnitPromotionClassTypes m_ePromotionClass;
    // XP2 declaration 0x2ae4910
    AutoVariableString toString() const;
    // XP2 declaration 0x2ae44b0
    DistrictAndBuildingsCreateUnitWithAbilityByClass();
};

} // namespace GameCore::Player
