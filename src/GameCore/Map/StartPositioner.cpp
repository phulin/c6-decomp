#include "GameCore/Map/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Map/Generator.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Map/StartPositioner.hpp"
#include "GameCore/Map/Generator/Sort.hpp"

#include <EASTL/vector.h>
#include <algorithm>
#include <cstdlib>
#include <limits>
#include <memory>
#include <stdexcept>

namespace Simulation::Initialization {
namespace {

Id add(Id a, Id b) { return Id(std::uint32_t(a) + std::uint32_t(b)); }
Id sub(Id a, Id b) { return Id(std::uint32_t(a) - std::uint32_t(b)); }
Id mul(Id a, Id b) { return Id(std::uint32_t(a) * std::uint32_t(b)); }

template<class T>
Id definition(const std::vector<T>& rows, Hash key) {
    const auto it = std::ranges::find(rows, key, &T::hash);
    return it == rows.end() ? -1 : Id(it - rows.begin());
}

} // namespace

// Linux XP2 RVA 0x2d130f0
ContinentStartInfo::ContinentStartInfo() : continent(-1), landmass(-1), fertility(0), plots(0) {}

}

namespace GameCore::Map::StartRegion {

// Linux XP2 RVA 0x2d03db0
Instance::Instance()
    : id(-1), landmass(-1), plots(0), continent(-1), fertility(0), divisions(0),
      used(false), north(false), south(false), east(false), west(false) {}

// Linux XP2 RVA 0x2d03df0
void Instance::Initialize(Simulation::Initialization::Id value, bool) {
    id = landmass = value;
    plots = 0;
    continent = -1;
    fertility = divisions = 0;
    used = north = south = east = west = false;
}

// Linux XP2 RVA 0x2d03e10
void Instance::ChangePlotCount(Simulation::Initialization::Id change) {
    if (change) plots = Simulation::Initialization::add(plots, change);
}

// Linux XP2 RVA 0x2d03e20
Simulation::Initialization::Id Instance::GetContinentType() const { return continent; }

// Linux XP2 RVA 0x2d03e30
void Instance::SetContinentType(Simulation::Initialization::Id value) { continent = value; }

// Linux XP2 RVA 0x2ccd6f0
Simulation::Initialization::Id Instance::GetLandmassID() const { return landmass; }

// Linux XP2 RVA 0x2d13020
void Instance::SetLandmassID(Simulation::Initialization::Id value) { landmass = value; }

// Linux XP2 RVA 0x2d03e40
std::uint32_t Instance::GetFertility() const { return fertility; }

// Linux XP2 RVA 0x2d03e50
void Instance::SetFertility(std::uint32_t value) { fertility = value; }

// Linux XP2 RVA 0x2ccd6e0
const Simulation::Terrain::Boundaries& Instance::GetBoundaries() const { return bounds; }

// Linux XP2 RVA 0x2d03e60
void Instance::SetBoundaries(const Simulation::Terrain::Boundaries& value) { bounds = value; }

// Linux XP2 RVA 0x2d12ef0
void Instance::SetUsed(bool value) { used = value; }

// Linux XP2 RVA 0x2d12f90
Simulation::Initialization::Id Instance::GetNumDivisions() const { return divisions; }

// Linux XP2 RVA 0x2d12f00
void Instance::SetNumDivisions(Simulation::Initialization::Id value) { divisions = value; }

// Linux XP2 RVA 0x2d13040
void Instance::ChangeNumDivisions(Simulation::Initialization::Id change) { divisions = Simulation::Initialization::add(divisions, change); }

// Linux XP2 RVA 0x2d130a0
void Instance::SetChoppedNorthEdge(bool value) { north = value; }

// Linux XP2 RVA 0x2d130b0
void Instance::SetChoppedSouthEdge(bool value) { south = value; }

// Linux XP2 RVA 0x2d130c0
void Instance::SetChoppedEastEdge(bool value) { east = value; }

// Linux XP2 RVA 0x2d130d0
void Instance::SetChoppedWestEdge(bool value) { west = value; }

// Linux XP2 RVA 0x2d13150
bool Instance::WasChoppedNorthEdge() const { return north; }

// Linux XP2 RVA 0x2d13160
bool Instance::WasChoppedSouthEdge() const { return south; }

// Linux XP2 RVA 0x2d13170
bool Instance::WasChoppedEastEdge() const { return east; }

// Linux XP2 RVA 0x2d13180
bool Instance::WasChoppedWestEdge() const { return west; }

} // namespace GameCore::Map::StartRegion

namespace GameCore::Map {

// Linux XP2 RVA 0x2d0cd10
StartPositioner::StartPositioner(const GameCore::Map::Terrain::Builder& source)
    : terrain(source), build(source.world.build), yields(build.yields),
      map(yields.map), game(build.game.grants.game) {
    Uninitialize();
}

} // namespace GameCore::Map

namespace Simulation::Initialization {

static void clear_regions(GameCore::Map::StartPositioner& starts) {
    starts.requested = 0;
    starts.areas.clear();
    starts.majors.clear();
    starts.minors.clear();
    starts.game.starts.positions.clear();
    starts.ocean.clear();
}

}

