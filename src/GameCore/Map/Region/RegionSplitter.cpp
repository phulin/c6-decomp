#include "GameCore/Map/Region/RegionSplitter.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <stdexcept>
#include <tuple>

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d02970
void Chokepoint::Reset() { Uninitialize(); }

} // namespace GameCore::Map::Region

namespace Simulation::Regions {

namespace {

template<class T>
bool contains(const std::vector<T>& values, T value) {
    return std::ranges::find(values, value) != values.end();
}

PlotCoord axial(PlotCoord p) { return {Hexspace::PlotXToX(p), p.y}; }

} // namespace

}

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d02980
Instance::Instance() { links.reserve(4); }

// Linux XP2 RVA 0x2d029f0
void Instance::Initialize(Simulation::Regions::Id value) { id = value; }

// Linux XP2 RVA 0x2d02a00
void Instance::Uninitialize() {}

// Linux XP2 RVA 0x2002a60
Simulation::Regions::Id Instance::GetID() const { return id; }

// Linux XP2 RVA 0x2127a70
Simulation::Regions::Id Instance::GetArea() const { return area; }

// Linux XP2 RVA 0x2127a80
Simulation::Regions::Int Instance::GetPlotCount() const { return plots; }

// Linux XP2 RVA 0x2d02a10
void Instance::ChangePlotCount(Simulation::Regions::Int delta) { plots = Simulation::Regions::Int(Simulation::Regions::Id(plots) + Simulation::Regions::Id(delta)); }

// Linux XP2 RVA 0x2d02a20
void Instance::SetArea(Simulation::Regions::Id value) { area = value; }

// Linux XP2 RVA 0x2d02a30
bool Instance::IsChokepoint(const Container& container, Simulation::PlotCoord p) const {
    for (Simulation::Regions::Id link : links)
        if (container.GetChokepoint(link)->Contains(p)) return true;
    return false;
}

// Linux XP2 RVA 0x2d02aa0
void Instance::JoinTo(Simulation::Regions::Id point) {
    if (!Simulation::Regions::contains(links, point)) links.push_back(point);
}

// Linux XP2 RVA 0x2d02b00
void Instance::BreakLinkTo(Simulation::Regions::Id point) { std::erase(links, point); }

// Linux XP2 RVA 0x2d02b60
Simulation::Regions::Id Instance::GetLink(Simulation::Regions::Id index) const { return links.at(index); }

} // namespace GameCore::Map::Region

namespace Simulation::Regions {

// Linux XP2 RVA 0x21679b0
void RoundArray(std::span<Cube> output, std::span<const Cube> input) {
    if (output.size() < input.size()) throw std::invalid_argument("Short cube output");
    for (std::size_t i = 0; i < input.size(); ++i) {
        Cube rounded;
        for (int j = 0; j < 3; ++j) {
            float v = input[i][j];
            rounded[j] = v < 0 ? std::ceil(v - 0.5f) : std::floor(v + 0.5f);
        }
        float sum = rounded[0] + rounded[1] + rounded[2];
        if (sum != 0) {
            Cube error;
            for (int j = 0; j < 3; ++j)
                error[j] = sum > 0 ? input[i][j] - rounded[j] : rounded[j] - input[i][j];
            // First minimum wins, including a tie at a shared hex edge.
            int j = std::min_element(error.begin(), error.end()) - error.begin();
            rounded[j] = -(rounded[(j + 1) % 3] + rounded[(j + 2) % 3]);
        }
        output[i] = rounded;
    }
}

// Linux XP2 RVA 0x2cfc3e0
Cube Round(const Cube& value) {
    Cube result;
    RoundArray({&result, 1}, {&value, 1});
    return result;
}

}

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d02b70
Chokepoint::Chokepoint() = default;

// Linux XP2 RVA 0x2d02c00
void Chokepoint::Initialize(Simulation::Regions::Id value, Simulation::PlotCoord start, Simulation::PlotCoord end) {
    initialized = true;
    id = value;
    endpoints = {start, end};
    auto a = Simulation::Regions::axial(start), b = Simulation::Regions::axial(end);
    if (std::tie(a.x, a.y) > std::tie(b.x, b.y)) std::swap(a, b);
    auto d = b - a;
    Simulation::Regions::Int steps = Simulation::Hexspace::Distance(d.x, d.y);
    if (!steps) return;
    const float dx = float(d.x) / steps, dy = float(d.y) / steps;
    float x = a.x, y = a.y;
    for (Simulation::Regions::Int i = 0; i < steps; ++i) {
        x += dx;
        y += dy;
        auto p = Simulation::Regions::Round({x, y, -x - y});
        Simulation::PlotCoord tile{Simulation::Hexspace::XToPlotX(Simulation::Regions::Int(p[0]), Simulation::Regions::Int(p[1])), Simulation::Regions::Int(p[1])};
        if (tile != start && tile != end && !Simulation::Regions::contains(points, tile)) points.push_back(tile);
    }
}

// Linux XP2 RVA 0x2d02e90
void Chokepoint::Uninitialize() {
    initialized = false;
    id = Simulation::Regions::none;
    endpoints.clear();
    regions.clear();
    points.clear();
}

// Linux XP2 RVA 0x2d02ec0
void Chokepoint::SetID(Simulation::Regions::Id value) { id = value; }

// Linux XP2 RVA 0x2d063d0
Simulation::Regions::Id Chokepoint::GetID() const { return id; }

