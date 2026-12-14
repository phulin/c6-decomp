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
    /* XP2 assembly
    0x2431120: push   rbx
    0x2431121: mov    rbx,rdi
    0x2431124: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431129: mov    rdi,rbx
    0x243112c: pop    rbx
    0x243112d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431120";
}
// XP2 pending 0x24701a0
c6::city_combat::AdjustCitiesUrbanDefenses::AdjustCitiesUrbanDefenses() {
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
    throw "TODO: reconstruct 0x24701a0";
}
// XP2 pending 0x23458e0
const char * c6::city_combat::AdjustCitiesUrbanDefenses::GetTypeName() {
    /* XP2 assembly
    0x23458e0: lea    rax,[rip+0xb519d0]        # 2e972b7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1b87>
    0x23458e7: ret
    */
    throw "TODO: reconstruct 0x23458e0";
}
// XP2 pending 0x23458f0
void c6::city_combat::AdjustCitiesUrbanDefenses::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23458f0: ret
    */
    throw "TODO: reconstruct 0x23458f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAirDefenseBonus
// XP2 pending 0x2435970
c6::city_combat::AdjustCityAirDefenseBonus::~AdjustCityAirDefenseBonus() {
    /* XP2 assembly
    0x2435970: push   rbx
    0x2435971: mov    rbx,rdi
    0x2435974: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435979: mov    rdi,rbx
    0x243597c: pop    rbx
    0x243597d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435970";
}
// XP2 pending 0x2576730
c6::city_combat::AdjustCityAirDefenseBonus::AdjustCityAirDefenseBonus() {
    /* XP2 assembly
    0x2576730: push   rbx
    0x2576731: mov    rbx,rdi
    0x2576734: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2576739: mov    rax,QWORD PTR [rip+0x159ceb0]        # 3b135f0 <vtable for GameEffects::Effects::AdjustCityAirDefenseBonus+0xc3298>
    0x2576740: add    rax,0x10
    0x2576744: mov    QWORD PTR [rbx],rax
    0x2576747: pop    rbx
    0x2576748: ret
    */
    throw "TODO: reconstruct 0x2576730";
}
// XP2 pending 0x23a24c0
const char * c6::city_combat::AdjustCityAirDefenseBonus::GetTypeName() {
    /* XP2 assembly
    0x23a24c0: lea    rax,[rip+0xa6f807]        # 2e11cce <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x21e>
    0x23a24c7: ret
    */
    throw "TODO: reconstruct 0x23a24c0";
}
// XP2 pending 0x23a24d0
void c6::city_combat::AdjustCityAirDefenseBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a24d0: ret
    */
    throw "TODO: reconstruct 0x23a24d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAttacksPerTurn
// XP2 pending 0x2435a30
c6::city_combat::AdjustCityAttacksPerTurn::~AdjustCityAttacksPerTurn() {
    /* XP2 assembly
    0x2435a30: push   rbx
    0x2435a31: mov    rbx,rdi
    0x2435a34: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435a39: mov    rdi,rbx
    0x2435a3c: pop    rbx
    0x2435a3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435a30";
}
// XP2 pending 0x2578770
c6::city_combat::AdjustCityAttacksPerTurn::AdjustCityAttacksPerTurn() {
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
    throw "TODO: reconstruct 0x2578770";
}
// XP2 pending 0x23a2a80
const char * c6::city_combat::AdjustCityAttacksPerTurn::GetTypeName() {
    /* XP2 assembly
    0x23a2a80: lea    rax,[rip+0xa6f319]        # 2e11da0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2f0>
    0x23a2a87: ret
    */
    throw "TODO: reconstruct 0x23a2a80";
}
// XP2 pending 0x23a2a90
void c6::city_combat::AdjustCityAttacksPerTurn::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a2a90: ret
    */
    throw "TODO: reconstruct 0x23a2a90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityCombatBonus
