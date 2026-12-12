#include "c6/geometry.hpp"

#include <array>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace {

using c6::Hexspace;
using c6::Map;
using c6::PlotCoord;

constexpr auto smallest = std::numeric_limits<std::int32_t>::min();
constexpr auto largest = std::numeric_limits<std::int32_t>::max();
constexpr PlotCoord invalid{-9999, -9999};

void check(bool passed, std::string_view description) {
    if (!passed) {
        std::cerr << description << '\n';
        std::exit(1);
    }
}

void validity() {
    check(PlotCoord{-9998, -9998}.IsValid(), "Coordinates above the sentinel are valid");
    check(!PlotCoord{0, -9999}.IsValid(), "The sentinel is invalid on the y axis");
    check(!PlotCoord{-10000, 0}.IsValid(), "Coordinates below the sentinel are invalid");
    check(PlotCoord{largest, largest}.IsValid(), "Validity has no upper map bound");
}

void distance() {
    check(Hexspace::Distance(-3, -4) == 7, "Same-sign axial deltas add");
    check(Hexspace::Distance(3, -4) == 4, "Opposite-sign axial deltas take the maximum");
    check(Hexspace::Distance(largest, 1) == smallest, "Same-sign distance wraps on overflow");
    check(Map::GetPlotDistance({0, -1}, {1, 0}, 44, 26, false, false) == 1,
          "Odd negative rows use the floor of half the row");
    check(Map::GetPlotDistance(0, 0, 43, 0, 44, 26, true, false) == 1,
          "The horizontal seam connects the endpoints");
    check(Map::GetPlotDistance(43, 0, 0, 0, 44, 26, true, false) == 1,
          "The horizontal seam works in both directions");
    check(Map::GetPlotDistance(0, 0, 100, 0, 44, 26, true, false) == 56,
          "Horizontal wrap tests one map width in each direction");
    check(Map::GetPlotDistance(0, 0, 0, 25, 44, 26, false, true) == 25,
          "Vertical wrap and map height do not affect distance");
    check(Map::GetPlotDistance(1073741823, smallest, 0, 0, 0, 0, false, false) == 0,
          "The smallest row has the stock positive offset");
    check(Map::GetPlotDistance(0, 0, smallest, 1, 0, 0, false, false) == 1,
          "Opposite-sign deltas compare wrapped absolute values as signed");
    check(Map::GetPlotDistance(smallest, 1, 0, 0, 0, 0, false, false) == smallest + 1,
          "Delta order is observable when the column delta is the smallest integer");
    check(Map::GetPlotDistance(0, 0, 0, 1, smallest, 0, true, false) == 1,
          "The stock wrapping calculation uses second minus first");
    check(Map::GetPlotDistance(0, 1, 0, 0, smallest, 0, true, false) == smallest + 1,
          "Reversing the endpoints can change the stock wrapped distance on overflow");
    check(Map::GetPlotDistance(-2, -3, 0, 0, smallest, 0, true, false) == 3,
          "The stock delta order applies to negative odd rows");
}

void adjacency() {
    constexpr std::array north_edge{
        PlotCoord{0, 1}, PlotCoord{1, 0}, invalid, invalid, PlotCoord{43, 0}, PlotCoord{43, 1},
    };
    for (std::int32_t direction = 0; direction < 6; ++direction) {
        check(Map::GetAdjacentPlotCoord({0, 0}, direction, 44, 26, true, false) ==
                  north_edge[direction],
              "Each direction respects row parity and the horizontal seam");
    }
    check(Map::GetAdjacentPlotCoord(0, 1, 0, 44, 26, false, false) == PlotCoord{1, 2},
          "Northeast advances one column from an odd row");
    check(Map::GetAdjacentPlotCoord(0, 0, 3, 44, 26, true, true) == PlotCoord{43, 25},
          "Both axes can wrap independently");
    check(Map::GetAdjacentPlotCoord(44, 27, -1, 44, 26, true, true) == PlotCoord{0, 1},
          "The current coordinate is subject to positive wrapping");
    check(Map::GetAdjacentPlotCoord(-44, 0, -1, 44, 26, true, true) == invalid,
          "A negative exact multiple of the width is out of range");
    check(Map::GetAdjacentPlotCoord(0, -26, -1, 44, 26, true, true) == invalid,
          "A negative exact multiple of the height is out of range");
}

