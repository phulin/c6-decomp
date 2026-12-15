#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/City/Founding.hpp"

#include <algorithm>
#include <stdexcept>

namespace GameCore::City {

// Linux XP2 RVA 0x2898840
void Instance::AddDynamicAdjacencyBonus(DistrictTypes district, TerrainTypes terrain, FeatureTypes feature,
    bool river, int appeal, bool adjacentDistrict, YieldTypes yield, int tilesRequired,
    int amount, LocalizationString description) {
    Simulation::PlotYield::DynamicAdjacencyBonus bonus{int(district), int(terrain), int(feature), -1,
        river, adjacentDistrict, appeal, int(yield), tilesRequired, amount,
        {description.c_str(), description.GetLength()}};
    MarkEdited(&plot_state.dynamic_adjacency);
    plot_state.dynamic_adjacency.push_back(std::move(bonus));
}

// Linux XP2 RVA 0x2898910
void Instance::RemoveDynamicAdjacencyBonus(DistrictTypes district, TerrainTypes terrain, FeatureTypes feature,
    bool river, int appeal, bool adjacentDistrict, YieldTypes yield) {
    MarkEdited(&plot_state.dynamic_adjacency);
    plot_state.RemoveDynamicAdjacencyBonus(int(district), int(terrain), int(feature), river,
        appeal, adjacentDistrict, int(yield));
}

} // namespace GameCore::City

namespace Simulation::PlotYield {
namespace {

// Placement and load copy the plot view. The owning city keeps the archived list.
auto& bonuses(CityState& city) {
    if (city.buildings && city.buildings->parent)
        return city.buildings->parent->plot_state.dynamic_adjacency;
    return city.dynamic_adjacency;
}

Index add(Index a, Index b) {
    return static_cast<Index>(static_cast<Hash>(a) + b);
}

Index adjacent_matches(const GameCore::Map::Improvement::Yields& rules, const GameCore::Map::IInstance::Plot& plot, std::int16_t Plot::*field,
    Index type, Index amount) {
    Index total = 0;
    for (Index direction = 0; direction < 6; ++direction) {
        const auto* other = rules.map.GetAdjacentPlot(plot.location, direction);
        if (type != -1 && other && rules.plots.at(other->index).*field == type) {
            total = add(total, amount);
        }
    }
    return total;
}

} // namespace

void CityState::AddDynamicAdjacencyBonus(Index district, Index terrain, Index feature, bool river,
    Index minimum_appeal, bool adjacent_district, Index yield, Index tiles_required, Index amount) {
    bonuses(*this).push_back({district, terrain, feature, -1, river, adjacent_district,
        minimum_appeal, yield, tiles_required, amount});
}

// Linux XP2 RVA 0x2899520
bool DynamicAdjacencyBonus::MatchesDynamic(Index type, Index terrain_type, Index feature_type,
    bool on_river, Index appeal, bool other_district, Index yield_type) const {
    return district == type && feature == feature_type && terrain == terrain_type && river == on_river
        && minimum_appeal == appeal && adjacent_district == other_district && yield == yield_type;
}

void CityState::RemoveDynamicAdjacencyBonus(Index district, Index terrain, Index feature, bool river,
    Index minimum_appeal, bool adjacent_district, Index yield) {
    std::erase_if(bonuses(*this), [&](const auto& row) {
        return row.MatchesDynamic(district, terrain, feature, river, minimum_appeal,
            adjacent_district, yield);
    });
}

// Linux XP2 RVA 0x2898a90
void CityState::AddImprovementAdjacencyBonus(Index district, Index improvement, Index yield,
    Index tiles_required, Index amount) {
    bonuses(*this).push_back({district, -1, -1, improvement, false, false,
        -1, yield, tiles_required, amount});
}

// Linux XP2 RVA 0x2899570
bool DynamicAdjacencyBonus::MatchesImprovement(Index type, Index improvement_type,
    Index yield_type) const {
    return district == type && improvement == improvement_type && yield == yield_type;
}

// Linux XP2 RVA 0x2898b50
void CityState::RemoveImprovementAdjacencyBonus(Index district, Index improvement, Index yield) {
    std::erase_if(bonuses(*this), [&](const auto& row) {
        return row.MatchesImprovement(district, improvement, yield);
    });
}

// Linux XP2 RVA 0x2898c80
std::vector<DynamicAdjacencyBonus> CityState::GetDynamicAdjacencyBonuses(
    const GameCore::AI::ValueManager& defs, Index district, Index yield) const {
    std::vector<DynamicAdjacencyBonus> result;
    const auto& rows = buildings && buildings->parent
        ? buildings->GetCity().plot_state.dynamic_adjacency : dynamic_adjacency;
    for (const auto& row : rows) {
        if (defs.AreSameOrReplacement(row.district, district)
            && (yield == -1 || row.yield == yield)) {
            result.push_back(row);
        }
    }
    return result;
}

}

