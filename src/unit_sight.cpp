#include "c6/unit_sight.hpp"

#include "c6/espionage.hpp"
#include "c6/plot_yield.hpp"
#include "c6/starting_grants.hpp"
#include "c6/visibility.hpp"

#include <algorithm>
#include <cstdlib>
#include <stdexcept>

namespace c6::plot_yield {

// Linux XP2 RVA 0x2c48130
Index Terrain::GetSightModifier() const {
    return sight_modifier;
}

// Linux XP2 RVA 0x2c48140
Index Terrain::GetSightThroughModifier() const {
    return sight_through_modifier;
}

// Linux XP2 RVA 0x2c48150
Index Feature::GetSightThroughModifier() const {
    return sight_through_modifier;
}

} // namespace c6::plot_yield

namespace c6::unit_sight {

// Linux XP2 RVA 0x2c482c0
PlotEntry::PlotEntry(Index index, Id ring) : plot(index), distance(ring) {}

// Linux XP2 RVA 0x2c2c0a0
void SightModifiers::Reset(Unit& unit) {
    unit.sight = 0;
    unit.vision.see_hidden = -1;
}

// Linux XP2 RVA 0x20e1c00
Id SightModifiers::GetSightRange(const Unit& unit) {
    return unit.sight;
}

// Linux XP2 RVA 0x2c2c100
void SightModifiers::SetSightRange(Unit& unit, Id range) {
    unit.sight = range;
}

// Linux XP2 RVA 0x2c2c550
Id SightModifiers::GetSeeHiddenType(const Unit& unit) {
    return unit.GetSightModifiers().see_hidden;
}

// Linux XP2 RVA 0x2c2c560
void SightModifiers::SetSeeHiddenType(Unit& unit, Id type) {
    unit.vision.see_hidden = type;
}

} // namespace c6::unit_sight

namespace c6::initialization {

// Linux XP2 RVA 0x20df400
Id StartingUnit::GetSightRange() const {
    return unit_sight::SightModifiers::GetSightRange(*this);
}

// Linux XP2 RVA 0x2c48010
bool StartingUnit::CanSeeThroughFeatures() const {
    return vision.through_features;
}

// Linux XP2 RVA 0x2c48020
bool StartingUnit::CanSeeThroughTerrain() const {
    return vision.through_terrain;
}

// Linux XP2 RVA 0x2b35a80
const std::vector<unit_sight::PlotEntry>& StartingUnit::GetSightPlots() const {
    return vision.plots;
}

} // namespace c6::initialization

