#include "c6/geometry.hpp"

#include <array>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string_view>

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
    command();
}
