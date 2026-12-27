#include "GameCore/City/Instance.inl"
#include "GameCore/District/Instance.hpp"
#include "GameEffects/Effects/AdjustDistrictAmenity.hpp"
#include "GameEffects/Effects/AdjustDistrictAttackRange.hpp"
#include "GameEffects/Effects/AdjustDistrictHousing.hpp"
#include "au/GameEffects/Effects/DistrictModifiers.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234a240
bool AdjustDistrictAmenity::Apply(GameEffects::DistrictReference object) {
    object->EditCity()->EditGrowth().ChangeAmenitiesFromDistricts(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234a270
bool AdjustDistrictAmenity::Remove(GameEffects::DistrictReference object) {
    object->EditCity()->EditGrowth().ChangeAmenitiesFromDistricts(-m_Amount);
    return true;
}

// Linux XP2 RVA 0x23cfea0
bool AdjustDistrictAttackRange::Apply(GameEffects::DistrictReference object) {
    auto* city = object->EditCity();
    if (!city) return false;
    city->EditCombat().ChangeAttackRangeModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23cfed0
bool AdjustDistrictAttackRange::Remove(GameEffects::DistrictReference object) {
    auto* city = object->EditCity();
    if (!city) return false;
    city->EditCombat().ChangeAttackRangeModifier(-m_Amount);
    return true;
}

// Linux XP2 RVA 0x234a820
bool AdjustDistrictHousing::Apply(GameEffects::DistrictReference object) {
    object->EditCity()->EditGrowth().ChangeHousingFromDistrictsModifer(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234a850
bool AdjustDistrictHousing::Remove(GameEffects::DistrictReference object) {
    object->EditCity()->EditGrowth().ChangeHousingFromDistrictsModifer(-m_Amount);
    return true;
}

} // namespace GameEffects::Effects
