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
    throw "TODO: reconstruct 0x291d3f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::District::AppealYieldChange
// XP2 pending 0x291d450
AutoVariableString GameCore::District::AppealYieldChange::toString() const {
    throw "TODO: reconstruct 0x291d450";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::District::Instance
// XP2 pending 0x291d4b0
GameCore::District::Instance::Instance() {
    throw "TODO: reconstruct 0x291d4b0";
}
// XP2 pending 0x291e300
GameCore::District::Instance::~Instance() {
    throw "TODO: reconstruct 0x291e300";
}
// XP2 pending 0x291e680
bool GameCore::District::Instance::IsBarbarian() const {
    throw "TODO: reconstruct 0x291e680";
}
// XP2 pending 0x291f2d0
void GameCore::District::Instance::SetGreatPersonPointChange(GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint xValue) {
    throw "TODO: reconstruct 0x291f2d0";
}
// XP2 pending 0x291f470
void GameCore::District::Instance::ChangeTourismAdjacencyYieldModifier(GameCore::YieldTypes eYield, int iDelta) {
    throw "TODO: reconstruct 0x291f470";
}
// XP2 pending 0x291f4e0
int GameCore::District::Instance::GetAllCalculatedTourismAdjacencyYieldModifier() const {
    throw "TODO: reconstruct 0x291f4e0";
}
// XP2 pending 0x29207a0
int GameCore::District::Instance::GetAirUnitCount() const {
    throw "TODO: reconstruct 0x29207a0";
}
// XP2 pending 0x2920880
bool GameCore::District::Instance::GetAirUnits(GameCore::District::Instance::ComponentIDArray & kUnitList) const {
    throw "TODO: reconstruct 0x2920880";
}
// XP2 pending 0x2920990
bool GameCore::District::Instance::RestoreVisualState() {
    throw "TODO: reconstruct 0x2920990";
}
// XP2 pending 0x2920a20
bool GameCore::District::Instance::RestoreVisibility() {
    throw "TODO: reconstruct 0x2920a20";
}
// XP2 pending 0x2920a90
const char * GameCore::District::Instance::GetName() const {
    throw "TODO: reconstruct 0x2920a90";
}
// XP2 pending 0x28bcfc0
FAutoArchive & GameCore::District::Instance::GetAutoArchive() {
    throw "TODO: reconstruct 0x28bcfc0";
}
// XP2 pending 0x2420e20
Data::TypedVariantMap & GameCore::District::Instance::EditDynamicProperties() {
    throw "TODO: reconstruct 0x2420e20";
}
// XP2 pending 0x2cac010
const Data::TypedVariantMap & GameCore::District::Instance::GetDynamicProperties() const {
    throw "TODO: reconstruct 0x2cac010";
}
#endif // XP2 scaffold
