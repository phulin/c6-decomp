#include "c6/district_placement.hpp"
#include "c6/player_events.hpp"

#include "c6/builder_operations.hpp"
#include "c6/great_people.hpp"
#include "c6/training.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6 {
namespace {
using Id = std::int32_t;
using Hash = std::uint32_t;
using district_placement::World;

Id add(Id value, Id delta) {
    return static_cast<Id>(static_cast<Hash>(value) + delta);
}

void grant_unit(World& world, found_city::Record& city, const DistrictWork& district,
                const initialization::GrantPlayer& player, Hash unit) {
    const auto person_class = world.GreatPersonClassTypeForUnitHash(unit);
    if (person_class != -1) {
        if (world.award_person) world.award_person(city.GetOwner(), person_class);
        else if (world.people) world.people->AwardFreePersonByClass(city.GetOwner(), person_class);
        else throw std::logic_error("missing Great Person grant manager");
        return;
    }
    auto& grants = world.terrain.builder.game.grants;
    const auto* def = grants.FindUnitDefinition(unit);
    if (!def) return;
    const auto type = player.GetBuildUnit(static_cast<Id>(def - grants.types.data()));
    auto location = district.GetLocation(world.terrain.builder.yields.map);
    const auto layer = grants.types.at(type).layer;
    for (const auto& key : grants.occupants.GetUnits(location, layer)) {
        auto found = grants.players.find(key.owner);
        if (found == grants.players.end()) continue;
        const auto* resident = found->second.FindByID(key.id);
        if (!resident || !grants.AreTheSameType(type, resident->GetType())) continue;
        if (const auto* p = grants.FindAlternateLocation(*resident, location, 1, false))
            location = p->location;
        break;
    }
    const auto& effects = city.queue.effects;
    if (world.create_unit) world.create_unit(city, type, location);
    else if (effects.units && effects.units->creation)
        effects.units->creation->CreateUnit(effects.units, effects.districts, type, location, 0, false);
    else throw std::logic_error("missing district unit creation manager");
}
} // namespace

// Linux XP2 RVA 0x291d4b0
district_placement::Placed::Placed(const plot_yield::Rules& rules, const Plot& p, std::size_t classes)
    : state{-1}, work{state, -1}, yields{rules, state, p} {
    state.instance = &work;
    work.yields = &yields;
    work.defenses = &defenses;
    work.combat = &damage;
    work.Initialize(yields.changes.values.size(), classes);
}

// Linux XP2 RVA 0x291cb30
void DistrictCombat::Initialize(DistrictWork* district) {
    parent = district;
}

// Linux XP2 RVA 0x291e020
void DistrictWork::Initialize(std::size_t yield_count, std::size_t person_classes) {
    id = UINT32_MAX;
    location = PlotCoord::Default();
    plot = -1;
    city_id = UINT32_MAX;
    state.type = -1;
    tourism = extra_range = regional_entertainment = entertainment = 0;
    if (combat) {
        combat->id = id;
        combat->garrison_damage = 0;
        combat->outer_damage = 0;
        combat->last_turn_damaged = -100;
    }
    if (defenses) defenses->attacks_remaining = 0;
    cost = 0;
    state.complete = false;
    if (yields) {
        yields->changes = {std::vector<Id>(yield_count)};
        yields->base_changes = {std::vector<Id>(yield_count)};
        yields->adjacency_percent = {std::vector<Id>(yield_count)};
        yields->mirrors.clear();
        // The appeal rows and the separate deletion flag survive reinitialization.
    }
    regional_yields.assign(yield_count, 0);
    tourism_modifiers.assign(yield_count, 0);
    person_points_q8.assign(person_classes, 0);
    person_multiplier = person_adjuster = 0;
    air_slots_modifier = espionage_defense = 0;
    if (combat) {
        combat->besieged = false;
        combat->city_center = false;
    }
    SetPillaged(false);
    if (defenses) defenses->Initialize(this);
}

// Linux XP2 RVA 0x21a36c0
Hash DistrictWork::GetID() const { return id; }

// Linux XP2 RVA 0x291e730
Hash DistrictWork::GetCityID() const { return city_id; }

// Linux XP2 RVA 0x2920ae0
void DistrictWork::SetCityID(Hash value) { city_id = value; }

// Linux XP2 RVA 0x2920ab0
void DistrictWork::SetCity(const found_city::Record& city) { city_id = city.GetID(); }

// Linux XP2 RVA 0x2ae3f10
void DistrictWork::SetLocation(const Map& map, Id x, Id y) {
    location = PlotCoord{x, y};
    const auto* p = map.GetPlot(*location);
    plot = p ? p->index : -1;
}

// Linux XP2 RVA 0x2c9f260
Id DistrictWork::GetX(const Map& map) const { return GetLocation(map).x; }

