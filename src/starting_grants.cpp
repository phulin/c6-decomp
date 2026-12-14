#include "c6/map/game_core_map_component_id_vector.hpp"
#include "c6/utilities.hpp"
#include "c6/culture_operations.hpp"
#include "c6/heroes.hpp"
#include "c6/player_events.hpp"
#include "c6/teleport_operations.hpp"
#include "c6/roster_lifetime.hpp"
#include "unit_placement.hpp"
#include "c6/placement_rules.hpp"
#include "c6/movement_definitions.hpp"
#include "c6/diplomacy.hpp"
#include "c6/rebase.hpp"
#include "c6/unit_state.hpp"
#include "c6/unit_progression.hpp"
#include "c6/promotions.hpp"
#include "c6/formation_commands.hpp"
#include "c6/npc.hpp"
#include "c6/stats.hpp"
#include "c6/improvement_entry.hpp"
#include "c6/fortify.hpp"
#include "c6/eras.hpp"
#include "c6/discovery.hpp"
#include "c6/plot_yield.hpp"
#include "c6/resource_reveal.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <utility>

namespace c6::player_operations {

// Linux XP2 RVA 0x2c12040
void ReleaseArchaeology(Archaeology& state) {
    if (auto disconnect = std::exchange(state.unsubscribe_home, {})) disconnect();
}

} // namespace c6::player_operations