// Linux XP2 RVA 0x2d071d0
const Simulation::PlotCoord& Chokepoint::GetStart() const { return endpoints.at(0); }

// Linux XP2 RVA 0x2d071e0
const Simulation::PlotCoord& Chokepoint::GetEnd() const { return endpoints.at(1); }

// Linux XP2 RVA 0x2127eb0
Simulation::Regions::Id Chokepoint::GetFront() const { return regions.at(0); }

// Linux XP2 RVA 0x2127ec0
Simulation::Regions::Id Chokepoint::GetBack() const { return regions.at(1); }

// Linux XP2 RVA 0x2d06460
Simulation::Regions::Id Chokepoint::NumRegions() const { return regions.size(); }

// Linux XP2 RVA 0x2d03030
bool Chokepoint::Contains(Simulation::PlotCoord p) const { return Simulation::Regions::contains(points, p); }

// Linux XP2 RVA 0x2d02ed0
bool Chokepoint::JoinRegion(Simulation::Regions::Id region) {
    if (regions.size() == 2) return false;
    if (!Simulation::Regions::contains(regions, region)) regions.push_back(region);
    return true;
}

// Linux XP2 RVA 0x2d098b0
Container::Container(const GameCore::Map::IInstance& map) : map(map) { Initialize(); }

// Linux XP2 RVA 0x2d09910
void Container::Initialize() { instances.entries.reserve(16); }

// Linux XP2 RVA 0x2d09940
void Container::Uninitialize() {
    for (auto& region : instances.entries)
        if (region) region->Uninitialize();
    for (auto& point : chokepoints.entries)
        if (point) point->Uninitialize();
    Clear();
}

// Linux XP2 RVA 0x2d09a30
void Container::Clear() {
    instances.clear();
    chokepoints.clear();
}

// Linux XP2 RVA 0x2127a20
Simulation::Regions::Id Container::GetCount() const { return instances.entries.size() - instances.free.size(); }

// Linux XP2 RVA 0x2d09a50
Simulation::Regions::Int Container::GetCountOfSize(Simulation::Regions::Int minimum, bool) const {
    Simulation::Regions::Int count = 0;
    for (auto& region : instances.entries)
        if (region && region->GetPlotCount() >= minimum) ++count;
    return count;
}

// Linux XP2 RVA 0x2d09b10
const Instance* Container::Get(Simulation::Regions::Int id) const { return instances.find(id); }

// Linux XP2 RVA 0x2d09b20
Instance* Container::Get(Simulation::Regions::Int id) { return instances.find(id); }

// Linux XP2 RVA 0x2d09b30
Instance* Container::Add() {
    auto [region, id] = instances.add();
    region->id = id;
    return region;
}

// Linux XP2 RVA 0x2d09b60
void Container::Remove(Simulation::Regions::Int id) { instances.remove(id); }

// Linux XP2 RVA 0x2d09b70
const Chokepoint* Container::GetChokepoint(Simulation::Regions::Int id) const { return chokepoints.find(id); }

// Linux XP2 RVA 0x2d09b80
Chokepoint* Container::GetChokepoint(Simulation::Regions::Int id) { return chokepoints.find(id); }

// Linux XP2 RVA 0x2d09b90
Chokepoint* Container::AddChokepoint() {
    auto [point, id] = chokepoints.add();
    point->SetID(id);
    return point;
}

// Linux XP2 RVA 0x2d09bc0
void Container::RemoveChokepoint(Simulation::Regions::Int id) { chokepoints.remove(id); }

// Linux XP2 RVA 0x2d06410
const Simulation::Regions::Slots<Chokepoint>& Container::GetChokepoints() const { return chokepoints; }

// Linux XP2 RVA 0x2d07180
Simulation::Regions::Slots<Chokepoint>& Container::EditChokepoints() { return chokepoints; }

} // namespace GameCore::Map::Region

namespace GameCore::Map {

// Linux XP2 RVA 0x2cf55b0
void MapAnalysis::Initialize() { initialized = true; }

// Linux XP2 RVA 0x2cf55c0
void MapAnalysis::Uninitialize() {
    initialized = false;
    verts.clear();
    regions.clear();
    points.clear();
    lines.clear();
    chains.clear();
    graph.clear();
}

// Linux XP2 RVA 0x2d07170
const std::vector<Simulation::PlotCoord>& MapAnalysis::GetChokePoints() const { return points; }

// Linux XP2 RVA 0x2d063a0
const std::vector<MapAnalysis::Line>& MapAnalysis::GetChokePointLines() const { return lines; }

} // namespace GameCore::Map

namespace Simulation::Regions {

namespace {
Int projected(PlotCoord p) { return Int(2u * Id(p.x) + Id(p.y)); }
}

}