namespace c6::unit_sight {

// Linux XP2 RVA 0x2c459f0
Index Manager::GetSightPlotBufferSize(Id range) {
    if (range < 0) throw std::invalid_argument("negative sight buffer range");
    Index count = 1;
    for (Index ring = 1; ring <= static_cast<Index>(range); ++ring) count += 6 * ring;
    return count;
}

// Linux XP2 RVA 0x2c46bb0
Id Manager::GetSightDistanceModifier(Id, Id x, Id y) const {
    const auto* plot = tiles.map.GetPlot(x, y);
    if (!plot) return 0;
    const auto& tile = tiles.plots.at(plot->index);
    const Id height = tile.terrain == -1 ? 0 : tiles.defs.terrains.at(tile.terrain).GetSightModifier();
    return tile.district && tile.district->defensible ? 1 : height;
}

// Linux XP2 RVA 0x2c46c40
Id Manager::GetSightThroughDistanceModifer(Id x, Id y, bool feature, bool terrain) const {
    const auto* plot = tiles.map.GetPlot(x, y);
    if (!plot) return 0;
    const auto& tile = tiles.plots.at(plot->index);
    Index height = 0;
    if (terrain && tile.terrain != -1)
        height = tiles.defs.terrains.at(tile.terrain).GetSightThroughModifier();
    if (feature && tile.feature != -1)
        height += tiles.defs.features.at(tile.feature).GetSightThroughModifier();
    return static_cast<Id>(height);
}

namespace {

constexpr Id split = 0x1000000;

struct Inward {
    PlotCoord location;
    Id height = -1;
    bool divided = false;
};

// Odd rows are shifted by 1/2. Twice the absolute line equation is integral,
// so two values within the native Q8 tolerance (0.05) must be equal.
std::int64_t line_error(PlotCoord from, PlotCoord to, PlotCoord p) {
    const auto x = [](PlotCoord c) { return std::int64_t{2} * c.x + (c.y & 1); };
    return std::abs((to.y - from.y) * (x(p) - x(from)) - (x(to) - x(from)) * (p.y - from.y));
}

bool visible(const Map& map, PlotCoord origin, const Map::Plot& plot, Id direction, Id ring,
             Id range, Id eye, Id current, std::vector<Id>& heights) {
    constexpr Id inward[6][2] = {{1, 2}, {3, 2}, {3, 4}, {4, 5}, {5, 0}, {1, 0}};
    const auto previous = [&](Id dir) {
        const Id width = map.GetGridWidth(), height = map.GetGridHeight();
        const bool wx = map.IsWrapX(), wy = map.IsWrapY();
        const auto p = Map::GetAdjacentPlotCoord(plot.location, dir, width, height, wx, wy);
        Inward result{p};
        if (p.IsValid() && Map::GetPlotDistance(origin, p, width, height, wx, wy) == ring - 1) {
            const auto stored = heights[map.GetPlotIndex(p)];
            result.divided = stored >= split;
            result.height = result.divided ? stored - split : stored;
        }
        return result;
    };

    const auto a = previous(inward[direction][0]);
    const auto b = previous(inward[direction][1]);
    Id obstruction;
    bool divided = false;
    if (a.height != -1 && b.height != -1 && a.height != b.height && !a.divided && !b.divided) {
        const auto first = line_error(origin, plot.location, a.location);
        const auto second = line_error(origin, plot.location, b.location);
        if (first == second) {
            obstruction = std::min(a.height, b.height);
            divided = std::max(a.height, b.height) > current;
        } else {
            obstruction = first < second ? a.height : b.height;
        }
    } else if (!a.divided && a.height != -1) {
        obstruction = a.height;
    } else if (!b.divided && b.height != -1) {
        obstruction = b.height;
    } else {
        obstruction = a.height == -1 ? b.height : a.height;
        if (obstruction == -1) {
            heights[plot.index] = current;
            return false;
        }
    }
    heights[plot.index] = std::max(current, obstruction) + (divided ? split : 0);
    return current > obstruction || (ring <= range && eye >= obstruction);
}

// Both native walks advance in axial space, including steps outside the map.
// A point query stops on the first visible match and always includes terrain.
template<class Visit>
bool walk(const Manager& manager, Id owner, Id range, PlotCoord origin, bool through_features,
          bool through_terrain, bool point_query, Visit visit) {
    const auto& map = manager.tiles.map;
    const Id eye = manager.GetSightDistanceModifier(owner, origin.x, origin.y);
    if (range < -1 || !map.IsPlot(origin)) return false;
    std::vector<Id> heights(map.GetPlotCount());
    if (visit(map.GetPlotIndex(origin), 0)) return true;

    constexpr PlotCoord delta[] = {{0, 1}, {1, 0}, {1, -1}, {0, -1}, {-1, 0}, {-1, 1}};
    Id q = 0, r = 0;
    for (Id ring = 1; ring <= range + 1; ++ring) {
        Id direction = 1;
        ++r;
        for (Id i = 0; i < 6 * ring; ++i) {
            if (i != 0) {
                if (Hexspace::Distance(q + delta[direction].x, r + delta[direction].y) > ring)
                    direction = (direction + 1) % 6;
                q += delta[direction].x;
                r += delta[direction].y;
            }
            const auto* plot = map.GetPlotFromDeltaWithRangeCheck(origin, q, r, range + 1);
            if (!plot) continue;
            const auto [x, y] = plot->location;
            const Id current = manager.GetSightThroughDistanceModifer(
                x, y, ring <= range && !through_features, point_query || (ring <= range && !through_terrain));
            if (visible(map, origin, *plot, direction, ring, range, eye, current, heights) &&
                visit(plot->index, ring)) return true;
        }
    }
    return false;
}

} // namespace

// Linux XP2 RVA 0x2c45f70
void Manager::GetSightPlots(Id owner, Id range, Id x, Id y, bool through_features, bool through_terrain,
                            std::vector<PlotEntry>& out) const {
    out.clear();
    walk(*this, owner, range, {x, y}, through_features, through_terrain, false, [&](Id plot, Id ring) {
        out.emplace_back(plot, ring);
        return false;
    });
}

// Linux XP2 RVA 0x2c46cf0
bool Manager::IsInSightPlots(Id owner, Id range, Id x, Id y, bool through_features, Id target) const {
    return walk(*this, owner, range, {x, y}, through_features, false, true,
                [target](Id plot, Id) { return plot == target; });
}

// Linux XP2 RVA 0x2c47fb0
bool Manager::MatchesPlot(Index target, const PlotEntry& entry) {
    return entry.plot == target;
}

// Linux XP2 RVA 0x2c47940
bool Manager::CanSeePlot(const Unit* unit, Id owner, Id range, PlotCoord from, PlotCoord to) const {
    const auto* target = tiles.map.GetPlot(to);
    if (!target) return false;
    if (unit && unit->operations.location == from && unit->GetSightRange() >= range) {
        return std::ranges::any_of(unit->GetSightPlots(), [&](const PlotEntry& entry) {
            return MatchesPlot(target->index, entry);
        });
    }
    return IsInSightPlots(unit ? unit->owner : owner, range, from.x, from.y,
                          unit && unit->CanSeeThroughFeatures(), target->index);
}

// Linux XP2 RVA 0x2c46af0
void Manager::PolulateSight(Unit& unit, PlotCoord origin) {
    const Id range = SightModifiers::GetSightRange(unit);
    if (range <= 0 || !unit.vision.plots.empty()) return;
    unit.vision.plots.reserve(GetSightPlotBufferSize(range));
    GetSightPlots(unit.owner, range, origin.x, origin.y, unit.CanSeeThroughFeatures(),
                  unit.CanSeeThroughTerrain(), unit.vision.plots);
}

// Linux XP2 RVA 0x2c45c40
void Manager::DoUpdateMap(Unit& unit, PlotCoord origin, std::span<const PlotEntry> plots, bool add) {
    const Id range = SightModifiers::GetSightRange(unit);
    const Id hidden = SightModifiers::GetSeeHiddenType(unit);
    const Id owner = unit.owner;
    const Id from = tiles.map.GetPlotIndex(origin);
    const auto& view = visibility.GetVisibility(owner);
    const auto& player = units.game.players.at(owner);
    const Id domain = units.players.at(owner).movement.units.at(unit.id).domain;
    const NotificationTarget source{static_cast<std::int16_t>(owner), 1, unit.id};
    for (const auto& entry : plots) {
        const auto& tile = tiles.plots.at(entry.plot);
        const Id matching_domain = tile.IsWater(tiles.defs) ? 0 : 2;
        const bool known = player.GetRevealedFeature(tile.feature);
        const bool revealed = view.IsRevealed(entry.plot);
        const auto result = visibility.ChangeVisibilityCount(owner, entry.plot, add ? 1 : -1,
            domain == matching_domain ? hidden : -1, true, entry.distance < 2, from, range, source);
        if (result != visibility::State::visible) continue;

        const auto feature = tiles.plots.at(entry.plot).feature;
        if (player.GetRevealedFeature(feature) && !known && !revealed &&
            units.types.at(unit.type).promotion_class == "PROMOTION_CLASS_RECON") {
            if (!experience) throw std::logic_error("missing recon unit experience");
            const Id modifier = experience_modifier_q8 ? experience_modifier_q8(unit) : 256;
            const Id base = static_cast<Id>(static_cast<Index>(reveal_wonder_xp) << 8);
            const Id scaled = static_cast<Id>((std::int64_t{modifier} * base) >> 8);
            experience(unit).ChangeExperience(scaled >> 8);
        }
        const auto& plot = *tiles.map.GetPlot(entry.plot);
        if (visibility_changed) visibility_changed(plot, owner, source, -1, !revealed);
        if (unit_saw_plot) unit_saw_plot(unit, plot);
    }
}

// Linux XP2 RVA 0x2c45a30
void Manager::UpdateMap(Unit& unit, PlotCoord origin, bool add) {
    std::vector<PlotEntry> next;
    const Id range = add ? SightModifiers::GetSightRange(unit) : 0;
    if (range > 0) {
        next.reserve(GetSightPlotBufferSize(range));
        GetSightPlots(unit.owner, range, origin.x, origin.y, unit.CanSeeThroughFeatures(),
                      unit.CanSeeThroughTerrain(), next);
        DoUpdateMap(unit, origin, next, true);
    }
    auto& cached = unit.vision.plots;
    if (!cached.empty()) {
        const auto previous = tiles.map.GetPlotXY(cached.front().plot);
        DoUpdateMap(unit, previous, cached, false);
        cached.clear();
    }
    if (!next.empty()) {
        cached.reserve(GetSightPlotBufferSize(range));
        cached.insert(cached.end(), next.begin(), next.end());
    }
}

// Linux XP2 RVA 0x2c28e50
void Manager::ChangeSightRange(Unit& unit, Id delta) {
    if (!delta) return;
    const Id range = static_cast<Id>(static_cast<Index>(SightModifiers::GetSightRange(unit)) + delta);
    if (range < 0) return;
    const bool placed = unit.operations.location.IsValid();
    SightModifiers::SetSightRange(unit, range);
    if (placed) UpdateMap(unit, unit.operations.location, true);
}

// Linux XP2 RVA 0x2c28ed0
void Manager::SetSeeHiddenType(Unit& unit, Id type) {
    if (SightModifiers::GetSeeHiddenType(unit) == type) return;
    const bool placed = unit.operations.location.IsValid();
    SightModifiers::SetSeeHiddenType(unit, type);
    if (placed) UpdateMap(unit, unit.operations.location, true);
}

// Linux XP2 RVA 0x2c28f40
void Manager::SetCanSeeThroughFeatures(Unit& unit, bool value) {
    if (unit.CanSeeThroughFeatures() == value) return;
    const bool placed = unit.operations.location.IsValid();
    unit.vision.through_features = value;
    if (placed) UpdateMap(unit, unit.operations.location, true);
}

// Linux XP2 RVA 0x2c28fb0
void Manager::SetCanSeeThroughTerrain(Unit& unit, bool value) {
    if (unit.CanSeeThroughTerrain() == value) return;
    const bool placed = unit.operations.location.IsValid();
    unit.vision.through_terrain = value;
    if (placed) UpdateMap(unit, unit.operations.location, true);
}

} // namespace c6::unit_sight

#if 0 // XP2 scaffold
// GameCore::Unit::Sight::Manager
// XP2 pending 0x2c47a60
bool c6::unit_sight::Manager::CanSeeDisplacedPlot(GameCore::PlayerTypes ePlayer, const GameCore::Map::Plot::Instance * origin, const GameCore::Map::Plot::Instance * destination, int dX, int dY, bool firstPlot, bool outerRing) {
    throw "TODO: reconstruct 0x2c47a60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Sight::PlotEntry
// XP2 pending 0x2c38670
c6::unit_sight::PlotEntry::PlotEntry() {
    throw "TODO: reconstruct 0x2c38670";
}
// XP2 pending 0x2c45990
AutoVariableString c6::unit_sight::PlotEntry::toString() const {
    throw "TODO: reconstruct 0x2c45990";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::SightModifiers
// XP2 pending 0x2c2cb60
AutoVariableString c6::unit_sight::SightModifiers::toString() const {
    throw "TODO: reconstruct 0x2c2cb60";
}
#endif // XP2 scaffold
