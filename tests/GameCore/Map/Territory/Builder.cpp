#include "TerrainFixture.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "Simulation/Components/Context.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"

namespace {

void container() {
    Fixture f;
    auto& w = f.mapInstance;
    auto& sites = GameCore::Map::Territory::Container::Edit(w);
    const auto& read = GameCore::Map::Territory::Container::Get(&w);
    check(&sites == &read && &sites == &GameCore::Map::Territory::Container::Edit(&w) && &sites == &GameCore::Map::Territory::Container::Get(w) &&
          !sites.GetCount() && sites.by_plot.empty(), "map owns empty container");
    sites.Initialize();
    auto* a = sites.Add();
    auto* sea = sites.Add();
    auto* b = sites.Add();
    auto* lake = sites.Add();
    check(a->GetID() == 0x10000 && sea->GetID() == 0x20001 && !sites.FindLargest(false),
          "slot and serial, zero sizes cannot win");
    a->Initialize(a->GetID(), TerrainClass::desert);
    b->Initialize(b->GetID(), TerrainClass::other);
    lake->Initialize(lake->GetID(), TerrainClass::water);
    sea->Initialize(sea->GetID(), TerrainClass::water);
    a->ChangePlotCount(5);
    b->ChangePlotCount(5);
    lake->ChangePlotCount(1);
    sea->ChangePlotCount(10);
    check(read.FindLargest(false) == a && read.FindLargest(true) == sea &&
          read.GetLandCount() == 2 && sites.GetCount() == 4, "water filter and first tie");
    check(sites.GetCountOfSize(5, false) == 3 && sites.GetCountOfSize(5, true) == 2 &&
          sites.GetCountOfSize(6, true) == 0, "inclusive minimum");
    check(sites.GetSizeNthSmallest(1, false) == 10 && sites.GetSizeNthSmallest(2, false) == 5 &&
          sites.GetSizeNthSmallest(2, true) == 1 && sites.GetSizeNthSmallest(3, true) == -1 &&
          sites.GetSizeNthSmallest(5, false) == -1, "descending and water-only rank");
    lake->ChangePlotCount(-4);
    check(sites.GetSizeNthSmallest(2, true) == -3 && sites.GetSizeNthSmallest(1, true) == 10,
          "negative plot count sorts below positive counts");
    lake->ChangePlotCount(4);
    sites.SetAtPlot(1, sea);
    check(read.GetAtPlot({1, 0}) == sea && read.GetAtPlot(1) == sea &&
          !read.GetAtPlot(-1) && !read.GetAtPlot(512) && !read.GetAtPlot(0) &&
          read.Get(1) == sea && !read.Get(-1) && sites.Get(0x90001) == sea, "const lookups");
    sites.Remove(1);
    sites.Remove(1);
    sites.Remove(99);
    check(!read.GetAtPlot(1) && sites.by_plot[1] == 0x20001 && sites.GetCount() == 3,
          "remove leaves the plot ID");
    Id i = 99;
    check(read.First(i, false) == a && i == 1 && read.Next(i, false) == b && i == 3 &&
          read.Next(i, false) == lake && !read.Next(i, false) && i == 4, "forward holes");
    check(sites.First(i, true) == lake && i == 2 && sites.Next(i, true) == b &&
          sites.Next(i, true) == a && !sites.Next(i, true) && i == -1, "reverse holes");
    check(read.First(i, true) == lake && read.Next(i, true) == b &&
          sites.First(i, false) == a && sites.Next(i, false) == b, "both overloads");
    auto* replacement = sites.Add();
    check(replacement->id == 0x50001 && read.GetAtPlot(1) == replacement, "reused low slot");
    sites.Reset();
    check(sites.Add()->GetID() == 0x10000, "reset restarts serial");
}

void registry_lifetime() {
    using Builder = GameCore::Map::Territory::Builder;
    Fixture f;
    Components::Context context;
    GameCore::XP2::Game::Instance owner(context, {}, f.config, f.map_rng, f);
    auto& world = f.mapInstance;
    auto& sites = world.EditTerritories();
    auto& builder = Builder::Edit(world);
    auto* first = sites.Add();
    owner.state->game.map = &f.map;
    owner.state->game.map_instance = &world;
    f.game.components = &owner;
    owner.map = owner.CreateMap();
    auto& registry = *owner.map;
    registry.RegisterComponents();
    registry.CreateComponents();
    check(&sites == &world.EditTerritories() && &builder == &Builder::Get(world) &&
          sites.Get(first->GetID()) == first && &builder.GetParent() == &world &&
          sites.parent == &registry && builder.parent == &registry &&
          registry.GetComponentByIndex(registry.territories_index) == &sites &&
          registry.GetComponentByIndex(registry.territory_builder_index) == &builder,
          "registration takes ownership of existing territory state without replacing live objects");
    auto& signal = f.game.GetSignals().map_generation_complete;
    world.InitializeComponents();
    check(sites.by_plot.size() == f.map.GetPlotCount() && sites.GetCount() == 1 &&
          builder.finder && !signal.Empty(), "registry initializes the shared territory components");
    const auto& archive = GameCore::Map::Feature::Manager::Get(registry).m_syncArchive;
    check(std::ranges::all_of(archive.variables, [](const auto& field) { return field.dirty; }),
          "native feature initialization resets each archive field");
    world.UninitializeComponents();
    check(signal.Empty() && !sites.GetCount() && sites.by_plot.empty(), "registered territory shutdown");
    world.InitializeComponents();
    check(!signal.Empty(), "registered builder resubscribes on initialization");
    owner.map.reset();
    check(signal.Empty(), "virtual builder deletion unsubscribes");
    std::unique_ptr<GameCore::Map::Component::IInstance> direct{Builder::CreateComponent(&f.map)};
    check(direct->parent == &f.map && !dynamic_cast<Builder&>(*direct).finder, "direct builder factory");
}

void lifecycle() {
    Fixture f;
    auto& w = f.mapInstance;
    f.game.map_instance = &w;
    auto& b = GameCore::Map::Territory::Builder::Edit(f.game);
    check(&b == &GameCore::Map::Territory::Builder::Get(f.game) && &b == &GameCore::Map::Territory::Builder::Edit(w),
          "current map owns the shared builder");
    auto& signal = f.game.GetSignals().map_generation_complete;
    check(&b == &GameCore::Map::Territory::Builder::Get(w) && &b == &GameCore::Map::Territory::Builder::Get(&w) &&
          &b == &GameCore::Map::Territory::Builder::Edit(&w) && &b.EditParent() == &w && &b.GetParent() == &w &&
          !b.finder && signal.Empty(), "builder component and parent");
    {
        GameCore::Map::Territory::Builder temporary(w);
        temporary.Initialize(w);
        check(!signal.Empty(), "subscribe on initialize");
    }
    check(signal.Empty(), "destructor unsubscribes");
    w.InitializeComponents();
    auto* finder = b.finder.get();
    check(finder && finder->GetWidth() == 32 && finder->GetHeight() == 16, "pathfinder dimensions");
    finder->path.destination = {3, 5};
    check(b.PathDest({3, 5}) && !b.PathDest({4, 5}) && !b.PathDest({3, 4}), "both coordinates");
    finder->force_reset = false;
    b.Initialize(w);
    check(finder == b.finder.get() && finder->force_reset, "reuse and reset");
    auto& sites = w.EditTerritories();
    w.terrain_classes = {0, 1};
    f.terrain_at(3, 1);
    b.OnMapGenerationComplete(0);
    check(!sites.GetCount(), "unrelated map source");
    signal.Emit(0x1386bf43);
    check(sites.GetCount() == 2 && sites.Get(0)->plots == 510 &&
          sites.GetAtPlot(3)->plots == 0 && sites.GetAtPlot(3)->centroid == PlotCoord{-1, -1} &&
          sites.GetAtPlot(3)->primary == TerrainClass::mountain, "assigned seeds do not contribute");
    auto* a = sites.Get(0);
    a->ChangePlotCount(9);
    b.Reset();
    b.OnMapGenerationComplete(0x19a71e52);
    check(a->plots == 519, "reset is empty and existing territories survive generation");
    sites.Reset();
    b.OnMapGenerationComplete(0x19a71e52);
    check(sites.GetCount() == 2 && sites.Get(0)->plots == 510, "world builder source");
    b.Uninitialize();
    check(signal.Empty() && b.finder.get() == finder, "uninitialize keeps search");
    w.UninitializeComponents();
    check(!f.gameplay.calls && !f.map_rng.calls, "no generation draws");
}

void plots() {
    Fixture f;
    auto& w = f.mapInstance;
    auto& sites = w.EditTerritories();
    auto& b = w.TerritoryBuilder();
    w.InitializeComponents();
    w.terrain_classes = {0, 1, 1};
    GameCore::Pathfinder::WorkingNode first{2, 1}, second{3, 1}, third{4, 1};
    f.terrain_at(34, 1);
    f.terrain_at(35, 2);
    check(b.TerritoryValid(nullptr, first) && b.TerritoryValid(&first, second) &&
          !b.TerritoryValid(&first, third), "same class across different terrain");
    f.defs.terrains[1].hills = true;
    f.cities.plots[33].water = true;
    f.cities.plots[33].landmass = 7;
    f.cities.landmass_sizes[7] = 10;
    f.b.edges[34].rivers = 7;
    f.defs.features[1].natural_wonder = true;
    f.harvest.layouts[1].Add(35);
    f.harvest.layouts[1].Add(34);
    for (Id i : {34, 35}) {
        f.yields.plots[i].feature = 1;
        f.harvest.feature_plots[i].layout = 1;
    }
    f.yields.plots[36].feature = 3;
    auto* t = b.current = sites.Add();
    t->Initialize(t->id, TerrainClass::other);
    check(b.JoinTerritory(first, 2) && !t->plots && b.JoinTerritory(first, 3) &&
          !b.TerritoryValid(nullptr, first) && !b.TerritoryValid(&second, first), "only closed nodes join");
    b.AddPlotToTerritory(&sites, t, first.location());
    b.AddPlotToTerritory(&sites, t, second.location());
    b.AddPlotToTerritory(&sites, t, third.location());
    check(t->plots == 3 && t->centroid == PlotCoord{3, 1} && t->coastal == 1 &&
          t->coastal_rough == 1 && t->river_edges == 1 && t->natural_wonders == 1 &&
          t->GetFeatureCount(GameCore::FeatureTypes(1)) == 1 && t->GetFeatureCount(GameCore::FeatureTypes(3)) == 1 && t->total_features == 2,
          "unique plots, coastal hill, river flags and lowest wonder plot");
    check(t->boundaries.east == 4 && t->boundaries.north == 1 &&
          !t->boundaries.south && !t->boundaries.west, "bounds include initial zeros");
}

void marks() {
    Fixture f;
    auto& w = f.mapInstance;
    w.InitializeComponents();
    auto* mass = w.EditLandmasses().Add();
    mass->Initialize(mass->GetID(), true);
    for (Id i : {32, 63, 68}) f.cities.plots[i].landmass = mass->GetID();
    f.yields.plots[32].impassable = f.yields.plots[33].impassable = true;
    {
        using Splitter = Map::OceanSplitter;
        Splitter s(w.TerritoryBuilder());
        Splitter::FloodFillNode node;
        check(Splitter::MarkData{}.mark == 0 && Splitter::MarkData(255).mark == 255 &&
              node.axial == PlotCoord{0, 0} && &s.builder == &w.TerritoryBuilder() && &s.map == &w &&
              s.terrain.size() == 512 && s.stack.size() == 512 && s.singular_points.size() == 512 &&
              s.temp_b.size() == 512 && s.CountMark(s.temp_a, 0) == 512, "splitter storage");
        check(!s.SubdivideLandmassIntoTerritories(-1) && !w.EditTerritories().GetCount() &&
              s.CountMark(s.terrain, 254) == 512, "absent mass leaves outside marks");
        check(s.MarkLandmass(s.terrain, 255, mass->GetID()) == 3 &&
              s.CountMark(s.terrain, 511) == 0, "match resolved ID and compare full count argument");
        s.CopyMarkGrid(s.temp_a, s.terrain);
        check(s.MarkImpassable(s.temp_a, 1) == 1 && s.temp_a[32].mark == 1 &&
              s.temp_a[33].mark == 254 && s.terrain[32].mark == 255, "impassable excludes outside");
        PlotCoord h{};
        check(s.ReplaceMark(s.temp_a, 255, 7) == 2 && s.FindMark(h, s.temp_a, 7) &&
              h == PlotCoord{31, 1} && !s.FindMark(h, s.temp_a, 255) && h == PlotCoord{31, 1},
              "row order and unchanged output on miss");
        s.BuildTerritoryFromMark(s.temp_a, 7, false);
        s.BuildTerritoryFromMark(s.temp_a, 1, true);
    }
    auto& sites = w.EditTerritories();
    check(sites.GetAtPlot(63) == sites.GetAtPlot(68) && sites.Get(0)->plots == 2 &&
          sites.Get(0)->primary == TerrainClass::water && !sites.Get(0)->IsSea() &&
          sites.GetAtPlot(32)->IsSea() && !sites.GetAtPlot(33), "territories outlive splitter");
}

void flood() {
    Fixture f;
    auto& w = f.mapInstance;
    Map::OceanSplitter s(w.TerritoryBuilder());
    auto& g = s.temp_a;
    s.SetFloodfillSeedLocation(0, {0, 0}, g, 9);
    check(s.ExecuteFloodfillWithRange(g, 1, 1, 0) == 1 &&
          s.ExecuteFloodfillWithRange(g, 1, 2, 0) == 5 && g[31].mark == 9 &&
          s.stack[1].axial == PlotCoord{0, 1} && s.stack[2].axial == PlotCoord{-1, 0} &&
          s.stack[3].axial == PlotCoord{1, 0} && s.stack[4].axial == PlotCoord{-1, 1} &&
          s.stack[4].distance == 1, "exclusive range, X seam, clipped Y and native direction order");
    s.SetFloodfillSeedLocation(0, {5, 0}, g, 2);
    s.SetFloodfillSeedLocation(1, {7, 0}, g, 3);
    check(!s.ExecuteFloodfill(g, 0, 0) && s.ExecuteFloodfill(g, 2, 0) == 507 &&
          g[6].mark == 2 && g[7].mark == 3 && !s.CountMark(g, 0), "first seed wins ties");
    std::ranges::fill(g, Map::OceanSplitter::MarkData{});
    for (Id i : {0, 1, 2, 3, 4}) g[i].mark = 8;
    g[31].mark = 5;
    g[5].mark = 6;
    auto n = s.AppendFloodfillSeedLocationsFromMarkBoundary(0, 8, 5, g, 1);
    n = s.AppendFloodfillSeedLocationsFromMarkBoundary(n, 8, 6, g, 2);
    check(n == 2 && s.stack[0].axial == PlotCoord{0, 0} && s.stack[1].axial == PlotCoord{4, 0} &&
          !s.stack[1].distance && g[0].mark == 1 && g[4].mark == 2, "append both boundaries");
    check(s.FindSingularPoints(g, n, 8) == 2 && s.singular_points[0].axial == PlotCoord{3, 0} &&
          s.singular_points[0].distance == 1 && s.singular_points[1].axial == PlotCoord{2, 0} &&
          s.singular_points[1].distance == 2 && !s.FindSingularPoints(g, n, 8) &&
          !s.FindSingularPoints(g, 0, 8), "only non-seed nodes without new neighbors qualify");
}

void oceans() {
    Fixture f;
    auto& w = f.mapInstance;
    w.InitializeComponents();
    auto* mass = w.EditLandmasses().Add();
    mass->Initialize(mass->GetID(), true);
    mass->ChangePlotCount(384);
    for (Id i = 64; i < 448; ++i) {
        f.terrain_at(i, 15);
        f.cities.plots[i].landmass = mass->GetID();
    }
    Map::OceanSplitter s(w.TerritoryBuilder());
    auto& sites = w.EditTerritories();
    check(s.SubdivideLandmassIntoTerritories(mass->GetID()) && sites.GetCount() == 1 &&
          !sites.Get(0)->IsSea() && sites.Get(0)->plots == 384 && !sites.GetAtPlot(63),
          "distant terminal rows join as one ocean");
    sites.Reset();
    for (Id i = 64; i < 448; ++i)
        f.yields.plots[i].impassable = i % 32 == 0 || i % 32 == 16;
    w.TerritoryBuilder().BuildBodiesOfWater();
    check(sites.GetCount() == 2 && !sites.Get(0)->IsSea() && !sites.Get(1)->IsSea() &&
          sites.Get(0)->plots + sites.Get(1)->plots == 384 &&
          sites.GetAtPlot(232) != sites.GetAtPlot(248) && sites.GetAtPlot(224) &&
          !f.map_rng.calls && !f.gameplay.calls, "impassable lines split centers then rejoin the flood");

    sites.Reset();
    for (Id i = 64; i < 448; ++i) f.yields.plots[i].impassable = false;
    const auto trim = [&](Id first, Id end) {
        mass->ChangePlotCount(first - end);
        for (Id i = first; i < end; ++i) {
            f.terrain_at(i, 0);
            f.cities.plots[i].landmass = -1;
        }
    };
    trim(320, 448);
    check(s.SubdivideLandmassIntoTerritories(mass->GetID()) && !sites.GetCount() &&
          s.CountMark(s.temp_a, 255) == 256, "distance three leaves no eligible ocean centers");
    trim(160, 320);
    check(s.SubdivideLandmassIntoTerritories(mass->GetID()) && sites.GetCount() == 2 &&
          sites.Get(0)->IsSea() && sites.Get(0)->plots == 96 && !sites.Get(1)->plots &&
          s.CountMark(s.temp_a, 254) == 512, "numbered sea recovers both shoreline rows");
}

void water_order() {
    Fixture f;
    auto& w = f.mapInstance;
    w.InitializeComponents();
    const auto start = [](Id i) { return 32 * (i / 3) + 10 * (i % 3); };
    for (Id i = 0; i < 29; ++i) {
        auto* m = w.EditLandmasses().Add();
        m->Initialize(m->GetID(), true);
        m->ChangePlotCount(10);
        for (Id j = start(i); j < start(i) + 10; ++j) {
            f.terrain_at(j, 15);
            f.cities.plots[j].landmass = m->GetID();
        }
    }
    auto& b = w.TerritoryBuilder();
    b.BuildBodiesOfWater();
    for (Id i = 0; i < 29; ++i)
        check(w.EditTerritories().GetAtPlot(start(i)) == w.EditTerritories().Get(2 * (28 - i)),
              "partition swaps equal regions above the 28-element cutoff");
}

void water() {
    Fixture f;
    auto& w = f.mapInstance;
    w.InitializeComponents();
    w.terrain_classes = {0};
    auto& sites = w.EditTerritories();
    auto& b = w.TerritoryBuilder();
    auto mass = [&](Id start, Id count) {
        auto* m = w.EditLandmasses().Add();
        m->Initialize(m->GetID(), true);
        m->ChangePlotCount(count);
        for (Id i = start; i < start + count; ++i) {
            f.terrain_at(i, 15);
            f.cities.plots[i].landmass = m->GetID();
        }
    };
    mass(1, 10);
    mass(15, 2);
    mass(32, 12);
    w.EditLandmasses().Publish();
    b.BuildBodiesOfWater();
    check(sites.GetCount() == 5 && sites.Get(0)->IsLake() && sites.Get(0)->plots == 2 &&
          sites.Get(1)->IsSea() && sites.Get(1)->plots == 12 && sites.Get(2)->IsSea() &&
          !sites.Get(2)->plots && sites.Get(3)->plots == 10 && sites.Get(4)->IsSea() &&
          !sites.Get(4)->plots && !sites.GetAtPlot(0), "lakes first, then seas and empty final marks");
    sites.Reset();
    b.Calculate();
    check(sites.GetCount() == 6 && sites.GetLandCount() == 1 && sites.GetAtPlot(0)->plots == 487 &&
          sites.GetAtPlot(0)->boundaries.north == 15 && sites.GetAtPlot(0)->boundaries.east == 31,
          "water before land flood");
    b.Recalculate();
    check(sites.GetCount() == 6 && sites.GetAtPlot(0)->id == 0x60005 &&
          sites.GetAtPlot(15)->plots == 2 && !f.map_rng.calls && !f.gameplay.calls,
          "recalculate clears previous records and leaves random streams untouched");
}
} // namespace

int main() {
    container();
    lifecycle();
    registry_lifetime();
    plots();
    marks();
    flood();
    oceans();
    water();
    water_order();
}