namespace GameCore::Map {

// Linux XP2 RVA 0x2cf0810
Simulation::Regions::Int MapAnalysis::orientation(Simulation::PlotCoord a, Simulation::PlotCoord b, Simulation::PlotCoord c) {
    Simulation::Regions::Id x = Simulation::Regions::Id(Simulation::Regions::projected(b)) - Simulation::Regions::Id(Simulation::Regions::projected(a));
    Simulation::Regions::Id y = Simulation::Regions::Id(b.y) - Simulation::Regions::Id(a.y);
    Simulation::Regions::Int cross = Simulation::Regions::Int(x * (Simulation::Regions::Id(c.y) - Simulation::Regions::Id(b.y)) - y * (Simulation::Regions::Id(Simulation::Regions::projected(c)) - Simulation::Regions::Id(Simulation::Regions::projected(b))));
    return cross == 0 ? 0 : cross < 0 ? 1 : 2;
}

// Linux XP2 RVA 0x2cf1230
bool MapAnalysis::onSegment(Simulation::PlotCoord p, Simulation::PlotCoord a, Simulation::PlotCoord b) {
    if (p == a || p == b) return false;
    return Simulation::Regions::projected(p) <= std::max(Simulation::Regions::projected(a), Simulation::Regions::projected(b)) &&
           Simulation::Regions::projected(p) >= std::min(Simulation::Regions::projected(a), Simulation::Regions::projected(b)) &&
           p.y <= std::max(a.y, b.y) && p.y >= std::min(a.y, b.y);
}

// Linux XP2 RVA 0x2cf1890
bool MapAnalysis::intersects(Simulation::PlotCoord a, Simulation::PlotCoord b, Simulation::PlotCoord c, Simulation::PlotCoord d) {
    Simulation::Regions::Int u = orientation(a, b, c), v = orientation(a, b, d);
    Simulation::Regions::Int w = orientation(c, d, a), z = orientation(c, d, b);
    if (u != v && w != z && u && v && w && z) return true;
    return (!u && onSegment(c, a, b)) || (!v && onSegment(d, a, b)) ||
           (!w && onSegment(a, c, d)) || (!z && onSegment(b, c, d));
}

} // namespace GameCore::Map

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d04550
Builder::Builder(const Simulation::Wonders::World& land)
    : land(land), map(land.builder.yields.map), container(map), owners(map.GetPlotCount()) {}

void Builder::Bind(GameCore::Map::Terrain::Builder& terrain) {
    if (&terrain.land.builder != &land.builder || &terrain.world.build != &land.builder)
        throw std::invalid_argument("region and terrain builders require the same map state");

    terrain.areas.entries.clear();
    for (const auto& area : areas)
        terrain.areas.entries.push_back({area.plots, area.water});
    set_continent_type = [&terrain](const GameCore::Map::IInstance::Plot& plot, Simulation::Regions::Int type) {
        terrain.SetContinentType(plot, type);
    };
    terrain.recalculate_regions = [this] { Recalculate(); };
    terrain.build_continents = [this](Simulation::Regions::Int count, Simulation::Regions::Int minimum, std::span<Simulation::Regions::Int> types) {
        BuildContinents(count, minimum, types);
    };
}

// Linux XP2 RVA 0x2d04580
void Builder::Initialize() {
    initialized = true;
    analysis.Initialize();
    Simulation::Movement::Grid grid{map.GetGridWidth(), map.GetGridHeight(), map.IsWrapX(), map.IsWrapY()};
    if (finder && (finder->GetWidth() != grid.width || finder->GetHeight() != grid.height))
        finder.reset();
    if (finder) {
        finder->SetWrap(grid.wrap_x, grid.wrap_y);
        finder->ForceReset();
    } else {
        finder = std::make_unique<GameCore::Pathfinder::TwoLayer>(grid, GameCore::Pathfinder::TwoLayer::Execution{}, this);
        finder->heuristic = nullptr;
    }
}

// Linux XP2 RVA 0x2d04ce0
void Builder::Uninitialize() {
    finder.reset();
    current = nullptr;
    analysis.Uninitialize();
    initialized = false;
}

// Linux XP2 RVA 0x2d04730
bool Builder::PathDest(Simulation::PlotCoord p) const { return p == finder->path.destination; }

// Linux XP2 RVA 0x2d04770
bool Builder::RegionValid(GameCore::Pathfinder::WorkingNode* parent, GameCore::Pathfinder::WorkingNode& child) {
    auto to = child.location();
    auto index = map.GetPlotIndex(to);
    if (impassable(index) || water(index)) return false;
    if (!parent) return true;
    bool child_marked = Simulation::Regions::contains(analysis.GetChokePoints(), to);
    if (owners.at(index) == current) return false;
    auto from = parent->location();
    bool parent_marked = Simulation::Regions::contains(analysis.GetChokePoints(), from);
    if (!child_marked && !parent_marked) return true;
    auto c = Simulation::Regions::axial(to), d = Simulation::Regions::axial(from);
    for (const auto& point : container.EditChokepoints().entries) {
        if (!point) continue;
        bool child_inside = child_marked && point->Contains(to);
        bool parent_inside = parent_marked && point->Contains(from);
        if (!child_inside && !parent_inside) continue;
        auto a = Simulation::Regions::axial(point->GetStart()), b = Simulation::Regions::axial(point->GetEnd());
        bool crosses = GameCore::Map::MapAnalysis::intersects(a, b, c, d);
        if (child_inside && parent_inside)
            return !crosses || (!GameCore::Map::MapAnalysis::orientation(c, a, b) && !GameCore::Map::MapAnalysis::orientation(d, a, b));
        if (!crosses) continue;
        if (!GameCore::Map::MapAnalysis::orientation(d, a, b)) return false;
        if (point->JoinRegion(current->GetID())) current->JoinTo(point->GetID());
        return !GameCore::Map::MapAnalysis::orientation(c, a, b) && !owners.at(index);
    }
    return true;
}

