#include "GameCore/Player/DistrictAndBuildingsCreateUnitWithAbilityByClass.hpp"
#include "AutoVariableString.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2ae44b0
DistrictAndBuildingsCreateUnitWithAbilityByClass::DistrictAndBuildingsCreateUnitWithAbilityByClass()
    : m_eAbility(static_cast<decltype(m_eAbility)>(-1)), m_eDistrict(static_cast<decltype(m_eDistrict)>(-1)), m_ePromotionClass(UnitPromotionClassTypes::NO_PROMOTION_CLASS) {}

// Linux XP2 RVA 0x2ae4910
AutoVariableString DistrictAndBuildingsCreateUnitWithAbilityByClass::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eAbility=%i, m_eDistrict=%i, m_ePromotionClass=%i",
        m_eAbility, m_eDistrict, m_ePromotionClass);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2ae2ec0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DistrictAndBuildingsCreateUnitWithAbilityByClass & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