// Linux XP2 RVA 0x2c9f270
Id DistrictWork::GetY(const Map& map) const { return GetLocation(map).y; }

// Linux XP2 RVA 0x2ae3f40
void DistrictWork::SetType(Id type) { state.type = type; }

// Linux XP2 RVA 0x291e670
Id DistrictWork::GetOwner(const plot_yield::Rules& rules) const {
    const auto* p = GetPlot(rules.map);
    if (!p) throw std::logic_error("district owner requires a placed district");
    return rules.plots.at(p->index).owner;
}

// Linux XP2 RVA 0x291d3b0
NotificationTarget DistrictWork::GetComponentID(const plot_yield::Rules& rules) const {
    return {static_cast<std::int16_t>(GetOwner(rules)), 3, id};
}

// Linux XP2 RVA 0x291e6a0
bool DistrictWork::IsCityCenter(const World& world) const {
    const auto* city = GetCity(world);
    return city && GetLocation(world.terrain.builder.yields.map) == city->GetLocation();
}

// Linux XP2 RVA 0x291f5c0
const ZoningDefinition* DistrictWork::GetDefinition(std::span<const ZoningDefinition> definitions) const {
    const auto type = static_cast<Hash>(state.type);
    return type < definitions.size() && definitions[type].present ? &definitions[type] : nullptr;
}

// Linux XP2 RVA 0x291eb30
Hash DistrictWork::GetTypeHash(std::span<const ZoningDefinition> definitions) const {
    const auto* definition = GetDefinition(definitions);
    return definition ? definition->hash : 0;
}

// Linux XP2 RVA 0x28602a0
DistrictCombat* DistrictWork::GetCombat() { return defenses; }

// Linux XP2 RVA 0x2ba6af0
const std::map<Hash, Hash>* initialization::GrantPlayer::GetAddOnDistrictFounding(
    Hash district, Hash* matched, std::optional<Hash> replaces) const {
    auto it = on_district.find(district);
    if (it == on_district.end() && replaces) it = on_district.find(*replaces);
    if (matched) *matched = it == on_district.end() ? UINT32_MAX : it->first;
    return it == on_district.end() ? nullptr : &it->second;
}

// Linux XP2 RVA 0x29d2450
Id district_placement::World::GreatPersonClassTypeForUnitHash(Hash unit) const {
    const auto it = std::ranges::find(person_unit_hashes, unit);
    return it == person_unit_hashes.end() ? -1 : static_cast<Id>(it - person_unit_hashes.begin());
}

// Linux XP2 RVA 0x291f660
bool district_placement::IsDefensible(const DistrictWork& district) {
    const auto& combat = *district.combat;
    return combat.city_center ||
        (combat.garrison_max > 0 && district.IsComplete() && !district.IsPillaged());
}

// Linux XP2 RVA 0x291e780
void DistrictWork::SetComplete(bool complete, bool notify, World* game) {
    state.complete = complete;
    if (state.instance) state.defensible = district_placement::IsDefensible(*this);
    if (!complete || !game || !GetCity(*game)) return;
    auto& builder = game->terrain.builder;
    const Id owner = GetOwner(builder.yields);
    auto& player = builder.game.grants.State(owner);
    auto& city = *EditCity(*game);
    if (game->player_completed) game->player_completed(owner, GetType(), city.GetID());
    builder.game.grants.game.GetSignals().district_constructed.Emit(this, notify);
    if (game->game_completed) game->game_completed(*this, notify);

    const auto* def = GetDefinition(game->definitions);
    if (!def) throw std::logic_error("completed district requires a definition");
    Hash matched = def->hash;
    const auto* awards = player.GetAddOnDistrictFounding(def->hash, &matched, def->replaces_hash);
    if (!awards) return;
    const auto grant = [&](Hash unit) {
        if (!awards->at(unit)) return;
        grant_unit(*game, city, *this, player, unit);
        // A missing unit definition or a failed grant still consumes one count.
        player.ChangeAddOnDistrictFounding(matched, unit, -1);
    };
    if (game->grant_order) {
        for (Hash unit : game->grant_order(owner, matched)) grant(unit);
    } else {
        for (const auto& row : *awards) grant(row.first);
    }
}

// Linux XP2 RVA 0x28b9400
void district_placement::World::SetComplete(DistrictWork* district, bool complete, bool notify) {
    if (!district) return;
    district->SetComplete(complete, notify, this);
    if (!routes) return;
    const auto& rules = terrain.builder.yields;
    const auto* p = district->GetPlot(rules.map);
    const Id owner = district->GetOwner(rules);
    const Id route = routes->GetBestRouteToBuild(p, owner, -1);
    if (route != -1 && routes->CanHaveRoute(p, route)) routes->SetRouteType(p, route, owner);
}

// Linux XP2 RVA 0x2420cc0
void DistrictWork::ChangeAirSlotsModifier(Id delta) {
    air_slots_modifier = add(air_slots_modifier, delta);
}

