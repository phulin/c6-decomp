#include "GameEffects/Effects/Espionage.hpp"

#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Collections/Diplomatic.hpp"
#include "GameEffects/TypeInfo.hpp"

#include <utility>

namespace Simulation {
namespace {
using Int = std::int32_t;
}
}

namespace Simulation::SpyOperations {
namespace {

auto& grants(const GameCore::Rules::Espionage::Shared::Instance& world) { return world.placement.terrain.builder.game.grants; }

} // namespace
} // namespace Simulation::SpyOperations

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aea60
bool KillEmergencyTargetSpyInCity::Initialize(Simulation::Modifiers::Object source) {
    owner = std::move(source);
    return true;
}

// Linux XP2 RVA 0x23aeac0
bool KillEmergencyTargetSpyInCity::Apply(GameCore::Rules::Espionage::Shared::Instance& world, Simulation::Modifiers::Collections::DiplomaticRoster& groups,
                                         const GameCore::City::Instance& city) const {
    const auto key = groups.EmergencyFor(owner);
    if (!key) return false;
    auto* event = groups.emergencies.EditEmergency(*key);
    if (!event) return true;
    auto& roster = Simulation::SpyOperations::grants(world);
    for (auto entry : roster.occupants.GetUnits(city.identity.location, 2)) {
        if (entry.owner == -1 || entry.id == UINT32_MAX) continue;
        const auto* unit = roster.players.at(entry.owner).FindByID(entry.id);
        if (unit && unit->owner == event->target)
            world.CaptureSpy(Simulation::TeleportOperations::GetOperation(unit->GetEspionage()), world.manager(unit->owner, unit->id), nullptr);
    }
    return true;
}

// Linux XP2 RVA 0x23aec60
bool KillEmergencyTargetSpyInCity::Remove() const { return false; }