// Linux XP2 RVA 0x2d04c60
bool Builder::JoinRegion(GameCore::Pathfinder::WorkingNode& node, Simulation::Regions::Int event) {
    if (event == 3) {
        auto i = map.GetPlotIndex(node.location());
        owners.at(i) = current;
        current->ChangePlotCount(1);
        current->SetArea(area(i));
    }
    return true;
}

// Linux XP2 RVA 0x2d04d20
void Builder::Recalculate() {
    // Existing plot views borrow this array across same-size recalculations.
    owners.resize(map.GetPlotCount());
    std::fill(owners.begin(), owners.end(), nullptr);
    container.Clear();
    current = nullptr;
    Calculate();
}

// Linux XP2 RVA 0x2d04d80
void Builder::Calculate() {
    if (analyze_whole_map) analyze_whole_map(analysis);
    else analysis.AnalyzeWholeMap(this);
    for (const auto& line : analysis.GetChokePointLines()) {
        auto* p = container.AddChokepoint();
        p->Initialize(p->GetID(), line.start, line.end);
    }
    const auto grid = finder->path.grid;
    finder->SetWrap(false, false);
    // The shared Instance search retains this builder's delegates for its lifetime.
    for (Simulation::Regions::Int i = 0; i < Simulation::Regions::Int(map.GetPlotCount()); ++i) {
        auto* plot = map.GetPlot(i);
        if (!plot || owners.at(i) || impassable(i) || water(i)) continue;
        auto* region = container.Add();
        region->Initialize(region->GetID());
        owners[i] = current = region;
        finder->GenerateInstancePath(nullptr, plot->location, {-1, -1}, 0, false);
    }
    for (const auto& point : container.GetChokepoints().entries) {
        if (!point || point->NumRegions() != 1) continue;
        for (auto& region : container.instances.entries)
            if (region) region->BreakLinkTo(point->GetID());
    }
    finder->SetWrap(grid.wrap_x, grid.wrap_y);
}

} // namespace GameCore::Map::Region

namespace Simulation::Regions {

namespace {
// Civ6 host HEXVec_i::TRANSLATIONS, in Hexspace direction numbers.
constexpr Int directions[] = {0, 4, 2, 3, 1, 5};

PlotCoord neighbor(PlotCoord h, Int d) {
    return {h.x + Hexspace::Direction::X(d), h.y + Hexspace::Direction::Y(d)};
}

Int type_at(std::span<const Int> types, Id i) {
    if (i >= types.size()) throw std::out_of_range("No continent type for mark");
    return types[i];
}
} // namespace

}

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d064e0
RegionSplitter::RegionSplitter(Builder& b)
    : builder(b), map(b.map) {
    const auto [width, height] = map.GetGridDimensions();
    for (auto* grid : {&marks, &work, &scratch}) {
        grid->Resize({width, height});
        grid->SetWrapX(map.IsWrapX());
    }
    queue.resize(marks.size());
}

// Linux XP2 RVA 0x2d07140
RegionSplitter::~RegionSplitter() = default;

// Linux XP2 RVA 0x2d075e0
RegionSplitter::MarkData::MarkData() : mMark(blank) {}

// Linux XP2 RVA 0x2d090a0
RegionSplitter::MarkData::MarkData(Mark value) : mMark(value) {}

// Linux XP2 RVA 0x2d06b00
Simulation::PlotCoord RegionSplitter::ToHexFromGrid(Simulation::PlotCoord p) const {
    const auto hex = marks.ToHexFromGrid({p.x, p.y});
    return {hex.i, hex.j};
}

Simulation::Regions::Int RegionSplitter::index(Simulation::PlotCoord hex) const {
    const auto pos = marks.ToIndexFromHex({hex.x, hex.y});
    return marks.IsIndexValid(pos) ? map.GetPlotIndex(pos.i, pos.j) : -1;
}

