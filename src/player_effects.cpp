#include "c6/player_effects.hpp"
#include "c6/fallout.hpp"
#include "c6/found_city.hpp"
#include "c6/rebase.hpp"
#include "c6/score.hpp"
#include "c6/starting_grants.hpp"
#include "c6/modifier_arguments.hpp"
#include "c6/movement.hpp"

#include <algorithm>

namespace c6::initialization {
namespace {
void add(Id& value, Id amount) {
    value = static_cast<Id>(static_cast<Hash>(value) + amount);
}

Hash event_index(Id event, const Player::EventIndex& lookup) {
    if (event == -1) return none;
    return static_cast<Hash>(lookup ? lookup(event) : event);
}
} // namespace

// Linux XP2 RVA 0x2b304c0
Id Player::GetCivilizationType(const Configuration& config) const {
    return static_cast<Id>(config.GetPlayerConfiguration(id).civilization);
}

// Linux XP2 RVA 0x2b30490
bool Player::IsValid(const Configuration& config) const {
    return IsInitialized() && GetCivilizationType(config) != -1;
}

// Linux XP2 RVA 0x242c960
void Player::ChangeTerrainWorkImpassable(Id amount, Id terrain) {
    add(terrain_work_impassable.at(terrain), amount);
}

// Linux XP2 RVA 0x2b32e50
void Player::ChangeCO2GenerationReduction(Id usage, Id amount) {
    if (static_cast<Hash>(usage) < co2_reductions.size()) add(co2_reductions[usage], amount);
}

// Linux XP2 RVA 0x2b32410
bool Player::GetAvoidedRandomEvents(Id type) const {
    return std::ranges::find(avoided_events, type) != avoided_events.end();
}

// Linux XP2 RVA 0x2b324e0
void Player::SetAvoidedRandomEvents(Id type) {
    if (type != -1) avoided_events.push_back(type);
}

// Linux XP2 RVA 0x2b32470
void Player::RemoveAvoidedRandomEvents(Id type) {
    // The successful branch at 0x2b324d5 pops the tail even for a non-tail match.
    for (Id entry : avoided_events) {
        if (entry != type) continue;
        avoided_events.pop_back();
        return;
    }
}

// Linux XP2 RVA 0x2b32510
void Player::ChangeRandomEventNoUnitDamage(Id amount, Id event, const EventIndex& lookup) {
    const auto index = event_index(event, lookup);
    if (index < random_event_no_unit_damage.size()) add(random_event_no_unit_damage[index], amount);
}

// Linux XP2 RVA 0x2b32560
bool Player::GetRandomEventNoUnitDamage(Id event, const EventIndex& lookup) const {
    const auto index = event_index(event, lookup);
    return index < random_event_no_unit_damage.size() && random_event_no_unit_damage[index] > 0;
}

// Linux XP2 RVA 0x2b325b0
void Player::ChangeRandomEventModifiedDamageOpposingPlayer(Id amount, Id event, const EventIndex& lookup) {
    const auto index = event_index(event, lookup);
    if (index < opposing_damage.size()) add(opposing_damage[index], amount);
}

// Linux XP2 RVA 0x2b32600
Id Player::GetRandomEventModifiedDamageOpposingPlayer(Id event, const EventIndex& lookup) const {
    const auto index = event_index(event, lookup);
    return index < opposing_damage.size() ? opposing_damage[index] : 0;
}
} // namespace c6::initialization