void lookup() {
    const Map cylinder(7, 4, true, false), vertical(3, 5, false, true);
    check(cylinder.IsWrapX() && !cylinder.IsWrapY() && !vertical.IsWrapX() && vertical.IsWrapY() &&
          cylinder.GetGridWidth() == 7 && cylinder.GetGridHeight() == 4 &&
          vertical.GetGridWidth() == 3 && vertical.GetGridHeight() == 5, "Independent map axes");
    const Map map(6, 4, true, true);
    check(map.GetPlotCount() == 24 && map.IsPlot(23) && !map.IsPlot(24) && !map.IsPlot(-1),
          "Index bounds use an unsigned comparison");
    check(map.IsPlot(5, 3) && !map.IsPlot(6, 0) && !map.IsPlot({-1, 2}) && !map.IsPlot({2, 4}),
          "Coordinate bounds exclude the seams even on wrapping maps");
    check(map.GetPlotIndex(-1, 1) == 5 && map.GetPlotIndex({0, largest}) == -6 &&
              map.GetPlotXY(-7) == PlotCoord{-1, -1},
          "Raw index math wraps at 32 bits and division truncates toward zero");
    check(!map.GetPlot(-1) && !map.GetPlot(24), "Checked index lookup rejects invalid indices");
    for (int i = 0; i < 24; ++i) {
        const auto* plot = map.GetPlot(i);
        check(plot && plot->index == i && plot->location == PlotCoord{i % 6, i / 6} &&
                  plot == map.GetPlot(plot->location) && plot == map.GetPlot(i % 6 + 6, i / 6 + 4),
              "Equivalent coordinates return the same map-owned plot");
    }
    check(!map.GetPlot(-9999, 0) && !map.GetPlot({0, -9999}) && map.GetPlot(-10000, 0) == map.GetPlot(2),
          "Only the exact sentinel is rejected before wrapping");
    check(!map.GetPlot(-6, 1) && !map.GetPlot(0, -4) && map.GetPlot(-7, -1) == map.GetPlot(23),
          "Negative exact multiples remain outside the map");
    check(map.GetPlot(smallest, largest) == map.GetPlot(22), "Signed remainder handles both extremes");
    for (int width : {-1, 0, largest}) {
        try {
            Map unsupported(width, 2, false, false);
            check(false, "Reject unsupported dense map sizes");
        } catch (const std::invalid_argument&) {
        }
    }
}

void deltas() {
    const Map map(6, 4, true, false);
    check(map.GetPlotAtHex(-1, 3) == map.GetPlot(18), "Axial x is converted using the target row");
    check(map.GetPlotFromDelta({0, 1}, -1, 0) == map.GetPlot(11) &&
              map.GetPlotIndexFromDelta({0, 1}, -1, 0) == -1,
          "Only the pointer lookup wraps a delta across a seam");
    check(map.GetPlotFromDeltaWithRangeCheck({0, 1}, 5, 0, 4) == nullptr &&
              map.GetPlotFromDeltaWithRangeCheck({0, 1}, -1, 0, 1) == map.GetPlot(11),
          "Range precedes wrapping and includes the limit");
    check(map.GetPlotIndexFromDeltaWithRangeCheck({0, 1}, 1, 1, 1) == -1 &&
              map.GetPlotIndexFromDeltaWithRangeCheck({0, 1}, 1, 1, 2) == 14 &&
              map.GetPlotIndexFromDelta({0, 1}, 1, -1) == 1,
          "Axial range and row parity both affect the result");
    check(Map::WrapCoordDifference(3, 6, true) == 3 && Map::WrapCoordDifference(-3, 6, true) == -3 &&
              Map::WrapCoordDifference(14, 6, true) == 8 && Map::WrapCoordDifference(-4, 6, true) == 2 &&
              Map::WrapCoordDifference(-4, 6, false) == -4,
          "Wrapping adjusts once and preserves half-width ties");
    check(Map::GetPlotDelta({0, 0}, {5, 2}, 6, 4, true, true) == PlotCoord{2, -2} &&
              Map::GetPlotDelta({0, 0}, {14, 0}, 6, 4, true, false) == PlotCoord{-2, 0},
          "Plot delta wraps before and after axial conversion and returns first minus second");
}

