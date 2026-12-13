#include "../terrain_fixture.hpp"
#include "c6/map_instance.hpp"
#include "c6/player_events.hpp"

namespace {
using map::TerritoryBuilder;

void container() {
    Fixture f;
    map::Instance w(f.map, f.b);
    auto& sites = Territories::Edit(w);
    const auto& read = Territories::Get(&w);
    check(&sites == &read && &sites == &Territories::Edit(&w) && &sites == &Territories::Get(w) &&
          !sites.GetCount() && sites.by_plot.empty(), "map owns empty container");
    sites.Initialize();
    auto* a = sites.Add();
    auto* sea = sites.Add();
    auto* b = sites.Add();
    auto* lake = sites.Add();
    check(a->GetID() == 0x10000 && sea->GetID() == 0x20001 && !sites.FindLargest(false),
          "slot and serial, zero sizes cannot win");
    a->Initialize(a->GetID(), TerrainClass::desert, f.defs);
    b->Initialize(b->GetID(), TerrainClass::other, f.defs);
    lake->Initialize(lake->GetID(), TerrainClass::water, f.defs);
    sea->Initialize(sea->GetID(), TerrainClass::water, f.defs);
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
    sites.SetAtPlot(1, *sea);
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

void lifecycle() {
    Fixture f;
    map::Instance w(f.map, f.b);
    auto& b = TerritoryBuilder::Edit(w);
    auto& signal = f.game.GetSignals().map_generation_complete;
    check(&b == &TerritoryBuilder::Get(w) && &b == &TerritoryBuilder::Get(&w) &&
          &b == &TerritoryBuilder::Edit(&w) && &b.EditParent() == &w && &b.GetParent() == &w &&
          !b.finder && signal.Empty(), "builder component and parent");
    {
        TerritoryBuilder temporary(w);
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
    auto& sites = w.territories;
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
    map::Instance w(f.map, f.b);
    auto& sites = w.territories;
    auto& b = w.territory_builder;
    w.InitializeComponents();
    w.terrain_classes = {0, 1, 1};
    movement::PathNode first{2, 1}, second{3, 1}, third{4, 1};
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
    f.harvest.layouts[1] = {35, 34};
    for (Id i : {34, 35}) {
        f.yields.plots[i].feature = 1;
        f.harvest.feature_plots[i].layout = 1;
    }
    f.yields.plots[36].feature = 3;
    auto* t = b.current = sites.Add();
    t->Initialize(t->id, TerrainClass::other, f.defs);
    check(b.JoinTerritory(first, 2) && !t->plots && b.JoinTerritory(first, 3) &&
          !b.TerritoryValid(nullptr, first) && !b.TerritoryValid(&second, first), "only closed nodes join");
    b.AddPlotToTerritory(sites, *t, first.location());
    b.AddPlotToTerritory(sites, *t, second.location());
    b.AddPlotToTerritory(sites, *t, third.location());
    check(t->plots == 3 && t->centroid == PlotCoord{3, 1} && t->coastal == 1 &&
          t->coastal_rough == 1 && t->river_edges == 1 && t->natural_wonders == 1 &&
          t->GetFeatureCount(1) == 1 && t->GetFeatureCount(3) == 1 && t->total_features == 2,
          "unique plots, coastal hill, river flags and lowest wonder plot");
    check(t->boundaries.east == 4 && t->boundaries.north == 1 &&
          !t->boundaries.south && !t->boundaries.west, "bounds include initial zeros");
}

void water_order() {
    Fixture f;
    map::Instance w(f.map, f.b);
    w.InitializeComponents();
    std::vector<Id> ids;
    for (Id i = 0; i < 29; ++i) {
        auto* m = w.landmasses.Add();
        m->Initialize(m->GetID(), true);
        m->ChangePlotCount(10);
        ids.push_back(m->GetID());
        for (Id j = i * 10; j < i * 10 + 10; ++j) {
            f.terrain_at(j, 15);
            f.cities.plots[j].landmass = m->GetID();
        }
    }
    auto& b = w.territory_builder;
    bool missing = false;
    try { b.BuildBodiesOfWater(); }
    catch (const std::logic_error&) { missing = true; }
    check(missing && !w.territories.GetCount(), "subdivision needs a binding");
    std::vector<Id> order;
    b.subdivide = [&](TerritoryBuilder&, Id id) {
        order.push_back(id);
        return false;
    };
    b.BuildBodiesOfWater();
    std::ranges::reverse(ids);
    check(order == ids && w.territories.GetAtPlot(280)->id == 0x10000,
          "partition swaps equal regions above the 28-element cutoff");
}

void water() {
    Fixture f;
    map::Instance w(f.map, f.b);
    w.InitializeComponents();
    w.terrain_classes = {0};
    auto& sites = w.territories;
    auto& b = w.territory_builder;
    auto mass = [&](Id start, Id count) {
        auto* m = w.landmasses.Add();
        m->Initialize(m->GetID(), true);
        m->ChangePlotCount(count);
        for (Id i = start; i < start + count; ++i) {
            f.terrain_at(i, 15);
            f.cities.plots[i].landmass = m->GetID();
        }
        return m->GetID();
    };
    const auto small = mass(1, 10);
    mass(15, 2);
    const auto big = mass(32, 12);
    w.landmasses.Publish();
    std::vector<Id> order;
    b.subdivide = [&](TerritoryBuilder& owner, Id id) {
        check(&owner == &b && sites.GetAtPlot(15)->IsLake(), "lakes assigned before splitting");
        order.push_back(id);
        if (id == small) return false;
        auto* ocean = sites.Add();
        ocean->Initialize(ocean->id, TerrainClass::water, f.defs);
        for (Id i = 32; i < 44; ++i) owner.AddPlotToTerritory(sites, *ocean, f.map.GetPlotXY(i));
        return true;
    };
    b.BuildBodiesOfWater();
    check(order == std::vector{big, small} && sites.GetCount() == 3 && sites.Get(0)->plots == 2 &&
          !sites.Get(1)->IsSea() && sites.Get(1)->plots == 12 && sites.Get(2)->IsSea() &&
          sites.GetAtPlot(10)->plots == 10 && !sites.GetAtPlot(0), "split success and sea fallback");
    sites.Reset();
    b.Calculate();
    check(sites.GetCount() == 4 && sites.GetLandCount() == 1 && sites.GetAtPlot(0)->plots == 487 &&
          sites.GetAtPlot(0)->boundaries.north == 15 && sites.GetAtPlot(0)->boundaries.east == 31,
          "water before land flood");
    b.Recalculate();
    check(sites.GetCount() == 4 && sites.GetAtPlot(0)->id == 0x40003 &&
          sites.GetAtPlot(15)->plots == 2 && !f.map_rng.calls && !f.gameplay.calls,
          "recalculate clears previous records and leaves random streams untouched");
}
} // namespace

int main() {
    container();
    lifecycle();
    plots();
    water();
    water_order();
}

#if 0 // XP2 scaffold
// GameCore::Map::Territory::Builder
// XP2 test 0x2d1a280
void test_0x2d1a280() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1a280";
}
// XP2 test 0x2d1a2e0
void test_0x2d1a2e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1a2e0";
}
// XP2 test 0x2d1a340
void test_0x2d1a340() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1a340";
}
// XP2 test 0x2d1a3b0
void test_0x2d1a3b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1a3b0";
}
// XP2 test 0x2d1a4c0
void test_0x2d1a4c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1a4c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Territory::OceanSplitter
// XP2 test 0x2d1bfc0
void test_0x2d1bfc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1bfc0";
}
// XP2 test 0x2d1cca0
void test_0x2d1cca0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1cca0";
}
// XP2 test 0x2d1c140
void test_0x2d1c140() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1c140";
}
// XP2 test 0x2d1d1b0
void test_0x2d1d1b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1d1b0";
}
// XP2 test 0x2d1d600
void test_0x2d1d600() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1d600";
}
// XP2 test 0x2d1d660
void test_0x2d1d660() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1d660";
}
// XP2 test 0x2d1d390
void test_0x2d1d390() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1d390";
}
// XP2 test 0x2d1db60
void test_0x2d1db60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1db60";
}
// XP2 test 0x2d1d540
void test_0x2d1d540() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1d540";
}
// XP2 test 0x2d1da10
void test_0x2d1da10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1da10";
}
// XP2 test 0x2d1d160
void test_0x2d1d160() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1d160";
}
// XP2 test 0x2d1d950
void test_0x2d1d950() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1d950";
}
// XP2 test 0x2d1d820
void test_0x2d1d820() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1d820";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Territory::OceanSplitter::FloodFillNode
// XP2 test 0x2d1d050
void test_0x2d1d050() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1d050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Territory::OceanSplitter::MarkData
// XP2 test 0x2d1cf70
void test_0x2d1cf70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1cf70";
}
// XP2 test 0x2d1d090
void test_0x2d1d090() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1d090";
}
#endif // XP2 scaffold