namespace GameCore::Map {

// Linux XP2 RVA 0x2d0cde0
void StartPositioner::Uninitialize() {
    Simulation::Initialization::clear_regions(*this);
    // The native reset leaves the tundra modifier and terrain IDs intact.
    const Simulation::Initialization::Id modifier = weights.tundra_modifier;
    weights = {};
    weights.tundra_modifier = modifier;
    ice = -1;
    yield_count = 0;
    snow.fill(-1);
}

// Linux XP2 RVA 0x2d0cf40
void StartPositioner::Initialize() {
    Simulation::Initialization::clear_regions(*this);
    weights = parameters;
    ice = Simulation::Initialization::definition(yields.defs.features, 0x5bec0394);
    yield_count = yields.defs.yields.size();
    const auto& types = yields.defs.terrains;
    snow = {Simulation::Initialization::definition(types, 0x67ea840f), Simulation::Initialization::definition(types, 0xe5031280), Simulation::Initialization::definition(types, 0x29b146f4)};
    tundra = {Simulation::Initialization::definition(types, 0x48f29eab), Simulation::Initialization::definition(types, 0xeb62b0f6), Simulation::Initialization::definition(types, 0xdf49ddbd)};
}

// Linux XP2 RVA 0x2ccd690
StartPositioner::Regions& StartPositioner::GetMajorStartRegions() { return majors; }

// Linux XP2 RVA 0x2ccd6c0
StartPositioner::Regions& StartPositioner::GetMinorStartRegions() { return minors; }

// Linux XP2 RVA 0x2d0da20
void StartPositioner::MarkMajorRegionUsed(Simulation::Initialization::Id index) { majors.at(index).SetUsed(true); }

// Linux XP2 RVA 0x2ccd700
Simulation::Initialization::Id StartPositioner::GetOceanStartTile(Simulation::Initialization::Id index) const { return ocean.at(index); }

// Linux XP2 RVA 0x2d0edd0
bool StartPositioner::IsTooCloseToRegionEdge(const Plot& plot, Simulation::Initialization::Id region, Simulation::Initialization::Id distance) const {
    if (region < 0 || region > Simulation::Initialization::Id(majors.size())) return false;
    const auto& r = majors.at(region);
    const auto& b = r.GetBoundaries();
    // XP2 calls GetY for both east and west too.
    const Simulation::Initialization::Id y = plot.GetY();
    return (r.WasChoppedNorthEdge() && Simulation::Initialization::add(y, distance) > b.north) ||
           (r.WasChoppedSouthEdge() && Simulation::Initialization::sub(y, distance) < b.south) ||
           (r.WasChoppedEastEdge() && Simulation::Initialization::add(y, distance) > b.east) ||
           (r.WasChoppedWestEdge() && Simulation::Initialization::sub(y, distance) < b.west);
}

// Linux XP2 RVA 0x2d0eee0
Simulation::Initialization::Id StartPositioner::GetRegionEdgePenalty(const Plot& plot, Simulation::Initialization::Id region) const {
    if (region < 0 || region > Simulation::Initialization::Id(majors.size())) return 0;
    const auto& b = majors.at(region).GetBoundaries();
    const Simulation::Initialization::Id x = Simulation::Initialization::add(b.east, b.west) / 2, y = Simulation::Initialization::add(b.north, b.south) / 2;
    if (y == b.north || x == b.east) return 100;
    const Simulation::Initialization::Id dy = Simulation::Initialization::mul(10, Simulation::Initialization::sub(plot.GetY(), y)) / Simulation::Initialization::sub(b.north, y);
    const Simulation::Initialization::Id dx = Simulation::Initialization::mul(10, Simulation::Initialization::sub(plot.GetX(), x)) / Simulation::Initialization::sub(b.east, x);
    return Simulation::Initialization::add(std::abs(dy), std::abs(dx));
}

// Linux XP2 RVA 0x2d0f040
Simulation::Initialization::Id StartPositioner::GetTooCloseFertilityPenalty(const Plot& plot, Simulation::Initialization::Id region) const {
    Simulation::Initialization::Id zone = exclusion_zone, maximum = 0;
    for (const auto& start : StartPosInfo{game}.GetStartPositions()) {
        const Simulation::Initialization::Id distance = map.GetPlotDistance(start.first, plot.GetIndex(map));
        // This reduction happens again for each successive plot in tree order.
        if (region < 0 || region > Simulation::Initialization::Id(majors.size())) zone /= 2;
        if (distance == Simulation::Initialization::add(zone, 2)) maximum = std::max(maximum, 25);
        else if (distance == Simulation::Initialization::add(zone, 1)) maximum = std::max(maximum, 50);
        else if (distance == zone) maximum = std::max(maximum, 75);
        else if (distance < zone) return 100;
    }
    return maximum;
}

} // namespace GameCore::Map

