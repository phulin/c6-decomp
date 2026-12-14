#include "c6/regions.hpp"
#include "c6/terrain.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <stdexcept>
#include <tuple>

namespace c6::regions {

// Linux XP2 RVA 0x2d02970
void Chokepoint::Reset() { Uninitialize(); }

namespace {

template<class T>
bool contains(const std::vector<T>& values, T value) {
    return std::ranges::find(values, value) != values.end();
}

PlotCoord axial(PlotCoord p) { return {Hexspace::PlotXToX(p), p.y}; }

} // namespace

// Linux XP2 RVA 0x2d02980
Instance::Instance() { links.reserve(4); }

// Linux XP2 RVA 0x2d029f0
void Instance::Initialize(Id value) { id = value; }

// Linux XP2 RVA 0x2d02a00
void Instance::Uninitialize() {}

// Linux XP2 RVA 0x2002a60
Id Instance::GetID() const { return id; }

// Linux XP2 RVA 0x2127a70
Id Instance::GetArea() const { return area; }

// Linux XP2 RVA 0x2127a80
Int Instance::GetPlotCount() const { return plots; }

// Linux XP2 RVA 0x2d02a10
void Instance::ChangePlotCount(Int delta) { plots = Int(Id(plots) + Id(delta)); }

// Linux XP2 RVA 0x2d02a20
void Instance::SetArea(Id value) { area = value; }

// Linux XP2 RVA 0x2d02a30
bool Instance::IsChokepoint(const Container& container, PlotCoord p) const {
    for (Id link : links)
        if (container.GetChokepoint(link)->Contains(p)) return true;
    return false;
}

// Linux XP2 RVA 0x2d02aa0
void Instance::JoinTo(Id point) {
    if (!contains(links, point)) links.push_back(point);
}

// Linux XP2 RVA 0x2d02b00
void Instance::BreakLinkTo(Id point) { std::erase(links, point); }

// Linux XP2 RVA 0x2d02b60
Id Instance::GetLink(Id index) const { return links.at(index); }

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

// Linux XP2 RVA 0x2d02b70
Chokepoint::Chokepoint() = default;

// Linux XP2 RVA 0x2d02c00
void Chokepoint::Initialize(Id value, PlotCoord start, PlotCoord end) {
    initialized = true;
    id = value;
    endpoints = {start, end};
    auto a = axial(start), b = axial(end);
    if (std::tie(a.x, a.y) > std::tie(b.x, b.y)) std::swap(a, b);
    auto d = b - a;
    Int steps = Hexspace::Distance(d.x, d.y);
    if (!steps) return;
    const float dx = float(d.x) / steps, dy = float(d.y) / steps;
    float x = a.x, y = a.y;
    for (Int i = 0; i < steps; ++i) {
        x += dx;
        y += dy;
        auto p = Round({x, y, -x - y});
        PlotCoord tile{Hexspace::XToPlotX(Int(p[0]), Int(p[1])), Int(p[1])};
        if (tile != start && tile != end && !contains(points, tile)) points.push_back(tile);
    }
}

// Linux XP2 RVA 0x2d02e90
void Chokepoint::Uninitialize() {
    initialized = false;
    id = none;
    endpoints.clear();
    regions.clear();
    points.clear();
}

// Linux XP2 RVA 0x2d02ec0
void Chokepoint::SetID(Id value) { id = value; }

// Linux XP2 RVA 0x2d063d0
Id Chokepoint::GetID() const { return id; }

// Linux XP2 RVA 0x2d071d0
const PlotCoord& Chokepoint::GetStart() const { return endpoints.at(0); }

// Linux XP2 RVA 0x2d071e0
const PlotCoord& Chokepoint::GetEnd() const { return endpoints.at(1); }

// Linux XP2 RVA 0x2127eb0
Id Chokepoint::GetFront() const { return regions.at(0); }

// Linux XP2 RVA 0x2127ec0
Id Chokepoint::GetBack() const { return regions.at(1); }

// Linux XP2 RVA 0x2d06460
Id Chokepoint::NumRegions() const { return regions.size(); }

// Linux XP2 RVA 0x2d03030
bool Chokepoint::Contains(PlotCoord p) const { return contains(points, p); }

// Linux XP2 RVA 0x2d02ed0
bool Chokepoint::JoinRegion(Id region) {
    if (regions.size() == 2) return false;
    if (!contains(regions, region)) regions.push_back(region);
    return true;
}

// Linux XP2 RVA 0x2d098b0
Container::Container(const Map& map) : map(map) { Initialize(); }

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
Id Container::GetCount() const { return instances.entries.size() - instances.free.size(); }

// Linux XP2 RVA 0x2d09a50
Int Container::GetCountOfSize(Int minimum, bool) const {
    Int count = 0;
    for (auto& region : instances.entries)
        if (region && region->GetPlotCount() >= minimum) ++count;
    return count;
}

// Linux XP2 RVA 0x2d09b10
const Instance* Container::Get(Int id) const { return instances.find(id); }

// Linux XP2 RVA 0x2d09b20
Instance* Container::Get(Int id) { return instances.find(id); }

// Linux XP2 RVA 0x2d09b30
Instance* Container::Add() {
    auto [region, id] = instances.add();
    region->id = id;
    return region;
}

// Linux XP2 RVA 0x2d09b60
void Container::Remove(Int id) { instances.remove(id); }

// Linux XP2 RVA 0x2d09b70
const Chokepoint* Container::GetChokepoint(Int id) const { return chokepoints.find(id); }

// Linux XP2 RVA 0x2d09b80
Chokepoint* Container::GetChokepoint(Int id) { return chokepoints.find(id); }

// Linux XP2 RVA 0x2d09b90
Chokepoint* Container::AddChokepoint() {
    auto [point, id] = chokepoints.add();
    point->SetID(id);
    return point;
}

// Linux XP2 RVA 0x2d09bc0
void Container::RemoveChokepoint(Int id) { chokepoints.remove(id); }

// Linux XP2 RVA 0x2d06410
const Slots<Chokepoint>& Container::GetChokepoints() const { return chokepoints; }

// Linux XP2 RVA 0x2d07180
Slots<Chokepoint>& Container::EditChokepoints() { return chokepoints; }

// Linux XP2 RVA 0x2cf55b0
void Analysis::Initialize() { initialized = true; }

// Linux XP2 RVA 0x2cf55c0
void Analysis::Uninitialize() {
    initialized = false;
    verts.clear();
    regions.clear();
    points.clear();
    lines.clear();
    chains.clear();
    graph.clear();
}

// Linux XP2 RVA 0x2d07170
const std::vector<PlotCoord>& Analysis::GetChokePoints() const { return points; }

// Linux XP2 RVA 0x2d063a0
const std::vector<Analysis::Line>& Analysis::GetChokePointLines() const { return lines; }

namespace {
Int projected(PlotCoord p) { return Int(2u * Id(p.x) + Id(p.y)); }
}

// Linux XP2 RVA 0x2cf0810
Int Analysis::orientation(PlotCoord a, PlotCoord b, PlotCoord c) {
    Id x = Id(projected(b)) - Id(projected(a));
    Id y = Id(b.y) - Id(a.y);
    Int cross = Int(x * (Id(c.y) - Id(b.y)) - y * (Id(projected(c)) - Id(projected(b))));
    return cross == 0 ? 0 : cross < 0 ? 1 : 2;
}

// Linux XP2 RVA 0x2cf1230
bool Analysis::onSegment(PlotCoord p, PlotCoord a, PlotCoord b) {
    if (p == a || p == b) return false;
    return projected(p) <= std::max(projected(a), projected(b)) &&
           projected(p) >= std::min(projected(a), projected(b)) &&
           p.y <= std::max(a.y, b.y) && p.y >= std::min(a.y, b.y);
}

// Linux XP2 RVA 0x2cf1890
bool Analysis::intersects(PlotCoord a, PlotCoord b, PlotCoord c, PlotCoord d) {
    Int u = orientation(a, b, c), v = orientation(a, b, d);
    Int w = orientation(c, d, a), z = orientation(c, d, b);
    if (u != v && w != z && u && v && w && z) return true;
    return (!u && onSegment(c, a, b)) || (!v && onSegment(d, a, b)) ||
           (!w && onSegment(a, c, d)) || (!z && onSegment(b, c, d));
}

// Linux XP2 RVA 0x2d04550
Builder::Builder(const wonders::World& land)
    : land(land), map(land.builder.yields.map), container(map), owners(map.GetPlotCount()) {}

void Builder::Bind(terrain::Builder& terrain) {
    if (&terrain.land.builder != &land.builder || &terrain.world.build != &land.builder)
        throw std::invalid_argument("region and terrain builders require the same map state");

    terrain.areas.entries.clear();
    for (const auto& area : areas)
        terrain.areas.entries.push_back({area.plots, area.water});
    set_continent_type = [&terrain](const Map::Plot& plot, Int type) {
        terrain.SetContinentType(plot, type);
    };
    terrain.recalculate_regions = [this] { Recalculate(); };
    terrain.build_continents = [this](Int count, Int minimum, std::span<Int> types) {
        BuildContinents(count, minimum, types);
    };
}

// Linux XP2 RVA 0x2d04580
void Builder::Initialize() {
    initialized = true;
    analysis.Initialize();
    movement::Grid grid{map.GetGridWidth(), map.GetGridHeight(), map.IsWrapX(), map.IsWrapY()};
    if (finder && (finder->GetWidth() != grid.width || finder->GetHeight() != grid.height))
        finder.reset();
    if (finder) {
        finder->SetWrap(grid.wrap_x, grid.wrap_y);
        finder->ForceReset();
    } else {
        finder = std::make_unique<movement::TwoLayer>(grid, movement::TwoLayer::Execution{}, this);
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
bool Builder::PathDest(PlotCoord p) const { return p == finder->path.destination; }

// Linux XP2 RVA 0x2d04770
bool Builder::RegionValid(movement::PathNode* parent, movement::PathNode& child) {
    auto to = child.location();
    auto index = map.GetPlotIndex(to);
    if (impassable(index) || water(index)) return false;
    if (!parent) return true;
    bool child_marked = contains(analysis.GetChokePoints(), to);
    if (owners.at(index) == current) return false;
    auto from = parent->location();
    bool parent_marked = contains(analysis.GetChokePoints(), from);
    if (!child_marked && !parent_marked) return true;
    auto c = axial(to), d = axial(from);
    for (const auto& point : container.EditChokepoints().entries) {
        if (!point) continue;
        bool child_inside = child_marked && point->Contains(to);
        bool parent_inside = parent_marked && point->Contains(from);
        if (!child_inside && !parent_inside) continue;
        auto a = axial(point->GetStart()), b = axial(point->GetEnd());
        bool crosses = Analysis::intersects(a, b, c, d);
        if (child_inside && parent_inside)
            return !crosses || (!Analysis::orientation(c, a, b) && !Analysis::orientation(d, a, b));
        if (!crosses) continue;
        if (!Analysis::orientation(d, a, b)) return false;
        if (point->JoinRegion(current->GetID())) current->JoinTo(point->GetID());
        return !Analysis::orientation(c, a, b) && !owners.at(index);
    }
    return true;
}

// Linux XP2 RVA 0x2d04c60
bool Builder::JoinRegion(movement::PathNode& node, Int event) {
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
    owners.assign(map.GetPlotCount(), nullptr);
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
    for (Int i = 0; i < Int(map.GetPlotCount()); ++i) {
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

// Linux XP2 RVA 0x2d064e0
RegionSplitter::RegionSplitter(Builder& b)
    : builder(b), map(b.map), marks(map.GetPlotCount(), blank), work(marks),
      scratch(marks), queue(marks.size()) {}

// Linux XP2 RVA 0x2d06b00
PlotCoord RegionSplitter::ToHexFromGrid(PlotCoord p) { return axial(p); }

Int RegionSplitter::index(PlotCoord hex) const {
    Int x = Hexspace::XToPlotX(hex);
    if (map.IsWrapX()) {
        x %= map.GetGridWidth();
        if (x < 0) x += map.GetGridWidth();
    }
    return map.IsPlot(x, hex.y) ? map.GetPlotIndex(x, hex.y) : -1;
}

bool RegionSplitter::borders(PlotCoord hex, const Grid& grid, Mark mark) const {
    for (Int d : directions) {
        Int i = index(neighbor(hex, d));
        if (i >= 0 && grid[i] == mark) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d08230
Id RegionSplitter::MarkPassableAreaTiles(Id area, Grid& grid, Mark mark) {
    Id count = 0;
    for (Int i = 0; i < Int(map.GetPlotCount()); ++i) {
        if (builder.area(i) != area || builder.water(i) || builder.impassable(i)) continue;
        grid[i] = mark;
        ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2d077a0
Id RegionSplitter::MarkPassableAreaTiles_Padded(Id area, Grid& grid, Mark mark) {
    Id count = 0;
    for (Int i = 0; i < Int(map.GetPlotCount()); ++i) {
        if (builder.area(i) != area) {
            if (builder.water(i)) continue;
            auto hex = ToHexFromGrid(map.GetPlotXY(i));
            Int adjacent = 0;
            for (Int d : {0, 5, 4, 3, 2, 1}) {
                Int j = index(neighbor(hex, d));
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
Id RegionSplitter::MarkContinentTiles(Int type, Grid& grid, Mark mark) {
    Id count = 0;
    for (Int i = 0; i < Int(map.GetPlotCount()); ++i) {
        if (builder.continent(i) != type || builder.water(i) || builder.impassable(i)) continue;
        grid[i] = mark;
        ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2d092a0
Id RegionSplitter::MarkContinentListTiles(Grid& grid, Types types) {
    Id count = 0;
    for (Int i = 0; i < Int(map.GetPlotCount()); ++i) {
        Int type = builder.continent(i);
        for (Id j = 0; j < std::min<std::size_t>(253, types.size()); ++j) {
            if (types[j] != type) continue;
            grid[i] = Mark(j);
            ++count;
        }
    }
    return count;
}

// Linux XP2 RVA 0x2d07a60
bool RegionSplitter::FindMark(PlotCoord& hex, const Grid& grid, Mark mark) const {
    auto pos = std::ranges::find(grid, mark);
    if (pos == grid.end()) return false;
    hex = ToHexFromGrid(map.GetPlotXY(pos - grid.begin()));
    return true;
}

// Linux XP2 RVA 0x2d08020
Id RegionSplitter::CountMark(const Grid& grid, Id mark) { return std::ranges::count(grid, mark); }

// Linux XP2 RVA 0x2d07ce0
void RegionSplitter::CopyMarkGrid(Grid& dst, const Grid& src) { dst = src; }

// Linux XP2 RVA 0x2d07b20
void RegionSplitter::SetFloodfillSeedLocation(Id offset, PlotCoord hex, Grid& grid, Mark mark) {
    queue.at(offset) = hex;
    grid.at(index(hex)) = mark;
}

// Linux XP2 RVA 0x2d07d30
Id RegionSplitter::AppendFloodfillSeedLocationsFromMarkBoundary(
    Id first, Mark source, Mark border, Grid& grid, Mark mark) {
    for (Int i = 0; i < Int(map.GetPlotCount()); ++i) {
        if (grid[i] != source) continue;
        auto h = ToHexFromGrid(map.GetPlotXY(i));
        if (!borders(h, grid, border)) continue;
        queue.at(first++) = h;
        grid[i] = mark;
    }
    return first;
}

// Linux XP2 RVA 0x2d07b60
Id RegionSplitter::ExecuteFloodfill(Grid& grid, Id seeds, Mark target) {
    for (Id i = 0; i < seeds; ++i) {
        auto h = queue.at(i);
        auto source = index(h);
        for (Int d : directions) {
            auto next = neighbor(h, d);
            Int j = index(next);
            if (j < 0 || grid[j] != target) continue;
            grid[j] = grid[source];
            queue.at(seeds++) = next;
        }
    }
    return seeds;
}

// Linux XP2 RVA 0x2d07f00
void RegionSplitter::FloodfillFromSingularPoints(Grid& grid, std::span<ContinentData> data) {
    for (Id i = 0; i < data.size(); ++i) SetFloodfillSeedLocation(i, data[i].seed, grid, Mark(i));
    ExecuteFloodfill(work, data.size(), ground);
    for (Id i = 0; i < data.size(); ++i) data[i].count = CountMark(grid, i);
}

// Linux XP2 RVA 0x2d080c0
void RegionSplitter::BuildContinentFromMark(Markings& result, Types types,
                                            const Grid& grid, Mark mark) {
    Int type = type_at(types, result.size());
    PlotCoord sum{};
    Int count = 0;
    for (Int i = 0; i < Int(map.GetPlotCount()); ++i) {
        if (grid[i] != mark) continue;
        sum += map.GetPlotXY(i);
        ++count;
        builder.set_continent_type(*map.GetPlot(i), type);
    }
    if (count) result.push_back({{sum.x / count, sum.y / count}, count, type});
}

// Linux XP2 RVA 0x2d076f0
void RegionSplitter::BuildContinentFromArea(Markings& result, Id area, Types types) {
    std::ranges::fill(marks, blank);
    if (MarkPassableAreaTiles(area, marks, 0)) BuildContinentFromMark(result, types, marks, 0);
}

// Linux XP2 RVA 0x2d08ad0
bool RegionSplitter::SmallerContinent(const ContinentData& a, const ContinentData& b) {
    return a.count < b.count;
}

// Linux XP2 RVA 0x2d06670
void RegionSplitter::SplitAreaIntoContinents(Markings& result, Id area, Id splits, Id, Types types) {
    splits = std::min(splits, 253u);
    if (!splits) return;
    if (splits == 1) return BuildContinentFromArea(result, area, types);
    std::ranges::fill(marks, blank);
    MarkPassableAreaTiles_Padded(area, marks, 0);
    PlotCoord first;
    if (!FindMark(first, marks, 0)) return BuildContinentFromArea(result, area, types);
    SetFloodfillSeedLocation(0, first, marks, ground);
    ExecuteFloodfill(marks, 1, 0);
    if (FindMark(first, marks, 0)) return BuildContinentFromArea(result, area, types);

    std::vector<ContinentData> seeds;
    while (seeds.size() < splits) {
        CopyMarkGrid(work, marks);
        std::ranges::fill(scratch, blank);
        Id size = AppendFloodfillSeedLocationsFromMarkBoundary(0, ground, blank, work, 0);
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
    for (Id i = 0; i < seeds.size(); ++i) BuildContinentFromMark(result, types, work, Mark(i));
    if (result.empty()) BuildContinentFromArea(result, area, types);
}

// Linux XP2 RVA 0x2d06b80
void RegionSplitter::AssignAreasToContinents(std::span<AreaContinentPair> areas,
                                            const Markings& continents) {
    std::ranges::fill(marks, blank);
    for (Id i = 0; i < continents.size(); ++i) MarkContinentTiles(continents[i].type, marks, Mark(i));
    Id seeds = 0;
    for (Id i = 0; i < continents.size(); ++i)
        seeds = AppendFloodfillSeedLocationsFromMarkBoundary(seeds, Mark(i), blank, marks, Mark(i));
    ExecuteFloodfill(marks, seeds, blank);
    for (auto& area : areas) {
        area.type = -1;
        Int i = index(area.center);
        if (i >= 0 && marks[i] < continents.size()) area.type = continents[marks[i]].type;
    }
}

// Linux XP2 RVA 0x2d06de0
void RegionSplitter::FillRemainingLandTiles(Types types) {
    std::ranges::fill(marks, blank);
    MarkContinentListTiles(marks, types);
    Id seeds = 0;
    for (Int i = 0; i < Int(map.GetPlotCount()); ++i) {
        if (marks[i] == blank) continue;
        auto h = ToHexFromGrid(map.GetPlotXY(i));
        if (borders(h, marks, blank)) SetFloodfillSeedLocation(seeds++, h, marks, marks[i]);
    }
    ExecuteFloodfill(marks, seeds, blank);
    for (Int i = 0; i < Int(map.GetPlotCount()); ++i) {
        auto* p = map.GetPlot(i);
        if ((builder.water(i) && !builder.land.IsLake(*p)) || builder.continent(i) != -1) continue;
        builder.set_continent_type(*p, type_at(types, marks[i]));
    }
}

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

// Linux XP2 RVA 0x2d050b0
Int Builder::BuildContinents(Int count, Int minimum, std::span<const Int> types) {
    std::vector<AreaSplits> candidates;
    Id largest = 0;
    Int size = 0;
    for (auto& a : areas) {
        if (a.water) continue;
        if (a.plots > size) {
            largest = a.id;
            size = a.plots;
        }
        if (a.plots > minimum) candidates.emplace_back(a.id, a.plots, minimum);
    }
    Int allocated = candidates.size();
    if (!allocated) {
        if (!largest) return 0;
        // The fallback leaves the native allocation counter at zero.
        candidates.emplace_back(largest, size, minimum);
    } else {
        order_areas(candidates, 2 * (std::bit_width(Id(allocated)) - 1));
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

    std::vector<AreaContinentPair> remaining;
    for (auto& a : areas) {
        if (a.water || a.mountains || a.canyons || !a.plots) continue;
        if (std::ranges::find(candidates, a.id, &AreaSplits::area) == candidates.end())
            remaining.push_back({a.id});
    }
    if (!remaining.empty()) {
        for (Int i = 0; i < Int(map.GetPlotCount()); ++i) {
            if (area(i) == none) continue;
            auto pair = std::ranges::find(remaining, area(i), &AreaContinentPair::area);
            if (pair == remaining.end()) continue;
            pair->center += splitter.ToHexFromGrid(map.GetPlotXY(i));
            ++pair->count;
        }
        for (auto& pair : remaining) {
            Int divisor = std::ranges::find(areas, pair.area, &Area::id)->plots;
            pair.center.x /= divisor;
            pair.center.y /= divisor;
        }
        splitter.AssignAreasToContinents(remaining, continents);
        for (Int i = 0; i < Int(map.GetPlotCount()); ++i) {
            if (water(i) || continent(i) != -1) continue;
            auto pair = std::ranges::find(remaining, area(i), &AreaContinentPair::area);
            if (pair != remaining.end()) set_continent_type(*map.GetPlot(i), pair->type);
        }
    }
    if (!types.empty()) splitter.FillRemainingLandTiles(types);
    return count;
}

} // namespace c6::regions

#if 0 // XP2 scaffold
// GameCore::Map::Region::Builder
// XP2 pending 0x2d04570
c6::regions::Builder::~Builder() {
    /* XP2 assembly
    0x2d04570: add    rdi,0x20
    0x2d04574: jmp    1f1cbc0 <GameCore::Map::MapAnalysis::~MapAnalysis()@plt>
    */
    throw "TODO: reconstruct 0x2d04570";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Region::Chokepoint
// XP2 pending 0x2d02bd0
c6::regions::Chokepoint::~Chokepoint() {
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
    throw "TODO: reconstruct 0x2d02bd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Region::Container
// XP2 pending 0x2d09920
c6::regions::Container::~Container() {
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
    throw "TODO: reconstruct 0x2d09920";
}
// XP2 pending 0x2d06470
c6::regions::Container::iterator c6::regions::Container::begin() {
    /* XP2 assembly
    0x2d06470: add    rdi,0x8
    0x2d06474: jmp    1ee0cd0 <RecycledIDContainer<GameCore::Map::Region::Instance, 8u, 16u>::Begin()@plt>
    */
    throw "TODO: reconstruct 0x2d06470";
}
// XP2 pending 0x2127a30
c6::regions::Container::const_iterator c6::regions::Container::begin() const {
    /* XP2 assembly
    0x2127a30: add    rdi,0x8
    0x2127a34: jmp    1f8d100 <RecycledIDContainer<GameCore::Map::Region::Instance, 8u, 16u>::Begin() const@plt>
    */
    throw "TODO: reconstruct 0x2127a30";
}
// XP2 pending 0x2d06480
c6::regions::Container::iterator c6::regions::Container::end() {
    /* XP2 assembly
    0x2d06480: add    rdi,0x8
    0x2d06484: jmp    1f5db30 <RecycledIDContainer<GameCore::Map::Region::Instance, 8u, 16u>::End()@plt>
    */
    throw "TODO: reconstruct 0x2d06480";
}
// XP2 pending 0x2127a40
c6::regions::Container::const_iterator c6::regions::Container::end() const {
    /* XP2 assembly
    0x2127a40: add    rdi,0x8
    0x2127a44: jmp    1ebee50 <RecycledIDContainer<GameCore::Map::Region::Instance, 8u, 16u>::End() const@plt>
    */
    throw "TODO: reconstruct 0x2127a40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Region::Instance
// XP2 pending 0x2d0a2f0
c6::regions::Instance::Instance(const GameCore::Map::Region::Instance &) {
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
    throw "TODO: reconstruct 0x2d0a2f0";
}
// XP2 pending 0x2d029e0
c6::regions::Instance::~Instance() {
    /* XP2 assembly
    0x2d029e0: add    rdi,0x10
    0x2d029e4: jmp    1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x2d029e0";
}
// XP2 pending 0x2d02890
void c6::regions::Instance::Reset() {
    /* XP2 assembly
    0x2d02890: ret
    */
    throw "TODO: reconstruct 0x2d02890";
}
// XP2 pending 0x2127e90
c6::regions::Instance::const_iterator c6::regions::Instance::begin() const {
    /* XP2 assembly
    0x2127e90: add    rdi,0x10
    0x2127e94: jmp    1e683b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    */
    throw "TODO: reconstruct 0x2127e90";
}
// XP2 pending 0x2127ea0
c6::regions::Instance::const_iterator c6::regions::Instance::end() const {
    /* XP2 assembly
    0x2127ea0: add    rdi,0x10
    0x2127ea4: jmp    1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    */
    throw "TODO: reconstruct 0x2127ea0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Region::RegionSplitter
// XP2 pending 0x2d07140
c6::regions::RegionSplitter::~RegionSplitter() {
    /* XP2 assembly
    0x2d07140: push   rbx
    0x2d07141: mov    rbx,rdi
    0x2d07144: sub    rdi,0xffffffffffffff80
    0x2d07148: call   1f3d500 <Types::DynamicArray<HEXVec_i, Platform::HeapAllocator<0, 0>, false>::~DynamicArray()@plt>
    0x2d0714d: lea    rdi,[rbx+0x58]
    0x2d07151: call   1fa0a90 <Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::~DynamicHexGrid()@plt>
    0x2d07156: lea    rdi,[rbx+0x30]
    0x2d0715a: call   1fa0a90 <Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::~DynamicHexGrid()@plt>
    0x2d0715f: add    rbx,0x8
    0x2d07163: mov    rdi,rbx
    0x2d07166: pop    rbx
    0x2d07167: jmp    1fa0a90 <Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::~DynamicHexGrid()@plt>
    */
    throw "TODO: reconstruct 0x2d07140";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Region::RegionSplitter::ContinentData
// XP2 pending 0x2d07cd0
GameCore::Map::Region::RegionSplitter::ContinentData::ContinentData() {
    /* XP2 assembly
    0x2d07cd0: add    rdi,0x4
    0x2d07cd4: jmp    1ea41d0 <HEXVec_i::HEXVec_i()@plt>
    */
    throw "TODO: reconstruct 0x2d07cd0";
}
// XP2 pending 0x2d08ab0
GameCore::Map::Region::RegionSplitter::ContinentData::ContinentData(const GameCore::Map::Region::RegionSplitter::ContinentData &) {
    /* XP2 assembly
    0x2d08ab0: mov    eax,DWORD PTR [rsi]
    0x2d08ab2: mov    DWORD PTR [rdi],eax
    0x2d08ab4: add    rdi,0x4
    0x2d08ab8: add    rsi,0x4
    0x2d08abc: jmp    1e6fd40 <HEXVec_i::HEXVec_i(HEXVec_i const&)@plt>
    */
    throw "TODO: reconstruct 0x2d08ab0";
}
// XP2 pending 0x2d08b30
GameCore::Map::Region::RegionSplitter::ContinentData::ContinentData(GameCore::Map::Region::RegionSplitter::ContinentData &&) {
    /* XP2 assembly
    0x2d08b30: mov    eax,DWORD PTR [rsi]
    0x2d08b32: mov    DWORD PTR [rdi],eax
    0x2d08b34: add    rdi,0x4
    0x2d08b38: add    rsi,0x4
    0x2d08b3c: jmp    1e6fd40 <HEXVec_i::HEXVec_i(HEXVec_i const&)@plt>
    */
    throw "TODO: reconstruct 0x2d08b30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Region::RegionSplitter::MarkData
// XP2 pending 0x2d075e0
GameCore::Map::Region::RegionSplitter::MarkData::MarkData() {
    /* XP2 assembly
    0x2d075e0: mov    BYTE PTR [rdi],0xfe
    0x2d075e3: ret
    */
    throw "TODO: reconstruct 0x2d075e0";
}
// XP2 pending 0x2d090a0
GameCore::Map::Region::RegionSplitter::MarkData::MarkData(uint8 m) {
    /* XP2 assembly
    0x2d090a0: mov    BYTE PTR [rdi],sil
    0x2d090a3: ret
    */
    throw "TODO: reconstruct 0x2d090a0";
}
#endif // XP2 scaffold