void direction() {
    const Map map(6, 4, true, false);
    constexpr std::array indices{13, 7, 1, 0, 11, 12};
    for (int d = 0; d < 6; ++d) {
        const auto* plot = map.GetAdjacentPlot({0, 1}, d);
        check(plot == map.GetPlot(indices[d]) && map.GetAdjacentPlotIndex(6, d) == indices[d] &&
                  map.GetDirectionToPlot({0, 1}, plot->location) == d &&
                  map.GetDirectionToPlot(6, indices[d]) == d && map.GetPlotDistance(6, indices[d]) == 1,
              "Direction and adjacency agree in all six directions across the seam");
    }
    check(map.GetAdjacentPlot(6, 0, -1) == map.GetPlot(0) &&
              map.GetAdjacentPlotLocation({6, 0}, -1) == PlotCoord{6, 0} &&
              map.GetAdjacentPlotIndex(-12, -1) == -12,
          "Direction -1 passes through raw locations and indices but still looks up the plot");
    check(!map.GetAdjacentPlot(0, 0, 2) && map.GetAdjacentPlotLocation({0, 0}, 2) == PlotCoord{0, -1} &&
              map.GetAdjacentPlotIndex(0, 2) == -6,
          "Location and index preserve off-map destinations");
    check(map.GetDirectionToPlot(0, 0, 6, 0) == -1 && map.GetDirectionToPlot(0, 0, 3, 0) == 1 &&
              map.GetDirectionToPlot(0, 0, 5, 3) == 5 && map.GetDirectionToPlot(0, 3, 5, 0) == 3,
          "Direction uses the sign of the wrapped axial difference even for distant targets");
    check(map.GetDirectionToPlot(0, smallest, 1073741823, largest) == 0,
          "Signed row comparison handles subtraction overflow");
}

void traversal() {
    const Map map(7, 7, false, false);
    std::vector<int> seen;
    const auto collect = [&](const Map::Plot* plot) { seen.push_back(plot->index); };
    map.IterateRing(3, 2, 2, collect);
    check(seen == std::vector{32, 31, 15, 8, 4, 11, 2, 3, 19, 25, 30, 22},
          "Regular ring visits corners and their intermediate points in host order");
    seen.clear();
    map.IterateRingClockwise(3, 2, 2, collect);
    check(seen == std::vector{32, 31, 30, 22, 15, 8, 2, 3, 4, 11, 19, 25},
          "Clockwise ring uses a different translation order and step table");
    seen.clear();
    map.IterateNeighbors(3, 2, 2, collect);
    check(seen == std::vector{17, 24, 16, 10, 9, 18, 23, 32, 31, 15, 8, 4, 11, 2, 3, 19, 25, 30, 22},
          "Neighborhood includes the center and successive regular rings");
    seen.clear();
    map.IterateRing(0, 0, 0, collect);
    map.IterateRingClockwise(0, 0, 0, collect);
    map.IterateNeighbors(0, 0, 1, collect);
    check(seen == std::vector{0, 0, 0, 7, 1}, "Zero radius emits the center and null plots are skipped");
    seen.clear();
    const Map narrow(2, 3, true, false);
    narrow.IterateRing(0, 1, 1, collect);
    check(seen == std::vector{5, 3, 1, 0, 3, 4}, "Wrapped duplicates are visited twice");
    seen.clear();
    try {
        map.IterateNeighbors(3, 2, 1, [&](const Map::Plot* plot) {
            collect(plot);
            map.IterateRing(0, 0, 0, collect);
            if (plot->index == 24) {
                throw std::runtime_error("stop");
            }
        });
        check(false, "An exception should stop traversal");
    } catch (const std::runtime_error&) {
        check(seen == std::vector{17, 0, 24, 0}, "Nested visits and completed effects survive unwinding");
    }
}

void command() {
    std::istringstream input("0 0 0 -9998 0 0 0\n1 44 1 0 0 +43 0\n2 44 26 1 0 0 0 4\n");
    std::ostringstream output;
    c6::geometry_command(input, output);
    c6::geometry_command(input, output);
    c6::geometry_command(input, output);
    check(output.str() == "1\n1\n43 0\n", "Commands consume a single line and emit decimal output");

    for (const char* request : {
             "", "3 0", "0 0 0 0 0 0", "0 0 0 0 0 0 0 extra", "0 0 2 0 0 0 0",
             "1 44 1 0 0 +-43 0", "1 44 1 0 0 2147483648 0", "1 44 1 0 0 3.0 0",
             "2 44 26 1 -1 0 0 0", "2 44 26 1 0 0 0 6", "2 0 26 1 0 0 0 0",
         }) {
        std::istringstream malformed(request);
        std::ostringstream result;
        try {
            c6::geometry_command(malformed, result);
            check(false, "Malformed geometry commands must throw");
        } catch (const std::invalid_argument&) {
            check(result.str().empty(), "Malformed geometry commands have no output");
        }
    }
}

}  // namespace

int main() {
    validity();
    distance();
    adjacency();
    lookup();
    deltas();
    direction();
    traversal();
    command();
}