// Linux XP2 RVA 0x2420e80
void DistrictWork::ChangeWithinOneHexEspionageDefenseBonus(Id delta) {
    espionage_defense = add(espionage_defense, delta);
}

// Linux XP2 RVA 0x2bea3d0
Id DistrictWork::GetWithinOneHexEspionageDefenseBonus() const { return espionage_defense; }

// Linux XP2 RVA 0x2420d50
void DistrictWork::ChangeExtraEntertainment(Id delta) {
    entertainment = add(entertainment, delta);
}

// Linux XP2 RVA 0x2420d80
void DistrictWork::ChangeExtraRegionalEntertainment(Id delta) {
    regional_entertainment = add(regional_entertainment, delta);
}

// Linux XP2 RVA 0x2420db0
void DistrictWork::ChangeExtraRegionalRange(Id delta) { extra_range = add(extra_range, delta); }

// Linux XP2 RVA 0x288c750
Id DistrictWork::GetExtraRegionalRange() const { return extra_range; }

// Linux XP2 RVA 0x288c760
Id DistrictWork::GetExtraRegionalEntertainment() const { return regional_entertainment; }

// Linux XP2 RVA 0x288c770
Id DistrictWork::GetExtraEntertainment() const { return entertainment; }

// Linux XP2 RVA 0x291f3c0
void DistrictWork::SetExtraRegionalYield(Id yield, Id amount) {
    if (static_cast<Hash>(yield) < regional_yields.size()) regional_yields[yield] = amount;
}

// Linux XP2 RVA 0x291f400
void DistrictWork::ChangeExtraRegionalYield(Id yield, Id delta) {
    if (static_cast<Hash>(yield) < regional_yields.size())
        regional_yields[yield] = add(regional_yields[yield], delta);
}

// Linux XP2 RVA 0x291f440
Id DistrictWork::GetExtraRegionalYield(Id yield) const {
    return static_cast<Hash>(yield) < regional_yields.size() ? regional_yields[yield] : 0;
}
} // namespace c6

