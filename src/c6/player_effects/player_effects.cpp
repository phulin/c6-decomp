#include "c6/fixed_point.hpp"
#include "c6/player_effects/player_effects.hpp"
#include "c6/world/fallout.hpp"
#include "c6/found_city/found_city.hpp"
#include "c6/rebase.hpp"
#include "c6/score/score.hpp"
#include "c6/initialization/starting_grants.hpp"
#include "c6/modifiers/modifier_arguments.hpp"
#include "c6/movement/movement.hpp"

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

namespace c6::player_effects {

// XP2 pending 0x23ce2f0
const char * AdjustCO2GenerationReduction::GetTypeName() {
    /* XP2 assembly
    0x23ce2f0: lea    rax,[rip+0xad3ed3]        # 2ea21ca <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xca9a>
    0x23ce2f7: ret
    */
    ::xp2::unimplemented(0x23ce2f0);
}

// XP2 pending 0x23ce300
void AdjustCO2GenerationReduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ce300: ret
    */
    ::xp2::unimplemented(0x23ce300);
}

// XP2 pending 0x2437530
void AdjustCO2GenerationReduction::Destruct() {
    /* XP2 assembly
    0x2437530: push   rbx
    0x2437531: mov    rbx,rdi
    0x2437534: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437539: mov    rdi,rbx
    0x243753c: pop    rbx
    0x243753d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2437530);
}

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

} // namespace c6::player_effects

namespace c6::player_effects {

// XP2 pending 0x234a0c0
const char * AdjustDistrictAirSlots::GetTypeName() {
    /* XP2 assembly
    0x234a0c0: lea    rax,[rip+0xb4d7db]        # 2e978a2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2172>
    0x234a0c7: ret
    */
    ::xp2::unimplemented(0x234a0c0);
}

// XP2 pending 0x234a0d0
void AdjustDistrictAirSlots::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234a0d0: ret
    */
    ::xp2::unimplemented(0x234a0d0);
}

// XP2 pending 0x2431860
void AdjustDistrictAirSlots::Destruct() {
    /* XP2 assembly
    0x2431860: push   rbx
    0x2431861: mov    rbx,rdi
    0x2431864: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431869: mov    rdi,rbx
    0x243186c: pop    rbx
    0x243186d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2431860);
}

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

} // namespace c6::player_effects

namespace c6::player_effects {

// XP2 pending 0x234c170
const char * AdjustFeaturePrereq::GetTypeName() {
    /* XP2 assembly
    0x234c170: lea    rax,[rip+0xb4ba21]        # 2e97b98 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2468>
    0x234c177: ret
    */
    ::xp2::unimplemented(0x234c170);
}

// XP2 pending 0x234c180
void AdjustFeaturePrereq::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234c180: ret
    */
    ::xp2::unimplemented(0x234c180);
}

// XP2 pending 0x2431c30
void AdjustFeaturePrereq::Destruct() {
    /* XP2 assembly
    0x2431c30: push   rbx
    0x2431c31: mov    rbx,rdi
    0x2431c34: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431c39: mov    rdi,rbx
    0x2431c3c: pop    rbx
    0x2431c3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2431c30);
}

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

} // namespace c6::player_effects

namespace c6::player_effects {

// XP2 pending 0x234e4e0
const char * AdjustPlayerEmbarkUnitPass::GetTypeName() {
    /* XP2 assembly
    0x234e4e0: lea    rax,[rip+0xb49a2a]        # 2e97f11 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x27e1>
    0x234e4e7: ret
    */
    ::xp2::unimplemented(0x234e4e0);
}

// XP2 pending 0x234e4f0
void AdjustPlayerEmbarkUnitPass::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234e4f0: ret
    */
    ::xp2::unimplemented(0x234e4f0);
}

