#include "GameCore/City/Combat.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/Manager.hpp"

#include <stdexcept>

namespace Simulation {
namespace {
using Int = std::int32_t;

Int add(Int a, Int b) noexcept { return Int(std::uint32_t(a) + std::uint32_t(b)); }
Int negate(Int value) noexcept { return Int(0u - std::uint32_t(value)); }
Int q8(Int value) noexcept { return Int(std::uint32_t(value) << 8); }

const GameCore::City::Instance* resolve(const GameCore::City::Placement& world, WorkerCityID key) {
    const auto player = world.players.find(key.owner);
    if (player == world.players.end()) return nullptr;
    return TeleportOperations::FindCity(player->second, key.id);
}
} // namespace

}

namespace GameCore::City {

// Linux XP2 RVA 0x2871b60
void Combat::Initialize(Instance& city) {
    parent = &city;
    // The attack allowance belongs to the city instance and is reset separately.
    outer_strength = inner_strength = ranged_modifier = hit_points_modifier = 0;
    siege_protection = false;
    anti_air = city_bonus = friendly_bonus = attack_range_modifier = 0;
}

// Linux XP2 RVA 0x28720e0
Instance& Combat::EditCity() {
    if (!parent) throw std::logic_error("City combat requires a parent city");
    return *parent;
}

// Linux XP2 RVA 0x28720f0
const Instance& Combat::GetCity() const {
    if (!parent) throw std::logic_error("City combat requires a parent city");
    return *parent;
}

// Linux XP2 RVA 0x2420270
void Combat::ChangeInnerDefenseStrengthModifier(Simulation::Int delta) noexcept {
    inner_strength = Simulation::add(inner_strength, delta);
}

// Linux XP2 RVA 0x2420290
void Combat::ChangeOuterDefenseStrengthModifier(Simulation::Int delta) noexcept {
    outer_strength = Simulation::add(outer_strength, delta);
}

// Linux XP2 RVA 0x2428440
void Combat::ChangeAntiAirDefenseBonus(Simulation::Int delta) noexcept {
    anti_air = Simulation::add(anti_air, delta);
}

// Linux XP2 RVA 0x2428520
void Combat::ChangeCityCombatBonus(Simulation::Int delta) noexcept {
    city_bonus = Simulation::add(city_bonus, delta);
}

// Linux XP2 RVA 0x242b330
void Combat::ChangeCityFriendlyCombatBonus(Simulation::Int delta) noexcept {
    friendly_bonus = Simulation::add(friendly_bonus, delta);
}

// Linux XP2 RVA 0x242b690
void Combat::ChangeAttackRangeModifier(Simulation::Int delta) noexcept {
    attack_range_modifier = Simulation::add(attack_range_modifier, delta);
}

// Linux XP2 RVA 0x2921a70
Simulation::Int Combat::GetOuterDefenseStrengthModifier() const noexcept { return outer_strength; }

// Linux XP2 RVA 0x2921aa0
Simulation::Int Combat::GetInnerDefenseStrengthModifier() const noexcept { return inner_strength; }

// Linux XP2 RVA 0x2921ac0
bool Combat::HasSiegeProtection() const noexcept { return siege_protection; }

// Linux XP2 RVA 0x2921b00
Simulation::Int Combat::GetAttackRangeModifier() const noexcept { return attack_range_modifier; }

// Linux XP2 RVA 0x2be23a0
Simulation::Int Combat::GetAntiAirDefenseBonus() const noexcept { return anti_air; }

// Linux XP2 RVA 0x2be23f0
Simulation::Int Combat::GetCityCombatBonus() const noexcept { return city_bonus; }

// Linux XP2 RVA 0x2be2430
Simulation::Int Combat::GetCityFriendlyCombatBonus() const noexcept { return friendly_bonus; }

// Linux XP2 RVA 0x2871fe0
void Combat::SetSiegeProtection(bool value, GameCore::Unit::Manager& manager) {
    siege_protection = value;
    const auto location = GetCity().GetLocation();
    auto& center = manager.districts.at(manager.world.grants.game.map->GetPlotIndex(location));
    manager.SetSiegeStatus(center, manager.IsBesieged(center, location));
}

} // namespace GameCore::City

