#include "GameCore/Map/Territory/Builder.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "Simulation/Components/Map.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Map/Generator/Sort.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>

namespace Simulation::Map {

using Terrain::Territory;
using Terrain::TerrainClass;

}

namespace GameCore::Map::Territory {

// Linux XP2 RVA 0x2d1a280
const Builder& Builder::Get(const Simulation::Initialization::Initializer& game) {
    return Simulation::Map::Get(game).TerritoryBuilder();
}

// Linux XP2 RVA 0x2d1a2a0
const Builder& Builder::Get(const GameCore::Map::Instance* map) { return map->TerritoryBuilder(); }

// Linux XP2 RVA 0x2d1a2c0
const Builder& Builder::Get(const GameCore::Map::Instance& map) { return map.TerritoryBuilder(); }

// Linux XP2 RVA 0x2d1a2e0
Builder& Builder::Edit(Simulation::Initialization::Initializer& game) {
    return Simulation::Map::EditInstance(game).TerritoryBuilder();
}

// Linux XP2 RVA 0x2d1a300
Builder& Builder::Edit(GameCore::Map::Instance* map) { return map->TerritoryBuilder(); }

// Linux XP2 RVA 0x2d1a320
Builder& Builder::Edit(GameCore::Map::Instance& map) { return map.TerritoryBuilder(); }

GameCore::Map::Instance& Builder::World() const {
    if (world) return *world;
    auto* registry = dynamic_cast<Simulation::Components::Map*>(parent);
    if (!registry || !registry->World()) throw std::logic_error("territory builder requires a live map");
    return *registry->World();
}

// Linux XP2 RVA 0x2d1bf00
const GameCore::Map::Instance& Builder::GetParent() const { return World(); }

// Linux XP2 RVA 0x2d1bf30
GameCore::Map::Instance& Builder::EditParent() { return World(); }

// Linux XP2 RVA 0x2d1a430
Builder::Builder(GameCore::Map::IInstance* owner) : IInstance(owner) {}

Builder::Builder(GameCore::Map::Instance& map) : Builder(&map.grid) { world = &map; }

// Linux XP2 RVA 0x2d1a480, 0x2d1a4c0
Builder::~Builder() {
    finder.reset();
    Uninitialize();
}

void Builder::Initialize(GameCore::Map::Instance& map) {
    world = &map;
    Initialize();
}

// Linux XP2 RVA 0x2d1a4e0
void Builder::Initialize() {
    auto& map = EditParent();
    const auto& grid = GetParent().grid;
    if (!grid.GetPlotCount()) return;
    Simulation::Movement::Grid dimensions{grid.GetGridWidth(), grid.GetGridHeight(), grid.IsWrapX(), grid.IsWrapY()};
    if (finder && (finder->GetWidth() != dimensions.width || finder->GetHeight() != dimensions.height))
        finder.reset();
    if (finder) {
        finder->SetWrap(dimensions.wrap_x, dimensions.wrap_y);
        finder->ForceReset();
    } else {
        finder = std::make_unique<GameCore::Pathfinder::TwoLayer>(dimensions, GameCore::Pathfinder::TwoLayer::Execution{}, this);
    }
    Uninitialize();
    if (map.game.signals)
        unsubscribe = map.game.GetSignals().map_generation_complete.Subscribe(
            [this](Simulation::Map::Hash source) { OnMapGenerationComplete(source); });
}

// Linux XP2 RVA 0x2d1a8f0
void Builder::Uninitialize() {
    if (unsubscribe) unsubscribe();
    unsubscribe = {};
}

// Linux XP2 RVA 0x2d1a900
void Builder::Reset() {}

// Linux XP2 RVA 0x2d1a8b0
void Builder::OnMapGenerationComplete(Simulation::Map::Hash source) {
    if (source != 0x19a71e52 && source != 0x1386bf43) return;
    if (Container::Edit(EditParent()).GetCount() == 0) Recalculate();
}

// Linux XP2 RVA 0x2d1a730
bool Builder::PathDest(Simulation::PlotCoord to) const {
    return finder->GetDestX() == to.x && finder->GetDestY() == to.y;
}

// Linux XP2 RVA 0x2d1a770
bool Builder::TerritoryValid(GameCore::Pathfinder::WorkingNode* from, GameCore::Pathfinder::WorkingNode& to) {
    const auto& map = GetParent();
    if (Container::Get(map).GetAtPlot(to.location())) return false;
    if (!from) return true;
    const auto type = [&](Simulation::PlotCoord p) {
        return map.View(map.grid.GetPlotIndex(p)).GetTerrainClassType(map.terrain_classes);
    };
    const auto previous = type(from->location());
    return previous == type(to.location());
}

// Linux XP2 RVA 0x2d1a830
bool Builder::JoinTerritory(GameCore::Pathfinder::WorkingNode& node, Simulation::Map::Id event) {
    if (event == 3) AddPlotToTerritory(Container::Edit(EditParent()), *current, node.location());
    return true;
}

// Linux XP2 RVA 0x2d1b300
void Builder::AddPlotToTerritory(Container& sites, Simulation::Terrain::Territory& t, Simulation::PlotCoord p) const {
    if (sites.GetAtPlot(p)) return;
    sites.SetAtPlot(p, t);
    t.ChangePlotCount(1);
    t.ChangeCentroid(p);
    const auto& map = GetParent();
    const auto i = map.grid.GetPlotIndex(p);
    const auto view = map.View(i);
    const auto& rules = map.build.yields;
    const auto& plot = rules.plots.at(i);
    if (map.build.game.IsCoastalLand(view.plot, -1)) {
        t.ChangeCoastalPlotCount(1);
        if (plot.IsHills(rules.defs) || Simulation::Stats::IsMountain(plot))
            t.ChangeCoastalHillMountainCount(1);
    }
    if (view.IsNEOfRiver() || view.IsWOfRiver() || view.IsNWOfRiver())
        t.ChangeRiverEdgeCount(1);
    if (plot.IsNaturalWonder(rules.defs)) {
        const auto* layout = view.GetFeatureLayout();
        if (!layout || layout->GetLowestPlotIndex() == unsigned(i)) {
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
void Builder::BuildBodiesOfWater() {
    auto& map = EditParent();
    const auto& rules = map.build.yields;
    Hex::DynamicHexGrid<Hex::HexGridData<CachedPlotData>> water;
    const auto [width, height] = map.grid.GetGridDimensions();
    water.Resize({width, height});
    water.SetWrapX(map.grid.IsWrapX());
    for (Simulation::Map::Id i = 0; i < Simulation::Map::Id(water.size()); ++i) {
        const auto p = map.grid.GetPlotXY(i);
        const FGXInt2 pos(p.x, p.y);
        if (rules.plots.at(i).IsWater(rules.defs)) {
            const auto* mass = map.GetLandmasses().Get(map.build.game.plots.at(i).landmass);
            if (!mass) throw std::logic_error("water plot requires a landmass");
            water.GetValue(pos).iLandmassID = mass->GetID();
        } else {
            water.GetValue(pos).iLandmassID = -1;
        }
    }

    const auto build = [&](Simulation::Map::Id id, bool lake) {
        auto& sites = Container::Edit(EditParent());
        auto* t = sites.Add();
        t->Initialize(t->GetID(), Simulation::Terrain::TerrainClass::water, rules.defs);
        if (lake) t->SetIsLake(true);
        else t->SetIsSea(true);
        for (int y = 0; y < height; ++y)
            for (int x = 0; x < width; ++x)
                if (water.GetValueFromIndex(x, y).iLandmassID == id)
                    AddPlotToTerritory(sites, *t, {x, y});
    };
    struct WaterRegion { Simulation::Map::Id id, plots; };
    std::vector<WaterRegion> seas;
    for (const auto& mass : map.GetLandmasses().GetLandmasses().entries) {
        if (!mass || !mass->IsWater()) continue;
        if (map.GetTerrainBuilder().land.LandmassIsLake(true, mass->GetPlotCount())) build(mass->GetID(), true);
        else seas.push_back({mass->GetID(), mass->GetPlotCount()});
    }
    Simulation::MapGeneration::sort_map_rows(seas, [](const WaterRegion& a, const WaterRegion& b) {
        return a.plots > b.plots;
    });
    Simulation::Map::OceanSplitter splitter(*this);
    for (auto region : seas)
        if (!splitter.SubdivideLandmassIntoTerritories(region.id)) build(region.id, false);
}

// Linux XP2 RVA 0x2d1a910
void Builder::Recalculate() {
    Container::Edit(EditParent()).Reset();
    Calculate();
}

// Linux XP2 RVA 0x2d1a940
void Builder::Calculate() {
    BuildBodiesOfWater();
    auto& map = EditParent();
    const auto count = Simulation::Map::Id(map.grid.GetPlotCount());
    auto delegates = Simulation::Movement::BindCallbacks(*this);
    finder->SetValidDelegate(std::move(delegates.valid));
    finder->SetNotifyListDelegate(std::move(delegates.notify_list));
    auto& sites = Container::Edit(EditParent());
    for (Simulation::Map::Id i = 0; i < count; ++i) {
        const auto* p = map.grid.GetPlot(i);
        if (!p) continue;
        auto* t = sites.EditAtPlot(i);
        if (!t) {
            t = sites.Add();
            const auto type = map.View(i).GetTerrainClassType(map.terrain_classes);
            t->Initialize(t->GetID(), Simulation::Terrain::TerrainClass(type), map.build.yields.defs);
            // Already assigned when the seed closes, so it contributes no counts.
            sites.SetAtPlot(i, *t);
            current = t;
            finder->GenerateInstancePath(nullptr, p->location, {-1, -1}, 0, false);
            Simulation::Terrain::TerritoryBoundaries bounds;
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

} // namespace GameCore::Map::Territory

namespace Simulation::Map {

// Linux XP2 RVA 0x2d1cf70
OceanSplitter::MarkData::MarkData() : mark(0) {}

// Linux XP2 RVA 0x2d1d090
OceanSplitter::MarkData::MarkData(Mark value) : mark(value) {}

// Linux XP2 RVA 0x2d1d050
OceanSplitter::FloodFillNode::FloodFillNode() : axial{} {}

// Linux XP2 RVA 0x2d1bfc0
OceanSplitter::OceanSplitter(GameCore::Map::Territory::Builder& owner)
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
        const auto* mass = map.GetLandmasses().Get(map.build.game.plots.at(i).landmass);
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
        return temp_a[i].mark != 0xfe && TeleportOperations::IsImpassable(map.build.yields.plots.at(i));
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
    auto& sites = GameCore::Map::Territory::Container::Edit(map);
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

} // namespace Simulation::Map

namespace GameCore::Map::Territory {

// Linux XP2 RVA 0x2d1a340
void Builder::RegisterComponent(Simulation::Components::Map& map, const char* name,
                                  Simulation::Components::MapFactory factory) {
    map.territory_builder_index = map.RegisterComponent(name, factory);
}

// Linux XP2 RVA 0x2d1a3b0
Builder* Builder::CreateComponent(GameCore::Map::IInstance* owner) {
    return new Builder(owner);
}

bool Builder::PathValid(GameCore::Pathfinder::WorkingNode* from, GameCore::Pathfinder::WorkingNode& to) {
    return TerritoryValid(from, to);
}

bool Builder::PathNodeAdd(GameCore::Pathfinder::WorkingNode& to, Simulation::Builder::Id event) {
    return JoinTerritory(to, event);
}

} // namespace GameCore::Map::Territory