namespace Simulation::Initialization {

static Id strategic_bonus(const GameCore::Map::StartPositioner& starts, const GameCore::Definition::Resource& resource) {
    Id required = 1;
    const auto& grants = starts.build.game.grants;
    const auto consider = [&](const auto& graph, Id reference) {
        if (reference == -1) return;
        const Id era = graph.definitions.at(reference).era;
        if (era != -1) required = std::max(required, graph.eras.at(era).chronology);
    };
    consider(grants.techs, resource.tech);
    consider(grants.civics, resource.civic);
    const auto& config = starts.game.config;
    const auto start = config.start_era < config.eras.size()
        ? config.eras.begin() + config.start_era
        : std::ranges::find(config.eras, config.start_era, &Era::type);
    if (start == config.eras.end()) return 0;
    const auto& w = starts.weights;
    return required >= sub(start->chronology, w.strategic_range) &&
           required <= add(start->chronology, w.strategic_range) ? w.strategic_additional : 0;
}

}

namespace GameCore::Map {

// Linux XP2 RVA 0x2d0e240
Simulation::Initialization::Id StartPositioner::GetPlotFertility(const Plot& plot, Simulation::Initialization::Id region, bool penalize) const {
    if (IsTooCloseToRegionEdge(plot, region, major_distance / 3)) return 0;
    Simulation::Initialization::Id penalty = 0;
    if (penalize) {
        penalty = GetRegionEdgePenalty(plot, region);
        penalty = Simulation::Initialization::add(penalty, GetTooCloseFertilityPenalty(plot, region));
    }
    const auto& p = yields.plots.at(plot.index);
    const auto& tile = build.tiles.at(plot.index);
    if (std::ranges::find(snow, p.terrain) != snow.end()) return std::max(0, weights.snow_ice);
    if (tile.mountain) return 0;
    Simulation::Initialization::Id total = 0;
    if (tile.resource_count > 0) {
        const auto& resource = yields.defs.resources.at(p.resource);
        switch (resource.class_hash) {
        case 0xc163880a: total = Simulation::Initialization::add(weights.strategic, Simulation::Initialization::strategic_bonus(*this, resource)); break;
        case 0xa9f06a65: total = weights.luxury; break;
        case 0xa3fcd07b: total = weights.bonus; break;
        }
    }
    if (std::ranges::find(tundra, p.terrain) != tundra.end()) total = Simulation::Initialization::add(total, weights.tundra_modifier);
    if (tile.coastal_land) total = Simulation::Initialization::add(total, weights.coast);
    if (!fresh_water) throw std::logic_error("start fertility requires a fresh water query");
    if (fresh_water(plot)) total = Simulation::Initialization::add(total, weights.fresh_water);
    bool wonder = false;
    for (Simulation::Initialization::Id d = 0; d < 6; ++d) {
        const auto* other = map.GetAdjacentPlot(plot.GetLocation(), d);
        if (!other) continue;
        const auto& neighbor = yields.plots.at(other->index);
        if (neighbor.feature == ice) return std::max(0, weights.snow_ice);
        if (neighbor.feature != -1 && neighbor.IsNaturalWonder(yields.defs)) wonder = true;
        if (build.tiles.at(other->index).mountain) total = Simulation::Initialization::add(total, weights.mountain_adjacent);
    }
    if (wonder) total = Simulation::Initialization::add(total, weights.wonder_adjacent);
    if (p.river) total = Simulation::Initialization::add(total, weights.river);
    for (std::uint32_t i = 0; i < yield_count; ++i) {
        const Simulation::Initialization::Id value = yields.GetYield(plot, Simulation::Initialization::Id(i), -1, true);
        total = Simulation::Initialization::add(total, Simulation::Initialization::mul(value, Simulation::Initialization::Id(i) == yields.defs.types.gold ? 1 : weights.gold_exchange));
    }
    if (penalty > 0) total = Simulation::Initialization::mul(total, Simulation::Initialization::sub(100, penalty)) / 100;
    return std::max(0, total);
}

// Linux XP2 RVA 0x2d12d00
bool StartPositioner::SameArea(const Simulation::Initialization::ContinentStartInfo& area, Simulation::Initialization::Id landmass, Simulation::Initialization::Id continent) {
    return area.landmass == landmass && area.continent == continent;
}

// Linux XP2 RVA 0x2d0e6d0
void StartPositioner::AddAreaInfo(const Plot& plot, std::uint32_t fertility) {
    const Simulation::Initialization::Id landmass = build.game.plots.at(plot.index).landmass;
    const Simulation::Initialization::Id continent = yields.plots.at(plot.index).GetContinentType();
    auto it = std::ranges::find_if(areas, [&](const auto& a) { return SameArea(a, landmass, continent); });
    const auto [x, y] = plot.location;
    if (it == areas.end()) {
        auto& area = areas.emplace_back();
        area.continent = continent;
        area.landmass = landmass;
        area.plots = 1;
        area.fertility = fertility;
        area.bounds.east = area.bounds.west = x;
        area.bounds.north = area.bounds.south = y;
        return;
    }
    it->plots = Simulation::Initialization::add(it->plots, 1);
    it->fertility += fertility;
    auto& b = it->bounds;
    // Only one edge can change per plot, even at a new corner.
    if (x < b.west) b.west = x;
    else if (x > b.east) b.east = x;
    else if (y < b.south) b.south = y;
    else if (y > b.north) b.north = y;
}

// Linux XP2 RVA 0x2d113b0
bool StartPositioner::MatchesContinent(const GameCore::Map::Continent::Instance& row, Simulation::Initialization::Id continent) {
    return row.GetContinentType() == GameCore::ContinentTypes{continent};
}

// Linux XP2 RVA 0x2d11850
bool StartPositioner::MoreFertileArea(const Simulation::Initialization::ContinentStartInfo& a, const Simulation::Initialization::ContinentStartInfo& b) {
    return a.fertility > b.fertility;
}

// Linux XP2 RVA 0x2d0d1d0
void StartPositioner::ComputeTileFertilityValues() {
    for (Simulation::Initialization::Id i = 0; i < Simulation::Initialization::Id(map.GetPlotCount()); ++i) {
        const auto& plot = *map.GetPlot(i);
        const Simulation::Initialization::Id continent = yields.plots.at(i).GetContinentType();
        if (continent == -1) continue;
        const auto fertility = GetPlotFertility(plot, -1, false);
        // XP2 copies the vector per plot. Only AddAreaInfo persists.
        auto continents = terrain.parent->GetContinents();
        auto match = std::ranges::find_if(continents, [&](const auto& row) {
            return MatchesContinent(row, continent);
        });
        if (match == continents.end()) throw std::logic_error("start plot requires a stamped continent");
        match->ChangePlotCount(1);
        match->ChangeFertility(fertility);
        AddAreaInfo(plot, fertility);
    }
    Simulation::MapGeneration::sort_map_rows(areas, MoreFertileArea);
}

// Linux XP2 RVA 0x2d0d310
Simulation::Initialization::Id StartPositioner::FindLargestLandmass() const {
    Simulation::Initialization::Id id = -1, largest = 0;
    for (const auto& land : landmasses) {
        if (!land.water && land.plots > largest) {
            id = land.id;
            largest = land.plots;
        }
    }
    return id;
}

// Linux XP2 RVA 0x2d0d3e0
void StartPositioner::CreateMajorRegions(std::uint32_t major_min, std::uint32_t minor_min, Simulation::Initialization::Id landmass) {
    for (const auto& area : areas) {
        if (area.fertility < minor_min) continue;
        const bool major = area.fertility >= major_min && (landmass == -1 || area.landmass == landmass);
        GameCore::Map::StartRegion::Instance region;
        region.ChangePlotCount(area.plots);
        region.SetContinentType(area.continent);
        region.SetLandmassID(area.landmass);
        region.SetFertility(area.fertility);
        region.SetBoundaries(area.bounds);
        (major ? majors : minors).push_back(region);
    }
}

// Linux XP2 RVA 0x2d0e110
std::uint32_t StartPositioner::GetTotalMapFertility() const {
    std::uint32_t total = 0;
    for (const auto& area : areas) total += area.fertility;
    return total;
}

// Linux XP2 RVA 0x2d0e160
std::uint32_t StartPositioner::GetTotalMajorRegionFertility() const {
    std::uint32_t total = 0;
    for (const auto& region : majors) total += region.GetFertility();
    return total;
}

// Linux XP2 RVA 0x2d0e1b0
Simulation::Initialization::Id StartPositioner::GetNumDivisionsPlanned(bool major) const {
    Simulation::Initialization::Id total = 0;
    for (const auto& region : major ? majors : minors) total = Simulation::Initialization::add(total, region.GetNumDivisions());
    return total;
}

// Linux XP2 RVA 0x2d12040
bool StartPositioner::MajorDivisionPriority(const GameCore::Map::StartRegion::Instance& a, const GameCore::Map::StartRegion::Instance& b) {
    return a.GetFertility() / (a.GetNumDivisions() + 1u) >
           b.GetFertility() / (b.GetNumDivisions() + 1u);
}

// Linux XP2 RVA 0x2d12940
bool StartPositioner::MinorDivisionPriority(const GameCore::Map::StartRegion::Instance& a, const GameCore::Map::StartRegion::Instance& b) {
    return a.GetFertility() / (a.GetNumDivisions() + 1u) >
           b.GetFertility() / (b.GetNumDivisions() + 1u);
}

// Linux XP2 RVA 0x2d0d540
void StartPositioner::ComputeNumMajorDivisionsNeeded(Simulation::Initialization::Id count) {
    while (!majors.empty() && GetNumDivisionsPlanned(true) < count) {
        Simulation::MapGeneration::sort_map_rows(majors, MajorDivisionPriority);
        majors.front().ChangeNumDivisions(1);
    }
}

// Linux XP2 RVA 0x2d0d900
void StartPositioner::ComputeNumMinorDivisionsNeeded(Simulation::Initialization::Id count) {
    while (!minors.empty() && GetNumDivisionsPlanned(false) < count) {
        Simulation::MapGeneration::sort_map_rows(minors, MinorDivisionPriority);
        minors.front().ChangeNumDivisions(1);
    }
}

// Linux XP2 RVA 0x2d0ecd0
Simulation::Initialization::Id StartPositioner::ComputeRowFertility(Simulation::Initialization::Id continent, std::uint32_t landmass,
                                      Simulation::Initialization::Id west, Simulation::Initialization::Id east, Simulation::Initialization::Id south, Simulation::Initialization::Id north) const {
    south = std::max(0, south);
    north = std::min(north, map.GetGridHeight() - 1);
    Simulation::Initialization::Id total = 0;
    for (Simulation::Initialization::Id y = south; y <= north; ++y) {
        for (auto x = std::int64_t(west); x <= east; ++x) {
            const auto* plot = map.GetPlot(Simulation::Initialization::Id(x), y);
            if (plot && yields.plots.at(plot->index).GetContinentType() == continent &&
                std::uint32_t(build.game.plots.at(plot->index).landmass) == landmass) {
                total = Simulation::Initialization::add(total, GetPlotFertility(*plot, -1, false));
            }
        }
    }
    return total;
}

// Linux XP2 RVA 0x2d0ea50
void StartPositioner::ChopIntoTwoRegions(bool horizontal, GameCore::Map::StartRegion::Instance& first, GameCore::Map::StartRegion::Instance& second,
                                       Simulation::Initialization::Id percent) const {
    second.SetContinentType(first.GetContinentType());
    second.SetLandmassID(first.GetLandmassID());
    const Simulation::Initialization::Id target = Simulation::Initialization::Id((first.GetFertility() * std::uint32_t(percent)) / 100u);
    auto a = first.GetBoundaries(), b = first.GetBoundaries();
    Simulation::Initialization::Id cursor = horizontal ? a.south : a.west;
    const Simulation::Initialization::Id limit = horizontal ? a.north : a.east;
    Simulation::Initialization::Id score = 0;
    while (score < target && cursor < limit) {
        const Simulation::Initialization::Id row = ComputeRowFertility(first.GetContinentType(), first.GetLandmassID(),
            horizontal ? a.west : cursor, horizontal ? a.east : cursor,
            horizontal ? cursor : a.south, horizontal ? cursor : a.north);
        score = Simulation::Initialization::add(score, row);
        ++cursor;
    }
    if (horizontal) {
        a.north = Simulation::Initialization::sub(cursor, 1);
        first.SetBoundaries(a);
        first.SetChoppedNorthEdge(true);
        b.south = cursor;
        second.SetBoundaries(b);
        second.SetChoppedSouthEdge(true);
    } else {
        a.east = Simulation::Initialization::sub(cursor, 1);
        first.SetBoundaries(a);
        first.SetChoppedEastEdge(true);
        b.west = cursor;
        second.SetBoundaries(b);
        second.SetChoppedWestEdge(true);
    }
    second.SetFertility(first.GetFertility() - std::uint32_t(score));
    first.SetFertility(score);
}

// Linux XP2 RVA 0x2d0ec90
void StartPositioner::ChopIntoThreeRegions(bool horizontal, GameCore::Map::StartRegion::Instance& first, GameCore::Map::StartRegion::Instance& second,
                                         GameCore::Map::StartRegion::Instance& third) const {
    ChopIntoTwoRegions(horizontal, first, second, 33);
    ChopIntoTwoRegions(horizontal, second, third, 50);
}

// Linux XP2 RVA 0x2d0e830
void StartPositioner::SubdivideRegion(GameCore::Map::StartRegion::Instance& region, bool major) {
    const Simulation::Initialization::Id count = region.GetNumDivisions();
    if (count <= 1) {
        (major ? majors : minors).push_back(region);
        return;
    }
    const auto& b = region.GetBoundaries();
    const bool horizontal = Simulation::Initialization::sub(b.north, b.south) >= Simulation::Initialization::sub(b.east, b.west);
    // Each jump-table arm selects two or three children and a fixed
    // division count per child. Counts above 24 have no output arm.
    Simulation::Initialization::Id children, divisions;
    switch (count) {
    case 2: children = 2; divisions = 1; break;
    case 3: children = 3; divisions = 1; break;
    case 4: children = 2; divisions = 2; break;
    case 5: case 6: children = 3; divisions = 2; break;
    case 7: case 8: children = 2; divisions = 4; break;
    case 9: children = 3; divisions = 3; break;
    case 10: case 11: case 12: children = 3; divisions = 4; break;
    case 13: case 14: case 15: case 16: children = 2; divisions = 8; break;
    case 17: case 18: children = 3; divisions = 6; break;
    case 19: case 20: children = 2; divisions = 10; break;
    case 21: case 22: case 23: case 24: children = 3; divisions = 8; break;
    default: return;
    }
    GameCore::Map::StartRegion::Instance second, third;
    if (children == 2) ChopIntoTwoRegions(horizontal, region, second, 50);
    else ChopIntoThreeRegions(horizontal, region, second, third);
    region.SetNumDivisions(divisions);
    SubdivideRegion(region, major);
    second.SetNumDivisions(divisions);
    SubdivideRegion(second, major);
    if (children == 3) {
        third.SetNumDivisions(divisions);
        SubdivideRegion(third, major);
    }
}

// Linux XP2 RVA 0x2d0e820
void StartPositioner::DivideContinentIntoRegions(GameCore::Map::StartRegion::Instance& region, bool major) {
    SubdivideRegion(region, major);
}

// Linux XP2 RVA 0x2d0d5c0
void StartPositioner::DivideMajorRegions() {
    auto input = majors;
    majors.clear();
    for (auto& region : input) DivideContinentIntoRegions(region, true);
}

// Linux XP2 RVA 0x2d0d980
void StartPositioner::DivideMinorRegions() {
    auto input = minors;
    minors.clear();
    for (auto& region : input) DivideContinentIntoRegions(region, false);
}

// Linux XP2 RVA 0x2d0d750
void StartPositioner::RecomputeRegionFertility() {
    for (auto& region : minors) {
        std::uint32_t fertility = 0;
        const auto& b = region.GetBoundaries();
        for (Simulation::Initialization::Id i = 0; i < Simulation::Initialization::Id(map.GetPlotCount()); ++i) {
            const auto& plot = *map.GetPlot(i);
            const auto landmass = build.game.plots.at(i).landmass;
            if (region.GetContinentType() != yields.plots.at(i).GetContinentType() ||
                region.GetLandmassID() != landmass || b.north < plot.GetY() || b.south > plot.GetY() ||
                b.east < plot.GetX() || b.west > plot.GetX()) continue;
            fertility += GetPlotFertility(plot, -1, true);
        }
        region.SetFertility(fertility);
    }
}

// Linux XP2 RVA 0x2d0fd80
bool StartPositioner::MoreFertileMajor(const GameCore::Map::StartRegion::Instance& a, const GameCore::Map::StartRegion::Instance& b) {
    return a.GetFertility() > b.GetFertility();
}

// Linux XP2 RVA 0x2d10660
bool StartPositioner::MoreFertileMinor(const GameCore::Map::StartRegion::Instance& a, const GameCore::Map::StartRegion::Instance& b) {
    return a.GetFertility() > b.GetFertility();
}

// Linux XP2 RVA 0x2d0d140
void StartPositioner::DivideMapIntoMajorRegions(Simulation::Initialization::Id count, std::uint32_t major_min, std::uint32_t minor_min,
                                              bool largest_only) {
    Initialize();
    ComputeTileFertilityValues();
    CreateMajorRegions(major_min, minor_min, largest_only ? FindLargestLandmass() : -1);
    requested = count;
    ComputeNumMajorDivisionsNeeded(count);
    DivideMajorRegions();
    Simulation::MapGeneration::sort_map_rows(majors, MoreFertileMajor);
}

// Linux XP2 RVA 0x2d0d660
void StartPositioner::DivideMapIntoMinorRegions(Simulation::Initialization::Id count) {
    for (auto region : majors) {
        region.SetUsed(false);
        region.SetNumDivisions(0);
        minors.push_back(region);
    }
    RecomputeRegionFertility();
    ComputeNumMinorDivisionsNeeded(count);
    DivideMinorRegions();
    Simulation::MapGeneration::sort_map_rows(minors, MoreFertileMinor);
}

} // namespace GameCore::Map