#if 0 // XP2 scaffold
// GameCore::District::AdjacencyBonusMirror
// XP2 pending 0x291d3f0
AutoVariableString GameCore::District::AdjacencyBonusMirror::toString() const {
    /* XP2 assembly
    0x291d3f0: push   r14
    0x291d3f2: push   rbx
    0x291d3f3: push   rax
    0x291d3f4: mov    rbx,rsi
    0x291d3f7: mov    r14,rdi
    0x291d3fa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x291d3ff: mov    esi,0x100
    0x291d404: mov    rdi,r14
    0x291d407: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x291d40c: mov    edx,DWORD PTR [rbx]
    0x291d40e: mov    ecx,DWORD PTR [rbx+0x4]
    0x291d411: mov    r8d,DWORD PTR [rbx+0x8]
    0x291d415: lea    rsi,[rip+0x6136f0]        # 2f30b0c <Serialization::CurrentVersion+0x4>
    0x291d41c: xor    eax,eax
    0x291d41e: mov    rdi,r14
    0x291d421: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x291d426: mov    rax,r14
    0x291d429: add    rsp,0x8
    0x291d42d: pop    rbx
    0x291d42e: pop    r14
    0x291d430: ret
    0x291d431: mov    rbx,rax
    0x291d434: mov    rdi,r14
    0x291d437: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x291d43c: mov    rdi,rbx
    0x291d43f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x291d3f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::District::AppealYieldChange
// XP2 pending 0x291d450
AutoVariableString GameCore::District::AppealYieldChange::toString() const {
    /* XP2 assembly
    0x291d450: push   r14
    0x291d452: push   rbx
    0x291d453: push   rax
    0x291d454: mov    rbx,rsi
    0x291d457: mov    r14,rdi
    0x291d45a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x291d45f: mov    esi,0x100
    0x291d464: mov    rdi,r14
    0x291d467: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x291d46c: mov    edx,DWORD PTR [rbx]
    0x291d46e: mov    ecx,DWORD PTR [rbx+0x4]
    0x291d471: mov    r8d,DWORD PTR [rbx+0x8]
    0x291d475: lea    rsi,[rip+0x6136cb]        # 2f30b47 <Serialization::CurrentVersion+0x3f>
    0x291d47c: xor    eax,eax
    0x291d47e: mov    rdi,r14
    0x291d481: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x291d486: mov    rax,r14
    0x291d489: add    rsp,0x8
    0x291d48d: pop    rbx
    0x291d48e: pop    r14
    0x291d490: ret
    0x291d491: mov    rbx,rax
    0x291d494: mov    rdi,r14
    0x291d497: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x291d49c: mov    rdi,rbx
    0x291d49f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x291d450";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::District::Instance
// XP2 pending 0x291e300
GameCore::District::Instance::~Instance() {
    /* XP2 assembly
    0x291e300: push   r14
    0x291e302: push   rbx
    0x291e303: push   rax
    0x291e304: mov    rbx,rdi
    0x291e307: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x291e30c: mov    rdi,rax
    0x291e30f: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x291e314: test   rax,rax
    0x291e317: je     291e337
    0x291e319: mov    rdi,rsp
    0x291e31c: mov    rsi,rax
    0x291e31f: call   1f891f0 <GameEffects::Validation::Validation(GameEffects::Instance&)@plt>
    0x291e324: mov    rdi,rsp
    0x291e327: mov    rsi,rbx
    0x291e32a: call   1f93210 <GameEffects::Validation::Check_NoDistrictReferences(GameCore::District::Instance*)@plt>
    0x291e32f: mov    rdi,rsp
    0x291e332: call   1e52f60 <GameEffects::Validation::~Validation()@plt>
    0x291e337: lea    rdi,[rbx+0x468]
    0x291e33e: call   1eee100 <GameCore::District::Combat::~Combat()@plt>
    0x291e343: lea    rdi,[rbx+0x450]
    0x291e34a: call   1e2eb10 <FAutoVariable<bool, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e34f: lea    rdi,[rbx+0x438]
    0x291e356: call   1e2eb10 <FAutoVariable<bool, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e35b: lea    rdi,[rbx+0x420]
    0x291e362: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e367: lea    rdi,[rbx+0x408]
    0x291e36e: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e373: lea    rdi,[rbx+0x3f0]
    0x291e37a: call   1e2eb10 <FAutoVariable<bool, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e37f: lea    rdi,[rbx+0x3d8]
    0x291e386: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e38b: lea    rdi,[rbx+0x370]
    0x291e392: call   1f4bb20 <FAutoVariable<Data::TypedVariantMap, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e397: lea    rdi,[rbx+0x358]
    0x291e39e: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e3a3: lea    rdi,[rbx+0x340]
    0x291e3aa: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e3af: lea    rdi,[rbx+0x328]
    0x291e3b6: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e3bb: lea    rdi,[rbx+0x310]
    0x291e3c2: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e3c7: lea    rdi,[rbx+0x2e0]
    0x291e3ce: call   1dff220 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e3d3: lea    rdi,[rbx+0x2b0]
    0x291e3da: call   1dff220 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e3df: lea    rdi,[rbx+0x298]
    0x291e3e6: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e3eb: lea    rdi,[rbx+0x280]
    0x291e3f2: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e3f7: lea    rdi,[rbx+0x268]
    0x291e3fe: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e403: lea    rdi,[rbx+0x250]
    0x291e40a: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e40f: lea    rdi,[rbx+0x238]
    0x291e416: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e41b: lea    rdi,[rbx+0x220]
    0x291e422: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e427: lea    rdi,[rbx+0x1f0]
    0x291e42e: call   1e13230 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e433: lea    rdi,[rbx+0x1c0]
    0x291e43a: call   1f023c0 <FAutoVariable<eastl::vector<GameCore::District::AppealYieldChange, eastl::allocator>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e43f: lea    rdi,[rbx+0x190]
    0x291e446: call   1eb05b0 <FAutoVariable<eastl::vector<GameCore::District::AdjacencyBonusMirror, eastl::allocator>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e44b: lea    rdi,[rbx+0x160]
    0x291e452: call   1dff220 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e457: lea    rdi,[rbx+0x130]
    0x291e45e: call   1dff220 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e463: lea    rdi,[rbx+0x100]
    0x291e46a: call   1dff220 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e46f: lea    rdi,[rbx+0xe8]
    0x291e476: call   1f8f960 <FAutoVariable<GameCore::DistrictTypes, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e47b: lea    rdi,[rbx+0xd0]
    0x291e482: call   1e03c00 <FAutoVariable<unsigned int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e487: lea    rdi,[rbx+0xb8]
    0x291e48e: call   1fa8de0 <FAutoVariable<GameCore::PlotCoord, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e493: lea    rdi,[rbx+0x98]
    0x291e49a: call   1e03c00 <FAutoVariable<unsigned int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e49f: mov    rdi,rbx
    0x291e4a2: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x291e4a7: add    rsp,0x8
    0x291e4ab: pop    rbx
    0x291e4ac: pop    r14
    0x291e4ae: ret
    0x291e4af: mov    r14,rax
    0x291e4b2: mov    rdi,rsp
    0x291e4b5: call   1e52f60 <GameEffects::Validation::~Validation()@plt>
    0x291e4ba: jmp    291e4c1
    0x291e4bc: jmp    291e4be
    0x291e4be: mov    r14,rax
    0x291e4c1: lea    rdi,[rbx+0x468]
    0x291e4c8: call   1eee100 <GameCore::District::Combat::~Combat()@plt>
    0x291e4cd: lea    rdi,[rbx+0x450]
    0x291e4d4: call   1e2eb10 <FAutoVariable<bool, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e4d9: lea    rdi,[rbx+0x438]
    0x291e4e0: call   1e2eb10 <FAutoVariable<bool, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e4e5: lea    rdi,[rbx+0x420]
    0x291e4ec: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e4f1: lea    rdi,[rbx+0x408]
    0x291e4f8: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e4fd: lea    rdi,[rbx+0x3f0]
    0x291e504: call   1e2eb10 <FAutoVariable<bool, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e509: lea    rdi,[rbx+0x3d8]
    0x291e510: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e515: lea    rdi,[rbx+0x370]
    0x291e51c: call   1f4bb20 <FAutoVariable<Data::TypedVariantMap, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e521: lea    rdi,[rbx+0x358]
    0x291e528: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e52d: lea    rdi,[rbx+0x340]
    0x291e534: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e539: lea    rdi,[rbx+0x328]
    0x291e540: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e545: lea    rdi,[rbx+0x310]
    0x291e54c: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e551: lea    rdi,[rbx+0x2e0]
    0x291e558: call   1dff220 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e55d: lea    rdi,[rbx+0x2b0]
    0x291e564: call   1dff220 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e569: lea    rdi,[rbx+0x298]
    0x291e570: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e575: lea    rdi,[rbx+0x280]
    0x291e57c: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e581: lea    rdi,[rbx+0x268]
    0x291e588: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e58d: lea    rdi,[rbx+0x250]
    0x291e594: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e599: lea    rdi,[rbx+0x238]
    0x291e5a0: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e5a5: lea    rdi,[rbx+0x220]
    0x291e5ac: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e5b1: lea    rdi,[rbx+0x1f0]
    0x291e5b8: call   1e13230 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e5bd: lea    rdi,[rbx+0x1c0]
    0x291e5c4: call   1f023c0 <FAutoVariable<eastl::vector<GameCore::District::AppealYieldChange, eastl::allocator>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e5c9: lea    rdi,[rbx+0x190]
    0x291e5d0: call   1eb05b0 <FAutoVariable<eastl::vector<GameCore::District::AdjacencyBonusMirror, eastl::allocator>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e5d5: lea    rdi,[rbx+0x160]
    0x291e5dc: call   1dff220 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e5e1: lea    rdi,[rbx+0x130]
    0x291e5e8: call   1dff220 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e5ed: lea    rdi,[rbx+0x100]
    0x291e5f4: call   1dff220 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e5f9: lea    rdi,[rbx+0xe8]
    0x291e600: call   1f8f960 <FAutoVariable<GameCore::DistrictTypes, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e605: lea    rdi,[rbx+0xd0]
    0x291e60c: call   1e03c00 <FAutoVariable<unsigned int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e611: lea    rdi,[rbx+0xb8]
    0x291e618: call   1fa8de0 <FAutoVariable<GameCore::PlotCoord, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e61d: lea    rdi,[rbx+0x98]
    0x291e624: call   1e03c00 <FAutoVariable<unsigned int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e629: mov    rdi,rbx
    0x291e62c: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x291e631: mov    rdi,r14
    0x291e634: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x291e300";
}
// XP2 pending 0x291e680
bool GameCore::District::Instance::IsBarbarian() const {
    /* XP2 assembly
    0x291e680: push   rax
    0x291e681: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x291e686: mov    edi,eax
    0x291e688: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x291e68d: mov    rdi,rax
    0x291e690: pop    rax
    0x291e691: jmp    1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    */
    throw "TODO: reconstruct 0x291e680";
}
// XP2 pending 0x291f2d0
void GameCore::District::Instance::SetGreatPersonPointChange(GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint xValue) {
    /* XP2 assembly
    0x291f2d0: push   rbp
    0x291f2d1: push   r14
    0x291f2d3: push   rbx
    0x291f2d4: mov    r14,rdx
    0x291f2d7: mov    ebp,esi
    0x291f2d9: mov    rbx,rdi
    0x291f2dc: test   ebp,ebp
    0x291f2de: js     291f314
    0x291f2e0: lea    rdi,[rbx+0x200]
    0x291f2e7: call   1f9c750 <eastl::vector<FixedPointT<8u>, eastl::allocator>::size() const@plt>
    0x291f2ec: cmp    eax,ebp
    0x291f2ee: jle    291f314
    0x291f2f0: add    rbx,0x1f0
    0x291f2f7: mov    rdi,rbx
    0x291f2fa: call   1dfec00 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::District::Instance>::edit()@plt>
    0x291f2ff: mov    rdi,rax
    0x291f302: mov    esi,ebp
    0x291f304: call   1ef5f30 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator[](unsigned int)@plt>
    0x291f309: mov    rdi,rax
    0x291f30c: mov    rsi,r14
    0x291f30f: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x291f314: pop    rbx
    0x291f315: pop    r14
    0x291f317: pop    rbp
    0x291f318: ret
    */
    throw "TODO: reconstruct 0x291f2d0";
}
// XP2 pending 0x291f4e0
int GameCore::District::Instance::GetAllCalculatedTourismAdjacencyYieldModifier() const {
    /* XP2 assembly
    0x291f4e0: push   rbp
    0x291f4e1: push   r15
    0x291f4e3: push   r14
    0x291f4e5: push   rbx
    0x291f4e6: push   rax
    0x291f4e7: mov    rbx,rdi
    0x291f4ea: mov    r15,QWORD PTR [rip+0x11fc377]        # 3b1b868 <GameCore::NUM_YIELD_TYPES-0xec0a0>
    0x291f4f1: cmp    DWORD PTR [r15],0x0
    0x291f4f5: jle    291f525
    0x291f4f7: xor    ebp,ebp
    0x291f4f9: xor    r14d,r14d
    0x291f4fc: nop    DWORD PTR [rax+0x0]
    0x291f500: mov    rdi,rbx
    0x291f503: mov    esi,ebp
    0x291f505: call   1e26480 <GameCore::District::Instance::CalculateTourismAdjacencyYieldModifier(GameCore::YieldTypes) const@plt>
    0x291f50a: test   eax,eax
    0x291f50c: jle    291f51b
    0x291f50e: mov    rdi,rbx
    0x291f511: mov    esi,ebp
    0x291f513: call   1e26480 <GameCore::District::Instance::CalculateTourismAdjacencyYieldModifier(GameCore::YieldTypes) const@plt>
    0x291f518: add    r14d,eax
    0x291f51b: add    ebp,0x1
    0x291f51e: cmp    ebp,DWORD PTR [r15]
    0x291f521: jl     291f500
    0x291f523: jmp    291f528
    0x291f525: xor    r14d,r14d
    0x291f528: mov    eax,r14d
    0x291f52b: add    rsp,0x8
    0x291f52f: pop    rbx
    0x291f530: pop    r14
    0x291f532: pop    r15
    0x291f534: pop    rbp
    0x291f535: ret
    */
    throw "TODO: reconstruct 0x291f4e0";
}
// XP2 pending 0x29207a0
int GameCore::District::Instance::GetAirUnitCount() const {
    /* XP2 assembly
    0x29207a0: push   rbp
    0x29207a1: push   r15
    0x29207a3: push   r14
    0x29207a5: push   r12
    0x29207a7: push   rbx
    0x29207a8: sub    rsp,0x10
    0x29207ac: mov    r14,rdi
    0x29207af: call   1f1d1a0 <GameCore::ObjectPairing::Manager::GetInstance()@plt>
    0x29207b4: mov    rbx,rax
    0x29207b7: lea    rbp,[rsp+0x8]
    0x29207bc: mov    rdi,rbp
    0x29207bf: mov    rsi,r14
    0x29207c2: call   1eb1070 <GameCore::District::Instance::GetComponentID() const@plt>
    0x29207c7: mov    rdi,rbx
    0x29207ca: mov    rsi,rbp
    0x29207cd: call   1ef8d50 <GameCore::ObjectPairing::Manager::GetChildren(GameCore::Player::ComponentID const&) const@plt>
    0x29207d2: mov    r15,rax
    0x29207d5: mov    rdi,r15
    0x29207d8: call   1e28ea0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::begin() const@plt>
    0x29207dd: mov    rbx,rax
    0x29207e0: mov    rdi,r15
    0x29207e3: call   1fa32c0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::end() const@plt>
    0x29207e8: xor    r12d,r12d
    0x29207eb: cmp    rbx,rax
    0x29207ee: jne    2920811
    0x29207f0: jmp    2920864
    0x29207f2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2920800: add    rbx,0x8
    0x2920804: mov    rdi,r15
    0x2920807: call   1fa32c0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::end() const@plt>
    0x292080c: cmp    rbx,rax
    0x292080f: je     2920864
    0x2920811: mov    rdi,rbx
    0x2920814: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x2920819: cmp    eax,0x1
    0x292081c: jne    2920800
    0x292081e: mov    rdi,r14
    0x2920821: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x2920826: mov    edi,eax
    0x2920828: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x292082d: mov    rdi,rax
    0x2920830: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2920835: mov    rbp,rax
    0x2920838: mov    rdi,rbx
    0x292083b: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2920840: mov    rdi,rbp
    0x2920843: mov    esi,eax
    0x2920845: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x292084a: test   rax,rax
    0x292084d: je     2920800
    0x292084f: mov    rdi,rax
    0x2920852: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2920857: xor    ecx,ecx
    0x2920859: cmp    eax,0x1
    0x292085c: sete   cl
    0x292085f: add    r12d,ecx
    0x2920862: jmp    2920800
    0x2920864: mov    eax,r12d
    0x2920867: add    rsp,0x10
    0x292086b: pop    rbx
    0x292086c: pop    r12
    0x292086e: pop    r14
    0x2920870: pop    r15
    0x2920872: pop    rbp
    0x2920873: ret
    */
    throw "TODO: reconstruct 0x29207a0";
}
// XP2 pending 0x2920880
bool GameCore::District::Instance::GetAirUnits(GameCore::District::Instance::ComponentIDArray & kUnitList) const {
    /* XP2 assembly
    0x2920880: push   rbp
    0x2920881: push   r15
    0x2920883: push   r14
    0x2920885: push   r13
    0x2920887: push   r12
    0x2920889: push   rbx
    0x292088a: push   rax
    0x292088b: mov    r14,rsi
    0x292088e: mov    r15,rdi
    0x2920891: call   1f1d1a0 <GameCore::ObjectPairing::Manager::GetInstance()@plt>
    0x2920896: mov    rbx,rax
    0x2920899: mov    rbp,rsp
    0x292089c: mov    rdi,rbp
    0x292089f: mov    rsi,r15
    0x29208a2: call   1eb1070 <GameCore::District::Instance::GetComponentID() const@plt>
    0x29208a7: mov    rdi,rbx
    0x29208aa: mov    rsi,rbp
    0x29208ad: call   1ef8d50 <GameCore::ObjectPairing::Manager::GetChildren(GameCore::Player::ComponentID const&) const@plt>
    0x29208b2: mov    r12,rax
    0x29208b5: mov    rdi,r12
    0x29208b8: call   1e28ea0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::begin() const@plt>
    0x29208bd: mov    rbx,rax
    0x29208c0: mov    rdi,r12
    0x29208c3: call   1fa32c0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::end() const@plt>
    0x29208c8: cmp    rbx,rax
    0x29208cb: je     2920965
    0x29208d1: mov    r13,rsp
    0x29208d4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x29208e0: mov    rdi,rbx
    0x29208e3: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x29208e8: cmp    eax,0x1
    0x29208eb: jne    2920950
    0x29208ed: mov    rdi,r15
    0x29208f0: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x29208f5: mov    edi,eax
    0x29208f7: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x29208fc: mov    rdi,rax
    0x29208ff: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2920904: mov    rbp,rax
    0x2920907: mov    rdi,rbx
    0x292090a: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x292090f: mov    rdi,rbp
    0x2920912: mov    esi,eax
    0x2920914: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2920919: mov    rbp,rax
    0x292091c: test   rbp,rbp
    0x292091f: je     2920950
    0x2920921: mov    rdi,rbp
    0x2920924: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2920929: cmp    eax,0x1
    0x292092c: jne    2920950
    0x292092e: mov    rdi,r13
    0x2920931: mov    rsi,rbp
    0x2920934: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2920939: mov    rdi,r14
    0x292093c: mov    rsi,r13
    0x292093f: call   1e419d0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Player::ComponentID&&)@plt>
    0x2920944: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2920950: add    rbx,0x8
    0x2920954: mov    rdi,r12
    0x2920957: call   1fa32c0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::end() const@plt>
    0x292095c: cmp    rbx,rax
    0x292095f: jne    29208e0
    0x2920965: mov    rdi,r14
    0x2920968: call   1ea3d70 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x292096d: test   eax,eax
    0x292096f: setne  al
    0x2920972: add    rsp,0x8
    0x2920976: pop    rbx
    0x2920977: pop    r12
    0x2920979: pop    r13
    0x292097b: pop    r14
    0x292097d: pop    r15
    0x292097f: pop    rbp
    0x2920980: ret
    */
    throw "TODO: reconstruct 0x2920880";
}
// XP2 pending 0x2920990
bool GameCore::District::Instance::RestoreVisualState() {
    /* XP2 assembly
    0x2920990: push   rbp
    0x2920991: push   r14
    0x2920993: push   rbx
    0x2920994: sub    rsp,0x10
    0x2920998: mov    rbx,rdi
    0x292099b: call   1fb8ee8 <GameCore::District::Instance::IsComplete() const@plt>
    0x29209a0: mov    ebp,0x64
    0x29209a5: test   al,al
    0x29209a7: jne    29209d0
    0x29209a9: mov    rdi,rbx
    0x29209ac: call   1e8ff30 <GameCore::District::Instance::GetCity() const@plt>
    0x29209b1: mov    rdi,rax
    0x29209b4: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x29209b9: mov    rbp,rax
    0x29209bc: mov    rdi,rbx
    0x29209bf: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x29209c4: mov    rdi,rbp
    0x29209c7: mov    esi,eax
    0x29209c9: call   1f8a160 <GameCore::City::BuildQueue::GetPercentComplete(GameCore::DistrictTypes) const@plt>
    0x29209ce: mov    ebp,eax
    0x29209d0: mov    rdi,rsp
    0x29209d3: mov    esi,0xc3183902
    0x29209d8: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x29209dd: lea    r14,[rsp+0x8]
    0x29209e2: mov    rdi,r14
    0x29209e5: mov    rsi,rbx
    0x29209e8: call   1eb1070 <GameCore::District::Instance::GetComponentID() const@plt>
    0x29209ed: mov    rdi,rbx
    0x29209f0: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x29209f5: mov    rdi,QWORD PTR [rsp]
    0x29209f9: xor    r8d,r8d
    0x29209fc: mov    rsi,r14
    0x29209ff: mov    rdx,rax
    0x2920a02: mov    ecx,ebp
    0x2920a04: call   1f23160 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, int, int)@plt>
    0x2920a09: mov    rdi,rbx
    0x2920a0c: call   1f69450 <GameCore::District::Instance::RestoreVisibility()@plt>
    0x2920a11: mov    al,0x1
    0x2920a13: add    rsp,0x10
    0x2920a17: pop    rbx
    0x2920a18: pop    r14
    0x2920a1a: pop    rbp
    0x2920a1b: ret
    */
    throw "TODO: reconstruct 0x2920990";
}
// XP2 pending 0x2920a20
bool GameCore::District::Instance::RestoreVisibility() {
    /* XP2 assembly
    0x2920a20: push   rbp
    0x2920a21: push   r14
    0x2920a23: push   rbx
    0x2920a24: sub    rsp,0x10
    0x2920a28: mov    rbx,rdi
    0x2920a2b: call   1ef3910 <GameCore::Context::Globals::GetLocalPlayerVisibility()@plt>
    0x2920a30: mov    rbp,rax
    0x2920a33: mov    rdi,rbx
    0x2920a36: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x2920a3b: mov    rdi,rbp
    0x2920a3e: mov    rsi,rax
    0x2920a41: call   1e1bc70 <GameCore::Map::Player::Visibility::Instance::GetRevealedState(GameCore::PlotCoord const&) const@plt>
    0x2920a46: mov    ebp,eax
    0x2920a48: test   ebp,ebp
    0x2920a4a: je     2920a77
    0x2920a4c: mov    rdi,rsp
    0x2920a4f: mov    esi,0x28d6ebbe
    0x2920a54: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2920a59: lea    r14,[rsp+0x8]
    0x2920a5e: mov    rdi,r14
    0x2920a61: mov    rsi,rbx
    0x2920a64: call   1eb1070 <GameCore::District::Instance::GetComponentID() const@plt>
    0x2920a69: mov    rdi,QWORD PTR [rsp]
    0x2920a6d: mov    rsi,r14
    0x2920a70: mov    edx,ebp
    0x2920a72: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x2920a77: mov    al,0x1
    0x2920a79: add    rsp,0x10
    0x2920a7d: pop    rbx
    0x2920a7e: pop    r14
    0x2920a80: pop    rbp
    0x2920a81: ret
    */
    throw "TODO: reconstruct 0x2920a20";
}
// XP2 pending 0x2920a90
const char * GameCore::District::Instance::GetName() const {
    /* XP2 assembly
    0x2920a90: push   rax
    0x2920a91: call   1f017b0 <GameCore::District::Instance::GetDefinition() const@plt>
    0x2920a96: test   rax,rax
    0x2920a99: je     2920aa4
    0x2920a9b: mov    rdi,rax
    0x2920a9e: pop    rax
    0x2920a9f: jmp    1f635d0 <GameCore::Definition::District::GetName() const@plt>
    0x2920aa4: lea    rax,[rip+0x584844]        # 2ea52ef <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfbbf>
    0x2920aab: pop    rcx
    0x2920aac: ret
    */
    throw "TODO: reconstruct 0x2920a90";
}
// XP2 pending 0x28bcfc0
FAutoArchive & GameCore::District::Instance::GetAutoArchive() {
    /* XP2 assembly
    0x28bcfc0: mov    rax,rdi
    0x28bcfc3: ret
    */
    throw "TODO: reconstruct 0x28bcfc0";
}
// XP2 pending 0x2420e20
Data::TypedVariantMap & GameCore::District::Instance::EditDynamicProperties() {
    /* XP2 assembly
    0x2420e20: add    rdi,0x370
    0x2420e27: jmp    1ee0200 <FAutoVariable<Data::TypedVariantMap, GameCore::District::Instance>::edit()@plt>
    */
    throw "TODO: reconstruct 0x2420e20";
}
// XP2 pending 0x2cac010
const Data::TypedVariantMap & GameCore::District::Instance::GetDynamicProperties() const {
    /* XP2 assembly
    0x2cac010: lea    rax,[rdi+0x380]
    0x2cac017: ret
    */
    throw "TODO: reconstruct 0x2cac010";
}
#endif // XP2 scaffold