namespace GameCore::Map::Improvement {

// Linux XP2 RVA 0x2a3f9c0
Simulation::PlotYield::Index Yields::GetYieldFromTerrain(Simulation::PlotYield::Index terrain, Simulation::PlotYield::Index amount, const GameCore::Map::IInstance::Plot& plot) const {
    return Simulation::PlotYield::adjacent_matches(*this, plot, &Simulation::PlotYield::Plot::terrain, terrain, amount);
}

// Linux XP2 RVA 0x2a3fa50
Simulation::PlotYield::Index Yields::GetYieldFromFeature(Simulation::PlotYield::Index feature, Simulation::PlotYield::Index amount, const GameCore::Map::IInstance::Plot& plot) const {
    return Simulation::PlotYield::adjacent_matches(*this, plot, &Simulation::PlotYield::Plot::feature, feature, amount);
}

// Linux XP2 RVA 0x2a3fae0
Simulation::PlotYield::Index Yields::GetYieldFromImprovement(Simulation::PlotYield::Index improvement, Simulation::PlotYield::Index amount, const GameCore::Map::IInstance::Plot& plot) const {
    return Simulation::PlotYield::adjacent_matches(*this, plot, &Simulation::PlotYield::Plot::improvement, improvement, amount);
}

} // namespace GameCore::Map::Improvement

namespace Simulation::PlotYield {

// Linux XP2 RVA 0x2a41270
bool MapChange::MatchesPlot(const GameCore::Map::IInstance::Plot& target) const {
    return plot == target.index;
}

}

