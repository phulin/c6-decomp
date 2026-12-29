#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"

#include <cassert>

int main() {
    GameCore::City::Combat combat;
    combat.Initialize(nullptr);
    assert(!combat.HasSiegeProtection());
    assert(combat.GetHitPointsModifier() == 0);
    combat.ChangeHitPointsModifier(30);
    combat.ChangeOuterDefenseStrengthModifier(-2);
    combat.ChangeInnerDefenseStrengthModifier(5);
    combat.ChangeRangedStrikeStrengthModifier(7);
    combat.ChangeAttackRangeModifier(1);
    combat.ChangeAntiAirDefenseBonus(-1);
    combat.ChangeCityCombatBonus(4);
    combat.ChangeCityFriendlyCombatBonus(2);
    assert(combat.GetHitPointsModifier() == 30);
    assert(combat.GetOuterDefenseStrengthModifier() == -2);
    assert(combat.GetInnerDefenseStrengthModifier() == 5);
    assert(combat.GetRangedStrikeStrengthModifier() == 7);
    assert(combat.GetAttackRangeModifier() == 1);
    assert(combat.GetAntiAirDefenseBonus() == -1);
    assert(combat.GetCityCombatBonus() == 4);
    assert(combat.GetCityFriendlyCombatBonus() == 2);
    combat.Initialize(nullptr);
    assert(combat.GetCityFriendlyCombatBonus() == 0);
    assert(combat.GetOuterDefenseStrengthModifier() == 0);

    using namespace GameCore;
    const City::CityIdentityPressure identity{
        Player::CityID(), FixedPoint(2), FixedPoint(-1), FixedPoint(0.25f), FixedPoint(1.5f)};
    assert(identity.GetIdentityPressureTotal() == FixedPoint(2.75f));
    const City::CityReligiousPressure religion{
        Player::CityID(), ReligionTypes::RELIGION_PANTHEON, FixedPoint(3), FixedPoint(-0.5f)};
    assert(religion.GetReligiousPressureTotal() == FixedPoint(2.5f));

    const City::FreePowerSource empty;
    assert(empty.m_xAmount.GetRaw() == 0);
    assert(empty.m_eSource == FreePowerSourceTypes::NO_FREE_POWER_SOURCE_TYPE);
    assert(empty.m_iNumUniqueSources == 0 && !empty.m_kLocation.IsValid());
    const City::FreePowerSource source(FixedPoint(1.5f), FreePowerSourceTypes::FREE_POWER_SOURCE_GEOTHERMAL,
                                       3, PlotCoord(7, 12));
    assert(source.m_xAmount.GetRaw() == 384);
    assert(source.m_iNumUniqueSources == 3);
    assert(source.m_kLocation.x == 7 && source.m_kLocation.y == 12);

    const City::RequiredPowerSource required;
    assert(required.m_xAmount.GetRaw() == 0);
    assert(required.m_eBuildingSource == BuildingTypes::NO_BUILDING);
    assert(required.m_eProjectSource == ProjectTypes::NO_PROJECT);
}
