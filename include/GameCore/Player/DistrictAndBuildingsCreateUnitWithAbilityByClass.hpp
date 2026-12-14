#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Player {

class DistrictAndBuildingsCreateUnitWithAbilityByClass {
public:
    // XP2 declaration 0x2ae44b0
    DistrictAndBuildingsCreateUnitWithAbilityByClass();
    // XP2 declaration 0x2ae4910
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::UnitAbilityTypes m_eAbility;  // 0x0
    GameCore::DistrictTypes m_eDistrict;  // 0x4
    GameCore::UnitPromotionClassTypes m_ePromotionClass;  // 0x8
};

} // namespace GameCore::Player
