#include "GameCore/Player/DistrictAndBuildingsCreateUnitWithAbilityByClass.hpp"
#include "AutoVariableString.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2ae44b0
DistrictAndBuildingsCreateUnitWithAbilityByClass::DistrictAndBuildingsCreateUnitWithAbilityByClass()
    : m_eAbility{-1}, m_eDistrict{-1}, m_ePromotionClass(UnitPromotionClassTypes::NO_PROMOTION_CLASS) {}

} // namespace GameCore::Player
