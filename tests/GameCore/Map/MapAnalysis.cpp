#include "GameCore/Map/MapAnalysis.hpp"

#include <iostream>
#include <stdexcept>
#include <utility>

namespace {

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void region_cell_and_merge_region_lifetimes() {
    GameCore::Map::RegionCell cell;
    cell.Set({256, 512}, 768, 3);
    cell.LinkTo(4);
    cell.MakeChokePoint(1, 2);
    cell.MakeRegionNode();
    cell.MarkPruned();

    GameCore::Map::RegionCell copied(cell);
    check(copied.Center() == Simulation::Regions::Center{256, 512} && copied.Radius() == 768 &&
          copied.Order() == 1 && copied.GetLink(0) == 4 && copied.IsRegion() &&
          copied.IsChokePoint() && copied.HasBeenPruned() && copied.pairs.size() == 1,
          "RegionCell copy preserves fields and owned vectors");

    GameCore::Map::RegionCell moved(std::move(copied));
    check(moved.Center() == Simulation::Regions::Center{256, 512} && moved.Order() == 1 &&
          moved.pairs.size() == 1,
          "RegionCell move transfers owned vectors");

    const std::vector<Simulation::PlotCoord> verts{{0, 0}, {2, 0}, {1, 2}};
    GameCore::Map::MergeRegion region(verts, 0, 1, 2);
    GameCore::Map::MergeRegion region_copy(region);
    GameCore::Map::MergeRegion region_moved(std::move(region_copy));
    check(region_moved.vertices == &verts && region_moved.indices.size() == 3 &&
          region_moved.edges.size() == 3 && region_moved.triangles.size() == 1,
          "MergeRegion copy, move, and destruction manage owned geometry vectors");
}

void map_analysis_lifetimes() {
    GameCore::Map::MapAnalysis::Line line({1, 2}, {5, 6});
    line.area = 10;
    line.landmass = 20;
    line.start_area = 30;
    line.end_area = 40;
    line.chain = 3;
    line.marked = true;

    GameCore::Map::MapAnalysis::Line copied(line);
    check(copied.start == Simulation::PlotCoord{1, 2} && copied.end == Simulation::PlotCoord{5, 6} &&
          copied.area == 10 && copied.landmass == 20 && copied.start_area == 30 &&
          copied.end_area == 40 && copied.chain == 3 && copied.marked,
          "MapAnalysis::Line copy constructor preserves all fields");

    GameCore::Map::MapAnalysis::Line moved(std::move(copied));
    check(moved == line && moved.area == 10 && moved.landmass == 20 &&
          moved.chain == 3 && moved.marked,
          "MapAnalysis::Line move constructor preserves all fields");

    {
        GameCore::Map::MapAnalysis analysis;
        analysis.verts = {{0, 0}, {2, 0}, {1, 2}};
        analysis.regions.emplace_back(analysis.verts, 0, 1, 2);
        analysis.points.push_back({1, 1});
        analysis.lines.push_back(moved);
        analysis.chains.push_back(GameCore::Map::MapAnalysis::Chain{{{}, {&analysis.lines.front()}}});
        analysis.graph.emplace_back();
        analysis.graph.back().Set({128, 128}, 256, 0);
        check(analysis.chains.front().InChain(&analysis.lines.front()),
              "MapAnalysis::Chain holds line pointers and destroys cleanly");
    }
}

} // namespace

int main() {
    try {
        region_cell_and_merge_region_lifetimes();
        map_analysis_lifetimes();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2cf7a30 MapAnalysis::LogRegions

// XP2 test 0x2cf3c50 MergeRegion::LogRegion

// XP2 test 0x2cf4ec0 RegionCell::Log