// XP2 pending 0x2432020
void AdjustPlayerEmbarkUnitPass::Destruct() {
    /* XP2 assembly
    0x2432020: push   rbx
    0x2432021: mov    rbx,rdi
    0x2432024: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432029: mov    rdi,rbx
    0x243202c: pop    rbx
    0x243202d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2432020);
}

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

} // namespace c6::player_effects

namespace c6::player_effects {

// XP2 pending 0x23d4220
const char * AdjustPlayerRandomEventsAvoided::GetTypeName() {
    /* XP2 assembly
    0x23d4220: lea    rax,[rip+0xacf06b]        # 2ea3292 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdb62>
    0x23d4227: ret
    */
    ::xp2::unimplemented(0x23d4220);
}

// XP2 pending 0x23d4230
void AdjustPlayerRandomEventsAvoided::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d4230: ret
    */
    ::xp2::unimplemented(0x23d4230);
}

// XP2 pending 0x2437f40
void AdjustPlayerRandomEventsAvoided::Destruct() {
    /* XP2 assembly
    0x2437f40: push   rbx
    0x2437f41: mov    rbx,rdi
    0x2437f44: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437f49: mov    rdi,rbx
    0x2437f4c: pop    rbx
    0x2437f4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2437f40);
}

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

} // namespace c6::player_effects

namespace c6::player_effects {

// XP2 pending 0x23d53f0
const char * AdjustPlayerTerrainWorkImpassableModifier::GetTypeName() {
    /* XP2 assembly
    0x23d53f0: lea    rax,[rip+0xace15f]        # 2ea3556 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xde26>
    0x23d53f7: ret
    */
    ::xp2::unimplemented(0x23d53f0);
}

// XP2 pending 0x23d5400
void AdjustPlayerTerrainWorkImpassableModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d5400: ret
    */
    ::xp2::unimplemented(0x23d5400);
}

// XP2 pending 0x24380c0
void AdjustPlayerTerrainWorkImpassableModifier::Destruct() {
    /* XP2 assembly
    0x24380c0: push   rbx
    0x24380c1: mov    rbx,rdi
    0x24380c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24380c9: mov    rdi,rbx
    0x24380cc: pop    rbx
    0x24380cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x24380c0);
}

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

} // namespace c6::player_effects

namespace c6::player_effects {

// XP2 pending 0x23d62b0
const char * AdjustRandomEventModifiedDamageOpposingPlayer::GetTypeName() {
    /* XP2 assembly
    0x23d62b0: lea    rax,[rip+0xacd57a]        # 2ea3831 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe101>
    0x23d62b7: ret
    */
    ::xp2::unimplemented(0x23d62b0);
}

// XP2 pending 0x23d62c0
void AdjustRandomEventModifiedDamageOpposingPlayer::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d62c0: ret
    */
    ::xp2::unimplemented(0x23d62c0);
}

// XP2 pending 0x2438200
void AdjustRandomEventModifiedDamageOpposingPlayer::Destruct() {
    /* XP2 assembly
    0x2438200: push   rbx
    0x2438201: mov    rbx,rdi
    0x2438204: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438209: mov    rdi,rbx
    0x243820c: pop    rbx
    0x243820d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2438200);
}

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

} // namespace c6::player_effects

namespace c6::player_effects {

// XP2 pending 0x23d63d0
const char * AdjustRandomEventNoUnitDamage::GetTypeName() {
    /* XP2 assembly
    0x23d63d0: lea    rax,[rip+0xacd495]        # 2ea386c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe13c>
    0x23d63d7: ret
    */
    ::xp2::unimplemented(0x23d63d0);
}

// XP2 pending 0x23d63e0
void AdjustRandomEventNoUnitDamage::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d63e0: ret
    */
    ::xp2::unimplemented(0x23d63e0);
}

// XP2 pending 0x2438220
void AdjustRandomEventNoUnitDamage::Destruct() {
    /* XP2 assembly
    0x2438220: push   rbx
    0x2438221: mov    rbx,rdi
    0x2438224: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438229: mov    rdi,rbx
    0x243822c: pop    rbx
    0x243822d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2438220);
}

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

} // namespace c6::player_effects

namespace c6::player_effects {

// XP2 pending 0x23d98e0
const char * CityRecommissionReactor::GetTypeName() {
    /* XP2 assembly
    0x23d98e0: lea    rax,[rip+0xa39e7e]        # 2e13765 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1cb5>
    0x23d98e7: ret
    */
    ::xp2::unimplemented(0x23d98e0);
}

