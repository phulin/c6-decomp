#include "c6/terrain.hpp"
#include "c6/pillage.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace c6::terrain {
namespace {

template<class Match>
bool in_range(const Map& map, const Plot& origin, Id radius, Match match) {
    for (Id dr = -radius; dr <= radius; ++dr)
        for (Id dq = -radius; dq <= radius; ++dq)
            if (const auto* p = map.GetPlotFromDelta(origin.location, dq, dr))
                if (match(*p) && map.GetPlotDistance(origin.index, p->index) <= radius) return true;
    return false;
}

bool contains(const std::vector<Id>& rows, Id type) {
    return type != -1 && std::ranges::find(rows, type) != rows.end();
}

} // namespace

// Linux XP2 RVA 0x2cce650
FeatureParam::FeatureParam(Id type) : type(type), direction(-1) {}

// Linux XP2 RVA 0x2cce680
FeatureParam::FeatureParam(Id type, Id direction) : type(type), direction(direction) {}

// Linux XP2 RVA 0x26b0f80
bool Edges::IsRiverCrossing(Id direction) const {
    return direction != -1 && (Hash(river_crossings) & (1u << (Hash(direction) & 31)));
}

// Linux XP2 RVA 0x2bc9e80
bool Builder::IsRiverSide(const Plot& p) const {
    const auto& map = world.build.yields.map;
    auto it = edges.find(p.index);
    if (it == edges.end()) return false;
    for (Id d = 0; d < 6; ++d) {
        const auto* next = map.GetAdjacentPlot(p.location, d);
        if (next && it->second.IsRiverCrossing(map.GetDirectionToPlot(p.location, next->location)))
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bc9f10
bool Builder::IsRiverAdjacent(const Plot& p) const {
    const auto& rules = world.build.yields;
    for (Id d = 0; d < 6; ++d) {
        const auto* next = rules.map.GetAdjacentPlot(p.location, d);
        if (next && rules.plots.at(next->index).river) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d17d50
bool Builder::NaturalWonderDistanceCheck(const Plot& p, Id feature) const {
    const Id radius = features.at(feature).min_distance_wonder;
    const auto& rules = world.build.yields;
    return radius <= 0 || !in_range(rules.map, p, radius, [&](const Plot& candidate) {
        return rules.plots.at(candidate.index).IsNaturalWonder(rules.defs);
    });
}

// Linux XP2 RVA 0x2d17ee0
bool Builder::IsNearFeature(const Plot& p, Id feature) const {
    const auto& rules = world.build.yields;
    const Id multiplier = Id(std::floor(avoid_feature_max_multiplier * 256));
    const Id count = Id(rules.map.GetPlotCount() << 8);
    const Id scaled = Id((std::int64_t{count} * multiplier) >> 8);
    const Id radius = std::min(avoid_feature_max_threshold, scaled >> 8);
    return radius > 0 && in_range(rules.map, p, radius, [&](const Plot& candidate) {
        return candidate.index != p.index && rules.plots.at(candidate.index).feature == feature;
    });
}

// Linux XP2 RVA 0x2d17660
bool Builder::CanHaveFeature(const Plot& p, Id feature) const {
    return CanHaveFeature(p, FeatureParam(feature), {true, false});
}

// Linux XP2 RVA 0x2d176c0
bool Builder::CanHaveFeature(const Plot& p, FeatureParam param, FeatureCheckOptions options) const {
    if (param.type == -1) return true;
    const auto& rules = world.build.yields;
    const auto& plot = rules.plots.at(p.index);
    if (plot.feature != -1 && !options.ignore_existing) return false;
    if (plot.IsCity(rules.defs) || Hash(param.type) >= rules.defs.features.size()) return false;
    const auto& def = features.at(param.type);
    if (!world.build.game.grants.game.config.map_world_builder || def.follow_rules_in_wb) {
        const bool river = plot.river || IsRiverSide(p);
        const bool coast = world.build.game.IsCoastalLand(p, -1);
        if (coast ? def.no_coast : def.coast) return false;
        if (def.no_river && (plot.river || IsRiverAdjacent(p))) return false;
        if (def.requires_river && !river) return false;
        if (land.IsLake(p) && !def.lake) return false;

        std::array<const Plot*, 6> adjacent{};
        for (Id d = 0; d < 6; ++d) adjacent[d] = rules.map.GetAdjacentPlot(p.location, d);
        const auto any = [&](auto matches) {
            return std::ranges::any_of(adjacent, [&](const Plot* other) {
                return other && matches(*other);
            });
        };
        if (def.no_adjacent_features && any([&](const Plot& other) {
            return rules.plots.at(other.index).feature != -1;
        })) return false;
        if (def.lake && any([&](const Plot& other) { return land.IsLake(other); })) return false;

        const auto is_land = [&](const Plot& other) {
            return !rules.plots.at(other.index).IsWater(rules.defs);
        };
        if (def.max_distance_land > 0 && !in_range(rules.map, p, def.max_distance_land, is_land))
            return false;
        if (def.min_distance_land >= 2 && in_range(rules.map, p, def.min_distance_land - 1, is_land))
            return false;
        if (!NaturalWonderDistanceCheck(p, param.type)) return false;
        const auto matches = [&](const auto& list, auto field) {
            return any([&](const Plot& other) { return contains(list, rules.plots.at(other.index).*field); });
        };
        if (!def.adjacent_terrains.empty() && !matches(def.adjacent_terrains, &plot_yield::Plot::terrain))
            return false;
        if (!def.adjacent_features.empty() && !matches(def.adjacent_features, &plot_yield::Plot::feature))
            return false;
        if (matches(def.not_adjacent_terrains, &plot_yield::Plot::terrain)) return false;
    }
    if (def.tiles >= 2 && options.check_multi_tiled && !CanHaveMultiTiled(p, param, options))
        return false;
    for (Id type : def.not_near_features)
        if (type != -1 && IsNearFeature(p, type)) return false;
    return Hash(plot.terrain) >= rules.defs.terrains.size() ||
           contains(def.valid_terrains, plot.terrain) || (def.lake && land.IsLake(p));
}

// Linux XP2 RVA 0x2d17e70
bool Builder::CanHaveMultiTiled(const Plot& p, FeatureParam param, FeatureCheckOptions options) const {
    std::vector<Id> plots;
    return GetMultiTileFeaturePlotList(p, param, options, plots);
}

// Linux XP2 RVA 0x2d195a0
bool Builder::HasAdjacentLake(const std::vector<Id>& plots) const {
    const auto& map = world.build.yields.map;
    for (Id id : plots) {
        for (Id direction = 0; direction < 6; ++direction) {
            const auto* other = map.GetAdjacentPlot(map.GetPlotXY(id), direction);
            if (other && !contains(plots, other->index) && land.IsLake(*other)) return true;
        }
    }
    return false;
}

namespace {

// Each step starts at a previously accepted plot and rotates from the requested direction.
struct Step { Id from, turn; };

bool try_shape(const Builder& builder, PlotCoord origin, FeatureParam param, FeatureCheckOptions options,
               std::vector<Id>& out, std::initializer_list<Step> steps, bool check_lakes) {
    const auto& map = builder.world.build.yields.map;
    const auto try_direction = [&](Id d) {
        std::array<PlotCoord, 4> positions{origin};
        std::array<Id, 3> indices{};
        Id n = 0;
        for (const auto& [from, turn] : steps) {
            const auto* other = map.GetAdjacentPlot(positions[from], (d + turn + 6) % 6);
            if (!other || !builder.CanHaveFeature(*other, FeatureParam(param.type), options))
                return false;
            indices[n++] = other->index;
            positions[n] = other->location;
        }
        out.insert(out.end(), indices.begin(), indices.begin() + n);
        // These callers preserve success across the adjacent-lake scan.
        if (check_lakes && builder.features.at(param.type).lake) (void)builder.HasAdjacentLake(out);
        return true;
    };
    if (param.direction != -1) return Hash(param.direction) < 6 && try_direction(param.direction);
    for (Id d = 0; d < 6; ++d)
        if (try_direction(d)) return true;
    return false;
}

} // namespace

// Linux XP2 RVA 0x2d18b10
bool Builder::TwoAdjacent(PlotCoord origin, FeatureParam param, FeatureCheckOptions options,
                          std::vector<Id>& out) const {
    return try_shape(*this, origin, param, options, out, {{0, 0}}, true);
}

// Linux XP2 RVA 0x2d18c70
bool Builder::ThreeAdjacent(PlotCoord origin, FeatureParam param, FeatureCheckOptions options,
                            std::vector<Id>& out) const {
    return try_shape(*this, origin, param, options, out, {{0, 0}, {1, 0}}, false);
}

// Linux XP2 RVA 0x2d18e40
bool Builder::ThreeTriangle(PlotCoord origin, FeatureParam param, FeatureCheckOptions options,
                            std::vector<Id>& out) const {
    return try_shape(*this, origin, param, options, out, {{0, 0}, {0, 1}}, true);
}

// Linux XP2 RVA 0x2d19020
bool Builder::FourL(PlotCoord origin, FeatureParam param, FeatureCheckOptions options,
                    std::vector<Id>& out) const {
    return try_shape(*this, origin, param, options, out, {{0, 0}, {1, 0}, {0, -1}}, false);
}

// Linux XP2 RVA 0x2d19260
bool Builder::FourParallelogram(PlotCoord origin, FeatureParam param, FeatureCheckOptions options,
                                std::vector<Id>& out) const {
    return try_shape(*this, origin, param, options, out, {{0, 0}, {0, 1}, {2, 0}}, true);
}

// Linux XP2 RVA 0x2d162b0
bool Builder::GetMultiTileFeaturePlotList(const Plot& p, FeatureParam param, FeatureCheckOptions options,
                                          std::vector<Id>& out) const {
    out.clear();
    const auto& def = features.at(param.type);
    options.check_multi_tiled = false;
    if (!CanHaveFeature(p, param, options)) return false;
    out.push_back(p.index);
    const auto& placement = def.custom_placement;
    if (param.direction == -1 && !placement.empty() && world.build.game.grants.game.config.map_world_builder) {
        const Id result = custom_placement(p, param.type, placement, out);
        if (result != 0) return result == 1;
    }
    switch (def.tiles) {
    case 2: return TwoAdjacent(p.location, param, options, out);
    case 3:
        if (placement == "PLACEMENT_ZHANGYE_DANXIA") return ThreeAdjacent(p.location, param, options, out);
        return ThreeTriangle(p.location, param, options, out);
    case 4:
        if (placement == "PLACEMENT_RORAIMA") return FourL(p.location, param, options, out);
        return FourParallelogram(p.location, param, options, out);
    default: return false;
    }
}

} // namespace c6::terrain
