#include "c6/start_regions.hpp"
#include "map_generation_sort.hpp"

#include <algorithm>
#include <cstdlib>
#include <limits>
#include <memory>
#include <stdexcept>

namespace c6::initialization {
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

// Linux XP2 RVA 0x2d03db0
StartRegion::StartRegion()
    : id(-1), landmass(-1), plots(0), continent(-1), fertility(0), divisions(0),
      used(false), north(false), south(false), east(false), west(false) {}

// Linux XP2 RVA 0x2d03df0
void StartRegion::Initialize(Id value, bool) {
    id = landmass = value;
    plots = 0;
    continent = -1;
    fertility = divisions = 0;
    used = north = south = east = west = false;
}

// Linux XP2 RVA 0x2d03e10
void StartRegion::ChangePlotCount(Id change) {
    if (change) plots = add(plots, change);
}

// Linux XP2 RVA 0x2d03e20
Id StartRegion::GetContinentType() const { return continent; }

// Linux XP2 RVA 0x2d03e30
void StartRegion::SetContinentType(Id value) { continent = value; }

// Linux XP2 RVA 0x2ccd6f0
Id StartRegion::GetLandmassID() const { return landmass; }

// Linux XP2 RVA 0x2d13020
void StartRegion::SetLandmassID(Id value) { landmass = value; }

// Linux XP2 RVA 0x2d03e40
std::uint32_t StartRegion::GetFertility() const { return fertility; }

// Linux XP2 RVA 0x2d03e50
void StartRegion::SetFertility(std::uint32_t value) { fertility = value; }

// Linux XP2 RVA 0x2ccd6e0
const terrain::Boundaries& StartRegion::GetBoundaries() const { return bounds; }

// Linux XP2 RVA 0x2d03e60
void StartRegion::SetBoundaries(const terrain::Boundaries& value) { bounds = value; }

// Linux XP2 RVA 0x2d12ef0
void StartRegion::SetUsed(bool value) { used = value; }

// Linux XP2 RVA 0x2d12f90
Id StartRegion::GetNumDivisions() const { return divisions; }

// Linux XP2 RVA 0x2d12f00
void StartRegion::SetNumDivisions(Id value) { divisions = value; }

// Linux XP2 RVA 0x2d13040
void StartRegion::ChangeNumDivisions(Id change) { divisions = add(divisions, change); }

// Linux XP2 RVA 0x2d130a0
void StartRegion::SetChoppedNorthEdge(bool value) { north = value; }

// Linux XP2 RVA 0x2d130b0
void StartRegion::SetChoppedSouthEdge(bool value) { south = value; }

// Linux XP2 RVA 0x2d130c0
void StartRegion::SetChoppedEastEdge(bool value) { east = value; }

// Linux XP2 RVA 0x2d130d0
void StartRegion::SetChoppedWestEdge(bool value) { west = value; }

// Linux XP2 RVA 0x2d13150
bool StartRegion::WasChoppedNorthEdge() const { return north; }

// Linux XP2 RVA 0x2d13160
bool StartRegion::WasChoppedSouthEdge() const { return south; }

// Linux XP2 RVA 0x2d13170
bool StartRegion::WasChoppedEastEdge() const { return east; }

// Linux XP2 RVA 0x2d13180
bool StartRegion::WasChoppedWestEdge() const { return west; }

// Linux XP2 RVA 0x2d0cd10
StartRegions::StartRegions(const terrain::Builder& source)
    : terrain(source), build(source.world.build), yields(build.yields),
      map(yields.map), game(build.game.grants.game) {
    Uninitialize();
}

static void clear_regions(StartRegions& starts) {
    starts.requested = 0;
    starts.areas.clear();
    starts.majors.clear();
    starts.minors.clear();
    starts.game.starts.positions.clear();
    starts.ocean.clear();
}

// Linux XP2 RVA 0x2d0cde0
void StartRegions::Uninitialize() {
    clear_regions(*this);
    // The native reset leaves the tundra modifier and terrain IDs intact.
    const Id modifier = weights.tundra_modifier;
    weights = {};
    weights.tundra_modifier = modifier;
    ice = -1;
    yield_count = 0;
    snow.fill(-1);
}

// Linux XP2 RVA 0x2d0cf40
void StartRegions::Initialize() {
    clear_regions(*this);
    weights = parameters;
    ice = definition(yields.defs.features, 0x5bec0394);
    yield_count = yields.defs.yields.size();
    const auto& types = yields.defs.terrains;
    snow = {definition(types, 0x67ea840f), definition(types, 0xe5031280), definition(types, 0x29b146f4)};
    tundra = {definition(types, 0x48f29eab), definition(types, 0xeb62b0f6), definition(types, 0xdf49ddbd)};
}

// Linux XP2 RVA 0x2ccd690
StartRegions::Regions& StartRegions::GetMajorStartRegions() { return majors; }

// Linux XP2 RVA 0x2ccd6c0
StartRegions::Regions& StartRegions::GetMinorStartRegions() { return minors; }

// Linux XP2 RVA 0x2d0da20
void StartRegions::MarkMajorRegionUsed(Id index) { majors.at(index).SetUsed(true); }

// Linux XP2 RVA 0x2ccd700
Id StartRegions::GetOceanStartTile(Id index) const { return ocean.at(index); }

// Linux XP2 RVA 0x2d0edd0
bool StartRegions::IsTooCloseToRegionEdge(const Plot& plot, Id region, Id distance) const {
    if (region < 0 || region > Id(majors.size())) return false;
    const auto& r = majors.at(region);
    const auto& b = r.GetBoundaries();
    // XP2 calls GetY for both east and west too.
    const Id y = plot.GetY();
    return (r.WasChoppedNorthEdge() && add(y, distance) > b.north) ||
           (r.WasChoppedSouthEdge() && sub(y, distance) < b.south) ||
           (r.WasChoppedEastEdge() && add(y, distance) > b.east) ||
           (r.WasChoppedWestEdge() && sub(y, distance) < b.west);
}

// Linux XP2 RVA 0x2d0eee0
Id StartRegions::GetRegionEdgePenalty(const Plot& plot, Id region) const {
    if (region < 0 || region > Id(majors.size())) return 0;
    const auto& b = majors.at(region).GetBoundaries();
    const Id x = add(b.east, b.west) / 2, y = add(b.north, b.south) / 2;
    if (y == b.north || x == b.east) return 100;
    const Id dy = mul(10, sub(plot.GetY(), y)) / sub(b.north, y);
    const Id dx = mul(10, sub(plot.GetX(), x)) / sub(b.east, x);
    return add(std::abs(dy), std::abs(dx));
}

// Linux XP2 RVA 0x2d0f040
Id StartRegions::GetTooCloseFertilityPenalty(const Plot& plot, Id region) const {
    Id zone = exclusion_zone, maximum = 0;
    for (const auto& start : StartPositions{game}.GetStartPositions()) {
        const Id distance = map.GetPlotDistance(start.first, plot.GetIndex(map));
        // This reduction happens again for each successive plot in tree order.
        if (region < 0 || region > Id(majors.size())) zone /= 2;
        if (distance == add(zone, 2)) maximum = std::max(maximum, 25);
        else if (distance == add(zone, 1)) maximum = std::max(maximum, 50);
        else if (distance == zone) maximum = std::max(maximum, 75);
        else if (distance < zone) return 100;
    }
    return maximum;
}

static Id strategic_bonus(const StartRegions& starts, const plot_yield::Resource& resource) {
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

// Linux XP2 RVA 0x2d0e240
Id StartRegions::GetPlotFertility(const Plot& plot, Id region, bool penalize) const {
    if (IsTooCloseToRegionEdge(plot, region, major_distance / 3)) return 0;
    Id penalty = 0;
    if (penalize) {
        penalty = GetRegionEdgePenalty(plot, region);
        penalty = add(penalty, GetTooCloseFertilityPenalty(plot, region));
    }
    const auto& p = yields.plots.at(plot.index);
    const auto& tile = build.tiles.at(plot.index);
    if (std::ranges::find(snow, p.terrain) != snow.end()) return std::max(0, weights.snow_ice);
    if (tile.mountain) return 0;
    Id total = 0;
    if (tile.resource_count > 0) {
        const auto& resource = yields.defs.resources.at(p.resource);
        switch (resource.class_hash) {
        case 0xc163880a: total = add(weights.strategic, strategic_bonus(*this, resource)); break;
        case 0xa9f06a65: total = weights.luxury; break;
        case 0xa3fcd07b: total = weights.bonus; break;
        }
    }
    if (std::ranges::find(tundra, p.terrain) != tundra.end()) total = add(total, weights.tundra_modifier);
    if (tile.coastal_land) total = add(total, weights.coast);
    if (!fresh_water) throw std::logic_error("start fertility requires a fresh water query");
    if (fresh_water(plot)) total = add(total, weights.fresh_water);
    bool wonder = false;
    for (Id d = 0; d < 6; ++d) {
        const auto* other = map.GetAdjacentPlot(plot.GetLocation(), d);
        if (!other) continue;
        const auto& neighbor = yields.plots.at(other->index);
        if (neighbor.feature == ice) return std::max(0, weights.snow_ice);
        if (neighbor.feature != -1 && neighbor.IsNaturalWonder(yields.defs)) wonder = true;
        if (build.tiles.at(other->index).mountain) total = add(total, weights.mountain_adjacent);
    }
    if (wonder) total = add(total, weights.wonder_adjacent);
    if (p.river) total = add(total, weights.river);
    for (std::uint32_t i = 0; i < yield_count; ++i) {
        const Id value = yields.GetYield(plot, Id(i), -1, true);
        total = add(total, mul(value, Id(i) == yields.defs.types.gold ? 1 : weights.gold_exchange));
    }
    if (penalty > 0) total = mul(total, sub(100, penalty)) / 100;
    return std::max(0, total);
}

// Linux XP2 RVA 0x2d12d00
bool StartRegions::SameArea(const ContinentStartInfo& area, Id landmass, Id continent) {
    return area.landmass == landmass && area.continent == continent;
}

// Linux XP2 RVA 0x2d0e6d0
void StartRegions::AddAreaInfo(const Plot& plot, std::uint32_t fertility) {
    const Id landmass = build.game.plots.at(plot.index).landmass;
    const Id continent = yields.plots.at(plot.index).GetContinentType();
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
    it->plots = add(it->plots, 1);
    it->fertility += fertility;
    auto& b = it->bounds;
    // Only one edge can change per plot, even at a new corner.
    if (x < b.west) b.west = x;
    else if (x > b.east) b.east = x;
    else if (y < b.south) b.south = y;
    else if (y > b.north) b.north = y;
}

// Linux XP2 RVA 0x2d113b0
bool StartRegions::MatchesContinent(const terrain::Continent& row, Id continent) {
    return row.GetContinentType() == continent;
}

// Linux XP2 RVA 0x2d11850
bool StartRegions::MoreFertileArea(const ContinentStartInfo& a, const ContinentStartInfo& b) {
    return a.fertility > b.fertility;
}

// Linux XP2 RVA 0x2d0d1d0
void StartRegions::ComputeTileFertilityValues() {
    for (Id i = 0; i < Id(map.GetPlotCount()); ++i) {
        const auto& plot = *map.GetPlot(i);
        const Id continent = yields.plots.at(i).GetContinentType();
        if (continent == -1) continue;
        const auto fertility = GetPlotFertility(plot, -1, false);
        // XP2 copies the vector per plot. Only AddAreaInfo persists.
        auto continents = terrain.continents;
        auto match = std::ranges::find_if(continents, [&](const auto& row) {
            return MatchesContinent(row, continent);
        });
        if (match == continents.end()) throw std::logic_error("start plot requires a stamped continent");
        match->ChangePlotCount(1);
        match->ChangeFertility(fertility);
        AddAreaInfo(plot, fertility);
    }
    map_generation::sort_map_rows(areas, MoreFertileArea);
}

// Linux XP2 RVA 0x2d0d310
Id StartRegions::FindLargestLandmass() const {
    Id id = -1, largest = 0;
    for (const auto& land : landmasses) {
        if (!land.water && land.plots > largest) {
            id = land.id;
            largest = land.plots;
        }
    }
    return id;
}

// Linux XP2 RVA 0x2d0d3e0
void StartRegions::CreateMajorRegions(std::uint32_t major_min, std::uint32_t minor_min, Id landmass) {
    for (const auto& area : areas) {
        if (area.fertility < minor_min) continue;
        const bool major = area.fertility >= major_min && (landmass == -1 || area.landmass == landmass);
        StartRegion region;
        region.ChangePlotCount(area.plots);
        region.SetContinentType(area.continent);
        region.SetLandmassID(area.landmass);
        region.SetFertility(area.fertility);
        region.SetBoundaries(area.bounds);
        (major ? majors : minors).push_back(region);
    }
}

// Linux XP2 RVA 0x2d0e110
std::uint32_t StartRegions::GetTotalMapFertility() const {
    std::uint32_t total = 0;
    for (const auto& area : areas) total += area.fertility;
    return total;
}

// Linux XP2 RVA 0x2d0e160
std::uint32_t StartRegions::GetTotalMajorRegionFertility() const {
    std::uint32_t total = 0;
    for (const auto& region : majors) total += region.GetFertility();
    return total;
}

// Linux XP2 RVA 0x2d0e1b0
Id StartRegions::GetNumDivisionsPlanned(bool major) const {
    Id total = 0;
    for (const auto& region : major ? majors : minors) total = add(total, region.GetNumDivisions());
    return total;
}

// Linux XP2 RVA 0x2d12040
bool StartRegions::MajorDivisionPriority(const StartRegion& a, const StartRegion& b) {
    return a.GetFertility() / (a.GetNumDivisions() + 1u) >
           b.GetFertility() / (b.GetNumDivisions() + 1u);
}

// Linux XP2 RVA 0x2d12940
bool StartRegions::MinorDivisionPriority(const StartRegion& a, const StartRegion& b) {
    return a.GetFertility() / (a.GetNumDivisions() + 1u) >
           b.GetFertility() / (b.GetNumDivisions() + 1u);
}

// Linux XP2 RVA 0x2d0d540
void StartRegions::ComputeNumMajorDivisionsNeeded(Id count) {
    while (!majors.empty() && GetNumDivisionsPlanned(true) < count) {
        map_generation::sort_map_rows(majors, MajorDivisionPriority);
        majors.front().ChangeNumDivisions(1);
    }
}

// Linux XP2 RVA 0x2d0d900
void StartRegions::ComputeNumMinorDivisionsNeeded(Id count) {
    while (!minors.empty() && GetNumDivisionsPlanned(false) < count) {
        map_generation::sort_map_rows(minors, MinorDivisionPriority);
        minors.front().ChangeNumDivisions(1);
    }
}

// Linux XP2 RVA 0x2d0ecd0
Id StartRegions::ComputeRowFertility(Id continent, std::uint32_t landmass,
                                      Id west, Id east, Id south, Id north) const {
    south = std::max(0, south);
    north = std::min(north, map.GetGridHeight() - 1);
    Id total = 0;
    for (Id y = south; y <= north; ++y) {
        for (auto x = std::int64_t(west); x <= east; ++x) {
            const auto* plot = map.GetPlot(Id(x), y);
            if (plot && yields.plots.at(plot->index).GetContinentType() == continent &&
                std::uint32_t(build.game.plots.at(plot->index).landmass) == landmass) {
                total = add(total, GetPlotFertility(*plot, -1, false));
            }
        }
    }
    return total;
}

// Linux XP2 RVA 0x2d0ea50
void StartRegions::ChopIntoTwoRegions(bool horizontal, StartRegion& first, StartRegion& second,
                                       Id percent) const {
    second.SetContinentType(first.GetContinentType());
    second.SetLandmassID(first.GetLandmassID());
    const Id target = Id((first.GetFertility() * std::uint32_t(percent)) / 100u);
    auto a = first.GetBoundaries(), b = first.GetBoundaries();
    Id cursor = horizontal ? a.south : a.west;
    const Id limit = horizontal ? a.north : a.east;
    Id score = 0;
    while (score < target && cursor < limit) {
        const Id row = ComputeRowFertility(first.GetContinentType(), first.GetLandmassID(),
            horizontal ? a.west : cursor, horizontal ? a.east : cursor,
            horizontal ? cursor : a.south, horizontal ? cursor : a.north);
        score = add(score, row);
        ++cursor;
    }
    if (horizontal) {
        a.north = sub(cursor, 1);
        first.SetBoundaries(a);
        first.SetChoppedNorthEdge(true);
        b.south = cursor;
        second.SetBoundaries(b);
        second.SetChoppedSouthEdge(true);
    } else {
        a.east = sub(cursor, 1);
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
void StartRegions::ChopIntoThreeRegions(bool horizontal, StartRegion& first, StartRegion& second,
                                         StartRegion& third) const {
    ChopIntoTwoRegions(horizontal, first, second, 33);
    ChopIntoTwoRegions(horizontal, second, third, 50);
}

// Linux XP2 RVA 0x2d0e830
void StartRegions::SubdivideRegion(StartRegion& region, bool major) {
    const Id count = region.GetNumDivisions();
    if (count <= 1) {
        (major ? majors : minors).push_back(region);
        return;
    }
    const auto& b = region.GetBoundaries();
    const bool horizontal = sub(b.north, b.south) >= sub(b.east, b.west);
    // Each jump-table arm selects two or three children and a fixed
    // division count per child. Counts above 24 have no output arm.
    Id children, divisions;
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
    StartRegion second, third;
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
void StartRegions::DivideContinentIntoRegions(StartRegion& region, bool major) {
    SubdivideRegion(region, major);
}

// Linux XP2 RVA 0x2d0d5c0
void StartRegions::DivideMajorRegions() {
    auto input = majors;
    majors.clear();
    for (auto& region : input) DivideContinentIntoRegions(region, true);
}

// Linux XP2 RVA 0x2d0d980
void StartRegions::DivideMinorRegions() {
    auto input = minors;
    minors.clear();
    for (auto& region : input) DivideContinentIntoRegions(region, false);
}

// Linux XP2 RVA 0x2d0d750
void StartRegions::RecomputeRegionFertility() {
    for (auto& region : minors) {
        std::uint32_t fertility = 0;
        const auto& b = region.GetBoundaries();
        for (Id i = 0; i < Id(map.GetPlotCount()); ++i) {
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
bool StartRegions::MoreFertileMajor(const StartRegion& a, const StartRegion& b) {
    return a.GetFertility() > b.GetFertility();
}

// Linux XP2 RVA 0x2d10660
bool StartRegions::MoreFertileMinor(const StartRegion& a, const StartRegion& b) {
    return a.GetFertility() > b.GetFertility();
}

// Linux XP2 RVA 0x2d0d140
void StartRegions::DivideMapIntoMajorRegions(Id count, std::uint32_t major_min, std::uint32_t minor_min,
                                              bool largest_only) {
    Initialize();
    ComputeTileFertilityValues();
    CreateMajorRegions(major_min, minor_min, largest_only ? FindLargestLandmass() : -1);
    requested = count;
    ComputeNumMajorDivisionsNeeded(count);
    DivideMajorRegions();
    map_generation::sort_map_rows(majors, MoreFertileMajor);
}

// Linux XP2 RVA 0x2d0d660
void StartRegions::DivideMapIntoMinorRegions(Id count) {
    for (auto region : majors) {
        region.SetUsed(false);
        region.SetNumDivisions(0);
        minors.push_back(region);
    }
    RecomputeRegionFertility();
    ComputeNumMinorDivisionsNeeded(count);
    DivideMinorRegions();
    map_generation::sort_map_rows(minors, MoreFertileMinor);
}

namespace {

constexpr Id ocean_radius = 3;

bool open_ocean(const plot_yield::Plot& plot) {
    return plot.terrain == 16 && plot.feature == -1;
}

template<class Visit>
void scan_ocean(const StartRegions& starts, Id radius, Visit visit) {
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

bool clear_ocean(const StartRegions& starts, Id candidate, Id radius) {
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

// Linux XP2 RVA 0x2d0e020
Id StartRegions::GetTotalOceanStartCandidates(bool reduced) const {
    const Id radius = reduced ? std::max(1, ocean_radius - 1) : ocean_radius;
    Id count = 0;
    scan_ocean(*this, radius, [&](Id) { ++count; });
    return count;
}

// Linux XP2 RVA 0x2d0def0
Id StartRegions::FindNearestCiv(Id plot, std::span<const Id> land, std::span<const Id> sea) const {
    Id distance = std::numeric_limits<Id>::max();
    for (Id other : land) distance = std::min(distance, map.GetPlotDistance(plot, other));
    for (Id other : sea) distance = std::min(distance, map.GetPlotDistance(plot, other));
    return distance;
}

using OceanCandidate = StartRegions::OceanCandidate;

// Linux XP2 RVA 0x2d10b40
OceanCandidate* OceanCandidate::MoveBackward(
    OceanCandidate* first, OceanCandidate* last, OceanCandidate* out) {
    return MoveBackwardGeneric(first, last, out);
}

// Linux XP2 RVA 0x2d10b90
OceanCandidate* OceanCandidate::UninitializedMove(
    OceanCandidate* first, OceanCandidate* last, OceanCandidate* out) {
    return std::uninitialized_move(first, last, out);
}

// Linux XP2 RVA 0x2d10c20
OceanCandidate* OceanCandidate::MoveBackwardGeneric(
    OceanCandidate* first, OceanCandidate* last, OceanCandidate* out) {
    return MoveBackwardChooser(first, last, out);
}

// Linux XP2 RVA 0x2d10c30
OceanCandidate* OceanCandidate::MoveBackwardChooser(
    OceanCandidate* first, OceanCandidate* last, OceanCandidate* out) {
    return MoveBackwardImpl(first, last, out);
}

// Linux XP2 RVA 0x2d10c40
OceanCandidate* OceanCandidate::MoveBackwardImpl(
    OceanCandidate* first, OceanCandidate* last, OceanCandidate* out) {
    return std::move_backward(first, last, out);
}

// Linux XP2 RVA 0x2d11170
bool StartRegions::MoreDistant(const OceanCandidate& a, const OceanCandidate& b) {
    return a.distance > b.distance;
}

// Linux XP2 RVA 0x2d0da40
Id StartRegions::PlaceOceanStartCivs(bool reduced, Id count, std::span<const Id> land) {
    const Id radius = reduced ? std::max(1, ocean_radius - 2) : ocean_radius;
    std::vector<Id> candidates, eligible, chosen;
    scan_ocean(*this, radius, [&](Id plot) { candidates.push_back(plot); });
    // Passes with smaller radii append to the same list, retaining duplicates.
    for (Id r = radius; r >= 0 && Id(eligible.size()) < count; --r) {
        for (Id plot : candidates) {
            if (clear_ocean(*this, plot, r)) eligible.push_back(plot);
        }
    }
    if (Id(eligible.size()) >= count) {
        while (Id(chosen.size()) < count) {
            std::vector<OceanCandidate> ranked;
            for (Id plot : eligible) ranked.push_back({plot, FindNearestCiv(plot, land, chosen)});
            map_generation::sort_map_rows(ranked, MoreDistant);
            chosen.push_back(ranked.front().plot);
            // Native copies and restores the full eligible list, including the winner.
        }
    }
    ocean.insert(ocean.end(), chosen.begin(), chosen.end());
    return Id(chosen.size());
}

} // namespace c6::initialization

#if 0 // XP2 scaffold
// GameCore::Map::StartPositioner
// XP2 pending 0x2d0cf00
c6::initialization::StartRegions::~StartRegions() {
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
    throw "TODO: reconstruct 0x2d0cf00";
}
// XP2 pending 0x2d0f550
GameCore::Map::StartPosInfo c6::initialization::StartRegions::GetStartPosInfo(int iPlot) const {
    /* XP2 assembly
    0x2d0f550: push   rbx
    0x2d0f551: sub    rsp,0x20
    0x2d0f555: mov    rbx,rdi
    0x2d0f558: mov    DWORD PTR [rsp+0xc],esi
    0x2d0f55c: add    rbx,0x70
    0x2d0f560: lea    rsi,[rsp+0xc]
    0x2d0f565: mov    rdi,rbx
    0x2d0f568: call   1e80120 <eastl::rbtree<int, eastl::pair<int const, GameCore::Map::StartPosInfo>, eastl::less<int>, eastl::allocator, eastl::use_first<eastl::pair<int const, GameCore::Map::StartPosInfo> >, true, true>::find(int const&) const@plt>
    0x2d0f56d: mov    QWORD PTR [rsp+0x10],rax
    0x2d0f572: mov    rdi,rbx
    0x2d0f575: call   1e97ab0 <eastl::rbtree<int, eastl::pair<int const, GameCore::Map::StartPosInfo>, eastl::less<int>, eastl::allocator, eastl::use_first<eastl::pair<int const, GameCore::Map::StartPosInfo> >, true, true>::end() const@plt>
    0x2d0f57a: mov    QWORD PTR [rsp+0x18],rax
    0x2d0f57f: lea    rdi,[rsp+0x10]
    0x2d0f584: lea    rsi,[rsp+0x18]
    0x2d0f589: call   1f0dc80 <bool eastl::operator!=<eastl::pair<int const, GameCore::Map::StartPosInfo>, eastl::pair<int const, GameCore::Map::StartPosInfo> const*, eastl::pair<int const, GameCore::Map::StartPosInfo> const&>(eastl::rbtree_iterator<eastl::pair<int const, GameCore::Map::StartPosInfo>, eastl::pair<int const, GameCore::Map::StartPosInfo> const*, eastl::pair<int const, GameCore::Map::StartPosInfo> const&> const&, eastl::rbtree_iterator<eastl::pair<int const, GameCore::Map::StartPosInfo>, eastl::pair<int const, GameCore::Map::StartPosInfo> const*, eastl::pair<int const, GameCore::Map::StartPosInfo> const&> const&)@plt>
    0x2d0f58e: test   al,al
    0x2d0f590: je     2d0f5a2
    0x2d0f592: lea    rdi,[rsp+0x10]
    0x2d0f597: call   1f32050 <eastl::rbtree_iterator<eastl::pair<int const, GameCore::Map::StartPosInfo>, eastl::pair<int const, GameCore::Map::StartPosInfo> const*, eastl::pair<int const, GameCore::Map::StartPosInfo> const&>::operator->() const@plt>
    0x2d0f59c: mov    rax,QWORD PTR [rax+0x4]
    0x2d0f5a0: jmp    2d0f5a7
    0x2d0f5a2: call   1fac340 <GameCore::Map::StartPosInfo::None()@plt>
    0x2d0f5a7: add    rsp,0x20
    0x2d0f5ab: pop    rbx
    0x2d0f5ac: ret
    */
    throw "TODO: reconstruct 0x2d0f550";
}
// XP2 pending 0x2d0f5b0
GameCore::Map::StartPosType c6::initialization::StartRegions::GetStartPosType(int iPlot) const {
    /* XP2 assembly
    0x2d0f5b0: push   rbx
    0x2d0f5b1: sub    rsp,0x20
    0x2d0f5b5: mov    rbx,rdi
    0x2d0f5b8: mov    DWORD PTR [rsp+0xc],esi
    0x2d0f5bc: add    rbx,0x70
    0x2d0f5c0: lea    rsi,[rsp+0xc]
    0x2d0f5c5: mov    rdi,rbx
    0x2d0f5c8: call   1e80120 <eastl::rbtree<int, eastl::pair<int const, GameCore::Map::StartPosInfo>, eastl::less<int>, eastl::allocator, eastl::use_first<eastl::pair<int const, GameCore::Map::StartPosInfo> >, true, true>::find(int const&) const@plt>
    0x2d0f5cd: mov    QWORD PTR [rsp+0x10],rax
    0x2d0f5d2: mov    rdi,rbx
    0x2d0f5d5: call   1e97ab0 <eastl::rbtree<int, eastl::pair<int const, GameCore::Map::StartPosInfo>, eastl::less<int>, eastl::allocator, eastl::use_first<eastl::pair<int const, GameCore::Map::StartPosInfo> >, true, true>::end() const@plt>
    0x2d0f5da: mov    QWORD PTR [rsp+0x18],rax
    0x2d0f5df: lea    rdi,[rsp+0x10]
    0x2d0f5e4: lea    rsi,[rsp+0x18]
    0x2d0f5e9: call   1f0dc80 <bool eastl::operator!=<eastl::pair<int const, GameCore::Map::StartPosInfo>, eastl::pair<int const, GameCore::Map::StartPosInfo> const*, eastl::pair<int const, GameCore::Map::StartPosInfo> const&>(eastl::rbtree_iterator<eastl::pair<int const, GameCore::Map::StartPosInfo>, eastl::pair<int const, GameCore::Map::StartPosInfo> const*, eastl::pair<int const, GameCore::Map::StartPosInfo> const&> const&, eastl::rbtree_iterator<eastl::pair<int const, GameCore::Map::StartPosInfo>, eastl::pair<int const, GameCore::Map::StartPosInfo> const*, eastl::pair<int const, GameCore::Map::StartPosInfo> const&> const&)@plt>
    0x2d0f5ee: mov    ecx,eax
    0x2d0f5f0: xor    eax,eax
    0x2d0f5f2: test   cl,cl
    0x2d0f5f4: je     2d0f603
    0x2d0f5f6: lea    rdi,[rsp+0x10]
    0x2d0f5fb: call   1f32050 <eastl::rbtree_iterator<eastl::pair<int const, GameCore::Map::StartPosInfo>, eastl::pair<int const, GameCore::Map::StartPosInfo> const*, eastl::pair<int const, GameCore::Map::StartPosInfo> const&>::operator->() const@plt>
    0x2d0f600: mov    eax,DWORD PTR [rax+0x4]
    0x2d0f603: add    rsp,0x20
    0x2d0f607: pop    rbx
    0x2d0f608: ret
    */
    throw "TODO: reconstruct 0x2d0f5b0";
}
// XP2 pending 0x2d0f750
bool c6::initialization::StartRegions::RestoreVisualState() {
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
    throw "TODO: reconstruct 0x2d0f750";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::StartRegion::Instance
// XP2 pending 0x2d03de0
c6::initialization::StartRegion::~StartRegion() {
    /* XP2 assembly
    0x2d03de0: ret
    */
    throw "TODO: reconstruct 0x2d03de0";
}
#endif // XP2 scaffold
