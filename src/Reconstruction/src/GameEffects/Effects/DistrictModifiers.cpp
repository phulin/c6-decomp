#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustDistrictAmenity.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustDistrictAttackRange.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustDistrictHousing.h"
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