// XP2 pending 0x2435a70
c6::city_combat::AdjustCityCombatBonus::~AdjustCityCombatBonus() {
    /* XP2 assembly
    0x2435a70: push   rbx
    0x2435a71: mov    rbx,rdi
    0x2435a74: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435a79: mov    rdi,rbx
    0x2435a7c: pop    rbx
    0x2435a7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435a70";
}
// XP2 pending 0x2579230
c6::city_combat::AdjustCityCombatBonus::AdjustCityCombatBonus() {
    /* XP2 assembly
    0x2579230: push   rbx
    0x2579231: mov    rbx,rdi
    0x2579234: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2579239: mov    rax,QWORD PTR [rip+0x15a4608]        # 3b1d848 <vtable for GameEffects::Effects::AdjustCityCombatBonus+0xccff0>
    0x2579240: add    rax,0x10
    0x2579244: mov    QWORD PTR [rbx],rax
    0x2579247: pop    rbx
    0x2579248: ret
    */
    throw "TODO: reconstruct 0x2579230";
}
// XP2 pending 0x23a2c70
const char * c6::city_combat::AdjustCityCombatBonus::GetTypeName() {
    /* XP2 assembly
    0x23a2c70: lea    rax,[rip+0xa6f14d]        # 2e11dc4 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x314>
    0x23a2c77: ret
    */
    throw "TODO: reconstruct 0x23a2c70";
}
// XP2 pending 0x23a2c80
void c6::city_combat::AdjustCityCombatBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a2c80: ret
    */
    throw "TODO: reconstruct 0x23a2c80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityFriendlyCombatBonus
// XP2 pending 0x2437650
c6::city_combat::AdjustCityFriendlyCombatBonus::~AdjustCityFriendlyCombatBonus() {
    /* XP2 assembly
    0x2437650: push   rbx
    0x2437651: mov    rbx,rdi
    0x2437654: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437659: mov    rdi,rbx
    0x243765c: pop    rbx
    0x243765d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437650";
}
// XP2 pending 0x25eafa0
c6::city_combat::AdjustCityFriendlyCombatBonus::AdjustCityFriendlyCombatBonus() {
    /* XP2 assembly
    0x25eafa0: push   rbx
    0x25eafa1: mov    rbx,rdi
    0x25eafa4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25eafa9: mov    rax,QWORD PTR [rip+0x152bbc0]        # 3b16b70 <vtable for GameEffects::Effects::AdjustCityFriendlyCombatBonus+0xbdfb8>
    0x25eafb0: add    rax,0x10
    0x25eafb4: mov    QWORD PTR [rbx],rax
    0x25eafb7: pop    rbx
    0x25eafb8: ret
    */
    throw "TODO: reconstruct 0x25eafa0";
}
// XP2 pending 0x23ced60
const char * c6::city_combat::AdjustCityFriendlyCombatBonus::GetTypeName() {
    /* XP2 assembly
    0x23ced60: lea    rax,[rip+0xad353d]        # 2ea22a4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcb74>
    0x23ced67: ret
    */
    throw "TODO: reconstruct 0x23ced60";
}
// XP2 pending 0x23ced70
void c6::city_combat::AdjustCityFriendlyCombatBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ced70: ret
    */
    throw "TODO: reconstruct 0x23ced70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityHitPoints
// XP2 pending 0x2430e10
c6::city_combat::AdjustCityHitPoints::~AdjustCityHitPoints() {
    /* XP2 assembly
    0x2430e10: push   rbx
    0x2430e11: mov    rbx,rdi
    0x2430e14: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2430e19: mov    rdi,rbx
    0x2430e1c: pop    rbx
    0x2430e1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2430e10";
}
// XP2 pending 0x24684f0
c6::city_combat::AdjustCityHitPoints::AdjustCityHitPoints() {
    /* XP2 assembly
    0x24684f0: push   rbx
    0x24684f1: mov    rbx,rdi
    0x24684f4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24684f9: mov    rax,QWORD PTR [rip+0x16b86f8]        # 3b20bf8 <vtable for GameEffects::Effects::AdjustCityHitPoints+0xe73e0>
    0x2468500: add    rax,0x10
    0x2468504: mov    QWORD PTR [rbx],rax
    0x2468507: pop    rbx
    0x2468508: ret
    */
    throw "TODO: reconstruct 0x24684f0";
}
// XP2 pending 0x23437e0
const char * c6::city_combat::AdjustCityHitPoints::GetTypeName() {
    /* XP2 assembly
    0x23437e0: lea    rax,[rip+0xb53812]        # 2e96ff9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x18c9>
    0x23437e7: ret
    */
    throw "TODO: reconstruct 0x23437e0";
}
// XP2 pending 0x23437f0
void c6::city_combat::AdjustCityHitPoints::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23437f0: ret
    */
    throw "TODO: reconstruct 0x23437f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityInnerDefense
