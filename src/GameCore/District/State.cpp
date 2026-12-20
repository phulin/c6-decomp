#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Player/EventManager.hpp"

#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/City/Training.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation {
namespace {
using Id = std::int32_t;
using Hash = std::uint32_t;

Id add(Id value, Id delta) {
    return static_cast<Id>(static_cast<Hash>(value) + delta);
}

void grant_unit(DistrictConstruction::World& world, GameCore::City::Instance& city, const DistrictWork& district,
                const Initialization::GrantPlayer& player, Hash unit) {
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
        auto found = grants.players.find(int(key.GetOwner()));
        if (found == grants.players.end()) continue;
        const auto* resident = found->second.FindByID(key.GetID());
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
DistrictConstruction::Placed::Placed(const GameCore::Map::Improvement::Yields& rules, const Plot& p, std::size_t classes, World* world)
    : state{-1}, work{state, -1}, yields{rules, state, p, {}, {}, {}}, instance(work, world) {
    work.native = &instance;
    state.instance = &work;
    work.yields = &yields;
    work.defenses = &defenses;
    work.combat = &damage;
    // The native constructor registers all 29 fields before Initialize.
    // Interleave the placement's borrowed fields with the instance variables
    // in registration order. Their addresses stay fixed across slot reloads.
    auto& fields = instance.GetAutoArchive().variables;
    fields.reserve(29);
    fields.insert(fields.begin(), {{"m_id", &work.id}, {"m_kLocation", &work.location},
                                   {"m_iCityID", &work.city_id}, {"m_eDistrictType", &state.type}});
    fields.insert(fields.begin() + 8, {"m_aAppealYieldChanges", &yields.appeal});
    fields.insert(fields.begin() + 18, {{"m_iGarrisonDamage", &defenses.damage},
                                        {"m_iOuterDefensesDamage", &defenses.outer_damage},
                                        {"m_iLastTurnDamaged", &damage.last_turn_damaged},
                                        {"m_iRemainingAttacks", &defenses.attacks_remaining}});
    fields.insert(fields.begin() + 23, {{"m_iCost", &work.cost}, {"m_bIsComplete", &state.complete}});
    fields.insert(fields.end(), {{"m_bUnderSiege", &damage.besieged}, {"m_bPillaged", &state.pillaged}});
    work.Initialize(rules.defs.yields.empty() ? 6 : rules.defs.yields.size(), classes);
}

DistrictConstruction::Placed::~Placed() {
    // The damage view is destroyed before the instance.
    instance.GetAutoArchive().Close();
}

}

namespace GameCore::District {

void Instance::ResetYieldLists(std::size_t count) {
    m_aYieldAdjacencyMirrors.m_value.clear();
    for (auto* list : {&m_aYieldChanges.m_value, &m_aBaseYieldChanges.m_value,
                       &m_aYieldAdjacencyModifiers.m_value, &m_aExtraRegionalYields.m_value,
                       &m_aTourismAdjacencyYieldModifier.m_value}) {
        list->values.assign(count, 0);
        list->fallback = 0;
    }
}

// Linux XP2 RVA 0x291f3c0
void Instance::SetExtraRegionalYield(GameCore::YieldTypes yield, int amount) {
    if (m_aExtraRegionalYields.m_value.IsValidIndex(int(yield)))
        m_aExtraRegionalYields.edit()[int(yield)] = amount;
}

// Linux XP2 RVA 0x2420ec0
void Instance::ChangeYieldChange(GameCore::YieldTypes yield, int delta) {
    auto& value = m_aYieldChanges.edit()[int(yield)];
    value = Simulation::add(value, delta);
}

// Linux XP2 RVA 0x21d5870
int Instance::GetYieldChange(GameCore::YieldTypes yield) const {
    return m_aYieldChanges.m_value[int(yield)];
}

// Linux XP2 RVA 0x2420d10
void Instance::ChangeBaseYieldChange(GameCore::YieldTypes yield, int delta) {
    auto& value = m_aBaseYieldChanges.edit()[int(yield)];
    value = Simulation::add(value, delta);
}

// Linux XP2 RVA 0x21d5890
int Instance::GetBaseYieldChange(GameCore::YieldTypes yield) const {
    return m_aBaseYieldChanges.m_value[int(yield)];
}

// Linux XP2 RVA 0x2420f00
void Instance::ChangeAdjacencyYieldModifier(GameCore::YieldTypes yield, int delta) {
    auto& value = m_aYieldAdjacencyModifiers.edit()[int(yield)];
    value = Simulation::add(value, delta);
}

// Linux XP2 RVA 0x29218c0
int Instance::GetAdjacencyYieldModifier(GameCore::YieldTypes yield) const {
    return m_aYieldAdjacencyModifiers.m_value[int(yield)];
}

// Linux XP2 RVA 0x291f400
void Instance::ChangeExtraRegionalYield(GameCore::YieldTypes yield, int delta) {
    if (!m_aExtraRegionalYields.m_value.IsValidIndex(int(yield))) return;
    auto& value = m_aExtraRegionalYields.edit()[int(yield)];
    value = Simulation::add(value, delta);
}

// Linux XP2 RVA 0x291f440
int Instance::GetExtraRegionalYield(GameCore::YieldTypes yield) const {
    if (!m_aExtraRegionalYields.m_value.IsValidIndex(int(yield))) return 0;
    return m_aExtraRegionalYields.m_value[int(yield)];
}

// Linux XP2 RVA 0x291f470
void Instance::ChangeTourismAdjacencyYieldModifier(GameCore::YieldTypes yield, int delta) {
    if (!m_aTourismAdjacencyYieldModifier.m_value.IsValidIndex(int(yield))) return;
    auto& value = m_aTourismAdjacencyYieldModifier.edit()[int(yield)];
    value = Simulation::add(value, delta);
}

// Linux XP2 RVA 0x291f4b0
int Instance::GetTourismAdjacencyYieldModifier(GameCore::YieldTypes yield) const {
    if (!m_aTourismAdjacencyYieldModifier.m_value.IsValidIndex(int(yield))) return 0;
    return m_aTourismAdjacencyYieldModifier.m_value[int(yield)];
}

void Instance::ResetModifiers() {
    m_iGreatPersonPointMultiplier.m_value = 0;
    m_iGreatPersonPointAdder.m_value = 0;
    m_iAirSlotsModifier.m_value = 0;
    m_iExtraEntertainment.m_value = 0;
    m_iExtraRegionalEntertainment.m_value = 0;
    m_iExtraRegionalRange.m_value = 0;
    m_iTourismChange.m_value = 0;
    m_iWithinOneHexEspionageDefenseBonus.m_value = 0;
}

// Linux XP2 RVA 0x2420cc0
void Instance::ChangeAirSlotsModifier(int delta) {
    m_iAirSlotsModifier.edit() = static_cast<int>(static_cast<unsigned>(m_iAirSlotsModifier.m_value) + delta);
}

int Instance::GetAirSlotsModifier() const { return m_iAirSlotsModifier.m_value; }

// Linux XP2 RVA 0x2420d50
void Instance::ChangeExtraEntertainment(int delta) {
    m_iExtraEntertainment.edit() = static_cast<int>(static_cast<unsigned>(m_iExtraEntertainment.m_value) + delta);
}

// Linux XP2 RVA 0x288c770
int Instance::GetExtraEntertainment() const { return m_iExtraEntertainment.m_value; }

// Linux XP2 RVA 0x2420d80
void Instance::ChangeExtraRegionalEntertainment(int delta) {
    m_iExtraRegionalEntertainment.edit() = static_cast<int>(static_cast<unsigned>(m_iExtraRegionalEntertainment.m_value) + delta);
}

// Linux XP2 RVA 0x288c760
int Instance::GetExtraRegionalEntertainment() const { return m_iExtraRegionalEntertainment.m_value; }

// Linux XP2 RVA 0x2420db0
void Instance::ChangeExtraRegionalRange(int delta) {
    m_iExtraRegionalRange.edit() = static_cast<int>(static_cast<unsigned>(m_iExtraRegionalRange.m_value) + delta);
}

// Linux XP2 RVA 0x288c750
int Instance::GetExtraRegionalRange() const { return m_iExtraRegionalRange.m_value; }

// Linux XP2 RVA 0x2420e50
void Instance::ChangeTourismChange(int delta) {
    m_iTourismChange.edit() = static_cast<int>(static_cast<unsigned>(m_iTourismChange.m_value) + delta);
}

// Linux XP2 RVA 0x2883210
int Instance::GetTourismChange() const { return m_iTourismChange.m_value; }

// Linux XP2 RVA 0x2420e80
void Instance::ChangeWithinOneHexEspionageDefenseBonus(int delta) {
    m_iWithinOneHexEspionageDefenseBonus.edit() = static_cast<int>(static_cast<unsigned>(m_iWithinOneHexEspionageDefenseBonus.m_value) + delta);
}

// Linux XP2 RVA 0x2bea3d0
int Instance::GetWithinOneHexEspionageDefenseBonus() const { return m_iWithinOneHexEspionageDefenseBonus.m_value; }

// Linux XP2 RVA 0x2420e20
::Data::TypedVariantMap& Instance::EditDynamicProperties() { return m_kProperties.edit(); }

// Linux XP2 RVA 0x2cac010
const ::Data::TypedVariantMap& Instance::GetDynamicProperties() const { return m_kProperties.m_value; }

// Linux XP2 RVA 0x291cb30
void Combat::Initialize(Instance* district) {
    parent = district;
}

} // namespace GameCore::District

namespace Simulation {

::Data::TypedVariantMap& DistrictWork::EditDynamicProperties() {
    return native ? native->EditDynamicProperties() : properties;
}

const ::Data::TypedVariantMap& DistrictWork::GetDynamicProperties() const {
    return native ? native->GetDynamicProperties() : properties;
}

// Linux XP2 RVA 0x291e020
void DistrictWork::Initialize(std::size_t yield_count, std::size_t person_classes) {
    id = UINT32_MAX;
    location = PlotCoord::Default();
    plot = -1;
    city_id = UINT32_MAX;
    state.type = -1;
    if (native) native->ResetModifiers();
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
        if (!native) {
            yields->changes = {std::vector<Id>(yield_count)};
            yields->base_changes = {std::vector<Id>(yield_count)};
            yields->adjacency_percent = {std::vector<Id>(yield_count)};
        }
        yields->mirrors.clear();
        // The appeal rows and the separate deletion flag survive reinitialization.
    }
    if (native) native->ResetYieldLists(yield_count);
    if (native) native->ResetPointChanges(person_classes);
    if (combat) {
        combat->besieged = false;
        combat->city_center = false;
    }
    SetPillaged(false);
    if (defenses) defenses->Initialize(native);
}

// Linux XP2 RVA 0x21a36c0
Hash DistrictWork::GetID() const { return id; }

// Linux XP2 RVA 0x291e730
Hash DistrictWork::GetCityID() const { return city_id; }

// Linux XP2 RVA 0x2920ae0
void DistrictWork::SetCityID(Hash value) { city_id = value; }

// Linux XP2 RVA 0x2920ab0
void DistrictWork::SetCity(const GameCore::City::Instance& city) { city_id = city.GetID(); }

// Linux XP2 RVA 0x2ae3f10
void DistrictWork::SetLocation(const GameCore::Map::IInstance& map, Id x, Id y) {
    location = PlotCoord{x, y};
    const auto* p = map.GetPlot(*location);
    plot = p ? p->index : -1;
}

// Linux XP2 RVA 0x2c9f260
Id DistrictWork::GetX(const GameCore::Map::IInstance& map) const { return GetLocation(map).x; }

// Linux XP2 RVA 0x2c9f270
Id DistrictWork::GetY(const GameCore::Map::IInstance& map) const { return GetLocation(map).y; }

// Linux XP2 RVA 0x2ae3f40
void DistrictWork::SetType(Id type) { state.type = type; }

// Linux XP2 RVA 0x291e670
Id DistrictWork::GetOwner(const GameCore::Map::Improvement::Yields& rules) const {
    const auto* p = GetPlot(rules.map);
    if (!p) throw std::logic_error("district owner requires a placed district");
    return rules.plots.at(p->index).owner;
}

// Linux XP2 RVA 0x291d3b0
GameCore::Player::ComponentID DistrictWork::GetComponentID(const GameCore::Map::Improvement::Yields& rules) const {
    return {GameCore::PlayerTypes(GetOwner(rules)), id, GameCore::Player::ComponentID::DISTRICT};
}

// Linux XP2 RVA 0x291e6a0
bool DistrictWork::IsCityCenter(const DistrictConstruction::World& world) const {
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
GameCore::District::Combat* DistrictWork::GetCombat() { return defenses; }

// Linux XP2 RVA 0x2ba6af0
const std::map<Hash, Hash>* Initialization::GrantPlayer::GetAddOnDistrictFounding(
    Hash district, Hash* matched, std::optional<Hash> replaces) const {
    auto it = on_district.find(district);
    if (it == on_district.end() && replaces) it = on_district.find(*replaces);
    if (matched) *matched = it == on_district.end() ? UINT32_MAX : it->first;
    return it == on_district.end() ? nullptr : &it->second;
}

// Linux XP2 RVA 0x29d2450
Id DistrictConstruction::World::GreatPersonClassTypeForUnitHash(Hash unit) const {
    const auto it = std::ranges::find(person_unit_hashes, unit);
    return it == person_unit_hashes.end() ? -1 : static_cast<Id>(it - person_unit_hashes.begin());
}

// Linux XP2 RVA 0x291f660
bool DistrictConstruction::IsDefensible(const DistrictWork& district) {
    const auto& combat = *district.combat;
    return combat.city_center ||
        (combat.garrison_max > 0 && district.IsComplete() && !district.IsPillaged());
}

// Linux XP2 RVA 0x291e780
void DistrictWork::SetComplete(bool complete, bool notify, DistrictConstruction::World* game) {
    state.complete = complete;
    if (state.instance) state.defensible = DistrictConstruction::IsDefensible(*this);
    if (!complete || !game || !GetCity(*game)) return;
    auto& builder = game->terrain.builder;
    const Id owner = GetOwner(builder.yields);
    auto& player = builder.game.grants.State(owner);
    auto& city = *EditCity(*game);
    if (auto* instance = builder.game.grants.game.GameGetPlayer(owner); instance && instance->player_signals)
        instance->GetSignals().district_created_in_city.Emit(GetType(), city.GetID());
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
void DistrictConstruction::World::SetComplete(DistrictWork* district, bool complete, bool notify) {
    if (!district) return;
    district->SetComplete(complete, notify, this);
    if (!routes) return;
    const auto& rules = terrain.builder.yields;
    const auto* p = district->GetPlot(rules.map);
    const Id owner = district->GetOwner(rules);
    const Id route = routes->GetBestRouteToBuild(p, owner, -1);
    if (route != -1 && routes->CanHaveRoute(p, route)) routes->SetRouteType(p, route, owner);
}

int DistrictWork::GetExtraRegionalYield(int yield) const {
    return native ? native->GetExtraRegionalYield(GameCore::YieldTypes(yield)) : 0;
}
} // namespace Simulation
