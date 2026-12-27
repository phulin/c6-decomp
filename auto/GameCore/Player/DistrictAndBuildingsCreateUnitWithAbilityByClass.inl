#pragma once
#include "GameCore/Player/DistrictAndBuildingsCreateUnitWithAbilityByClass.hpp"
namespace GameCore::Player {
inline DistrictAndBuildingsCreateUnitWithAbilityByClass::DistrictAndBuildingsCreateUnitWithAbilityByClass()
    : m_eAbility(static_cast<decltype(m_eAbility)>(-1)), m_eDistrict(static_cast<decltype(m_eDistrict)>(-1)), m_ePromotionClass(UnitPromotionClassTypes::NO_PROMOTION_CLASS) {}
}
