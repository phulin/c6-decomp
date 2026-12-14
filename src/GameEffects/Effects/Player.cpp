#include "FixedPointT.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/Effects/Player.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Unit/Rebase.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Unit/Movement.hpp"

#include <algorithm>

namespace Simulation::Initialization {
namespace {
void add(Id& value, Id amount) {
    value = static_cast<Id>(static_cast<Hash>(value) + amount);
}

Hash event_index(Id event, const GameCore::Player::Instance::EventIndex& lookup) {
    if (event == -1) return none;
    return static_cast<Hash>(lookup ? lookup(event) : event);
}
} // namespace

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b304c0
Simulation::Initialization::Id Instance::GetCivilizationType(const GameCore::Configuration::Game::Instance& config) const {
    return static_cast<Simulation::Initialization::Id>(config.GetPlayerConfiguration(id).civilization);
}

// Linux XP2 RVA 0x2b30490
bool Instance::IsValid(const GameCore::Configuration::Game::Instance& config) const {
    return IsInitialized() && GetCivilizationType(config) != -1;
}

// Linux XP2 RVA 0x242c960
void Instance::ChangeTerrainWorkImpassable(Simulation::Initialization::Id amount, Simulation::Initialization::Id terrain) {
    Simulation::Initialization::add(terrain_work_impassable.at(terrain), amount);
}

// Linux XP2 RVA 0x2b32e50
void Instance::ChangeCO2GenerationReduction(Simulation::Initialization::Id usage, Simulation::Initialization::Id amount) {
    if (static_cast<Simulation::Initialization::Hash>(usage) < co2_reductions.size()) Simulation::Initialization::add(co2_reductions[usage], amount);
}

// Linux XP2 RVA 0x2b32410
bool Instance::GetAvoidedRandomEvents(Simulation::Initialization::Id type) const {
    return std::ranges::find(avoided_events, type) != avoided_events.end();
}

// Linux XP2 RVA 0x2b324e0
void Instance::SetAvoidedRandomEvents(Simulation::Initialization::Id type) {
    if (type != -1) avoided_events.push_back(type);
}

// Linux XP2 RVA 0x2b32470
void Instance::RemoveAvoidedRandomEvents(Simulation::Initialization::Id type) {
    // The successful branch at 0x2b324d5 pops the tail even for a non-tail match.
    for (Simulation::Initialization::Id entry : avoided_events) {
        if (entry != type) continue;
        avoided_events.pop_back();
        return;
    }
}

// Linux XP2 RVA 0x2b32510
void Instance::ChangeRandomEventNoUnitDamage(Simulation::Initialization::Id amount, Simulation::Initialization::Id event, const EventIndex& lookup) {
    const auto index = Simulation::Initialization::event_index(event, lookup);
    if (index < random_event_no_unit_damage.size()) Simulation::Initialization::add(random_event_no_unit_damage[index], amount);
}

// Linux XP2 RVA 0x2b32560
bool Instance::GetRandomEventNoUnitDamage(Simulation::Initialization::Id event, const EventIndex& lookup) const {
    const auto index = Simulation::Initialization::event_index(event, lookup);
    return index < random_event_no_unit_damage.size() && random_event_no_unit_damage[index] > 0;
}

// Linux XP2 RVA 0x2b325b0
void Instance::ChangeRandomEventModifiedDamageOpposingPlayer(Simulation::Initialization::Id amount, Simulation::Initialization::Id event, const EventIndex& lookup) {
    const auto index = Simulation::Initialization::event_index(event, lookup);
    if (index < opposing_damage.size()) Simulation::Initialization::add(opposing_damage[index], amount);
}

// Linux XP2 RVA 0x2b32600
Simulation::Initialization::Id Instance::GetRandomEventModifiedDamageOpposingPlayer(Simulation::Initialization::Id event, const EventIndex& lookup) const {
    const auto index = Simulation::Initialization::event_index(event, lookup);
    return index < opposing_damage.size() ? opposing_damage[index] : 0;
}

} // namespace GameCore::Player

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234c190
bool AdjustFeaturePrereq::Initialize(const GameEffects::ArgumentProcessor& args,
                                     std::span<const std::string> features,
                                     std::span<const std::string> civics) {
    feature = args.GetFeatureIndex("FeatureType", features, -1);
    civic = args.GetCivicIndex("CivicType", civics, -1);
    return true;
}

