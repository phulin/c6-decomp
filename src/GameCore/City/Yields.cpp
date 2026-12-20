#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/DistrictYields.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "Simulation/FoundCity/CityHexspace.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "Simulation/YieldIndexList.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/Player/Trade.hpp"

#include <algorithm>
#include <array>
#include <span>
#include <tuple>

namespace Simulation {

std::size_t CityYieldCount(const GameCore::Map::Improvement::Yields& rules) {
    return rules.defs.yields.empty() ? 6 : rules.defs.yields.size();
}

namespace {
using Index = CityYields::Index;
using Hash = CityYields::Hash;

Index add(Index a, Index b) {
    return static_cast<Index>(static_cast<Hash>(a) + b);
}

Index product(Index a, Index b) {
    return static_cast<Index>(std::int64_t{a} * b);
}

Index q8(Index amount) {
    return product(amount, 256);
}

Index multiply(Index a, Index b) {
    return static_cast<Index>((std::int64_t{a} * b) >> 8);
}

Index sum_rows(const std::vector<PlotYield::Change>& rows, Index yield) {
    Index total = 0;
    for (const auto& row : rows) {
        if (row.yield != -1 && row.yield == yield) total = add(total, row.amount);
    }
    return total;
}

template<class Rows>
auto first_adjustment(
    Rows& rows, Index type, Index yield,
    const std::map<Index, Index>& replacements) -> decltype(rows.data()) {
    for (auto& row : rows) {
        if (row.building == type && row.yield == yield) return &row;
        const auto it = replacements.find(row.building);
        if (it != replacements.end() && it->second == type && row.yield == yield) return &row;
    }
    return nullptr;
}

void remove_adjustment(std::vector<BuildingAdjustment>& rows, BuildingAdjustment* row) {
    if (!row) return;
    *row = rows.back();
    rows.pop_back();
}

const DistrictWork* placed(const GameCore::Map::Improvement::Yields& rules, Index plot) {
    if (!rules.map.GetPlot(plot)) return nullptr;
    const auto* state = rules.plots.at(plot).district;
    return state ? state->instance : nullptr;
}

Index district_value(const CityYields& city, const PlotYield::DistrictState& state, Index yield) {
    if (state.instance && state.instance->yields) return state.instance->yields->GetYield(yield);
    return city.district_yield(state, yield);
}

GameAttribute zero_yield() {
    GameAttribute result;
    result.modifier.minimum_q8 = q8(-100);
    return result;
}

} // namespace

Index CityYields::GetPlotWorkers(const GameCore::Map::IInstance::Plot& plot) const {
    if (citizens.parent) return citizens.GetPlotWorkers(rules.map, &plot);
    // Standalone yield inputs can supply an index list without a parent city.
    const auto found = std::ranges::find(state.plots, plot.index);
    const auto index = found == state.plots.end() ? -1 : static_cast<Index>(found - state.plots.begin());
    return citizens.GetPlotIndexWorkers(index);
}

// Linux XP2 RVA 0x2895950
Index CityYields::GetYieldFromTiles(Index yield) const {
    Index total = 0;
    const auto worked = [&](const auto* plot) {
        if (!plot) return;
        const auto workers = GetPlotWorkers(*plot);
        if (workers > 0) {
            const auto amount = rules.GetPlotYield(*plot, yield, state.key.owner, false);
            total = add(total, q8(product(workers, amount)));
        }
    };
    // A newly placed city can have assigned citizens before a host has
    // populated its optional plot list. XP2 reads the city hexspace directly.
    if (state.plots.empty() && citizens.parent && &citizens.parent->plot_state == &state &&
        citizens.parent->GetLocation().IsValid()) {
        using Hex = FoundCity::CityHexspace;
        for (unsigned i = 0; i < Hex::GetNumPlots(); ++i)
            worked(Hex::GetPlotFromCityIndex(rules.map, *citizens.parent, i));
    } else {
        for (const auto index : state.plots) worked(rules.map.GetPlot(index));
    }
    if (capital) {
        for (const auto type : outside_improvements) {
            if (type == -1) continue;
            for (const auto index : improvements ? std::span<const int>(improvements->Plots()) : improvement_plots) {
                const auto* plot = rules.map.GetPlot(index);
                if (plot && rules.plots.at(index).improvement == type) {
                    total = add(total, q8(rules.GetPlotYield(*plot, yield, state.key.owner, false)));
                }
            }
        }
    }
    return total;
}

// Linux XP2 RVA 0x2895f50
Index CityYields::GetYieldFromPopulation(Index yield) const {
    const auto& types = rules.defs.types;
    Index total = 0;
    if (yield == types.science || yield == types.culture) {
        const auto percent = yield == types.science ? 50 : 30;
        total = multiply(q8(city.GetPopulation()), q8(percent)) / 100;
    } else if (yield == types.gold && citizens.GetNumUnassignedCitizens() > 0) {
        total = multiply(q8(citizens.GetNumUnassignedCitizens()), q8(50)) / 100;
    }
    return add(total, multiply(effects.at(yield).extra_per_population_q8, q8(city.GetPopulation())));
}

// Linux XP2 RVA 0x2889060
Index CityYields::GetGoldFromCitizens() const {
    const auto amount = gold ? gold->gold_per_citizen : gold_per_citizen;
    return amount > 0 ? q8(product(city.GetPopulation(), amount)) : 0;
}

// Linux XP2 RVA 0x26ac150
Index CityYields::GetGenericEquivalent(Index type) const {
    const auto& rows = buildings.at(type).replaces;
    return rows.empty() ? type : rows.front();
}

// Linux XP2 RVA 0x28653f0
BuildingAdjustment* CityYields::FindUpdateModifier(Index type, Index yield) {
    for (auto& row : modifiers)
        if (row.building == type && row.yield == yield) return &row;
    return nullptr;
}

// Linux XP2 RVA 0x2865450
void CityYields::RemoveYieldModifier(Index type, Index yield) {
    remove_adjustment(modifiers, FindUpdateModifier(type, yield));
}

// Linux XP2 RVA 0x2865350
void CityYields::ChangeYieldModifier(Index type, Index yield, Index delta) {
    if (auto* row = FindUpdateModifier(type, yield)) {
        const auto value = add(row->amount, delta);
        if (value == 0) RemoveYieldModifier(type, yield);
        else row->amount = value;
    } else if (type != -1 && yield != -1) modifiers.push_back({type, yield, delta});
}

// Linux XP2 RVA 0x2865570
void CityYields::ChangeWonderYieldChange(Index yield, Index delta) {
    for (auto& row : wonder_changes) {
        if (row.yield == yield) {
            row.amount = add(row.amount, delta);
            return;
        }
    }
    wonder_changes.push_back({yield, delta});
}

// Linux XP2 RVA 0x2865680
BuildingAdjustment* CityYields::FindUpdateChange(Index type, Index yield) {
    return first_adjustment(adjustments, type, yield, build_building);
}

// Linux XP2 RVA 0x2865710
void CityYields::RemoveYieldChange(Index type, Index yield) {
    remove_adjustment(adjustments, FindUpdateChange(type, yield));
}

// Linux XP2 RVA 0x28655e0
void CityYields::ChangeYieldChange(Index type, Index yield, Index delta) {
    if (auto* row = FindUpdateChange(type, yield)) {
        const auto value = add(row->amount, delta);
        if (value == 0) RemoveYieldChange(type, yield);
        else row->amount = value;
    } else if (type != -1 && yield != -1) adjustments.push_back({type, yield, delta});
}

// Linux XP2 RVA 0x2865c10
BuildingAdjustment* CityYields::FindUpdateChangeCityStates(Index type, Index yield) {
    return first_adjustment(city_states, type, yield, build_building);
}

// Linux XP2 RVA 0x2865ca0
void CityYields::RemoveYieldChangeCityStates(Index type, Index yield) {
    remove_adjustment(city_states, FindUpdateChangeCityStates(type, yield));
}

// Linux XP2 RVA 0x2865b70
void CityYields::ChangeYieldChangeCityStates(Index type, Index yield, Index delta) {
    if (auto* row = FindUpdateChangeCityStates(type, yield)) {
        const auto value = add(row->amount, delta);
        if (value == 0) RemoveYieldChangeCityStates(type, yield);
        else row->amount = value;
    } else if (type != -1 && yield != -1) city_states.push_back({type, yield, delta});
}

// Linux XP2 RVA 0x2865510
const BuildingAdjustment* CityYields::FindYieldModifier(Index type, Index yield) const {
    for (const auto& row : modifiers) {
        if (row.building == type && row.yield == yield) return &row;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2865970
const BuildingAdjustment* CityYields::FindYieldChange(Index type, Index yield) const {
    return first_adjustment(adjustments, type, yield, build_building);
}

// Linux XP2 RVA 0x2865d50
const BuildingAdjustment* CityYields::FindYieldChangeCityStates(Index type, Index yield) const {
    return first_adjustment(city_states, type, yield, build_building);
}

// Linux XP2 RVA 0x2865780
Index CityYields::GetYieldChange(Index type, Index yield) const {
    const auto& def = buildings.at(type);
    DistrictCopy copy{-1, -1};
    for (const auto& row : def.copies) {
        if (row) copy = *row;
    }
    Index amount = 0;
    if (copy.new_yield == yield && copy.old_yield != -1) {
        const auto* prerequisite = def.prerequisite;
        const auto* work = queue.effects.districts;
        const auto* production = queue.effects.buildings;
        if (work && production && static_cast<Hash>(type) < production->definitions.size()) {
            const auto required = production->definitions[type].rules.prerequisite_district;
            const auto* district = required == -1 ? nullptr :
                work->GetDistrict(work->Roster().GetBuildDistrict(required), false);
            prerequisite = district ? &district->state : nullptr;
        }
        if (prerequisite) amount = district_value(*this, *prerequisite, copy.old_yield);
    }
    if (def.wonder) {
        for (const auto& row : wonder_changes) {
            if (row.yield == yield) {
                amount = add(amount, row.amount);
                break;
            }
        }
    }
    const auto* row = FindYieldChange(type, yield);
    return row ? add(amount, row->amount) : amount;
}

// Linux XP2 RVA 0x2865a00
void CityYields::ChangeYieldChangeFromFeature(Index feature, Index yield, Index delta) {
    // Negative deltas copy a prefix to a temporary that is destroyed without
    // replacing the stored vector. Zero follows the append path.
    if (delta >= 0 && feature != -1 && yield != -1) features.push_back({feature, yield, delta});
}

// Linux XP2 RVA 0x2865b00
Index CityYields::GetYieldChangeFromFeature(Index feature, Index yield) const {
    Index total = 0;
    for (const auto& row : features) {
        if (row.feature == feature && row.yield == yield) total = add(total, row.amount);
    }
    return total;
}

// Linux XP2 RVA 0x28654c0
Index CityYields::GetYieldModifier(Index type, Index yield) const {
    const auto* row = FindYieldModifier(GetGenericEquivalent(type), yield);
    return row ? row->amount : 0;
}

// Linux XP2 RVA 0x2865d10
Index CityYields::GetYieldChangeCityStates(Index type, Index yield) const {
    const auto* row = FindYieldChangeCityStates(type, yield);
    return row ? row->amount : 0;
}

// Linux XP2 RVA 0x28969f0
Index CityYields::CalculateYieldFromBuildingType(Index type, Index yield, bool powered) const {
    const auto& def = buildings.at(type);
    if (!def.valid) return 0;
    Index total = q8(sum_rows(def.changes, yield));
    if (powered) {
        for (const auto& row : def.powered) {
            if (row.yield != -1 && row.yield == yield) {
                total = add(total, q8(row.amount));
                total = add(total, q8(effects.at(yield).powered_row_bonus));
            }
        }
    }
    return total;
}

// Linux XP2 RVA 0x2896bb0
Index CityYields::ApplyYieldModifiers(Index base_q8, Index type, Index yield) const {
    // Use the same fixed-point steps as the growth component's food projection.
    BuildingFood steps;
    steps.adjustment = GetYieldChange(type, yield);
    const auto location = state.buildings ? state.buildings->GetBuildingLocation(type) : -1;
    if (rules.map.GetPlot(location)) {
        const auto feature = rules.plots.at(location).feature;
        if (feature != -1) steps.feature = GetYieldChangeFromFeature(feature, yield);
    }
    steps.modifier_percent = GetYieldModifier(type, yield);
    steps.city_states = GetYieldChangeCityStates(type, yield);
    return City::ApplyBuildingFoodModifiers(base_q8, steps);
}

// Linux XP2 RVA 0x2897020
Index CityYields::CalculateYieldFromOwnedBuilding(Index type, Index yield) const {
    const auto* owned = state.buildings;
    if (!owned || !owned->HasBuilding(type) || owned->IsPillaged(type)) return 0;
    const auto& def = buildings.at(type);
    if (!def.valid) return 0;
    auto value = CalculateYieldFromBuildingType(type, yield, fully_powered);
    const auto age = static_cast<Index>(std::int64_t{game_era} - owned->GetEraCreated(type));
    if (age > 0) value = add(value, q8(product(age, sum_rows(def.per_era, yield))));
    value = ApplyYieldModifiers(value, type, yield);
    if (def.regional_range > 0) {
        const auto plot = owned->GetBuildingLocation(type);
        if (const auto* source = placed(rules, plot))
            value = add(value, q8(source->GetExtraRegionalYield(yield)));
        else if (const auto it = regional_districts.find(plot); it != regional_districts.end())
            value = add(value, q8(sum_rows(it->second.extra, yield)));
    }
    return value;
}

// Linux XP2 RVA 0x2896d00
Index CityYields::CalculateRegionalYield(Index type, Index yield, Index& sum_q8) const {
    Index best = 0;
    sum_q8 = 0;
    const auto& def = buildings.at(type);
    const auto visit = [&](const PlotYield::CityState& source) {
        const auto* owned = source.buildings;
        if (!owned || !owned->HasBuilding(type) || owned->IsPillaged(type) || !def.valid) return;
        const auto plot = owned->GetBuildingLocation(type);
        const auto it = regional_districts.find(plot);
        const auto extra = it == regional_districts.end() ? nullptr : &it->second;
        const auto* district = placed(rules, plot);
        const auto range = add(def.regional_range, district && district->native
            ? district->native->GetExtraRegionalRange() : extra ? extra->range : 0);
        if (rules.map.GetPlotDistance(state.center, plot) > range) return;
        const bool local = source.key == state.key;
        const bool powered = local ? fully_powered : other_power.at(source.key.id);
        auto value = CalculateYieldFromBuildingType(type, yield, powered);
        if (local) value = ApplyYieldModifiers(value, type, yield);
        if (district) value = add(value, q8(district->GetExtraRegionalYield(yield)));
        else if (extra) value = add(value, q8(sum_rows(extra->extra, yield)));
        sum_q8 = add(sum_q8, value);
        best = std::max(best, value);
    };
    bool visited_self = false;
    for (const auto& source : rules.cities) {
        if (source.key.owner != state.key.owner) continue;
        if (source.key == state.key) visited_self = true;
        visit(source);
    }
    if (!visited_self) visit(state);
    return best;
}

// Linux XP2 RVA 0x2896ff0
bool CityYields::IsAllowIncomingRegionalStacking(Index yield) const {
    return static_cast<Hash>(yield) < effects.size() && effects[yield].regional_stacking > 0;
}

// Linux XP2 RVA 0x2895b60
TrackedValue CityYields::CalculateYieldFromBuildings(Index yield) const {
    TrackedValue total;
    for (Index type = 0; static_cast<Hash>(type) < buildings.size(); ++type) {
        const auto& def = buildings[type];
        if (!def.valid) return {};
        Index value;
        if (def.regional_range <= 0) {
            value = CalculateYieldFromOwnedBuilding(type, yield);
        } else {
            Index sum = 0;
            value = CalculateRegionalYield(type, yield, sum);
            if (IsAllowIncomingRegionalStacking(yield)) {
                value = sum;
            } else {
                Index winner = type;
                for (auto other : def.mutually_exclusive) {
                    if (other == -1 || other == type) continue;
                    const auto candidate = CalculateRegionalYield(other, yield, sum);
                    if (std::tie(candidate, buildings.at(other).cost, other)
                        > std::tie(value, buildings[winner].cost, winner)) {
                        winner = other;
                        value = candidate;
                    }
                }
                if (winner != type) continue;
            }
        }
        total.total_q8 = add(total.total_q8, value);
    }
    return total;
}

// Linux XP2 RVA 0x28973c0
Index CityYields::GetYieldFromBuildings(Index yield) const {
    return CalculateYieldFromBuildings(yield).Value();
}

// Linux XP2 RVA 0x212a180
Index& YieldIndexList::operator[](Index index) {
    return GameCore::IndexList<Index>::At(values, index, fallback);
}

// Linux XP2 RVA 0x212a1d0
const Index& YieldIndexList::operator[](Index index) const {
    return GameCore::IndexList<Index>::At(values, index, fallback);
}

std::size_t DistrictYields::YieldCount() const {
    if (const auto* district = state.instance; district && district->native)
        return district->native->YieldCount();
    return changes.values.size();
}

void DistrictYields::ChangeYieldChange(Index yield, Index amount) {
    if (const auto* district = state.instance; district && district->native)
        return district->native->ChangeYieldChange(GameCore::YieldTypes(yield), amount);
    changes[yield] = add(changes[yield], amount);
}

void DistrictYields::ChangeBaseYieldChange(Index yield, Index amount) {
    if (const auto* district = state.instance; district && district->native)
        return district->native->ChangeBaseYieldChange(GameCore::YieldTypes(yield), amount);
    base_changes[yield] = add(base_changes[yield], amount);
}

void DistrictYields::ChangeAdjacencyYieldModifier(Index yield, Index percent) {
    if (const auto* district = state.instance; district && district->native)
        return district->native->ChangeAdjacencyYieldModifier(GameCore::YieldTypes(yield), percent);
    adjacency_percent[yield] = add(adjacency_percent[yield], percent);
}

Index DistrictYields::GetYieldChange(Index yield) const {
    if (const auto* district = state.instance; district && district->native)
        return district->native->GetYieldChange(GameCore::YieldTypes(yield));
    return changes[yield];
}

Index DistrictYields::GetBaseYieldChange(Index yield) const {
    if (const auto* district = state.instance; district && district->native)
        return district->native->GetBaseYieldChange(GameCore::YieldTypes(yield));
    return base_changes[yield];
}

Index DistrictYields::GetAdjacencyYieldModifier(Index yield) const {
    if (const auto* district = state.instance; district && district->native)
        return district->native->GetAdjacencyYieldModifier(GameCore::YieldTypes(yield));
    return adjacency_percent[yield];
}

namespace {

void add_mirror(auto& rows, GameCore::YieldTypes from, GameCore::YieldTypes to) {
    const auto found = std::find_if(rows.begin(), rows.end(),
        // Linux XP2 RVA 0x2920ba0
        [from, to](const GameCore::District::AdjacencyBonusMirror& row) {
            return row.m_eYieldToMirror == from && row.m_eYieldToGrant == to;
        });
    if (found != rows.end()) found->m_iMirrorCount = add(found->m_iMirrorCount, 1);
    else rows.push_back(GameCore::District::AdjacencyBonusMirror{from, to, 1});
}

void remove_mirror(auto& rows, GameCore::YieldTypes from, GameCore::YieldTypes to) {
    const auto found = std::find_if(rows.begin(), rows.end(),
        // Linux XP2 RVA 0x2920bc0
        [from, to](const GameCore::District::AdjacencyBonusMirror& row) {
            return row.m_eYieldToMirror == from && row.m_eYieldToGrant == to;
        });
    if (found == rows.end()) return;
    const auto previous = found->m_iMirrorCount;
    found->m_iMirrorCount = add(previous, -1);
    if (previous <= 1) rows.erase(found);
}

} // namespace
} // namespace Simulation

namespace GameCore::District {

// Linux XP2 RVA 0x291efb0
void Instance::AddYieldAdjacencyBonusMirror(GameCore::YieldTypes from, GameCore::YieldTypes to) {
    Simulation::add_mirror(m_aYieldAdjacencyMirrors.edit(), from, to);
}

// Linux XP2 RVA 0x291f0b0
void Instance::RemoveYieldAdjacencyBonusMirror(GameCore::YieldTypes from, GameCore::YieldTypes to) {
    Simulation::remove_mirror(m_aYieldAdjacencyMirrors.edit(), from, to);
}

} // namespace GameCore::District

namespace Simulation {

void DistrictYields::AddYieldAdjacencyBonusMirror(Index from, Index to) {
    if (const auto* district = state.instance; district && district->native)
        district->native->AddYieldAdjacencyBonusMirror(GameCore::YieldTypes(from), GameCore::YieldTypes(to));
    else add_mirror(mirrors, GameCore::YieldTypes(from), GameCore::YieldTypes(to));
}

void DistrictYields::RemoveYieldAdjacencyBonusMirror(Index from, Index to) {
    if (const auto* district = state.instance; district && district->native)
        district->native->RemoveYieldAdjacencyBonusMirror(GameCore::YieldTypes(from), GameCore::YieldTypes(to));
    else remove_mirror(mirrors, GameCore::YieldTypes(from), GameCore::YieldTypes(to));
}

// Linux XP2 RVA 0x291f1a0
void DistrictYields::AddAppealYieldChange(Index yield, Index minimum, Index amount) {
    appeal.push_back({yield, minimum, amount});
}

namespace {
struct MatchesAppealChange {
    GameCore::YieldTypes yield;
    int minimum;
    int amount;

    // Linux XP2 RVA 0x2920be0
    bool operator()(const DistrictAppeal& row) const noexcept {
        return row.yield == int(yield) && row.minimum == minimum && row.amount == amount;
    }
};
} // namespace

// Linux XP2 RVA 0x291f1d0
void DistrictYields::RemoveAppealYieldChange(Index yield, Index minimum, Index amount) {
    const auto it = std::ranges::find_if(appeal, MatchesAppealChange{GameCore::YieldTypes(yield), minimum, amount});
    if (it != appeal.end()) appeal.erase(it);
}

// Linux XP2 RVA 0x291edc0
Index DistrictYields::GetAppealYield(Index yield) const {
    Index total = 0;
    for (const auto& row : appeal) {
        if (row.yield == yield && rules.GetAppeal(plot) >= row.minimum) {
            total = add(total, row.amount);
        }
    }
    return total;
}

// Linux XP2 RVA 0x291ed00
Index DistrictYields::GetAdjacencyYield(Index yield, bool modified) const {
    if (state.pillaged) return 0;
    auto value = rules.GetDistrictYieldFrom(state.type, yield, &plot);
    value = add(value, GetBaseYieldChange(yield));
    value = add(value, GetAppealYield(yield));
    if (modified) {
        const auto percent = GetAdjacencyYieldModifier(yield);
        if (percent != 0) value = product(add(percent, 100), value) / 100;
    }
    return value;
}

// Linux XP2 RVA 0x291ebd0
Index DistrictYields::GetBaseYield(Index yield) const {
    if (state.pillaged) return 0;
    auto base = GetYieldChange(yield);
    std::span<const GameCore::District::AdjacencyBonusMirror> rows = mirrors;
    if (const auto* district = state.instance; district && district->native) {
        const auto& archive = district->native->AdjacencyMirrors();
        rows = {archive.data(), archive.size()};
    }
    for (const auto& row : rows) {
        if (int(row.m_eYieldToGrant) == yield) {
            // The native loop repeats the modified adjacency calculation
            // for the source yield. It never follows another mirror.
            base = add(base, GetAdjacencyYield(int(row.m_eYieldToMirror), true));
        }
    }
    return base;
}

// Linux XP2 RVA 0x291eba0
Index DistrictYields::GetYield(Index yield) const {
    const auto base = GetBaseYield(yield);
    return add(base, GetAdjacencyYield(yield, true));
}

// Linux XP2 RVA 0x2896100
TrackedValue CityYields::CalculateYieldFromDistricts(Index yield) const {
    TrackedValue total;
    for (const auto* instance : state.districts) {
        if (instance && instance->complete) {
            total.total_q8 = add(total.total_q8, q8(district_value(*this, *instance, yield)));
        }
    }
    const auto extra = effects.at(yield).per_district;
    if (extra > 0) {
        const auto* roster = queue.effects.districts;
        const auto count = roster ? roster->GetNumDistricts(true, true, false, true, true) : district_count;
        total.total_q8 = add(total.total_q8, q8(product(count, extra)));
    }
    return total;
}

// Linux XP2 RVA 0x2896290
Index CityYields::GetYieldFromOutgoingTradeRoutes(Index yield) const {
    return trade_manager ? trade_manager->CalculateYieldFromOutgoingRoutes(state.key, yield) : 0;
}

// Linux XP2 RVA 0x28962e0
Index CityYields::GetYieldFromIncomingTradeRoutes(Index yield) const {
    return trade_manager ? trade_manager->CalculateYieldFromIncomingRoutes(state.key, yield) : 0;
}

Index CityYields::GetYieldFromForeignRoutesPassingThrough(Index yield) const {
    const auto* component = trade_manager ? trade_manager->FindCityTrade(state.key) : trade;
    return component ? component->GetYieldFromForeignRoutesPassingThrough(GameCore::YieldTypes{yield}).raw : 0;
}

// Linux XP2 RVA 0x2896330
Index CityYields::GetYieldFromMajorTradePartners(Index yield) const {
    if (!trade_manager) return 0;
    const auto* component = trade_manager->FindCityTrade(state.key);
    const auto extra = component ? component->GetYieldPerMajorTradePartner(GameCore::YieldTypes{yield}).raw : 0;
    return extra > 0 ? multiply(extra, q8(trade_manager->CountOutgoingMajorTradingPartners(state.key))) : 0;
}

namespace {
template<class Visit>
void for_local_resources(const CityYields& city, Visit visit) {
    if (city.resources && city.resources->area) {
        const auto& area = *city.resources->area;
        for (Index i = 0; i < std::ssize(area.rules.defs.resources); ++i)
            visit(area.CountLocalResourceTypes(i, true));
    } else {
        for (const auto count : city.local_resources) visit(count);
    }
}
} // namespace

// Linux XP2 RVA 0x28c6bc0
Index CityYields::GetCalculatedResourceYieldByCount(Index yield) const {
    if (yield == -1) return 0;
    const auto bonus = resources ? resources->GetResourceYieldByCount(yield)
                                 : effects.at(yield).per_resource_count;
    if (bonus <= 0) return 0;
    Index total = 0;
    for_local_resources(*this, [&](Index count) {
        if (count > 0) total = add(total, product(product(count, bonus), count));
    });
    return total;
}

// Linux XP2 RVA 0x28c6c70
Index CityYields::GetCalculatedYieldByNumberOfResources(Index yield) const {
    if (yield == -1) return 0;
    const auto bonus = resources ? resources->GetYieldByNumberOfResources(yield)
                                 : effects.at(yield).per_resource_type;
    if (bonus <= 0) return 0;
    Index count = 0;
    for_local_resources(*this, [&](Index n) { if (n > 0) ++count; });
    return product(count, bonus);
}

} // namespace Simulation

namespace GameCore::City {
namespace {

auto& editTerrainYields(Instance& city) {
    // Several archive fields share the optional yields binding, including after late setup.
    auto& rows = city.yields.value().terrain_yields;
    auto& fields = city.archive.variables;
    const auto field = std::ranges::find(fields, "m_aYieldPerTerrainType", &FAutoArchive::Variable::name);
    if (field != fields.end()) field->dirty = true;
    return rows;
}

} // namespace

// Linux XP2 RVA 0x2898d10
void Instance::AddYieldPerTerrainType(TerrainTypes terrain, YieldTypes yield, FixedPoint amount) {
    YieldPerTerrainType row;
    row.m_eTerrainType = terrain;
    row.m_eYieldType = yield;
    row.m_xAmount = amount;
    editTerrainYields(*this).push_back(row);
}

// Linux XP2 RVA 0x2898d70
void Instance::RemoveYieldPerTerrainType(TerrainTypes terrain, YieldTypes yield, FixedPoint amount) {
    std::erase_if(editTerrainYields(*this), [=](const YieldPerTerrainType& row) {
        return row.Matches(terrain, yield, amount);
    });
}

} // namespace GameCore::City

namespace Simulation {

// Linux XP2 RVA 0x28963f0
Index CityYields::CalculateYieldPerTerrainType(Index yield) const {
    Index total = 0;
    for (const auto& row : terrain_yields) {
        if (int(row.m_eYieldType) != yield) continue;
        Index count = 0;
        for (const auto index : state.plots) {
            if (!rules.map.GetPlot(index)) continue;
            const auto working = working_cities.find(index);
            if (working == working_cities.end() || working->second != state.key.id) continue;
            const auto terrain = rules.plots.at(index).terrain;
            if (terrain != -1 && terrain == int(row.m_eTerrainType)) ++count;
        }
        total = add(total, (row.m_xAmount * GameCore::FixedPoint(count)).Floor());
    }
    return total;
}

// Linux XP2 RVA 0x26ad840
Index CityYields::GetYieldOffsetFromFaith(Index yield) const {
    const auto percent = q8(effects.at(yield).from_faith_percent);
    const auto faith = rules.defs.types.faith;
    if (yield == faith || percent <= 0) return 0;
    return multiply(CalculateYield(faith).Value(), percent) / 100;
}

// Linux XP2 RVA 0x28965a0
void CityYields::AddProductionSpecificYield(GameAttribute& value, Index yield, Hash kind) const {
    if (yield != rules.defs.types.production) return;
    Index bonus, multiplier;
    switch (kind) {
    case 0xd8a30267u:
        bonus = city.m_iProductionBuildingChanges;
        multiplier = queue.GetBuildingProductionModifier();
        break;
    case 0x080d3734u:
        bonus = city.m_iProductionDistrictChanges;
        multiplier = queue.GetDistrictProductionModifier();
        break;
    case 0x15d11e18u:
        bonus = city.m_iProductionUnitChanges;
        multiplier = queue.GetCityUnitProductionModifier();
        break;
    default: return;
    }
    value.base.total_q8 = add(value.base.total_q8, q8(bonus));
    if (multiplier != 256) {
        const auto percent = multiply(q8(100), add(multiplier, -256));
        const auto rounded = (percent >> 8) + ((percent >> 7) & 1);
        value.modifier.total_q8 = add(value.modifier.total_q8, q8(rounded));
    }
}

// Linux XP2 RVA 0x28968f0
GameAttribute CityYields::CalculateProductionSpecificYield(Index yield, Hash kind) const {
    auto value = zero_yield();
    AddProductionSpecificYield(value, yield, kind);
    return value;
}

// Linux XP2 RVA 0x2b60620
Index WorshipYields::GetReligiousBuildingYieldMultiplier(Index yield, bool domestic) const {
    Index total = 0;
    for (const auto& row : modifiers) {
        if (row.yield == yield && (domestic || !row.founder_only)) total = add(total, row.percent);
    }
    return total;
}

// Linux XP2 RVA 0x2897cf0
void CityYields::AddCityHappinessModifier(Happiness level, Index yield, Index type, Index percent, Index points) {
    if (percent > 0 || points > 0)
        happiness_modifiers.push_back({level, yield, percent, type, points});
}

// Linux XP2 RVA 0x2897d40
void CityYields::RemoveCityHappinessModifier(Happiness level, Index yield, Index type, Index percent, Index points) {
    if (percent >= 0 && points >= 0) return;
    const auto previous = happiness_modifiers;
    happiness_modifiers.clear();
    for (const auto& row : previous) {
        // At 0x2897dd8 equality on any of the three keys sets the flag that
        // skips every remaining row. An amount match skips just this row.
        if (row.happiness == level || row.yield == yield || row.person_class == type) break;
        if (row.percent != percent && row.points != points) happiness_modifiers.push_back(row);
    }
}

// Linux XP2 RVA 0x2897e70
Index CityYields::GetCityHappinessYieldModifier(Happiness level, Index yield) const {
    Index total = 0;
    for (const auto& row : happiness_modifiers) {
        if (row.happiness == level && row.yield == yield) total = add(total, q8(row.percent));
    }
    return total;
}

// Linux XP2 RVA 0x2be3590
Index CityYields::GetHappinessNonFoodYieldModifier(Happiness level, Index yield) const {
    constexpr std::array percentages{-40, -30, -20, -10, 0, 10, 20};
    const auto index = static_cast<Hash>(level);
    if (index >= percentages.size()) return 0;
    return add(q8(percentages[index]), GetCityHappinessYieldModifier(level, yield));
}

// Linux XP2 RVA 0x2be36b0
Index CityYields::GetPowerYieldModifier(Index) const {
    return 0;
}

// Linux XP2 RVA 0x2894ee0
GameAttribute CityYields::CalculateYield(Index yield, Hash kind) const {
    auto result = zero_yield();
    auto& base = result.base.total_q8;
    auto& modifier = result.modifier.total_q8;
    const auto& row = effects.at(yield);
    base = GetYieldFromTiles(yield);
    base = add(base, CalculateYieldFromBuildings(yield).Value());
    base = add(base, GetYieldFromPopulation(yield));
    base = add(base, CalculateYieldFromDistricts(yield).Value());
    base = add(base, GetYieldFromOutgoingTradeRoutes(yield));
    base = add(base, GetYieldFromIncomingTradeRoutes(yield));
    base = add(base, GetYieldFromMajorTradePartners(yield));
    base = add(base, GetYieldFromForeignRoutesPassingThrough(yield));
    base = add(base, q8(great_work_source ? great_work_source->GetYieldFromGreatWorks(yield)
                                           : row.great_works));
    base = add(base, q8(GetCalculatedResourceYieldByCount(yield)));
    base = add(base, q8(GetCalculatedYieldByNumberOfResources(yield)));
    base = add(base, q8(CalculateYieldPerTerrainType(yield)));
    base = add(base, q8(row.change));
    if (row.project_q8 > 0) base = add(base, row.project_q8);
    const auto faith = GetYieldOffsetFromFaith(yield);
    if (faith > 0) base = add(base, faith);
    AddProductionSpecificYield(result, yield, kind);
    if (yield == rules.defs.types.gold) base = add(base, GetGoldFromCitizens());

    const auto majority = religion ? religion->GetMajorityReligion() : -1;
    if (majority > 0 && worship) {
        const auto founder = worship(majority);
        if (founder && founder->building != -1 && state.buildings
            && state.buildings->HasBuilding(founder->building)) {
            const bool domestic = state.key.owner == founder->founder;
            modifier = add(modifier, q8(founder->GetReligiousBuildingYieldMultiplier(yield, domestic)));
        }
    }
    if (row.follower_percent && religion) {
        modifier = add(modifier, q8(product(row.follower_percent, religion->GetNumFollowers(majority))));
    }
    if (row.per_title_percent_q8 && established_governor_titles) {
        modifier = add(modifier, multiply(row.per_title_percent_q8, q8(*established_governor_titles)));
    }
    const auto diplomatic = diplomacy ? diplomacy->GetCurrentDiplomaticYieldModifier(yield, diplomacy->current_turn())
                                      : row.diplomatic_percent;
    modifier = add(modifier, add(q8(row.modifier_percent), q8(diplomatic)));
    modifier = add(modifier, GetPowerYieldModifier(yield));
    if (yield != rules.defs.types.food) {
        // 0x2895775..0x2895792 reads Growth at evaluation time. The Palace
        // can change amenities between the founding bids and the first order.
        using Growth = GameCore::City::Growth;
        const auto mood = economic
            ? Growth::GetHappiness(city, Growth::GetAmenities(city.growth.sources, *economic), *economic)
            : happiness;
        modifier = add(modifier, GetHappinessNonFoodYieldModifier(mood, yield));
        const auto level = GameCore::City::Growth::GetLoyaltyLevel(loyalty_q8);
        constexpr std::array loyalty_percent{-100, -50, -25, 0};
        if (level != -1) modifier = add(modifier, q8(loyalty_percent[level]));
    }
    return result;
}

// Linux XP2 RVA 0x2894ea0
GameAttribute CityYields::CalculateYield(Index yield) const {
    return CalculateYield(yield, queue.GetCurrentProductionKind());
}

// Linux XP2 RVA 0x2897270
Index CityYields::GetYield(Index yield) const {
    auto index = static_cast<Hash>(yield);
    if (index >= effects.size()) {
        if (index <= 0x7ff) return 0;
        const auto& defs = rules.defs.yields;
        const auto found = std::ranges::find(defs.rbegin(), defs.rend(), index, &PlotYield::Yield::hash);
        if (found == defs.rend()) return 0;
        index = static_cast<Hash>(found.base() - defs.begin() - 1);
    }
    if (!locked) return CalculateYield(index).Value();
    auto& cached = cache.at(index);
    if (!cached) cached = CalculateYield(index).Value();
    return *cached;
}

// Linux XP2 RVA 0x2897370
Index CityYields::GetYield(Index yield, Hash kind) const {
    return CalculateYield(yield, kind).Value();
}

// Linux XP2 RVA 0x2894950
void CityYields::OnGameStateLocked(bool value) {
    if (value) {
        for (auto& entry : cache) entry.reset();
    }
}

// Linux XP2 RVA 0x2854780
Index CityYields::GetProductionYield() const {
    return GetYield(rules.defs.types.production);
}

// Linux XP2 RVA 0x28547b0
Index CityYields::GetProductionYield(Hash kind) const {
    return GetYield(rules.defs.types.production, kind);
}

void CityYields::ClearProjectYields() {
    for (auto& effect : effects) effect.project_q8 = 0;
    project = 0xffffffffu;
}

} // namespace Simulation
