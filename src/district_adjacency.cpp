#include "c6/plot_yield.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::plot_yield {
namespace {

Index add(Index a, Index b) {
    return static_cast<Index>(static_cast<Hash>(a) + b);
}

Index adjacent_matches(const Rules& rules, const Map::Plot& plot, std::int16_t Plot::*field,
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

// Linux XP2 RVA 0x2898840
void CityState::AddDynamicAdjacencyBonus(Index district, Index terrain, Index feature, bool river,
    Index minimum_appeal, bool adjacent_district, Index yield, Index tiles_required, Index amount) {
    dynamic_adjacency.push_back({district, terrain, feature, -1, river, adjacent_district,
        minimum_appeal, yield, tiles_required, amount});
}

// Linux XP2 RVA 0x2899520
bool DynamicAdjacencyBonus::MatchesDynamic(Index type, Index terrain_type, Index feature_type,
    bool on_river, Index appeal, bool other_district, Index yield_type) const {
    return district == type && feature == feature_type && terrain == terrain_type && river == on_river
        && minimum_appeal == appeal && adjacent_district == other_district && yield == yield_type;
}

// Linux XP2 RVA 0x2898910
void CityState::RemoveDynamicAdjacencyBonus(Index district, Index terrain, Index feature, bool river,
    Index minimum_appeal, bool adjacent_district, Index yield) {
    std::erase_if(dynamic_adjacency, [&](const auto& row) {
        return row.MatchesDynamic(district, terrain, feature, river, minimum_appeal,
            adjacent_district, yield);
    });
}

// Linux XP2 RVA 0x2898a90
void CityState::AddImprovementAdjacencyBonus(Index district, Index improvement, Index yield,
    Index tiles_required, Index amount) {
    dynamic_adjacency.push_back({district, -1, -1, improvement, false, false,
        -1, yield, tiles_required, amount});
}

// Linux XP2 RVA 0x2899570
bool DynamicAdjacencyBonus::MatchesImprovement(Index type, Index improvement_type,
    Index yield_type) const {
    return district == type && improvement == improvement_type && yield == yield_type;
}

// Linux XP2 RVA 0x2898b50
void CityState::RemoveImprovementAdjacencyBonus(Index district, Index improvement, Index yield) {
    std::erase_if(dynamic_adjacency, [&](const auto& row) {
        return row.MatchesImprovement(district, improvement, yield);
    });
}

// Linux XP2 RVA 0x2898c80
std::vector<DynamicAdjacencyBonus> CityState::GetDynamicAdjacencyBonuses(
    const Definitions& defs, Index district, Index yield) const {
    std::vector<DynamicAdjacencyBonus> result;
    for (const auto& row : dynamic_adjacency) {
        if (defs.AreSameOrReplacement(row.district, district)
            && (yield == -1 || row.yield == yield)) {
            result.push_back(row);
        }
    }
    return result;
}

// Linux XP2 RVA 0x2a3f9c0
Index Rules::GetYieldFromTerrain(Index terrain, Index amount, const Map::Plot& plot) const {
    return adjacent_matches(*this, plot, &Plot::terrain, terrain, amount);
}

// Linux XP2 RVA 0x2a3fa50
Index Rules::GetYieldFromFeature(Index feature, Index amount, const Map::Plot& plot) const {
    return adjacent_matches(*this, plot, &Plot::feature, feature, amount);
}

// Linux XP2 RVA 0x2a3fae0
Index Rules::GetYieldFromImprovement(Index improvement, Index amount, const Map::Plot& plot) const {
    return adjacent_matches(*this, plot, &Plot::improvement, improvement, amount);
}

// Linux XP2 RVA 0x2a41270
bool MapChange::MatchesPlot(const Map::Plot& target) const {
    return plot == target.index;
}

// Linux XP2 RVA 0x2a41190
void Rules::AccumulateAdjacentDistrict(Index player, Index amount, const Map::Plot& neighbor,
    std::span<const MapChange> changes, Index& total) const {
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
    total = add(total, amount);
}

// Linux XP2 RVA 0x2a3fb70
Index Rules::GetYieldFromAdjacentDistrict(Index amount, const Map::Plot* plot,
    std::span<const MapChange> changes) const {
    const Index owner = plot ? plots.at(plot->index).owner : -1;
    if (!players.IsValid(owner)) return 0;
    Index total = 0;
    map.IterateRing(plot->location.x, plot->location.y, 1, [&](const auto* neighbor) {
        AccumulateAdjacentDistrict(owner, amount, *neighbor, changes, total);
    });
    return total;
}

// Linux XP2 RVA 0x2a3ea80
Index Rules::GetPlayerDistrictYieldFrom(Index player, Hash city, Index district,
    Index yield, const Map::Plot* plot, std::span<const MapChange> changes) const {
    if (static_cast<Hash>(district) >= defs.districts.size()) return 0;
    Index total = 0;
    for (const auto index : defs.districts[district].adjacency) {
        const auto* row = index == -1 ? nullptr : &defs.adjacency.at(index);
        // Native call at 0x2a3eb24 clears both map changes and contribution output.
        total = add(total, GetPlayerYieldFrom(player, row, yield, plot));
    }

    if (!players.IsValid(player)) return total;
    const auto* found = FindCity(player, city);
    if (!found) return total;
    for (const auto& row : found->GetDynamicAdjacencyBonuses(defs, district, yield)) {
        if (!plot) throw std::invalid_argument("dynamic adjacency requires a plot");
        Index value = 0;
        // A terrain, feature or improvement must be the sole selector. The
        // three other checks below can each pay on the same bonus.
        if (!row.adjacent_district && row.minimum_appeal < 0 && !row.river) {
            if (row.feature == -1 && row.improvement == -1) {
                value = GetYieldFromTerrain(row.terrain, row.amount, *plot);
            }
            if (row.terrain == -1 && row.improvement == -1) {
                value = add(value, GetYieldFromFeature(row.feature, row.amount, *plot));
            }
            if (row.terrain == -1 && row.feature == -1) {
                value = add(value, GetYieldFromImprovement(row.improvement, row.amount, *plot));
            }
        }
        const auto& center = plots.at(plot->index);
        if (center.owner == player && row.adjacent_district) {
            value = add(value, GetYieldFromAdjacentDistrict(row.amount, plot, changes));
        }
        if (row.minimum_appeal >= 0 && GetAppeal(*plot) >= row.minimum_appeal) {
            value = add(value, row.amount);
        }
        if (row.river && center.river) value = add(value, row.amount);
        if (row.tiles_required > 1) value /= row.tiles_required;
        total = add(total, value);
    }
    return total;
}

// Linux XP2 RVA 0x2a3e980
Index Rules::GetDistrictYieldFrom(Index district, Index yield, const Map::Plot* plot,
    std::span<const MapChange> changes) const {
    if (district == -1 || !plot) return 0;
    const auto& center = plots.at(plot->index);
    if (center.owner == -1) return 0;
    return GetPlayerDistrictYieldFrom(center.owner, center.city_id, district, yield, plot, changes);
}

// Linux XP2 RVA 0x2a3ea20
Index Rules::GetDistrictYieldFrom(Index district, Index yield, PlotCoord location,
    std::span<const MapChange> changes) const {
    const auto* plot = map.GetPlot(location);
    return plot ? GetDistrictYieldFrom(district, yield, plot, changes) : 0;
}

} // namespace c6::plot_yield

#if 0 // XP2 scaffold
// GameCore::Map::Improvement::Yields::YieldContributions
// XP2 pending 0x2a412e0
GameCore::Map::Improvement::Yields::YieldContributions::YieldContributions() {
    /* XP2 assembly
    0x2a412e0: xorps  xmm0,xmm0
    0x2a412e3: movups XMMWORD PTR [rdi+0x8],xmm0
    0x2a412e7: mov    QWORD PTR [rdi+0x18],0x0
    0x2a412ef: ret
    */
    throw "TODO: reconstruct 0x2a412e0";
}
// XP2 pending 0x2a412f0
GameCore::Map::Improvement::Yields::YieldContributions::~YieldContributions() {
    /* XP2 assembly
    0x2a412f0: add    rdi,0x8
    0x2a412f4: jmp    1f5db40 <std::__1::__vector_base<int, std::__1::allocator<int> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2a412f0";
}
// XP2 pending 0x2a41530
GameCore::Map::Improvement::Yields::YieldContributions::YieldContributions(GameCore::Map::Improvement::Yields::YieldContributions &&) {
    /* XP2 assembly
    0x2a41530: mov    eax,DWORD PTR [rsi]
    0x2a41532: mov    DWORD PTR [rdi],eax
    0x2a41534: xorps  xmm0,xmm0
    0x2a41537: movups XMMWORD PTR [rdi+0x8],xmm0
    0x2a4153b: mov    QWORD PTR [rdi+0x18],0x0
    0x2a41543: mov    rax,QWORD PTR [rsi+0x8]
    0x2a41547: mov    QWORD PTR [rdi+0x8],rax
    0x2a4154b: mov    rax,QWORD PTR [rsi+0x10]
    0x2a4154f: mov    QWORD PTR [rdi+0x10],rax
    0x2a41553: mov    rax,QWORD PTR [rsi+0x18]
    0x2a41557: mov    QWORD PTR [rdi+0x18],rax
    0x2a4155b: movups XMMWORD PTR [rsi+0x8],xmm0
    0x2a4155f: mov    QWORD PTR [rsi+0x18],0x0
    0x2a41567: ret
    */
    throw "TODO: reconstruct 0x2a41530";
}
#endif // XP2 scaffold