namespace c6::player_effects {

// Linux XP2 RVA 0x234c190
bool AdjustFeaturePrereq::Initialize(const modifiers::ArgumentProcessor& args,
                                     std::span<const std::string> features,
                                     std::span<const std::string> civics) {
    feature = args.GetFeatureIndex("FeatureType", features, -1);
    civic = args.GetCivicIndex("CivicType", civics, -1);
    return true;
}

// Linux XP2 RVA 0x234c240
bool AdjustFeaturePrereq::Apply(civics::PlayerCulture& culture) const {
    if (civic != -1) culture.SetFeatureModifiedUnlock(feature, civic);
    return true;
}

// Linux XP2 RVA 0x234c270
bool AdjustFeaturePrereq::Remove() const { return false; }

// Linux XP2 RVA 0x234c280
bool AdjustFeaturePrereq::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236fee0
bool PlayerAdjustFeatureRequiredForSpecialtyDistricts::Initialize(
        const modifiers::ArgumentProcessor& args, std::span<const std::string> features) {
    feature = args.GetFeatureIndex("FeatureType", features, -1);
    return true;
}

// Linux XP2 RVA 0x236ff50
bool PlayerAdjustFeatureRequiredForSpecialtyDistricts::Apply(PlayerDistrictProduction& districts) const {
    districts.AddFeatureRequiredForSpecialtyDistricts(feature);
    return true;
}

// Linux XP2 RVA 0x236ff70
bool PlayerAdjustFeatureRequiredForSpecialtyDistricts::Remove(PlayerDistrictProduction& districts) const {
    districts.RemoveFeatureRequiredForSpecialtyDistricts(feature);
    return true;
}

namespace {
template<class Visit>
void visit_specialty_districts(const PlayerDistrictProduction& districts, Visit visit) {
    score::Player rules;
    rules.zoning = &districts;
    for (Id i = 0; i < std::ssize(districts.definitions); ++i) {
        if (districts.definitions[i].present && rules.IsSpecialtyDistrict(i)) visit(i);
    }
}
} // namespace

// Linux XP2 RVA 0x2370100
bool PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity::Initialize(const modifiers::ArgumentProcessor&) {
    return true;
}

// Linux XP2 RVA 0x2370120
bool PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity::Apply(PlayerDistrictProduction& districts) const {
    visit_specialty_districts(districts, [&](Id id) { districts.AddDistrictCannotBeBuiltAdjacentToCity(id); });
    return true;
}

// Linux XP2 RVA 0x23701a0
bool PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity::Remove(PlayerDistrictProduction& districts) const {
    visit_specialty_districts(districts, [&](Id id) { districts.RemoveDistrictCannotBeBuiltAdjacentToCity(id); });
    return true;
}

// Linux XP2 RVA 0x234e500
bool AdjustPlayerEmbarkUnitPass::Initialize(const modifiers::ArgumentProcessor& args,
                                             const movement::Placement& rules) {
    unit = args.GetDefinitionIndex("UnitType", rules.definitions, -1);
    return true;
}

// Linux XP2 RVA 0x234e570
bool AdjustPlayerEmbarkUnitPass::Apply(movement::PlacementPlayer& player) const {
    player.AddEmbarkUnitPass(unit);
    return true;
}

// Linux XP2 RVA 0x234e590
bool AdjustPlayerEmbarkUnitPass::Remove(movement::PlacementPlayer& player) const {
    player.RemoveEmbarkUnitPass(unit);
    return true;
}

// Linux XP2 RVA 0x1fccdb0
Id AsInt(Id amount_q8) { return amount_q8 >> 8; }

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

// Linux XP2 RVA 0x234a0e0
bool AdjustDistrictAirSlots::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x234a160
bool AdjustDistrictAirSlots::Apply(DistrictWork& district) const {
    district.ChangeAirSlotsModifier(amount);
    return true;
}

// Linux XP2 RVA 0x234a180
bool AdjustDistrictAirSlots::Remove(DistrictWork& district) const {
    district.ChangeAirSlotsModifier(static_cast<Id>(0u - amount));
    return true;
}

// Linux XP2 RVA 0x2369a00
bool GrantAirSlots::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x2369a80
bool GrantAirSlots::Apply(RebaseMember& unit) const {
    unit.ChangeAirSlotModifier(amount);
    return true;
}

// Linux XP2 RVA 0x2369aa0
bool GrantAirSlots::Remove(RebaseMember& unit) const {
    unit.ChangeAirSlotModifier(static_cast<Id>(0u - amount));
    return true;
}

// Linux XP2 RVA 0x23d9900
bool CityRecommissionReactor::Initialize() const { return true; }

// Linux XP2 RVA 0x23d9910
bool CityRecommissionReactor::Apply(const found_city::Record& city, world::Fallout& manager) const {
    if (!city.GetLocation().IsValid()) return false;
    for (const auto& row : manager.buildings) {
        if (!row.reactor || !row.index) continue;
        const Id plot = city.buildings.GetBuildingLocation(*row.index);
        if (plot < 0) continue;
        manager.ResetReactorAge(plot);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23d99f0
bool CityRecommissionReactor::Remove(const found_city::Record&) const { return false; }

// Linux XP2 RVA 0x23d4240
bool AdjustPlayerRandomEventsAvoided::Initialize(const Arguments& args) {
    event = args.random_event_type;
    return true;
}

// Linux XP2 RVA 0x23d42b0
bool AdjustPlayerRandomEventsAvoided::Apply(Player& player) const {
    player.SetAvoidedRandomEvents(event);
    return true;
}

// Linux XP2 RVA 0x23d42d0
bool AdjustPlayerRandomEventsAvoided::Remove(Player& player) const {
    player.RemoveAvoidedRandomEvents(event);
    return true;
}

// Linux XP2 RVA 0x23d5410
bool AdjustPlayerTerrainWorkImpassableModifier::Initialize(const Arguments& args) {
    ignore = args.ignore;
    terrain = args.terrain_type;
    return true;
}

// Linux XP2 RVA 0x23d54b0
bool AdjustPlayerTerrainWorkImpassableModifier::Apply(Player& player) const {
    player.ChangeTerrainWorkImpassable(ignore ? 1 : -1, terrain);
    return true;
}

// Linux XP2 RVA 0x23d54e0
bool AdjustPlayerTerrainWorkImpassableModifier::Remove(Player& player) const {
    player.ChangeTerrainWorkImpassable(ignore ? -1 : 1, terrain);
    return true;
}

// Linux XP2 RVA 0x23d63f0
bool AdjustRandomEventNoUnitDamage::Initialize(const Arguments& args) {
    enabled = args.no_damage;
    event = args.random_event_type;
    return true;
}

// Linux XP2 RVA 0x23d6490
bool AdjustRandomEventNoUnitDamage::Apply(Player& player, const Player::EventIndex& lookup) const {
    player.ChangeRandomEventNoUnitDamage(enabled ? 1 : -1, event, lookup);
    return true;
}

// Linux XP2 RVA 0x23d64c0
bool AdjustRandomEventNoUnitDamage::Remove(Player& player, const Player::EventIndex& lookup) const {
    player.ChangeRandomEventNoUnitDamage(enabled ? -1 : 1, event, lookup);
    return true;
}

// Linux XP2 RVA 0x23d62d0
bool AdjustRandomEventModifiedDamageOpposingPlayer::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    event = args.random_event_type;
    return true;
}

// Linux XP2 RVA 0x23d6390
bool AdjustRandomEventModifiedDamageOpposingPlayer::Apply(Player& player, const Player::EventIndex& lookup) const {
    player.ChangeRandomEventModifiedDamageOpposingPlayer(amount, event, lookup);
    return true;
}

// Linux XP2 RVA 0x23d63b0
bool AdjustRandomEventModifiedDamageOpposingPlayer::Remove(Player& player, const Player::EventIndex& lookup) const {
    player.ChangeRandomEventModifiedDamageOpposingPlayer(static_cast<Id>(0u - amount), event, lookup);
    return true;
}

// Linux XP2 RVA 0x23ce310
bool AdjustCO2GenerationReduction::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    usage = NameToResourceUsageType(initialization::MakeHash(args.resource_usage_type.c_str()));
    return true;
}

// Linux XP2 RVA 0x23ce400
bool AdjustCO2GenerationReduction::Apply(Player& player) const {
    player.ChangeCO2GenerationReduction(usage, amount);
    return true;
}

// Linux XP2 RVA 0x23ce420
bool AdjustCO2GenerationReduction::Remove(Player& player) const {
    player.ChangeCO2GenerationReduction(usage, static_cast<Id>(0u - amount));
    return true;
}
} // namespace c6::player_effects

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCO2GenerationReduction
// XP2 pending 0x2437530
c6::player_effects::AdjustCO2GenerationReduction::~AdjustCO2GenerationReduction() {
    throw "TODO: reconstruct 0x2437530";
}
// XP2 pending 0x25e7f40
c6::player_effects::AdjustCO2GenerationReduction::AdjustCO2GenerationReduction() {
    throw "TODO: reconstruct 0x25e7f40";
}
// XP2 pending 0x23ce2f0
const char * c6::player_effects::AdjustCO2GenerationReduction::GetTypeName() {
    throw "TODO: reconstruct 0x23ce2f0";
}
// XP2 pending 0x23ce300
void c6::player_effects::AdjustCO2GenerationReduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23ce300";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictAirSlots
// XP2 pending 0x2431860
c6::player_effects::AdjustDistrictAirSlots::~AdjustDistrictAirSlots() {
    throw "TODO: reconstruct 0x2431860";
}
// XP2 pending 0x2480e30
c6::player_effects::AdjustDistrictAirSlots::AdjustDistrictAirSlots() {
    throw "TODO: reconstruct 0x2480e30";
}
// XP2 pending 0x234a0c0
const char * c6::player_effects::AdjustDistrictAirSlots::GetTypeName() {
    throw "TODO: reconstruct 0x234a0c0";
}
// XP2 pending 0x234a0d0
void c6::player_effects::AdjustDistrictAirSlots::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234a0d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerRandomEventsAvoided
// XP2 pending 0x2437f40
c6::player_effects::AdjustPlayerRandomEventsAvoided::~AdjustPlayerRandomEventsAvoided() {
    throw "TODO: reconstruct 0x2437f40";
}
// XP2 pending 0x26025d0
c6::player_effects::AdjustPlayerRandomEventsAvoided::AdjustPlayerRandomEventsAvoided() {
    throw "TODO: reconstruct 0x26025d0";
}
// XP2 pending 0x23d4220
const char * c6::player_effects::AdjustPlayerRandomEventsAvoided::GetTypeName() {
    throw "TODO: reconstruct 0x23d4220";
}
// XP2 pending 0x23d4230
void c6::player_effects::AdjustPlayerRandomEventsAvoided::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d4230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier
// XP2 pending 0x24380c0
c6::player_effects::AdjustPlayerTerrainWorkImpassableModifier::~AdjustPlayerTerrainWorkImpassableModifier() {
    throw "TODO: reconstruct 0x24380c0";
}
// XP2 pending 0x2606700
c6::player_effects::AdjustPlayerTerrainWorkImpassableModifier::AdjustPlayerTerrainWorkImpassableModifier() {
    throw "TODO: reconstruct 0x2606700";
}
// XP2 pending 0x23d53f0
const char * c6::player_effects::AdjustPlayerTerrainWorkImpassableModifier::GetTypeName() {
    throw "TODO: reconstruct 0x23d53f0";
}
// XP2 pending 0x23d5400
void c6::player_effects::AdjustPlayerTerrainWorkImpassableModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d5400";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer
// XP2 pending 0x2438200
c6::player_effects::AdjustRandomEventModifiedDamageOpposingPlayer::~AdjustRandomEventModifiedDamageOpposingPlayer() {
    throw "TODO: reconstruct 0x2438200";
}
// XP2 pending 0x2609cc0
c6::player_effects::AdjustRandomEventModifiedDamageOpposingPlayer::AdjustRandomEventModifiedDamageOpposingPlayer() {
    throw "TODO: reconstruct 0x2609cc0";
}
// XP2 pending 0x23d62b0
const char * c6::player_effects::AdjustRandomEventModifiedDamageOpposingPlayer::GetTypeName() {
    throw "TODO: reconstruct 0x23d62b0";
}
// XP2 pending 0x23d62c0
void c6::player_effects::AdjustRandomEventModifiedDamageOpposingPlayer::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d62c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustRandomEventNoUnitDamage
// XP2 pending 0x2438220
c6::player_effects::AdjustRandomEventNoUnitDamage::~AdjustRandomEventNoUnitDamage() {
    throw "TODO: reconstruct 0x2438220";
}
// XP2 pending 0x260a220
c6::player_effects::AdjustRandomEventNoUnitDamage::AdjustRandomEventNoUnitDamage() {
    throw "TODO: reconstruct 0x260a220";
}
// XP2 pending 0x23d63d0
const char * c6::player_effects::AdjustRandomEventNoUnitDamage::GetTypeName() {
    throw "TODO: reconstruct 0x23d63d0";
}
// XP2 pending 0x23d63e0
void c6::player_effects::AdjustRandomEventNoUnitDamage::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d63e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::CityRecommissionReactor
// XP2 pending 0x2438850
c6::player_effects::CityRecommissionReactor::~CityRecommissionReactor() {
    throw "TODO: reconstruct 0x2438850";
}
// XP2 pending 0x2618430
c6::player_effects::CityRecommissionReactor::CityRecommissionReactor() {
    throw "TODO: reconstruct 0x2618430";
}
// XP2 pending 0x23d98e0
const char * c6::player_effects::CityRecommissionReactor::GetTypeName() {
    throw "TODO: reconstruct 0x23d98e0";
}
// XP2 pending 0x23d98f0
void c6::player_effects::CityRecommissionReactor::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d98f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantAirSlots
// XP2 pending 0x2434350
c6::player_effects::GrantAirSlots::~GrantAirSlots() {
    throw "TODO: reconstruct 0x2434350";
}
// XP2 pending 0x24e1f00
c6::player_effects::GrantAirSlots::GrantAirSlots() {
    throw "TODO: reconstruct 0x24e1f00";
}
// XP2 pending 0x23699e0
const char * c6::player_effects::GrantAirSlots::GetTypeName() {
    throw "TODO: reconstruct 0x23699e0";
}
// XP2 pending 0x23699f0
void c6::player_effects::GrantAirSlots::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23699f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEmbarkUnitPass
// XP2 pending 0x2432020
c6::player_effects::AdjustPlayerEmbarkUnitPass::~AdjustPlayerEmbarkUnitPass() {
    throw "TODO: reconstruct 0x2432020";
}
// XP2 pending 0x2494180
c6::player_effects::AdjustPlayerEmbarkUnitPass::AdjustPlayerEmbarkUnitPass() {
    throw "TODO: reconstruct 0x2494180";
}
// XP2 pending 0x234e4e0
const char * c6::player_effects::AdjustPlayerEmbarkUnitPass::GetTypeName() {
    throw "TODO: reconstruct 0x234e4e0";
}
// XP2 pending 0x234e4f0
void c6::player_effects::AdjustPlayerEmbarkUnitPass::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234e4f0";
}
#endif // XP2 scaffold