// Linux XP2 RVA 0x23aec70
bool KillEmergencyTargetSpyInCity::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2347b50
bool AdjustCitySpyBonus::Initialize(Simulation::SpyOperations::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2347bd0
bool AdjustCitySpyBonus::Apply(GameCore::City::Instance& city) const {
    city.ChangeEspionageDefenseBonus(amount);
    return true;
}

// Linux XP2 RVA 0x2347bf0
bool AdjustCitySpyBonus::Remove(GameCore::City::Instance& city) const {
    city.ChangeEspionageDefenseBonus(Simulation::SpyOperations::Id(0u - amount));
    return true;
}

// Linux XP2 RVA 0x234adf0
bool AdjustDistrictWithinOneHexEspionageDefenseBonus::Initialize(Simulation::SpyOperations::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x234ae70
bool AdjustDistrictWithinOneHexEspionageDefenseBonus::Apply(Simulation::DistrictWork& district) const {
    district.ChangeWithinOneHexEspionageDefenseBonus(amount);
    return true;
}

// Linux XP2 RVA 0x234ae90
bool AdjustDistrictWithinOneHexEspionageDefenseBonus::Remove(Simulation::DistrictWork& district) const {
    district.ChangeWithinOneHexEspionageDefenseBonus(Simulation::SpyOperations::Id(0u - amount));
    return true;
}

// Linux XP2 RVA 0x236d1b0
bool GrantSpy::Initialize(Simulation::SpyOperations::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x236d230
bool GrantSpy::Apply(GameCore::Player::Espionage& player) const {
    if (player.major) player.ChangeSpyCapacity(amount);
    return true;
}

// Linux XP2 RVA 0x236d270
bool GrantSpy::Remove(GameCore::Player::Espionage& player) const {
    player.ChangeSpyCapacity(Simulation::SpyOperations::Id(0u - amount));
    return true;
}

// Linux XP2 RVA 0x2350070
bool AdjustPlayerSpyBonus::Initialize(Simulation::SpyOperations::Id amount_q8, bool offensive) {
    amount = amount_q8 >> 8;
    offense = offensive;
    return true;
}

// Linux XP2 RVA 0x2350120
bool AdjustPlayerSpyBonus::Apply(GameCore::Player::Espionage& player) const {
    if (offense) player.ChangeGlobalOffenseBonus(amount);
    else player.ChangeGlobalDefenseBonus(amount);
    return true;
}

// Linux XP2 RVA 0x2350160
bool AdjustPlayerSpyBonus::Remove(GameCore::Player::Espionage& player) const {
    if (offense) player.ChangeGlobalOffenseBonus(Simulation::SpyOperations::Id(0u - amount));
    else player.ChangeGlobalDefenseBonus(Simulation::SpyOperations::Id(0u - amount));
    return true;
}

// Linux XP2 RVA 0x23501c0
bool AdjustPlayerStealTechBoosts::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2350240
bool AdjustPlayerStealTechBoosts::Apply(PlayerReference player) {
    player->EditEspionage()->ChangeExtraStealTechBoosts(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x2350260
bool AdjustPlayerStealTechBoosts::Remove(PlayerReference player) {
    player->EditEspionage()->ChangeExtraStealTechBoosts(static_cast<int>(0u - m_iAmount));
    return true;
}

// Linux XP2 RVA 0x234b5e0
bool AdjustEscapeBoost::Initialize(Simulation::SpyOperations::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x234b680
bool AdjustEscapeBoost::Apply(GameCore::Unit::Espionage& unit) const {
    unit.ChangeEscapeBoost(amount);
    return true;
}

// Linux XP2 RVA 0x234b6a0
bool AdjustEscapeBoost::Remove(GameCore::Unit::Espionage& unit) const {
    unit.ChangeEscapeBoost(Simulation::SpyOperations::Id(0u - amount));
    return true;
}

// Linux XP2 RVA 0x23ce1b0
bool AdjustBoostAllSpies::Initialize(Simulation::SpyOperations::Id amount_q8, bool defensive) {
    amount = amount_q8 >> 8;
    defense = defensive;
    return true;
}

// Linux XP2 RVA 0x23ce270
bool AdjustBoostAllSpies::Apply(GameCore::Unit::Espionage& unit) const {
    if (defense) unit.ChangeNerfAllEnemySpies(amount);
    else unit.ChangeBoostAllSpies(amount);
    return true;
}

// Linux XP2 RVA 0x23ce2b0
bool AdjustBoostAllSpies::Remove(GameCore::Unit::Espionage& unit) const {
    if (defense) unit.ChangeNerfAllEnemySpies(Simulation::SpyOperations::Id(0u - amount));
    else unit.ChangeBoostAllSpies(Simulation::SpyOperations::Id(0u - amount));
    return true;
}

// Linux XP2 RVA 0x234e380
bool AdjustPlayerCounterSpyYieldAwardPerLevel::Initialize(Simulation::SpyOperations::Id yield_index, Simulation::SpyOperations::Id amount_q8, Simulation::SpyOperations::Id per_levels_q8) {
    amount = amount_q8 >> 8;
    per_levels = per_levels_q8 >> 8;
    yield = yield_index;
    return true;
}

// Linux XP2 RVA 0x234e480
bool AdjustPlayerCounterSpyYieldAwardPerLevel::Apply(GameCore::Player::Espionage& player) const {
    player.AddCounterSpyYieldAwardPerLevel(yield, amount, per_levels);
    return true;
}

// Linux XP2 RVA 0x234e4b0
bool AdjustPlayerCounterSpyYieldAwardPerLevel::Remove(GameCore::Player::Espionage& player) const {
    player.RemoveCounterSpyYieldAwardPerLevel(yield, amount, per_levels);
    return true;
}

// Linux XP2 RVA 0x23509b0
bool AdjustPlayerTargetCitySpyYieldPercent::Initialize(Simulation::SpyOperations::Id yield_index, Simulation::SpyOperations::Id percent_q8) {
    percent = percent_q8 >> 8;
    yield = yield_index;
    return true;
}

// Linux XP2 RVA 0x2350a70
bool AdjustPlayerTargetCitySpyYieldPercent::Apply(GameCore::Player::Espionage& player) const {
    player.ChangeTargetCitySpyYieldPercent(yield, percent);
    return true;
}

// Linux XP2 RVA 0x2350a90
bool AdjustPlayerTargetCitySpyYieldPercent::Remove(GameCore::Player::Espionage& player) const {
    player.ChangeTargetCitySpyYieldPercent(yield, Simulation::SpyOperations::Id(0u - percent));
    return true;
}

// Linux XP2 RVA 0x2354370
bool AdjustSpyOperationChance::Initialize(Simulation::SpyOperations::Hash type, Simulation::SpyOperations::Id amount_q8, bool offense) {
    operation = type;
    offensive = offense;
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2354460
bool AdjustSpyOperationChance::Apply(GameCore::Unit::Espionage& unit) const {
    unit.AddEspionageBonus(operation, offensive, amount);
    return true;
}

// Linux XP2 RVA 0x2354490
bool AdjustSpyOperationChance::Remove(GameCore::Unit::Espionage& unit) const {
    unit.RemoveEspionageBonus(operation, offensive, amount);
    return true;
}

// Linux XP2 RVA 0x23544e0
bool AdjustSpyOperationTime::Initialize(Simulation::SpyOperations::Hash type, Simulation::SpyOperations::Id reduction_percent_q8) {
    operation = type;
    reduction = reduction_percent_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23545a0
bool AdjustSpyOperationTime::Apply(GameCore::Unit::Espionage& unit) const {
    unit.AddEspionageTimeReduction(operation, reduction);
    return true;
}

// Linux XP2 RVA 0x23545c0
bool AdjustSpyOperationTime::Remove(GameCore::Unit::Espionage& unit) const {
    unit.RemoveEspionageTimeReduction(operation, reduction);
    return true;
}

// Linux XP2 RVA 0x23a8740
bool AdjustSpyOffensiveOperationTime::Initialize(Simulation::SpyOperations::Id reduction_percent_q8) {
    reduction = reduction_percent_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a87c0
bool AdjustSpyOffensiveOperationTime::Apply(GameCore::Unit::Espionage& unit) const {
    const auto& definitions = unit.types.definitions;
    for (Simulation::SpyOperations::Hash i = 0; i < definitions.size(); ++i) {
        const auto& row = *definitions.At(i);
        if (row.IsOffensive()) unit.AddEspionageTimeReduction(row.GetCollectionIndex(), reduction);
    }
    return true;
}

// Linux XP2 RVA 0x23a8850
bool AdjustSpyOffensiveOperationTime::Remove(GameCore::Unit::Espionage& unit) const {
    const auto& definitions = unit.types.definitions;
    for (Simulation::SpyOperations::Hash i = 0; i < definitions.size(); ++i) {
        const auto& row = *definitions.At(i);
        if (row.IsOffensive()) unit.RemoveEspionageTimeReduction(row.GetCollectionIndex(), reduction);
    }
    return true;
}

// Linux XP2 RVA 0x2354270
bool AdjustSpyEstablishTime::Initialize(Simulation::SpyOperations::Id reduction_percent_q8) {
    reduction = reduction_percent_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2354310
bool AdjustSpyEstablishTime::Apply(GameCore::Unit::Espionage& unit) const {
    unit.ChangeEstablishInCityTimeReduction(reduction);
    return true;
}

// Linux XP2 RVA 0x2354330
bool AdjustSpyEstablishTime::Remove(GameCore::Unit::Espionage& unit) const {
    unit.ChangeEstablishInCityTimeReduction(Simulation::SpyOperations::Id(0u - reduction));
    return true;
}

// Linux XP2 RVA 0x23d6c40
bool AdjustSpyCounterspyAdjacentLevelBoost::Initialize(Simulation::SpyOperations::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d6ce0
bool AdjustSpyCounterspyAdjacentLevelBoost::Apply(GameCore::Unit::Espionage& unit) const {
    unit.ChangeCounterSpyAdjacentLevelBoost(amount);
    return true;
}

// Linux XP2 RVA 0x23d6d00
bool AdjustSpyCounterspyAdjacentLevelBoost::Remove(GameCore::Unit::Espionage& unit) const {
    unit.ChangeCounterSpyAdjacentLevelBoost(Simulation::SpyOperations::Id(0u - amount));
    return true;
}

// Linux XP2 RVA 0x23d6d40
bool AdjustSpyCounterspyEntireCity::Initialize(bool entire_city) {
    enabled = entire_city;
    return true;
}

// Linux XP2 RVA 0x23d6dc0
bool AdjustSpyCounterspyEntireCity::Apply(GameCore::Unit::Espionage& unit) const {
    unit.SetCounterSpyEntireCity(enabled);
    return true;
}

// Linux XP2 RVA 0x23d6de0
bool AdjustSpyCounterspyEntireCity::Remove(GameCore::Unit::Espionage& unit) const {
    unit.SetCounterSpyEntireCity(!enabled);
    return true;
}

// Linux XP2 RVA 0x23ce190
const char* AdjustBoostAllSpies::GetTypeName() { return "EFFECT_ADJUST_UNIT_BOOST_ALL_SPIES"; }

// Linux XP2 RVA 0x23ce1a0
void AdjustBoostAllSpies::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25e79e0
void AdjustBoostAllSpies::Construct() {
    /* XP2 assembly
    0x25e79e0: push   rbx
    0x25e79e1: mov    rbx,rdi
    0x25e79e4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x25e79e9: mov    rax,QWORD PTR [rip+0x152a1c0]        # 3b11bb0 <vtable for GameEffects::Effects::AdjustBoostAllSpies+0xb9628>
    0x25e79f0: add    rax,0x10
    0x25e79f4: mov    QWORD PTR [rbx],rax
    0x25e79f7: pop    rbx
    0x25e79f8: ret
    */
    ::xp2::unimplemented(0x25e79e0);
}

// Linux XP2 RVA 0x2347b30
const char* AdjustCitySpyBonus::GetTypeName() { return "EFFECT_ADJUST_CITY_SPY_BONUS"; }

// Linux XP2 RVA 0x2347b40
void AdjustCitySpyBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24789f0
void AdjustCitySpyBonus::Construct() {
    /* XP2 assembly
    0x24789f0: push   rbx
    0x24789f1: mov    rbx,rdi
    0x24789f4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24789f9: mov    rax,QWORD PTR [rip+0x16a8ba0]        # 3b215a0 <vtable for GameEffects::Effects::AdjustCitySpyBonus+0xe5f08>
    0x2478a00: add    rax,0x10
    0x2478a04: mov    QWORD PTR [rbx],rax
    0x2478a07: pop    rbx
    0x2478a08: ret
    */
    ::xp2::unimplemented(0x24789f0);
}

// Linux XP2 RVA 0x234add0
const char* AdjustDistrictWithinOneHexEspionageDefenseBonus::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_WITHIN_ONE_HEX_ESPIONAGE_DEFENSE_BONUS"; }

// Linux XP2 RVA 0x234ade0
void AdjustDistrictWithinOneHexEspionageDefenseBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2484ed0
void AdjustDistrictWithinOneHexEspionageDefenseBonus::Construct() {
    /* XP2 assembly
    0x2484ed0: push   rbx
    0x2484ed1: mov    rbx,rdi
    0x2484ed4: call   1f9d890 <GameEffects::Effects::DistrictEffect::DistrictEffect()@plt>
    0x2484ed9: mov    rax,QWORD PTR [rip+0x168f200]        # 3b140e0 <vtable for GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus+0xd73b8>
    0x2484ee0: add    rax,0x10
    0x2484ee4: mov    QWORD PTR [rbx],rax
    0x2484ee7: pop    rbx
    0x2484ee8: ret
    */
    ::xp2::unimplemented(0x2484ed0);
}

// Linux XP2 RVA 0x234b5c0
const char* AdjustEscapeBoost::GetTypeName() { return "EFFECT_ADJUST_UNIT_ESCAPE_BOOST"; }

// Linux XP2 RVA 0x234b5d0
void AdjustEscapeBoost::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24879d0
void AdjustEscapeBoost::Construct() {
    /* XP2 assembly
    0x24879d0: push   rbx
    0x24879d1: mov    rbx,rdi
    0x24879d4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24879d9: mov    rax,QWORD PTR [rip+0x168d7a8]        # 3b15188 <vtable for GameEffects::Effects::AdjustEscapeBoost+0xd7f60>
    0x24879e0: add    rax,0x10
    0x24879e4: mov    QWORD PTR [rbx],rax
    0x24879e7: pop    rbx
    0x24879e8: ret
    */
    ::xp2::unimplemented(0x24879d0);
}

// Linux XP2 RVA 0x234e360
const char* AdjustPlayerCounterSpyYieldAwardPerLevel::GetTypeName() { return "EFFECT_ADJUST_PLAYER_COUNTER_SPY_YIELD_AWARD_PER_LEVEL"; }

// Linux XP2 RVA 0x234e370
void AdjustPlayerCounterSpyYieldAwardPerLevel::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2493c20
void AdjustPlayerCounterSpyYieldAwardPerLevel::Construct() {
    /* XP2 assembly
    0x2493c20: push   rbx
    0x2493c21: mov    rbx,rdi
    0x2493c24: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2493c29: mov    rax,QWORD PTR [rip+0x1685040]        # 3b18c70 <vtable for GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel+0xda3d8>
    0x2493c30: add    rax,0x10
    0x2493c34: mov    QWORD PTR [rbx],rax
    0x2493c37: pop    rbx
    0x2493c38: ret
    */
    ::xp2::unimplemented(0x2493c20);
}

// Linux XP2 RVA 0x2350050
const char* AdjustPlayerSpyBonus::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SPY_BONUS"; }

// Linux XP2 RVA 0x2350060
void AdjustPlayerSpyBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x249c4d0
void AdjustPlayerSpyBonus::Construct() {
    /* XP2 assembly
    0x249c4d0: push   rbx
    0x249c4d1: mov    rbx,rdi
    0x249c4d4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x249c4d9: mov    rax,QWORD PTR [rip+0x1684ab0]        # 3b20f90 <vtable for GameEffects::Effects::AdjustPlayerSpyBonus+0xe1758>
    0x249c4e0: add    rax,0x10
    0x249c4e4: mov    QWORD PTR [rbx],rax
    0x249c4e7: pop    rbx
    0x249c4e8: ret
    */
    ::xp2::unimplemented(0x249c4d0);
}

// Linux XP2 RVA 0x23501a0
const char* AdjustPlayerStealTechBoosts::GetTypeName() { return "EFFECT_ADJUST_PLAYER_STEAL_TECH_BOOSTS"; }

// Linux XP2 RVA 0x23501b0
void AdjustPlayerStealTechBoosts::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2350990
const char* AdjustPlayerTargetCitySpyYieldPercent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TARGET_CITY_SPY_YIELD_PERCENT"; }

// Linux XP2 RVA 0x23509a0
void AdjustPlayerTargetCitySpyYieldPercent::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x249d560
void AdjustPlayerTargetCitySpyYieldPercent::Construct() {
    /* XP2 assembly
    0x249d560: push   rbx
    0x249d561: mov    rbx,rdi
    0x249d564: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x249d569: mov    rax,QWORD PTR [rip+0x166d970]        # 3b0aee0 <vtable for GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent+0xcb4d8>
    0x249d570: add    rax,0x10
    0x249d574: mov    QWORD PTR [rbx],rax
    0x249d577: pop    rbx
    0x249d578: ret
    */
    ::xp2::unimplemented(0x249d560);
}

// Linux XP2 RVA 0x23d6c20
const char* AdjustSpyCounterspyAdjacentLevelBoost::GetTypeName() { return "EFFECT_ADJUST_UNIT_SPY_COUNTERSPY_ADJACENT_LEVEL_BOOST"; }

// Linux XP2 RVA 0x23d6c30
void AdjustSpyCounterspyAdjacentLevelBoost::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x260cd20
void AdjustSpyCounterspyAdjacentLevelBoost::Construct() {
    /* XP2 assembly
    0x260cd20: push   rbx
    0x260cd21: mov    rbx,rdi
    0x260cd24: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x260cd29: mov    rax,QWORD PTR [rip+0x150b250]        # 3b17f80 <vtable for GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost+0xbb538>
    0x260cd30: add    rax,0x10
    0x260cd34: mov    QWORD PTR [rbx],rax
    0x260cd37: pop    rbx
    0x260cd38: ret
    */
    ::xp2::unimplemented(0x260cd20);
}

// Linux XP2 RVA 0x23d6d20
const char* AdjustSpyCounterspyEntireCity::GetTypeName() { return "EFFECT_ADJUST_UNIT_SPY_COUNTERSPY_ENTIRE_CITY"; }

// Linux XP2 RVA 0x23d6d30
void AdjustSpyCounterspyEntireCity::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x260d280
void AdjustSpyCounterspyEntireCity::Construct() {
    /* XP2 assembly
    0x260d280: push   rbx
    0x260d281: mov    rbx,rdi
    0x260d284: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x260d289: mov    rax,QWORD PTR [rip+0x14fe900]        # 3b0bb90 <vtable for GameEffects::Effects::AdjustSpyCounterspyEntireCity+0xaf0a8>
    0x260d290: add    rax,0x10
    0x260d294: mov    QWORD PTR [rbx],rax
    0x260d297: pop    rbx
    0x260d298: ret
    */
    ::xp2::unimplemented(0x260d280);
}

// Linux XP2 RVA 0x2354250
const char* AdjustSpyEstablishTime::GetTypeName() { return "EFFECT_ADJUST_UNIT_SPY_ESTABLISH_TIME"; }

// Linux XP2 RVA 0x2354260
void AdjustSpyEstablishTime::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24abf40
void AdjustSpyEstablishTime::Construct() {
    /* XP2 assembly
    0x24abf40: push   rbx
    0x24abf41: mov    rbx,rdi
    0x24abf44: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24abf49: mov    rax,QWORD PTR [rip+0x16607c0]        # 3b0c710 <vtable for GameEffects::Effects::AdjustSpyEstablishTime+0xcb2e8>
    0x24abf50: add    rax,0x10
    0x24abf54: mov    QWORD PTR [rbx],rax
    0x24abf57: pop    rbx
    0x24abf58: ret
    */
    ::xp2::unimplemented(0x24abf40);
}

// Linux XP2 RVA 0x23a8720
const char* AdjustSpyOffensiveOperationTime::GetTypeName() { return "EFFECT_ADJUST_UNIT_SPY_OFFENSIVE_OPERATION_TIME"; }

// Linux XP2 RVA 0x23a8730
void AdjustSpyOffensiveOperationTime::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2592210
void AdjustSpyOffensiveOperationTime::Construct() {
    /* XP2 assembly
    0x2592210: push   rbx
    0x2592211: mov    rbx,rdi
    0x2592214: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2592219: mov    rax,QWORD PTR [rip+0x157c4e0]        # 3b0e700 <vtable for GameEffects::Effects::AdjustSpyOffensiveOperationTime+0xbb068>
    0x2592220: add    rax,0x10
    0x2592224: mov    QWORD PTR [rbx],rax
    0x2592227: pop    rbx
    0x2592228: ret
    */
    ::xp2::unimplemented(0x2592210);
}

// Linux XP2 RVA 0x2354350
const char* AdjustSpyOperationChance::GetTypeName() { return "EFFECT_ADJUST_UNIT_SPY_OPERATION_CHANCE"; }

// Linux XP2 RVA 0x2354360
void AdjustSpyOperationChance::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24ac4a0
void AdjustSpyOperationChance::Construct() {
    /* XP2 assembly
    0x24ac4a0: push   rbx
    0x24ac4a1: mov    rbx,rdi
    0x24ac4a4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24ac4a9: mov    rax,QWORD PTR [rip+0x1672b40]        # 3b1eff0 <vtable for GameEffects::Effects::AdjustSpyOperationChance+0xddb28>
    0x24ac4b0: add    rax,0x10
    0x24ac4b4: mov    QWORD PTR [rbx],rax
    0x24ac4b7: pop    rbx
    0x24ac4b8: ret
    */
    ::xp2::unimplemented(0x24ac4a0);
}

// Linux XP2 RVA 0x23544c0
const char* AdjustSpyOperationTime::GetTypeName() { return "EFFECT_ADJUST_UNIT_SPY_OPERATION_TIME"; }

// Linux XP2 RVA 0x23544d0
void AdjustSpyOperationTime::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24aca00
void AdjustSpyOperationTime::Construct() {
    /* XP2 assembly
    0x24aca00: push   rbx
    0x24aca01: mov    rbx,rdi
    0x24aca04: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24aca09: mov    rax,QWORD PTR [rip+0x1668668]        # 3b15078 <vtable for GameEffects::Effects::AdjustSpyOperationTime+0xd3b10>
    0x24aca10: add    rax,0x10
    0x24aca14: mov    QWORD PTR [rbx],rax
    0x24aca17: pop    rbx
    0x24aca18: ret
    */
    ::xp2::unimplemented(0x24aca00);
}

// Linux XP2 RVA 0x236d170
const char* GrantSpy::GetTypeName() { return "EFFECT_GRANT_SPY"; }

// Linux XP2 RVA 0x236d180
void GrantSpy::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

// XP2 pending 0x24eef40
void GrantSpy::Construct() {
    /* XP2 assembly
    0x24eef40: push   rbx
    0x24eef41: mov    rbx,rdi
    0x24eef44: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24eef49: mov    rax,QWORD PTR [rip+0x162b898]        # 3b1a7e8 <vtable for GameEffects::Effects::GrantSpy+0xd14e0>
    0x24eef50: add    rax,0x10
    0x24eef54: mov    QWORD PTR [rbx],rax
    0x24eef57: pop    rbx
    0x24eef58: ret
    */
    ::xp2::unimplemented(0x24eef40);
}

// Linux XP2 RVA 0x23aea40
const char* KillEmergencyTargetSpyInCity::GetTypeName() { return "EFFECT_KILL_EMERGENCY_TARGET_SPIES_IN_CITY"; }

// Linux XP2 RVA 0x23aea50
void KillEmergencyTargetSpyInCity::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25a1f70
void KillEmergencyTargetSpyInCity::Construct() {
    /* XP2 assembly
    0x25a1f70: push   rbx
    0x25a1f71: mov    rbx,rdi
    0x25a1f74: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25a1f79: mov    rax,QWORD PTR [rip+0x1579ed8]        # 3b1be58 <vtable for GameEffects::Effects::KillEmergencyTargetSpyInCity+0xc6920>
    0x25a1f80: add    rax,0x10
    0x25a1f84: mov    QWORD PTR [rbx],rax
    0x25a1f87: xorps  xmm0,xmm0
    0x25a1f8a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x25a1f8e: pop    rbx
    0x25a1f8f: ret
    */
    ::xp2::unimplemented(0x25a1f70);
}

// Linux XP2 RVA 0x236e800
bool GrantUnitTypeUnlimitedPromotionChoices::Initialize(std::optional<Simulation::Int> unit_type) {
    type = unit_type.value_or(-1);
    return true;
}

// Linux XP2 RVA 0x236e870
bool GrantUnitTypeUnlimitedPromotionChoices::Apply(Simulation::PlayerPromotions& player) const {
    player.AddUnlimitedPromotionChoiceUnitType(type);
    return true;
}

// Linux XP2 RVA 0x236e890
bool GrantUnitTypeUnlimitedPromotionChoices::Remove(Simulation::PlayerPromotions& player) const {
    player.RemoveUnlimitedPromotionChoiceUnitType(type);
    return true;
}

// Linux XP2 RVA 0x2370e70
bool PlayerUnitsGrantRandomBasePromotion::Initialize(std::optional<Simulation::Int> unit_type) {
    type = unit_type.value_or(-1);
    return true;
}

// Linux XP2 RVA 0x2370ee0
bool PlayerUnitsGrantRandomBasePromotion::Apply(
        Simulation::PlayerPromotions& player, Simulation::Initialization::StartingGrants& grants, Simulation::Int owner) const {
    player.AddRandomBasePromotion(grants, owner, type);
    return true;
}

// Linux XP2 RVA 0x2370f00
bool PlayerUnitsGrantRandomBasePromotion::Remove() const {
    return false;
}

// Linux XP2 RVA 0x236e7b0
const char* GrantUnitTypeUnlimitedPromotionChoices::GetTypeName() { return "EFFECT_GRANT_UNIT_TYPE_UNLIMITED_PROMOTION_CHOICES"; }

// Linux XP2 RVA 0x236e7c0
void GrantUnitTypeUnlimitedPromotionChoices::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("UnitType")
        .ArgumentType("database")
        .DatabaseKind("KIND_UNIT")
        .IsRequired();
}

// XP2 pending 0x24f1a90
void GrantUnitTypeUnlimitedPromotionChoices::Construct() {
    /* XP2 assembly
    0x24f1a90: push   rbx
    0x24f1a91: mov    rbx,rdi
    0x24f1a94: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f1a99: mov    rax,QWORD PTR [rip+0x162dce0]        # 3b1f780 <vtable for GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices+0xd5f98>
    0x24f1aa0: add    rax,0x10
    0x24f1aa4: mov    QWORD PTR [rbx],rax
    0x24f1aa7: pop    rbx
    0x24f1aa8: ret
    */
    ::xp2::unimplemented(0x24f1a90);
}

// Linux XP2 RVA 0x2370e50
const char* PlayerUnitsGrantRandomBasePromotion::GetTypeName() { return "EFFECT_GRANT_RANDOM_BASE_PROMOTION"; }

// Linux XP2 RVA 0x2370e60
void PlayerUnitsGrantRandomBasePromotion::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24f96c0
void PlayerUnitsGrantRandomBasePromotion::Construct() {
    /* XP2 assembly
    0x24f96c0: push   rbx
    0x24f96c1: mov    rbx,rdi
    0x24f96c4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f96c9: mov    rax,QWORD PTR [rip+0x16159c0]        # 3b0f090 <vtable for GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion+0xc49d0>
    0x24f96d0: add    rax,0x10
    0x24f96d4: mov    QWORD PTR [rbx],rax
    0x24f96d7: pop    rbx
    0x24f96d8: ret
    */
    ::xp2::unimplemented(0x24f96c0);
}

} // namespace GameEffects::Effects