// Linux XP2 RVA 0x234c240
bool AdjustFeaturePrereq::Apply(GameCore::Player::Culture& culture) const {
    if (civic != -1) culture.SetFeatureModifiedUnlock(feature, civic);
    return true;
}

// Linux XP2 RVA 0x234c270
bool AdjustFeaturePrereq::Remove() const { return false; }

// Linux XP2 RVA 0x234c280
bool AdjustFeaturePrereq::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236fee0
bool PlayerAdjustFeatureRequiredForSpecialtyDistricts::Initialize(
        const GameEffects::ArgumentProcessor& args, std::span<const std::string> features) {
    feature = args.GetFeatureIndex("FeatureType", features, -1);
    return true;
}

// Linux XP2 RVA 0x236ff50
bool PlayerAdjustFeatureRequiredForSpecialtyDistricts::Apply(GameCore::Player::Districts& districts) const {
    districts.AddFeatureRequiredForSpecialtyDistricts(feature);
    return true;
}

// Linux XP2 RVA 0x236ff70
bool PlayerAdjustFeatureRequiredForSpecialtyDistricts::Remove(GameCore::Player::Districts& districts) const {
    districts.RemoveFeatureRequiredForSpecialtyDistricts(feature);
    return true;
}

} // namespace GameEffects::Effects

namespace Simulation::PlayerEffects {

namespace {
template<class Visit>
void visit_specialty_districts(const GameCore::Player::Districts& districts, Visit visit) {
    Score::Player rules;
    rules.zoning = &districts;
    for (Id i = 0; i < std::ssize(districts.definitions); ++i) {
        if (districts.definitions[i].present && rules.IsSpecialtyDistrict(i)) visit(i);
    }
}
} // namespace

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2370100
bool PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity::Initialize(const GameEffects::ArgumentProcessor&) {
    return true;
}

// Linux XP2 RVA 0x2370120
bool PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity::Apply(GameCore::Player::Districts& districts) const {
    Simulation::PlayerEffects::visit_specialty_districts(districts, [&](Simulation::PlayerEffects::Id id) { districts.AddDistrictCannotBeBuiltAdjacentToCity(id); });
    return true;
}

// Linux XP2 RVA 0x23701a0
bool PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity::Remove(GameCore::Player::Districts& districts) const {
    Simulation::PlayerEffects::visit_specialty_districts(districts, [&](Simulation::PlayerEffects::Id id) { districts.RemoveDistrictCannotBeBuiltAdjacentToCity(id); });
    return true;
}

// Linux XP2 RVA 0x234e500
bool AdjustPlayerEmbarkUnitPass::Initialize(const GameEffects::ArgumentProcessor& args,
                                             const GameCore::Rules::Players::Shared::Instance& rules) {
    unit = args.GetDefinitionIndex("UnitType", rules.definitions, -1);
    return true;
}

// Linux XP2 RVA 0x234e570
bool AdjustPlayerEmbarkUnitPass::Apply(Simulation::Movement::PlacementPlayer& player) const {
    player.AddEmbarkUnitPass(unit);
    return true;
}

// Linux XP2 RVA 0x234e590
bool AdjustPlayerEmbarkUnitPass::Remove(Simulation::Movement::PlacementPlayer& player) const {
    player.RemoveEmbarkUnitPass(unit);
    return true;
}

} // namespace GameEffects::Effects