// XP2 pending 0x2431360
c6::city_combat::AdjustCityInnerDefense::~AdjustCityInnerDefense() {
    /* XP2 assembly
    0x2431360: push   rbx
    0x2431361: mov    rbx,rdi
    0x2431364: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431369: mov    rdi,rbx
    0x243136c: pop    rbx
    0x243136d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431360";
}
// XP2 pending 0x24752c0
c6::city_combat::AdjustCityInnerDefense::AdjustCityInnerDefense() {
    /* XP2 assembly
    0x24752c0: push   rbx
    0x24752c1: mov    rbx,rdi
    0x24752c4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24752c9: mov    rax,QWORD PTR [rip+0x1699a90]        # 3b0ed60 <vtable for GameEffects::Effects::AdjustCityInnerDefense+0xd3d08>
    0x24752d0: add    rax,0x10
    0x24752d4: mov    QWORD PTR [rbx],rax
    0x24752d7: pop    rbx
    0x24752d8: ret
    */
    throw "TODO: reconstruct 0x24752c0";
}
// XP2 pending 0x2347170
const char * c6::city_combat::AdjustCityInnerDefense::GetTypeName() {
    /* XP2 assembly
    0x2347170: lea    rax,[rip+0xacae07]        # 2e11f7e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x4ce>
    0x2347177: ret
    */
    throw "TODO: reconstruct 0x2347170";
}
// XP2 pending 0x2347180
void c6::city_combat::AdjustCityInnerDefense::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2347180: ret
    */
    throw "TODO: reconstruct 0x2347180";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityOuterDefense
// XP2 pending 0x2431380
c6::city_combat::AdjustCityOuterDefense::~AdjustCityOuterDefense() {
    /* XP2 assembly
    0x2431380: push   rbx
    0x2431381: mov    rbx,rdi
    0x2431384: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431389: mov    rdi,rbx
    0x243138c: pop    rbx
    0x243138d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431380";
}
// XP2 pending 0x2475820
c6::city_combat::AdjustCityOuterDefense::AdjustCityOuterDefense() {
    /* XP2 assembly
    0x2475820: push   rbx
    0x2475821: mov    rbx,rdi
    0x2475824: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2475829: mov    rax,QWORD PTR [rip+0x1690df0]        # 3b06620 <vtable for GameEffects::Effects::AdjustCityOuterDefense+0xcb528>
    0x2475830: add    rax,0x10
    0x2475834: mov    QWORD PTR [rbx],rax
    0x2475837: pop    rbx
    0x2475838: ret
    */
    throw "TODO: reconstruct 0x2475820";
}
// XP2 pending 0x2347250
const char * c6::city_combat::AdjustCityOuterDefense::GetTypeName() {
    /* XP2 assembly
    0x2347250: lea    rax,[rip+0xacad48]        # 2e11f9f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x4ef>
    0x2347257: ret
    */
    throw "TODO: reconstruct 0x2347250";
}
// XP2 pending 0x2347260
void c6::city_combat::AdjustCityOuterDefense::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2347260: ret
    */
    throw "TODO: reconstruct 0x2347260";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityPreventBypassOuterDefenses
// XP2 pending 0x24376f0
c6::city_combat::AdjustCityPreventBypassOuterDefenses::~AdjustCityPreventBypassOuterDefenses() {
    /* XP2 assembly
    0x24376f0: push   rbx
    0x24376f1: mov    rbx,rdi
    0x24376f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24376f9: mov    rdi,rbx
    0x24376fc: pop    rbx
    0x24376fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24376f0";
}
// XP2 pending 0x25eca60
c6::city_combat::AdjustCityPreventBypassOuterDefenses::AdjustCityPreventBypassOuterDefenses() {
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
    throw "TODO: reconstruct 0x25eca60";
}
// XP2 pending 0x23cf200
const char * c6::city_combat::AdjustCityPreventBypassOuterDefenses::GetTypeName() {
    /* XP2 assembly
    0x23cf200: lea    rax,[rip+0xad3142]        # 2ea2349 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcc19>
    0x23cf207: ret
    */
    throw "TODO: reconstruct 0x23cf200";
}
// XP2 pending 0x23cf210
void c6::city_combat::AdjustCityPreventBypassOuterDefenses::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cf210: ret
    */
    throw "TODO: reconstruct 0x23cf210";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses
