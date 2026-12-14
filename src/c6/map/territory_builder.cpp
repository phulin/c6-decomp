#include "c6/map/territory_builder.hpp"
#include "c6/map/instance.hpp"
#include "c6/initialization/player_events.hpp"
#include "c6/stats/stats.hpp"
#include "c6/teleport_operations/teleport_operations.hpp"
#include "c6/map_generation/map_generation_sort.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>

namespace c6::map {

using terrain::Territories;
using terrain::Territory;
using terrain::TerrainClass;

// Linux XP2 RVA 0x2d1a2a0
const TerritoryBuilder& TerritoryBuilder::Get(const Instance* map) { return map->territory_builder; }

// Linux XP2 RVA 0x2d1a2c0
const TerritoryBuilder& TerritoryBuilder::Get(const Instance& map) { return map.territory_builder; }

// Linux XP2 RVA 0x2d1a300
TerritoryBuilder& TerritoryBuilder::Edit(Instance* map) { return map->territory_builder; }

// Linux XP2 RVA 0x2d1a320
TerritoryBuilder& TerritoryBuilder::Edit(Instance& map) { return map.territory_builder; }

// Linux XP2 RVA 0x2d1bf00
const Instance& TerritoryBuilder::GetParent() const { return *parent; }

// Linux XP2 RVA 0x2d1bf30
Instance& TerritoryBuilder::EditParent() { return *parent; }

// Linux XP2 RVA 0x2d1a430
TerritoryBuilder::TerritoryBuilder(Instance& map) : parent(&map) {}

// Linux XP2 RVA 0x2d1a480
TerritoryBuilder::~TerritoryBuilder() {
    finder.reset();
    Uninitialize();
}

// Linux XP2 RVA 0x2d1a4e0
void TerritoryBuilder::Initialize(Instance& map) {
    parent = &map;
    const auto& grid = GetParent().grid;
    if (!grid.GetPlotCount()) return;
    movement::Grid dimensions{grid.GetGridWidth(), grid.GetGridHeight(), grid.IsWrapX(), grid.IsWrapY()};
    if (finder && (finder->GetWidth() != dimensions.width || finder->GetHeight() != dimensions.height))
        finder.reset();
    if (finder) {
        finder->SetWrap(dimensions.wrap_x, dimensions.wrap_y);
        finder->ForceReset();
    } else {
        finder = std::make_unique<movement::TwoLayer>(dimensions, movement::TwoLayer::Execution{}, this);
    }
    Uninitialize();
    if (map.game.signals)
        unsubscribe = map.game.GetSignals().map_generation_complete.Subscribe(
            [this](Hash source) { OnMapGenerationComplete(source); });
}

// Linux XP2 RVA 0x2d1a8f0
void TerritoryBuilder::Uninitialize() {
    if (unsubscribe) unsubscribe();
    unsubscribe = {};
}

// Linux XP2 RVA 0x2d1a900
void TerritoryBuilder::Reset() {}

// Linux XP2 RVA 0x2d1a8b0
void TerritoryBuilder::OnMapGenerationComplete(Hash source) {
    if (source != 0x19a71e52 && source != 0x1386bf43) return;
    if (Territories::Edit(EditParent()).GetCount() == 0) Recalculate();
}

// Linux XP2 RVA 0x2d1a730
bool TerritoryBuilder::PathDest(PlotCoord to) const {
    return finder->GetDestX() == to.x && finder->GetDestY() == to.y;
}

// Linux XP2 RVA 0x2d1a770
bool TerritoryBuilder::TerritoryValid(movement::PathNode* from, movement::PathNode& to) {
    const auto& map = GetParent();
    if (Territories::Get(map).GetAtPlot(to.location())) return false;
    if (!from) return true;
    const auto type = [&](PlotCoord p) {
        return map.View(map.grid.GetPlotIndex(p)).GetTerrainClassType(map.terrain_classes);
    };
    const auto previous = type(from->location());
    return previous == type(to.location());
}

// Linux XP2 RVA 0x2d1a830
bool TerritoryBuilder::JoinTerritory(movement::PathNode& node, Id event) {
    if (event == 3) AddPlotToTerritory(Territories::Edit(EditParent()), *current, node.location());
    return true;
}

// Linux XP2 RVA 0x2d1b300
void TerritoryBuilder::AddPlotToTerritory(Territories& sites, Territory& t, PlotCoord p) const {
    if (sites.GetAtPlot(p)) return;
    sites.SetAtPlot(p, t);
    t.ChangePlotCount(1);
    t.ChangeCentroid(p);
    const auto i = parent->grid.GetPlotIndex(p);
    const auto view = parent->View(i);
    const auto& rules = parent->build.yields;
    const auto& plot = rules.plots.at(i);
    if (parent->build.game.IsCoastalLand(view.plot, -1)) {
        t.ChangeCoastalPlotCount(1);
        if (plot.IsHills(rules.defs) || stats::IsMountain(plot))
            t.ChangeCoastalHillMountainCount(1);
    }
    if (view.IsNEOfRiver() || view.IsWOfRiver() || view.IsNWOfRiver())
        t.ChangeRiverEdgeCount(1);
    if (plot.IsNaturalWonder(rules.defs)) {
        const auto* layout = view.GetFeatureLayout();
        if (!layout || GetLowestPlotIndex(*layout) == i) {
            t.ChangeNaturalWonderCount(1);
            t.ChangeFeatureCount(plot.feature, 1);
        }
    } else if (plot.feature != -1) {
        t.ChangeFeatureCount(plot.feature, 1);
    }
    auto bounds = t.GetBoundaries();
    bounds.north = std::max(bounds.north, p.y);
    bounds.south = std::min(bounds.south, p.y);
    bounds.east = std::max(bounds.east, p.x);
    bounds.west = std::min(bounds.west, p.x);
    t.SetBoundaries(bounds);
}

// Linux XP2 RVA 0x2d1abc0
void TerritoryBuilder::BuildBodiesOfWater() {
    auto& map = EditParent();
    const auto& rules = map.build.yields;
    Hex::DynamicHexGrid<Hex::HexGridData<CachedPlotData>> water;
    const auto [width, height] = map.grid.GetGridDimensions();
    water.Resize({width, height});
    water.SetWrapX(map.grid.IsWrapX());
    for (Id i = 0; i < Id(water.size()); ++i) {
        const auto p = map.grid.GetPlotXY(i);
        const FGXInt2 pos(p.x, p.y);
        if (rules.plots.at(i).IsWater(rules.defs)) {
            const auto* mass = map.landmasses.Get(map.build.game.plots.at(i).landmass);
            if (!mass) throw std::logic_error("water plot requires a landmass");
            water.GetValue(pos).iLandmassID = mass->GetID();
        } else {
            water.GetValue(pos).iLandmassID = -1;
        }
    }

    const auto build = [&](Id id, bool lake) {
        auto& sites = Territories::Edit(parent);
        auto* t = sites.Add();
        t->Initialize(t->GetID(), TerrainClass::water, rules.defs);
        if (lake) t->SetIsLake(true);
        else t->SetIsSea(true);
        for (int y = 0; y < height; ++y)
            for (int x = 0; x < width; ++x)
                if (water.GetValueFromIndex(x, y).iLandmassID == id)
                    AddPlotToTerritory(sites, *t, {x, y});
    };
    struct WaterRegion { Id id, plots; };
    std::vector<WaterRegion> seas;
    for (const auto& mass : map.GetLandmasses().GetLandmasses().entries) {
        if (!mass || !mass->IsWater()) continue;
        if (map.terrain.land.LandmassIsLake(true, mass->GetPlotCount())) build(mass->GetID(), true);
        else seas.push_back({mass->GetID(), mass->GetPlotCount()});
    }
    map_generation::sort_map_rows(seas, [](const WaterRegion& a, const WaterRegion& b) {
        return a.plots > b.plots;
    });
    OceanSplitter splitter(*this);
    for (auto region : seas)
        if (!splitter.SubdivideLandmassIntoTerritories(region.id)) build(region.id, false);
}

// Linux XP2 RVA 0x2d1a910
void TerritoryBuilder::Recalculate() {
    Territories::Edit(EditParent()).Reset();
    Calculate();
}

// Linux XP2 RVA 0x2d1a940
void TerritoryBuilder::Calculate() {
    BuildBodiesOfWater();
    const auto count = Id(parent->grid.GetPlotCount());
    auto delegates = movement::BindCallbacks(*this);
    finder->SetValidDelegate(std::move(delegates.valid));
    finder->SetNotifyListDelegate(std::move(delegates.notify_list));
    auto& sites = Territories::Edit(EditParent());
    for (Id i = 0; i < count; ++i) {
        const auto* p = parent->grid.GetPlot(i);
        if (!p) continue;
        auto* t = sites.EditAtPlot(i);
        if (!t) {
            t = sites.Add();
            const auto type = parent->View(i).GetTerrainClassType(parent->terrain_classes);
            t->Initialize(t->GetID(), TerrainClass(type), parent->build.yields.defs);
            // Already assigned when the seed closes, so it contributes no counts.
            sites.SetAtPlot(i, *t);
            current = t;
            finder->GenerateInstancePath(nullptr, p->location, {-1, -1}, 0, false);
            terrain::TerritoryBoundaries bounds;
            bounds.east = bounds.west = p->GetX();
            bounds.north = bounds.south = p->GetY();
            t->SetBoundaries(bounds);
        } else {
            auto bounds = t->GetBoundaries();
            if (p->GetX() < bounds.west) bounds.west = p->GetX();
            else if (p->GetX() > bounds.east) bounds.east = p->GetX();
            else if (p->GetY() < bounds.south) bounds.south = p->GetY();
            else if (p->GetY() > bounds.north) bounds.north = p->GetY();
            t->SetBoundaries(bounds);
        }
    }
}

// Linux XP2 RVA 0x2d1cf70
OceanSplitter::MarkData::MarkData() : mark(0) {}

// Linux XP2 RVA 0x2d1d090
OceanSplitter::MarkData::MarkData(Mark value) : mark(value) {}

// Linux XP2 RVA 0x2d1d050
OceanSplitter::FloodFillNode::FloodFillNode() : axial{} {}

// Linux XP2 RVA 0x2d1bfc0
OceanSplitter::OceanSplitter(TerritoryBuilder& owner)
    : builder(owner), map(owner.EditParent()) {
    const auto [width, height] = map.grid.GetGridDimensions();
    const bool wrap = map.grid.IsWrapX();
    for (auto* grid : {&terrain, &temp_a, &temp_b}) {
        grid->Resize({width, height});
        grid->SetWrapX(wrap);
    }
    stack.resize(terrain.size());
    singular_points.resize(terrain.size());
}

// Linux XP2 RVA 0x2d1cca0
OceanSplitter::~OceanSplitter() = default;

namespace {
// Host HEXVec_i::TRANSLATIONS and TRANSLATIONS_CLOCKWISE in Hexspace order.
constexpr int translations[] = {0, 4, 2, 3, 1, 5};
constexpr int clockwise[] = {0, 5, 4, 3, 2, 1};

PlotCoord step(PlotCoord h, int d) {
    return {h.x + Hexspace::Direction::X(d), h.y + Hexspace::Direction::Y(d)};
}
} // namespace

PlotCoord OceanSplitter::axial_at(int i) const {
    const auto p = map.grid.GetPlotXY(i);
    const auto hex = terrain.ToHexFromGrid({p.x, p.y});
    return {hex.i, hex.j};
}

int OceanSplitter::index_at(PlotCoord h) const {
    // The queue keeps the unwrapped hex. Only lookups normalize X.
    const auto pos = terrain.ToIndexFromHex({h.x, h.y});
    return terrain.IsIndexValid(pos) ? map.grid.GetPlotIndex(pos.i, pos.j) : -1;
}

// Linux XP2 RVA 0x2d1d0a0
unsigned OceanSplitter::MarkLandmass(MarkGrid& grid, Mark mark, Id id) const {
    // Linux XP2 RVA 0x2d1de30
    const auto matches = [&](Id i) {
        const auto* mass = map.landmasses.Get(map.build.game.plots.at(i).landmass);
        return mass && mass->GetID() == id;
    };
    unsigned count = 0;
    for (Id i = 0; i < Id(grid.size()); ++i) {
        if (!matches(i)) continue;
        grid[i].mark = mark;
        ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2d1dab0
unsigned OceanSplitter::MarkImpassable(MarkGrid& grid, Mark mark) const {
    // Linux XP2 RVA 0x2d1de90
    const auto matches = [&](Id i) {
        return temp_a[i].mark != 0xfe && teleport_operations::IsImpassable(map.build.yields.plots.at(i));
    };
    unsigned count = 0;
    for (Id i = 0; i < Id(grid.size()); ++i) {
        if (!matches(i)) continue;
        grid[i].mark = mark;
        ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2d1d160
void OceanSplitter::CopyMarkGrid(MarkGrid& dst, const MarkGrid& src) const {
    std::copy_n(src.begin(), dst.size(), dst.begin());
}

// Linux XP2 RVA 0x2d1d540
bool OceanSplitter::FindMark(PlotCoord& axial, const MarkGrid& grid, Mark mark) const {
    const auto it = std::ranges::find(grid, mark, &MarkData::mark);
    if (it == grid.end()) return false;
    axial = axial_at(Id(it - grid.begin()));
    return true;
}

// Linux XP2 RVA 0x2d1da10
unsigned OceanSplitter::CountMark(const MarkGrid& grid, unsigned mark) const {
    return std::ranges::count(grid, mark, &MarkData::mark);
}

// Linux XP2 RVA 0x2d1d950
unsigned OceanSplitter::ReplaceMark(MarkGrid& grid, Mark old, Mark replacement) const {
    unsigned count = 0;
    for (auto& cell : grid) {
        if (cell.mark != old) continue;
        cell.mark = replacement;
        ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2d1d600
void OceanSplitter::SetFloodfillSeedLocation(unsigned pos, PlotCoord h, MarkGrid& grid, Mark mark) {
    auto& seed = stack.at(pos);
    seed.axial = h;
    seed.distance = 0;
    const HEXVec_i hex(h.x, h.y);
    if (!grid.IsPositionValid(hex)) throw std::out_of_range("ocean seed");
    grid.SetValue(hex, MarkData(mark));
}

// Linux XP2 RVA 0x2d1d1b0
unsigned OceanSplitter::AppendFloodfillSeedLocationsFromMarkBoundary(
    unsigned start, Mark first, Mark second, MarkGrid& grid, Mark mark) {
    for (Id i = 0; i < Id(grid.size()); ++i) {
        if (grid[i].mark != first) continue;
        const auto h = axial_at(i);
        for (int d : translations) {
            const auto j = index_at(step(h, d));
            if (j < 0 || grid[j].mark != second) continue;
            SetFloodfillSeedLocation(start++, h, grid, mark);
            break;
        }
    }
    return start;
}

unsigned OceanSplitter::flood(MarkGrid& grid, unsigned tail, Mark old, int range, bool collect) {
    unsigned points = 0;
    for (unsigned head = 0; head < tail; ++head) {
        const auto& node = stack.at(head);
        if (node.distance + 1 >= range) break;
        const auto prev = tail;
        for (int d : translations) {
            const auto h = step(node.axial, d);
            const auto i = index_at(h);
            if (i < 0 || grid[i].mark != old) continue;
            grid[i].mark = grid[index_at(node.axial)].mark;
            auto& next = stack.at(tail++);
            next.axial = h;
            next.distance = node.distance + 1;
        }
        if (collect && tail == prev && node.distance > 0)
            singular_points[points++] = node;
    }
    return collect ? points : tail;
}

// Linux XP2 RVA 0x2d1d390
unsigned OceanSplitter::ExecuteFloodfillWithRange(MarkGrid& grid, unsigned seeds, int range, Mark old) {
    return flood(grid, seeds, old, range, false);
}

// Linux XP2 RVA 0x2d1d660
unsigned OceanSplitter::ExecuteFloodfill(MarkGrid& grid, unsigned seeds, Mark old) {
    return flood(grid, seeds, old, std::numeric_limits<int>::max(), false);
}

// Linux XP2 RVA 0x2d1db60
unsigned OceanSplitter::FindSingularPoints(MarkGrid& grid, unsigned seeds, Mark old) {
    return flood(grid, seeds, old, std::numeric_limits<int>::max(), true);
}

// Linux XP2 RVA 0x2d1d820
void OceanSplitter::BuildTerritoryFromMark(const MarkGrid& grid, Mark mark, bool sea) {
    auto& sites = Territories::Edit(map);
    auto* t = sites.Add();
    t->Initialize(t->GetID(), TerrainClass::water, map.build.yields.defs);
    t->SetIsSea(sea);
    for (Id i = 0; i < Id(grid.size()); ++i)
        if (grid[i].mark == mark) builder.AddPlotToTerritory(sites, *t, map.grid.GetPlotXY(i));
}

// Linux XP2 RVA 0x2d1c140
bool OceanSplitter::SubdivideLandmassIntoTerritories(Id id) {
    constexpr Mark water = 0xff, outside = 0xfe, fringe = 0xfd, deep = 0xfc,
                   margin = 0xfb, shallow = 0xfa;
    terrain.SetAll(MarkData(outside));
    if (!MarkLandmass(terrain, water, id)) return false;
    auto& grid = temp_a;
    CopyMarkGrid(grid, terrain);

    auto boundary = [&](Mark first, Mark second, Mark mark, unsigned start = 0) {
        return AppendFloodfillSeedLocationsFromMarkBoundary(start, first, second, grid, mark);
    };
    auto paint = [&](PlotCoord h, Mark old, Mark mark) {
        SetFloodfillSeedLocation(0, h, grid, mark);
        return ExecuteFloodfill(grid, 1, old);
    };
    PlotCoord h{};
    // Remove tiny deep pockets and expand back through the coastal fringe.
    ExecuteFloodfillWithRange(grid, boundary(water, outside, fringe), 3, water);
    while (FindMark(h, grid, water))
        if (paint(h, water, deep) <= 4) paint(h, deep, fringe);
    ExecuteFloodfillWithRange(grid, boundary(fringe, deep, margin), 3, fringe);
    ExecuteFloodfillWithRange(grid, boundary(margin, fringe, water), 2, fringe);
    while (FindMark(h, grid, fringe))
        if (paint(h, fringe, shallow) <= 4) paint(h, shallow, water);

    auto seeds = boundary(margin, water, margin);
    seeds = boundary(shallow, water, shallow, seeds);
    ExecuteFloodfill(grid, seeds, water);

    // Number connected interiors first, then compete for the removed shoreline.
    boundary(shallow, outside, fringe);
    unsigned seas = 0;
    while (FindMark(h, grid, shallow)) {
        if (paint(h, shallow, Mark(seas)) <= 2) paint(h, Mark(seas), fringe);
        else if (++seas > 0xf8) break;
    }
    seeds = 0;
    for (Mark m = 0; m < seas; ++m) seeds = boundary(m, fringe, m, seeds);
    ExecuteFloodfill(grid, seeds, fringe);
    for (Mark m = 0; m < seas; ++m) {
        if (!FindMark(h, grid, m)) continue;
        BuildTerritoryFromMark(grid, m, true);
        paint(h, m, outside);
    }
    while (FindMark(h, grid, fringe)) {
        paint(h, fringe, 0);
        BuildTerritoryFromMark(grid, 0, true);
        paint(h, 0, outside);
    }

    ReplaceMark(grid, deep, water);
    ReplaceMark(grid, margin, water);
    CopyMarkGrid(terrain, grid);
    MarkImpassable(grid, 1);
    seeds = boundary(water, outside, 0);
    seeds = boundary(water, 1, 0, seeds);
    const auto points = FindSingularPoints(grid, seeds, water);
    if (!points) {
        BuildTerritoryFromMark(grid, 0, true);
        return true;
    }

    // Keep distant terminal nodes as ocean centers, including impassable
    // tiles in the restored grid for the second expansion.
    CopyMarkGrid(grid, terrain);
    for (unsigned i = 0; i < points; ++i) {
        const auto& point = singular_points[i];
        if (point.distance >= 4) grid[index_at(point.axial)].mark = 0;
    }
    Mark limit = 1;
    while (FindMark(h, grid, 0)) paint(h, 0, limit++);
    seeds = 0;
    for (Id i = 0; i < Id(grid.size()); ++i)
        if (grid[i].mark < limit) SetFloodfillSeedLocation(seeds++, axial_at(i), grid, grid[i].mark);

    const auto ends = FindSingularPoints(grid, seeds, water);
    // Merge adjacent labels at short dead ends in clockwise order.
    for (unsigned i = 0; i < ends; ++i) {
        const auto& point = singular_points[i];
        if (point.distance > 2) break;
        const auto mark = grid[index_at(point.axial)].mark;
        if (mark >= limit) continue;
        for (int d : clockwise) {
            const auto j = index_at(step(point.axial, d));
            if (j < 0 || grid[j].mark >= limit || grid[j].mark == mark) continue;
            paint(point.axial, grid[j].mark, mark);
        }
    }
    for (unsigned m = 1; m < limit; ++m)
        if (CountMark(grid, m)) BuildTerritoryFromMark(grid, Mark(m), false);
    return true;
}

} // namespace c6::map

namespace c6::map {

// XP2 pending 0x2d1a280
const GameCore::Map::Territory::Builder & TerritoryBuilder::Get() {
    /* XP2 assembly
    0x2d1a280: push   rax
    0x2d1a281: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d1a286: lea    rdi,[rax+0x8]
    0x2d1a28a: mov    rax,QWORD PTR [rip+0xe04aaf]        # 3b1ed40 <GameCore::Map::Territory::Builder::ms_uiComponentIndex-0xe1854>
    0x2d1a291: mov    esi,DWORD PTR [rax]
    0x2d1a293: call   1e438f0 <CoreComponentContainer<GameCore::Map::Component::IInstance>::GetComponentByIndex(unsigned int) const@plt>
    0x2d1a298: pop    rcx
    0x2d1a299: ret
    */
    ::xp2::unimplemented(0x2d1a280);
}

// XP2 pending 0x2d1a2e0
GameCore::Map::Territory::Builder & TerritoryBuilder::Edit() {
    /* XP2 assembly
    0x2d1a2e0: push   rax
    0x2d1a2e1: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d1a2e6: lea    rdi,[rax+0x8]
    0x2d1a2ea: mov    rax,QWORD PTR [rip+0xe04a4f]        # 3b1ed40 <GameCore::Map::Territory::Builder::ms_uiComponentIndex-0xe1854>
    0x2d1a2f1: mov    esi,DWORD PTR [rax]
    0x2d1a2f3: call   1e5e090 <CoreComponentContainer<GameCore::Map::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x2d1a2f8: pop    rcx
    0x2d1a2f9: ret
    */
    ::xp2::unimplemented(0x2d1a2e0);
}

// XP2 pending 0x2d1a340
void TerritoryBuilder::RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc) {
    /* XP2 assembly
    0x2d1a340: push   r15
    0x2d1a342: push   r14
    0x2d1a344: push   r12
    0x2d1a346: push   rbx
    0x2d1a347: sub    rsp,0x38
    0x2d1a34b: mov    rbx,rsi
    0x2d1a34e: mov    r14,rdi
    0x2d1a351: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d1a356: mov    r15,rax
    0x2d1a359: mov    r12,rsp
    0x2d1a35c: mov    rdi,r12
    0x2d1a35f: mov    rsi,rbx
    0x2d1a362: call   1ef9d80 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::function(std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)> const&)@plt>
    0x2d1a367: mov    rdi,r15
    0x2d1a36a: mov    rsi,r14
    0x2d1a36d: mov    rdx,r12
    0x2d1a370: call   1f8a6f0 <GameCore::Map::IInstance::RegisterComponent(char const*, std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>)@plt>
    0x2d1a375: mov    rcx,QWORD PTR [rip+0xe049c4]        # 3b1ed40 <GameCore::Map::Territory::Builder::ms_uiComponentIndex-0xe1854>
    0x2d1a37c: mov    DWORD PTR [rcx],eax
    0x2d1a37e: mov    rdi,rsp
    0x2d1a381: call   1f8dba0 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::~function()@plt>
    0x2d1a386: add    rsp,0x38
    0x2d1a38a: pop    rbx
    0x2d1a38b: pop    r12
    0x2d1a38d: pop    r14
    0x2d1a38f: pop    r15
    0x2d1a391: ret
    0x2d1a392: mov    rbx,rax
    0x2d1a395: mov    rdi,rsp
    0x2d1a398: call   1f8dba0 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::~function()@plt>
    0x2d1a39d: mov    rdi,rbx
    0x2d1a3a0: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2d1a340);
}

// XP2 pending 0x2d1a3b0
GameCore::Map::Territory::Builder * TerritoryBuilder::CreateComponent(GameCore::Map::IInstance * pkParent) {
    /* XP2 assembly
    0x2d1a3b0: push   rbp
    0x2d1a3b1: push   r14
    0x2d1a3b3: push   rbx
    0x2d1a3b4: mov    rbp,rdi
    0x2d1a3b7: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d1a3bc: mov    r14d,eax
    0x2d1a3bf: lea    rdx,[rip+0x269d61]        # 2f84127 <typeinfo name for GameCore::Map::Terrain::Builder::GetClosestWater(GameCore::PlotCoord, GameCore::Map::Terrain::Builder::WaterSearchOptions, int) const::$_1+0x257>
    0x2d1a3c6: mov    edi,0x38
    0x2d1a3cb: mov    ecx,0x1d
    0x2d1a3d0: mov    r8d,0x33
    0x2d1a3d6: xor    r9d,r9d
    0x2d1a3d9: mov    esi,r14d
    0x2d1a3dc: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d1a3e1: mov    rbx,rax
    0x2d1a3e4: mov    rdi,rbx
    0x2d1a3e7: mov    rsi,rbp
    0x2d1a3ea: call   1ee0bd0 <GameCore::Map::Territory::Builder::Builder(GameCore::Map::IInstance*)@plt>
    0x2d1a3ef: mov    rax,rbx
    0x2d1a3f2: pop    rbx
    0x2d1a3f3: pop    r14
    0x2d1a3f5: pop    rbp
    0x2d1a3f6: ret
    0x2d1a3f7: mov    rbp,rax
    0x2d1a3fa: lea    rdx,[rip+0x269d26]        # 2f84127 <typeinfo name for GameCore::Map::Terrain::Builder::GetClosestWater(GameCore::PlotCoord, GameCore::Map::Terrain::Builder::WaterSearchOptions, int) const::$_1+0x257>
    0x2d1a401: mov    ecx,0x1d
    0x2d1a406: mov    r8d,0x33
    0x2d1a40c: xor    r9d,r9d
    0x2d1a40f: mov    rdi,rbx
    0x2d1a412: mov    esi,r14d
    0x2d1a415: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d1a41a: mov    rdi,rbp
    0x2d1a41d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2d1a3b0);
}

// XP2 pending 0x2d1a4c0
void TerritoryBuilder::Destruct() {
    /* XP2 assembly
    0x2d1a4c0: push   rbx
    0x2d1a4c1: mov    rbx,rdi
    0x2d1a4c4: call   1e7eaa0 <GameCore::Map::Territory::Builder::~Builder()@plt>
    0x2d1a4c9: mov    rdi,rbx
    0x2d1a4cc: pop    rbx
    0x2d1a4cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2d1a4c0);
}

} // namespace c6::map
