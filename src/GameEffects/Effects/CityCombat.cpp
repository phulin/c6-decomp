#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameEffects/Effects/CityCombat.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Unit/Manager.hpp"

namespace Simulation {
namespace {
using Int = std::int32_t;
Int negate(Int value) noexcept { return Int(0u - std::uint32_t(value)); }

bool ChangeCityAttacks(GameCore::City::Instance& city, int delta) {
    auto* districts = city.EditDistricts().production;
    auto* center = districts ? districts->EditDistrictAt(city.GetLocation()) : nullptr;
    if (!center || !center->defenses) return false;
    city.EditCombat().ChangeAttacksPerTurn(delta);
    CityDefenses defenses{};
    CityRangeAttack::District district{{city.GetOwner(), center->GetID()}, city.GetLocation(),
                                       city, *center->defenses, defenses};
    district.ChangeRemainingAttackCount(delta);
    return true;
}
} // namespace
} // namespace Simulation

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2345900
bool AdjustCitiesUrbanDefenses::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iDefenseValue = GameCore::FixedPoint::AsInt(args.GetNumericValue("DefenseValue", 0));
    return true;
}

// Linux XP2 RVA 0x2345980
bool AdjustCitiesUrbanDefenses::Apply(PlayerReference player) {
    auto& cities = *player->EditCities();
    auto& owner = player->roster->player;
    owner.world.city_rules.at(owner.owner).SetCityUrbanDefenses(cities, m_iDefenseValue);
    return true;
}

// Linux XP2 RVA 0x23459a0
bool AdjustCitiesUrbanDefenses::Remove(PlayerReference player) {
    auto& cities = *player->EditCities();
    auto& owner = player->roster->player;
    // XP2 writes the logical inverse even though DefenseValue is an integer.
    owner.world.city_rules.at(owner.owner).SetCityUrbanDefenses(cities, !m_iDefenseValue);
    return true;
}

// Linux XP2 RVA 0x23a2aa0
bool AdjustCityAttacksPerTurn::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a2b20
bool AdjustCityAttacksPerTurn::Apply(CityReference city) { return Simulation::ChangeCityAttacks(*city, m_Amount); }

// Linux XP2 RVA 0x23a2b60
bool AdjustCityAttacksPerTurn::Remove(CityReference city) { return Simulation::ChangeCityAttacks(*city, Simulation::negate(m_Amount)); }

// Linux XP2 RVA 0x23a3b60
bool AdjustCitySiegeProtection::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    b_Protected = args.GetBooleanValue("Protected", false);
    return true;
}

// Linux XP2 RVA 0x23a3bc0
bool AdjustCitySiegeProtection::Apply(CityReference city) {
    city->EditCombat().SetSiegeProtection(b_Protected);
    return true;
}

// Linux XP2 RVA 0x23a3be0
bool AdjustCitySiegeProtection::Remove(CityReference city) {
    city->EditCombat().SetSiegeProtection(!b_Protected);
    return true;
}

// Linux XP2 RVA 0x23cf220
bool AdjustCityPreventBypassOuterDefenses::Initialize(const EffectParameters&) { return true; }

// Linux XP2 RVA 0x23cf230
bool AdjustCityPreventBypassOuterDefenses::Apply(CityReference city) {
    city->SetPreventBypassOuterDefenses();
    return true;
}

// Linux XP2 RVA 0x23cf240
bool AdjustCityPreventBypassOuterDefenses::Remove(CityReference city) {
    city->RemovePreventBypassOuterDefenses();
    return true;
}

// Linux XP2 RVA 0x23cf270
bool AdjustCityPreventMeleeAttackOuterDefenses::Initialize(const EffectParameters&) { return true; }

// Linux XP2 RVA 0x23cf280
bool AdjustCityPreventMeleeAttackOuterDefenses::Apply(CityReference city) {
    city->SetPreventMeleeAttackOuterDefenses();
    return true;
}

// Linux XP2 RVA 0x23cf290
bool AdjustCityPreventMeleeAttackOuterDefenses::Remove(CityReference city) {
    city->RemovePreventMeleeAttackOuterDefenses();
    return true;
}

