#pragma once

#include "GameCore/GameCoreTypes.hpp"

class AutoVariableString;
namespace GameCore {
enum class DistrictTypes : int;
enum class UnitAbilityTypes : int;
}

namespace GameCore::Player {

class DistrictAndBuildingsCreateUnitWithAbilityByClass {
public:
    DistrictAndBuildingsCreateUnitWithAbilityByClass();
    // XP2 declaration 0x2ae4910
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;

    GameCore::UnitAbilityTypes m_eAbility;  // 0x0
    GameCore::DistrictTypes m_eDistrict;  // 0x4
    GameCore::UnitPromotionClassTypes m_ePromotionClass;  // 0x8
};

} // namespace GameCore::Player
