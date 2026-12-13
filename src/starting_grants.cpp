#include "c6/starting_grants.hpp"
#include "c6/espionage.hpp"
#include "c6/improvement_entry.hpp"
#include "c6/fortify.hpp"
#include "c6/discovery.hpp"
#include "c6/plot_yield.hpp"
#include "c6/resource_reveal.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <numeric>
#include <stdexcept>

namespace c6::initialization {
namespace {

Id whole(Id value) {
    return static_cast<Id>(static_cast<Hash>(value) << 8);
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

// Local slot selection shared by units and formations. The maps own the objects.
movement::Id ComponentSlots::Allocate(std::size_t count) {
    if (count > 0xffff) throw std::length_error("component slots exhausted");
    const auto slot = released.empty() ? static_cast<Hash>(count) : released.back();
    if (!released.empty()) released.pop_back();
    serial += 0x10000u;
    return serial | slot;
}

// Linux XP2 RVA 0x2d577c0
Hash MakeHash(const char* name) {
    Hash crc = none;
    while (*name) {
        crc ^= static_cast<unsigned char>(*name++);
        for (unsigned bit = 0; bit < 8; ++bit) {
            crc = (crc >> 1) ^ ((crc & 1) ? 0xedb88320u : 0u);
        }
    }
    return crc;
}

std::optional<research::BoostPlayer> StartingGrants::FindBoostPlayer(Id owner) {
    const auto it = players.find(owner);
    if (it == players.end()) return std::nullopt;
    auto& state = it->second;
    return research::BoostPlayer{state.techs, state.culture, state.research_effects,
                                 false, game.config.slots.at(owner).level == barbarian};
}

GrantPlayer& StartingGrants::State(Id owner) {
    if (auto it = players.find(owner); it != players.end()) return it->second;
    const auto& slot = game.config.slots.at(owner);
    GrantPlayer state{Treasury{owner}, religion::PlayerReligion{owner, slot.level, slot.IsMajor()},
        research::PlayerTechs{techs}, civics::PlayerCulture{civics}, policies::PlayerPolicies{policies}};
    state.movement.civilization_level = slot.level;
    state.research_effects.player = owner;
    state.research_effects.team = slot.team;
    state.research_effects.boost_manager = boost_manager;
    state.culture.boost_manager = boost_manager;
    state.culture.owner = owner;
    state.build_units.resize(types.size());
    std::iota(state.build_units.begin(), state.build_units.end(), 0);
    return players.emplace(owner, std::move(state)).first->second;
}

const UnitType* StartingGrants::Definition(Id index) const {
    return index >= 0 && static_cast<std::size_t>(index) < types.size() ? &types[index] : nullptr;
}

// Linux XP2 RVA 0x1ffc150
const UnitType* StartingGrants::FindUnitDefinition(Hash key) const {
    if (key < types.size()) return &types[key];
    // Equal hashes were inserted at lower_bound, so the newest wins.
    const auto it = std::find_if(types.rbegin(), types.rend(),
        [key](const UnitType& type) { return type.hash == key; });
    return it == types.rend() ? nullptr : &*it;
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
    return game.config.slots.at(owner).IsHuman();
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

// The native container looks up the low word alone, even for an old ID.
// Linux XP2 RVA 0x2ba5580
StartingUnit* GrantPlayer::FindByID(movement::Id id) {
    if (id == none) return nullptr;
    const auto slot = id & 0xffff;
    const auto it = units.lower_bound(slot);
    return it != units.end() && (it->first & 0xffff) == slot ? &it->second : nullptr;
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

// Linux XP2 RVA 0x2a4ed80
bool RemoveOccupant(std::vector<Occupant>& units, Occupant unit) {
    const auto it = std::ranges::find(units, unit);
    if (it == units.end()) return false;
    units.erase(it);
    return true;
}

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
    return map.GetGridWidth();
}

// Linux XP2 RVA 0x2a4ef80
Hash UnitLayer::GetHeight() const {
    return map.GetGridHeight();
}

// Linux XP2 RVA 0x2a4e170
bool UnitLayer::Contains(Occupant unit, Id x, Id y) const {
    const auto* list = Get({x, y});
    return list && FindOccupant(*list, unit);
}

// Linux XP2 RVA 0x2a4e1a0
void UnitLayer::Clear(Id x, Id y) {
    // This overload leaves the allocation counter unchanged.
    plots.erase(map.GetPlotIndex(x, y));
}

// Linux XP2 RVA 0x2a4ddc0
void UnitLayer::Clear() {
    plots.clear();
    allocations = 0;
}

// Linux XP2 RVA 0x2a4e270
void UnitContainer::DestroyLayers() {
    layers.clear();
}

// Linux XP2 RVA 0x2a4e480
void UnitContainer::Initialize(Hash columns, Hash rows) {
    if (!layers.empty()) {
        const auto& first = layers.front();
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
    if (!map.IsPlot(index)) return nullptr;
    const auto it = plots.find(index);
    return it == plots.end() ? nullptr : &it->second;
}

// Linux XP2 RVA 0x2a4e030
const std::vector<Occupant>* UnitLayer::Get(PlotCoord location) const {
    return Get(map.GetPlotIndex(location));
}

// Linux XP2 RVA 0x2a4e040
bool UnitLayer::Add(Occupant unit, Hash index) {
    if (!map.IsPlot(index)) return false;
    auto [it, created] = plots.try_emplace(index);
    if (created) ++allocations;
    if (!FindOccupant(it->second, unit)) it->second.push_back(unit);
    return true;
}

// Linux XP2 RVA 0x2a4e0b0
bool UnitLayer::Add(Occupant unit, PlotCoord location) {
    return Add(unit, map.GetPlotIndex(location));
}

// Linux XP2 RVA 0x2a4e100
bool UnitLayer::Remove(Occupant unit, PlotCoord location) {
    const auto it = plots.find(map.GetPlotIndex(location));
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
    layers.push_back({layer, map});
    return layers.back();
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

// Linux XP2 RVA 0x2a4e7f0
void UnitContainer::AddUnit(Occupant unit, PlotCoord location, Id layer, const Map& map) {
    AddLayer(layer, map).Add(unit, location);
}

// Linux XP2 RVA 0x2a4e820
Id UnitContainer::RemoveUnit(Occupant unit, PlotCoord location, Id layer) {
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

// Partial. Starting placements pass an empty filter.
// Linux XP2 RVA 0x2c42d70
const Map::Plot* StartingGrants::FindAlternateLocation(const StartingUnit& unit, PlotCoord center,
                                                       Id range, bool skip_center) const {
    if (!game.map || !plot) throw std::logic_error("alternate placement requires map queries");
    const auto& map = *game.map;
    const auto& type = types.at(unit.type);
    const Id layer = unit.layer == -1 ? type.layer : unit.layer;
    const auto* origin = map.GetPlot(center);
    if (!origin) return nullptr;
    const auto home = plot(unit, *origin);
    Id area = home.area;
    if (type.domain == 0 && !home.water) {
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
            if (!IsValidLocation(unit, location, 0x40, nullptr, INT32_MAX)) continue;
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

// Partial. Starting units only, without custom filters or barbarian clan rules.
// Linux XP2 RVA 0x2c424c0
Id StartingGrants::IsValidLocation(const StartingUnit& unit, PlotCoord location, Hash flags,
                                    PlotCoord* result, Id range) const {
    if (!game.map || !plot) throw std::logic_error("placement requires map queries");
    const auto* target = game.map->GetPlot(location);
    bool invalid_plot = !target;
    if (target && !(flags & 0x20)) {
        const auto tile = plot(unit, *target);
        const auto& moving = players.at(unit.owner).movement.units.at(unit.id);
        const auto& type = types.at(unit.type);
        invalid_plot = tile.impassable || GetInvalidTerrain(moving, tile.terrain);
        if (!tile.city_domain_valid &&
            ((moving.domain == 2 && tile.water && !moving.can_embark) ||
             (moving.domain == 0 && !tile.water && !(flags & 0x80)))) invalid_plot = true;
        if (type.spy && !tile.district) invalid_plot = true;
        const bool foreign = tile.owner != -1 && tile.owner != unit.owner;
        if (foreign && tile.blocked_entry) invalid_plot = true;
        if (tile.defender && (!(flags & 1) || (moving.IsEmbarked() && tile.defender_embarked))) {
            invalid_plot = true;
        }
        if (!invalid_plot && foreign && !type.spy && !type.trader) {
            if (tile.war) {
                invalid_plot = tile.defensible &&
                    (moving.ranged_combat > moving.combat || (flags & 0x40) ||
                     moving.bombard_combat > moving.combat ||
                     (fortify::IsCombat(moving) && !(flags & 1)));
            } else if ((flags & 3) != 3) {
                invalid_plot = tile.borders_closed || (tile.district && tile.district_defense_q8 > 0);
            }
        }
    }
    if (invalid_plot && !(flags & 0x30)) return 0;
    if (!invalid_plot && !(flags & 0x20)) {
        if (result) *result = target->location;
        return 1;
    }
    const auto* alternate = FindAlternateLocation(unit, location, range == INT32_MAX ? 10 : range, true);
    if (!result || !alternate) return 0;
    *result = alternate->location;
    return 2;
}

// Linux XP2 RVA 0x2baa9e0
Id StartingGrants::Set(StartingUnit& unit, Id x, Id y, Hash options, Hash validation) {
    return Set(unit, PlotCoord{x, y}, options, validation);
}

// Partial. Resolved visibility and entry effects. City identity, movement
// reports and the placement rule listeners still require host support.
// Linux XP2 RVA 0x2c41520
Id StartingGrants::Set(StartingUnit& unit, PlotCoord destination, Hash options, Hash validation) {
    Id status = 1;
    if (options & 1) {
        PlotCoord alternate = invalid;
        status = IsValidLocation(unit, destination, validation, &alternate, INT32_MAX);
        if (!status) return 0;
        if (status == 2) destination = alternate;
    }
    const auto from = unit.operations.location;
    if (!game.map) {
        unit.operations.SetLocation(destination);
        Signal(GrantStep::entry_effects, unit.owner, &unit);
        return status;
    }
    const auto& map = *game.map;
    const auto* dest = map.GetPlot(destination);
    if (destination.IsValid() && (!dest || !plot)) throw std::invalid_argument("missing starting destination");
    auto& state = State(unit.owner);
    auto& moving = state.movement.units.at(unit.id);
    const Occupant key{unit.owner, unit.id};
    const Id prior = from.IsValid() ? map.GetPlotIndex(from) : -1;
    const bool was_embarked = moving.IsEmbarked();
    const bool was_visible = from.IsValid() && locally_visible && locally_visible(unit, from, false);
    Id layer = -1;
    if (from.IsValid()) {
        layer = occupants.RemoveUnit(key, from, -1);
        if (layer == 0) --layer_zero_counts[prior];
        if (layer != -1 && !destination.IsValid()) {
            if (unit_sight) unit_sight->UpdateMap(unit, from, false);
            else Signal(GrantStep::remove_sight, unit.owner, &unit, prior);
        }
    }
    unit.operations.SetLocation(destination);
    if (moving.formation) state.formation_locations[*moving.formation] = destination;
    if (!destination.IsValid()) return status;

    const auto tile = plot(unit, *dest);
    const bool open_water = tile.water && !tile.city_domain_valid;
    const bool transition = open_water ? !was_embarked && moving.can_embark : was_embarked;
    unit.layer = layer == -1 ? types.at(unit.GetType()).layer : layer;
    moving.layer = unit.layer;
    occupants.AddUnit(key, destination, unit.layer, map);
    if (unit.layer == 0) ++layer_zero_counts[map.GetPlotIndex(destination)];
    const auto complete = [&] {
        if (!unit.operations.GetNeedsMovementCompletion()) return;
        unit.operations.SetNeedsMovementCompletion(false);
        Signal(GrantStep::movement_completed, unit.owner, &unit, prior);
    };
    const bool visible = locally_visible && locally_visible(unit, destination, true);
    if (!was_visible && visible) complete();
    if (transition) {
        complete();
        if (moving.IsEmbarked() != open_water) {
            unit.health.embarked = moving.embarked = open_water;
            if (embark_changed) embark_changed(unit, open_water, from.IsValid());
        }
    }
    const bool defer = from.IsValid() && ((options & 4) || ((options & 2) &&
        (moving.GetDomain() == 1 || map.GetPlotDistance(prior, dest->index) == 1)));
    if (defer) unit.operations.SetNeedsMovementCompletion(true);
    else complete();
    if ((was_visible && !visible) || transition) complete();

    if (unit_sight) unit_sight->UpdateMap(unit, destination, true);
    else Signal(GrantStep::sight, unit.owner, &unit, prior);
    if (entry) entry->UnitMoved(unit, from);
    else Signal(GrantStep::improvement_moved, unit.owner, &unit, prior);
    fortify::SetFortifyTurns(unit.operations, 0);
    const auto grants = plot(unit, *dest);
    if (grants.improvement || grants.fortification != 0) {
        if (!grants.improvement_pillaged && grants.fortification > 0)
            fortify::SetFortifyTurns(unit.operations, grants.fortification);
    } else {
        for (const auto turns : grants.building_fortification)
            if (turns > 0) fortify::SetFortifyTurns(unit.operations, turns);
    }
    Signal(GrantStep::entry_effects, unit.owner, &unit, prior);
    if (check_siege) check_siege(unit.operations.location, unit.owner);
    if (game.visibility && game.visibility->discovery)
        game.visibility->discovery->after_placement(key.owner, key.id, from);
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

// Linux XP2 RVA 0x2ba6f70
bool GrantPlayer::HasBasePromotion(Id type, Id promotion) const {
    return std::ranges::any_of(base_promotions, [=](const auto& row) {
        return row.type == type && row.promotion == promotion;
    });
}

// Partial. XP2 edits a stack copy and passes its address to erase. With the
// stack above the vector storage, erase skips the move and decrements end.
// Linux XP2 RVA 0x2ba6d00
bool GrantPlayer::ChangeBasePromotionCount(Id type, Id promotion, Id delta) {
    if (type == -1 || promotion == -1) return false;
    bool found = false;
    for (const auto row : base_promotions) {
        if (row.type != type || row.promotion != promotion) continue;
        found = true;
        if (static_cast<std::int64_t>(row.count) + delta <= 0) {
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
        if (experience) experience(*unit).SetPromotion(row.promotion);
        else unit->promotions.insert(row.promotion);
        Signal(GrantStep::promotion, unit->owner, unit, row.promotion);
    }
}

// Partial. Ordinary new units. Special unit subsystems and ability effects
// still require bindings. The caller can supply live experience views.
// Linux XP2 RVA 0x2c26ab0
bool StartingGrants::InitializeUnit(StartingUnit& unit) {
    const auto& type = types.at(unit.type);
    auto& moving = State(unit.owner).movement.units.at(unit.id);
    auto* xp = experience ? &experience(unit) : nullptr;
    if (xp) xp->Initialize();
    unit.health.barbarian = unit.IsBarbarian(game);
    unit.health.combat = type.combat;
    unit.military_formation = type.combat > 0 ? 0 : -1;
    moving.owner = moving.original_owner = unit.owner;
    moving.type = unit.type;
    moving.domain = type.domain;
    moving.combat = type.combat;
    moving.ranged_combat = type.ranged;
    moving.bombard_combat = type.bombard;
    moving.base_moves = type.base_moves;
    moving.can_capture = type.capture;
    moving.can_attack = type.attack;
    moving.attacks_remaining = moving.GetMaxNumAttacks();
    unit.sight = type.sight;
    unit.range = type.range;
    moving.remaining_q8 = whole(moving.GetMaxMoves());
    unit.build_charges = type.build_charges;
    unit.park_charges = type.park_charges;
    unit.disaster_charges = type.disaster_charges;
    unit.religion.Initialize(unit, moving, type);
    unit.zoc = type.zoc;
    unit.action_charges = type.action_charges;
    moving.invalid_terrain.resize(terrain_count);
    SetInvalidTerrain(moving, 16);
    Signal(GrantStep::initial_abilities, unit.owner, &unit);
    AssignBasePromotions(&unit);
    if (type.initial_level >= 2) {
        if (xp) xp->ChangeExperience(xp->GetExperienceForNextLevel());
        Signal(GrantStep::initial_experience, unit.owner, &unit);
    }
    return true;
}

// Partial. One member per new formation, no reattachment.
// Linux XP2 RVA 0x2b04e20
void StartingGrants::CreateFormation(StartingUnit& unit) {
    auto& state = State(unit.owner);
    auto& roster = state.movement;
    auto& member = roster.units.at(unit.id);
    if (member.formation) throw std::logic_error("unit already assigned to a formation");
    const auto id = state.formation_slots.Allocate(roster.formations.size());
    if (roster.formations.contains(id)) throw std::logic_error("formation slot already in use");
    roster.formations[id].members.push_back(unit.id);
    member.formation = id;
    state.formation_locations[id] = invalid;
    roster.UpdateAttributes(id, reports);
}

// Partial. No requested IDs, existing formations or scratch players.
// Linux XP2 RVA 0x2ba4f30
StartingUnit* StartingGrants::Create(Id owner, Hash hash, Hash city) {
    const auto* def = FindUnitDefinition(hash);
    if (!def) return nullptr;
    auto& state = State(owner);
    auto& roster = state.movement;
    const auto id = state.unit_slots.Allocate(state.units.size());
    const Id type = static_cast<Id>(def - types.data());
    if (state.units.contains(id) || roster.units.contains(id)) {
        throw std::logic_error("unit slot already in use");
    }
    auto* unit = &state.units.emplace(id, StartingUnit{owner, type, id}).first->second;
    roster.units.try_emplace(id);
    if (InitializeUnit(*unit)) {
        state.peak_units = std::max(state.peak_units, static_cast<Hash>(state.units.size()));
        CreateFormation(*unit);
        roster.RestoreMovement(*roster.units.at(id).formation, reports);
        if (def->spy || def->archaeologist) unit->citizen_name = GetNextCitizenNameIndex(owner, 0);
    } else {
        state.units.erase(id);
        state.unit_slots.released.push_back(static_cast<std::uint16_t>(id));
        roster.units.erase(id);
        unit = nullptr;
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

// Partial. The start-era diplomatic victory point contribution is stored
// separately. The general tracked-value history and tooltip are omitted.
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
    if (!has_objects && (is_major || FindUnitDefinition(MakeHash("UNIT_SETTLER")))) {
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
        Signal(GrantStep::diplo_vp, owner, nullptr, *rules.diplo_vp);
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