namespace Simulation::Initialization {

namespace {

constexpr Id ocean_radius = 3;

bool open_ocean(const PlotYield::Plot& plot) {
    return plot.terrain == 16 && plot.feature == -1;
}

template<class Visit>
void scan_ocean(const GameCore::Map::StartPositioner& starts, Id radius, Visit visit) {
    Id run = 0;
    for (Id index = 0; index < Id(starts.map.GetPlotCount()); ++index) {
        if (!open_ocean(starts.yields.plots.at(index))) {
            run = 0;
            continue;
        }
        if (run >= 2 * radius) visit(index - radius);
        ++run;
    }
}

bool clear_ocean(const GameCore::Map::StartPositioner& starts, Id candidate, Id radius) {
    const auto location = starts.map.GetPlot(candidate)->GetLocation();
    for (Id x = -radius; x <= radius; ++x) {
        for (Id y = -radius; y <= radius; ++y) {
            const auto* plot = starts.map.GetPlotFromDeltaWithRangeCheck(location, x, y, radius);
            if (plot && !open_ocean(starts.yields.plots.at(plot->index))) return false;
        }
    }
    return true;
}

} // namespace

}

namespace GameCore::Map {

// Linux XP2 RVA 0x2d0e020
Simulation::Initialization::Id StartPositioner::GetTotalOceanStartCandidates(bool reduced) const {
    const Simulation::Initialization::Id radius = reduced ? std::max(1, Simulation::Initialization::ocean_radius - 1) : Simulation::Initialization::ocean_radius;
    Simulation::Initialization::Id count = 0;
    Simulation::Initialization::scan_ocean(*this, radius, [&](Simulation::Initialization::Id) { ++count; });
    return count;
}

// Linux XP2 RVA 0x2d0def0
Simulation::Initialization::Id StartPositioner::FindNearestCiv(Simulation::Initialization::Id plot, std::span<const Simulation::Initialization::Id> land, std::span<const Simulation::Initialization::Id> sea) const {
    Simulation::Initialization::Id distance = std::numeric_limits<Simulation::Initialization::Id>::max();
    for (Simulation::Initialization::Id other : land) distance = std::min(distance, map.GetPlotDistance(plot, other));
    for (Simulation::Initialization::Id other : sea) distance = std::min(distance, map.GetPlotDistance(plot, other));
    return distance;
}

} // namespace GameCore::Map