bool RegionSplitter::borders(Simulation::PlotCoord hex, const Grid& grid, Mark mark) const {
    for (Simulation::Regions::Int d : Simulation::Regions::directions) {
        Simulation::Regions::Int i = index(Simulation::Regions::neighbor(hex, d));
        if (i >= 0 && grid[i].mMark == mark) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d08230
Simulation::Regions::Id RegionSplitter::MarkPassableAreaTiles(Simulation::Regions::Id area, Grid& grid, Mark mark) {
    Simulation::Regions::Id count = 0;
    for (Simulation::Regions::Int i = 0; i < Simulation::Regions::Int(map.GetPlotCount()); ++i) {
        if (builder.area(i) != area || builder.water(i) || builder.impassable(i)) continue;
        grid[i] = mark;
        ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2d077a0
Simulation::Regions::Id RegionSplitter::MarkPassableAreaTiles_Padded(Simulation::Regions::Id area, Grid& grid, Mark mark) {
    Simulation::Regions::Id count = 0;
    for (Simulation::Regions::Int i = 0; i < Simulation::Regions::Int(map.GetPlotCount()); ++i) {
        if (builder.area(i) != area) {
            if (builder.water(i)) continue;
            auto hex = ToHexFromGrid(map.GetPlotXY(i));
            Simulation::Regions::Int adjacent = 0;
            for (Simulation::Regions::Int d : {0, 5, 4, 3, 2, 1}) {
                Simulation::Regions::Int j = index(Simulation::Regions::neighbor(hex, d));
                if (j >= 0 && builder.area(j) == area) ++adjacent;
            }
            if (adjacent <= 4) continue;
        }
        grid[i] = mark;
        ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2d090b0
Simulation::Regions::Id RegionSplitter::MarkContinentTiles(Simulation::Regions::Int type, Grid& grid, Mark mark) {
    Simulation::Regions::Id count = 0;
    for (Simulation::Regions::Int i = 0; i < Simulation::Regions::Int(map.GetPlotCount()); ++i) {
        if (builder.continent(i) != type || builder.water(i) || builder.impassable(i)) continue;
        grid[i] = mark;
        ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2d092a0
Simulation::Regions::Id RegionSplitter::MarkContinentListTiles(Grid& grid, Types types) {
    Simulation::Regions::Id count = 0;
    for (Simulation::Regions::Int i = 0; i < Simulation::Regions::Int(map.GetPlotCount()); ++i) {
        Simulation::Regions::Int type = builder.continent(i);
        for (Simulation::Regions::Id j = 0; j < std::min<std::size_t>(253, types.size()); ++j) {
            if (types[j] != type) continue;
            grid[i] = Mark(j);
            ++count;
        }
    }
    return count;
}

// Linux XP2 RVA 0x2d07a60
bool RegionSplitter::FindMark(Simulation::PlotCoord& hex, const Grid& grid, Mark mark) const {
    auto pos = std::ranges::find(grid, mark, &MarkData::mMark);
    if (pos == grid.end()) return false;
    hex = ToHexFromGrid(map.GetPlotXY(pos - grid.begin()));
    return true;
}

// Linux XP2 RVA 0x2d08020
Simulation::Regions::Id RegionSplitter::CountMark(const Grid& grid, Simulation::Regions::Id mark) { return std::ranges::count(grid, mark, &MarkData::mMark); }

// Linux XP2 RVA 0x2d07ce0
void RegionSplitter::CopyMarkGrid(Grid& dst, const Grid& src) {
    std::ranges::copy(src, dst.begin());
}

// Linux XP2 RVA 0x2d07b20
void RegionSplitter::SetFloodfillSeedLocation(Simulation::Regions::Id offset, Simulation::PlotCoord hex, Grid& grid, Mark mark) {
    queue.at(offset) = hex;
    const auto pos = grid.ToGridFromHex({hex.x, hex.y});
    if (!grid.IsPositionValid(pos)) throw std::out_of_range("region seed");
    grid.SetValue(pos, mark);
}

// Linux XP2 RVA 0x2d07d30
Simulation::Regions::Id RegionSplitter::AppendFloodfillSeedLocationsFromMarkBoundary(
    Simulation::Regions::Id first, Mark source, Mark border, Grid& grid, Mark mark) {
    for (Simulation::Regions::Int i = 0; i < Simulation::Regions::Int(map.GetPlotCount()); ++i) {
        if (grid[i].mMark != source) continue;
        auto h = ToHexFromGrid(map.GetPlotXY(i));
        if (!borders(h, grid, border)) continue;
        queue.at(first++) = h;
        grid[i] = mark;
    }
    return first;
}

// Linux XP2 RVA 0x2d07b60
Simulation::Regions::Id RegionSplitter::ExecuteFloodfill(Grid& grid, Simulation::Regions::Id seeds, Mark target) {
    for (Simulation::Regions::Id i = 0; i < seeds; ++i) {
        auto h = queue.at(i);
        auto source = index(h);
        for (Simulation::Regions::Int d : Simulation::Regions::directions) {
            auto next = Simulation::Regions::neighbor(h, d);
            Simulation::Regions::Int j = index(next);
            if (j < 0 || grid[j].mMark != target) continue;
            grid[j] = grid[source];
            queue.at(seeds++) = next;
        }
    }
    return seeds;
}

// Linux XP2 RVA 0x2d07f00
void RegionSplitter::FloodfillFromSingularPoints(Grid& grid, std::span<ContinentData> data) {
    for (Simulation::Regions::Id i = 0; i < data.size(); ++i) SetFloodfillSeedLocation(i, data[i].seed, grid, Mark(i));
    ExecuteFloodfill(work, data.size(), ground);
    for (Simulation::Regions::Id i = 0; i < data.size(); ++i) data[i].count = CountMark(grid, i);
}

// Linux XP2 RVA 0x2d080c0
void RegionSplitter::BuildContinentFromMark(Markings& result, Types types,
                                            const Grid& grid, Mark mark) {
    Simulation::Regions::Int type = Simulation::Regions::type_at(types, result.size());
    Simulation::PlotCoord sum{};
    Simulation::Regions::Int count = 0;
    for (Simulation::Regions::Int i = 0; i < Simulation::Regions::Int(map.GetPlotCount()); ++i) {
        if (grid[i].mMark != mark) continue;
        sum += map.GetPlotXY(i);
        ++count;
        builder.set_continent_type(*map.GetPlot(i), type);
    }
    if (count) result.push_back({{sum.x / count, sum.y / count}, count, type});
}

// Linux XP2 RVA 0x2d076f0
void RegionSplitter::BuildContinentFromArea(Markings& result, Simulation::Regions::Id area, Types types) {
    marks.SetAll(blank);
    if (MarkPassableAreaTiles(area, marks, 0)) BuildContinentFromMark(result, types, marks, 0);
}

// Linux XP2 RVA 0x2d08ad0
bool RegionSplitter::SmallerContinent(const ContinentData& a, const ContinentData& b) {
    return a.count < b.count;
}

// Linux XP2 RVA 0x2d06670
void RegionSplitter::SplitAreaIntoContinents(Markings& result, Simulation::Regions::Id area, Simulation::Regions::Id splits, Simulation::Regions::Id, Types types) {
    splits = std::min(splits, 253u);
    if (!splits) return;
    if (splits == 1) return BuildContinentFromArea(result, area, types);
    marks.SetAll(blank);
    MarkPassableAreaTiles_Padded(area, marks, 0);
    Simulation::PlotCoord first;
    if (!FindMark(first, marks, 0)) return BuildContinentFromArea(result, area, types);
    SetFloodfillSeedLocation(0, first, marks, ground);
    ExecuteFloodfill(marks, 1, 0);
    if (FindMark(first, marks, 0)) return BuildContinentFromArea(result, area, types);

    std::vector<ContinentData> seeds;
    while (seeds.size() < splits) {
        CopyMarkGrid(work, marks);
        scratch.SetAll(blank);
        Simulation::Regions::Id size = AppendFloodfillSeedLocationsFromMarkBoundary(0, ground, blank, work, 0);
        for (auto& seed : seeds) SetFloodfillSeedLocation(size++, seed.seed, work, 0);
        size = ExecuteFloodfill(work, size, ground);
        if (!size) throw std::logic_error("No boundary for continent split");
        auto last = queue.at(size - 1);
        if (std::ranges::find(seeds, last, &ContinentData::seed) != seeds.end()) break;
        seeds.push_back({0, last});
    }
    CopyMarkGrid(work, marks);
    FloodfillFromSingularPoints(work, seeds);
    // The sorted local records do not determine output order. Mark numbers do.
    std::ranges::sort(seeds, SmallerContinent);
    for (Simulation::Regions::Id i = 0; i < seeds.size(); ++i) BuildContinentFromMark(result, types, work, Mark(i));
    if (result.empty()) BuildContinentFromArea(result, area, types);
}

// Linux XP2 RVA 0x2d06b80
void RegionSplitter::AssignAreasToContinents(std::span<Simulation::Regions::AreaContinentPair> areas,
                                            const Markings& continents) {
    marks.SetAll(blank);
    for (Simulation::Regions::Id i = 0; i < continents.size(); ++i) MarkContinentTiles(continents[i].type, marks, Mark(i));
    Simulation::Regions::Id seeds = 0;
    for (Simulation::Regions::Id i = 0; i < continents.size(); ++i)
        seeds = AppendFloodfillSeedLocationsFromMarkBoundary(seeds, Mark(i), blank, marks, Mark(i));
    ExecuteFloodfill(marks, seeds, blank);
    for (auto& area : areas) {
        area.type = -1;
        Simulation::Regions::Int i = index(area.center);
        if (i >= 0 && marks[i].mMark < continents.size()) area.type = continents[marks[i].mMark].type;
    }
}

// Linux XP2 RVA 0x2d06de0
void RegionSplitter::FillRemainingLandTiles(Types types) {
    marks.SetAll(blank);
    MarkContinentListTiles(marks, types);
    Simulation::Regions::Id seeds = 0;
    for (Simulation::Regions::Int i = 0; i < Simulation::Regions::Int(map.GetPlotCount()); ++i) {
        if (marks[i].mMark == blank) continue;
        auto h = ToHexFromGrid(map.GetPlotXY(i));
        if (borders(h, marks, blank)) SetFloodfillSeedLocation(seeds++, h, marks, marks[i].mMark);
    }
    ExecuteFloodfill(marks, seeds, blank);
    for (Simulation::Regions::Int i = 0; i < Simulation::Regions::Int(map.GetPlotCount()); ++i) {
        auto* p = map.GetPlot(i);
        if ((builder.water(i) && !builder.land.IsLake(*p)) || builder.continent(i) != -1) continue;
        builder.set_continent_type(*p, Simulation::Regions::type_at(types, marks[i].mMark));
    }
}

} // namespace GameCore::Map::Region

namespace Simulation::Regions {

// Linux XP2 RVA 0x2d059a0
AreaSplits::AreaSplits(Id area, Int plots, Int) : area(area), splits(1), plots(plots) {}

// Linux XP2 RVA 0x2d05a20
bool AreaSplits::operator<(const AreaSplits& rhs) const {
    return float(plots) / splits > float(rhs.plots) / rhs.splits;
}

// Linux XP2 RVA 0x2d05f70
const AreaSplits& Median(const AreaSplits& a, const AreaSplits& b, const AreaSplits& c) {
    if (a < b) return b < c ? b : a < c ? c : a;
    return a < c ? a : b < c ? c : b;
}

// Linux XP2 RVA 0x2d05ee0
std::size_t Partition(std::span<AreaSplits> areas, AreaSplits pivot) {
    auto left = areas.begin(), right = areas.end();
    for (;;) {
        while (*left < pivot) ++left;
        do { --right; } while (pivot < *right);
        if (left >= right) return left - areas.begin();
        std::iter_swap(left++, right);
    }
}

namespace {
// Keep equal-size areas in the same order as the native partition and insertion passes.
void order_areas(std::span<AreaSplits> areas, int depth) {
    if (areas.size() <= 28) return;
    if (!depth) {
        std::partial_sort(areas.begin(), areas.end(), areas.end());
        return;
    }
    auto pivot = Median(areas.front(), areas[areas.size() / 2], areas.back());
    auto cut = Partition(areas, pivot);
    order_areas(areas.subspan(cut), depth - 1);
    order_areas(areas.first(cut), depth - 1);
}
} // namespace

}

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d050b0
Simulation::Regions::Int Builder::BuildContinents(Simulation::Regions::Int count, Simulation::Regions::Int minimum, std::span<const Simulation::Regions::Int> types) {
    std::vector<Simulation::Regions::AreaSplits> candidates;
    Simulation::Regions::Id largest = 0;
    Simulation::Regions::Int size = 0;
    for (auto& a : areas) {
        if (a.water) continue;
        if (a.plots > size) {
            largest = a.id;
            size = a.plots;
        }
        if (a.plots > minimum) candidates.emplace_back(a.id, a.plots, minimum);
    }
    Simulation::Regions::Int allocated = candidates.size();
    if (!allocated) {
        if (!largest) return 0;
        // The fallback leaves the native allocation counter at zero.
        candidates.emplace_back(largest, size, minimum);
    } else {
        Simulation::Regions::order_areas(candidates, 2 * (std::bit_width(Simulation::Regions::Id(allocated)) - 1));
        std::stable_sort(candidates.begin(), candidates.end());
    }
    while (allocated < count) {
        ++candidates.front().splits;
        ++allocated;
        for (std::size_t i = 1; i < candidates.size(); ++i) {
            if (candidates[i - 1] < candidates[i]) break;
            std::swap(candidates[i - 1], candidates[i]);
        }
    }
    while (allocated > count && !candidates.empty()) {
        --allocated;
        candidates.pop_back();
    }
    if (candidates.empty()) return 0;

    RegionSplitter splitter(*this);
    RegionSplitter::Markings continents;
    for (auto& a : candidates)
        splitter.SplitAreaIntoContinents(continents, a.area, a.splits, minimum, types);

    std::vector<Simulation::Regions::AreaContinentPair> remaining;
    for (auto& a : areas) {
        if (a.water || a.mountains || a.canyons || !a.plots) continue;
        if (std::ranges::find(candidates, a.id, &Simulation::Regions::AreaSplits::area) == candidates.end())
            remaining.push_back({a.id});
    }
    if (!remaining.empty()) {
        for (Simulation::Regions::Int i = 0; i < Simulation::Regions::Int(map.GetPlotCount()); ++i) {
            if (area(i) == Simulation::Regions::none) continue;
            auto pair = std::ranges::find(remaining, area(i), &Simulation::Regions::AreaContinentPair::area);
            if (pair == remaining.end()) continue;
            pair->center += splitter.ToHexFromGrid(map.GetPlotXY(i));
            ++pair->count;
        }
        for (auto& pair : remaining) {
            Simulation::Regions::Int divisor = std::ranges::find(areas, pair.area, &Simulation::Regions::Area::id)->plots;
            pair.center.x /= divisor;
            pair.center.y /= divisor;
        }
        splitter.AssignAreasToContinents(remaining, continents);
        for (Simulation::Regions::Int i = 0; i < Simulation::Regions::Int(map.GetPlotCount()); ++i) {
            if (water(i) || continent(i) != -1) continue;
            auto pair = std::ranges::find(remaining, area(i), &Simulation::Regions::AreaContinentPair::area);
            if (pair != remaining.end()) set_continent_type(*map.GetPlot(i), pair->type);
        }
    }
    if (!types.empty()) splitter.FillRemainingLandTiles(types);
    return count;
}

// XP2 pending 0x2d04570
void Builder::Destruct() {
    /* XP2 assembly
    0x2d04570: add    rdi,0x20
    0x2d04574: jmp    1f1cbc0 <GameCore::Map::MapAnalysis::~MapAnalysis()@plt>
    */
    ::xp2::unimplemented(0x2d04570);
}

// XP2 pending 0x2d02bd0
void Chokepoint::Destruct() {
    /* XP2 assembly
    0x2d02bd0: push   rbx
    0x2d02bd1: mov    rbx,rdi
    0x2d02bd4: lea    rdi,[rbx+0x58]
    0x2d02bd8: call   1ee0510 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 2u, 1u, 0u> >::~Vector()@plt>
    0x2d02bdd: lea    rdi,[rbx+0x40]
    0x2d02be1: call   1f47f30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2d02be6: add    rbx,0x8
    0x2d02bea: mov    rdi,rbx
    0x2d02bed: pop    rbx
    0x2d02bee: jmp    1eab7f0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::DefaultInline<GameCore::PlotCoord, 2u, 1u, 0u> >::~Vector()@plt>
    */
    ::xp2::unimplemented(0x2d02bd0);
}

// XP2 pending 0x2127a30
Container::const_iterator Container::begin() const {
    /* XP2 assembly
    0x2127a30: add    rdi,0x8
    0x2127a34: jmp    1f8d100 <RecycledIDContainer<GameCore::Map::Region::Instance, 8u, 16u>::Begin() const@plt>
    */
    ::xp2::unimplemented(0x2127a30);
}

// XP2 pending 0x2127a40
Container::const_iterator Container::end() const {
    /* XP2 assembly
    0x2127a40: add    rdi,0x8
    0x2127a44: jmp    1ebee50 <RecycledIDContainer<GameCore::Map::Region::Instance, 8u, 16u>::End() const@plt>
    */
    ::xp2::unimplemented(0x2127a40);
}

// XP2 pending 0x2d06470
Container::iterator Container::begin() {
    /* XP2 assembly
    0x2d06470: add    rdi,0x8
    0x2d06474: jmp    1ee0cd0 <RecycledIDContainer<GameCore::Map::Region::Instance, 8u, 16u>::Begin()@plt>
    */
    ::xp2::unimplemented(0x2d06470);
}

// XP2 pending 0x2d06480
Container::iterator Container::end() {
    /* XP2 assembly
    0x2d06480: add    rdi,0x8
    0x2d06484: jmp    1f5db30 <RecycledIDContainer<GameCore::Map::Region::Instance, 8u, 16u>::End()@plt>
    */
    ::xp2::unimplemented(0x2d06480);
}

// XP2 pending 0x2d09920
void Container::Destruct() {
    /* XP2 assembly
    0x2d09920: push   rbx
    0x2d09921: mov    rbx,rdi
    0x2d09924: lea    rdi,[rbx+0x50]
    0x2d09928: call   1e56ae0 <RecycledIDContainer<GameCore::Map::Region::Chokepoint, 8u, 16u>::~RecycledIDContainer()@plt>
    0x2d0992d: add    rbx,0x8
    0x2d09931: mov    rdi,rbx
    0x2d09934: pop    rbx
    0x2d09935: jmp    1eafe30 <RecycledIDContainer<GameCore::Map::Region::Instance, 8u, 16u>::~RecycledIDContainer()@plt>
    */
    ::xp2::unimplemented(0x2d09920);
}

// Linux XP2 RVA 0x2127e90
Instance::const_iterator Instance::begin() const {
    return links.data();
}

// Linux XP2 RVA 0x2127ea0
Instance::const_iterator Instance::end() const {
    return links.data() + links.size();
}

// Linux XP2 RVA 0x2d02890
void Instance::Reset() {}

// XP2 pending 0x2d029e0
void Instance::Destruct() {
    /* XP2 assembly
    0x2d029e0: add    rdi,0x10
    0x2d029e4: jmp    1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    ::xp2::unimplemented(0x2d029e0);
}

// XP2 pending 0x2d0a2f0
void Instance::Construct(const GameCore::Map::Region::Instance &) {
    /* XP2 assembly
    0x2d0a2f0: push   r14
    0x2d0a2f2: push   rbx
    0x2d0a2f3: push   rax
    0x2d0a2f4: mov    rbx,rsi
    0x2d0a2f7: mov    r14,rdi
    0x2d0a2fa: movups xmm0,XMMWORD PTR [rbx]
    0x2d0a2fd: movups XMMWORD PTR [r14],xmm0
    0x2d0a301: lea    rdi,[r14+0x10]
    0x2d0a305: lea    rsi,[rbx+0x10]
    0x2d0a309: call   1e357a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2d0a30e: mov    eax,DWORD PTR [rbx+0x28]
    0x2d0a311: mov    DWORD PTR [r14+0x28],eax
    0x2d0a315: add    rsp,0x8
    0x2d0a319: pop    rbx
    0x2d0a31a: pop    r14
    0x2d0a31c: ret
    */
    ::xp2::unimplemented(0x2d0a2f0);
}

// XP2 pending 0x2d07cd0
void RegionSplitter::ContinentData::Construct() {
    /* XP2 assembly
    0x2d07cd0: add    rdi,0x4
    0x2d07cd4: jmp    1ea41d0 <HEXVec_i::HEXVec_i()@plt>
    */
    ::xp2::unimplemented(0x2d07cd0);
}

// XP2 pending 0x2d08ab0
void RegionSplitter::ContinentData::Construct(const RegionSplitter::ContinentData &) {
    /* XP2 assembly
    0x2d08ab0: mov    eax,DWORD PTR [rsi]
    0x2d08ab2: mov    DWORD PTR [rdi],eax
    0x2d08ab4: add    rdi,0x4
    0x2d08ab8: add    rsi,0x4
    0x2d08abc: jmp    1e6fd40 <HEXVec_i::HEXVec_i(HEXVec_i const&)@plt>
    */
    ::xp2::unimplemented(0x2d08ab0);
}

// XP2 pending 0x2d08b30
void RegionSplitter::ContinentData::Construct(RegionSplitter::ContinentData &&) {
    /* XP2 assembly
    0x2d08b30: mov    eax,DWORD PTR [rsi]
    0x2d08b32: mov    DWORD PTR [rdi],eax
    0x2d08b34: add    rdi,0x4
    0x2d08b38: add    rsi,0x4
    0x2d08b3c: jmp    1e6fd40 <HEXVec_i::HEXVec_i(HEXVec_i const&)@plt>
    */
    ::xp2::unimplemented(0x2d08b30);
}

bool Builder::PathValid(GameCore::Pathfinder::WorkingNode* p, GameCore::Pathfinder::WorkingNode& c) { return RegionValid(p, c); }

bool Builder::PathNodeAdd(GameCore::Pathfinder::WorkingNode& n, Simulation::Regions::Int event) { return JoinRegion(n, event); }

Simulation::Regions::Id Builder::area(Simulation::Regions::Int i) const { return land.builder.tiles.at(i).area; }

bool Builder::water(Simulation::Regions::Int i) const {
    const auto& y = land.builder.yields;
    return y.plots.at(i).IsWater(y.defs);
}

bool Builder::impassable(Simulation::Regions::Int i) const { return land.builder.yields.plots.at(i).impassable; }

Simulation::Regions::Int Builder::continent(Simulation::Regions::Int i) const { return land.builder.yields.plots.at(i).continent; }

} // namespace GameCore::Map::Region
