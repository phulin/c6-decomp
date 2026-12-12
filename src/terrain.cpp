#include "c6/terrain.hpp"
#include "c6/pillage.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

// Linux XP2 RVA 0x293b3e0
void c6::harvest::FeaturePlot::SetDirection(Id value) {
    if (value == -1) direction.reset();
    else direction = value;
}

namespace c6::terrain {
namespace {

template<class Match>
bool in_range(const Map& map, const Plot& origin, Id radius, Match match, bool strict = false) {
    for (Id dr = -radius; dr <= radius; ++dr) {
        for (Id dq = -radius; dq <= radius; ++dq) {
            const auto* p = map.GetPlotFromDelta(origin.location, dq, dr);
            if (!p || !match(*p)) continue;
            const Id distance = map.GetPlotDistance(origin.index, p->index);
            if (strict ? distance < radius : distance <= radius) return true;
        }
    }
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
        if (def.min_distance_land >= 2 && in_range(rules.map, p, def.min_distance_land, is_land, true))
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

namespace {

bool local_edge(Id direction) { return direction >= 1 && direction <= 3; }

std::uint8_t edge_bit(Id direction) {
    return std::uint8_t(1u << (local_edge(direction) ? direction : (direction + 3) % 6));
}

Id add(Id a, Id b) { return Id(Hash(a) + Hash(b)); }

} // namespace

// Linux XP2 RVA 0x2bc9c10
void Builder::UpdateRiverCrossing(const Plot& p, Id d) {
    if (d == -1) return;
    auto& rules = world.build.yields;
    const auto* other = rules.map.GetAdjacentPlot(p.location, d);
    auto& tile = rules.plots.at(p.index);
    auto& state = edges[p.index];
    bool crosses = false;
    if (!other || (!rules.plots.at(other->index).IsWater(rules.defs) && !tile.IsWater(rules.defs))) {
        if (local_edge(d)) crosses = state.rivers & edge_bit(d);
        else if (other) crosses = edges[other->index].rivers & edge_bit(d);
    }
    if (crosses != state.IsRiverCrossing(d)) {
        state.river_crossings ^= 1 << d;
        state.river_count = std::int8_t(state.river_count + (crosses ? 1 : -1));
        tile.river = state.river_count > 0;
    }
}

// Linux XP2 RVA 0x2bc9d40
void Builder::UpdateRiverCrossing(const Plot& p) {
    for (Id d = 0; d < 6; ++d) UpdateRiverCrossing(p, d);
}

// Linux XP2 RVA 0x2bca080
void Builder::UpdateCliffCrossing(const Plot& p, Id d) {
    if (d == -1) return;
    const auto& rules = world.build.yields;
    const auto* other = rules.map.GetAdjacentPlot(p.location, d);
    if (!other) return;
    auto& state = edges[p.index];
    const bool shore = rules.plots.at(other->index).IsWater(rules.defs) !=
                       rules.plots.at(p.index).IsWater(rules.defs);
    const bool crosses = shore && (edges[local_edge(d) ? p.index : other->index].cliffs & edge_bit(d));
    if (crosses) state.cliff_crossings |= 1 << d;
    else state.cliff_crossings &= ~(1 << d);
}

// Linux XP2 RVA 0x2bca190
void Builder::UpdateCliffCrossing(const Plot& p) {
    for (Id d = 0; d < 6; ++d) UpdateCliffCrossing(p, d);
}

void Builder::ClearEdges(const Plot& p, bool rivers) {
    const auto& map = world.build.yields.map;
    Id removed = 0;
    for (Id d : {3, 2, 1, 0, 5, 4}) {
        const auto* neighbor = map.GetAdjacentPlot(p.location, d);
        if (!neighbor) continue;
        auto& state = edges[local_edge(d) ? p.index : neighbor->index];
        auto& flags = rivers ? state.rivers : state.cliffs;
        if (!(flags & edge_bit(d))) continue;
        flags &= ~edge_bit(d);
        ++removed;
        if (edge_report) {
            auto to = neighbor->location;
            if (rivers && d == 0) to.y = to.x; // Two GetX calls at 0x2d14a25 and 0x2d14a2f.
            edge_report(rivers ? 0x932ee748 : 0xbad6985f, p.location, d, to);
        }
    }
    if (!rivers && !removed) return;
    const auto refresh = [&](const Plot& plot) {
        if (rivers) UpdateRiverCrossing(plot);
        else UpdateCliffCrossing(plot);
    };
    refresh(p);
    for (Id d = 0; d < 6; ++d)
        if (const auto* neighbor = map.GetAdjacentPlot(p.location, d)) refresh(*neighbor);
    const Id area = world.build.tiles.at(p.index).area;
    if (rivers && area != -1) area_river_edges[area] = add(area_river_edges[area], -removed);
}

// Linux XP2 RVA 0x2d14770
bool Builder::ApplyTerrainType(const Plot* p, Id key) {
    if (!p) return false;
    auto& rules = world.build.yields;
    auto& plot = rules.plots.at(p->index);
    const Id old = plot.terrain;
    if (old == key) return false;

    const auto& rows = rules.defs.terrains;
    const auto lookup = [&](Hash hash) {
        auto it = std::ranges::find(rows, hash, &plot_yield::Terrain::hash);
        return it == rows.end() ? -1 : Id(it - rows.begin());
    };
    Id type = key;
    if (key != -1 && Hash(key) >= rows.size()) {
        type = IsHash(key) ? lookup(key) : -1;
        if (type == -1) {
            type = lookup(0x83e7c630);
            if (type == -1 && !rows.empty()) type = 0;
            if (old == type) return false;
        }
    }

    const bool was_water = plot.IsWater(rules.defs);
    const bool water = type != -1 && rows[type].water;
    if (!was_water && old != -1 && water) {
        land_plots = add(land_plots, -1);
        if (!world_builder_active) {
            if (plot.river) ClearEdges(*p, true);
            ClearEdges(*p, false);
        }
    } else if (!water && (old == -1 || was_water)) {
        land_plots = add(land_plots, 1);
        if (old != -1 && !world_builder_active) ClearEdges(*p, false);
    }
    plot.terrain = std::int16_t(type);
    auto& city_plot = world.build.game.plots.at(p->index);
    city_plot.terrain = plot.terrain;
    city_plot.water = plot.IsWater(rules.defs);
    world.OnTerrainOrFeatureChanged(*p);
    if (plot.resource >= 0 && !world_builder_active &&
        !world.reveal.CanHaveResource(p, plot.resource, true, land))
        world.SetResourceType(*p, -1, 0);
    return true;
}

// Linux XP2 RVA 0x2d146e0
void Builder::SetTerrainType(const Plot* p, Id terrain) {
    if (!ApplyTerrainType(p, terrain) || world.visibility.AreVisibilityUpdateMessagesDisabled()) return;
    if (world.terrain_report) world.terrain_report(0x13ae3a55, p->location, terrain);
    if (world.update_appeal) world.update_appeal(*p);
}

Id Builder::FindFeature(Id key) const {
    const auto& rows = world.build.yields.defs.features;
    if (Hash(key) < rows.size() || key == -1) return key;
    auto it = std::ranges::find(rows, Hash(key), &plot_yield::Feature::hash);
    return it == rows.end() ? -1 : Id(it - rows.begin());
}

// Linux XP2 RVA 0x2dd3dd0
void Builder::AddVolcano(Id plot) {
    if (!volcanoes) throw std::logic_error("volcano placement requires the map volcano manager");
    if (!store_volcano_data) throw std::logic_error("missing normal volcano data binding");
    auto& list = volcanoes->normal;
    list.push_back({-1, plot});
    volcano_by_plot[plot] = {false, Hash(list.size() - 1)};
    store_volcano_data(list.back());
}

// Linux XP2 RVA 0x2dd6dc0
void Builder::AddNaturalWonderVolcano(const std::vector<Id>& plots, Id feature) {
    if (!volcanoes) throw std::logic_error("volcano placement requires the map volcano manager");
    auto& list = volcanoes->wonders;
    list.push_back({feature, plots});
    for (Id plot : plots) volcano_by_plot[plot] = {true, Hash(list.size() - 1)};
}

// Linux XP2 RVA 0x2dd8310
void Builder::OnFeatureChanged(Id plot, Id feature, Id) {
    const Id index = FindFeature(feature);
    if (index == -1) return;
    const auto& def = features.at(index);
    if (def.tiles != 1 || !def.volcano) return;
    if (world.build.yields.defs.features[index].natural_wonder)
        AddNaturalWonderVolcano({plot}, feature);
    else AddVolcano(plot);
}

// Linux XP2 RVA 0x2dd8400
void Builder::OnFeatureChanged(const std::vector<Id>& plots, Id feature, Id) {
    const Id index = FindFeature(feature);
    if (index != -1 && features.at(index).volcano && world.build.yields.defs.features[index].natural_wonder)
        AddNaturalWonderVolcano(plots, feature);
}

// Linux XP2 RVA 0x2d16610
bool Builder::SetMultiTiledFeatureType(const std::vector<Id>& plots, FeatureParam param) {
    const Id index = FindFeature(param.type);
    if (index == -1) return false;
    const auto& rules = world.build.yields;
    const Id old = plots.empty() ? -1 : rules.plots.at(plots.front()).feature;
    for (Id id : plots) {
        const auto& p = *rules.map.GetPlot(id);
        world.RemoveFeature(p, 0);
        if (features.at(index).lake) SetTerrainType(&p, 15);
    }
    // The layout cache reserves slot zero. Supply a recycled slot for an existing cache.
    Hash slot = 1;
    if (allocate_layout) slot = allocate_layout();
    else while (slot <= UINT16_MAX && world.layouts.contains(slot)) ++slot;
    if (!slot || slot > UINT16_MAX || world.layouts.contains(slot))
        throw std::logic_error("invalid feature layout allocation");
    auto& layout = world.layouts[slot];
    bool success = true;
    Hash position = 0;
    for (Id id : plots) {
        success &= ApplyFeatureType(*rules.map.GetPlot(id), param, ++position);
        layout.push_back(std::uint16_t(id));
        world.feature_plots[id].layout = std::uint16_t(slot);
    }
    OnFeatureChanged(plots, param.type, old);
    return success;
}

// Linux XP2 RVA 0x2d15eb0
bool Builder::SetMultiTiledFeatureType(const Plot& p, FeatureParam param) {
    if (Hash(param.type) >= world.build.yields.defs.features.size()) return false;
    std::vector<Id> plots;
    return GetMultiTileFeaturePlotList(p, param, {true, true}, plots) &&
           SetMultiTiledFeatureType(plots, param);
}

// Linux XP2 RVA 0x2d15b60
bool Builder::ApplyFeatureType(const Plot& p, FeatureParam param, Hash position) {
    const Id type = FindFeature(param.type);
    if (param.type != -1) {
        if (type == -1) return false;
        const auto& def = features.at(type);
        if (!position && def.tiles >= 2) return SetMultiTiledFeatureType(p, {type, param.direction});
        if (def.tiles == 1 && def.lake) SetTerrainType(&p, 15);
    }

    auto& plot = world.build.yields.plots.at(p.index);
    const Id old = plot.feature;
    if (type == old) return true;
    if (old != -1) world.RemoveFeature(p, 0);
    plot.feature = std::int16_t(type);
    world.build.game.plots.at(p.index).feature = plot.feature;
    OnFeatureChanged(p.index, type, old);
    if (type != -1) {
        world.feature_plots[p.index].SetDirection(param.direction);
        if (position <= 1 && world.build.yields.defs.features[type].natural_wonder) {
            world.natural_wonders = add(world.natural_wonders, 1);
            const Id area = world.build.tiles.at(p.index).area;
            if (area != -1) world.area_wonders[area] = add(world.area_wonders[area], 1);
        }
    }
    world.OnTerrainOrFeatureChanged(p);
    if (world.feature_changed) world.feature_changed(p, type);
    if (world.feature_removed) world.feature_removed(p, old);
    if (type != -1 && !world.visibility.AreVisibilityUpdateMessagesDisabled()) {
        if (world.terrain_report) {
            world.terrain_report(0xb39c906a, p.location, type);
            world.terrain_report(0xf7807ff9, p.location, type);
            const Id local = world.build.game.grants.game.local_observer;
            if (world.visibility.GetVisibility(local).GetRevealedState(p.index) == visibility::State::visible)
                world.terrain_report(0x878cd252, p.location, 2);
        }
        if (world.update_appeal) world.update_appeal(p);
    }
    return true;
}

// Linux XP2 RVA 0x2d15b30
bool Builder::SetFeatureType(const Plot& p, Id feature, Id direction) {
    return ApplyFeatureType(p, {feature, direction}, 0);
}

// Linux XP2 RVA 0x2d15ea0
bool Builder::SetFeatureType(const Plot& p, FeatureParam param) {
    return ApplyFeatureType(p, param, 0);
}

// Linux XP2 RVA 0x2d15e60
bool Builder::SetFeatureType(Id x, Id y, FeatureParam param) {
    const auto* plot = world.build.yields.map.GetPlot(x, y);
    return plot && SetFeatureType(*plot, param);
}

} // namespace c6::terrain