// XP2 pending 0x23d98f0
void CityRecommissionReactor::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d98f0: ret
    */
    ::xp2::unimplemented(0x23d98f0);
}

// XP2 pending 0x2438850
void CityRecommissionReactor::Destruct() {
    /* XP2 assembly
    0x2438850: push   rbx
    0x2438851: mov    rbx,rdi
    0x2438854: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438859: mov    rdi,rbx
    0x243885c: pop    rbx
    0x243885d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2438850);
}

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

} // namespace c6::player_effects

namespace c6::player_effects {

// XP2 pending 0x23699e0
const char * GrantAirSlots::GetTypeName() {
    /* XP2 assembly
    0x23699e0: lea    rax,[rip+0xb313ea]        # 2e9add1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x56a1>
    0x23699e7: ret
    */
    ::xp2::unimplemented(0x23699e0);
}

// XP2 pending 0x23699f0
void GrantAirSlots::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23699f0: ret
    */
    ::xp2::unimplemented(0x23699f0);
}

// XP2 pending 0x2434350
void GrantAirSlots::Destruct() {
    /* XP2 assembly
    0x2434350: push   rbx
    0x2434351: mov    rbx,rdi
    0x2434354: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434359: mov    rdi,rbx
    0x243435c: pop    rbx
    0x243435d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2434350);
}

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

} // namespace c6::player_effects

namespace c6::player_effects {

// XP2 pending 0x236fe90
const char * PlayerAdjustFeatureRequiredForSpecialtyDistricts::GetTypeName() {
    /* XP2 assembly
    0x236fe90: lea    rax,[rip+0xb2b6bd]        # 2e9b554 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5e24>
    0x236fe97: ret
    */
    ::xp2::unimplemented(0x236fe90);
}

// XP2 pending 0x236fea0
void PlayerAdjustFeatureRequiredForSpecialtyDistricts::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236fea0: push   rax
    0x236fea1: lea    rsi,[rip+0xc10e99]        # 2f80d41 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x581>
    0x236fea8: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236fead: lea    rsi,[rip+0xb28829]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x236feb4: mov    rdi,rax
    0x236feb7: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236febc: lea    rsi,[rip+0xb2993f]        # 2e99802 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x40d2>
    0x236fec3: mov    rdi,rax
    0x236fec6: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x236fecb: mov    rdi,rax
    0x236fece: pop    rax
    0x236fecf: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    ::xp2::unimplemented(0x236fea0);
}

// XP2 pending 0x2434ba0
void PlayerAdjustFeatureRequiredForSpecialtyDistricts::Destruct() {
    /* XP2 assembly
    0x2434ba0: push   rbx
    0x2434ba1: mov    rbx,rdi
    0x2434ba4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434ba9: mov    rdi,rbx
    0x2434bac: pop    rbx
    0x2434bad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2434ba0);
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

} // namespace c6::player_effects

namespace c6::player_effects {

// XP2 pending 0x23700e0
const char * PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity::GetTypeName() {
    /* XP2 assembly
    0x23700e0: lea    rax,[rip+0xb2b53f]        # 2e9b626 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5ef6>
    0x23700e7: ret
    */
    ::xp2::unimplemented(0x23700e0);
}

// XP2 pending 0x23700f0
void PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23700f0: ret
    */
    ::xp2::unimplemented(0x23700f0);
}

// XP2 pending 0x2434c00
void PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity::Destruct() {
    /* XP2 assembly
    0x2434c00: push   rbx
    0x2434c01: mov    rbx,rdi
    0x2434c04: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434c09: mov    rdi,rbx
    0x2434c0c: pop    rbx
    0x2434c0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2434c00);
}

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

} // namespace c6::player_effects