// XP2 pending 0x2437710
c6::city_combat::AdjustCityPreventMeleeAttackOuterDefenses::~AdjustCityPreventMeleeAttackOuterDefenses() {
    /* XP2 assembly
    0x2437710: push   rbx
    0x2437711: mov    rbx,rdi
    0x2437714: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437719: mov    rdi,rbx
    0x243771c: pop    rbx
    0x243771d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437710";
}
// XP2 pending 0x25ecfa0
c6::city_combat::AdjustCityPreventMeleeAttackOuterDefenses::AdjustCityPreventMeleeAttackOuterDefenses() {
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
    throw "TODO: reconstruct 0x25ecfa0";
}
// XP2 pending 0x23cf250
const char * c6::city_combat::AdjustCityPreventMeleeAttackOuterDefenses::GetTypeName() {
    /* XP2 assembly
    0x23cf250: lea    rax,[rip+0xad3123]        # 2ea237a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcc4a>
    0x23cf257: ret
    */
    throw "TODO: reconstruct 0x23cf250";
}
// XP2 pending 0x23cf260
void c6::city_combat::AdjustCityPreventMeleeAttackOuterDefenses::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cf260: ret
    */
    throw "TODO: reconstruct 0x23cf260";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityRangedStrike
// XP2 pending 0x2431440
c6::city_combat::AdjustCityRangedStrike::~AdjustCityRangedStrike() {
    /* XP2 assembly
    0x2431440: push   rbx
    0x2431441: mov    rbx,rdi
    0x2431444: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431449: mov    rdi,rbx
    0x243144c: pop    rbx
    0x243144d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431440";
}
// XP2 pending 0x24779d0
c6::city_combat::AdjustCityRangedStrike::AdjustCityRangedStrike() {
    /* XP2 assembly
    0x24779d0: push   rbx
    0x24779d1: mov    rbx,rdi
    0x24779d4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24779d9: mov    rax,QWORD PTR [rip+0x169fa90]        # 3b17470 <vtable for GameEffects::Effects::AdjustCityRangedStrike+0xdbfb8>
    0x24779e0: add    rax,0x10
    0x24779e4: mov    QWORD PTR [rbx],rax
    0x24779e7: pop    rbx
    0x24779e8: ret
    */
    throw "TODO: reconstruct 0x24779d0";
}
// XP2 pending 0x23478a0
const char * c6::city_combat::AdjustCityRangedStrike::GetTypeName() {
    /* XP2 assembly
    0x23478a0: lea    rax,[rip+0xaca7c4]        # 2e1206b <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x5bb>
    0x23478a7: ret
    */
    throw "TODO: reconstruct 0x23478a0";
}
// XP2 pending 0x23478b0
void c6::city_combat::AdjustCityRangedStrike::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23478b0: ret
    */
    throw "TODO: reconstruct 0x23478b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCitySiegeProtection
// XP2 pending 0x2435c70
c6::city_combat::AdjustCitySiegeProtection::~AdjustCitySiegeProtection() {
    /* XP2 assembly
    0x2435c70: push   rbx
    0x2435c71: mov    rbx,rdi
    0x2435c74: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435c79: mov    rdi,rbx
    0x2435c7c: pop    rbx
    0x2435c7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435c70";
}
// XP2 pending 0x257e870
c6::city_combat::AdjustCitySiegeProtection::AdjustCitySiegeProtection() {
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
    throw "TODO: reconstruct 0x257e870";
}
// XP2 pending 0x23a3b40
const char * c6::city_combat::AdjustCitySiegeProtection::GetTypeName() {
    /* XP2 assembly
    0x23a3b40: lea    rax,[rip+0xa6e56a]        # 2e120b1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x601>
    0x23a3b47: ret
    */
    throw "TODO: reconstruct 0x23a3b40";
}
// XP2 pending 0x23a3b50
void c6::city_combat::AdjustCitySiegeProtection::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a3b50: ret
    */
    throw "TODO: reconstruct 0x23a3b50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictAttackRange
// XP2 pending 0x2437870
c6::city_combat::AdjustDistrictAttackRange::~AdjustDistrictAttackRange() {
    /* XP2 assembly
    0x2437870: push   rbx
    0x2437871: mov    rbx,rdi
    0x2437874: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437879: mov    rdi,rbx
    0x243787c: pop    rbx
    0x243787d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437870";
}
// XP2 pending 0x25f0ac0
c6::city_combat::AdjustDistrictAttackRange::AdjustDistrictAttackRange() {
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
    throw "TODO: reconstruct 0x25f0ac0";
}
// XP2 pending 0x23cfe00
const char * c6::city_combat::AdjustDistrictAttackRange::GetTypeName() {
    /* XP2 assembly
    0x23cfe00: lea    rax,[rip+0xad27eb]        # 2ea25f2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcec2>
    0x23cfe07: ret
    */
    throw "TODO: reconstruct 0x23cfe00";
}
// XP2 pending 0x23cfe10
void c6::city_combat::AdjustDistrictAttackRange::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cfe10: ret
    */
    throw "TODO: reconstruct 0x23cfe10";
}
#endif // XP2 scaffold
