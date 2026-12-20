#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"

#include <algorithm>
#include <stdexcept>

namespace GameCore::City {
namespace {

DynamicAdjacencyBonus makeBonus(DistrictTypes district, TerrainTypes terrain, FeatureTypes feature,
    ImprovementTypes improvement, bool river, int appeal, bool adjacentDistrict, YieldTypes yield,
    int tilesRequired, int amount, const LocalizationString& description) {
    DynamicAdjacencyBonus bonus;
    bonus.m_eDistrict = district;
    bonus.m_eTerrainType = terrain;
    bonus.m_eFeatureType = feature;
    bonus.m_eImprovementType = improvement;
    bonus.m_bRiver = river;
    bonus.m_iAppeal = appeal;
    bonus.m_bAdjacentDistrict = adjacentDistrict;
    bonus.m_eYield = yield;
    bonus.m_iTilesRequired = tilesRequired;
    bonus.m_iAmount = amount;
    bonus.m_szDescription = description;
    return bonus;
}

} // namespace

// Linux XP2 RVA 0x2898840
void Instance::AddDynamicAdjacencyBonus(DistrictTypes district, TerrainTypes terrain, FeatureTypes feature,
    bool river, int appeal, bool adjacentDistrict, YieldTypes yield, int tilesRequired,
    int amount, LocalizationString description) {
    const auto bonus = makeBonus(district, terrain, feature, ImprovementTypes(-1), river,
        appeal, adjacentDistrict, yield, tilesRequired, amount, description);
    MarkEdited(&plot_state.dynamic_adjacency);
    plot_state.dynamic_adjacency.push_back(bonus);
}

// Linux XP2 RVA 0x2898910
void Instance::RemoveDynamicAdjacencyBonus(DistrictTypes district, TerrainTypes terrain, FeatureTypes feature,
    bool river, int appeal, bool adjacentDistrict, YieldTypes yield) {
    MarkEdited(&plot_state.dynamic_adjacency);
    std::erase_if(plot_state.dynamic_adjacency, [=](const auto& row) {
        return row.MatchesDynamic(district, terrain, feature, river, appeal, adjacentDistrict, yield);
    });
}

// Linux XP2 RVA 0x2898a90
void Instance::AddImprovementAdjacencyBonus(DistrictTypes district, ImprovementTypes improvement, YieldTypes yield,
    int tilesRequired, int amount, LocalizationString description) {
    const auto bonus = makeBonus(district, TerrainTypes(-1), FeatureTypes(-1), improvement, false,
        -1, false, yield, tilesRequired, amount, description);
    MarkEdited(&plot_state.dynamic_adjacency);
    plot_state.dynamic_adjacency.push_back(bonus);
}

// Linux XP2 RVA 0x2898b50
void Instance::RemoveImprovementAdjacencyBonus(DistrictTypes district, ImprovementTypes improvement, YieldTypes yield) {
    MarkEdited(&plot_state.dynamic_adjacency);
    std::erase_if(plot_state.dynamic_adjacency, [=](const auto& row) {
        return row.MatchesImprovement(district, improvement, yield);
    });
}

} // namespace GameCore::City

namespace Simulation::PlotYield {
namespace {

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

// Linux XP2 RVA 0x2898c80
std::vector<GameCore::City::DynamicAdjacencyBonus> CityState::GetDynamicAdjacencyBonuses(
    const GameCore::AI::ValueManager& defs, Index district, Index yield) const {
    std::vector<GameCore::City::DynamicAdjacencyBonus> result;
    const auto& rows = buildings && buildings->parent
        ? buildings->GetCity().plot_state.dynamic_adjacency : dynamic_adjacency;
    for (const auto& row : rows) {
        if (defs.AreSameOrReplacement(int(row.m_eDistrict), district)
            && (yield == -1 || int(row.m_eYield) == yield)) {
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
        if (!row.m_bAdjacentDistrict && row.m_iAppeal < 0 && !row.m_bRiver) {
            const int terrain = int(row.m_eTerrainType);
            const int feature = int(row.m_eFeatureType);
            const int improvement = int(row.m_eImprovementType);
            if (feature == -1 && improvement == -1) {
                value = GetYieldFromTerrain(terrain, row.m_iAmount, *plot);
            }
            if (terrain == -1 && improvement == -1) {
                value = Simulation::PlotYield::add(value, GetYieldFromFeature(feature, row.m_iAmount, *plot));
            }
            if (terrain == -1 && feature == -1) {
                value = Simulation::PlotYield::add(value, GetYieldFromImprovement(improvement, row.m_iAmount, *plot));
            }
        }
        const auto& center = plots.at(plot->index);
        if (center.owner == player && row.m_bAdjacentDistrict) {
            value = Simulation::PlotYield::add(value, GetYieldFromAdjacentDistrict(row.m_iAmount, plot, changes));
        }
        if (row.m_iAppeal >= 0 && GetAppeal(*plot) >= row.m_iAppeal) {
            value = Simulation::PlotYield::add(value, row.m_iAmount);
        }
        if (row.m_bRiver && center.river) value = Simulation::PlotYield::add(value, row.m_iAmount);
        if (row.m_iTilesRequired > 1) value /= row.m_iTilesRequired;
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
