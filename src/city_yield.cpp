#include "c6/builder.hpp"
#include "c6/city_yield.hpp"
#include "c6/diplomacy.hpp"
#include "c6/treasury.hpp"
#include "c6/found_city.hpp"
#include "c6/tourism.hpp"

#include <algorithm>
#include <array>
#include <tuple>

namespace c6 {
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

Index sum_rows(const std::vector<plot_yield::Change>& rows, Index yield) {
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

const DistrictWork* placed(const plot_yield::Rules& rules, Index plot) {
    if (!rules.map.GetPlot(plot)) return nullptr;
    const auto* state = rules.plots.at(plot).district;
    return state ? state->instance : nullptr;
}

Index district_value(const CityYields& city, const plot_yield::DistrictState& state, Index yield) {
    if (state.instance && state.instance->yields) return state.instance->yields->GetYield(yield);
    return city.district_yield(state, yield);
}

GameAttribute zero_yield() {
    GameAttribute result;
    result.modifier.minimum_q8 = q8(-100);
    return result;
}

} // namespace

Index CityYields::GetPlotWorkers(const Map::Plot& plot) const {
    if (citizens.parent) return citizens.GetPlotWorkers(rules.map, &plot);
    // Standalone yield inputs can supply an index list without a parent city.
    const auto found = std::ranges::find(state.plots, plot.index);
    const auto index = found == state.plots.end() ? -1 : static_cast<Index>(found - state.plots.begin());
    return citizens.GetPlotIndexWorkers(index);
}

// Linux XP2 RVA 0x2895950
Index CityYields::GetYieldFromTiles(Index yield) const {
    Index total = 0;
    for (const auto index : state.plots) {
        const auto* plot = rules.map.GetPlot(index);
        if (!plot) continue;
        const auto workers = GetPlotWorkers(*plot);
        if (workers > 0) {
            const auto amount = rules.GetPlotYield(*plot, yield, state.key.owner, false);
            total = add(total, q8(product(workers, amount)));
        }
    }
    if (capital) {
        for (const auto type : outside_improvements) {
            if (type == -1) continue;
            for (const auto index : improvements ? improvements->improved : improvement_plots) {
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
                work->GetDistrict(work->player.GetBuildDistrict(required), false);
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
    const auto visit = [&](const plot_yield::CityState& source) {
        const auto* owned = source.buildings;
        if (!owned || !owned->HasBuilding(type) || owned->IsPillaged(type) || !def.valid) return;
        const auto plot = owned->GetBuildingLocation(type);
        const auto it = regional_districts.find(plot);
        const auto extra = it == regional_districts.end() ? nullptr : &it->second;
        const auto* district = placed(rules, plot);
        const auto range = add(def.regional_range, district ? district->GetExtraRegionalRange()
                                                            : extra ? extra->range : 0);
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
    return static_cast<Hash>(index) < values.size() ? values[index] : fallback;
}

// Linux XP2 RVA 0x212a1d0
const Index& YieldIndexList::operator[](Index index) const {
    return static_cast<Hash>(index) < values.size() ? values[index] : fallback;
}

// Linux XP2 RVA 0x2420ec0
void DistrictYields::ChangeYieldChange(Index yield, Index amount) {
    changes[yield] = add(changes[yield], amount);
}

// Linux XP2 RVA 0x2420d10
void DistrictYields::ChangeBaseYieldChange(Index yield, Index amount) {
    base_changes[yield] = add(base_changes[yield], amount);
}

// Linux XP2 RVA 0x2420f00
void DistrictYields::ChangeAdjacencyYieldModifier(Index yield, Index percent) {
    adjacency_percent[yield] = add(adjacency_percent[yield], percent);
}

// Linux XP2 RVA 0x21d5870
Index DistrictYields::GetYieldChange(Index yield) const {
    return changes[yield];
}

// Linux XP2 RVA 0x21d5890
Index DistrictYields::GetBaseYieldChange(Index yield) const {
    return base_changes[yield];
}

// Linux XP2 RVA 0x29218c0
Index DistrictYields::GetAdjacencyYieldModifier(Index yield) const {
    return adjacency_percent[yield];
}

// Linux XP2 RVA 0x2920ba0
bool AdjacencyBonusMirror::MatchesAddition(Index from, Index to) const {
    return old_yield == from && new_yield == to;
}

// Linux XP2 RVA 0x291efb0
void DistrictYields::AddYieldAdjacencyBonusMirror(Index from, Index to) {
    for (auto& row : mirrors) {
        if (row.MatchesAddition(from, to)) {
            row.count = add(row.count, 1);
            return;
        }
    }
    mirrors.push_back({from, to, 1});
}

// Linux XP2 RVA 0x2920bc0
bool AdjacencyBonusMirror::MatchesRemoval(Index from, Index to) const {
    return old_yield == from && new_yield == to;
}

// Linux XP2 RVA 0x291f0b0
void DistrictYields::RemoveYieldAdjacencyBonusMirror(Index from, Index to) {
    for (auto it = mirrors.begin(); it != mirrors.end(); ++it) {
        if (it->MatchesRemoval(from, to)) {
            if (it->count > 1) --it->count;
            else mirrors.erase(it);
            return;
        }
    }
}

// Linux XP2 RVA 0x291f1a0
void DistrictYields::AddAppealYieldChange(Index yield, Index minimum, Index amount) {
    appeal.push_back({yield, minimum, amount});
}

// Linux XP2 RVA 0x291f1d0
void DistrictYields::RemoveAppealYieldChange(Index yield, Index minimum, Index amount) {
    const auto it = std::ranges::find_if(appeal, [=](const auto& row) {
        return row.yield == yield && row.minimum == minimum && row.amount == amount;
    });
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
    for (const auto& row : mirrors) {
        if (row.new_yield == yield) {
            // The native loop repeats the modified adjacency calculation
            // for the source yield. It never follows another mirror.
            base = add(base, GetAdjacencyYield(row.old_yield, true));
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
    return outgoing_q8 ? outgoing_q8(state.key, yield) : 0;
}

// Linux XP2 RVA 0x28962e0
Index CityYields::GetYieldFromIncomingTradeRoutes(Index yield) const {
    return incoming_q8 ? incoming_q8(state.key, yield) : 0;
}

// Linux XP2 RVA 0x28c8770
Index CityYields::GetYieldFromForeignRoutesPassingThrough(Index yield) const {
    if (static_cast<Hash>(yield) >= effects.size()) return 0;
    return multiply(effects[yield].per_foreign_route_q8, q8(foreign_routes));
}

// Linux XP2 RVA 0x2896330
Index CityYields::GetYieldFromMajorTradePartners(Index yield) const {
    const auto extra = effects.at(yield).per_major_partner_q8;
    return extra > 0 ? multiply(extra, q8(major_partners)) : 0;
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

// Linux XP2 RVA 0x2898d10
void CityYields::AddYieldPerTerrainType(Index terrain, Index yield, Index amount_q8) {
    terrain_yields.push_back({terrain, yield, amount_q8});
}

// Linux XP2 RVA 0x2899590
bool TerrainYield::Matches(const TerrainYield& row) const {
    return terrain == row.terrain && amount_q8 == row.amount_q8 && yield == row.yield;
}

// Linux XP2 RVA 0x2898d70
void CityYields::RemoveYieldPerTerrainType(Index terrain, Index yield, Index amount_q8) {
    const TerrainYield match{terrain, yield, amount_q8};
    std::erase_if(terrain_yields, [&](const auto& row) { return match.Matches(row); });
}

// Linux XP2 RVA 0x28963f0
Index CityYields::CalculateYieldPerTerrainType(Index yield) const {
    Index total = 0;
    for (const auto& row : terrain_yields) {
        if (row.yield != yield) continue;
        Index count = 0;
        for (const auto index : state.plots) {
            if (!rules.map.GetPlot(index)) continue;
            const auto working = working_cities.find(index);
            if (working == working_cities.end() || working->second != state.key.id) continue;
            const auto terrain = rules.plots.at(index).terrain;
            if (terrain != -1 && terrain == row.terrain) ++count;
        }
        total = add(total, multiply(q8(count), row.amount_q8) >> 8);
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

// Linux XP2 RVA 0x24202c0
void CityYields::ChangeBuildingProductionBonus(Index delta) {
    building.bonus = add(building.bonus, delta);
}

// Linux XP2 RVA 0x289c2c0
Index CityYields::GetBuildingProductionBonus() const {
    return building.bonus;
}

// Linux XP2 RVA 0x24202f0
void CityYields::ChangeDistrictProductionBonus(Index delta) {
    district.bonus = add(district.bonus, delta);
}

// Linux XP2 RVA 0x289c290
Index CityYields::GetDistrictProductionBonus() const {
    return district.bonus;
}

// Linux XP2 RVA 0x2420320
void CityYields::ChangeUnitProductionBonus(Index delta) {
    unit.bonus = add(unit.bonus, delta);
}

// Linux XP2 RVA 0x289c260
Index CityYields::GetUnitProductionBonus() const {
    return unit.bonus;
}

// Linux XP2 RVA 0x28965a0
void CityYields::AddProductionSpecificYield(GameAttribute& value, Index yield, Hash kind) const {
    if (yield != rules.defs.types.production) return;
    Index bonus, multiplier;
    switch (kind) {
    case 0xd8a30267u:
        bonus = GetBuildingProductionBonus();
        multiplier = queue.GetBuildingProductionModifier();
        break;
    case 0x080d3734u:
        bonus = GetDistrictProductionBonus();
        multiplier = queue.GetDistrictProductionModifier();
        break;
    case 0x15d11e18u:
        bonus = GetUnitProductionBonus();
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
        modifier = add(modifier, GetHappinessNonFoodYieldModifier(happiness, yield));
        const auto level = CityGrowth::GetLoyaltyLevel(loyalty_q8);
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
        const auto found = std::ranges::find(defs.rbegin(), defs.rend(), index, &plot_yield::Yield::hash);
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

} // namespace c6

#if 0 // XP2 scaffold
// GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>
// XP2 pending 0x2129a60
c6::YieldIndexList::~IndexList() {
    /* XP2 assembly
    0x2129a60: jmp    1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x2129a60";
}
// XP2 pending 0x212cfc0
c6::YieldIndexList::IndexList(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> &&) {
    /* XP2 assembly
    0x212cfc0: push   r14
    0x212cfc2: push   rbx
    0x212cfc3: push   rax
    0x212cfc4: mov    rbx,rsi
    0x212cfc7: mov    r14,rdi
    0x212cfca: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x212cfcf: mov    eax,DWORD PTR [rbx+0x18]
    0x212cfd2: mov    DWORD PTR [r14+0x18],eax
    0x212cfd6: add    rsp,0x8
    0x212cfda: pop    rbx
    0x212cfdb: pop    r14
    0x212cfdd: ret
    */
    throw "TODO: reconstruct 0x212cfc0";
}
// XP2 pending 0x2134160
c6::YieldIndexList::IndexList(const GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> &) {
    /* XP2 assembly
    0x2134160: push   r14
    0x2134162: push   rbx
    0x2134163: push   rax
    0x2134164: mov    rbx,rsi
    0x2134167: mov    r14,rdi
    0x213416a: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x213416f: mov    eax,DWORD PTR [rbx+0x18]
    0x2134172: mov    DWORD PTR [r14+0x18],eax
    0x2134176: add    rsp,0x8
    0x213417a: pop    rbx
    0x213417b: pop    r14
    0x213417d: ret
    */
    throw "TODO: reconstruct 0x2134160";
}
// XP2 pending 0x2195310
GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> & c6::YieldIndexList::operator=(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> &&) {
    /* XP2 assembly
    0x2195310: push   r14
    0x2195312: push   rbx
    0x2195313: push   rax
    0x2195314: mov    r14,rsi
    0x2195317: mov    rbx,rdi
    0x219531a: call   1e66b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x219531f: mov    eax,DWORD PTR [r14+0x18]
    0x2195323: mov    DWORD PTR [rbx+0x18],eax
    0x2195326: mov    rax,rbx
    0x2195329: add    rsp,0x8
    0x219532d: pop    rbx
    0x219532e: pop    r14
    0x2195330: ret
    */
    throw "TODO: reconstruct 0x2195310";
}
// XP2 pending 0x28b2d70
GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> & c6::YieldIndexList::operator=(const GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> &) {
    /* XP2 assembly
    0x28b2d70: push   r14
    0x28b2d72: push   rbx
    0x28b2d73: push   rax
    0x28b2d74: mov    r14,rsi
    0x28b2d77: mov    rbx,rdi
    0x28b2d7a: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x28b2d7f: mov    eax,DWORD PTR [r14+0x18]
    0x28b2d83: mov    DWORD PTR [rbx+0x18],eax
    0x28b2d86: mov    rax,rbx
    0x28b2d89: add    rsp,0x8
    0x28b2d8d: pop    rbx
    0x28b2d8e: pop    r14
    0x28b2d90: ret
    */
    throw "TODO: reconstruct 0x28b2d70";
}
// XP2 pending 0x2129a30
c6::YieldIndexList::IndexList() {
    /* XP2 assembly
    0x2129a30: jmp    1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    throw "TODO: reconstruct 0x2129a30";
}
// XP2 pending 0x2920e40
c6::YieldIndexList::IndexList(const int & init) {
    /* XP2 assembly
    0x2920e40: push   r14
    0x2920e42: push   rbx
    0x2920e43: push   rax
    0x2920e44: mov    r14,rsi
    0x2920e47: mov    rbx,rdi
    0x2920e4a: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2920e4f: mov    rdi,rbx
    0x2920e52: mov    rsi,r14
    0x2920e55: call   1e72790 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::Reset(int const&)@plt>
    0x2920e5a: add    rsp,0x8
    0x2920e5e: pop    rbx
    0x2920e5f: pop    r14
    0x2920e61: ret
    0x2920e62: mov    r14,rax
    0x2920e65: mov    rdi,rbx
    0x2920e68: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2920e6d: mov    rdi,r14
    0x2920e70: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2920e40";
}
// XP2 pending 0x2dd8c80
void c6::YieldIndexList::Initialize(const int & init) {
    /* XP2 assembly
    0x2dd8c80: jmp    1e72790 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::Reset(int const&)@plt>
    */
    throw "TODO: reconstruct 0x2dd8c80";
}
// XP2 pending 0x2194fa0
void c6::YieldIndexList::Reset() {
    /* XP2 assembly
    0x2194fa0: jmp    1efe8e0 <std::__1::enable_if<std::is_arithmetic<int>::value||std::is_same<int, FixedPointT<8u> >::value, void>::type GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::DoReset<int>()@plt>
    */
    throw "TODO: reconstruct 0x2194fa0";
}
// XP2 pending 0x2194a20
void c6::YieldIndexList::Reset(const int & value) {
    /* XP2 assembly
    0x2194a20: push   r14
    0x2194a22: push   rbx
    0x2194a23: push   rax
    0x2194a24: mov    r14,rsi
    0x2194a27: mov    rbx,rdi
    0x2194a2a: mov    eax,DWORD PTR [r14]
    0x2194a2d: mov    DWORD PTR [rbx+0x18],eax
    0x2194a30: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2194a35: mov    rdi,rax
    0x2194a38: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x2194a3d: mov    rdi,rbx
    0x2194a40: mov    esi,eax
    0x2194a42: mov    rdx,r14
    0x2194a45: add    rsp,0x8
    0x2194a49: pop    rbx
    0x2194a4a: pop    r14
    0x2194a4c: jmp    1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    */
    throw "TODO: reconstruct 0x2194a20";
}
// XP2 pending 0x2194ee0
const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & c6::YieldIndexList::get() const {
    /* XP2 assembly
    0x2194ee0: mov    rax,rdi
    0x2194ee3: ret
    */
    throw "TODO: reconstruct 0x2194ee0";
}
// XP2 pending 0x2195040
Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & c6::YieldIndexList::edit() {
    /* XP2 assembly
    0x2195040: mov    rax,rdi
    0x2195043: ret
    */
    throw "TODO: reconstruct 0x2195040";
}
// XP2 pending 0x289a1a0
Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator c6::YieldIndexList::begin() {
    /* XP2 assembly
    0x289a1a0: jmp    1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    */
    throw "TODO: reconstruct 0x289a1a0";
}
// XP2 pending 0x289a1b0
Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator c6::YieldIndexList::end() {
    /* XP2 assembly
    0x289a1b0: jmp    1f0e410 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    */
    throw "TODO: reconstruct 0x289a1b0";
}
// XP2 pending 0x2195000
std::__1::enable_if_t<std::is_arithmetic<int>::value || std::is_same<int, FixedPoint>::value, void> c6::YieldIndexList::DoReset<int>() {
    /* XP2 assembly
    0x2195000: push   rbx
    0x2195001: sub    rsp,0x10
    0x2195005: mov    rbx,rdi
    0x2195008: mov    DWORD PTR [rbx+0x18],0x0
    0x219500f: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2195014: mov    rdi,rax
    0x2195017: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x219501c: mov    DWORD PTR [rsp+0xc],0x0
    0x2195024: lea    rdx,[rsp+0xc]
    0x2195029: mov    rdi,rbx
    0x219502c: mov    esi,eax
    0x219502e: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x2195033: add    rsp,0x10
    0x2195037: pop    rbx
    0x2195038: ret
    */
    throw "TODO: reconstruct 0x2195000";
}
#endif // XP2 scaffold