namespace GameCore::Map::Improvement {

// Linux XP2 RVA 0x2a41190
void Yields::AccumulateAdjacentDistrict(Simulation::PlotYield::Index player, Simulation::PlotYield::Index amount, const GameCore::Map::IInstance::Plot& neighbor,
    std::span<const Simulation::PlotYield::MapChange> changes, Simulation::PlotYield::Index& total) const {
    const auto found = std::ranges::find_if(changes, [&](const auto& change) {
        return change.MatchesPlot(neighbor);
    });
    if (found == changes.end() || found->district == -1) {
        const auto& other = plots.at(neighbor.index);
        if (!other.district || other.owner != player || !other.district->complete
            || defs.districts.at(other.district->type).internal_only) {
            return;
        }
    }
    total = Simulation::PlotYield::add(total, amount);
}

// Linux XP2 RVA 0x2a3fb70
Simulation::PlotYield::Index Yields::GetYieldFromAdjacentDistrict(Simulation::PlotYield::Index amount, const GameCore::Map::IInstance::Plot* plot,
    std::span<const Simulation::PlotYield::MapChange> changes) const {
    const Simulation::PlotYield::Index owner = plot ? plots.at(plot->index).owner : -1;
    if (!players.IsValid(owner)) return 0;
    Simulation::PlotYield::Index total = 0;
    map.IterateRing(plot->location.x, plot->location.y, 1, [&](const auto* neighbor) {
        AccumulateAdjacentDistrict(owner, amount, *neighbor, changes, total);
    });
    return total;
}

// Linux XP2 RVA 0x2a3ea80
Simulation::PlotYield::Index Yields::GetPlayerDistrictYieldFrom(Simulation::PlotYield::Index player, Simulation::PlotYield::Hash city, Simulation::PlotYield::Index district,
    Simulation::PlotYield::Index yield, const GameCore::Map::IInstance::Plot* plot, std::span<const Simulation::PlotYield::MapChange> changes) const {
    if (static_cast<Simulation::PlotYield::Hash>(district) >= defs.districts.size()) return 0;
    Simulation::PlotYield::Index total = 0;
    for (const auto index : defs.districts[district].adjacency) {
        const auto* row = index == -1 ? nullptr : &defs.adjacency.at(index);
        // Native call at 0x2a3eb24 clears both map changes and contribution output.
        total = Simulation::PlotYield::add(total, GetPlayerYieldFrom(player, row, yield, plot));
    }

    if (!players.IsValid(player)) return total;
    const auto* found = FindCity(player, city);
    if (!found) return total;
    for (const auto& row : found->GetDynamicAdjacencyBonuses(defs, district, yield)) {
        if (!plot) throw std::invalid_argument("dynamic adjacency requires a plot");
        Simulation::PlotYield::Index value = 0;
        // A terrain, feature or improvement must be the sole selector. The
        // three other checks below can each pay on the same bonus.
        if (!row.adjacent_district && row.minimum_appeal < 0 && !row.river) {
            if (row.feature == -1 && row.improvement == -1) {
                value = GetYieldFromTerrain(row.terrain, row.amount, *plot);
            }
            if (row.terrain == -1 && row.improvement == -1) {
                value = Simulation::PlotYield::add(value, GetYieldFromFeature(row.feature, row.amount, *plot));
            }
            if (row.terrain == -1 && row.feature == -1) {
                value = Simulation::PlotYield::add(value, GetYieldFromImprovement(row.improvement, row.amount, *plot));
            }
        }
        const auto& center = plots.at(plot->index);
        if (center.owner == player && row.adjacent_district) {
            value = Simulation::PlotYield::add(value, GetYieldFromAdjacentDistrict(row.amount, plot, changes));
        }
        if (row.minimum_appeal >= 0 && GetAppeal(*plot) >= row.minimum_appeal) {
            value = Simulation::PlotYield::add(value, row.amount);
        }
        if (row.river && center.river) value = Simulation::PlotYield::add(value, row.amount);
        if (row.tiles_required > 1) value /= row.tiles_required;
        total = Simulation::PlotYield::add(total, value);
    }
    return total;
}

// Linux XP2 RVA 0x2a3e980
Simulation::PlotYield::Index Yields::GetDistrictYieldFrom(Simulation::PlotYield::Index district, Simulation::PlotYield::Index yield, const GameCore::Map::IInstance::Plot* plot,
    std::span<const Simulation::PlotYield::MapChange> changes) const {
    if (district == -1 || !plot) return 0;
    const auto& center = plots.at(plot->index);
    if (center.owner == -1) return 0;
    return GetPlayerDistrictYieldFrom(center.owner, center.city_id, district, yield, plot, changes);
}

// Linux XP2 RVA 0x2a3ea20
Simulation::PlotYield::Index Yields::GetDistrictYieldFrom(Simulation::PlotYield::Index district, Simulation::PlotYield::Index yield, Simulation::PlotCoord location,
    std::span<const Simulation::PlotYield::MapChange> changes) const {
    const auto* plot = map.GetPlot(location);
    return plot ? GetDistrictYieldFrom(district, yield, plot, changes) : 0;
}

} // namespace GameCore::Map::Improvement