namespace Simulation::PlayerEffects {

// Linux XP2 RVA 0x1fccdb0
Id AsInt(Id amount_q8) { return FixedPointT<8>::AsInt(amount_q8); }

// Linux XP2 RVA 0x21f1680
Id NameToResourceUsageType(Hash hash) {
    switch (hash) {
    case 0xcd4108be: return 0;
    case 0xd72e4156: return 1;
    case 0x579ccfef: return 2;
    case 0x8e18c5e2: return 3;
    default: return -1;
    }
}

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234a0e0
bool AdjustDistrictAirSlots::Initialize(const Simulation::PlayerEffects::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x234a160
bool AdjustDistrictAirSlots::Apply(Simulation::DistrictWork& district) const {
    district.ChangeAirSlotsModifier(amount);
    return true;
}

// Linux XP2 RVA 0x234a180
bool AdjustDistrictAirSlots::Remove(Simulation::DistrictWork& district) const {
    district.ChangeAirSlotsModifier(static_cast<Simulation::PlayerEffects::Id>(0u - amount));
    return true;
}

// Linux XP2 RVA 0x2369a00
bool GrantAirSlots::Initialize(const Simulation::PlayerEffects::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x2369a80
bool GrantAirSlots::Apply(Simulation::RebaseMember& unit) const {
    unit.ChangeAirSlotModifier(amount);
    return true;
}

// Linux XP2 RVA 0x2369aa0
bool GrantAirSlots::Remove(Simulation::RebaseMember& unit) const {
    unit.ChangeAirSlotModifier(static_cast<Simulation::PlayerEffects::Id>(0u - amount));
    return true;
}

// Linux XP2 RVA 0x23d9900
bool CityRecommissionReactor::Initialize() const { return true; }

// Linux XP2 RVA 0x23d9910
bool CityRecommissionReactor::Apply(const GameCore::City::Instance& city, GameCore::Game::Fallout::Manager& manager) const {
    if (!city.GetLocation().IsValid()) return false;
    for (const auto& row : manager.buildings) {
        if (!row.reactor || !row.index) continue;
        const Simulation::PlayerEffects::Id plot = city.buildings.GetBuildingLocation(*row.index);
        if (plot < 0) continue;
        manager.ResetReactorAge(plot);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23d99f0
bool CityRecommissionReactor::Remove(const GameCore::City::Instance&) const { return false; }

// Linux XP2 RVA 0x23d4240
bool AdjustPlayerRandomEventsAvoided::Initialize(const Simulation::PlayerEffects::Arguments& args) {
    event = args.random_event_type;
    return true;
}

// Linux XP2 RVA 0x23d42b0
bool AdjustPlayerRandomEventsAvoided::Apply(GameCore::Player::Instance& player) const {
    player.SetAvoidedRandomEvents(event);
    return true;
}

// Linux XP2 RVA 0x23d42d0
bool AdjustPlayerRandomEventsAvoided::Remove(GameCore::Player::Instance& player) const {
    player.RemoveAvoidedRandomEvents(event);
    return true;
}

// Linux XP2 RVA 0x23d5410
bool AdjustPlayerTerrainWorkImpassableModifier::Initialize(const Simulation::PlayerEffects::Arguments& args) {
    ignore = args.ignore;
    terrain = args.terrain_type;
    return true;
}

// Linux XP2 RVA 0x23d54b0
bool AdjustPlayerTerrainWorkImpassableModifier::Apply(GameCore::Player::Instance& player) const {
    player.ChangeTerrainWorkImpassable(ignore ? 1 : -1, terrain);
    return true;
}

// Linux XP2 RVA 0x23d54e0
bool AdjustPlayerTerrainWorkImpassableModifier::Remove(GameCore::Player::Instance& player) const {
    player.ChangeTerrainWorkImpassable(ignore ? -1 : 1, terrain);
    return true;
}

// Linux XP2 RVA 0x23d63f0
bool AdjustRandomEventNoUnitDamage::Initialize(const Simulation::PlayerEffects::Arguments& args) {
    enabled = args.no_damage;
    event = args.random_event_type;
    return true;
}

// Linux XP2 RVA 0x23d6490
bool AdjustRandomEventNoUnitDamage::Apply(GameCore::Player::Instance& player, const GameCore::Player::Instance::EventIndex& lookup) const {
    player.ChangeRandomEventNoUnitDamage(enabled ? 1 : -1, event, lookup);
    return true;
}

// Linux XP2 RVA 0x23d64c0
bool AdjustRandomEventNoUnitDamage::Remove(GameCore::Player::Instance& player, const GameCore::Player::Instance::EventIndex& lookup) const {
    player.ChangeRandomEventNoUnitDamage(enabled ? -1 : 1, event, lookup);
    return true;
}

// Linux XP2 RVA 0x23d62d0
bool AdjustRandomEventModifiedDamageOpposingPlayer::Initialize(const Simulation::PlayerEffects::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    event = args.random_event_type;
    return true;
}

// Linux XP2 RVA 0x23d6390
bool AdjustRandomEventModifiedDamageOpposingPlayer::Apply(GameCore::Player::Instance& player, const GameCore::Player::Instance::EventIndex& lookup) const {
    player.ChangeRandomEventModifiedDamageOpposingPlayer(amount, event, lookup);
    return true;
}

// Linux XP2 RVA 0x23d63b0
bool AdjustRandomEventModifiedDamageOpposingPlayer::Remove(GameCore::Player::Instance& player, const GameCore::Player::Instance::EventIndex& lookup) const {
    player.ChangeRandomEventModifiedDamageOpposingPlayer(static_cast<Simulation::PlayerEffects::Id>(0u - amount), event, lookup);
    return true;
}

// Linux XP2 RVA 0x23ce310
bool AdjustCO2GenerationReduction::Initialize(const Simulation::PlayerEffects::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    usage = Simulation::PlayerEffects::NameToResourceUsageType(GameCore::Utilities::MakeHash(args.resource_usage_type.c_str()));
    return true;
}

// Linux XP2 RVA 0x23ce400
bool AdjustCO2GenerationReduction::Apply(GameCore::Player::Instance& player) const {
    player.ChangeCO2GenerationReduction(usage, amount);
    return true;
}

// Linux XP2 RVA 0x23ce420
bool AdjustCO2GenerationReduction::Remove(GameCore::Player::Instance& player) const {
    player.ChangeCO2GenerationReduction(usage, static_cast<Simulation::PlayerEffects::Id>(0u - amount));
    return true;
}

// Linux XP2 RVA 0x23ce2f0
const char* AdjustCO2GenerationReduction::GetTypeName() { return "EFFECT_ADJUST_CO2_GENERATION_REDUCTION"; }

// Linux XP2 RVA 0x23ce300
void AdjustCO2GenerationReduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25e7f40
void AdjustCO2GenerationReduction::Construct() {
    /* XP2 assembly
    0x25e7f40: push   rbx
    0x25e7f41: mov    rbx,rdi
    0x25e7f44: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25e7f49: mov    rax,QWORD PTR [rip+0x15246f8]        # 3b0c648 <vtable for GameEffects::Effects::AdjustCO2GenerationReduction+0xb4020>
    0x25e7f50: add    rax,0x10
    0x25e7f54: mov    QWORD PTR [rbx],rax
    0x25e7f57: pop    rbx
    0x25e7f58: ret
    */
    ::xp2::unimplemented(0x25e7f40);
}

// Linux XP2 RVA 0x234a0c0
const char* AdjustDistrictAirSlots::GetTypeName() { return "EFFECT_ADJUST_PLAYER_DISTRICT_AIR_SLOTS"; }

// Linux XP2 RVA 0x234a0d0
void AdjustDistrictAirSlots::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2480e30
void AdjustDistrictAirSlots::Construct() {
    /* XP2 assembly
    0x2480e30: push   rbx
    0x2480e31: mov    rbx,rdi
    0x2480e34: call   1f9d890 <GameEffects::Effects::DistrictEffect::DistrictEffect()@plt>
    0x2480e39: mov    rax,QWORD PTR [rip+0x16929b0]        # 3b137f0 <vtable for GameEffects::Effects::AdjustDistrictAirSlots+0xd7268>
    0x2480e40: add    rax,0x10
    0x2480e44: mov    QWORD PTR [rbx],rax
    0x2480e47: pop    rbx
    0x2480e48: ret
    */
    ::xp2::unimplemented(0x2480e30);
}

// Linux XP2 RVA 0x234c170
const char* AdjustFeaturePrereq::GetTypeName() { return "EFFECT_ADJUST_FEATURE_PREREQ"; }

// Linux XP2 RVA 0x234c180
void AdjustFeaturePrereq::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2489a40
void AdjustFeaturePrereq::Construct() {
    /* XP2 assembly
    0x2489a40: push   rbx
    0x2489a41: mov    rbx,rdi
    0x2489a44: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2489a49: mov    rax,QWORD PTR [rip+0x1684138]        # 3b0db88 <vtable for GameEffects::Effects::AdjustFeaturePrereq+0xd05c0>
    0x2489a50: add    rax,0x10
    0x2489a54: mov    QWORD PTR [rbx],rax
    0x2489a57: pop    rbx
    0x2489a58: ret
    */
    ::xp2::unimplemented(0x2489a40);
}

// Linux XP2 RVA 0x234e4e0
const char* AdjustPlayerEmbarkUnitPass::GetTypeName() { return "EFFECT_ADJUST_PLAYER_EMBARK_UNIT_PASS"; }

// Linux XP2 RVA 0x234e4f0
void AdjustPlayerEmbarkUnitPass::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2494180
void AdjustPlayerEmbarkUnitPass::Construct() {
    /* XP2 assembly
    0x2494180: push   rbx
    0x2494181: mov    rbx,rdi
    0x2494184: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2494189: mov    rax,QWORD PTR [rip+0x1675110]        # 3b092a0 <vtable for GameEffects::Effects::AdjustPlayerEmbarkUnitPass+0xca968>
    0x2494190: add    rax,0x10
    0x2494194: mov    QWORD PTR [rbx],rax
    0x2494197: pop    rbx
    0x2494198: ret
    */
    ::xp2::unimplemented(0x2494180);
}

// Linux XP2 RVA 0x23d4220
const char* AdjustPlayerRandomEventsAvoided::GetTypeName() { return "EFFECT_ADJUST_PLAYER_RANDOM_EVENT_AVOID"; }

// Linux XP2 RVA 0x23d4230
void AdjustPlayerRandomEventsAvoided::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x26025d0
void AdjustPlayerRandomEventsAvoided::Construct() {
    /* XP2 assembly
    0x26025d0: push   rbx
    0x26025d1: mov    rbx,rdi
    0x26025d4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x26025d9: mov    rax,QWORD PTR [rip+0x1515248]        # 3b17828 <vtable for GameEffects::Effects::AdjustPlayerRandomEventsAvoided+0xbc140>
    0x26025e0: add    rax,0x10
    0x26025e4: mov    QWORD PTR [rbx],rax
    0x26025e7: pop    rbx
    0x26025e8: ret
    */
    ::xp2::unimplemented(0x26025d0);
}

// Linux XP2 RVA 0x23d53f0
const char* AdjustPlayerTerrainWorkImpassableModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TERRAIN_WORK_IMPASSABLE_MODIFIER"; }

// Linux XP2 RVA 0x23d5400
void AdjustPlayerTerrainWorkImpassableModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2606700
void AdjustPlayerTerrainWorkImpassableModifier::Construct() {
    /* XP2 assembly
    0x2606700: push   rbx
    0x2606701: mov    rbx,rdi
    0x2606704: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2606709: mov    rax,QWORD PTR [rip+0x1507fe0]        # 3b0e6f0 <vtable for GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier+0xb2888>
    0x2606710: add    rax,0x10
    0x2606714: mov    QWORD PTR [rbx],rax
    0x2606717: pop    rbx
    0x2606718: ret
    */
    ::xp2::unimplemented(0x2606700);
}

// Linux XP2 RVA 0x23d62b0
const char* AdjustRandomEventModifiedDamageOpposingPlayer::GetTypeName() { return "EFFECT_ADJUST_RANDOM_EVENT_MODIFIED_DAMAGE_OPPOSING_PLAYER"; }

// Linux XP2 RVA 0x23d62c0
void AdjustRandomEventModifiedDamageOpposingPlayer::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2609cc0
void AdjustRandomEventModifiedDamageOpposingPlayer::Construct() {
    /* XP2 assembly
    0x2609cc0: push   rbx
    0x2609cc1: mov    rbx,rdi
    0x2609cc4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2609cc9: mov    rax,QWORD PTR [rip+0x1517d18]        # 3b219e8 <vtable for GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer+0xc5540>
    0x2609cd0: add    rax,0x10
    0x2609cd4: mov    QWORD PTR [rbx],rax
    0x2609cd7: pop    rbx
    0x2609cd8: ret
    */
    ::xp2::unimplemented(0x2609cc0);
}

// Linux XP2 RVA 0x23d63d0
const char* AdjustRandomEventNoUnitDamage::GetTypeName() { return "EFFECT_ADJUST_RANDOM_EVENT_NO_UNIT_DAMAGE"; }

// Linux XP2 RVA 0x23d63e0
void AdjustRandomEventNoUnitDamage::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x260a220
void AdjustRandomEventNoUnitDamage::Construct() {
    /* XP2 assembly
    0x260a220: push   rbx
    0x260a221: mov    rbx,rdi
    0x260a224: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x260a229: mov    rax,QWORD PTR [rip+0x1504fb8]        # 3b0f1e8 <vtable for GameEffects::Effects::AdjustRandomEventNoUnitDamage+0xb2ca0>
    0x260a230: add    rax,0x10
    0x260a234: mov    QWORD PTR [rbx],rax
    0x260a237: pop    rbx
    0x260a238: ret
    */
    ::xp2::unimplemented(0x260a220);
}

// Linux XP2 RVA 0x23d98e0
const char* CityRecommissionReactor::GetTypeName() { return "EFFECT_CITY_RECOMMISSION_REACTOR"; }

// Linux XP2 RVA 0x23d98f0
void CityRecommissionReactor::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2618430
void CityRecommissionReactor::Construct() {
    /* XP2 assembly
    0x2618430: push   rbx
    0x2618431: mov    rbx,rdi
    0x2618434: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2618439: mov    rax,QWORD PTR [rip+0x1503a80]        # 3b1bec0 <vtable for GameEffects::Effects::CityRecommissionReactor+0xbdf68>
    0x2618440: add    rax,0x10
    0x2618444: mov    QWORD PTR [rbx],rax
    0x2618447: pop    rbx
    0x2618448: ret
    */
    ::xp2::unimplemented(0x2618430);
}

// Linux XP2 RVA 0x23699e0
const char* GrantAirSlots::GetTypeName() { return "EFFECT_GRANT_AIR_SLOTS"; }

// Linux XP2 RVA 0x23699f0
void GrantAirSlots::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24e1f00
void GrantAirSlots::Construct() {
    /* XP2 assembly
    0x24e1f00: push   rbx
    0x24e1f01: mov    rbx,rdi
    0x24e1f04: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24e1f09: mov    rax,QWORD PTR [rip+0x1632650]        # 3b14560 <vtable for GameEffects::Effects::GrantAirSlots+0xcc9c8>
    0x24e1f10: add    rax,0x10
    0x24e1f14: mov    QWORD PTR [rbx],rax
    0x24e1f17: pop    rbx
    0x24e1f18: ret
    */
    ::xp2::unimplemented(0x24e1f00);
}

// Linux XP2 RVA 0x236fe90
const char* PlayerAdjustFeatureRequiredForSpecialtyDistricts::GetTypeName() { return "EFFECT_ADJUST_PLAYER_FEAUTE_REQUIRED_FOR_SPECIALTY_DISTRICTS"; }

// Linux XP2 RVA 0x236fea0
void PlayerAdjustFeatureRequiredForSpecialtyDistricts::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("FeatureType")
        .ArgumentType("database")
        .DatabaseKind("KIND_FEATURE")
        .IsRequired();
}

// XP2 pending 0x24f5bd0
void PlayerAdjustFeatureRequiredForSpecialtyDistricts::Construct() {
    /* XP2 assembly
    0x24f5bd0: push   rbx
    0x24f5bd1: mov    rbx,rdi
    0x24f5bd4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f5bd9: mov    rax,QWORD PTR [rip+0x1615218]        # 3b0adf8 <vtable for GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts+0xc0ea0>
    0x24f5be0: add    rax,0x10
    0x24f5be4: mov    QWORD PTR [rbx],rax
    0x24f5be7: pop    rbx
    0x24f5be8: ret
    */
    ::xp2::unimplemented(0x24f5bd0);
}

// Linux XP2 RVA 0x23700e0
const char* PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SPECIALTY_DISTRICT_CANNOT_BE_BUILT_ADJACENT_TO_CITY"; }

// Linux XP2 RVA 0x23700f0
void PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24f6bd0
void PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity::Construct() {
    /* XP2 assembly
    0x24f6bd0: push   rbx
    0x24f6bd1: mov    rbx,rdi
    0x24f6bd4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f6bd9: mov    rax,QWORD PTR [rip+0x161f320]        # 3b15f00 <vtable for GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity+0xcbdc8>
    0x24f6be0: add    rax,0x10
    0x24f6be4: mov    QWORD PTR [rbx],rax
    0x24f6be7: pop    rbx
    0x24f6be8: ret
    */
    ::xp2::unimplemented(0x24f6bd0);
}

} // namespace GameEffects::Effects
