#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/District/Pillage.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "RecycledIDContainer.hpp"
#include "GameCore/Map/ComponentIDVector.hpp"
#include "GameCore/Utilities.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Techs/Costs.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/Validation.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Rules/Movement/Definitions.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Unit/Rebase.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Progression.hpp"
#include "GameCore/Unit/Promotions.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Map/Improvement/Entry.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Discovery.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/Map/Resource/Builder.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <utility>

namespace Simulation::PlayerOperations {

// Linux XP2 RVA 0x2c12040
void ReleaseArchaeology(GameCore::Unit::Archaeology& state) {
    if (auto disconnect = std::exchange(state.unsubscribe_home, {})) disconnect();
}

} // namespace Simulation::PlayerOperations

namespace Simulation::Initialization {
namespace {

Id whole(Id value) {
    return static_cast<Id>(static_cast<Hash>(value) << 8);
}

Id default_layer(const StartingGrants& grants, const GameCore::Unit::Instance& unit) {
    // Retain a supplied nonzero layer on synthetic definitions.
    const auto layer = grants.types.at(unit.GetType()).layer;
    return layer ? layer : GameCore::Rules::Placement::Instance::GetDefaultMapLayer(grants, &unit);
}

bool earlier(const GameCore::Configuration::Game::Instance& config, Id chronology, Id era) {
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

}

namespace GameCore::Unit {

// Linux XP2 RVA 0x21ac9e0
const Trade& Instance::GetTrade() const { return trade; }

// Linux XP2 RVA 0x24228b0
Archaeology& Instance::EditArchaeology() { return archaeology; }

// Linux XP2 RVA 0x2421030
Simulation::SkipTurn::Operations& Instance::EditEspionage() { return operations; }

// Linux XP2 RVA 0x2423180
Trade& Instance::EditTrade() { return trade; }

// Linux XP2 RVA 0x24224d0
Simulation::Combat::MeleeUnit& Instance::EditCombatModifiers() { return health; }

// Linux XP2 RVA 0x2423e60
HealthModifiers& Instance::EditHealthModifiers() { return health.healing; }

// Linux XP2 RVA 0x2422630
MovementModifiers& Instance::EditMovementModifiers(Simulation::Initialization::StartingGrants& grants) {
    return grants.players.at(owner).movement.units.at(id).modifiers;
}

// Linux XP2 RVA 0x2c283a0
int Instance::GetFormationID(const Simulation::Initialization::StartingGrants& grants) const {
    const auto* group = grants.players.at(owner).movement.GetFormation(id);
    return group ? static_cast<int>(group->GetID()) : -1;
}

// Linux XP2 RVA 0x21a3c00
GameCore::Formation::Instance* Instance::EditFormation(Simulation::Initialization::StartingGrants& grants) {
    auto& roster = grants.players.at(owner).movement;
    const auto link = roster.units.at(id).formation;
    if (!link) return nullptr;
    const auto it = roster.formations.find(*link);
    return it == roster.formations.end() ? nullptr : &it->second;
}

// Linux XP2 RVA 0x24229e0
Simulation::Initialization::EditableGreatPerson Instance::EditGreatPerson() {
    return {great_person_individual, great_person_class, great_person_charges};
}

} // namespace GameCore::Unit

namespace Simulation::Initialization {

// Local slot selection shared by units and formations. The maps own the objects.
Simulation::Movement::Id ComponentSlots::Allocate(std::size_t count) {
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

std::optional<Research::BoostPlayer> StartingGrants::FindBoostPlayer(Id owner) {
    const auto it = players.find(owner);
    if (it == players.end()) return std::nullopt;
    auto& state = it->second;
    const auto& slot = game.GetConfiguration(owner);
    Research::BoostPlayer player{state.techs, state.culture, state.research_effects,
                                  owner == Initializer::scratch_id, slot.level == barbarian,
                                  slot.IsMajor(), state.statistics};
    player.unit_roster = &state;
    player.roster = game.GetPlayer(owner);
    return player;
}

GrantPlayer& StartingGrants::State(Id owner) {
    if (auto it = players.find(owner); it != players.end()) return it->second;
    const auto& slot = game.GetConfiguration(owner);
    auto* parent = static_cast<Hash>(owner) < game.players.size() ? &game.players[owner] : nullptr;
    GrantPlayer state{GameCore::Player::Treasury{owner}, GameCore::Player::Religion{owner, slot.level, slot.IsMajor()},
        GameCore::Player::Techs{parent}, GameCore::Player::Culture{civics, parent}, Policies::PlayerPolicies{policies},
        Research::ResearchEffects{}};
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
    return FindUnitDefinition(GameCore::Utilities::MakeHash(name));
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
    return FindIndex(GameCore::Utilities::MakeHash(name));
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

void StartingGrants::Signal(GrantStep step, Id owner, GameCore::Unit::Instance* unit, Id value) {
    if (step == GrantStep::game_unit && game.game_attached) {
        const auto* cities = value != -1 && Hash(owner) < game.players.size()
            ? game.players[owner].GetCities() : nullptr;
        game.GetSignals().unit_created.Emit(unit,
            cities ? TeleportOperations::FindCity(*cities, Hash(value)) : nullptr);
    }
    if (dispatch) dispatch(step, owner, unit, value);
}

// Linux XP2 RVA 0x2be38b0
Id StartingGrants::AdjustForGameSpeed(Id value) const {
    return economic.AdjustForGameSpeed(whole(value)) >> 8;
}

// Linux XP2 RVA 0x2b31b00
void StartingGrants::GrantYield(Id owner, Id yield, Id amount_q8, const PlotYield::YieldTypes& indices) {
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
        using enum Simulation::Research::ResearchStep;
        const auto& emit = state.research_effects.dispatch;
        if (state.unit_manager) state.unit_manager->RecomputeAllCosts();
        if (emit) emit(unit_costs, tech);
        if (static_cast<Hash>(owner) < game.players.size()) RecomputeDistrictCosts(game.players[owner]);
        if (emit) {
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
void GrantPlayer::RefreshFormationStrength(GameCore::Unit::Instance& unit) const {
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

}

namespace GameCore::Unit {

// Linux XP2 RVA 0x1fe4ef0
Simulation::Initialization::Id Instance::GetType() const {
    return type;
}

// Linux XP2 RVA 0x206dfd0
const Simulation::SkipTurn::Operations& Instance::GetEspionage() const {
    return operations;
}

// Linux XP2 RVA 0x2c1c740
bool Instance::IsHuman(const Simulation::Initialization::Initializer& game) const {
    return game.GetConfiguration(owner).IsHuman();
}

} // namespace GameCore::Unit

namespace Simulation::Initialization {

// Linux XP2 RVA 0x2ba88e0
bool GrantPlayer::MatchesType(const GameCore::Unit::Instance& unit, Id type) {
    return unit.GetType() == type;
}

// Linux XP2 RVA 0x2ba5590
const GameCore::Unit::Instance* GrantPlayer::Find(Id type) const {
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
    return RecycledIDContainer<GameCore::Unit::Instance>::Capacity(units.size() + unit_slots.released.size(),
        "too many unit slots");
}

// The native container looks up the low word alone, even for an old ID.
// Linux XP2 RVA 0x2baa650
GameCore::Unit::Instance* GrantPlayer::FindUnitSlot(Hash id) {
    return RecycledIDContainer<GameCore::Unit::Instance>::Find(units, id);
}

// Linux XP2 RVA 0x2ba5580
GameCore::Unit::Instance* GrantPlayer::FindByID(Simulation::Movement::Id id) {
    return FindUnitSlot(id);
}

namespace {
GameCore::Unit::Instance* insert_unit(GrantPlayer& player, Hash id) {
    auto& moving = player.movement.units.try_emplace(id).first->second;
    auto& unit = player.units.try_emplace(id, player.movement.formations.owner, -1, id).first->second;
    ConstructUnit(unit, moving, player.grants);
    moving.movement_owner = &player;
    return &unit;
}
} // namespace

// Linux XP2 RVA 0x2baa4f0
GameCore::Unit::Instance* GrantPlayer::AddUnitSlot() {
    if (units.size() >= 0x10000) return nullptr;
    const auto id = unit_slots.Allocate(units.size());
    if (FindUnitSlot(id & 0xffff) || movement.units.contains(id))
        throw std::logic_error("unit slot already in use");
    return insert_unit(*this, id);
}

// Linux XP2 RVA 0x2baa6b0
GameCore::Unit::Instance* GrantPlayer::AddUnitSlotAt(Hash id) {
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
bool StartingGrants::AreUnitsOfSameType(const GameCore::Unit::Instance& a, const GameCore::Unit::Instance& b, bool) const {
    return AreTheSameType(a.type, b.type);
}

// Linux XP2 RVA 0x2429090
void StartingGrants::SetInvalidTerrain(Simulation::Movement::Unit& unit, Id terrain) {
    unit.invalid_terrain.at(terrain) = true;
}

// Linux XP2 RVA 0x2c27c30
bool StartingGrants::GetInvalidTerrain(const Simulation::Movement::Unit& unit, Id terrain) {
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

}

namespace GameCore {

// Linux XP2 RVA 0x2beef60
Simulation::Initialization::Hash LayeredPlotCoord::GetLayerID() const { return layer; }

} // namespace GameCore

namespace GameCore::Map {

// Linux XP2 RVA 0x2a4e1e0
UnitContainer::UnitContainer() = default;

// Linux XP2 RVA 0x2a4df10
SparseComponentIDGridEntry::SparseComponentIDGridEntry(Simulation::Initialization::Id layer, Simulation::Initialization::Hash columns, Simulation::Initialization::Hash rows)
    : id(layer), width(columns), height(rows), grid_size(columns * rows) {}

// Linux XP2 RVA 0x2a4ef50
Simulation::Initialization::Hash SparseComponentIDGridEntry::GetGridSize() const { return grid_size; }

// Linux XP2 RVA 0x2a4ec80
Simulation::Initialization::Id SparseComponentIDGridEntry::GetID() const {
    return id;
}

// Linux XP2 RVA 0x2a4ef60
Simulation::Initialization::Hash SparseComponentIDGridEntry::GetAllocationCount() const {
    return allocations;
}

// Linux XP2 RVA 0x2a4ef70
Simulation::Initialization::Hash SparseComponentIDGridEntry::GetWidth() const {
    return width;
}

// Linux XP2 RVA 0x2a4ef80
Simulation::Initialization::Hash SparseComponentIDGridEntry::GetHeight() const {
    return height;
}

// Linux XP2 RVA 0x2a4e170
bool SparseComponentIDGridEntry::Contains(Simulation::Initialization::Occupant unit, Simulation::Initialization::Id x, Simulation::Initialization::Id y) const {
    const auto* list = Get({x, y});
    return list && Simulation::Initialization::FindOccupant(*list, unit);
}

// Linux XP2 RVA 0x2a4e1a0
void SparseComponentIDGridEntry::Clear(Simulation::Initialization::Id x, Simulation::Initialization::Id y) {
    // This overload leaves the allocation counter unchanged.
    plots.erase(Simulation::Initialization::Hash(y) * width + Simulation::Initialization::Hash(x));
}

// Linux XP2 RVA 0x2a4ddc0
void SparseComponentIDGridEntry::Clear() {
    plots.clear();
    allocations = 0;
}

// Linux XP2 RVA 0x27c4550
const SparseComponentIDGridEntry* SparseComponentIDGridEntry::GetGrid() const {
    // A layer owns the grid directly in this representation.
    return this;
}

// Linux XP2 RVA 0x2a4dfa0
void SparseComponentIDGridEntry::Destroy() {
    Clear();
}

// Linux XP2 RVA 0x2a4e270
void UnitContainer::DestroyLayers() {
    for (auto& layer : layers) layer.Destroy();
    layers.clear();
}

// Linux XP2 RVA 0x2a4e480
void UnitContainer::Initialize(Simulation::Initialization::Hash columns, Simulation::Initialization::Hash rows) {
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
Simulation::Initialization::Id UnitContainer::GetLayerIDIndex(Simulation::Initialization::Id layer) const {
    for (Simulation::Initialization::Id i = 0; i < std::ssize(layers); ++i)
        if (layers[i].id == layer) return i;
    return -1;
}

// Linux XP2 RVA 0x2a4e5b0
Simulation::Initialization::Id UnitContainer::GetLayerIndexID(Simulation::Initialization::Id index) const {
    return index >= 0 && index < std::ssize(layers) ? layers[index].GetID() : -1;
}

// Linux XP2 RVA 0x2a4e600
SparseComponentIDGridEntry* UnitContainer::FindLayer(Simulation::Initialization::Id layer) {
    const auto it = std::ranges::find(layers, layer, &SparseComponentIDGridEntry::id);
    return it == layers.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2a4e660
const SparseComponentIDGridEntry* UnitContainer::FindLayer(Simulation::Initialization::Id layer) const {
    const auto it = std::ranges::find(layers, layer, &SparseComponentIDGridEntry::id);
    return it == layers.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2a4e8f0
bool UnitContainer::IsUnitAt(Simulation::Initialization::Occupant unit, Simulation::Initialization::Id x, Simulation::Initialization::Id y, Simulation::Initialization::Id layer) const {
    if (layer != -1) {
        const auto* grid = FindLayer(layer);
        return grid && grid->Contains(unit, x, y);
    }
    for (const auto& grid : layers)
        if (grid.Contains(unit, x, y)) return true;
    return false;
}

// Linux XP2 RVA 0x2a4e990
Simulation::Initialization::Id UnitContainer::GetUnitLayerID(Simulation::Initialization::Occupant unit, Simulation::Initialization::Id x, Simulation::Initialization::Id y) const {
    for (Simulation::Initialization::Id i = 0; i < std::ssize(layers); ++i)
        if (layers[i].Contains(unit, x, y)) return GetLayerIndexID(i);
    return -1;
}

// Linux XP2 RVA 0x2a4e740
std::span<const Simulation::Initialization::Occupant> UnitContainer::GetUnits(Simulation::Initialization::Id x, Simulation::Initialization::Id y, const SparseComponentIDGridEntry* layer) const {
    if (layer)
        if (const auto* list = layer->Get({x, y})) return *list;
    return {};
}

// Linux XP2 RVA 0x21ac9c0
std::span<const Simulation::Initialization::Occupant> UnitContainer::GetUnits(Simulation::PlotCoord location, const SparseComponentIDGridEntry* layer) const {
    return GetUnits(location.x, location.y, layer);
}

// Linux XP2 RVA 0x2a4e7d0
std::span<const Simulation::Initialization::Occupant> UnitContainer::GetUnits(Simulation::PlotCoord location) const {
    return GetUnits(location.x, location.y, 0);
}

// Linux XP2 RVA 0x21a3c30
std::span<const Simulation::Initialization::Occupant> UnitContainer::GetUnits(const GameCore::LayeredPlotCoord& plot) const {
    return GetUnits(plot.location.x, plot.location.y, Simulation::Initialization::Id(plot.GetLayerID()));
}

// Linux XP2 RVA 0x213d060
std::span<const Simulation::Initialization::Occupant> UnitContainer::GetUnits(Simulation::PlotCoord location, Simulation::Initialization::Id layer) const {
    return GetUnits(location.x, location.y, layer);
}

// Linux XP2 RVA 0x2a4ea30
Simulation::Initialization::Id UnitContainer::GetUnitCount(Simulation::Initialization::Id x, Simulation::Initialization::Id y, Simulation::Initialization::Id layer) const {
    return static_cast<Simulation::Initialization::Id>(GetUnits(x, y, FindLayer(layer)).size());
}

// Linux XP2 RVA 0x27b5c20
Simulation::Initialization::Id UnitContainer::GetUnitCount(Simulation::PlotCoord location, Simulation::Initialization::Id layer) const {
    return GetUnitCount(location.x, location.y, layer);
}

// Linux XP2 RVA 0x2a4ea70
Simulation::Initialization::Id UnitContainer::GetUnitCount(Simulation::Initialization::Id x, Simulation::Initialization::Id y) const {
    // The count overload uses the first allocated layer even if its ID is nonzero.
    return layers.empty() ? 0 : static_cast<Simulation::Initialization::Id>(GetUnits(x, y, &layers.front()).size());
}

// Linux XP2 RVA 0x2167940
Simulation::Initialization::Id UnitContainer::GetUnitCount(Simulation::PlotCoord location) const {
    return GetUnitCount(location.x, location.y);
}

// Linux XP2 RVA 0x2a4eab0
Simulation::Initialization::Id UnitContainer::GetUnitCountByIndex(Simulation::Initialization::Id x, Simulation::Initialization::Id y, Simulation::Initialization::Id index) const {
    return static_cast<Simulation::Initialization::Id>(GetUnitsByIndex(x, y, index).size());
}

// Linux XP2 RVA 0x27b5c30
Simulation::Initialization::Id UnitContainer::GetUnitCountByIndex(Simulation::PlotCoord location, Simulation::Initialization::Id index) const {
    return GetUnitCountByIndex(location.x, location.y, index);
}

// Linux XP2 RVA 0x2a4e010
const std::vector<Simulation::Initialization::Occupant>* SparseComponentIDGridEntry::Get(Simulation::Initialization::Hash index) const {
    if (index >= grid_size) return nullptr;
    const auto it = plots.find(index);
    return it == plots.end() ? nullptr : &it->second;
}

// Linux XP2 RVA 0x2a4e030
const std::vector<Simulation::Initialization::Occupant>* SparseComponentIDGridEntry::Get(Simulation::PlotCoord location) const {
    return Get(Simulation::Initialization::Hash(location.y) * width + Simulation::Initialization::Hash(location.x));
}

// Linux XP2 RVA 0x2a4e040
bool SparseComponentIDGridEntry::Add(Simulation::Initialization::Occupant unit, Simulation::Initialization::Hash index) {
    if (index >= grid_size) return false;
    auto [it, created] = plots.try_emplace(index);
    if (created) ++allocations;
    Simulation::Initialization::AddOccupant(it->second, unit);
    return true;
}

// Linux XP2 RVA 0x2a4e0b0
bool SparseComponentIDGridEntry::Add(Simulation::Initialization::Occupant unit, Simulation::PlotCoord location) {
    return Add(unit, Simulation::Initialization::Hash(location.y) * width + Simulation::Initialization::Hash(location.x));
}

// Linux XP2 RVA 0x2a4e100
bool SparseComponentIDGridEntry::Remove(Simulation::Initialization::Occupant unit, Simulation::PlotCoord location) {
    const auto it = plots.find(Simulation::Initialization::Hash(location.y) * width + Simulation::Initialization::Hash(location.x));
    if (it == plots.end()) return false;
    if (!Simulation::Initialization::RemoveOccupant(it->second, unit)) return false;
    if (it->second.empty()) {
        plots.erase(it);
        --allocations;
    }
    return true;
}

// Linux XP2 RVA 0x2a4dd00
SparseComponentIDGridEntry& UnitContainer::AddLayer(Simulation::Initialization::Id layer, const IInstance& map) {
    if (auto* existing = FindLayer(layer)) return *existing;
    // Standalone placements may supply geometry before map initialization.
    if (!width && !height) Initialize(map.GetGridWidth(), map.GetGridHeight());
    return layers.emplace_back(layer, width, height);
}

// Linux XP2 RVA 0x2a4e6c0
std::span<const Simulation::Initialization::Occupant> UnitContainer::GetUnits(Simulation::Initialization::Id x, Simulation::Initialization::Id y, Simulation::Initialization::Id layer) const {
    const Simulation::PlotCoord location{x, y};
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
void UnitContainer::AddUnit(Simulation::Initialization::Occupant unit, Simulation::PlotCoord location, Simulation::Initialization::Id layer, const IInstance& map) {
    AddUnit(unit, location.x, location.y, layer, map);
}

// Linux XP2 RVA 0x2a4e7f0
void UnitContainer::AddUnit(Simulation::Initialization::Occupant unit, Simulation::Initialization::Id x, Simulation::Initialization::Id y, Simulation::Initialization::Id layer, const IInstance& map) {
    AddLayer(layer, map).Add(unit, {x, y});
}

// Linux XP2 RVA 0x27f4010
Simulation::Initialization::Id UnitContainer::RemoveUnit(Simulation::Initialization::Occupant unit, Simulation::PlotCoord location, Simulation::Initialization::Id layer) {
    return RemoveUnit(unit, location.x, location.y, layer);
}

// Linux XP2 RVA 0x2a4e820
Simulation::Initialization::Id UnitContainer::RemoveUnit(Simulation::Initialization::Occupant unit, Simulation::Initialization::Id x, Simulation::Initialization::Id y, Simulation::Initialization::Id layer) {
    const Simulation::PlotCoord location{x, y};
    Simulation::Initialization::Id last = -1;
    for (auto& grid : layers) {
        if ((layer == -1 || grid.id == layer) && grid.Remove(unit, location)) last = grid.id;
    }
    return last;
}

} // namespace GameCore::Map

namespace Simulation::Initialization {

bool StartingGrants::Conflict(const GameCore::Unit::Instance& unit, PlotCoord location, Id layer) const {
    for (const auto& other : occupants.GetUnits(location, layer)) {
        if (other.owner != unit.owner) return true;
        if (other.id != unit.id &&
            AreUnitsOfSameType(unit, players.at(other.owner).units.at(other.id), false)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c42d70
const GameCore::Map::IInstance::Plot* StartingGrants::FindAlternateLocation(const GameCore::Unit::Instance& unit, PlotCoord center,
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
    const GameCore::Map::IInstance::Plot* best = nullptr;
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
Id StartingGrants::IsValidLocation(const GameCore::Unit::Instance& unit, PlotCoord location, Hash flags,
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
                     (Fortify::IsCombat(moving) && !(flags & 1)));
            } else if ((flags & 3) != 3) {
                invalid_plot = (!moving.enter_foreign && tile.borders_closed) ||
                               (tile.district && tile.district_defense_q8 > 0);
            }
            if (unit.IsBarbarian(game) && unit.GetBarbarianTribeIndex() >= 0 &&
                (game.capability_manager ? GameCore::Barbarian::ClansManager::IsActive(*game.capability_manager) : clans_active)) {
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
Id StartingGrants::Set(GameCore::Unit::Instance& unit, Id x, Id y, Hash options, Hash validation) {
    return Set(unit, PlotCoord{x, y}, options, validation);
}

// Linux XP2 RVA 0x2c41520
Id StartingGrants::Set(GameCore::Unit::Instance& unit, PlotCoord destination, Hash options, Hash validation) {
    return UnitPlacement(*this, unit).Set(destination, options, validation);
}

}

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c299b0
bool Instance::RestoreVisibility(Simulation::Initialization::StartingGrants& grants) {
    if (health.IsDead() || operations.IsDelayedDeath() || !GetLocation().IsValid()) return true;
    auto& moving = grants.players.at(owner).movement.units.at(id);
    const auto& game = grants.game;
    Simulation::Initialization::Id state = 0;
    if (game.visibility) {
        Simulation::TurnUnit view{moving, health, operations, {}, nullptr, GetLocation(), type, hero_class, IsHuman(game)};
        state = static_cast<Simulation::Initialization::Id>(Simulation::CultureOperations::GetLocalPlayerVisibility(game, *game.visibility)
                                    .GetRevealedState(&view));
    }
    const auto send = [&](Simulation::Initialization::PlacementReport report) {
        report.target = Simulation::UnitLifetime::GetComponentID(*this);
        if (grants.placement.report) grants.placement.report(*this, report);
    };
    if (state) send({.event = 0xc1300ee7, .location = GetLocation(), .visible = state == 2,
                     .visibility_state = state});
    if (health.damage) send({.event = 0xf8a5ab14, .location = GetLocation(),
                             .damage = health.damage, .max_damage = health.max_damage});
    const Simulation::Initialization::Id charges = std::max(Simulation::Builder::GetBuildCharges(*this), GetReligion().GetSpreadCharges());
    if (charges) send({.event = 0xb2176dc4, .location = GetLocation(), .charges = charges});
    if (moving.activity != Simulation::SkipTurn::awake)
        send({.event = 0xe23b112d, .location = GetLocation(), .activity = moving.activity});
    return true;
}

} // namespace GameCore::Unit

namespace Simulation::Initialization {

UnitPlacement::UnitPlacement(StartingGrants& world, GameCore::Unit::Instance& subject)
    : key{subject.owner, subject.id}, operations(subject.operations), grants(&world), unit(&subject) {}

UnitPlacement::UnitPlacement(GameCore::Unit::Operations::Manager& member, SkipTurn::MoveServices& world,
                             StartingGrants* live)
    : rules(world.placement_rules), key{member.context.owner, member.context.unit_id},
      operations(member.operations), grants(live ? live : world.ordinary.grants),
      actor(&member), services(&world) {}

void UnitPlacement::Signal(GrantStep step, Id prior) const {
    if (grants && grants->dispatch) grants->dispatch(step, key.owner, unit, prior);
}

Id UnitPlacement::LocalVisibility(Simulation::Movement::Unit& moving, PlotCoord location, bool arriving) const {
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

void UnitPlacement::CityChanged(const GameCore::Map::IInstance::Plot& p, bool arrival) const {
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
        status = rules
            ? rules->IsValidLocation(actor->unit, destination, validation, &alternate, INT32_MAX, {})
            : services
            ? services->validate(actor->unit, destination, validation, &alternate, INT32_MAX, {})
            : grants->IsValidLocation(*unit, destination, validation, &alternate, INT32_MAX);
        if (!status) return 0;
        if (status == 2) destination = alternate;
    }
    const auto from = operations.location;
    if (!actor && !grants->game.map) {
        operations.SetLocation(destination);
        grants->game.GetSignals().unit_moved.Emit(unit, from, destination);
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
            GameCore::Rules::Placement::Instance::EmbarkedStateChange(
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
        moved.moved.emplace(GameCore::Player::ComponentID{static_cast<std::int16_t>(key.owner), 1, key.id},
                            moved.location, was_visible, visible, transition_type,
                            moved.parent.value_or(GameCore::Player::ComponentID{}));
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
    Fortify::SetFortifyTurns(operations, 0);
    PlacementPlot tile;
    if (effects && effects->fortification_grants)
        tile.building_fortification = effects->fortification_grants(destination);
    else if (grants && grants->plot) tile = grants->plot(*unit, *dest);
    if (tile.improvement || tile.fortification != 0) {
        if (!tile.improvement_pillaged && tile.fortification > 0)
            Fortify::SetFortifyTurns(operations, tile.fortification);
    } else {
        for (const auto turns : tile.building_fortification)
            if (turns > 0) Fortify::SetFortifyTurns(operations, turns);
    }
    if (grants && unit) grants->game.GetSignals().unit_moved.Emit(unit, from, destination);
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
    return GameCore::Utilities::WeightedVector<Id, 50>::Total(choices);
}

// Linux XP2 RVA 0x2b55830
Id StartingGrants::ChooseByWeight(std::span<const WeightedChoice> choices) {
    const auto roll = game.GetRandNum(static_cast<std::uint16_t>(GetTotalWeight(choices)));
    return GameCore::Utilities::WeightedVector<Id, 50>::Select(choices, roll, &WeightedChoice::index);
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

UnitManager& UnitManager::ForPlayer(const StartingGrants& grants, Id owner) {
    const auto& state = grants.players.at(owner);
    auto* manager = state.unit_manager;
    if (!manager || &manager->owner != &state || state.grants != &grants)
        throw std::logic_error("missing or mismatched player unit manager");
    return *manager;
}

}

namespace GameCore::Unit {

// Linux XP2 RVA 0x24227f0
void Instance::ChangeEraStrengthModifier(int delta) {
    health.strength_per_era = static_cast<Simulation::Initialization::Id>(Simulation::Initialization::Hash(health.strength_per_era) + Simulation::Initialization::Hash(delta));
}

} // namespace GameCore::Unit

namespace Simulation::Initialization {

// Linux XP2 RVA 0x242ce60
void UnitManager::ChangeEnableWallAttackWholeGame(Id delta) {
    wall_attack = static_cast<Id>(Hash(wall_attack) + Hash(delta));
}

// Linux XP2 RVA 0x2ba5fa0
void UnitManager::SetBannedProductionYield(PurchaseYield yield) {
    training.player.banned = yield;
    if (training.player.GetBannedProductionYield() != PurchaseYield::production) return;
    auto* cities = parent ? parent->EditCities() : nullptr;
    if (!cities) return;
    for (auto& [id, city] : cities->cities) {
        const auto type = city.queue.GetCurrentProduction(ProductionKind::unit);
        if (type == -1) continue;
        const auto& row = owner.grants->types.at(type);
        if (Harvest::NameToFormationClassType(row.formation_class) != 2)
            city.queue.PopFront();
    }
}

namespace {
void rebuild_training(UnitManager& manager) {
    manager.training.SetCanEverTrain(manager.rules->traits);
    if (!manager.training.creation) manager.owner.build_units = manager.training.player.build_units;
}
} // namespace

// Linux XP2 RVA 0x2421ea0
void UnitManager::ChangeFreePass(Id type) {
    if (!rules) throw std::logic_error("missing training traits");
    training.player.free_passes.push_back(type);
    rebuild_training(*this);
}

// Linux XP2 RVA 0x2ba5890
void UnitManager::RemoveFreePass(Id type) {
    if (!rules) throw std::logic_error("missing training traits");
    auto& passes = training.player.free_passes;
    std::vector<Id> kept;
    for (auto pass : passes)
        if (pass != type) kept.push_back(pass);
    passes = kept;
    rebuild_training(*this);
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
void ReleaseUnit(GameCore::Unit::Instance& unit, const GameEffects::Validation* validation) {
    unit.SetModifierObject({});
    if (validation) (void)validation->CheckNoUnitReferences(&unit);
    unit.operations.queue.clear();
    unit.disabled_operations.reset();
    unit.archive.formation_changed = nullptr;
    unit.vision.plots.clear();
    PlayerOperations::ReleaseArchaeology(unit.archaeology);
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
void StartingGrants::AssignBasePromotions(GameCore::Unit::Instance* unit) {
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
bool StartingGrants::CanHaveAbility(const GameCore::Unit::Instance& unit, Id index) const {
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
void StartingGrants::AddInitialAbilities(GameCore::Unit::Instance& unit) {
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
    return Eras::ScaleByPercentageClamped(*row->base_lifespan, AdjustForGameSpeed(100));
}

// Linux XP2 RVA 0x2c23dc0
void StartingGrants::ResetUnit(GameCore::Unit::Instance& unit) {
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
    GameCore::Unit::Hero{&unit}.Reset();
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
bool StartingGrants::InitializeUnit(GameCore::Unit::Instance& unit, bool starts_levied, bool scratch) {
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
    GameCore::Unit::SightModifiers::Reset(unit);
    GameCore::Unit::AttackRangeModifiers{unit}.Reset();
    moving.movement_owner = &player;
    if (game.player_lifecycle.diplomacy)
        moving.modifiers.diplomacy = game.players.at(unit.owner).GetDiplomacy();
    moving.owner = moving.original_owner = unit.owner;
    moving.type = unit.type;
    moving.attacks_remaining = moving.GetMaxNumAttacks();
    unit.SetCanAttackAfterMoving(true);
    ResetUnit(unit);
    if (!definition) {
        GameCore::Unit::SightModifiers::SetSightRange(unit, 3);
        moving.remaining_q8 = whole(2);
        return true;
    }
    const auto& type = *definition;
    moving.combat = unit.health.combat = type.combat;
    moving.ranged_combat = type.ranged;
    moving.bombard_combat = type.bombard;
    moving.base_moves = Simulation::Movement::GetBaseMoves(type);
    moving.can_capture = type.capture;
    moving.can_attack = type.attack;
    GameCore::Unit::SightModifiers::SetSightRange(unit, type.sight);
    unit.range = type.range;
    moving.remaining_q8 = whole(moving.GetMaxMoves());
    unit.build_charges = Simulation::Movement::GetBuildCharges(type);
    unit.park_charges = type.park_charges;
    unit.disaster_charges = type.disaster_charges;
    unit.religion.Initialize(unit, moving, type);
    if (component) component(UnitComponent::rock_band, unit);
    GameCore::Unit::Hero{}.Initialize(unit);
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
    if (UnitProgression::GetInitialLevel(type) >= 2 && !scratch) {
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
        if (hero_manager) GameCore::Unit::Hero{&unit}.Set(hero_class, *hero_manager);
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
void StartingGrants::CreateFormation(GameCore::Unit::Instance& unit) {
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
GameCore::Unit::Instance* StartingGrants::Create(Id owner, Hash hash, Hash city, UnitParameters params) {
    const auto* def = FindUnitDefinition(hash);
    if (!def) return nullptr;
    auto& state = State(owner);
    auto& roster = state.movement;
    GameCore::Unit::Instance* unit = nullptr;
    if (state.units.size() < 0x10000 && !state.FindByID(params.id)) {
        const auto& player = owner == Initializer::scratch_id ? game.scratch_player : game.players.at(owner);
        if (!formations && roster.formations.Find(params.formation))
            throw std::logic_error("joining a formation requires the formation manager");
        if (params.id != none && roster.units.contains(params.id))
            throw std::logic_error("unit slot already in use");
        unit = params.id == none ? state.AddUnitSlot() : state.AddUnitSlotAt(params.id);
        const auto id = unit->id;
        unit->type = static_cast<Id>(def - types.data());
        unit->GetAutoArchive() = UnitLifetime::GetComponentID(*unit).GetBits();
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
GameCore::Unit::Instance* StartingGrants::InitUnit(Id owner, PlotCoord location, Hash hash, Hash city) {
    auto* unit = Create(owner, hash, city);
    if (unit && location.IsValid()) Set(*unit, location, true);
    return unit;
}

// Linux XP2 RVA 0x26aef20
GameCore::Unit::Instance* StartingGrants::InitUnit(Id owner, Id type, PlotCoord location) {
    const auto* def = FindUnitDefinition(static_cast<Hash>(type));
    return def ? InitUnit(owner, location, def->hash) : nullptr;
}

// Linux XP2 RVA 0x26aeeb0
GameCore::Unit::Instance* StartingGrants::InitUnitByName(Id owner, const char* name, PlotCoord location) {
    return InitUnit(owner, location, GameCore::Utilities::MakeHash(name));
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
        const Policies::Context context{policies, civics, state.culture, techs, state.techs,
            game.GetCurrentGameTurn(), ConfiguredEra(), player.era};
        state.policies.SetCurrentGovernment(context, gov.id, state.policy_observer);
    }
    for (Id civic : rules.starting_civics) {
        if (civic != -1) state.culture.SetProgressingCivic(civics, civic, Simulation::Civics::InsertMode::Replace);
    }
}

} // namespace Simulation::Initialization

namespace GameCore::Map {

// XP2 pending 0x2a4f050
void SparseComponentIDGridEntry::Construct(unsigned int uiID, GameCore::Map::SparseComponentIDGrid * pkGrid) {
    /* XP2 assembly
    0x2a4f050: mov    DWORD PTR [rdi],esi
    0x2a4f052: mov    QWORD PTR [rdi+0x8],rdx
    0x2a4f056: ret
    */
    ::xp2::unimplemented(0x2a4f050);
}

// XP2 pending 0x2a4e240
void UnitContainer::Destruct() {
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
    ::xp2::unimplemented(0x2a4e240);
}

// XP2 pending 0x2a4e2d0
void UnitContainer::Construct(const GameCore::Map::UnitContainer & rhs) {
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
    ::xp2::unimplemented(0x2a4e2d0);
}

// XP2 pending 0x2a4e350
GameCore::Map::UnitContainer & UnitContainer::Assign(const GameCore::Map::UnitContainer & rhs) {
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
    ::xp2::unimplemented(0x2a4e350);
}

// XP2 pending 0x2a4ebe0
AutoVariableString UnitContainer::toString() const {
    /* XP2 assembly
    0x2a4ebe0: push   rbx
    0x2a4ebe1: mov    rbx,rdi
    0x2a4ebe4: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a4ebe9: mov    rax,rbx
    0x2a4ebec: pop    rbx
    0x2a4ebed: ret
    */
    ::xp2::unimplemented(0x2a4ebe0);
}

} // namespace GameCore::Map

namespace GameCore::Unit {

// XP2 pending 0x1fe4f00
GameCore::IDType Instance::GetAiController() const {
    /* XP2 assembly
    0x1fe4f00: mov    eax,DWORD PTR [rdi+0x308]
    0x1fe4f06: ret
    */
    ::xp2::unimplemented(0x1fe4f00);
}

// XP2 pending 0x213ca00
const GameCore::AI::Planning::Instance * Instance::GetAiPlanner() const {
    /* XP2 assembly
    0x213ca00: mov    rax,QWORD PTR [rdi+0xbc8]
    0x213ca07: ret
    */
    ::xp2::unimplemented(0x213ca00);
}

// XP2 pending 0x265ae30
const GameCore::Unit::Hero & Instance::GetHero() const {
    /* XP2 assembly
    0x265ae30: lea    rax,[rdi+0xce8]
    0x265ae37: ret
    */
    ::xp2::unimplemented(0x265ae30);
}

// XP2 pending 0x265ae50
GameCore::Unit::Hero & Instance::EditHero() {
    /* XP2 assembly
    0x265ae50: add    rdi,0xcd8
    0x265ae57: jmp    1f94a20 <FAutoVariable<GameCore::Unit::Hero, GameCore::Unit::Instance>::edit()@plt>
    */
    ::xp2::unimplemented(0x265ae50);
}

// Linux XP2 RVA 0x265af30
bool Instance::IsHero() const {
    return Hero(const_cast<Instance*>(this)).IsHero();
}

// XP2 pending 0x26d74f0
void Instance::SetAiGoal(const GameCore::PlotCoord & goal) {
    /* XP2 assembly
    0x26d74f0: add    rdi,0x310
    0x26d74f7: jmp    1eb6380 <void CopyAssignment<GameCore::PlotCoord, FAutoVariable<GameCore::PlotCoord, GameCore::Unit::Instance> >(FAutoVariable<GameCore::PlotCoord, GameCore::Unit::Instance>&, GameCore::PlotCoord const&)@plt>
    */
    ::xp2::unimplemented(0x26d74f0);
}

// XP2 pending 0x26d75c0
GameCore::PlotCoord Instance::GetAiGoal() const {
    /* XP2 assembly
    0x26d75c0: push   rbx
    0x26d75c1: mov    rbx,rdi
    0x26d75c4: add    rsi,0x320
    0x26d75cb: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26d75d0: mov    rax,rbx
    0x26d75d3: pop    rbx
    0x26d75d4: ret
    */
    ::xp2::unimplemented(0x26d75c0);
}

// XP2 pending 0x2805b90
GameCore::PlayerTypes Instance::GetBarbarianTargetPlayer() const {
    /* XP2 assembly
    0x2805b90: mov    eax,DWORD PTR [rdi+0x618]
    0x2805b96: ret
    */
    ::xp2::unimplemented(0x2805b90);
}

// XP2 pending 0x2c26a70
void Instance::Destruct() {
    /* XP2 assembly
    0x2c26a70: push   rbx
    0x2c26a71: mov    rbx,rdi
    0x2c26a74: call   1e0da80 <GameCore::Unit::Instance::~Instance()@plt>
    0x2c26a79: mov    rdi,rbx
    0x2c26a7c: pop    rbx
    0x2c26a7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2c26a70);
}

// XP2 pending 0x2c26a90
bool Instance::IsKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2c26a90: test   esi,esi
    0x2c26a92: sete   al
    0x2c26a95: ret
    */
    ::xp2::unimplemented(0x2c26a90);
}

// XP2 pending 0x2c26aa0
bool Instance::IsFinalKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2c26aa0: test   esi,esi
    0x2c26aa2: sete   al
    0x2c26aa5: ret
    */
    ::xp2::unimplemented(0x2c26aa0);
}

// XP2 pending 0x2c27370
void Instance::SetImmobile(bool bValue) {
    /* XP2 assembly
    0x2c27370: push   rax
    0x2c27371: mov    BYTE PTR [rsp+0x7],sil
    0x2c27376: add    rdi,0x2c8
    0x2c2737d: lea    rsi,[rsp+0x7]
    0x2c27382: call   1f2a340 <void CopyAssignment<bool, FAutoVariable<bool, GameCore::Unit::CInstance> >(FAutoVariable<bool, GameCore::Unit::CInstance>&, bool const&)@plt>
    0x2c27387: pop    rax
    0x2c27388: ret
    */
    ::xp2::unimplemented(0x2c27370);
}

// Linux XP2 RVA 0x2c28c90
void Instance::ChangeDisasterCharges(int change, Simulation::SkipTurn::Effects* reports) {
    const Simulation::Initialization::Id previous = disaster_charges;
    disaster_charges = std::max(0, Simulation::Initialization::Id(Simulation::Initialization::Hash(previous) + Simulation::Initialization::Hash(change)));
    if (change && reports)
        reports->Send(owner, id, {Simulation::SkipTurn::EventType(0xb2176dc4), 0, disaster_charges, previous});
}

// Linux XP2 RVA 0x2c28d20
const char * Instance::GetName() const {
    const auto* definition = GameCore::Definitions::GetUnitDefinitions().Find(type);
    if (!definition) return "Unknown Unit";
    if (IsGreatPerson()) {
        const auto& people = GameCore::Definitions::GetGreatPersonIndividualDefinitions();
        if (const auto* person = people.Find(GetGreatPerson().individual)) return person->GetName();
    }
    return veteran_name.empty() ? definition->GetName() : veteran_name.c_str();
}

// Linux XP2 RVA 0x2c28e00
int Instance::GetNoDefensiveBonusCount() const { return 0; }

// Linux XP2 RVA 0x2c29040
void Instance::ChangeUpgradeDiscount(int iDiscount) {
    veteran.discount = static_cast<Simulation::Initialization::Id>(std::int64_t{veteran.discount} + iDiscount);
    if (veteran.discount < 0) veteran.discount = 0;
}

} // namespace GameCore::Unit

namespace Simulation::Initialization {

// Resolve the live grant catalog in the same order as Types::GetTypeIndexT.
Id StartingGrants::AbilityIndex(Hash key) const {
    if (key < abilities.size()) return static_cast<Id>(key);
    if (key != none && IsHash(key)) {
        for (auto i = abilities.size(); i != 0; --i)
            if (abilities[i - 1].hash == key) return static_cast<Id>(i - 1);
    }
    return -1;
}

}

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c295b0
Simulation::Initialization::Id Instance::GetAbilityCount(const Simulation::Initialization::StartingGrants& grants, Simulation::Initialization::Id ability) const {
    const Simulation::Initialization::Id index = grants.AbilityIndex(ability);
    return Simulation::Initialization::Hash(index) < veteran.abilities.size() ? veteran.abilities[index] : 0;
}

// XP2 pending 0x2c29880
bool Instance::RestoreVisualState() {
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
    ::xp2::unimplemented(0x2c29880);
}

} // namespace GameCore::Unit