namespace Simulation::Initialization {

using OceanCandidate = GameCore::Map::StartPositioner::OceanCandidate;

}

namespace GameCore::Map {

// Linux XP2 RVA 0x2d10b40
Simulation::Initialization::OceanCandidate* Simulation::Initialization::OceanCandidate::MoveBackward(
    OceanCandidate* first, OceanCandidate* last, OceanCandidate* out) {
    return MoveBackwardGeneric(first, last, out);
}

// Linux XP2 RVA 0x2d10b90
Simulation::Initialization::OceanCandidate* Simulation::Initialization::OceanCandidate::UninitializedMove(
    OceanCandidate* first, OceanCandidate* last, OceanCandidate* out) {
    return std::uninitialized_move(first, last, out);
}

// Linux XP2 RVA 0x2d10c20
Simulation::Initialization::OceanCandidate* Simulation::Initialization::OceanCandidate::MoveBackwardGeneric(
    OceanCandidate* first, OceanCandidate* last, OceanCandidate* out) {
    return MoveBackwardChooser(first, last, out);
}

// Linux XP2 RVA 0x2d10c30
Simulation::Initialization::OceanCandidate* Simulation::Initialization::OceanCandidate::MoveBackwardChooser(
    OceanCandidate* first, OceanCandidate* last, OceanCandidate* out) {
    return MoveBackwardImpl(first, last, out);
}

// Linux XP2 RVA 0x2d10c40
Simulation::Initialization::OceanCandidate* Simulation::Initialization::OceanCandidate::MoveBackwardImpl(
    OceanCandidate* first, OceanCandidate* last, OceanCandidate* out) {
    return std::move_backward(first, last, out);
}

// Linux XP2 RVA 0x2d11170
bool StartPositioner::MoreDistant(const OceanCandidate& a, const OceanCandidate& b) {
    return a.distance > b.distance;
}

// Linux XP2 RVA 0x2d0da40
Simulation::Initialization::Id StartPositioner::PlaceOceanStartCivs(bool reduced, Simulation::Initialization::Id count, std::span<const Simulation::Initialization::Id> land) {
    const Simulation::Initialization::Id radius = reduced ? std::max(1, Simulation::Initialization::ocean_radius - 2) : Simulation::Initialization::ocean_radius;
    std::vector<Simulation::Initialization::Id> candidates, eligible, chosen;
    Simulation::Initialization::scan_ocean(*this, radius, [&](Simulation::Initialization::Id plot) { candidates.push_back(plot); });
    // Passes with smaller radii append to the same list, retaining duplicates.
    for (Simulation::Initialization::Id r = radius; r >= 0 && Simulation::Initialization::Id(eligible.size()) < count; --r) {
        for (Simulation::Initialization::Id plot : candidates) {
            if (Simulation::Initialization::clear_ocean(*this, plot, r)) eligible.push_back(plot);
        }
    }
    if (Simulation::Initialization::Id(eligible.size()) >= count) {
        while (Simulation::Initialization::Id(chosen.size()) < count) {
            std::vector<OceanCandidate> ranked;
            for (Simulation::Initialization::Id plot : eligible) ranked.push_back({plot, FindNearestCiv(plot, land, chosen)});
            Simulation::MapGeneration::sort_map_rows(ranked, MoreDistant);
            chosen.push_back(ranked.front().plot);
            // Native copies and restores the full eligible list, including the winner.
        }
    }
    ocean.insert(ocean.end(), chosen.begin(), chosen.end());
    return Simulation::Initialization::Id(chosen.size());
}

// XP2 pending 0x2d0cf00
void StartPositioner::Destruct() {
    /* XP2 assembly
    0x2d0cf00: push   rbx
    0x2d0cf01: mov    rbx,rdi
    0x2d0cf04: lea    rdi,[rbx+0xa0]
    0x2d0cf0b: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2d0cf10: lea    rdi,[rbx+0x70]
    0x2d0cf14: call   1e57530 <eastl::rbtree<int, eastl::pair<int const, GameCore::Map::StartPosInfo>, eastl::less<int>, eastl::allocator, eastl::use_first<eastl::pair<int const, GameCore::Map::StartPosInfo> >, true, true>::~rbtree()@plt>
    0x2d0cf19: lea    rdi,[rbx+0x48]
    0x2d0cf1d: call   1e65260 <eastl::vector<GameCore::Map::StartRegion::Instance, eastl::allocator>::~vector()@plt>
    0x2d0cf22: lea    rdi,[rbx+0x28]
    0x2d0cf26: call   1e65260 <eastl::vector<GameCore::Map::StartRegion::Instance, eastl::allocator>::~vector()@plt>
    0x2d0cf2b: add    rbx,0x8
    0x2d0cf2f: mov    rdi,rbx
    0x2d0cf32: pop    rbx
    0x2d0cf33: jmp    1e2de10 <eastl::vector<GameCore::ContinentStartInfo, eastl::allocator>::~vector()@plt>
    */
    ::xp2::unimplemented(0x2d0cf00);
}

// Linux XP2 RVA 0x2d0f550
Simulation::Initialization::StartPosInfo StartPositioner::GetStartPosInfo(int plot) const {
    const auto& starts = game.starts.positions;
    const auto found = starts.find(plot);
    return found == starts.end() ? StartPosInfo::None() : found->second;
}

// Linux XP2 RVA 0x2d0f5b0
GameCore::Map::StartPosType StartPositioner::GetStartPosType(int plot) const {
    const auto& starts = game.starts.positions;
    const auto found = starts.find(plot);
    return found == starts.end() ? GameCore::Map::StartPosType{}
                                    : static_cast<GameCore::Map::StartPosType>(found->second.type);
}

// XP2 pending 0x2d0f750
bool StartPositioner::RestoreVisualState() {
    /* XP2 assembly
    0x2d0f750: push   rbp
    0x2d0f751: push   r15
    0x2d0f753: push   r14
    0x2d0f755: push   r13
    0x2d0f757: push   r12
    0x2d0f759: push   rbx
    0x2d0f75a: sub    rsp,0x18
    0x2d0f75e: call   1fa47e0 <GameCore::Context::Globals::GetPlayerVisibility()@plt>
    0x2d0f763: mov    rdi,rax
    0x2d0f766: call   1e538a0 <GameCore::Map::Player::Visibility::Manager::AreVisibilityUpdateMessagesDisabled() const@plt>
    0x2d0f76b: test   al,al
    0x2d0f76d: jne    2d0f7ed
    0x2d0f76f: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d0f774: mov    r13,rax
    0x2d0f777: mov    rdi,r13
    0x2d0f77a: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2d0f77f: mov    r14d,eax
    0x2d0f782: test   r14d,r14d
    0x2d0f785: jle    2d0f7ed
    0x2d0f787: xor    ebp,ebp
    0x2d0f789: lea    r15,[rsp+0x8]
    0x2d0f78e: lea    r12,[rsp+0x10]
    0x2d0f793: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d0f7a0: mov    rax,QWORD PTR [r13+0x0]
    0x2d0f7a4: mov    rdi,r13
    0x2d0f7a7: mov    esi,ebp
    0x2d0f7a9: call   QWORD PTR [rax+0x58]
    0x2d0f7ac: mov    rbx,rax
    0x2d0f7af: mov    rdi,rbx
    0x2d0f7b2: call   1fb9658 <GameCore::Map::Plot::Instance::IsStartingPlot() const@plt>
    0x2d0f7b7: test   al,al
    0x2d0f7b9: je     2d0f7e5
    0x2d0f7bb: mov    esi,0x9aeed0e9
    0x2d0f7c0: mov    edx,0xffed77c
    0x2d0f7c5: mov    rdi,r15
    0x2d0f7c8: call   1ee2720 <GameCore::Reporting::Event::Type::Type(unsigned int, unsigned int)@plt>
    0x2d0f7cd: mov    rdi,r12
    0x2d0f7d0: mov    rsi,rbx
    0x2d0f7d3: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d0f7d8: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d0f7dd: mov    rsi,r12
    0x2d0f7e0: call   1ed12f0 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::PlotCoord const&)@plt>
    0x2d0f7e5: add    ebp,0x1
    0x2d0f7e8: cmp    r14d,ebp
    0x2d0f7eb: jne    2d0f7a0
    0x2d0f7ed: mov    al,0x1
    0x2d0f7ef: add    rsp,0x18
    0x2d0f7f3: pop    rbx
    0x2d0f7f4: pop    r12
    0x2d0f7f6: pop    r13
    0x2d0f7f8: pop    r14
    0x2d0f7fa: pop    r15
    0x2d0f7fc: pop    rbp
    0x2d0f7fd: ret
    */
    ::xp2::unimplemented(0x2d0f750);
}

} // namespace GameCore::Map

namespace GameCore::Map::StartRegion {

// XP2 pending 0x2d03de0
void Instance::Destruct() {
    /* XP2 assembly
    0x2d03de0: ret
    */
    ::xp2::unimplemented(0x2d03de0);
}

} // namespace GameCore::Map::StartRegion