namespace Simulation {

namespace Combat {

const GameCore::City::Instance* CityCombatPlots::WorkingCity() const {
    const auto* plot = world.grants.game.map->GetPlot(defender);
    return plot ? resolve(world, GrowthPlots::GetWorkingCity(world.GetCityAttributes(*plot))) : nullptr;
}

const GameCore::City::Instance* CityCombatPlots::OwningCity() const {
    const auto* plot = world.grants.game.map->GetPlot(target);
    if (!plot) return nullptr;
    const auto& tile = world.GetCityAttributes(*plot);
    return tile.purchased ? resolve(world, {tile.GetPlayer(), tile.purchased->id}) : nullptr;
}

// Linux XP2 RVA 0x2bdbed0
Int GetCityCombatBonus(const MeleeUnit& unit, const MeleeContext& context) {
    if (unit.religious_strength > 0 || !context.has_defender_plot || !context.cities) return 0;
    const auto* city = context.cities->WorkingCity();
    if (!city || city->GetOwner() != unit.owner) return 0;
    return q8(city->GetCombat().GetCityCombatBonus());
}

// Linux XP2 RVA 0x2bdc590
Int GetCityFriendlyCombatBonus(const MeleeUnit& unit, const MeleeContext& context) {
    if (unit.religious_strength > 0 || !context.has_defender_plot || !context.cities) return 0;
    const auto& plots = *context.cities;
    const auto* city = plots.WorkingCity();
    if (!city) return 0;
    const auto owner = city->GetOwner();
    const auto suzerain = plots.suzerain(owner);
    if (owner != unit.owner && !plots.teams_friendly(owner, unit.owner) && suzerain != unit.owner)
        return 0;
    return q8(city->GetCombat().GetCityFriendlyCombatBonus());
}

} // namespace Combat

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2345900
bool AdjustCitiesUrbanDefenses::Initialize(std::optional<Simulation::CityCombat::Int> defense_value_q8) {
    defense_value = defense_value_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2345980
bool AdjustCitiesUrbanDefenses::Apply(Simulation::CityTransfer::CityRules& rules, const Simulation::FoundCity::Player& player) const {
    rules.SetCityUrbanDefenses(player, defense_value);
    return true;
}

// Linux XP2 RVA 0x23459a0
bool AdjustCitiesUrbanDefenses::Remove(Simulation::CityTransfer::CityRules& rules, const Simulation::FoundCity::Player& player) const {
    // XP2 writes the logical inverse even though DefenseValue is an integer.
    rules.SetCityUrbanDefenses(player, !defense_value);
    return true;
}

// Linux XP2 RVA 0x23a2aa0
bool AdjustCityAttacksPerTurn::Initialize(std::optional<Simulation::CityCombat::Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23a2b20
bool AdjustCityAttacksPerTurn::Apply(Simulation::CityRangeAttack::District& center) const {
    center.city.EditCombat().ChangeAttacksPerTurn(amount);
    center.ChangeRemainingAttackCount(amount);
    return true;
}

// Linux XP2 RVA 0x23a2b60
bool AdjustCityAttacksPerTurn::Remove(Simulation::CityRangeAttack::District& center) const {
    center.city.EditCombat().ChangeAttacksPerTurn(Simulation::negate(amount));
    center.ChangeRemainingAttackCount(Simulation::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23a3b60
bool AdjustCitySiegeProtection::Initialize(std::optional<bool> protected_value) {
    protect = protected_value.value_or(false);
    return true;
}

// Linux XP2 RVA 0x23a3bc0
bool AdjustCitySiegeProtection::Apply(GameCore::City::Instance& city, GameCore::Unit::Manager& manager) const {
    city.EditCombat().SetSiegeProtection(protect, manager);
    return true;
}

// Linux XP2 RVA 0x23a3be0
bool AdjustCitySiegeProtection::Remove(GameCore::City::Instance& city, GameCore::Unit::Manager& manager) const {
    city.EditCombat().SetSiegeProtection(!protect, manager);
    return true;
}

// Linux XP2 RVA 0x23cf220
bool AdjustCityPreventBypassOuterDefenses::Initialize() { return true; }

// Linux XP2 RVA 0x23cf230
bool AdjustCityPreventBypassOuterDefenses::Apply(GameCore::City::Instance& city) const {
    city.SetPreventBypassOuterDefenses();
    return true;
}

// Linux XP2 RVA 0x23cf240
bool AdjustCityPreventBypassOuterDefenses::Remove(GameCore::City::Instance& city) const {
    city.RemovePreventBypassOuterDefenses();
    return true;
}

// Linux XP2 RVA 0x23cf270
bool AdjustCityPreventMeleeAttackOuterDefenses::Initialize() { return true; }

// Linux XP2 RVA 0x23cf280
bool AdjustCityPreventMeleeAttackOuterDefenses::Apply(GameCore::City::Instance& city) const {
    city.SetPreventMeleeAttackOuterDefenses();
    return true;
}

// Linux XP2 RVA 0x23cf290
bool AdjustCityPreventMeleeAttackOuterDefenses::Remove(GameCore::City::Instance& city) const {
    city.RemovePreventMeleeAttackOuterDefenses();
    return true;
}

// Linux XP2 RVA 0x23cfe20
bool AdjustDistrictAttackRange::Initialize(std::optional<Simulation::CityCombat::Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23cfea0
bool AdjustDistrictAttackRange::Apply(GameCore::City::Instance* city) const {
    if (!city) return false;
    city->EditCombat().ChangeAttackRangeModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23cfed0
bool AdjustDistrictAttackRange::Remove(GameCore::City::Instance* city) const {
    if (!city) return false;
    city->EditCombat().ChangeAttackRangeModifier(Simulation::negate(amount));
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

// XP2 pending 0x24701a0
void AdjustCitiesUrbanDefenses::Construct() {
    /* XP2 assembly
    0x24701a0: push   rbx
    0x24701a1: mov    rbx,rdi
    0x24701a4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24701a9: mov    rax,QWORD PTR [rip+0x169d6c0]        # 3b0d870 <vtable for GameEffects::Effects::AdjustCitiesUrbanDefenses+0xd3178>
    0x24701b0: add    rax,0x10
    0x24701b4: mov    QWORD PTR [rbx],rax
    0x24701b7: pop    rbx
    0x24701b8: ret
    */
    ::xp2::unimplemented(0x24701a0);
}

// Linux XP2 RVA 0x23a24c0
const char* AdjustCityAirDefenseBonus::GetTypeName() { return "EFFECT_ADJUST_CITY_AIR_DEFENSE_BONUS"; }

// Linux XP2 RVA 0x23a24d0
void AdjustCityAirDefenseBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a2a80
const char* AdjustCityAttacksPerTurn::GetTypeName() { return "EFFECT_ADJUST_CITY_ATTACKS_PER_TURN"; }

// Linux XP2 RVA 0x23a2a90
void AdjustCityAttacksPerTurn::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2578770
void AdjustCityAttacksPerTurn::Construct() {
    /* XP2 assembly
    0x2578770: push   rbx
    0x2578771: mov    rbx,rdi
    0x2578774: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2578779: mov    rax,QWORD PTR [rip+0x1598938]        # 3b110b8 <vtable for GameEffects::Effects::AdjustCityAttacksPerTurn+0xc09a0>
    0x2578780: add    rax,0x10
    0x2578784: mov    QWORD PTR [rbx],rax
    0x2578787: pop    rbx
    0x2578788: ret
    */
    ::xp2::unimplemented(0x2578770);
}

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

// XP2 pending 0x25eca60
void AdjustCityPreventBypassOuterDefenses::Construct() {
    /* XP2 assembly
    0x25eca60: push   rbx
    0x25eca61: mov    rbx,rdi
    0x25eca64: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25eca69: mov    rax,QWORD PTR [rip+0x1532500]        # 3b1ef70 <vtable for GameEffects::Effects::AdjustCityPreventBypassOuterDefenses+0xc6098>
    0x25eca70: add    rax,0x10
    0x25eca74: mov    QWORD PTR [rbx],rax
    0x25eca77: pop    rbx
    0x25eca78: ret
    */
    ::xp2::unimplemented(0x25eca60);
}

// Linux XP2 RVA 0x23cf250
const char* AdjustCityPreventMeleeAttackOuterDefenses::GetTypeName() { return "EFFECT_ADJUST_CITY_PREVENT_MELEE_ATTACK_OUTER_DEFENSES"; }

// Linux XP2 RVA 0x23cf260
void AdjustCityPreventMeleeAttackOuterDefenses::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25ecfa0
void AdjustCityPreventMeleeAttackOuterDefenses::Construct() {
    /* XP2 assembly
    0x25ecfa0: push   rbx
    0x25ecfa1: mov    rbx,rdi
    0x25ecfa4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25ecfa9: mov    rax,QWORD PTR [rip+0x152d2a8]        # 3b1a258 <vtable for GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses+0xc12e0>
    0x25ecfb0: add    rax,0x10
    0x25ecfb4: mov    QWORD PTR [rbx],rax
    0x25ecfb7: pop    rbx
    0x25ecfb8: ret
    */
    ::xp2::unimplemented(0x25ecfa0);
}

// Linux XP2 RVA 0x23478a0
const char* AdjustCityRangedStrike::GetTypeName() { return "EFFECT_ADJUST_CITY_RANGED_STRIKE"; }

// Linux XP2 RVA 0x23478b0
void AdjustCityRangedStrike::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a3b40
const char* AdjustCitySiegeProtection::GetTypeName() { return "EFFECT_ADJUST_CITY_SIEGE_PROTECTION"; }

// Linux XP2 RVA 0x23a3b50
void AdjustCitySiegeProtection::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x257e870
void AdjustCitySiegeProtection::Construct() {
    /* XP2 assembly
    0x257e870: push   rbx
    0x257e871: mov    rbx,rdi
    0x257e874: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x257e879: mov    rax,QWORD PTR [rip+0x1588f90]        # 3b07810 <vtable for GameEffects::Effects::AdjustCitySiegeProtection+0xb65b8>
    0x257e880: add    rax,0x10
    0x257e884: mov    QWORD PTR [rbx],rax
    0x257e887: pop    rbx
    0x257e888: ret
    */
    ::xp2::unimplemented(0x257e870);
}

// Linux XP2 RVA 0x23cfe00
const char* AdjustDistrictAttackRange::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_ATTACK_RANGE"; }

// Linux XP2 RVA 0x23cfe10
void AdjustDistrictAttackRange::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25f0ac0
void AdjustDistrictAttackRange::Construct() {
    /* XP2 assembly
    0x25f0ac0: push   rbx
    0x25f0ac1: mov    rbx,rdi
    0x25f0ac4: call   1f9d890 <GameEffects::Effects::DistrictEffect::DistrictEffect()@plt>
    0x25f0ac9: mov    rax,QWORD PTR [rip+0x1530298]        # 3b20d68 <vtable for GameEffects::Effects::AdjustDistrictAttackRange+0xc7720>
    0x25f0ad0: add    rax,0x10
    0x25f0ad4: mov    QWORD PTR [rbx],rax
    0x25f0ad7: pop    rbx
    0x25f0ad8: ret
    */
    ::xp2::unimplemented(0x25f0ac0);
}

} // namespace GameEffects::Effects
