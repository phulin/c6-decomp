#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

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