// Linux XP2 RVA 0x23cfe20
bool AdjustDistrictAttackRange::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23cfea0
bool AdjustDistrictAttackRange::Apply(DistrictReference district) {
    auto* city = district->EditCity();
    if (!city) return false;
    city->EditCombat().ChangeAttackRangeModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23cfed0
bool AdjustDistrictAttackRange::Remove(DistrictReference district) {
    auto* city = district->EditCity();
    if (!city) return false;
    city->EditCombat().ChangeAttackRangeModifier(Simulation::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2343800
bool AdjustCityHitPoints::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2343880
bool AdjustCityHitPoints::Apply(CityReference city) {
    city->EditCombat().ChangeHitPointsModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23438a0
bool AdjustCityHitPoints::Remove(CityReference city) {
    city->EditCombat().ChangeHitPointsModifier(Simulation::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2347190
bool AdjustCityInnerDefense::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2347210
bool AdjustCityInnerDefense::Apply(CityReference city) {
    city->EditCombat().ChangeInnerDefenseStrengthModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2347230
bool AdjustCityInnerDefense::Remove(CityReference city) {
    city->EditCombat().ChangeInnerDefenseStrengthModifier(Simulation::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2347270
bool AdjustCityOuterDefense::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23472f0
bool AdjustCityOuterDefense::Apply(CityReference city) {
    city->EditCombat().ChangeOuterDefenseStrengthModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2347310
bool AdjustCityOuterDefense::Remove(CityReference city) {
    city->EditCombat().ChangeOuterDefenseStrengthModifier(Simulation::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23478c0
bool AdjustCityRangedStrike::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2347940
bool AdjustCityRangedStrike::Apply(CityReference city) {
    city->EditCombat().ChangeRangedStrikeStrengthModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2347960
bool AdjustCityRangedStrike::Remove(CityReference city) {
    city->EditCombat().ChangeRangedStrikeStrengthModifier(Simulation::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23a24e0
bool AdjustCityAirDefenseBonus::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a2560
bool AdjustCityAirDefenseBonus::Apply(CityReference city) {
    city->EditCombat().ChangeAntiAirDefenseBonus(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a2580
bool AdjustCityAirDefenseBonus::Remove(CityReference city) {
    city->EditCombat().ChangeAntiAirDefenseBonus(Simulation::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23a2c90
bool AdjustCityCombatBonus::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a2d10
bool AdjustCityCombatBonus::Apply(CityReference city) {
    city->EditCombat().ChangeCityCombatBonus(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a2d30
bool AdjustCityCombatBonus::Remove(CityReference city) {
    city->EditCombat().ChangeCityCombatBonus(Simulation::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23ced80
bool AdjustCityFriendlyCombatBonus::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23cee00
bool AdjustCityFriendlyCombatBonus::Apply(CityReference city) {
    city->EditCombat().ChangeCityFriendlyCombatBonus(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23cee20
bool AdjustCityFriendlyCombatBonus::Remove(CityReference city) {
    city->EditCombat().ChangeCityFriendlyCombatBonus(Simulation::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23458e0
const char* AdjustCitiesUrbanDefenses::GetTypeName() { return "EFFECT_ADJUST_CITIES_HAS_URBAN_DEFENSES"; }

// Linux XP2 RVA 0x23458f0
void AdjustCitiesUrbanDefenses::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a24c0
const char* AdjustCityAirDefenseBonus::GetTypeName() { return "EFFECT_ADJUST_CITY_AIR_DEFENSE_BONUS"; }

// Linux XP2 RVA 0x23a24d0
void AdjustCityAirDefenseBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a2a80
const char* AdjustCityAttacksPerTurn::GetTypeName() { return "EFFECT_ADJUST_CITY_ATTACKS_PER_TURN"; }

// Linux XP2 RVA 0x23a2a90
void AdjustCityAttacksPerTurn::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a2c70
const char* AdjustCityCombatBonus::GetTypeName() { return "EFFECT_ADJUST_CITY_COMBAT_BONUS"; }

// Linux XP2 RVA 0x23a2c80
void AdjustCityCombatBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23ced60
const char* AdjustCityFriendlyCombatBonus::GetTypeName() { return "EFFECT_ADJUST_CITY_FRIENDLY_COMBAT_BONUS"; }

// Linux XP2 RVA 0x23ced70
void AdjustCityFriendlyCombatBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23437e0
const char* AdjustCityHitPoints::GetTypeName() { return "EFFECT_ADJUST_CITY_HIT_POINTS"; }

// Linux XP2 RVA 0x23437f0
void AdjustCityHitPoints::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2347170
const char* AdjustCityInnerDefense::GetTypeName() { return "EFFECT_ADJUST_CITY_INNER_DEFENSE"; }

// Linux XP2 RVA 0x2347180
void AdjustCityInnerDefense::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2347250
const char* AdjustCityOuterDefense::GetTypeName() { return "EFFECT_ADJUST_CITY_OUTER_DEFENSE"; }

// Linux XP2 RVA 0x2347260
void AdjustCityOuterDefense::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23cf200
const char* AdjustCityPreventBypassOuterDefenses::GetTypeName() { return "EFFECT_ADJUST_CITY_PREVENT_BYPASS_OUTER_DEFENSES"; }

// Linux XP2 RVA 0x23cf210
void AdjustCityPreventBypassOuterDefenses::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23cf250
const char* AdjustCityPreventMeleeAttackOuterDefenses::GetTypeName() { return "EFFECT_ADJUST_CITY_PREVENT_MELEE_ATTACK_OUTER_DEFENSES"; }

// Linux XP2 RVA 0x23cf260
void AdjustCityPreventMeleeAttackOuterDefenses::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23478a0
const char* AdjustCityRangedStrike::GetTypeName() { return "EFFECT_ADJUST_CITY_RANGED_STRIKE"; }

// Linux XP2 RVA 0x23478b0
void AdjustCityRangedStrike::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a3b40
const char* AdjustCitySiegeProtection::GetTypeName() { return "EFFECT_ADJUST_CITY_SIEGE_PROTECTION"; }

// Linux XP2 RVA 0x23a3b50
void AdjustCitySiegeProtection::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23cfe00
const char* AdjustDistrictAttackRange::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_ATTACK_RANGE"; }

// Linux XP2 RVA 0x23cfe10
void AdjustDistrictAttackRange::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Effects
