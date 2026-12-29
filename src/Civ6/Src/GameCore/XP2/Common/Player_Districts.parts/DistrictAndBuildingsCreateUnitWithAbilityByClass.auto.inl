#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
namespace GameCore::Player {
inline DistrictAndBuildingsCreateUnitWithAbilityByClass::DistrictAndBuildingsCreateUnitWithAbilityByClass()
    : m_eAbility(static_cast<decltype(m_eAbility)>(-1)), m_eDistrict(static_cast<decltype(m_eDistrict)>(-1)), m_ePromotionClass(UnitPromotionClassTypes::NO_PROMOTION_CLASS) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString DistrictAndBuildingsCreateUnitWithAbilityByClass::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eAbility=%i, m_eDistrict=%i, m_ePromotionClass=%i",
        m_eAbility, m_eDistrict, m_ePromotionClass);
    return text;
}
}