namespace c6::initialization {
namespace {

Id whole(Id value) {
    return static_cast<Id>(static_cast<Hash>(value) << 8);
}

Id default_layer(const StartingGrants& grants, const StartingUnit& unit) {
    // Retain a supplied nonzero layer on synthetic definitions.
    const auto layer = grants.types.at(unit.GetType()).layer;
    return layer ? layer : components::PlacementRules::GetDefaultMapLayer(grants, &unit);
}

bool earlier(const Configuration& config, Id chronology, Id era) {
    return era >= 0 && static_cast<std::size_t>(era) < config.eras.size() &&
           config.eras[era].chronology < chronology;
}

std::optional<Id> quantity(const UnitGrant& row, Hash handicap) {
    if (!row.min_difficulty) return row.quantity;
    const auto minimum = static_cast<Hash>(*row.min_difficulty);
    if (handicap < minimum) return std::nullopt;
    const float delta = std::floor(static_cast<float>(handicap - minimum) * row.difficulty_delta);
    const Id adjustment = delta >= -0x1p31f && delta < 0x1p31f
        ? static_cast<Id>(delta) : std::numeric_limits<Id>::min();
    return static_cast<Id>(static_cast<Hash>(row.quantity) + adjustment);
}

} // namespace

// Linux XP2 RVA 0x21ac9e0
const trade::Unit& StartingUnit::GetTrade() const { return trade; }

// Linux XP2 RVA 0x24228b0
player_operations::Archaeology& StartingUnit::EditArchaeology() { return archaeology; }

// Linux XP2 RVA 0x2421030
skip_turn::Operations& StartingUnit::EditEspionage() { return operations; }

// Linux XP2 RVA 0x2423180
trade::Unit& StartingUnit::EditTrade() { return trade; }

// Linux XP2 RVA 0x24224d0
combat::MeleeUnit& StartingUnit::EditCombatModifiers() { return health; }

// Linux XP2 RVA 0x2423e60
combat::HealingModifiers& StartingUnit::EditHealthModifiers() { return health.healing; }

// Linux XP2 RVA 0x2422630
movement::MovementModifiers& StartingUnit::EditMovementModifiers(StartingGrants& grants) {
    return grants.players.at(owner).movement.units.at(id).modifiers;
}

// Linux XP2 RVA 0x21a3c00
movement::Formation* StartingUnit::EditFormation(StartingGrants& grants) {
    auto& roster = grants.players.at(owner).movement;
    const auto link = roster.units.at(id).formation;
    if (!link) return nullptr;
    const auto it = roster.formations.find(*link);
    return it == roster.formations.end() ? nullptr : &it->second;
}

// Linux XP2 RVA 0x24229e0
EditableGreatPerson StartingUnit::EditGreatPerson() {
    return {great_person_individual, great_person_class, great_person_charges};
}

// Local slot selection shared by units and formations. The maps own the objects.
movement::Id ComponentSlots::Allocate(std::size_t count) {
    if (count > 0xffff) throw std::length_error("component slots exhausted");
    const auto slot = released.empty() ? static_cast<Hash>(count) : released.back();
    if (!released.empty()) released.pop_back();
    serial += 0x10000u;
    return serial | slot;
}

// Materialize the implicit fresh suffix and append new blocks behind it.
// The head of the free list is at the back of the vector.
void ComponentSlots::Extend(std::size_t count, Hash capacity) {
    const auto extent = count + released.size();
    if (capacity <= extent) return;
    released.insert(released.begin(), capacity - extent, 0);
    for (std::size_t i = 0; i < capacity - extent; ++i)
        released[i] = static_cast<std::uint16_t>(capacity - i - 1);
}

// Requested slots are unlinked from the free list without advancing the
// generation. Keep unallocated gaps behind the most recently released slots.
void ComponentSlots::ReserveSlot(std::size_t count, Hash id) {
    const auto slot = static_cast<std::uint16_t>(id);
    const auto end = count + released.size();
    if (slot < end) {
        const auto it = std::ranges::find(released, slot);
        if (it == released.end()) throw std::logic_error("occupied component slot");
        released.erase(it);
    } else {
        Extend(count, slot);
    }
}

// Linux XP2 RVA 0x2d577c0
Hash MakeHash(const char* name) {
    return GameCore::Utilities::GetLazyHasher().CalcString(name, none);
}

std::optional<research::BoostPlayer> StartingGrants::FindBoostPlayer(Id owner) {
    const auto it = players.find(owner);
    if (it == players.end()) return std::nullopt;
    auto& state = it->second;
    const auto& slot = game.GetConfiguration(owner);
    research::BoostPlayer player{state.techs, state.culture, state.research_effects,
                                  owner == Initializer::scratch_id, slot.level == barbarian,
                                  slot.IsMajor(), state.statistics};
    player.build_unit = [&state](Id type) { return state.GetBuildUnit(type); };
    player.units_of_type = [&state](Id type) { return state.GetNumUnitsOfType(type); };
    player.roster = game.GetPlayer(owner);
    return player;
}

GrantPlayer& StartingGrants::State(Id owner) {
    if (auto it = players.find(owner); it != players.end()) return it->second;
    const auto& slot = game.GetConfiguration(owner);
    auto* parent = static_cast<Hash>(owner) < game.players.size() ? &game.players[owner] : nullptr;
    GrantPlayer state{Treasury{owner}, religion::PlayerReligion{owner, slot.level, slot.IsMajor()},
        research::PlayerTechs{parent}, civics::PlayerCulture{civics, parent}, policies::PlayerPolicies{policies},
        research::ResearchEffects{}};
    state.research_effects.player = owner;
    state.research_effects.team = slot.team;
    state.research_effects.boost_manager = boost_manager;
    if (parent) state.techs.Initialize(techs, *parent);
    else state.techs.Reset(techs);
    state.grants = this;
    state.movement.civilization_level = slot.level;
    state.movement.formations.Initialize(owner);
    state.culture.boost_manager = boost_manager;
    state.culture.owner = owner;
    state.build_units.resize(GetCount());
    std::iota(state.build_units.begin(), state.build_units.end(), 0);
    return players.emplace(owner, std::move(state)).first->second;
}

const UnitType* StartingGrants::Definition(Id index) const {
    return At(static_cast<Hash>(index));
}

// Linux XP2 RVA 0x1fcd120
const UnitType* StartingGrants::At(Hash index) const {
    return index < types.size() ? &types[index] : nullptr;
}

// Linux XP2 RVA 0x265b2e0
const UnitType* StartingGrants::Find(const char* name) const {
    return FindUnitDefinition(MakeHash(name));
}

// Linux XP2 RVA 0x1fe82a0
Hash StartingGrants::size() const {
    return static_cast<Hash>(types.size());
}

// Linux XP2 RVA 0x1fe2280
Hash StartingGrants::GetCount() const {
    return size();
}

// Linux XP2 RVA 0x1ffc150
const UnitType* StartingGrants::FindUnitDefinition(Hash key) const {
    if (key < types.size()) return &types[key];
    // Equal hashes were inserted at lower_bound, so the newest wins.
    const auto it = std::find_if(types.rbegin(), types.rend(),
        [key](const UnitType& type) { return type.hash == key; });
    return it == types.rend() ? nullptr : &*it;
}

// Linux XP2 RVA 0x290b650
Id StartingGrants::FindIndex(Hash key) const {
    const auto* type = FindUnitDefinition(key);
    return type ? static_cast<Id>(type - types.data()) : -1;
}

// Linux XP2 RVA 0x2907780
Id StartingGrants::FindIndex(const char* name) const {
    return FindIndex(MakeHash(name));
}

Id StartingGrants::ConfiguredEra() const {
    const auto& config = game.config;
    auto era = config.start_era;
    if (era > 0x7ff) {
        const auto row = std::ranges::find(config.eras, era, &Era::type);
        if (row == config.eras.end()) return -1;
        era = static_cast<Hash>(row - config.eras.begin());
    }
    return era < config.eras.size() ? static_cast<Id>(era) : -1;
}

void StartingGrants::Signal(GrantStep step, Id owner, StartingUnit* unit, Id value) {
    if (step == GrantStep::game_unit && game.game_attached) {
        const auto* cities = value != -1 && Hash(owner) < game.players.size()
            ? game.players[owner].GetCities() : nullptr;
        game.GetSignals().unit_created.Emit(unit,
            cities ? teleport_operations::FindCity(*cities, Hash(value)) : nullptr);
    }
    if (dispatch) dispatch(step, owner, unit, value);
}

// Linux XP2 RVA 0x2be38b0
Id StartingGrants::AdjustForGameSpeed(Id value) const {
    return economic.AdjustForGameSpeed(whole(value)) >> 8;
}

// Linux XP2 RVA 0x2b31b00
void StartingGrants::GrantYield(Id owner, Id yield, Id amount_q8, const plot_yield::YieldTypes& indices) {
    auto& player = players.at(owner);
    if (yield == indices.culture) {
        player.culture.ChangeCurrentCulturalProgress(civics, amount_q8);
    } else if (yield == indices.gold) {
        player.treasury.ChangeGoldBalance(amount_q8);
    } else if (yield == indices.science) {
        player.techs.ChangeCurrentResearchProgress(techs, amount_q8, player.research_effects);
    } else if (yield == indices.faith) {
        player.religion.ChangeFaithBalance(amount_q8, faith, faith_effects);
    }
}

// Linux XP2 RVA 0x2b2bae0
void StartingGrants::BoostCivics(Id owner) {
    if (const Id era = ConfiguredEra(); era != -1) {
        for (Id civic : eras.at(era).boosted_civics) {
            if (civic != -1) State(owner).culture.TriggerBoost(civics, civic);
        }
    }
}

// Linux XP2 RVA 0x2b2bb90
void StartingGrants::BoostTechs(Id owner) {
    if (const Id era = ConfiguredEra(); era != -1) {
        for (Id tech : eras.at(era).boosted_techs) {
            if (tech == -1) continue;
            auto& state = State(owner);
            state.techs.TriggerBoost(techs, tech, -1, state.research_effects);
        }
    }
}

// Linux XP2 RVA 0x2b8c6b0
void StartingGrants::SetAllTechsByPreviousEra(Id owner, Id era) {
    const Id chronology = game.config.eras.at(era).chronology;
    if (chronology < 2) return;
    auto& state = State(owner);
    for (Id tech : techs.iteration) {
        if (tech < 0 || static_cast<std::size_t>(tech) >= techs.definitions.size() ||
            !earlier(game.config, chronology, techs.definitions[tech].era)) continue;
        state.techs.acquired.at(tech) = true;
        if (const auto& emit = state.research_effects.dispatch) {
            using enum research::ResearchStep;
            emit(unit_costs, tech);
            emit(district_costs, tech);
            emit(game_acquired, tech);
        }
        if (boost_manager) boost_manager->TechAcquired(owner, tech);
        if (auto* resources = state.research_effects.resources)
            resources->OnPlayerTechResearched(owner, tech);
    }
}

// Linux XP2 RVA 0x2a76c10
void StartingGrants::SetAllCivicsByPreviousEra(Id owner, Id era) {
    const Id chronology = game.config.eras.at(era).chronology;
    if (chronology < 2) return;
    Id last = -1;
    for (Id civic : civics.iteration) {
        if (civic < 0 || static_cast<std::size_t>(civic) >= civics.definitions.size() ||
            !earlier(game.config, chronology, civics.definitions[civic].era)) continue;
        auto& culture = State(owner).culture;
        culture.acquired.at(civic) = true;
        Signal(GrantStep::game_civic, owner, nullptr, civic);
        if (boost_manager) boost_manager->CivicAcquired(owner, civic);
        if (culture.resources) culture.resources->OnPlayerCivicCulturevated(owner, civic);
        last = civic;
    }
    if (last != -1) Signal(GrantStep::player_civic, owner, nullptr, last);
}

// Linux XP2 RVA 0x2b81bf0
void GrantPlayer::UpdateMaxMeleeStrengthTrained(Id value) {
    if (value > max_melee) max_melee = value;
}

// Linux XP2 RVA 0x2b81c10
void GrantPlayer::UpdateMaxRangedStrengthTrained(Id value) {
    if (value > max_ranged) max_ranged = value;
}

// Combat uses a resolved player modifier on the live health record.
void GrantPlayer::RefreshFormationStrength(StartingUnit& unit) const {
    const auto rank = unit.military_formation;
    unit.health.formation_adjustment = (rank == 1 || rank == 2)
        ? GetModifiedArmyCorpsStrength(movement.units.at(unit.id).GetDomain() != 0, rank == 1) : 0;
}

// Linux XP2 RVA 0x2ba6a50
void GrantPlayer::SetModifiedArmyCorpsStrength(bool non_naval, bool corps, Id delta) {
    auto& value = formation_strength[non_naval][corps];
    value = static_cast<Id>(static_cast<Hash>(value) + static_cast<Hash>(delta));
    // Keep the local combat view current for existing formations.
    for (auto& [id, unit] : units) {
        if (unit.military_formation == (corps ? 1 : 2) &&
            (movement.units.at(id).GetDomain() != 0) == non_naval) RefreshFormationStrength(unit);
    }
}

// Linux XP2 RVA 0x2ba6ab0
Id GrantPlayer::GetModifiedArmyCorpsStrength(bool non_naval, bool corps) const {
    return formation_strength[non_naval][corps];
}

// Linux XP2 RVA 0x2ba6bf0
void GrantPlayer::ChangeAddOnDistrictFounding(Hash district, Hash unit, Id delta) {
    on_district[district][unit] += delta;
}

// Linux XP2 RVA 0x1fe4ef0
Id StartingUnit::GetType() const {
    return type;
}

// Linux XP2 RVA 0x206dfd0
const skip_turn::Operations& StartingUnit::GetEspionage() const {
    return operations;
}

// Linux XP2 RVA 0x2c1c740
bool StartingUnit::IsHuman(const Initializer& game) const {
    return game.GetConfiguration(owner).IsHuman();
}

// Linux XP2 RVA 0x2ba88e0
bool GrantPlayer::MatchesType(const StartingUnit& unit, Id type) {
    return unit.GetType() == type;
}

// Linux XP2 RVA 0x2ba5590
const StartingUnit* GrantPlayer::Find(Id type) const {
    for (const auto& [id, unit] : units) {
        if (MatchesType(unit, type)) return &unit;
    }
    return nullptr;
}

// The simulator constructs the recycled container in an existing grant
// roster. Refuse to overwrite live units without their teardown callbacks.
// Linux XP2 RVA 0x2ba9800
void GrantPlayer::ConstructUnitSlots() {
    if (!units.empty() || !movement.units.empty())
        throw std::logic_error("constructing a unit container with live slots");
    unit_slots = {};
}

// Linux XP2 RVA 0x2babd80
void GrantPlayer::DestroyUnitSlots() {
    UnitManager::Clear(*this);
    unit_slots.released.clear();
}

// Linux XP2 RVA 0x2baa140
void GrantPlayer::ReleaseUnitSlots() {
    DestroyUnitSlots();
    unit_slots = {};
}

// ComponentSlots omits unused trailing entries of the last eight-slot block.
// Linux XP2 RVA 0x2bab610
Hash GrantPlayer::UnitCapacity() const {
    const auto extent = units.size() + unit_slots.released.size();
    if (extent > 0x10000) throw std::length_error("too many unit slots");
    return (Hash(extent) + 7u) & ~7u;
}

// The native container looks up the low word alone, even for an old ID.
// Linux XP2 RVA 0x2baa650
StartingUnit* GrantPlayer::FindUnitSlot(Hash id) {
    if (id == none) return nullptr;
    const auto slot = id & 0xffff;
    const auto it = units.lower_bound(slot);
    return it != units.end() && (it->first & 0xffff) == slot ? &it->second : nullptr;
}

// Linux XP2 RVA 0x2ba5580
StartingUnit* GrantPlayer::FindByID(movement::Id id) {
    return FindUnitSlot(id);
}

namespace {
StartingUnit* insert_unit(GrantPlayer& player, Hash id) {
    auto& moving = player.movement.units.try_emplace(id).first->second;
    auto& unit = player.units.try_emplace(id, player.movement.formations.owner, -1, id).first->second;
    ConstructUnit(unit, moving, player.grants);
    moving.movement_owner = &player;
    return &unit;
}
} // namespace

// Linux XP2 RVA 0x2baa4f0
StartingUnit* GrantPlayer::AddUnitSlot() {
    if (units.size() >= 0x10000) return nullptr;
    const auto id = unit_slots.Allocate(units.size());
    if (FindUnitSlot(id & 0xffff) || movement.units.contains(id))
        throw std::logic_error("unit slot already in use");
    return insert_unit(*this, id);
}

// Linux XP2 RVA 0x2baa6b0
StartingUnit* GrantPlayer::AddUnitSlotAt(Hash id) {
    if (auto* previous = FindUnitSlot(id & 0xffff)) return previous;
    unit_slots.ReserveSlot(units.size(), id);
    return insert_unit(*this, id);
}

// Linux XP2 RVA 0x2baa8e0
GrantPlayer::List::iterator GrantPlayer::RemoveUnitSlot(Hash id) {
    const auto slot = id & 0xffff;
    auto it = units.lower_bound(slot);
    if (it == units.end() || (it->first & 0xffff) != slot) return units.end();
    ReleaseUnit(it->second, grants ? grants->unit_validation : nullptr);
    movement.units.erase(it->first);
    unit_slots.released.push_back(static_cast<std::uint16_t>(slot));
    return units.erase(it);
}

// Linux XP2 RVA 0x2ba9780
GrantPlayer::List::iterator GrantPlayer::RemoveUnitSlot(List::iterator it) {
    return it == units.end() ? it : RemoveUnitSlot(it->first);
}

// Linux XP2 RVA 0x1fccc80
Id GrantPlayer::GetBuildUnit(Id type) const {
    return type < 0 ? -1 : build_units.at(type);
}

// Linux XP2 RVA 0x2bf4100
Id StartingGrants::GetNextUpgrade(Id owner, const UnitType& type) {
    for (Id id : type.upgrades) {
        if (!Definition(id)) continue;
        const Id replacement = State(owner).GetBuildUnit(id);
        return replacement == -1 ? id : replacement;
    }
    return -1;
}

// Linux XP2 RVA 0x2bf52e0
Id StartingGrants::GetNextUpgrade(Id owner, Id type) {
    return type == -1 ? -1 : GetNextUpgrade(owner, types.at(type));
}

// Linux XP2 RVA 0x2bf4190
bool StartingGrants::HasPrerequisites(Id owner, const UnitType& type) {
    return (type.tech == -1 || State(owner).techs.HasTech(techs, type.tech)) &&
           (type.civic == -1 || State(owner).culture.HasCivic(civics, type.civic));
}

// Linux XP2 RVA 0x2bf4200
bool StartingGrants::CheckForUnitUpgradeCycle(Id owner, const UnitType& type) {
    Id slow = GetNextUpgrade(owner, type);
    Id fast = GetNextUpgrade(owner, slow);
    while (slow != -1 && fast != -1) {
        if (slow == fast) return true;
        slow = GetNextUpgrade(owner, slow);
        fast = GetNextUpgrade(owner, GetNextUpgrade(owner, fast));
    }
    return false;
}

// Linux XP2 RVA 0x2bf4080
Id StartingGrants::GetAvailableUpgrade(Id owner, const UnitType& type) {
    const Id next = GetNextUpgrade(owner, type);
    if (next == -1 || !HasPrerequisites(owner, types.at(next))) return -1;
    if (CheckForUnitUpgradeCycle(owner, types[next])) return next;
    const Id higher = GetAvailableUpgrade(owner, types[next]);
    return higher == -1 ? next : higher;
}

// Linux XP2 RVA 0x26afa40
bool StartingGrants::AreSameFormationClass(const UnitType* a, const UnitType* b) {
    return a && b && a->formation_class == b->formation_class;
}

// Linux XP2 RVA 0x26af8c0
bool StartingGrants::AreTheSameType(Id a, Id b) const {
    const auto* first = Definition(a);
    const auto* second = Definition(b);
    if (!first || !second) return false;
    const Id domain = first->domain == 4 ? second->domain : first->domain;
    if ((second->domain != 4 && domain != second->domain) || domain == 1 ||
        first->trader || second->trader) return false;
    if (AreSameFormationClass(first, second)) return true;
    const bool first_combat = first->combat > 0 || first->range > 0;
    const bool second_combat = second->combat > 0 || second->range > 0;
    return first_combat == second_combat && AreSameFormationClass(first, second);
}

// Linux XP2 RVA 0x2c43240
bool StartingGrants::AreUnitsOfSameType(const StartingUnit& a, const StartingUnit& b, bool) const {
    return AreTheSameType(a.type, b.type);
}

// Linux XP2 RVA 0x2429090
void StartingGrants::SetInvalidTerrain(movement::Unit& unit, Id terrain) {
    unit.invalid_terrain.at(terrain) = true;
}

// Linux XP2 RVA 0x2c27c30
bool StartingGrants::GetInvalidTerrain(const movement::Unit& unit, Id terrain) {
    return terrain >= 0 && static_cast<std::size_t>(terrain) < unit.invalid_terrain.size() &&
           unit.invalid_terrain[terrain];
}

// Linux XP2 RVA 0x2a4ece0
Occupant* FindOccupant(std::vector<Occupant>& units, Occupant unit) {
    const auto it = std::ranges::find(units, unit);
    return it == units.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2a4ede0
const Occupant* FindOccupant(const std::vector<Occupant>& units, Occupant unit) {
    const auto it = std::ranges::find(units, unit);
    return it == units.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2bf1050
void AddOccupant(std::vector<Occupant>& units, Occupant unit) {
    if (!FindOccupant(units, unit)) units.push_back(unit);
}

// Linux XP2 RVA 0x2a4ed80
bool RemoveOccupant(std::vector<Occupant>& units, Occupant unit) {
    const auto it = std::ranges::find(units, unit);
    if (it == units.end()) return false;
    units.erase(it);
    return true;
}

// Linux XP2 RVA 0x2beef60
Hash LayeredPlotCoord::GetLayerID() const { return layer; }

// Linux XP2 RVA 0x2a4e1e0
UnitContainer::UnitContainer() = default;

// Linux XP2 RVA 0x2a4df10
UnitLayer::UnitLayer(Id layer, Hash columns, Hash rows)
    : id(layer), width(columns), height(rows), grid_size(columns * rows) {}

// Linux XP2 RVA 0x2a4ef50
Hash UnitLayer::GetGridSize() const { return grid_size; }

// Linux XP2 RVA 0x2a4ec80
Id UnitLayer::GetID() const {
    return id;
}

// Linux XP2 RVA 0x2a4ef60
Hash UnitLayer::GetAllocationCount() const {
    return allocations;
}

// Linux XP2 RVA 0x2a4ef70
Hash UnitLayer::GetWidth() const {
    return width;
}

// Linux XP2 RVA 0x2a4ef80
Hash UnitLayer::GetHeight() const {
    return height;
}

// Linux XP2 RVA 0x2a4e170
bool UnitLayer::Contains(Occupant unit, Id x, Id y) const {
    const auto* list = Get({x, y});
    return list && FindOccupant(*list, unit);
}

// Linux XP2 RVA 0x2a4e1a0
void UnitLayer::Clear(Id x, Id y) {
    // This overload leaves the allocation counter unchanged.
    plots.erase(Hash(y) * width + Hash(x));
}

// Linux XP2 RVA 0x2a4ddc0
void UnitLayer::Clear() {
    plots.clear();
    allocations = 0;
}

// Linux XP2 RVA 0x27c4550
const UnitLayer* UnitLayer::GetGrid() const {
    // A layer owns the grid directly in this representation.
    return this;
}

// Linux XP2 RVA 0x2a4dfa0
void UnitLayer::Destroy() {
    Clear();
}

// Linux XP2 RVA 0x2a4e270
void UnitContainer::DestroyLayers() {
    for (auto& layer : layers) layer.Destroy();
    layers.clear();
}

// Linux XP2 RVA 0x2a4e480
void UnitContainer::Initialize(Hash columns, Hash rows) {
    if (!layers.empty()) {
        const auto& first = *layers.front().GetGrid();
        if (first.GetAllocationCount() || first.GetWidth() != columns || first.GetHeight() != rows)
            DestroyLayers();
    }
    width = columns;
    height = rows;
}

// Linux XP2 RVA 0x2a4e520
void UnitContainer::Uninitialize() {
    DestroyLayers();
}

// Linux XP2 RVA 0x2a4eb90
void UnitContainer::Clear() {
    for (auto& layer : layers) layer.Clear();
}

// Linux XP2 RVA 0x2a4e540
Id UnitContainer::GetLayerIDIndex(Id layer) const {
    for (Id i = 0; i < std::ssize(layers); ++i)
        if (layers[i].id == layer) return i;
    return -1;
}

// Linux XP2 RVA 0x2a4e5b0
Id UnitContainer::GetLayerIndexID(Id index) const {
    return index >= 0 && index < std::ssize(layers) ? layers[index].GetID() : -1;
}

// Linux XP2 RVA 0x2a4e600
UnitLayer* UnitContainer::FindLayer(Id layer) {
    const auto it = std::ranges::find(layers, layer, &UnitLayer::id);
    return it == layers.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2a4e660
const UnitLayer* UnitContainer::FindLayer(Id layer) const {
    const auto it = std::ranges::find(layers, layer, &UnitLayer::id);
    return it == layers.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2a4e8f0
bool UnitContainer::IsUnitAt(Occupant unit, Id x, Id y, Id layer) const {
    if (layer != -1) {
        const auto* grid = FindLayer(layer);
        return grid && grid->Contains(unit, x, y);
    }
    for (const auto& grid : layers)
        if (grid.Contains(unit, x, y)) return true;
    return false;
}

// Linux XP2 RVA 0x2a4e990
Id UnitContainer::GetUnitLayerID(Occupant unit, Id x, Id y) const {
    for (Id i = 0; i < std::ssize(layers); ++i)
        if (layers[i].Contains(unit, x, y)) return GetLayerIndexID(i);
    return -1;
}

// Linux XP2 RVA 0x2a4e740
std::span<const Occupant> UnitContainer::GetUnits(Id x, Id y, const UnitLayer* layer) const {
    if (layer)
        if (const auto* list = layer->Get({x, y})) return *list;
    return {};
}

// Linux XP2 RVA 0x21ac9c0
std::span<const Occupant> UnitContainer::GetUnits(PlotCoord location, const UnitLayer* layer) const {
    return GetUnits(location.x, location.y, layer);
}

// Linux XP2 RVA 0x2a4e7d0
std::span<const Occupant> UnitContainer::GetUnits(PlotCoord location) const {
    return GetUnits(location.x, location.y, 0);
}

// Linux XP2 RVA 0x21a3c30
std::span<const Occupant> UnitContainer::GetUnits(const LayeredPlotCoord& plot) const {
    return GetUnits(plot.location.x, plot.location.y, Id(plot.GetLayerID()));
}

// Linux XP2 RVA 0x213d060
std::span<const Occupant> UnitContainer::GetUnits(PlotCoord location, Id layer) const {
    return GetUnits(location.x, location.y, layer);
}

// Linux XP2 RVA 0x2a4ea30
Id UnitContainer::GetUnitCount(Id x, Id y, Id layer) const {
    return static_cast<Id>(GetUnits(x, y, FindLayer(layer)).size());
}

// Linux XP2 RVA 0x27b5c20
Id UnitContainer::GetUnitCount(PlotCoord location, Id layer) const {
    return GetUnitCount(location.x, location.y, layer);
}

// Linux XP2 RVA 0x2a4ea70
Id UnitContainer::GetUnitCount(Id x, Id y) const {
    // The count overload uses the first allocated layer even if its ID is nonzero.
    return layers.empty() ? 0 : static_cast<Id>(GetUnits(x, y, &layers.front()).size());
}

// Linux XP2 RVA 0x2167940
Id UnitContainer::GetUnitCount(PlotCoord location) const {
    return GetUnitCount(location.x, location.y);
}

// Linux XP2 RVA 0x2a4eab0
Id UnitContainer::GetUnitCountByIndex(Id x, Id y, Id index) const {
    return static_cast<Id>(GetUnitsByIndex(x, y, index).size());
}

// Linux XP2 RVA 0x27b5c30
Id UnitContainer::GetUnitCountByIndex(PlotCoord location, Id index) const {
    return GetUnitCountByIndex(location.x, location.y, index);
}

// Linux XP2 RVA 0x2a4e010
const std::vector<Occupant>* UnitLayer::Get(Hash index) const {
    if (index >= grid_size) return nullptr;
    const auto it = plots.find(index);
    return it == plots.end() ? nullptr : &it->second;
}

// Linux XP2 RVA 0x2a4e030
const std::vector<Occupant>* UnitLayer::Get(PlotCoord location) const {
    return Get(Hash(location.y) * width + Hash(location.x));
}

// Linux XP2 RVA 0x2a4e040
bool UnitLayer::Add(Occupant unit, Hash index) {
    if (index >= grid_size) return false;
    auto [it, created] = plots.try_emplace(index);
    if (created) ++allocations;
    AddOccupant(it->second, unit);
    return true;
}

// Linux XP2 RVA 0x2a4e0b0
bool UnitLayer::Add(Occupant unit, PlotCoord location) {
    return Add(unit, Hash(location.y) * width + Hash(location.x));
}

// Linux XP2 RVA 0x2a4e100
bool UnitLayer::Remove(Occupant unit, PlotCoord location) {
    const auto it = plots.find(Hash(location.y) * width + Hash(location.x));
    if (it == plots.end()) return false;
    if (!RemoveOccupant(it->second, unit)) return false;
    if (it->second.empty()) {
        plots.erase(it);
        --allocations;
    }
    return true;
}

// Linux XP2 RVA 0x2a4dd00
UnitLayer& UnitContainer::AddLayer(Id layer, const Map& map) {
    if (auto* existing = FindLayer(layer)) return *existing;
    // Standalone placements may supply geometry before map initialization.
    if (!width && !height) Initialize(map.GetGridWidth(), map.GetGridHeight());
    return layers.emplace_back(layer, width, height);
}

// Linux XP2 RVA 0x2a4e6c0
std::span<const Occupant> UnitContainer::GetUnits(Id x, Id y, Id layer) const {
    const PlotCoord location{x, y};
    if (layer != -1) {
        for (const auto& grid : layers) {
            if (grid.id == layer) {
                if (const auto* units = grid.Get(location)) return *units;
            }
        }
    }
    return {};
}

// Linux XP2 RVA 0x27f3fa0
void UnitContainer::AddUnit(Occupant unit, PlotCoord location, Id layer, const Map& map) {
    AddUnit(unit, location.x, location.y, layer, map);
}

// Linux XP2 RVA 0x2a4e7f0
void UnitContainer::AddUnit(Occupant unit, Id x, Id y, Id layer, const Map& map) {
    AddLayer(layer, map).Add(unit, {x, y});
}

// Linux XP2 RVA 0x27f4010
Id UnitContainer::RemoveUnit(Occupant unit, PlotCoord location, Id layer) {
    return RemoveUnit(unit, location.x, location.y, layer);
}

// Linux XP2 RVA 0x2a4e820
Id UnitContainer::RemoveUnit(Occupant unit, Id x, Id y, Id layer) {
    const PlotCoord location{x, y};
    Id last = -1;
    for (auto& grid : layers) {
        if ((layer == -1 || grid.id == layer) && grid.Remove(unit, location)) last = grid.id;
    }
    return last;
}

bool StartingGrants::Conflict(const StartingUnit& unit, PlotCoord location, Id layer) const {
    for (const auto& other : occupants.GetUnits(location, layer)) {
        if (other.owner != unit.owner) return true;
        if (other.id != unit.id &&
            AreUnitsOfSameType(unit, players.at(other.owner).units.at(other.id), false)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c42d70
const Map::Plot* StartingGrants::FindAlternateLocation(const StartingUnit& unit, PlotCoord center,
                                                       Id range, bool skip_center, LocationFilter filter) const {
    if (!game.map || !plot) throw std::logic_error("alternate placement requires map queries");
    const auto& map = *game.map;
    Id layer = unit.GetLocationLayer(occupants);
    if (layer == -1) layer = default_layer(*this, unit);
    const auto* origin = map.GetPlot(center);
    if (!origin) return nullptr;
    const auto home = plot(unit, *origin);
    Id area = home.area;
    if (players.at(unit.owner).movement.units.at(unit.id).GetDomain() == 0 && !home.water) {
        if (const auto* water = map.GetPlot(closest_water(center, 31, -1))) {
            area = plot(unit, *water).area;
        }
    }
    Id score = std::numeric_limits<Id>::max();
    const Map::Plot* best = nullptr;
    for (std::int64_t q = -std::int64_t{range}; q <= range; ++q) {
        for (std::int64_t r = -std::int64_t{range}; r <= range; ++r) {
            const auto* candidate = map.GetPlotFromDeltaWithRangeCheck(center, q, r, range);
            if (!candidate || (skip_center && q == 0 && r == 0)) continue;
            const auto location = candidate->location;
            if (!IsValidLocation(unit, location, 0x40, nullptr, INT32_MAX, filter)) continue;
            const auto tile = plot(unit, *candidate);
            if (!tile.revealed || Conflict(unit, location, layer)) continue;
            const auto distance = map.GetPlotDistance(origin->index, candidate->index);
            const Id cost = tile.area == area ? distance : static_cast<Id>(3u * distance);
            if (cost < score) {
                score = cost;
                best = candidate;
            }
        }
    }
    return best;
}

// Linux XP2 RVA 0x2c424c0
Id StartingGrants::IsValidLocation(const StartingUnit& unit, PlotCoord location, Hash flags,
                                    PlotCoord* result, Id range, LocationFilter filter) const {
    if (!game.map || !plot) throw std::logic_error("placement requires map queries");
    const auto* target = game.map->GetPlot(location);
    bool invalid_plot = !target;
    if (target && !(flags & 0x20)) {
        const auto tile = plot(unit, *target);
        const auto& moving = players.at(unit.owner).movement.units.at(unit.id);
        const auto* type = unit.GetDefinition(*this);
        invalid_plot = tile.impassable;
        invalid_plot |= GetInvalidTerrain(moving, tile.terrain);
        if (!tile.city_domain_valid &&
            ((moving.domain == 2 && tile.water && !moving.can_embark) ||
             (moving.domain == 0 && !tile.water && !(flags & 0x80)))) invalid_plot = true;
        if (type && type->spy && !tile.district) invalid_plot = true;
        const bool foreign = tile.owner != -1 && tile.owner != unit.owner;
        if (foreign) {
            const auto* host = Hash(tile.owner) < game.players.size()
                ? game.players[tile.owner].GetDiplomacy() : nullptr;
            invalid_plot |= host && Hash(unit.type) < host->blocked_entry.size()
                ? host->blocked_entry[unit.type] : tile.blocked_entry;
        }
        // Both calls run even on terrain rejection, with a fresh filter copy per candidate.
        const auto selected = defender ? defender(unit, location, 0x108 | ((flags >> 3) & 1))
            : (tile.defender ? std::optional{tile.defender_embarked} : std::nullopt);
        if (selected && (!(flags & 1) || (moving.IsEmbarked() && *selected))) invalid_plot = true;
        if (filter) invalid_plot |= filter(target, &unit, type);
        if (!invalid_plot && foreign && type && !type->spy && !type->trader) {
            if (tile.war) {
                invalid_plot = tile.defensible &&
                    (moving.ranged_combat > moving.combat || (flags & 0x40) ||
                     moving.bombard_combat > moving.combat ||
                     (fortify::IsCombat(moving) && !(flags & 1)));
            } else if ((flags & 3) != 3) {
                invalid_plot = (!moving.enter_foreign && tile.borders_closed) ||
                               (tile.district && tile.district_defense_q8 > 0);
            }
            if (unit.IsBarbarian(game) && unit.GetBarbarianTribeIndex() >= 0 &&
                (game.capability_manager ? Clans::IsActive(*game.capability_manager) : clans_active)) {
                if (!barbarians) throw std::logic_error("clan placement requires the barbarian manager");
                const auto* tribe = barbarians->GetTribe(unit.GetBarbarianTribeIndex());
                if (tribe && tribe->GetPlayerBribeTurnsRemaining(tile.owner) > 0) {
                    if (!barbarians->clans || !barbarians->player)
                        throw std::logic_error("missing clan unit definitions");
                    invalid_plot |= !barbarians->clans->IsClanExcludeUnitType(*barbarians->player, unit.type);
                }
            }
        }
    }
    if (invalid_plot && !(flags & 0x30)) return 0;
    if (!invalid_plot && !(flags & 0x20)) {
        if (result) *result = target->location;
        return 1;
    }
    const auto* alternate = FindAlternateLocation(unit, location, range == INT32_MAX ? 10 : range, true, filter);
    if (!result || !alternate) return 0;
    *result = alternate->location;
    return 2;
}

// Linux XP2 RVA 0x2baa9e0
Id StartingGrants::Set(StartingUnit& unit, Id x, Id y, Hash options, Hash validation) {
    return Set(unit, PlotCoord{x, y}, options, validation);
}

// Linux XP2 RVA 0x2c41520
Id StartingGrants::Set(StartingUnit& unit, PlotCoord destination, Hash options, Hash validation) {
    return UnitPlacement(*this, unit).Set(destination, options, validation);
}

// Linux XP2 RVA 0x2c299b0
bool StartingUnit::RestoreVisibility(StartingGrants& grants) {
    if (health.IsDead() || operations.IsDelayedDeath() || !GetLocation().IsValid()) return true;
    auto& moving = grants.players.at(owner).movement.units.at(id);
    const auto& game = grants.game;
    Id state = 0;
    if (game.visibility) {
        TurnUnit view{moving, health, operations, {}, nullptr, GetLocation(), type, hero_class, IsHuman(game)};
        state = static_cast<Id>(culture_operations::GetLocalPlayerVisibility(game, *game.visibility)
                                    .GetRevealedState(&view));
    }
    const auto send = [&](PlacementReport report) {
        report.target = unit_lifetime::GetComponentID(*this);
        if (grants.placement.report) grants.placement.report(*this, report);
    };
    if (state) send({.event = 0xc1300ee7, .location = GetLocation(), .visible = state == 2,
                     .visibility_state = state});
    if (health.damage) send({.event = 0xf8a5ab14, .location = GetLocation(),
                             .damage = health.damage, .max_damage = health.max_damage});
    const Id charges = std::max(builder::GetBuildCharges(*this), GetReligion().GetSpreadCharges());
    if (charges) send({.event = 0xb2176dc4, .location = GetLocation(), .charges = charges});
    if (moving.activity != skip_turn::awake)
        send({.event = 0xe23b112d, .location = GetLocation(), .activity = moving.activity});
    return true;
}

UnitPlacement::UnitPlacement(StartingGrants& world, StartingUnit& subject)
    : key{subject.owner, subject.id}, operations(subject.operations), grants(&world), unit(&subject) {}

UnitPlacement::UnitPlacement(skip_turn::Manager& member, skip_turn::MoveServices& world,
                             StartingGrants* live)
    : rules(world.placement_rules), key{member.context.owner, member.context.unit_id},
      operations(member.operations), grants(live ? live : world.ordinary.grants),
      actor(&member), services(&world) {}

void UnitPlacement::Signal(GrantStep step, Id prior) const {
    if (grants && grants->dispatch) grants->dispatch(step, key.owner, unit, prior);
}

Id UnitPlacement::LocalVisibility(movement::Unit& moving, PlotCoord location, bool arriving) const {
    if (services && services->ordinary.visibility_state)
        return services->ordinary.visibility_state(*actor, location, arriving);
    if (!grants) return 0;
    const auto& game = grants->game;
    if (grants->locally_visible) {
        if (!grants->locally_visible(*unit, location, arriving)) return 0;
        const auto& revealed = grants->placement.revealed_state;
        return arriving && revealed ? revealed(location) : 2;
    }
    auto* manager = game.visibility;
    const auto local = game.processor.local_player;
    const auto viewer = local == -1 ? game.local_observer : local;
    if (!manager) return 0;
    if (arriving && local != -1) {
        if (local == key.owner) return 2;
        const auto& owner = manager->GetVisibility(key.owner);
        if (owner.HasOutgoingVisibilityTo(local) && !owner.HasOutgoingVisibilityBlocker(local)) return 2;
    }
    if (viewer != 1000 && !manager->IsValid(viewer)) return 0;
    const auto& sight = manager->GetVisibility(viewer);
    TurnUnit view{moving, unit->health, operations, {}, nullptr, location, unit->type,
                  unit->hero_class, unit->IsHuman(game)};
    return sight.IsVisible(location) && sight.IsVisible(&view)
        ? static_cast<Id>(sight.GetRevealedState(location)) : 0;
}

void UnitPlacement::Report(const PlacementReport& report) const {
    if (services && services->ordinary.report) services->ordinary.report(*actor, report);
    else if (grants && grants->placement.report) grants->placement.report(*unit, report);
}

void UnitPlacement::CityChanged(const Map::Plot& p, bool arrival) const {
    if (!grants || !grants->plot) return;
    const auto& placement = grants->placement;
    if (!placement.report && !placement.city_unit_changed && !(services && services->ordinary.report)) return;
    const auto attributes = grants->plot(*unit, p);
    if (!attributes.city && !attributes.district) return;
    if (placement.city_unit_changed && attributes.owning_city.IsValid())
        placement.city_unit_changed(attributes.owning_city);
    const Hash event = attributes.city ? (arrival ? 0x89facdc3u : 0x8ee31e6fu)
                                       : (arrival ? 0xc1f57315u : 0x4ce3627au);
    Report({.event = event, .location = p.location,
            .target = attributes.city ? attributes.owning_city : attributes.district_id});
}

// Linux XP2 RVA 0x2c41520
Id UnitPlacement::Set(PlotCoord destination, Hash options, Hash validation) {
    const auto initial = operations.location;
    Id status = 1;
    if (options & 1) {
        PlotCoord alternate = invalid;
        status = services
            ? services->validate(actor->unit, destination, validation, &alternate, INT32_MAX, {})
            : grants->IsValidLocation(*unit, destination, validation, &alternate, INT32_MAX);
        if (!status) return 0;
        if (status == 2) destination = alternate;
    }
    const auto from = operations.location;
    if (!actor && !grants->game.map) {
        operations.SetLocation(destination);
        Signal(GrantStep::entry_effects, -1);
        return status;
    }
    if (actor && !actor->context.map) throw std::invalid_argument("missing operation map");
    const auto& map = actor ? *actor->context.map : *grants->game.map;
    const auto* dest = map.GetPlot(destination);
    if (destination.IsValid() && (!dest || (!actor && !grants->plot)))
        throw std::invalid_argument("missing placement destination");
    if (actor && (!map.IsPlot(from) || !map.IsPlot(destination)))
        throw std::invalid_argument("operation placement requires deployed units");

    auto* effects = services ? &services->ordinary : nullptr;
    auto* roster = bases ? bases->roster : nullptr;
    auto* occupants = bases ? &bases->occupants : nullptr;
    auto* counts = bases ? &bases->layer_zero_counts : nullptr;
    if (grants) {
        roster = actor ? &grants->players.at(key.owner) : &grants->State(key.owner);
        occupants = &grants->occupants;
        counts = &grants->layer_zero_counts;
    }
    auto& moving = actor ? actor->unit : roster->movement.units.at(key.id);
    if (actor && roster) {
        unit = &roster->units.at(key.id);
        if (&unit->operations != &operations || &roster->movement.units.at(key.id) != &moving)
            throw std::invalid_argument("placement requires the live roster");
    }
    auto* sight = effects ? effects->unit_sight : nullptr;
    if (!sight && grants) sight = grants->unit_sight;
    const Id prior = from.IsValid() ? map.GetPlotIndex(from) : -1;
    const bool was_embarked = moving.IsEmbarked();
    const bool was_visible = from.IsValid() && LocalVisibility(moving, from, false);
    Id layer = -1;
    if (from.IsValid()) {
        if (occupants) layer = occupants->RemoveUnit(key, from, -1);
        else effects->remove(*actor, from);
        if (layer == 0) {
            --(*counts)[prior];
            if (turn && !bases->owner.units) std::erase(bases->owner.plots[prior].layer_zero, turn);
        }
        if (layer != -1 && !destination.IsValid()) {
            if (sight) sight->UpdateMap(*unit, from, false);
            else Signal(GrantStep::remove_sight, prior);
        }
    }
    operations.SetLocation(destination);
    if (actor && actor->formation) actor->formation->location = destination;
    if (unit) unit->trade.plot = dest ? dest->index : -1;
    if (roster && moving.formation) roster->movement.formations.at(*moving.formation).location = destination;
    if (!destination.IsValid()) return status;
    if (turn) {
        turn->location = destination;
        turn->plot = bases->end_plot ? bases->end_plot(dest->index) : nullptr;
    }

    bool open_water = false;
    if (rules) {
        const auto& tile = rules->plot(destination);
        open_water = tile.water && !(tile.has_city_attributes && tile.IsDomainValid(moving.GetDomain()));
    } else if (grants && grants->plot) {
        const auto tile = grants->plot(*unit, *dest);
        open_water = tile.water && !tile.city_domain_valid;
    } else if (services && services->water) {
        open_water = services->water(destination);
    }
    const bool transition = open_water
        ? !was_embarked && (rules ? rules->CanEmbark(moving) : moving.can_embark) : was_embarked;
    if (occupants) {
        if (layer == -1) layer = grants ? default_layer(*grants, *unit) : moving.layer;
        moving.layer = layer;
        if (unit) unit->layer = layer;
        occupants->AddUnit(key, destination, layer, map);
        if (layer == 0) {
            ++(*counts)[map.GetPlotIndex(destination)];
            if (turn && !bases->owner.units) bases->owner.plots[dest->index].layer_zero.push_back(turn);
        }
    } else effects->add(*actor, destination);

    const Hash transition_type = !transition ? none : open_water ? 0x0fbb4f61u : 0x23c8f020u;
    if (!from.IsValid() && grants && grants->placement.report) {
        const auto& game = grants->game;
        const Id observer = game.local_observer;
        const bool team = !grants->types.at(unit->type).team_visibility ||
            (static_cast<Hash>(observer) <= Initializer::scratch_id && game.GetPlayer(observer) &&
             game.GetPlayer(key.owner) && (observer == key.owner ||
             (game.GetTeam(observer) != -1 && game.GetTeam(observer) == game.GetTeam(key.owner))));
        Report({.event = 0xb8515a41, .location = destination, .transition = transition_type,
            .charges = std::max(unit->build_charges, unit->GetReligion().GetSpreadCharges()),
            .first_placement = true, .team_visible = team});
    }
    const auto complete = [&] {
        if (actor) return actor->CompleteMovement();
        if (!operations.GetNeedsMovementCompletion()) return;
        operations.SetNeedsMovementCompletion(false);
        Signal(GrantStep::movement_completed, prior);
    };
    const Id visibility_state = LocalVisibility(moving, destination, true);
    const bool visible = visibility_state != 0;
    auto* visibility = grants ? grants->game.visibility : nullptr;
    const auto visibility_changed = [&] {
        complete();
        if (!(visibility && visibility->AreVisibilityUpdateMessagesDisabled()))
            Report({.event = 0xc1300ee7, .location = destination, .visible = visible,
                .was_visible = was_visible, .visibility_state = visibility_state, .first_placement = !from.IsValid()});
    };
    if (!was_visible && visible) visibility_changed();
    if (transition) {
        complete();
        if (moving.IsEmbarked() != open_water) {
            moving.embarked = open_water;
            if (unit) unit->health.embarked = open_water;
            if (turn) turn->health.embarked = open_water;
            if (effects && effects->embark_changed) effects->embark_changed(*actor, open_water, from.IsValid());
            else if (grants && grants->embark_changed) grants->embark_changed(*unit, open_water, from.IsValid());
            components::PlacementRules::EmbarkedStateChange(
                services ? services->player : roster->movement, key.id, open_water, from.IsValid(),
                services ? services->reports : grants->reports);
        }
    }
    const bool air = moving.GetDomain() == 1;
    const bool defer = from.IsValid() && ((options & 4) || ((options & 2) &&
        (air || map.GetPlotDistance(prior, dest->index) == 1)));
    if (defer) {
        operations.SetNeedsMovementCompletion(true);
        PlacementReport moved{!air && (options & 4) ? 0xcc6f2070u : 0xbe121408u,
                              operations.location, transition_type, visible, was_visible};
        if (air && (options & 8)) {
            if (grants && grants->placement.parent) moved.parent = grants->placement.parent(key);
            else if (bases) moved.parent = bases->owner.pairing.GetParent(
                {static_cast<std::int16_t>(key.owner), 1, key.id});
        }
        if (moved.parent && !moved.parent->IsValid()) moved.parent.reset();
        moved.moved.emplace(NotificationTarget{static_cast<std::int16_t>(key.owner), 1, key.id},
                            moved.location, was_visible, visible, transition_type,
                            moved.parent.value_or(NotificationTarget{}));
        Report(moved);
    } else {
        complete();
        Report({0x9deb82e7, operations.location});
    }
    if (effects && effects->report_move) effects->report_move(*actor, from);
    if (was_visible && !visible) visibility_changed();
    else if (transition) complete();

    if (sight) {
        auto& subject = unit ? *unit : sight->units.State(key.owner).units.at(key.id);
        sight->UpdateMap(subject, destination, true);
    } else if (effects && effects->update_sight) effects->update_sight(*actor, destination);
    else Signal(GrantStep::sight, prior);
    if (effects && effects->entry) effects->entry->placed(key.owner, key.id, from);
    else if (grants && grants->entry) grants->entry->UnitMoved(*unit, from);
    else if (effects && effects->improvement_moved) effects->improvement_moved(*actor, from);
    else Signal(GrantStep::improvement_moved, prior);
    fortify::SetFortifyTurns(operations, 0);
    PlacementPlot tile;
    if (effects && effects->fortification_grants)
        tile.building_fortification = effects->fortification_grants(destination);
    else if (grants && grants->plot) tile = grants->plot(*unit, *dest);
    if (tile.improvement || tile.fortification != 0) {
        if (!tile.improvement_pillaged && tile.fortification > 0)
            fortify::SetFortifyTurns(operations, tile.fortification);
    } else {
        for (const auto turns : tile.building_fortification)
            if (turns > 0) fortify::SetFortifyTurns(operations, turns);
    }
    if (effects && effects->aftermath) effects->aftermath(*actor, initial, from);
    else Signal(GrantStep::entry_effects, prior);
    CityChanged(*dest, true);
    if (grants && grants->check_siege) grants->check_siege(operations.location, key.owner);
    if (const auto* old = map.GetPlot(from)) CityChanged(*old, false);
    auto* placement = grants ? &grants->placement : nullptr;
    // XP2 vtable relocations 0x3ae3ab0 and 0x3ae3ab8.
    if (placement && placement->rule_60) placement->rule_60(*unit, destination); // AwardPostMoveBonuses
    if (placement && placement->rule_68) placement->rule_68(*unit, destination); // NotifyBarbarianApproach
    auto* discovery = effects ? effects->discovery : nullptr;
    if (!discovery && visibility) discovery = visibility->discovery;
    if (discovery) discovery->after_placement(key.owner, key.id, from);
    else if (placement) {
        if (placement->diplomacy) placement->diplomacy(*unit, from);
        if (placement->units) placement->units(*unit, from);
    }
    return status;
}

// Linux XP2 RVA 0x2b55f40
Id StartingGrants::GetTotalWeight(std::span<const WeightedChoice> choices) {
    Hash total = 0;
    for (const auto& item : choices) total += item.weight;
    return static_cast<Id>(total);
}

// Linux XP2 RVA 0x2b55830
Id StartingGrants::ChooseByWeight(std::span<const WeightedChoice> choices) {
    Hash roll = game.GetRandNum(static_cast<std::uint16_t>(GetTotalWeight(choices)));
    Id selected = 0;
    for (const auto& item : choices) {
        selected = item.index;
        roll -= item.weight;
        if (static_cast<Id>(roll) < 0) break;
    }
    return selected;
}

// Linux XP2 RVA 0x2b55220
Id StartingGrants::GetNextCitizenNameIndex(Id owner, Id source) {
    auto& state = State(owner);
    if (state.names.empty()) return -1;
    const auto count = std::min(state.names.size(), state.name_counts.size());
    std::vector<WeightedChoice> pool;
    Id minimum = INT32_MAX;
    // Equivalent to trying successive use counts from zero, preserving row order.
    for (std::size_t i = 0; i < count; ++i) {
        const auto [female, modern] = state.names[i];
        const bool eligible = source == 0 || (source == 1 && female) || (source == 2 && !female) ||
            (source == 3 && female && !modern) || (source == 4 && !female && !modern) ||
            (source == 5 && female && modern) || (source == 6 && !female && modern);
        const Id uses = state.name_counts[i];
        if (!eligible || uses < 0 || uses > minimum) continue;
        if (uses < minimum) {
            pool.clear();
            minimum = uses;
        }
        pool.push_back({static_cast<Id>(i), 1});
    }
    if (pool.empty()) throw std::invalid_argument("no eligible citizen names");
    const Id index = ChooseByWeight(pool);
    state.name_counts[index] = static_cast<std::int16_t>(state.name_counts[index] + 1);
    return index;
}

// Linux XP2 RVA 0x2ba4dd0
void UnitManager::InitializeResourceCosts() {
    for (std::size_t i = 0; i < training.definitions.size(); ++i) {
        const auto cost = training.definitions[i].resource_cost;
        training.player.entries.at(i).resource_cost = cost ? AdjustWholeForGameSpeed(training.economic, *cost) : 0;
    }
}

// Keep both roster views available until after the last subscriber.
// Linux XP2 RVA 0x2c263f0
void ReleaseUnit(StartingUnit& unit, const UnitValidation* validation) {
    unit.SetModifierObject({});
    if (validation) (void)validation->CheckNoUnitReferences(&unit);
    unit.operations.queue.clear();
    unit.disabled_operations.reset();
    unit.archive.formation_changed = nullptr;
    unit.vision.plots.clear();
    player_operations::ReleaseArchaeology(unit.archaeology);
    unit.archive_id.reset();
    unit.archive = {};
}

// Linux XP2 RVA 0x2baa170
void UnitManager::Clear(GrantPlayer& player) {
    const auto capacity = player.UnitCapacity();
    while (!player.units.empty()) {
        auto it = player.units.begin();
        ReleaseUnit(it->second, player.grants ? player.grants->unit_validation : nullptr);
        player.movement.units.erase(it->first);
        player.units.erase(it);
    }
    player.movement.units.clear();
    auto& free = player.unit_slots.released;
    free.resize(capacity);
    for (std::size_t i = 0; i < capacity; ++i)
        free[i] = static_cast<std::uint16_t>(capacity - 1 - i);
    player.unit_slots.serial = 0;
}

// The backing stores survive the player slot. Only the unit manager's
// fields belong to this lifetime, not the other systems using those stores.
// Linux XP2 RVA 0x2ba2f90
void UnitManager::Construct() {
    owner.ConstructUnitSlots();
    parent = nullptr;
    archive_id = none;
    owner.peak_units = 0;
    promotions.unlimited.clear();
    owner.build_units.clear();
    auto& production = training.player;
    production.build_units.clear();
    no_settling = no_foreign_heal = no_neutral_heal = false;
    production.build_disabled.clear();
    production.entries.clear();
    wall_attack_by_class.clear();
    production.free_passes.clear();
    embark_passes.clear();
    owner.on_district.clear();
    extra_build = 0;
    extra_build_by_type.clear();
    extra_spread = embarked_modifier = upgrade_on_conquest = 0;
    promotions.selections.clear();
    promotions.proposed.clear();
    owner.base_promotions.clear();
    production.unlock_civics.fill(-1);
    production.unlock_techs.fill(-1);
    for (auto& domain : owner.formation_strength) domain[0] = domain[1] = 0;
    wall_attack = owner.album_sales_modifier = 0;
    production.banned = production.favored = PurchaseYield::none;
    production.favored_modifier_q8 = upgrade_cost_q8 = 0;
    fuel_demands.clear();
}

// Linux XP2 RVA 0x2ba40d0
void UnitManager::Destroy() {
    Uninitialize();
    owner.on_district.clear();
    training.player.build_disabled.clear();
    training.player.build_units.clear();
    owner.build_units.clear();
    promotions.unlimited.clear();
    owner.ReleaseUnitSlots();
    parent = nullptr;
}

// Linux XP2 RVA 0x2ba4510
void UnitManager::Uninitialize() {
    archive_id = none;
    Clear(owner);
    auto& production = training.player;
    production.entries.clear();
    extra_build_by_type.clear();
    wall_attack_by_class.clear();
    production.free_passes.clear();
    embark_passes.clear();
    promotions.selections.clear();
    promotions.proposed.clear();
    fuel_demands.clear();
    owner.base_promotions.clear();
}

// Linux XP2 RVA 0x2ba4620
void UnitManager::Reset(const TrainingTraits& traits, const BuildingCosts& era, std::size_t resources,
                        std::size_t promotion_classes, FormationUnlock corps, FormationUnlock army) {
    auto& production = training.player;
    const auto count = training.definitions.size();
    if (count != promotions.types.size()) throw std::invalid_argument("inconsistent unit definitions");
    Clear(owner);
    training.SetCanEverTrain(traits);
    if (!training.creation) owner.build_units = production.build_units;
    no_settling = no_foreign_heal = no_neutral_heal = false;
    // Costs and disabled flags are cleared, but XP2 only resizes the
    // multipliers and extra-copy arrays, preserving the common prefix.
    production.build_disabled.assign(count, false);
    production.entries.resize(count);
    for (auto& entry : production.entries) {
        entry.cost = entry.resource_cost = 0;
    }
    fuel_demands.assign(resources, 0);
    extra_build_by_type.resize(count);
    production.free_passes.clear();
    embark_passes.clear();
    wall_attack_by_class.resize(promotion_classes);
    owner.on_district.clear();
    extra_build = extra_spread = embarked_modifier = upgrade_on_conquest = 0;
    owner.peak_units = 0;
    for (const bool land : {true, false}) {
        if (corps.civic != -1) production.SetCorpsArmyUnlockCivic(land, true, corps.civic);
        if (corps.tech != -1) production.SetCorpsArmyUnlockTech(land, true, corps.tech);
        if (army.civic != -1) production.SetCorpsArmyUnlockCivic(land, false, army.civic);
        if (army.tech != -1) production.SetCorpsArmyUnlockTech(land, false, army.tech);
    }
    for (auto& domain : owner.formation_strength) domain[0] = domain[1] = 0;
    wall_attack = 0;
    production.banned = production.favored = PurchaseYield::none;
    production.favored_modifier_q8 = upgrade_cost_q8 = 0;
    Id multiplier = 256;
    if (count && era.EraIndex(era.configuration.start_era) != -1)
        multiplier = whole(static_cast<Id>(100u - era.GetProductionRate())) / 100;
    for (std::size_t i = 0; i < count; ++i) {
        const auto cost = AdjustWholeForGameSpeed(training.economic, training.definitions[i].cost);
        production.entries[i].cost = static_cast<Id>((std::int64_t{whole(cost)} * multiplier) >> 8) >> 8;
    }
    promotions.ResetPromotionChoices(owner);
    InitializeResourceCosts();
}

// Linux XP2 RVA 0x2ba6f70
bool GrantPlayer::HasBasePromotion(Id type, Id promotion) const {
    return std::ranges::any_of(base_promotions, [=](const auto& row) {
        return row.type == type && row.promotion == promotion;
    });
}

// Linux XP2 RVA 0x2ba6d00
bool GrantPlayer::ChangeBasePromotionCount(Id type, Id promotion, Id delta,
                                           PromotionCopyLocation location) {
    if (type == -1 || promotion == -1) return false;
    bool found = false;
    for (const auto row : base_promotions) {
        if (row.type != type || row.promotion != promotion) continue;
        found = true;
        // ADD followed by JLE uses signed overflow and zero flags. The result
        // lives only in the temporary, even when another duplicate follows.
        if (static_cast<std::int64_t>(row.count) + delta <= 0) {
            // XP2 passes the temporary to erase. At 0x2bab202 the move starts
            // one row past it, outside either allocation if the copy is lower.
            if (location == PromotionCopyLocation::below_storage)
                throw std::domain_error("XP2 base promotion erase would move unrelated storage");
            base_promotions.pop_back();
            return true;
        }
    }
    if (!found && delta > 0) {
        base_promotions.push_back({type, promotion, delta});
        return true;
    }
    return found;
}

// Linux XP2 RVA 0x2ba7120
std::vector<Id> StartingGrants::GetUnitBasePromotions(Id owner, Id type) {
    std::vector<Id> result;
    if (Definition(type)) {
        for (const auto& row : State(owner).base_promotions) {
            if (row.type == type) result.push_back(row.promotion);
        }
    }
    return result;
}

// Linux XP2 RVA 0x2ba6fd0
void StartingGrants::AssignBasePromotionsToUnits(Id owner) {
    for (auto& [id, unit] : State(owner).units) AssignBasePromotions(&unit);
}

// Linux XP2 RVA 0x2ba71d0
void StartingGrants::AssignBasePromotions(StartingUnit* unit) {
    if (!unit) return;
    const Id type = unit->type;
    auto& promotions = State(unit->owner).base_promotions;
    for (std::size_t i = 0; i < promotions.size(); ++i) {
        const auto row = promotions[i];
        if (row.type != type || row.count <= 0 || unit->promotions.contains(row.promotion)) continue;
        if (experience) GetExperience(*unit).SetPromotion(row.promotion);
        else unit->promotions.insert(row.promotion);
        Signal(GrantStep::promotion, unit->owner, unit, row.promotion);
    }
}

// Linux XP2 RVA 0x2c291e0
bool StartingGrants::CanHaveAbility(const StartingUnit& unit, Id index) const {
    if (static_cast<Hash>(unit.type) >= types.size() ||
        static_cast<Hash>(index) >= abilities.size()) return false;
    const auto& row = types[unit.type];
    const auto& ability = abilities[index];
    if (ability.all_units) return true;
    if (ability.all_combat_units && (row.combat > 0 || row.ranged > 0 || row.bombard > 0)) return true;
    const auto tags = unit_tags.find(unit.type);
    if (tags == unit_tags.end()) return false;
    for (auto tag : tags->second) {
        if (ability.tags.contains(tag)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c27260
void StartingGrants::AddInitialAbilities(StartingUnit& unit) {
    auto& state = unit.veteran;
    const Id count = static_cast<Id>(state.abilities.size());
    for (Id i = 0; i < count; ++i) {
        if (!CanHaveAbility(unit, i) || abilities[i].inactive) continue;
        const bool before = state.HasAbility(i);
        state.abilities[i] = static_cast<Id>(static_cast<Hash>(state.abilities[i]) + 1u);
        const bool after = state.HasAbility(i);
        if (before != after && game.game_attached && ability_signal)
            ability_signal(unit, i, after);
    }
}

// Linux XP2 RVA 0x26ae920
bool StartingGrants::AreSameOrReplacement(Id first, Id second) const {
    if (first == second) return true;
    const auto* a = Definition(first);
    const auto* b = Definition(second);
    return a && b && (std::ranges::find(a->replaced_by, second) != a->replaced_by.end() ||
                      std::ranges::find(b->replaced_by, first) != b->replaced_by.end());
}

// Linux XP2 RVA 0x26aea30
Id StartingGrants::GetUnitBaseLifespan(Id type) const {
    const auto* row = Definition(type);
    if (!row || !row->base_lifespan) return 0;
    if (duration_speed) return duration_speed->AdjustForGameSpeed(*row->base_lifespan, 0x50b150fa);
    return eras::ScaleByPercentageClamped(*row->base_lifespan, AdjustForGameSpeed(100));
}

// Linux XP2 RVA 0x2c23dc0
void StartingGrants::ResetUnit(StartingUnit& unit) {
    auto& moving = State(unit.owner).movement.units.at(unit.id);
    unit.veteran.abilities.assign(abilities.size(), 0);
    moving.invalid_terrain.assign(terrain_count, false);
    moving.ignore_terrain.assign(terrain_count, false);
    moving.ignore_feature.assign(feature_count, false);
    unit.points_per_kill.assign(person_class_count, 0);
    unit.points_per_strength.assign(person_class_count, 0);
    unit.bypass_classes.clear();
    unit.wall_attack_classes.clear();
    unit.bypass_order.clear();
    unit.wall_attack_order.clear();
    unit.EditArchaeology().Reset();
    unit.EditEspionage().espionage_operation = -1;
    if (experience) GetExperience(unit).Reset();
    else {
        unit.promotions.clear();
        unit.stored_promotions = 0;
        unit.citizen_name = -1;
    }
    unit.veteran_name.clear();
    unit.ResetGreatPerson();
    const auto* type = unit.GetDefinition(*this);
    if (type) unit.religion.Reset(moving, *type);
    else unit.religion.Reset(moving, {});
    unit.EditTrade().Reset();
    unit.hero_ranged_modifier = 0;
    heroes::RosterHero{&unit}.Reset();
    if (component) component(UnitComponent::reset, unit);
    unit.disabled_operations.reset();
    if (operation_definitions) {
        auto& blocked = unit.disabled_operations.emplace(
            *operation_definitions, std::vector<bool>(operation_definitions->size()));
        for (const auto& [hash, disabled] : operation_overrides) {
            const auto index = operation_definitions->FindIndex(hash);
            if (blocked.IsValidIndex(index)) blocked.values[index] = disabled;
        }
    }
}

// Component callbacks supply separate subsystem stores. AI roles are outside the simulator.
// Linux XP2 RVA 0x2c26ab0
bool StartingGrants::InitializeUnit(StartingUnit& unit, bool starts_levied, bool scratch) {
    auto& player = State(unit.GetOwner());
    auto& moving = player.movement.units.at(unit.GetID());
    moving = {};
    unit.controller = none;
    unit.unresolved_formation.reset();
    unit.InitializeCommon(*this, static_cast<Hash>(unit.GetType()), moving);
    const auto* definition = unit.GetDefinition(*this);
    unit.military_formation = definition && definition->combat > 0 ? 0 : -1;
    unit.health = {.owner = unit.owner, .id = unit.id};
    unit.health.barbarian = unit.IsBarbarian(game);
    unit.operations.timer = unit.operations.fortify_turns = 0;
    unit.operations.SetNeedsMovementCompletion(false);
    unit.SetAiPlanner(nullptr);
    unit.SetExertsZOC(false);
    unit.barbarian_tribe = -1;
    unit.barbarian_target = -1;
    unit.dominant_on_conquer = false;
    unit.air_slot_modifier = 0;
    unit.hidden_before_forfeit = unit.hidden_visibility_forfeited = false;
    unit.ignore_resource_maintenance = false;
    unit.action_charges = 0;
    unit.veteran.discount = 0;
    unit.levied = starts_levied;
    unit.vision.through_features = unit.vision.through_terrain = false;
    unit.EditHealthModifiers().Reset(moving);
    unit.health.religious_healing.Reset();
    unit_sight::SightModifiers::Reset(unit);
    unit_state::AttackRangeModifiers{unit}.Reset();
    moving.movement_owner = &player;
    if (game.player_lifecycle.diplomacy)
        moving.modifiers.diplomacy = game.players.at(unit.owner).GetDiplomacy();
    moving.owner = moving.original_owner = unit.owner;
    moving.type = unit.type;
    moving.attacks_remaining = moving.GetMaxNumAttacks();
    unit.SetCanAttackAfterMoving(true);
    ResetUnit(unit);
    if (!definition) {
        unit_sight::SightModifiers::SetSightRange(unit, 3);
        moving.remaining_q8 = whole(2);
        return true;
    }
    const auto& type = *definition;
    moving.combat = unit.health.combat = type.combat;
    moving.ranged_combat = type.ranged;
    moving.bombard_combat = type.bombard;
    moving.base_moves = movement::GetBaseMoves(type);
    moving.can_capture = type.capture;
    moving.can_attack = type.attack;
    unit_sight::SightModifiers::SetSightRange(unit, type.sight);
    unit.range = type.range;
    moving.remaining_q8 = whole(moving.GetMaxMoves());
    unit.build_charges = movement::GetBuildCharges(type);
    unit.park_charges = type.park_charges;
    unit.disaster_charges = type.disaster_charges;
    unit.religion.Initialize(unit, moving, type);
    if (component) component(UnitComponent::rock_band, unit);
    heroes::RosterHero{}.Initialize(unit);
    if (component) component(UnitComponent::hero, unit);
    if (type.archaeologist) {
        unit.EditArchaeology().Initialize(unit.id);
        if (component) component(UnitComponent::archaeology, unit);
    }
    if (component && type.spy) component(UnitComponent::espionage, unit);
    unit.SetExertsZOC(type.zoc);
    unit.SetActionCharges(type.action_charges);
    SetInvalidTerrain(moving, 16);
    AddInitialAbilities(unit);
    Signal(GrantStep::initial_abilities, unit.owner, &unit);
    AssignBasePromotions(&unit);
    if (unit_progression::GetInitialLevel(type) >= 2 && !scratch) {
        if (experience) {
            auto& xp = GetExperience(unit);
            xp.ChangeExperience(xp.GetExperienceForNextLevel());
        }
        Signal(GrantStep::initial_experience, unit.owner, &unit);
    }
    const auto hero = std::ranges::find(hero_types, type.hash);
    const auto hero_class = hero_manager ? hero_manager->GetUnitHeroClassType(unit.type)
        : hero == hero_types.end() ? -1 : static_cast<Id>(hero - hero_types.begin());
    if (hero_class != -1) {
        if (hero_manager) heroes::RosterHero{&unit}.Set(hero_class, *hero_manager);
        else {
            unit.hero_class = hero_class;
            unit.health.hero = true;
        }
        if (component) component(UnitComponent::set_hero, unit);
    }
    if (const Id turns = GetUnitBaseLifespan(unit.type); turns > 0) {
        unit.lifespan = turns;
        unit.EditDynamicProperties()[0xb16c65f9].Set(turns);
    }
    return true;
}

// Linux XP2 RVA 0x2b04e20
void StartingGrants::CreateFormation(StartingUnit& unit) {
    auto& state = State(unit.owner);
    auto& roster = state.movement;
    auto& member = roster.units.at(unit.id);
    if (member.formation && !formations)
        throw std::logic_error("reattaching a unit requires the formation manager");
    if (roster.formations.size() >= 0x10000) return;
    const auto id = roster.formations.slots.Allocate(roster.formations.size());
    auto [entry, inserted] = roster.formations.try_emplace(id);
    if (!inserted) throw std::logic_error("formation slot already in use");
    auto& group = entry->second;
    group.Initialize(roster.formations.owner);
    group.id = id;
    if (formations) {
        formations->AddUnit(unit.owner, id, unit.id);
    } else {
        // A newly allocated empty formation always accepts its first live unit.
        group.members.push_back(unit.id);
        AssignFormation(unit, member, id);
        roster.UpdateAttributes(id, reports);
    }
    group.GetAutoArchive() = group.GetComponentID().GetBits();
}

// Linux XP2 RVA 0x2ba4f30
StartingUnit* StartingGrants::Create(Id owner, Hash hash, Hash city, UnitParameters params) {
    const auto* def = FindUnitDefinition(hash);
    if (!def) return nullptr;
    auto& state = State(owner);
    auto& roster = state.movement;
    StartingUnit* unit = nullptr;
    if (state.units.size() < 0x10000 && !state.FindByID(params.id)) {
        const auto& player = owner == Initializer::scratch_id ? game.scratch_player : game.players.at(owner);
        if (!formations && roster.formations.Find(params.formation))
            throw std::logic_error("joining a formation requires the formation manager");
        if (params.id != none && roster.units.contains(params.id))
            throw std::logic_error("unit slot already in use");
        unit = params.id == none ? state.AddUnitSlot() : state.AddUnitSlotAt(params.id);
        const auto id = unit->id;
        unit->type = static_cast<Id>(def - types.data());
        unit->GetAutoArchive() = unit_lifetime::GetComponentID(*unit).GetBits();
        auto& moving = roster.units.at(id);
        if (InitializeUnit(*unit, params.starts_levied, player.IsScratch())) {
            state.peak_units = std::max(state.peak_units, static_cast<Hash>(state.units.size()));
            if (params.formation != none && formations) {
                if (const auto* match = roster.formations.Find(params.formation))
                    formations->AddUnit(owner, match->GetID(), id);
            }
            if (!moving.formation) CreateFormation(*unit);
            if (moving.formation) roster.RestoreMovement(*moving.formation, reports);
            if (!params.do_not_name && (def->spy || def->archaeologist) && !player.IsScratch()) {
                const Id name = GetNextCitizenNameIndex(owner, 0);
                if (experience) GetExperience(*unit).SetVeteranName(name);
                else unit->citizen_name = name;
            }
        } else {
            state.RemoveUnitSlot(id);
            unit = nullptr;
        }
    }
    Signal(GrantStep::game_unit, owner, unit, static_cast<Id>(city));
    Signal(GrantStep::player_unit, owner, unit);
    return unit;
}

// Linux XP2 RVA 0x26aefa0
StartingUnit* StartingGrants::InitUnit(Id owner, PlotCoord location, Hash hash, Hash city) {
    auto* unit = Create(owner, hash, city);
    if (unit && location.IsValid()) Set(*unit, location, true);
    return unit;
}

// Linux XP2 RVA 0x26aef20
StartingUnit* StartingGrants::InitUnit(Id owner, Id type, PlotCoord location) {
    const auto* def = FindUnitDefinition(static_cast<Hash>(type));
    return def ? InitUnit(owner, location, def->hash) : nullptr;
}

// Linux XP2 RVA 0x26aeeb0
StartingUnit* StartingGrants::InitUnitByName(Id owner, const char* name, PlotCoord location) {
    return InitUnit(owner, location, MakeHash(name));
}

// Linux XP2 RVA 0x2b2b000
void StartingGrants::InitializeStartingState(Id owner) {
    const auto& player = game.players.at(owner);
    const Id era = player.era;
    if (era == -1) return;
    const auto& rules = eras.at(era);
    const auto start = player.location;
    auto& state = State(owner);
    state.treasury.ChangeGoldBalance(whole(AdjustForGameSpeed(rules.gold)));
    state.religion.ChangeFaithBalance(whole(AdjustForGameSpeed(rules.faith)), faith, faith_effects);
    const auto chronology = game.config.eras.at(era).chronology;
    BoostCivics(owner);
    BoostTechs(owner);
    if (chronology >= 2) {
        SetAllTechsByPreviousEra(owner, era);
        SetAllCivicsByPreviousEra(owner, era);
    }

    const auto& slot = game.config.slots[owner];
    const bool is_major = slot.IsMajor();
    const bool has_objects = !state.units.empty() || player.first_unit || player.settler ||
        !player.city_order.empty() || player.capital;
    if (!has_objects && (is_major || Find("UNIT_SETTLER"))) {
        bool first = true;
        if (!is_major) {
            if (auto* unit = InitUnitByName(owner, "UNIT_SETTLER", start)) {
                Signal(GrantStep::starting_unit, owner, unit);
            }
        }
        for (const auto& row : is_major ? rules.major_units : rules.minor_bonus) {
            if (is_major && slot.IsHuman() && row.ai_only) continue;
            const auto* type = Definition(row.unit);
            if (!type) continue;
            const auto count = quantity(row, player.difficulty);
            if (!count) continue;
            if (row.on_district) {
                state.ChangeAddOnDistrictFounding(*row.on_district, type->hash, *count);
                continue;
            }
            for (Id n = 0; n < *count; ++n) {
                Id build = row.unit;
                if (is_major && GetAvailableUpgrade(owner, *type) != -1) {
                    build = GetAvailableUpgrade(owner, *type);
                }
                auto* unit = InitUnit(owner, state.GetBuildUnit(build), start);
                if (!unit) {
                    if (is_major) continue;
                    throw std::invalid_argument("invalid minor bonus unit");
                }
                // Only the first successfully created major unit bypasses
                // both the alternate-location check and the extra game signal.
                if (is_major && first) {
                    first = false;
                    continue;
                }
                if (!is_major || row.not_start_tile || (!type->trader && Conflict(*unit, start, unit->layer))) {
                    PlotCoord destination = invalid;
                    if (IsValidLocation(*unit, start, 0x20, &destination, is_major ? 2 : 1) == 2) {
                        Set(*unit, destination, false);
                    }
                }
                Signal(GrantStep::starting_unit, owner, unit);
            }
        }
    }
    state.UpdateMaxMeleeStrengthTrained(is_major ? rules.major_melee : rules.minor_melee);
    state.UpdateMaxRangedStrengthTrained(is_major ? rules.major_ranged : rules.minor_ranged);
    if (is_major && rules.diplo_vp) {
        const auto delta = whole(*rules.diplo_vp);
        state.other_diplo_vp_q8 = static_cast<Id>(static_cast<Hash>(state.other_diplo_vp_q8) + delta);
        if (state.statistics) {
            state.statistics->ChangeDiplomaticVictoryPointsBasedOnTooltip(
                "LOC_DVP_TOOLTIP_OTHER_SOURCES", *rules.diplo_vp);
        } else {
            Signal(GrantStep::diplo_vp, owner, nullptr, *rules.diplo_vp);
        }
    }
    for (const auto& gov : rules.governments) {
        if (gov.id == -1 || gov.change) continue;
        const policies::Context context{policies, civics, state.culture, techs, state.techs,
            game.GetCurrentGameTurn(), ConfiguredEra(), player.era};
        state.policies.SetCurrentGovernment(context, gov.id, state.policy_observer);
    }
    for (Id civic : rules.starting_civics) {
        if (civic != -1) state.culture.SetProgressingCivic(civics, civic, civics::InsertMode::Replace);
    }
}

} // namespace c6::initialization

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>
// XP2 pending 0x2247660
c6::initialization::StartingGrants::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247660: xorps  xmm0,xmm0
    0x2247663: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247667: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224766b: movups XMMWORD PTR [rdi],xmm0
    0x224766e: ret
    */
    throw "TODO: reconstruct 0x2247660";
}
// XP2 pending 0x2247b50
c6::initialization::StartingGrants::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247b50: push   rbx
    0x2247b51: mov    rbx,rdi
    0x2247b54: call   1e2c330 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::clear()@plt>
    0x2247b59: lea    rdi,[rbx+0x18]
    0x2247b5d: call   1f8e8d0 <std::__1::__vector_base<GameCore::Definition::Unit*, std::__1::allocator<GameCore::Definition::Unit*> >::~__vector_base()@plt>
    0x2247b62: mov    rdi,rbx
    0x2247b65: pop    rbx
    0x2247b66: jmp    1f8e8d0 <std::__1::__vector_base<GameCore::Definition::Unit*, std::__1::allocator<GameCore::Definition::Unit*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247b50";
}
// XP2 pending 0x22a5c30
void c6::initialization::StartingGrants::clear() {
    /* XP2 assembly
    0x22a5c30: push   r15
    0x22a5c32: push   r14
    0x22a5c34: push   rbx
    0x22a5c35: mov    r14,rdi
    0x22a5c38: mov    rbx,QWORD PTR [r14]
    0x22a5c3b: mov    r15,QWORD PTR [r14+0x8]
    0x22a5c3f: cmp    rbx,r15
    0x22a5c42: je     22a5c67
    0x22a5c44: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5c50: mov    rdi,QWORD PTR [rbx]
    0x22a5c53: test   rdi,rdi
    0x22a5c56: je     22a5c5e
    0x22a5c58: mov    rax,QWORD PTR [rdi]
    0x22a5c5b: call   QWORD PTR [rax+0x8]
    0x22a5c5e: add    rbx,0x8
    0x22a5c62: cmp    r15,rbx
    0x22a5c65: jne    22a5c50
    0x22a5c67: mov    rax,QWORD PTR [r14]
    0x22a5c6a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a5c6e: mov    QWORD PTR [r14+0x8],rax
    0x22a5c72: mov    QWORD PTR [r14+0x20],rcx
    0x22a5c76: pop    rbx
    0x22a5c77: pop    r14
    0x22a5c79: pop    r15
    0x22a5c7b: ret
    */
    throw "TODO: reconstruct 0x22a5c30";
}
// XP2 pending 0x230f6b0
void c6::initialization::StartingGrants::reserve(uint32_t count) {
    /* XP2 assembly
    0x230f6b0: push   r14
    0x230f6b2: push   rbx
    0x230f6b3: push   rax
    0x230f6b4: mov    rbx,rdi
    0x230f6b7: mov    r14d,esi
    0x230f6ba: mov    rsi,r14
    0x230f6bd: call   1e7db60 <std::__1::vector<GameCore::Definition::Unit*, std::__1::allocator<GameCore::Definition::Unit*> >::reserve(unsigned long)@plt>
    0x230f6c2: add    rbx,0x18
    0x230f6c6: mov    rdi,rbx
    0x230f6c9: mov    rsi,r14
    0x230f6cc: add    rsp,0x8
    0x230f6d0: pop    rbx
    0x230f6d1: pop    r14
    0x230f6d3: jmp    1e7db60 <std::__1::vector<GameCore::Definition::Unit*, std::__1::allocator<GameCore::Definition::Unit*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x230f6b0";
}
// XP2 pending 0x230f6f0
void c6::initialization::StartingGrants::push_back(GameCore::Definition::Unit * value) {
    /* XP2 assembly
    0x230f6f0: push   r14
    0x230f6f2: push   rbx
    0x230f6f3: push   rax
    0x230f6f4: mov    rbx,rdi
    0x230f6f7: mov    QWORD PTR [rsp],rsi
    0x230f6fb: test   rsi,rsi
    0x230f6fe: je     230f748
    0x230f700: mov    rax,QWORD PTR [rbx+0x8]
    0x230f704: cmp    rax,QWORD PTR [rbx+0x10]
    0x230f708: jae    230f718
    0x230f70a: mov    rcx,QWORD PTR [rsp]
    0x230f70e: mov    QWORD PTR [rax],rcx
    0x230f711: add    QWORD PTR [rbx+0x8],0x8
    0x230f716: jmp    230f723
    0x230f718: mov    rsi,rsp
    0x230f71b: mov    rdi,rbx
    0x230f71e: call   1ed3260 <void std::__1::vector<GameCore::Definition::Unit*, std::__1::allocator<GameCore::Definition::Unit*> >::__emplace_back_slow_path<GameCore::Definition::Unit*&>(GameCore::Definition::Unit*&)@plt>
    0x230f723: mov    rdi,QWORD PTR [rbx+0x18]
    0x230f727: mov    rsi,QWORD PTR [rbx+0x20]
    0x230f72b: lea    rbx,[rbx+0x18]
    0x230f72f: mov    r14,rsp
    0x230f732: mov    rdx,r14
    0x230f735: call   1fb7260 <std::__1::__wrap_iter<GameCore::Definition::Unit**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Unit**>, GameCore::Definition::Unit*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::push_back(GameCore::Definition::Unit*)::{lambda(GameCore::Definition::Unit const*, GameCore::Definition::Unit const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Unit**>, std::__1::__wrap_iter<GameCore::Definition::Unit**>, GameCore::Definition::Unit* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::push_back(GameCore::Definition::Unit*)::{lambda(GameCore::Definition::Unit const*, GameCore::Definition::Unit const*)#1})@plt>
    0x230f73a: mov    rdi,rbx
    0x230f73d: mov    rsi,rax
    0x230f740: mov    rdx,r14
    0x230f743: call   1f51410 <std::__1::__wrap_iter<GameCore::Definition::Unit**> std::__1::vector<GameCore::Definition::Unit*, std::__1::allocator<GameCore::Definition::Unit*> >::emplace<GameCore::Definition::Unit*&>(std::__1::__wrap_iter<GameCore::Definition::Unit* const*>, GameCore::Definition::Unit*&)@plt>
    0x230f748: add    rsp,0x8
    0x230f74c: pop    rbx
    0x230f74d: pop    r14
    0x230f74f: ret
    */
    throw "TODO: reconstruct 0x230f6f0";
}
// XP2 pending 0x231ec80
c6::initialization::StartingGrants::iterator c6::initialization::StartingGrants::begin() {
    /* XP2 assembly
    0x231ec80: mov    rax,QWORD PTR [rdi]
    0x231ec83: ret
    */
    throw "TODO: reconstruct 0x231ec80";
}
// XP2 pending 0x1fe2660
c6::initialization::StartingGrants::const_iterator c6::initialization::StartingGrants::begin() const {
    /* XP2 assembly
    0x1fe2660: mov    rax,QWORD PTR [rdi]
    0x1fe2663: ret
    */
    throw "TODO: reconstruct 0x1fe2660";
}
// XP2 pending 0x231ec90
c6::initialization::StartingGrants::iterator c6::initialization::StartingGrants::end() {
    /* XP2 assembly
    0x231ec90: mov    rax,QWORD PTR [rdi+0x8]
    0x231ec94: ret
    */
    throw "TODO: reconstruct 0x231ec90";
}
// XP2 pending 0x1fe2670
c6::initialization::StartingGrants::const_iterator c6::initialization::StartingGrants::end() const {
    /* XP2 assembly
    0x1fe2670: mov    rax,QWORD PTR [rdi+0x8]
    0x1fe2674: ret
    */
    throw "TODO: reconstruct 0x1fe2670";
}
// XP2 pending 0x2114a20
const GameCore::Definition::Unit * c6::initialization::StartingGrants::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2114a20: push   rbp
    0x2114a21: push   r15
    0x2114a23: push   r14
    0x2114a25: push   rbx
    0x2114a26: push   rax
    0x2114a27: mov    r15d,esi
    0x2114a2a: mov    rbx,QWORD PTR [rdi]
    0x2114a2d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2114a31: xor    r14d,r14d
    0x2114a34: cmp    rbx,rbp
    0x2114a37: je     2114a5b
    0x2114a39: nop    DWORD PTR [rax+0x0]
    0x2114a40: mov    rdi,QWORD PTR [rbx]
    0x2114a43: call   1f69140 <GameCore::Definition::Unit::GetDatabaseRowId() const@plt>
    0x2114a48: cmp    eax,r15d
    0x2114a4b: je     2114a58
    0x2114a4d: add    rbx,0x8
    0x2114a51: cmp    rbp,rbx
    0x2114a54: jne    2114a40
    0x2114a56: jmp    2114a5b
    0x2114a58: mov    r14,QWORD PTR [rbx]
    0x2114a5b: mov    rax,r14
    0x2114a5e: add    rsp,0x8
    0x2114a62: pop    rbx
    0x2114a63: pop    r14
    0x2114a65: pop    r15
    0x2114a67: pop    rbp
    0x2114a68: ret
    */
    throw "TODO: reconstruct 0x2114a20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::LayeredPlotCoord
// XP2 pending 0x2807b20
c6::initialization::LayeredPlotCoord::LayeredPlotCoord(const GameCore::LayeredPlotCoord & rhs) {
    /* XP2 assembly
    0x2807b20: push   r14
    0x2807b22: push   rbx
    0x2807b23: push   rax
    0x2807b24: mov    rbx,rsi
    0x2807b27: mov    r14,rdi
    0x2807b2a: mov    esi,DWORD PTR [rbx]
    0x2807b2c: mov    edx,DWORD PTR [rbx+0x4]
    0x2807b2f: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x2807b34: mov    eax,DWORD PTR [rbx+0x8]
    0x2807b37: mov    DWORD PTR [r14+0x8],eax
    0x2807b3b: add    rsp,0x8
    0x2807b3f: pop    rbx
    0x2807b40: pop    r14
    0x2807b42: ret
    */
    throw "TODO: reconstruct 0x2807b20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::SparseComponentIDGrid
// XP2 pending 0x2a4df00
c6::initialization::UnitLayer::UnitLayer() {
    /* XP2 assembly
    0x2a4df00: xorps  xmm0,xmm0
    0x2a4df03: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2a4df07: movups XMMWORD PTR [rdi],xmm0
    0x2a4df0a: ret
    */
    throw "TODO: reconstruct 0x2a4df00";
}
// XP2 pending 0x2a4df90
c6::initialization::UnitLayer::~UnitLayer() {
    /* XP2 assembly
    0x2a4df90: push   rax
    0x2a4df91: call   1ea93b0 <GameCore::Map::SparseComponentIDGrid::Destroy()@plt>
    0x2a4df96: pop    rax
    0x2a4df97: ret
    0x2a4df98: mov    rdi,rax
    0x2a4df9b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2a4df90";
}
// XP2 pending 0x2a4e0c0
GameCore::Map::ComponentIDFixedVector * c6::initialization::UnitLayer::Add(int iX, int iY) {
    /* XP2 assembly
    0x2a4e0c0: push   r14
    0x2a4e0c2: push   rbx
    0x2a4e0c3: push   rax
    0x2a4e0c4: mov    rbx,rdi
    0x2a4e0c7: imul   edx,DWORD PTR [rbx]
    0x2a4e0ca: add    edx,esi
    0x2a4e0cc: cmp    edx,DWORD PTR [rbx+0x8]
    0x2a4e0cf: jae    2a4e0f4
    0x2a4e0d1: mov    rax,QWORD PTR [rbx+0x10]
    0x2a4e0d5: mov    r14d,edx
    0x2a4e0d8: mov    rax,QWORD PTR [rax+r14*8]
    0x2a4e0dc: test   rax,rax
    0x2a4e0df: jne    2a4e0f6
    0x2a4e0e1: mov    rdi,QWORD PTR [rbx+0x18]
    0x2a4e0e5: call   1ea2000 <Types::BlockAllocator<GameCore::Map::ComponentIDFixedVector, 4096, Platform::StaticHeapAllocator<51, 0>, 8>::Alloc()@plt>
    0x2a4e0ea: mov    rcx,QWORD PTR [rbx+0x10]
    0x2a4e0ee: mov    QWORD PTR [rcx+r14*8],rax
    0x2a4e0f2: jmp    2a4e0f6
    0x2a4e0f4: xor    eax,eax
    0x2a4e0f6: add    rsp,0x8
    0x2a4e0fa: pop    rbx
    0x2a4e0fb: pop    r14
    0x2a4e0fd: ret
    */
    throw "TODO: reconstruct 0x2a4e0c0";
}
// XP2 pending 0x2a4de10
void c6::initialization::UnitLayer::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2a4de10: push   rbp
    0x2a4de11: push   r15
    0x2a4de13: push   r14
    0x2a4de15: push   r13
    0x2a4de17: push   r12
    0x2a4de19: push   rbx
    0x2a4de1a: sub    rsp,0x18
    0x2a4de1e: mov    rbx,rsi
    0x2a4de21: mov    r14,rdi
    0x2a4de24: lea    rsi,[rsp+0x14]
    0x2a4de29: mov    rdi,rbx
    0x2a4de2c: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2a4de31: lea    r15,[r14+0xc]
    0x2a4de35: mov    rdi,rbx
    0x2a4de38: mov    rsi,r15
    0x2a4de3b: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x2a4de40: lea    rsi,[r14+0x8]
    0x2a4de44: mov    rdi,rbx
    0x2a4de47: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x2a4de4c: cmp    DWORD PTR [r14+0xc],0x0
    0x2a4de51: je     2a4dee9
    0x2a4de57: xor    r13d,r13d
    0x2a4de5a: nop    WORD PTR [rax+rax*1+0x0]
    0x2a4de60: mov    rdi,rbx
    0x2a4de63: lea    rsi,[rsp+0xc]
    0x2a4de68: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x2a4de6d: mov    rdi,rbx
    0x2a4de70: lea    rsi,[rsp+0x10]
    0x2a4de75: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x2a4de7a: mov    rax,QWORD PTR [r14+0x10]
    0x2a4de7e: mov    ecx,DWORD PTR [rsp+0xc]
    0x2a4de82: mov    rbp,QWORD PTR [rax+rcx*8]
    0x2a4de86: test   rbp,rbp
    0x2a4de89: jne    2a4dea3
    0x2a4de8b: mov    rdi,QWORD PTR [r14+0x18]
    0x2a4de8f: call   1ea2000 <Types::BlockAllocator<GameCore::Map::ComponentIDFixedVector, 4096, Platform::StaticHeapAllocator<51, 0>, 8>::Alloc()@plt>
    0x2a4de94: mov    rbp,rax
    0x2a4de97: mov    rax,QWORD PTR [r14+0x10]
    0x2a4de9b: mov    ecx,DWORD PTR [rsp+0xc]
    0x2a4de9f: mov    QWORD PTR [rax+rcx*8],rbp
    0x2a4dea3: mov    esi,DWORD PTR [rsp+0x10]
    0x2a4dea7: mov    rdi,rbp
    0x2a4deaa: call   1efc290 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::resize(unsigned long)@plt>
    0x2a4deaf: mov    rdi,rbp
    0x2a4deb2: call   1f49e40 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin()@plt>
    0x2a4deb7: mov    r12,rax
    0x2a4deba: jmp    2a4decf
    0x2a4debc: nop    DWORD PTR [rax+0x0]
    0x2a4dec0: mov    rdi,rbx
    0x2a4dec3: mov    rsi,r12
    0x2a4dec6: call   1fa2730 <Serialization::operator>>(Serialization::IStream&, GameCore::Player::ComponentID&)@plt>
    0x2a4decb: add    r12,0x8
    0x2a4decf: mov    rdi,rbp
    0x2a4ded2: call   1e29000 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end()@plt>
    0x2a4ded7: cmp    r12,rax
    0x2a4deda: jne    2a4dec0
    0x2a4dedc: add    r13d,0x1
    0x2a4dee0: cmp    r13d,DWORD PTR [r15]
    0x2a4dee3: jb     2a4de60
    0x2a4dee9: add    rsp,0x18
    0x2a4deed: pop    rbx
    0x2a4deee: pop    r12
    0x2a4def0: pop    r13
    0x2a4def2: pop    r14
    0x2a4def4: pop    r15
    0x2a4def6: pop    rbp
    0x2a4def7: ret
    */
    throw "TODO: reconstruct 0x2a4de10";
}
// XP2 pending 0x2a4db70
void c6::initialization::UnitLayer::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x2a4db70: push   rbp
    0x2a4db71: push   r15
    0x2a4db73: push   r14
    0x2a4db75: push   r13
    0x2a4db77: push   r12
    0x2a4db79: push   rbx
    0x2a4db7a: push   rax
    0x2a4db7b: mov    r12,rsi
    0x2a4db7e: mov    rbx,rdi
    0x2a4db81: lea    rsi,[rip+0x5089c4]        # 2f5654c <GameCore::Map::SparseComponentIDGrid_CurrentVersion>
    0x2a4db88: mov    rdi,r12
    0x2a4db8b: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2a4db90: lea    rsi,[rbx+0xc]
    0x2a4db94: mov    rdi,r12
    0x2a4db97: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x2a4db9c: lea    rsi,[rbx+0x8]
    0x2a4dba0: mov    rdi,r12
    0x2a4dba3: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x2a4dba8: mov    ebp,DWORD PTR [rbx+0x4]
    0x2a4dbab: imul   ebp,DWORD PTR [rbx]
    0x2a4dbae: mov    DWORD PTR [rsp],0x0
    0x2a4dbb5: test   ebp,ebp
    0x2a4dbb7: je     2a4dc3d
    0x2a4dbbd: mov    r14,QWORD PTR [rbx+0x10]
    0x2a4dbc1: lea    r15,[rsp+0x4]
    0x2a4dbc6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2a4dbd0: mov    r13,QWORD PTR [r14]
    0x2a4dbd3: test   r13,r13
    0x2a4dbd6: je     2a4dc2c
    0x2a4dbd8: mov    rdi,r12
    0x2a4dbdb: mov    rsi,rsp
    0x2a4dbde: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x2a4dbe3: mov    rdi,r13
    0x2a4dbe6: call   1f28b90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::size() const@plt>
    0x2a4dbeb: mov    DWORD PTR [rsp+0x4],eax
    0x2a4dbef: mov    rdi,r12
    0x2a4dbf2: mov    rsi,r15
    0x2a4dbf5: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x2a4dbfa: mov    rdi,r13
    0x2a4dbfd: call   1f49e40 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin()@plt>
    0x2a4dc02: mov    rbx,rax
    0x2a4dc05: jmp    2a4dc1f
    0x2a4dc07: nop    WORD PTR [rax+rax*1+0x0]
    0x2a4dc10: mov    rdi,r12
    0x2a4dc13: mov    rsi,rbx
    0x2a4dc16: call   1f446f0 <Serialization::operator<<(Serialization::OStream&, GameCore::Player::ComponentID const&)@plt>
    0x2a4dc1b: add    rbx,0x8
    0x2a4dc1f: mov    rdi,r13
    0x2a4dc22: call   1e29000 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end()@plt>
    0x2a4dc27: cmp    rbx,rax
    0x2a4dc2a: jne    2a4dc10
    0x2a4dc2c: add    r14,0x8
    0x2a4dc30: mov    eax,DWORD PTR [rsp]
    0x2a4dc33: add    eax,0x1
    0x2a4dc36: mov    DWORD PTR [rsp],eax
    0x2a4dc39: cmp    eax,ebp
    0x2a4dc3b: jb     2a4dbd0
    0x2a4dc3d: add    rsp,0x8
    0x2a4dc41: pop    rbx
    0x2a4dc42: pop    r12
    0x2a4dc44: pop    r13
    0x2a4dc46: pop    r14
    0x2a4dc48: pop    r15
    0x2a4dc4a: pop    rbp
    0x2a4dc4b: ret
    */
    throw "TODO: reconstruct 0x2a4db70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::SparseComponentIDGridEntry
// XP2 pending 0x2a4f050
c6::initialization::UnitLayer::UnitLayer(uint uiID, GameCore::Map::SparseComponentIDGrid * pkGrid) {
    /* XP2 assembly
    0x2a4f050: mov    DWORD PTR [rdi],esi
    0x2a4f052: mov    QWORD PTR [rdi+0x8],rdx
    0x2a4f056: ret
    */
    throw "TODO: reconstruct 0x2a4f050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::UnitContainer
// XP2 pending 0x2a4e240
c6::initialization::UnitContainer::~UnitContainer() {
    /* XP2 assembly
    0x2a4e240: push   rbx
    0x2a4e241: mov    rbx,rdi
    0x2a4e244: call   1e929f0 <GameCore::Map::UnitContainer::DestroyLayers()@plt>
    0x2a4e249: lea    rdi,[rbx+0x88]
    0x2a4e250: call   1e65390 <Types::CustomBlockAllocator<Types::DefaultBlockAllocatorElement<GameCore::Map::ComponentIDFixedVector>, 4096, Platform::StaticHeapAllocator<51, 0>, 8>::~CustomBlockAllocator()@plt>
    0x2a4e255: lea    rdi,[rbx+0x70]
    0x2a4e259: call   1eefbb0 <Types::Vector<GameCore::Map::SparseComponentIDGridEntry, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2a4e25e: add    rbx,0x8
    0x2a4e262: mov    rdi,rbx
    0x2a4e265: pop    rbx
    0x2a4e266: jmp    1e33e30 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x2a4e240";
}
// XP2 pending 0x2a4e2d0
c6::initialization::UnitContainer::UnitContainer(const GameCore::Map::UnitContainer & rhs) {
    /* XP2 assembly
    0x2a4e2d0: push   r15
    0x2a4e2d2: push   r14
    0x2a4e2d4: push   r13
    0x2a4e2d6: push   r12
    0x2a4e2d8: push   rbx
    0x2a4e2d9: mov    r12,rsi
    0x2a4e2dc: mov    rbx,rdi
    0x2a4e2df: mov    QWORD PTR [rbx],0x0
    0x2a4e2e6: lea    r14,[rbx+0x8]
    0x2a4e2ea: mov    rdi,r14
    0x2a4e2ed: call   1e4af10 <GameCore::Map::ComponentIDFixedVector::ComponentIDFixedVector()@plt>
    0x2a4e2f2: lea    r15,[rbx+0x70]
    0x2a4e2f6: mov    rdi,r15
    0x2a4e2f9: call   1e358e0 <Types::Vector<GameCore::Map::SparseComponentIDGridEntry, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2a4e2fe: lea    r13,[rbx+0x88]
    0x2a4e305: mov    rdi,r13
    0x2a4e308: call   1ee0c30 <Types::BlockAllocator<GameCore::Map::ComponentIDFixedVector, 4096, Platform::StaticHeapAllocator<51, 0>, 8>::BlockAllocator(Platform::StaticHeapAllocator<51, 0>)@plt>
    0x2a4e30d: mov    rdi,rbx
    0x2a4e310: mov    rsi,r12
    0x2a4e313: call   1e95620 <GameCore::Map::UnitContainer::operator=(GameCore::Map::UnitContainer const&)@plt>
    0x2a4e318: pop    rbx
    0x2a4e319: pop    r12
    0x2a4e31b: pop    r13
    0x2a4e31d: pop    r14
    0x2a4e31f: pop    r15
    0x2a4e321: ret
    0x2a4e322: mov    rbx,rax
    0x2a4e325: mov    rdi,r13
    0x2a4e328: call   1e65390 <Types::CustomBlockAllocator<Types::DefaultBlockAllocatorElement<GameCore::Map::ComponentIDFixedVector>, 4096, Platform::StaticHeapAllocator<51, 0>, 8>::~CustomBlockAllocator()@plt>
    0x2a4e32d: jmp    2a4e332
    0x2a4e32f: mov    rbx,rax
    0x2a4e332: mov    rdi,r15
    0x2a4e335: call   1eefbb0 <Types::Vector<GameCore::Map::SparseComponentIDGridEntry, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2a4e33a: jmp    2a4e33f
    0x2a4e33c: mov    rbx,rax
    0x2a4e33f: mov    rdi,r14
    0x2a4e342: call   1e33e30 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::~Vector()@plt>
    0x2a4e347: mov    rdi,rbx
    0x2a4e34a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2a4e2d0";
}
// XP2 pending 0x2a4e350
GameCore::Map::UnitContainer & c6::initialization::UnitContainer::operator=(const GameCore::Map::UnitContainer & rhs) {
    /* XP2 assembly
    0x2a4e350: push   rbp
    0x2a4e351: push   r15
    0x2a4e353: push   r14
    0x2a4e355: push   r13
    0x2a4e357: push   r12
    0x2a4e359: push   rbx
    0x2a4e35a: sub    rsp,0x28
    0x2a4e35e: mov    rbx,rsi
    0x2a4e361: mov    QWORD PTR [rsp+0x8],rdi
    0x2a4e366: cmp    rdi,rbx
    0x2a4e369: je     2a4e464
    0x2a4e36f: mov    rbp,QWORD PTR [rsp+0x8]
    0x2a4e374: mov    rdi,rbp
    0x2a4e377: call   1e929f0 <GameCore::Map::UnitContainer::DestroyLayers()@plt>
    0x2a4e37c: mov    eax,DWORD PTR [rbx]
    0x2a4e37e: mov    DWORD PTR [rbp+0x0],eax
    0x2a4e381: mov    eax,DWORD PTR [rbx+0x4]
    0x2a4e384: mov    DWORD PTR [rbp+0x4],eax
    0x2a4e387: add    rbx,0x70
    0x2a4e38b: mov    rdi,rbx
    0x2a4e38e: call   1fb3d80 <Types::Vector<GameCore::Map::SparseComponentIDGridEntry, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2a4e393: mov    rbp,rax
    0x2a4e396: mov    rdi,rbx
    0x2a4e399: call   1e2b770 <Types::Vector<GameCore::Map::SparseComponentIDGridEntry, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2a4e39e: mov    QWORD PTR [rsp+0x20],rax
    0x2a4e3a3: cmp    rbp,rax
    0x2a4e3a6: je     2a4e464
    0x2a4e3ac: nop    DWORD PTR [rax+0x0]
    0x2a4e3b0: mov    QWORD PTR [rsp+0x10],rbp
    0x2a4e3b5: mov    rdi,rbp
    0x2a4e3b8: call   1f2f170 <GameCore::Map::SparseComponentIDGridEntry::GetID() const@plt>
    0x2a4e3bd: mov    rdi,QWORD PTR [rsp+0x8]
    0x2a4e3c2: mov    esi,eax
    0x2a4e3c4: call   1fb1000 <GameCore::Map::UnitContainer::AddLayer(unsigned int)@plt>
    0x2a4e3c9: mov    rbx,rax
    0x2a4e3cc: test   rbx,rbx
    0x2a4e3cf: je     2a4e450
    0x2a4e3d1: mov    rdi,QWORD PTR [rsp+0x10]
    0x2a4e3d6: call   1f9f4e0 <GameCore::Map::SparseComponentIDGridEntry::GetGrid() const@plt>
    0x2a4e3db: mov    QWORD PTR [rsp+0x18],rax
    0x2a4e3e0: test   rax,rax
    0x2a4e3e3: je     2a4e450
    0x2a4e3e5: mov    rdi,QWORD PTR [rsp+0x18]
    0x2a4e3ea: call   1f49450 <GameCore::Map::SparseComponentIDGrid::GetGridSize() const@plt>
    0x2a4e3ef: mov    r13d,eax
    0x2a4e3f2: test   r13d,r13d
    0x2a4e3f5: je     2a4e450
    0x2a4e3f7: xor    r15d,r15d
    0x2a4e3fa: nop    WORD PTR [rax+rax*1+0x0]
    0x2a4e400: mov    rdi,QWORD PTR [rsp+0x18]
    0x2a4e405: mov    esi,r15d
    0x2a4e408: call   1eb2b90 <GameCore::Map::SparseComponentIDGrid::Get(unsigned int) const@plt>
    0x2a4e40d: mov    rbp,rax
    0x2a4e410: test   rbp,rbp
    0x2a4e413: je     2a4e447
    0x2a4e415: mov    rdi,rbp
    0x2a4e418: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x2a4e41d: mov    r14,rax
    0x2a4e420: mov    rdi,rbp
    0x2a4e423: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2a4e428: mov    r12,rax
    0x2a4e42b: cmp    r14,r12
    0x2a4e42e: je     2a4e447
    0x2a4e430: mov    rdi,rbx
    0x2a4e433: mov    rsi,r14
    0x2a4e436: mov    edx,r15d
    0x2a4e439: call   1ed0b50 <GameCore::Map::SparseComponentIDGrid::Add(GameCore::Player::ComponentID const&, unsigned int)@plt>
    0x2a4e43e: add    r14,0x8
    0x2a4e442: cmp    r12,r14
    0x2a4e445: jne    2a4e430
    0x2a4e447: add    r15d,0x1
    0x2a4e44b: cmp    r15d,r13d
    0x2a4e44e: jne    2a4e400
    0x2a4e450: mov    rbp,QWORD PTR [rsp+0x10]
    0x2a4e455: add    rbp,0x10
    0x2a4e459: cmp    rbp,QWORD PTR [rsp+0x20]
    0x2a4e45e: jne    2a4e3b0
    0x2a4e464: mov    rax,QWORD PTR [rsp+0x8]
    0x2a4e469: add    rsp,0x28
    0x2a4e46d: pop    rbx
    0x2a4e46e: pop    r12
    0x2a4e470: pop    r13
    0x2a4e472: pop    r14
    0x2a4e474: pop    r15
    0x2a4e476: pop    rbp
    0x2a4e477: ret
    */
    throw "TODO: reconstruct 0x2a4e350";
}
// XP2 pending 0x2a4ebe0
AutoVariableString c6::initialization::UnitContainer::toString() const {
    /* XP2 assembly
    0x2a4ebe0: push   rbx
    0x2a4ebe1: mov    rbx,rdi
    0x2a4ebe4: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a4ebe9: mov    rax,rbx
    0x2a4ebec: pop    rbx
    0x2a4ebed: ret
    */
    throw "TODO: reconstruct 0x2a4ebe0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::IInstance
// XP2 pending 0x2c1c590
GameCore::Unit::IInstance::~IInstance() {
    /* XP2 assembly
    0x2c1c590: push   rbx
    0x2c1c591: mov    rbx,rdi
    0x2c1c594: mov    rax,QWORD PTR [rip+0xef9265]        # 3b15800 <vtable for GameCore::Unit::IInstance+0x30070>
    0x2c1c59b: add    rax,0x10
    0x2c1c59f: mov    QWORD PTR [rbx],rax
    0x2c1c5a2: lea    rdi,[rbx+0x250]
    0x2c1c5a9: call   1e9a1f0 <FAutoVariable<bool, GameCore::Unit::IInstance>::~FAutoVariable()@plt>
    0x2c1c5ae: lea    rdi,[rbx+0x1e8]
    0x2c1c5b5: call   1ef5240 <FAutoVariable<Data::TypedVariantMap, GameCore::Unit::IInstance>::~FAutoVariable()@plt>
    0x2c1c5ba: lea    rdi,[rbx+0x150]
    0x2c1c5c1: call   1f07ed0 <FAutoVariable<Data::VariantMap, GameCore::Unit::IInstance>::~FAutoVariable()@plt>
    0x2c1c5c6: lea    rdi,[rbx+0x138]
    0x2c1c5cd: call   1ec58f0 <FAutoVariable<GameCore::PlayerTypes, GameCore::Unit::IInstance>::~FAutoVariable()@plt>
    0x2c1c5d2: lea    rdi,[rbx+0x120]
    0x2c1c5d9: call   1ec58f0 <FAutoVariable<GameCore::PlayerTypes, GameCore::Unit::IInstance>::~FAutoVariable()@plt>
    0x2c1c5de: lea    rdi,[rbx+0x108]
    0x2c1c5e5: call   1f071c0 <FAutoVariable<GameCore::DirectionTypes, GameCore::Unit::IInstance>::~FAutoVariable()@plt>
    0x2c1c5ea: lea    rdi,[rbx+0xf0]
    0x2c1c5f1: call   1e140c0 <FAutoVariable<GameCore::PlotCoord, GameCore::Unit::IInstance>::~FAutoVariable()@plt>
    0x2c1c5f6: lea    rdi,[rbx+0xd8]
    0x2c1c5fd: call   1f839e0 <FAutoVariable<GameCore::UnitAITypes, GameCore::Unit::IInstance>::~FAutoVariable()@plt>
    0x2c1c602: lea    rdi,[rbx+0xc0]
    0x2c1c609: call   1f1f820 <FAutoVariable<GameCore::UnitTypes, GameCore::Unit::IInstance>::~FAutoVariable()@plt>
    0x2c1c60e: lea    rdi,[rbx+0xa8]
    0x2c1c615: call   1efa0e0 <FAutoVariable<unsigned int, GameCore::Unit::IInstance>::~FAutoVariable()@plt>
    0x2c1c61a: lea    rdi,[rbx+0x8]
    0x2c1c61e: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2c1c623: mov    rdi,rbx
    0x2c1c626: pop    rbx
    0x2c1c627: jmp    1ef9c30 <GameCore::Interfaces::ICore::~ICore()@plt>
    */
    throw "TODO: reconstruct 0x2c1c590";
}
// XP2 pending 0x2c1c630
GameCore::Unit::IInstance::~IInstance() {
    /* XP2 assembly
    0x2c1c630: ud2
    */
    throw "TODO: reconstruct 0x2c1c630";
}
// XP2 pending 0x2c1c760
bool GameCore::Unit::IInstance::IsAI() const {
    /* XP2 assembly
    0x2c1c760: push   rbx
    0x2c1c761: mov    rbx,rdi
    0x2c1c764: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2c1c769: mov    esi,DWORD PTR [rbx+0x130]
    0x2c1c76f: mov    rdi,rax
    0x2c1c772: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2c1c777: mov    rdi,rax
    0x2c1c77a: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2c1c77f: xor    al,0x1
    0x2c1c781: pop    rbx
    0x2c1c782: ret
    */
    throw "TODO: reconstruct 0x2c1c760";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Instance
// XP2 pending 0x2c26a70
c6::initialization::StartingUnit::~StartingUnit() {
    /* XP2 assembly
    0x2c26a70: push   rbx
    0x2c26a71: mov    rbx,rdi
    0x2c26a74: call   1e0da80 <GameCore::Unit::Instance::~Instance()@plt>
    0x2c26a79: mov    rdi,rbx
    0x2c26a7c: pop    rbx
    0x2c26a7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2c26a70";
}
// XP2 pending 0x2c26a90
bool c6::initialization::StartingUnit::IsKindOf(uint uiType) const {
    /* XP2 assembly
    0x2c26a90: test   esi,esi
    0x2c26a92: sete   al
    0x2c26a95: ret
    */
    throw "TODO: reconstruct 0x2c26a90";
}
// XP2 pending 0x2c26aa0
bool c6::initialization::StartingUnit::IsFinalKindOf(uint uiType) const {
    /* XP2 assembly
    0x2c26aa0: test   esi,esi
    0x2c26aa2: sete   al
    0x2c26aa5: ret
    */
    throw "TODO: reconstruct 0x2c26aa0";
}
// XP2 pending 0x1fe4f00
GameCore::IDType c6::initialization::StartingUnit::GetAiController() const {
    /* XP2 assembly
    0x1fe4f00: mov    eax,DWORD PTR [rdi+0x308]
    0x1fe4f06: ret
    */
    throw "TODO: reconstruct 0x1fe4f00";
}
// XP2 pending 0x26d75c0
GameCore::PlotCoord c6::initialization::StartingUnit::GetAiGoal() const {
    /* XP2 assembly
    0x26d75c0: push   rbx
    0x26d75c1: mov    rbx,rdi
    0x26d75c4: add    rsi,0x320
    0x26d75cb: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26d75d0: mov    rax,rbx
    0x26d75d3: pop    rbx
    0x26d75d4: ret
    */
    throw "TODO: reconstruct 0x26d75c0";
}
// XP2 pending 0x26d74f0
void c6::initialization::StartingUnit::SetAiGoal(const GameCore::PlotCoord & goal) {
    /* XP2 assembly
    0x26d74f0: add    rdi,0x310
    0x26d74f7: jmp    1eb6380 <void CopyAssignment<GameCore::PlotCoord, FAutoVariable<GameCore::PlotCoord, GameCore::Unit::Instance> >(FAutoVariable<GameCore::PlotCoord, GameCore::Unit::Instance>&, GameCore::PlotCoord const&)@plt>
    */
    throw "TODO: reconstruct 0x26d74f0";
}
// XP2 pending 0x213ca00
const GameCore::AI::Planning::Instance * c6::initialization::StartingUnit::GetAiPlanner() const {
    /* XP2 assembly
    0x213ca00: mov    rax,QWORD PTR [rdi+0xbc8]
    0x213ca07: ret
    */
    throw "TODO: reconstruct 0x213ca00";
}
// XP2 pending 0x2805b90
GameCore::PlayerTypes c6::initialization::StartingUnit::GetBarbarianTargetPlayer() const {
    /* XP2 assembly
    0x2805b90: mov    eax,DWORD PTR [rdi+0x618]
    0x2805b96: ret
    */
    throw "TODO: reconstruct 0x2805b90";
}
// XP2 pending 0x2c29880
bool c6::initialization::StartingUnit::RestoreVisualState() {
    /* XP2 assembly
    0x2c29880: push   r14
    0x2c29882: push   rbx
    0x2c29883: sub    rsp,0x78
    0x2c29887: mov    rbx,rdi
    0x2c2988a: call   1f7c490 <GameCore::Unit::Instance::IsDead() const@plt>
    0x2c2988f: test   al,al
    0x2c29891: jne    2c29972
    0x2c29897: mov    rdi,rbx
    0x2c2989a: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2c2989f: test   al,al
    0x2c298a1: jne    2c29972
    0x2c298a7: mov    rdi,rbx
    0x2c298aa: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2c298af: mov    rdi,rax
    0x2c298b2: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2c298b7: test   al,al
    0x2c298b9: je     2c29972
    0x2c298bf: call   1ef3910 <GameCore::Context::Globals::GetLocalPlayerVisibility()@plt>
    0x2c298c4: mov    rdi,rax
    0x2c298c7: mov    rsi,rbx
    0x2c298ca: call   1e2d1b0 <GameCore::Map::Player::Visibility::Instance::GetRevealedState(GameCore::Unit::Instance const*) const@plt>
    0x2c298cf: lea    rdi,[rsp+0x8]
    0x2c298d4: mov    esi,0xb8515a41
    0x2c298d9: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2c298de: lea    r14,[rsp+0x50]
    0x2c298e3: mov    rdi,r14
    0x2c298e6: mov    rsi,rbx
    0x2c298e9: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2c298ee: lea    rdi,[rsp+0x58]
    0x2c298f3: mov    esi,0xf0548bb7
    0x2c298f8: mov    rdx,r14
    0x2c298fb: call   1e83070 <GameCore::Reporting::Value::Value(unsigned int, GameCore::Player::ComponentID const&)@plt>
    0x2c29900: mov    rdi,rbx
    0x2c29903: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2c29908: lea    rdi,[rsp+0x30]
    0x2c2990d: mov    esi,0x8c468e3c
    0x2c29912: mov    rdx,rax
    0x2c29915: call   1f4c9a0 <GameCore::Reporting::Value::Value(unsigned int, GameCore::PlotCoord const&)@plt>
    0x2c2991a: mov    rdi,rbx
    0x2c2991d: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x2c29922: lea    rdi,[rsp+0x10]
    0x2c29927: mov    esi,0xd6fcf3e4
    0x2c2992c: mov    edx,eax
    0x2c2992e: call   1f0fc70 <GameCore::Reporting::Value::Value(unsigned int, unsigned int)@plt>
    0x2c29933: mov    rdi,QWORD PTR [rsp+0x8]
    0x2c29938: lea    rsi,[rsp+0x58]
    0x2c2993d: lea    rdx,[rsp+0x30]
    0x2c29942: lea    rcx,[rsp+0x10]
    0x2c29947: call   1e8ec80 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&)@plt>
    0x2c2994c: lea    rdi,[rsp+0x10]
    0x2c29951: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2c29956: lea    rdi,[rsp+0x30]
    0x2c2995b: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2c29960: lea    rdi,[rsp+0x58]
    0x2c29965: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2c2996a: mov    rdi,rbx
    0x2c2996d: call   1f1ab10 <GameCore::Unit::Instance::RestoreVisibility()@plt>
    0x2c29972: mov    al,0x1
    0x2c29974: add    rsp,0x78
    0x2c29978: pop    rbx
    0x2c29979: pop    r14
    0x2c2997b: ret
    0x2c2997c: mov    rbx,rax
    0x2c2997f: lea    rdi,[rsp+0x10]
    0x2c29984: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2c29989: jmp    2c2998e
    0x2c2998b: mov    rbx,rax
    0x2c2998e: lea    rdi,[rsp+0x30]
    0x2c29993: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2c29998: jmp    2c2999d
    0x2c2999a: mov    rbx,rax
    0x2c2999d: lea    rdi,[rsp+0x58]
    0x2c299a2: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2c299a7: mov    rdi,rbx
    0x2c299aa: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c29880";
}
// XP2 pending 0x2c27370
void c6::initialization::StartingUnit::SetImmobile(bool bValue) {
    /* XP2 assembly
    0x2c27370: push   rax
    0x2c27371: mov    BYTE PTR [rsp+0x7],sil
    0x2c27376: add    rdi,0x2c8
    0x2c2737d: lea    rsi,[rsp+0x7]
    0x2c27382: call   1f2a340 <void CopyAssignment<bool, FAutoVariable<bool, GameCore::Unit::CInstance> >(FAutoVariable<bool, GameCore::Unit::CInstance>&, bool const&)@plt>
    0x2c27387: pop    rax
    0x2c27388: ret
    */
    throw "TODO: reconstruct 0x2c27370";
}
// XP2 pending 0x2c28c90
void c6::initialization::StartingUnit::ChangeDisasterCharges(int iChange) {
    /* XP2 assembly
    0x2c28c90: push   r15
    0x2c28c92: push   r14
    0x2c28c94: push   r12
    0x2c28c96: push   rbx
    0x2c28c97: sub    rsp,0x18
    0x2c28c9b: mov    r15d,esi
    0x2c28c9e: mov    rbx,rdi
    0x2c28ca1: lea    r12,[rbx+0x5c0]
    0x2c28ca8: mov    r14d,DWORD PTR [rbx+0x5d0]
    0x2c28caf: mov    DWORD PTR [rsp+0x8],0x0
    0x2c28cb7: lea    eax,[r14+r15*1]
    0x2c28cbb: mov    DWORD PTR [rsp+0x4],eax
    0x2c28cbf: lea    rdi,[rsp+0x8]
    0x2c28cc4: lea    rsi,[rsp+0x4]
    0x2c28cc9: call   1f3f3a0 <int const& Platform::Max<int>(int const&, int const&)@plt>
    0x2c28cce: mov    rdi,r12
    0x2c28cd1: mov    rsi,rax
    0x2c28cd4: call   1f8eb20 <void CopyAssignment<int, FAutoVariable<int, GameCore::Unit::Instance> >(FAutoVariable<int, GameCore::Unit::Instance>&, int const&)@plt>
    0x2c28cd9: test   r15d,r15d
    0x2c28cdc: je     2c28d13
    0x2c28cde: lea    rdi,[rsp+0x10]
    0x2c28ce3: mov    esi,0xb2176dc4
    0x2c28ce8: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2c28ced: lea    r15,[rsp+0x8]
    0x2c28cf2: mov    rdi,r15
    0x2c28cf5: mov    rsi,rbx
    0x2c28cf8: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2c28cfd: mov    edx,DWORD PTR [rbx+0x5d0]
    0x2c28d03: mov    rdi,QWORD PTR [rsp+0x10]
    0x2c28d08: mov    rsi,r15
    0x2c28d0b: mov    ecx,r14d
    0x2c28d0e: call   1eea180 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int, int)@plt>
    0x2c28d13: add    rsp,0x18
    0x2c28d17: pop    rbx
    0x2c28d18: pop    r12
    0x2c28d1a: pop    r14
    0x2c28d1c: pop    r15
    0x2c28d1e: ret
    */
    throw "TODO: reconstruct 0x2c28c90";
}
// XP2 pending 0x2c28e00
int c6::initialization::StartingUnit::GetNoDefensiveBonusCount() const {
    /* XP2 assembly
    0x2c28e00: xor    eax,eax
    0x2c28e02: ret
    */
    throw "TODO: reconstruct 0x2c28e00";
}
// XP2 pending 0x2c283a0
int c6::initialization::StartingUnit::GetFormationID() const {
    /* XP2 assembly
    0x2c283a0: push   rax
    0x2c283a1: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x2c283a6: test   rax,rax
    0x2c283a9: je     2c283b4
    0x2c283ab: mov    rdi,rax
    0x2c283ae: pop    rax
    0x2c283af: jmp    1ec3150 <GameCore::Formation::Instance::GetID() const@plt>
    0x2c283b4: mov    eax,0xffffffff
    0x2c283b9: pop    rcx
    0x2c283ba: ret
    */
    throw "TODO: reconstruct 0x2c283a0";
}
// XP2 pending 0x24227f0
void c6::initialization::StartingUnit::ChangeEraStrengthModifier(int iDelta) {
    /* XP2 assembly
    0x24227f0: push   rax
    0x24227f1: add    esi,DWORD PTR [rdi+0x5e8]
    0x24227f7: add    rdi,0x5d8
    0x24227fe: mov    DWORD PTR [rsp+0x4],esi
    0x2422802: lea    rsi,[rsp+0x4]
    0x2422807: call   1f68960 <FAutoVariable<int, GameCore::Unit::Instance>::operator=(int&&)@plt>
    0x242280c: pop    rax
    0x242280d: ret
    */
    throw "TODO: reconstruct 0x24227f0";
}
// XP2 pending 0x2c28d20
const char * c6::initialization::StartingUnit::GetName() const {
    /* XP2 assembly
    0x2c28d20: push   r14
    0x2c28d22: push   rbx
    0x2c28d23: push   rax
    0x2c28d24: mov    rbx,rdi
    0x2c28d27: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x2c28d2c: mov    r14,rax
    0x2c28d2f: test   r14,r14
    0x2c28d32: je     2c28d90
    0x2c28d34: mov    rdi,rbx
    0x2c28d37: call   1f06700 <GameCore::Unit::Instance::IsGreatPerson() const@plt>
    0x2c28d3c: test   al,al
    0x2c28d3e: je     2c28d64
    0x2c28d40: mov    rdi,rbx
    0x2c28d43: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x2c28d48: mov    rdi,rax
    0x2c28d4b: call   1f03bd0 <GameCore::Unit::GreatPerson::GetIndividualDefinition() const@plt>
    0x2c28d50: test   rax,rax
    0x2c28d53: je     2c28d64
    0x2c28d55: mov    rdi,rax
    0x2c28d58: add    rsp,0x8
    0x2c28d5c: pop    rbx
    0x2c28d5d: pop    r14
    0x2c28d5f: jmp    1f0fdc0 <GameCore::Definition::GreatPersonIndividual::GetName() const@plt>
    0x2c28d64: mov    rdi,rbx
    0x2c28d67: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x2c28d6c: mov    rdi,rax
    0x2c28d6f: call   1f24320 <GameCore::Unit::Experience::GetVeteranName() const@plt>
    0x2c28d74: mov    rdi,rax
    0x2c28d77: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x2c28d7c: cmp    BYTE PTR [rax],0x0
    0x2c28d7f: jne    2c28d97
    0x2c28d81: mov    rdi,r14
    0x2c28d84: add    rsp,0x8
    0x2c28d88: pop    rbx
    0x2c28d89: pop    r14
    0x2c28d8b: jmp    1ea4a90 <GameCore::Definition::Unit::GetName() const@plt>
    0x2c28d90: lea    rax,[rip+0x27c558]        # 2ea52ef <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfbbf>
    0x2c28d97: add    rsp,0x8
    0x2c28d9b: pop    rbx
    0x2c28d9c: pop    r14
    0x2c28d9e: ret
    */
    throw "TODO: reconstruct 0x2c28d20";
}
// XP2 pending 0x2c29040
void c6::initialization::StartingUnit::ChangeUpgradeDiscount(int iDiscount) {
    /* XP2 assembly
    0x2c29040: push   r14
    0x2c29042: push   rbx
    0x2c29043: push   rax
    0x2c29044: mov    rbx,rdi
    0x2c29047: lea    r14,[rbx+0x5a8]
    0x2c2904e: add    esi,DWORD PTR [rbx+0x5b8]
    0x2c29054: mov    DWORD PTR [rsp+0x4],esi
    0x2c29058: lea    rsi,[rsp+0x4]
    0x2c2905d: mov    rdi,r14
    0x2c29060: call   1f68960 <FAutoVariable<int, GameCore::Unit::Instance>::operator=(int&&)@plt>
    0x2c29065: cmp    DWORD PTR [rbx+0x5b8],0x0
    0x2c2906c: jns    2c29080
    0x2c2906e: mov    DWORD PTR [rsp],0x0
    0x2c29075: mov    rsi,rsp
    0x2c29078: mov    rdi,r14
    0x2c2907b: call   1f68960 <FAutoVariable<int, GameCore::Unit::Instance>::operator=(int&&)@plt>
    0x2c29080: add    rsp,0x8
    0x2c29084: pop    rbx
    0x2c29085: pop    r14
    0x2c29087: ret
    */
    throw "TODO: reconstruct 0x2c29040";
}
// XP2 pending 0x2c295b0
int c6::initialization::StartingUnit::GetAbilityCount(GameCore::UnitAbilityTypes eAbility) const {
    /* XP2 assembly
    0x2c295b0: push   rbp
    0x2c295b1: push   r14
    0x2c295b3: push   rbx
    0x2c295b4: mov    rbx,rdi
    0x2c295b7: mov    edi,esi
    0x2c295b9: call   1ebae90 <GameCore::Types::GetIndex(GameCore::UnitAbilityTypes)@plt>
    0x2c295be: mov    ebp,eax
    0x2c295c0: xor    r14d,r14d
    0x2c295c3: cmp    ebp,0xffffffff
    0x2c295c6: je     2c295e9
    0x2c295c8: add    rbx,0x350
    0x2c295cf: mov    rdi,rbx
    0x2c295d2: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c295d7: cmp    ebp,eax
    0x2c295d9: jge    2c295e9
    0x2c295db: movsxd rsi,ebp
    0x2c295de: mov    rdi,rbx
    0x2c295e1: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2c295e6: mov    r14d,DWORD PTR [rax]
    0x2c295e9: mov    eax,r14d
    0x2c295ec: pop    rbx
    0x2c295ed: pop    r14
    0x2c295ef: pop    rbp
    0x2c295f0: ret
    */
    throw "TODO: reconstruct 0x2c295b0";
}
// XP2 pending 0x265af30
bool c6::initialization::StartingUnit::IsHero() const {
    /* XP2 assembly
    0x265af30: add    rdi,0xce8
    0x265af37: jmp    1e947c0 <GameCore::Unit::Hero::IsHero() const@plt>
    */
    throw "TODO: reconstruct 0x265af30";
}
// XP2 pending 0x265ae50
GameCore::Unit::Hero & c6::initialization::StartingUnit::EditHero() {
    /* XP2 assembly
    0x265ae50: add    rdi,0xcd8
    0x265ae57: jmp    1f94a20 <FAutoVariable<GameCore::Unit::Hero, GameCore::Unit::Instance>::edit()@plt>
    */
    throw "TODO: reconstruct 0x265ae50";
}
// XP2 pending 0x265ae30
const GameCore::Unit::Hero & c6::initialization::StartingUnit::GetHero() const {
    /* XP2 assembly
    0x265ae30: lea    rax,[rdi+0xce8]
    0x265ae37: ret
    */
    throw "TODO: reconstruct 0x265ae30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<int, 50>
// XP2 pending 0x2b557b0
c6::initialization::StartingGrants::WeightedVector() {
    /* XP2 assembly
    0x2b557b0: jmp    1f7c690 <Types::Vector<GameCore::Utilities::WeightedVector<int, 50>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<int, 50>::WeightedElement, 50u, 1u, 0u> >::Vector()@plt>
    */
    throw "TODO: reconstruct 0x2b557b0";
}
// XP2 pending 0x2b558c0
c6::initialization::StartingGrants::~WeightedVector() {
    /* XP2 assembly
    0x2b558c0: jmp    1e449d0 <Types::Vector<GameCore::Utilities::WeightedVector<int, 50>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<int, 50>::WeightedElement, 50u, 1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x2b558c0";
}
// XP2 pending 0x2b557e0
unsigned int c6::initialization::StartingGrants::push_back(const int & element, int iWeight) {
    /* XP2 assembly
    0x2b557e0: push   rbp
    0x2b557e1: push   r15
    0x2b557e3: push   r14
    0x2b557e5: push   rbx
    0x2b557e6: push   rax
    0x2b557e7: mov    ebp,edx
    0x2b557e9: mov    rbx,rsi
    0x2b557ec: mov    r14,rdi
    0x2b557ef: mov    r15,rsp
    0x2b557f2: mov    rdi,r15
    0x2b557f5: call   1ec90c0 <GameCore::Utilities::WeightedVector<int, 50>::WeightedElement::WeightedElement()@plt>
    0x2b557fa: mov    eax,DWORD PTR [rbx]
    0x2b557fc: mov    DWORD PTR [rsp],eax
    0x2b557ff: mov    DWORD PTR [rsp+0x4],ebp
    0x2b55803: mov    rdi,r14
    0x2b55806: mov    rsi,r15
    0x2b55809: call   1f53400 <Types::Vector<GameCore::Utilities::WeightedVector<int, 50>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<int, 50>::WeightedElement, 50u, 1u, 0u> >::push_back(GameCore::Utilities::WeightedVector<int, 50>::WeightedElement const&)@plt>
    0x2b5580e: add    rsp,0x8
    0x2b55812: pop    rbx
    0x2b55813: pop    r14
    0x2b55815: pop    r15
    0x2b55817: pop    rbp
    0x2b55818: ret
    */
    throw "TODO: reconstruct 0x2b557e0";
}
// XP2 pending 0x2b55820
int c6::initialization::StartingGrants::size() const {
    /* XP2 assembly
    0x2b55820: jmp    1f0c540 <Types::Vector<GameCore::Utilities::WeightedVector<int, 50>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<int, 50>::WeightedElement, 50u, 1u, 0u> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x2b55820";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<int, 50>::WeightedElement
// XP2 pending 0x2b55cc0
GameCore::Utilities::WeightedVector<int, 50>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x2b55cc0: mov    QWORD PTR [rdi],0x0
    0x2b55cc7: ret
    */
    throw "TODO: reconstruct 0x2b55cc0";
}
// XP2 pending 0x2b55e70
GameCore::Utilities::WeightedVector<int, 50>::WeightedElement::WeightedElement(const GameCore::Utilities::WeightedVector<int, 50>::WeightedElement & source) {
    /* XP2 assembly
    0x2b55e70: mov    eax,DWORD PTR [rsi]
    0x2b55e72: mov    DWORD PTR [rdi],eax
    0x2b55e74: mov    eax,DWORD PTR [rsi+0x4]
    0x2b55e77: mov    DWORD PTR [rdi+0x4],eax
    0x2b55e7a: ret
    */
    throw "TODO: reconstruct 0x2b55e70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::CInstance
// XP2 pending 0x2c12ad0
GameCore::Unit::CInstance::~CInstance() {
    /* XP2 assembly
    0x2c12ad0: push   rbx
    0x2c12ad1: mov    rbx,rdi
    0x2c12ad4: mov    rax,QWORD PTR [rip+0xf0289d]        # 3b15378 <vtable for GameCore::Unit::CInstance+0x30268>
    0x2c12adb: add    rax,0x10
    0x2c12adf: mov    QWORD PTR [rbx],rax
    0x2c12ae2: lea    rdi,[rbx+0x2e0]
    0x2c12ae9: call   1ea5f00 <FAutoVariable<bool, GameCore::Unit::CInstance>::~FAutoVariable()@plt>
    0x2c12aee: lea    rdi,[rbx+0x2c8]
    0x2c12af5: call   1ea5f00 <FAutoVariable<bool, GameCore::Unit::CInstance>::~FAutoVariable()@plt>
    0x2c12afa: lea    rdi,[rbx+0x2b0]
    0x2c12b01: call   1ea5f00 <FAutoVariable<bool, GameCore::Unit::CInstance>::~FAutoVariable()@plt>
    0x2c12b06: lea    rdi,[rbx+0x298]
    0x2c12b0d: call   1ea6230 <FAutoVariable<GameCore::DomainTypes, GameCore::Unit::CInstance>::~FAutoVariable()@plt>
    0x2c12b12: lea    rdi,[rbx+0x280]
    0x2c12b19: call   1e67a10 <FAutoVariable<GameCore::UnitActivityTypes, GameCore::Unit::CInstance>::~FAutoVariable()@plt>
    0x2c12b1e: lea    rdi,[rbx+0x268]
    0x2c12b25: call   1fa2c60 <FAutoVariable<GameCore::UnitAutomateTypes, GameCore::Unit::CInstance>::~FAutoVariable()@plt>
    0x2c12b2a: mov    rdi,rbx
    0x2c12b2d: pop    rbx
    0x2c12b2e: jmp    1ee6340 <GameCore::Unit::IInstance::~IInstance()@plt>
    */
    throw "TODO: reconstruct 0x2c12ad0";
}
// XP2 pending 0x2c12b40
GameCore::Unit::CInstance::~CInstance() {
    /* XP2 assembly
    0x2c12b40: ud2
    */
    throw "TODO: reconstruct 0x2c12b40";
}
#endif // XP2 scaffold
