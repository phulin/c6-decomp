#include "c6/city_combat_state.hpp"

#include "c6/city_range_attack.hpp"
#include "c6/city_transfer.hpp"
#include "c6/teleport_operations.hpp"
#include "c6/unit_lifetime.hpp"

#include <stdexcept>

namespace c6 {
namespace {
using Int = std::int32_t;

Int add(Int a, Int b) noexcept { return Int(std::uint32_t(a) + std::uint32_t(b)); }
Int negate(Int value) noexcept { return Int(0u - std::uint32_t(value)); }
Int q8(Int value) noexcept { return Int(std::uint32_t(value) << 8); }

const found_city::Record* resolve(const found_city::World& world, WorkerCityID key) {
    const auto player = world.players.find(key.owner);
    if (player == world.players.end()) return nullptr;
    return teleport_operations::FindCity(player->second, key.id);
}
} // namespace

// Linux XP2 RVA 0x2871b60
void CityCombat::Initialize(found_city::Record& city) {
    parent = &city;
    // The attack allowance belongs to the city instance and is reset separately.
    outer_strength = inner_strength = ranged_modifier = hit_points_modifier = 0;
    siege_protection = false;
    anti_air = city_bonus = friendly_bonus = attack_range_modifier = 0;
}

// Linux XP2 RVA 0x28720e0
found_city::Record& CityCombat::EditCity() {
    if (!parent) throw std::logic_error("City combat requires a parent city");
    return *parent;
}

// Linux XP2 RVA 0x28720f0
const found_city::Record& CityCombat::GetCity() const {
    if (!parent) throw std::logic_error("City combat requires a parent city");
    return *parent;
}

// Linux XP2 RVA 0x2420270
void CityCombat::ChangeInnerDefenseStrengthModifier(Int delta) noexcept {
    inner_strength = add(inner_strength, delta);
}

// Linux XP2 RVA 0x2420290
void CityCombat::ChangeOuterDefenseStrengthModifier(Int delta) noexcept {
    outer_strength = add(outer_strength, delta);
}

// Linux XP2 RVA 0x2428440
void CityCombat::ChangeAntiAirDefenseBonus(Int delta) noexcept {
    anti_air = add(anti_air, delta);
}

// Linux XP2 RVA 0x2428520
void CityCombat::ChangeCityCombatBonus(Int delta) noexcept {
    city_bonus = add(city_bonus, delta);
}

// Linux XP2 RVA 0x242b330
void CityCombat::ChangeCityFriendlyCombatBonus(Int delta) noexcept {
    friendly_bonus = add(friendly_bonus, delta);
}

// Linux XP2 RVA 0x242b690
void CityCombat::ChangeAttackRangeModifier(Int delta) noexcept {
    attack_range_modifier = add(attack_range_modifier, delta);
}

// Linux XP2 RVA 0x2921a70
Int CityCombat::GetOuterDefenseStrengthModifier() const noexcept { return outer_strength; }

// Linux XP2 RVA 0x2921aa0
Int CityCombat::GetInnerDefenseStrengthModifier() const noexcept { return inner_strength; }

// Linux XP2 RVA 0x2921ac0
bool CityCombat::HasSiegeProtection() const noexcept { return siege_protection; }

// Linux XP2 RVA 0x2921b00
Int CityCombat::GetAttackRangeModifier() const noexcept { return attack_range_modifier; }

// Linux XP2 RVA 0x2be23a0
Int CityCombat::GetAntiAirDefenseBonus() const noexcept { return anti_air; }

// Linux XP2 RVA 0x2be23f0
Int CityCombat::GetCityCombatBonus() const noexcept { return city_bonus; }

// Linux XP2 RVA 0x2be2430
Int CityCombat::GetCityFriendlyCombatBonus() const noexcept { return friendly_bonus; }

// Linux XP2 RVA 0x2871fe0
void CityCombat::SetSiegeProtection(bool value, unit_lifetime::Manager& manager) {
    siege_protection = value;
    const auto location = GetCity().GetLocation();
    auto& center = manager.districts.at(manager.world.grants.game.map->GetPlotIndex(location));
    manager.SetSiegeStatus(center, manager.IsBesieged(center, location));
}

namespace combat {

const found_city::Record* CityCombatPlots::WorkingCity() const {
    const auto* plot = world.grants.game.map->GetPlot(defender);
    return plot ? resolve(world, GrowthPlots::GetWorkingCity(world.GetCityAttributes(*plot))) : nullptr;
}

const found_city::Record* CityCombatPlots::OwningCity() const {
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

} // namespace combat

namespace city_combat {

// Linux XP2 RVA 0x2345900
bool AdjustCitiesUrbanDefenses::Initialize(std::optional<Int> defense_value_q8) {
    defense_value = defense_value_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2345980
bool AdjustCitiesUrbanDefenses::Apply(city_transfer::CityRules& rules, const found_city::Player& player) const {
    rules.SetCityUrbanDefenses(player, defense_value);
    return true;
}

// Linux XP2 RVA 0x23459a0
bool AdjustCitiesUrbanDefenses::Remove(city_transfer::CityRules& rules, const found_city::Player& player) const {
    // XP2 writes the logical inverse even though DefenseValue is an integer.
    rules.SetCityUrbanDefenses(player, !defense_value);
    return true;
}

// Linux XP2 RVA 0x23a2aa0
bool AdjustCityAttacksPerTurn::Initialize(std::optional<Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23a2b20
bool AdjustCityAttacksPerTurn::Apply(city_range_attack::District& center) const {
    center.city.EditCombat().ChangeAttacksPerTurn(amount);
    center.ChangeRemainingAttackCount(amount);
    return true;
}

// Linux XP2 RVA 0x23a2b60
bool AdjustCityAttacksPerTurn::Remove(city_range_attack::District& center) const {
    center.city.EditCombat().ChangeAttacksPerTurn(negate(amount));
    center.ChangeRemainingAttackCount(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23a3b60
bool AdjustCitySiegeProtection::Initialize(std::optional<bool> protected_value) {
    protect = protected_value.value_or(false);
    return true;
}

// Linux XP2 RVA 0x23a3bc0
bool AdjustCitySiegeProtection::Apply(Record& city, unit_lifetime::Manager& manager) const {
    city.EditCombat().SetSiegeProtection(protect, manager);
    return true;
}

// Linux XP2 RVA 0x23a3be0
bool AdjustCitySiegeProtection::Remove(Record& city, unit_lifetime::Manager& manager) const {
    city.EditCombat().SetSiegeProtection(!protect, manager);
    return true;
}

// Linux XP2 RVA 0x23cf220
bool AdjustCityPreventBypassOuterDefenses::Initialize() { return true; }

// Linux XP2 RVA 0x23cf230
bool AdjustCityPreventBypassOuterDefenses::Apply(Record& city) const {
    city.SetPreventBypassOuterDefenses();
    return true;
}

// Linux XP2 RVA 0x23cf240
bool AdjustCityPreventBypassOuterDefenses::Remove(Record& city) const {
    city.RemovePreventBypassOuterDefenses();
    return true;
}

// Linux XP2 RVA 0x23cf270
bool AdjustCityPreventMeleeAttackOuterDefenses::Initialize() { return true; }

// Linux XP2 RVA 0x23cf280
bool AdjustCityPreventMeleeAttackOuterDefenses::Apply(Record& city) const {
    city.SetPreventMeleeAttackOuterDefenses();
    return true;
}

// Linux XP2 RVA 0x23cf290
bool AdjustCityPreventMeleeAttackOuterDefenses::Remove(Record& city) const {
    city.RemovePreventMeleeAttackOuterDefenses();
    return true;
}

// Linux XP2 RVA 0x23cfe20
bool AdjustDistrictAttackRange::Initialize(std::optional<Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23cfea0
bool AdjustDistrictAttackRange::Apply(Record* city) const {
    if (!city) return false;
    city->EditCombat().ChangeAttackRangeModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23cfed0
bool AdjustDistrictAttackRange::Remove(Record* city) const {
    if (!city) return false;
    city->EditCombat().ChangeAttackRangeModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x2343800
bool AdjustCityHitPoints::Initialize(std::optional<Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2343880
bool AdjustCityHitPoints::Apply(Record& city) const {
    city.EditCombat().ChangeHitPointsModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23438a0
bool AdjustCityHitPoints::Remove(Record& city) const {
    city.EditCombat().ChangeHitPointsModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x2347190
bool AdjustCityInnerDefense::Initialize(std::optional<Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2347210
bool AdjustCityInnerDefense::Apply(Record& city) const {
    city.EditCombat().ChangeInnerDefenseStrengthModifier(amount);
    return true;
}

// Linux XP2 RVA 0x2347230
bool AdjustCityInnerDefense::Remove(Record& city) const {
    city.EditCombat().ChangeInnerDefenseStrengthModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x2347270
bool AdjustCityOuterDefense::Initialize(std::optional<Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23472f0
bool AdjustCityOuterDefense::Apply(Record& city) const {
    city.EditCombat().ChangeOuterDefenseStrengthModifier(amount);
    return true;
}

// Linux XP2 RVA 0x2347310
bool AdjustCityOuterDefense::Remove(Record& city) const {
    city.EditCombat().ChangeOuterDefenseStrengthModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23478c0
bool AdjustCityRangedStrike::Initialize(std::optional<Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2347940
bool AdjustCityRangedStrike::Apply(Record& city) const {
    city.EditCombat().ChangeRangedStrikeStrengthModifier(amount);
    return true;
}

// Linux XP2 RVA 0x2347960
bool AdjustCityRangedStrike::Remove(Record& city) const {
    city.EditCombat().ChangeRangedStrikeStrengthModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23a24e0
bool AdjustCityAirDefenseBonus::Initialize(std::optional<Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23a2560
bool AdjustCityAirDefenseBonus::Apply(Record& city) const {
    city.EditCombat().ChangeAntiAirDefenseBonus(amount);
    return true;
}

// Linux XP2 RVA 0x23a2580
bool AdjustCityAirDefenseBonus::Remove(Record& city) const {
    city.EditCombat().ChangeAntiAirDefenseBonus(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23a2c90
bool AdjustCityCombatBonus::Initialize(std::optional<Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23a2d10
bool AdjustCityCombatBonus::Apply(Record& city) const {
    city.EditCombat().ChangeCityCombatBonus(amount);
    return true;
}

// Linux XP2 RVA 0x23a2d30
bool AdjustCityCombatBonus::Remove(Record& city) const {
    city.EditCombat().ChangeCityCombatBonus(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23ced80
bool AdjustCityFriendlyCombatBonus::Initialize(std::optional<Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23cee00
bool AdjustCityFriendlyCombatBonus::Apply(Record& city) const {
    city.EditCombat().ChangeCityFriendlyCombatBonus(amount);
    return true;
}

// Linux XP2 RVA 0x23cee20
bool AdjustCityFriendlyCombatBonus::Remove(Record& city) const {
    city.EditCombat().ChangeCityFriendlyCombatBonus(negate(amount));
    return true;
}

} // namespace city_combat
} // namespace c6

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCitiesUrbanDefenses
// XP2 pending 0x2431120
c6::city_combat::AdjustCitiesUrbanDefenses::~AdjustCitiesUrbanDefenses() {
    throw "TODO: reconstruct 0x2431120";
}
// XP2 pending 0x24701a0
c6::city_combat::AdjustCitiesUrbanDefenses::AdjustCitiesUrbanDefenses() {
    throw "TODO: reconstruct 0x24701a0";
}
// XP2 pending 0x23458e0
const char * c6::city_combat::AdjustCitiesUrbanDefenses::GetTypeName() {
    throw "TODO: reconstruct 0x23458e0";
}
// XP2 pending 0x23458f0
void c6::city_combat::AdjustCitiesUrbanDefenses::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23458f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAirDefenseBonus
// XP2 pending 0x2435970
c6::city_combat::AdjustCityAirDefenseBonus::~AdjustCityAirDefenseBonus() {
    throw "TODO: reconstruct 0x2435970";
}
// XP2 pending 0x2576730
c6::city_combat::AdjustCityAirDefenseBonus::AdjustCityAirDefenseBonus() {
    throw "TODO: reconstruct 0x2576730";
}
// XP2 pending 0x23a24c0
const char * c6::city_combat::AdjustCityAirDefenseBonus::GetTypeName() {
    throw "TODO: reconstruct 0x23a24c0";
}
// XP2 pending 0x23a24d0
void c6::city_combat::AdjustCityAirDefenseBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a24d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAttacksPerTurn
// XP2 pending 0x2435a30
c6::city_combat::AdjustCityAttacksPerTurn::~AdjustCityAttacksPerTurn() {
    throw "TODO: reconstruct 0x2435a30";
}
// XP2 pending 0x2578770
c6::city_combat::AdjustCityAttacksPerTurn::AdjustCityAttacksPerTurn() {
    throw "TODO: reconstruct 0x2578770";
}
// XP2 pending 0x23a2a80
const char * c6::city_combat::AdjustCityAttacksPerTurn::GetTypeName() {
    throw "TODO: reconstruct 0x23a2a80";
}
// XP2 pending 0x23a2a90
void c6::city_combat::AdjustCityAttacksPerTurn::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a2a90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityCombatBonus
// XP2 pending 0x2435a70
c6::city_combat::AdjustCityCombatBonus::~AdjustCityCombatBonus() {
    throw "TODO: reconstruct 0x2435a70";
}
// XP2 pending 0x2579230
c6::city_combat::AdjustCityCombatBonus::AdjustCityCombatBonus() {
    throw "TODO: reconstruct 0x2579230";
}
// XP2 pending 0x23a2c70
const char * c6::city_combat::AdjustCityCombatBonus::GetTypeName() {
    throw "TODO: reconstruct 0x23a2c70";
}
// XP2 pending 0x23a2c80
void c6::city_combat::AdjustCityCombatBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a2c80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityFriendlyCombatBonus
// XP2 pending 0x2437650
c6::city_combat::AdjustCityFriendlyCombatBonus::~AdjustCityFriendlyCombatBonus() {
    throw "TODO: reconstruct 0x2437650";
}
// XP2 pending 0x25eafa0
c6::city_combat::AdjustCityFriendlyCombatBonus::AdjustCityFriendlyCombatBonus() {
    throw "TODO: reconstruct 0x25eafa0";
}
// XP2 pending 0x23ced60
const char * c6::city_combat::AdjustCityFriendlyCombatBonus::GetTypeName() {
    throw "TODO: reconstruct 0x23ced60";
}
// XP2 pending 0x23ced70
void c6::city_combat::AdjustCityFriendlyCombatBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23ced70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityHitPoints
// XP2 pending 0x2430e10
c6::city_combat::AdjustCityHitPoints::~AdjustCityHitPoints() {
    throw "TODO: reconstruct 0x2430e10";
}
// XP2 pending 0x24684f0
c6::city_combat::AdjustCityHitPoints::AdjustCityHitPoints() {
    throw "TODO: reconstruct 0x24684f0";
}
// XP2 pending 0x23437e0
const char * c6::city_combat::AdjustCityHitPoints::GetTypeName() {
    throw "TODO: reconstruct 0x23437e0";
}
// XP2 pending 0x23437f0
void c6::city_combat::AdjustCityHitPoints::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23437f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityInnerDefense
// XP2 pending 0x2431360
c6::city_combat::AdjustCityInnerDefense::~AdjustCityInnerDefense() {
    throw "TODO: reconstruct 0x2431360";
}
// XP2 pending 0x24752c0
c6::city_combat::AdjustCityInnerDefense::AdjustCityInnerDefense() {
    throw "TODO: reconstruct 0x24752c0";
}
// XP2 pending 0x2347170
const char * c6::city_combat::AdjustCityInnerDefense::GetTypeName() {
    throw "TODO: reconstruct 0x2347170";
}
// XP2 pending 0x2347180
void c6::city_combat::AdjustCityInnerDefense::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2347180";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityOuterDefense
// XP2 pending 0x2431380
c6::city_combat::AdjustCityOuterDefense::~AdjustCityOuterDefense() {
    throw "TODO: reconstruct 0x2431380";
}
// XP2 pending 0x2475820
c6::city_combat::AdjustCityOuterDefense::AdjustCityOuterDefense() {
    throw "TODO: reconstruct 0x2475820";
}
// XP2 pending 0x2347250
const char * c6::city_combat::AdjustCityOuterDefense::GetTypeName() {
    throw "TODO: reconstruct 0x2347250";
}
// XP2 pending 0x2347260
void c6::city_combat::AdjustCityOuterDefense::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2347260";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityPreventBypassOuterDefenses
// XP2 pending 0x24376f0
c6::city_combat::AdjustCityPreventBypassOuterDefenses::~AdjustCityPreventBypassOuterDefenses() {
    throw "TODO: reconstruct 0x24376f0";
}
// XP2 pending 0x25eca60
c6::city_combat::AdjustCityPreventBypassOuterDefenses::AdjustCityPreventBypassOuterDefenses() {
    throw "TODO: reconstruct 0x25eca60";
}
// XP2 pending 0x23cf200
const char * c6::city_combat::AdjustCityPreventBypassOuterDefenses::GetTypeName() {
    throw "TODO: reconstruct 0x23cf200";
}
// XP2 pending 0x23cf210
void c6::city_combat::AdjustCityPreventBypassOuterDefenses::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23cf210";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses
// XP2 pending 0x2437710
c6::city_combat::AdjustCityPreventMeleeAttackOuterDefenses::~AdjustCityPreventMeleeAttackOuterDefenses() {
    throw "TODO: reconstruct 0x2437710";
}
// XP2 pending 0x25ecfa0
c6::city_combat::AdjustCityPreventMeleeAttackOuterDefenses::AdjustCityPreventMeleeAttackOuterDefenses() {
    throw "TODO: reconstruct 0x25ecfa0";
}
// XP2 pending 0x23cf250
const char * c6::city_combat::AdjustCityPreventMeleeAttackOuterDefenses::GetTypeName() {
    throw "TODO: reconstruct 0x23cf250";
}
// XP2 pending 0x23cf260
void c6::city_combat::AdjustCityPreventMeleeAttackOuterDefenses::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23cf260";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityRangedStrike
// XP2 pending 0x2431440
c6::city_combat::AdjustCityRangedStrike::~AdjustCityRangedStrike() {
    throw "TODO: reconstruct 0x2431440";
}
// XP2 pending 0x24779d0
c6::city_combat::AdjustCityRangedStrike::AdjustCityRangedStrike() {
    throw "TODO: reconstruct 0x24779d0";
}
// XP2 pending 0x23478a0
const char * c6::city_combat::AdjustCityRangedStrike::GetTypeName() {
    throw "TODO: reconstruct 0x23478a0";
}
// XP2 pending 0x23478b0
void c6::city_combat::AdjustCityRangedStrike::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23478b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCitySiegeProtection
// XP2 pending 0x2435c70
c6::city_combat::AdjustCitySiegeProtection::~AdjustCitySiegeProtection() {
    throw "TODO: reconstruct 0x2435c70";
}
// XP2 pending 0x257e870
c6::city_combat::AdjustCitySiegeProtection::AdjustCitySiegeProtection() {
    throw "TODO: reconstruct 0x257e870";
}
// XP2 pending 0x23a3b40
const char * c6::city_combat::AdjustCitySiegeProtection::GetTypeName() {
    throw "TODO: reconstruct 0x23a3b40";
}
// XP2 pending 0x23a3b50
void c6::city_combat::AdjustCitySiegeProtection::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a3b50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictAttackRange
// XP2 pending 0x2437870
c6::city_combat::AdjustDistrictAttackRange::~AdjustDistrictAttackRange() {
    throw "TODO: reconstruct 0x2437870";
}
// XP2 pending 0x25f0ac0
c6::city_combat::AdjustDistrictAttackRange::AdjustDistrictAttackRange() {
    throw "TODO: reconstruct 0x25f0ac0";
}
// XP2 pending 0x23cfe00
const char * c6::city_combat::AdjustDistrictAttackRange::GetTypeName() {
    throw "TODO: reconstruct 0x23cfe00";
}
// XP2 pending 0x23cfe10
void c6::city_combat::AdjustDistrictAttackRange::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23cfe10";
}
#endif // XP2 scaffold
