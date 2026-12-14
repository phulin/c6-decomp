#include "GameCore/Map/IInstance.hpp"

#include <array>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string_view>
#include <type_traits>
#include <vector>

namespace {

using Simulation::Hexspace;
using Simulation::PlotCoord;

constexpr auto smallest = std::numeric_limits<std::int32_t>::min();
constexpr auto largest = std::numeric_limits<std::int32_t>::max();
constexpr PlotCoord invalid{-9999, -9999};

void check(bool passed, std::string_view description) {
    if (!passed) {
        std::cerr << description << '\n';
        std::exit(1);
    }
}

void coordinates() {
    static_assert(std::is_aggregate_v<PlotCoord>);
    check(PlotCoord{} == PlotCoord{0, 0} && PlotCoord::Default() == invalid,
          "Local aggregate initialization and native default construction are distinct");
    auto point = PlotCoord::FromXY(smallest, largest);
    check(point.x == smallest && point.y == largest, "The xy constructor keeps both 32-bit values");
    const auto copy = PlotCoord::Copy(point);
    check(copy == point && !(copy != point), "Coordinate equality accepts the same components");
    point.SetInvalid();
    check(point == invalid && copy == PlotCoord{smallest, largest},
          "Invalidation replaces both components without affecting a copy");
    point.set(-9999, 12);
    check(!(point == invalid) && point != invalid && point != PlotCoord{0, 12} &&
              !(point == PlotCoord{0, 12}), "Either component can distinguish two coordinates");
    std::array pair{largest, smallest};
    point = PlotCoord::FromInt2(pair);
    pair = {0, 0};
    check(point == PlotCoord{largest, smallest}, "The integer pair is copied in input order");
    check(&(point += {1, -1}) == &point && point == copy, "Addition wraps independently in place");
    check(point - PlotCoord{1, -1} == PlotCoord{largest, smallest} && point == copy,
          "Subtraction wraps both components and leaves its receiver intact");
    point += point;
    check(point == PlotCoord{0, -2}, "Self addition preserves both original components");
}

void conversion() {
    struct Case { int x, y, q; };
    for (auto [x, y, q] : {
             Case{7, 0, 7}, Case{7, 3, 6}, Case{7, -2, 8}, Case{7, -3, 9},
             Case{smallest, 2, largest}, Case{largest, -1, smallest},
             Case{0, smallest, -1073741823}, Case{-2, largest, -1073741825}}) {
        const PlotCoord plot{x, y}, axial{q, y};
        check(Hexspace::PlotXToX(x, y) == q && Hexspace::PlotXToX(plot) == q,
              "Both forward conversions apply the signed row adjustment");
        check(Hexspace::XToPlotX(q, y) == x && Hexspace::XToPlotX(axial) == x,
              "Both inverse conversions restore x with 32-bit wrapping");
    }
    check(GameCore::Map::IInstance::CoordRange(-12, 6, true) == 6 && GameCore::Map::IInstance::CoordRange(-13, 6, true) == 5 &&
              GameCore::Map::IInstance::CoordRange(12, 6, true) == 0 && GameCore::Map::IInstance::CoordRange(5, 6, true) == 5 &&
              GameCore::Map::IInstance::CoordRange(smallest, 6, true) == 4 && GameCore::Map::IInstance::CoordRange(-2, 0, false) == -2,
          "CoordRange treats negative and positive exact multiples differently");
    check(GameCore::Map::IInstance::CoordRange(-1, smallest, true) == largest && GameCore::Map::IInstance::CoordRange(8, -3, true) == 2,
          "Signed division and wrapping addition also handle negative divisors");
    for (auto pair : {PlotCoord{1, 0}, PlotCoord{smallest, -1}}) {
        try {
            (void)GameCore::Map::IInstance::CoordRange(pair.x, pair.y, true);
            check(false, "A division fault must be rejected");
        } catch (const std::invalid_argument&) {
        }
    }
}

void turns() {
    using Direction = Hexspace::Direction;
    constexpr std::array x{0, 1, 1, 0, -1, -1}, y{1, 0, -1, -1, 0, 1};
    check(Direction::X() == x && Direction::Y() == y, "Direction table order and signs");
    for (int d = 0; d < 6; ++d) {
        check(Direction::X(d) == x[d] && Direction::Y(d) == y[d],
              "Direct lookup returns each pair of axial offsets");
        check(Direction::TurnRight(d) == (d + 1) % 6 && Direction::TurnLeft(d) == (d + 5) % 6 &&
                  Direction::TurnAround(d) == (d + 3) % 6, "All six directions rotate with wrap");
    }
    for (int d : {smallest, -1, 6, largest}) {
        check(Direction::TurnRight(d) == -1 && Direction::TurnLeft(d) == -1 &&
                  Direction::TurnAround(d) == -1, "Turning an invalid direction returns no direction");
        try {
            (void)Direction::X(d);
            check(false, "Reject invalid x table reads");
        } catch (const std::invalid_argument&) {
        }
        try {
            (void)Direction::Y(d);
            check(false, "Reject invalid y table reads");
        } catch (const std::invalid_argument&) {
        }
    }
}

void validity() {
    check(PlotCoord{-9998, -9998}.IsValid(), "Coordinates above the sentinel are valid");
    check(!PlotCoord{0, -9999}.IsValid(), "The sentinel is invalid on the y axis");
    check(!PlotCoord{-10000, 0}.IsValid(), "Coordinates below the sentinel are invalid");
    check(PlotCoord{largest, largest}.IsValid(), "Validity has no upper map bound");
}

void distance() {
    const GameCore::Map::IInstance cylinder(6, 4, true, false), vertical(6, 4, false, true);
    check(cylinder.GetPlotDistance(0, 1, 5, 1) == 1 && cylinder.GetPlotDistance({5, 1}, {0, 1}) == 1 &&
              cylinder.GetPlotDistance({0, 0}, {14, 0}) == 8,
          "Both instance overloads try exactly one horizontal seam in either direction");
    check(vertical.GetPlotDistance(0, 0, 0, 3) == 3 && vertical.GetPlotDistance({0, 0}, {5, 0}) == 5,
          "Vertical wrap does not shorten distance");
    check(vertical.GetPlotDistance(smallest, 1, 0, 0) == smallest + 1 &&
              vertical.GetPlotDistance({0, 0}, {smallest, 1}) == 1,
          "Both instance overloads preserve subtraction order at the signed limit");
    check(Hexspace::Distance(-3, -4) == 7, "Same-sign axial deltas add");
    check(Hexspace::Distance(3, -4) == 4, "Opposite-sign axial deltas take the maximum");
    check(Hexspace::Distance(largest, 1) == smallest, "Same-sign distance wraps on overflow");
    check(GameCore::Map::IInstance::GetPlotDistance({0, -1}, {1, 0}, 44, 26, false, false) == 1,
          "Odd negative rows use the floor of half the row");
    check(GameCore::Map::IInstance::GetPlotDistance(0, 0, 43, 0, 44, 26, true, false) == 1,
          "The horizontal seam connects the endpoints");
    check(GameCore::Map::IInstance::GetPlotDistance(43, 0, 0, 0, 44, 26, true, false) == 1,
          "The horizontal seam works in both directions");
    check(GameCore::Map::IInstance::GetPlotDistance(0, 0, 100, 0, 44, 26, true, false) == 56,
          "Horizontal wrap tests one map width in each direction");
    check(GameCore::Map::IInstance::GetPlotDistance(0, 0, 0, 25, 44, 26, false, true) == 25,
          "Vertical wrap and map height do not affect distance");
    check(GameCore::Map::IInstance::GetPlotDistance(1073741823, smallest, 0, 0, 0, 0, false, false) == 0,
          "The smallest row has the stock positive offset");
    check(GameCore::Map::IInstance::GetPlotDistance(0, 0, smallest, 1, 0, 0, false, false) == 1,
          "Opposite-sign deltas compare wrapped absolute values as signed");
    check(GameCore::Map::IInstance::GetPlotDistance(smallest, 1, 0, 0, 0, 0, false, false) == smallest + 1,
          "Delta order is observable when the column delta is the smallest integer");
    check(GameCore::Map::IInstance::GetPlotDistance(0, 0, 0, 1, smallest, 0, true, false) == 1,
          "The stock wrapping calculation uses second minus first");
    check(GameCore::Map::IInstance::GetPlotDistance(0, 1, 0, 0, smallest, 0, true, false) == smallest + 1,
          "Reversing the endpoints can change the stock wrapped distance on overflow");
    check(GameCore::Map::IInstance::GetPlotDistance(-2, -3, 0, 0, smallest, 0, true, false) == 3,
          "The stock delta order applies to negative odd rows");
}

void adjacency() {
    constexpr std::array north_edge{
        PlotCoord{0, 1}, PlotCoord{1, 0}, invalid, invalid, PlotCoord{43, 0}, PlotCoord{43, 1},
    };
    for (std::int32_t direction = 0; direction < 6; ++direction) {
        check(GameCore::Map::IInstance::GetAdjacentPlotCoord({0, 0}, direction, 44, 26, true, false) ==
                  north_edge[direction],
              "Each direction respects row parity and the horizontal seam");
    }
    check(GameCore::Map::IInstance::GetAdjacentPlotCoord(0, 1, 0, 44, 26, false, false) == PlotCoord{1, 2},
          "Northeast advances one column from an odd row");
    check(GameCore::Map::IInstance::GetAdjacentPlotCoord(0, 0, 3, 44, 26, true, true) == PlotCoord{43, 25},
          "Both axes can wrap independently");
    check(GameCore::Map::IInstance::GetAdjacentPlotCoord(44, 27, -1, 44, 26, true, true) == PlotCoord{0, 1},
          "The current coordinate is subject to positive wrapping");
    check(GameCore::Map::IInstance::GetAdjacentPlotCoord(-44, 0, -1, 44, 26, true, true) == invalid,
          "A negative exact multiple of the width is out of range");
    check(GameCore::Map::IInstance::GetAdjacentPlotCoord(0, -26, -1, 44, 26, true, true) == invalid,
          "A negative exact multiple of the height is out of range");
}

void plot_access() {
    const GameCore::Map::IInstance map(7, 4, true, false);
    const auto* plot = map.GetPlot(19);
    check(plot->GetX() == 5 && plot->GetY() == 2 && plot->GetLocation() == PlotCoord{5, 2} &&
              plot->GetIndex(map) == 19, "Stored plot coordinates resolve on the supplied map");
    const GameCore::Map::IInstance::Plot synthetic{4, {65535, 32768}};
    check(synthetic.GetX() == -1 && synthetic.GetY() == -32768 &&
              synthetic.GetLocation() == PlotCoord{-1, -32768} &&
              synthetic.GetIndex(map) == -229377,
          "Plot getters sign-extend 16-bit components and recompute the raw index");
}

void lookup() {
    const GameCore::Map::IInstance cylinder(7, 4, true, false), vertical(3, 5, false, true);
    check(cylinder.IsWrapX() && !cylinder.IsWrapY() && !vertical.IsWrapX() && vertical.IsWrapY() &&
          cylinder.GetGridWidth() == 7 && cylinder.GetGridHeight() == 4 &&
          vertical.GetGridWidth() == 3 && vertical.GetGridHeight() == 5, "Independent map axes");
    const GameCore::Map::IInstance map(6, 4, true, true);
    check(map.GetPlotCount() == 24 && map.IsPlot(23) && !map.IsPlot(24) && !map.IsPlot(-1),
          "Index bounds use an unsigned comparison");
    check(map.IsPlot(5, 3) && !map.IsPlot(6, 0) && !map.IsPlot({-1, 2}) && !map.IsPlot({2, 4}),
          "Coordinate bounds exclude the seams even on wrapping maps");
    check(map.GetPlotIndex(-1, 1) == 5 && map.GetPlotIndex({0, largest}) == -6 &&
              map.GetPlotXY(-7) == PlotCoord{-1, -1},
          "Raw index math wraps at 32 bits and division truncates toward zero");
    check(map.GetTopLatitude() == 90 && map.GetBottomLatitude() == -90 &&
          map.GetMapSize() == UINT32_MAX, "Default map metadata");
    check(map.GetPlotUnchecked(5) == map.GetPlot(5) &&
          map.GetPlotUnchecked(-1, 1) == map.GetPlot(5) &&
          map.GetPlotUnchecked({6, 0}) == map.GetPlot(6) &&
          map.GetPlotCheckInvalid(-1, 1) == map.GetPlot(5) &&
          map.GetPlotCheckInvalid({6, 0}) == map.GetPlot(6) &&
          !map.GetPlotCheckInvalid(-9999, 1) && !map.GetPlotCheckInvalid({0, -9999}),
          "Raw lookup uses linear addressing, with optional exact sentinel checks");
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
            GameCore::Map::IInstance unsupported(width, 2, false, false);
            check(false, "Reject unsupported dense map sizes");
        } catch (const std::invalid_argument&) {
        }
    }
}

void deltas() {
    const GameCore::Map::IInstance map(6, 4, true, false);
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
    check(GameCore::Map::IInstance::WrapCoordDifference(3, 6, true) == 3 && GameCore::Map::IInstance::WrapCoordDifference(-3, 6, true) == -3 &&
              GameCore::Map::IInstance::WrapCoordDifference(14, 6, true) == 8 && GameCore::Map::IInstance::WrapCoordDifference(-4, 6, true) == 2 &&
              GameCore::Map::IInstance::WrapCoordDifference(-4, 6, false) == -4,
          "Wrapping adjusts once and preserves half-width ties");
    check(GameCore::Map::IInstance::GetPlotDelta({0, 0}, {5, 2}, 6, 4, true, true) == PlotCoord{2, -2} &&
              GameCore::Map::IInstance::GetPlotDelta({0, 0}, {14, 0}, 6, 4, true, false) == PlotCoord{-2, 0},
          "Plot delta wraps before and after axial conversion and returns first minus second");
}

void direction() {
    const GameCore::Map::IInstance map(6, 4, true, false);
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

void enumeration() {
    std::vector<PlotCoord> seen;
    const auto collect = [&](PlotCoord axial) { seen.push_back(axial); };
    Hexspace::EnumerateNeighborhood({-2, 1}, 0, collect);
    Hexspace::EnumerateRing({-2, 1}, 0, collect);
    Hexspace::EnumerateRingClockwise({-2, 1}, 0, collect);
    check(seen == std::vector<PlotCoord>(3, {-2, 1}), "At zero all three emit the axial center once");

    seen.clear();
    Hexspace::EnumerateRing({0, 0}, 2, collect);
    const std::vector<PlotCoord> ring{{0, 2}, {-1, 2}, {-2, 0}, {-1, -1}, {2, -2}, {2, -1},
                                      {0, -2}, {1, -2}, {2, 0}, {1, 1}, {-2, 2}, {-2, 1}};
    check(seen == ring, "Regular enumeration includes every axial corner and intermediate point");
    seen.clear();
    Hexspace::EnumerateRingClockwise({0, 0}, 2, collect);
    check(seen == std::vector<PlotCoord>{{0, 2}, {-1, 2}, {-2, 2}, {-2, 1}, {-2, 0}, {-1, -1},
                                         {0, -2}, {1, -2}, {2, -2}, {2, -1}, {2, 0}, {1, 1}},
          "Clockwise side steps preserve negative axial coordinates");
    seen.clear();
    Hexspace::EnumerateNeighborhood({0, 0}, 2, collect);
    std::vector<PlotCoord> neighborhood{{0, 0}, {0, 1}, {-1, 0}, {1, -1}, {0, -1}, {1, 0}, {-1, 1}};
    neighborhood.insert(neighborhood.end(), ring.begin(), ring.end());
    check(seen == neighborhood, "Neighborhood emits the center then both ordinary rings");

    struct Stop {};
    constexpr auto maximum = std::numeric_limits<std::uint32_t>::max();
    for (auto enumerate : {Hexspace::EnumerateRing, Hexspace::EnumerateRingClockwise}) {
        seen.clear();
        try {
            enumerate({smallest, smallest}, maximum, [&](PlotCoord point) {
                collect(point);
                if (seen.size() == 2) throw Stop{};
            });
            check(false, "A maximum ring must begin with a corner and a step");
        } catch (Stop) {
            check(seen == std::vector<PlotCoord>{{smallest, largest}, {largest, largest}},
                  "A large radius and side step wrap in 32 bits before visitation");
        }
    }
    seen.clear();
    try {
        Hexspace::EnumerateNeighborhood({0, 0}, maximum, [&](PlotCoord point) {
            collect(point);
            if (seen.size() == neighborhood.size()) throw Stop{};
        });
        check(false, "Maximum radius must not truncate the neighborhood");
    } catch (Stop) {
        check(seen == neighborhood, "Maximum neighborhood begins in ordinary order");
    }
}

void closures() {
    const GameCore::Map::IInstance map(6, 4, true, false);
    for (auto closure : {&GameCore::Map::IInstance::VisitNeighbor, &GameCore::Map::IInstance::VisitRing, &GameCore::Map::IInstance::VisitRingClockwise}) {
        std::vector<int> seen;
        const GameCore::Map::IInstance::Visitor visit = [&](const GameCore::Map::IInstance::Plot* plot) { seen.push_back(plot->index); };
        (map.*closure)({-2, 3}, visit);
        (map.*closure)({2, 4}, visit);
        (map.*closure)({-10000, 2}, visit);
        (map.*closure)({0, 2}, visit);
        check(seen == std::vector{23, 13}, "Each closure converts axial x then filters null plots");
        (map.*closure)({0, -1}, {});
        try {
            (map.*closure)({0, 0}, {});
            check(false, "An empty visitor must throw on a real plot");
        } catch (const std::bad_function_call&) {
        }
    }
}

void traversal_overloads() {
    const GameCore::Map::IInstance map(7, 7, false, false);
    const auto* center = map.GetPlot(17);
    std::vector<int> seen;
    const auto collect = [&](const GameCore::Map::IInstance::Plot* plot) { seen.push_back(plot->index); };
    for (bool pointer : {false, true}) {
        seen.clear();
        if (pointer) map.IterateNeighbors(center, 1, collect);
        else map.IterateNeighbors(center->location, 1, collect);
        check(seen == std::vector{17, 24, 16, 10, 9, 18, 23},
              "Both neighbor overloads include their center");
        seen.clear();
        if (pointer) map.IterateRing(center, 1, collect);
        else map.IterateRing(center->location, 1, collect);
        check(seen == std::vector{24, 16, 10, 9, 18, 23},
              "Both regular ring overloads preserve corner order");
        seen.clear();
        if (pointer) map.IterateRingClockwise(center, 1, collect);
        else map.IterateRingClockwise(center->location, 1, collect);
        check(seen == std::vector{24, 23, 16, 9, 10, 18},
              "Both clockwise overloads preserve corner order");
    }

    struct CountCopies {
        int& copies;
        int& live;
        CountCopies(int& copies, int& live) : copies(copies), live(live) { ++live; }
        CountCopies(const CountCopies& other) : copies(other.copies), live(other.live) {
            ++copies;
            ++live;
        }
        ~CountCopies() { --live; }
        void operator()(const GameCore::Map::IInstance::Plot*) const { throw std::runtime_error("stop"); }
    };
    int copies = 0, live = 0;
    const GameCore::Map::IInstance::Visitor visit = CountCopies{copies, live};
    copies = 0;
    try {
        map.IterateRing(center->location, 1, visit);
        check(false, "Visitor exceptions must propagate");
    } catch (const std::runtime_error&) {
        check(copies == 2 && live == 1, "The wrapper and xy entry each own a copy during the call");
    }

    seen.clear();
    try {
        map.IterateNeighbors(3, 2, std::numeric_limits<std::uint32_t>::max(),
                             [&](const GameCore::Map::IInstance::Plot* plot) {
            collect(plot);
            if (seen.size() == 3) throw std::runtime_error("stop");
        });
        check(false, "Maximum radius must still visit the first ring");
    } catch (const std::runtime_error&) {
        check(seen == std::vector{17, 24, 16}, "Maximum radius starts with center and ordinary ring");
    }
}

void traversal() {
    const GameCore::Map::IInstance map(7, 7, false, false);
    std::vector<int> seen;
    const auto collect = [&](const GameCore::Map::IInstance::Plot* plot) { seen.push_back(plot->index); };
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
    const GameCore::Map::IInstance narrow(2, 3, true, false);
    narrow.IterateRing(0, 1, 1, collect);
    check(seen == std::vector{5, 3, 1, 0, 3, 4}, "Wrapped duplicates are visited twice");
    seen.clear();
    try {
        map.IterateNeighbors(3, 2, 1, [&](const GameCore::Map::IInstance::Plot* plot) {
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

void edges() {
    GameCore::Map::IInstance map(5, 4, true, false);
    check(map.GetGridDimensions() == std::array{5, 4} && map.GetMaxPlotDistance() == 4 &&
          GameCore::Map::IInstance(5, 4, false, true).GetMaxPlotDistance() == 5 &&
          GameCore::Map::IInstance(1, 1, true, true).GetMaxPlotDistance() == 1, "dimensions and wrapped extrema");
    check(map.EditPlotFromDelta({0, 2}, -1, 0) == map.GetPlot(14) &&
          map.EditPlotFromDeltaWithRangeCheck({0, 2}, -1, 0, 1) == map.GetPlot(14) &&
          !map.EditPlotFromDeltaWithRangeCheck({0, 2}, -1, -1, 1) &&
          !map.EditPlotFromDelta({0, 0}, 0, -1), "edit delta wraps after checking axial range");
    check(map.EditAdjacentPlot(0, 2, -1) == map.GetPlot(10) &&
          map.EditAdjacentPlot({0, 2}, 4) == map.GetPlot(14) &&
          !map.EditAdjacentPlot(0, 0, 2), "mutable adjacency and off-map rejection");

    const auto* center = map.GetPlot(12);
    using Neighbors = std::vector<std::array<int, 3>>;
    using Ends = std::vector<std::array<int, 2>>;
    Neighbors neighbors;
    Ends ends;
    const auto edge = [&](auto* p, int d, int slot) { neighbors.push_back({p->index, d, slot}); };
    const auto endpoint = [&](auto* p, int slot) { ends.push_back({p->index, slot}); };
    const Neighbors expected[] = {
        {{17,2,1},{13,3,3},{12,2,5},{17,3,7}},
        {{12,1,0},{13,3,2},{6,1,4},{12,3,6}},
        {{11,1,0},{12,2,2},{6,1,4},{11,2,6}}};
    const Ends endpoints[] = {{{17,0},{7,4}}, {{13,1},{6,5}}, {{7,3},{11,7}}};
    for (int d = 1; d <= 3; ++d) {
        neighbors.clear();
        ends.clear();
        map.IterateEdgeNeighbors(center, d, edge);
        map.IterateEdgeEndpoints(center->location, d, endpoint);
        check(neighbors == expected[d - 1] && ends == endpoints[d - 1], "ordered canonical edges");
        neighbors.clear();
        ends.clear();
        const auto* opposite = map.GetAdjacentPlot(center->location, d);
        map.IterateEdgeNeighbors(opposite->location, (d + 3) % 6, edge);
        map.IterateEdgeEndpoints(opposite, (d + 3) % 6, endpoint);
        check(neighbors == expected[d - 1] && ends == endpoints[d - 1], "reverse edges canonicalized");
    }
    neighbors.clear();
    ends.clear();
    map.IterateEdgeNeighbors(invalid, 1, edge);
    map.IterateEdgeNeighbors(center, -1, edge);
    map.IterateEdgeNeighbors(PlotCoord{0, 3}, 0, edge);
    map.IterateEdgeEndpoints(nullptr, 1, endpoint);
    map.IterateEdgeEndpoints(center->location, 6, endpoint);
    map.IterateEdgeEndpoints(PlotCoord{0, 3}, 5, endpoint);
    check(neighbors.empty() && ends.empty(), "invalid or unavailable edge");
    map.IterateEdgeNeighbors(PlotCoord{0, 0}, 3, edge);
    map.IterateEdgeEndpoints(PlotCoord{0, 0}, 3, endpoint);
    check(neighbors == Neighbors{{4,1,0},{0,2,2},{4,2,6}} && ends == Ends{{4,7}},
          "skip missing flanks, retain seam callbacks");
}

void command() {
    std::istringstream input("0 0 0 -9998 0 0 0\n1 44 1 0 0 +43 0\n2 44 26 1 0 0 0 4\n");
    std::ostringstream output;
    Simulation::geometry_command(input, output);
    Simulation::geometry_command(input, output);
    Simulation::geometry_command(input, output);
    check(output.str() == "1\n1\n43 0\n", "Commands consume a single line and emit decimal output");

    for (const char* request : {
             "", "3 0", "0 0 0 0 0 0", "0 0 0 0 0 0 0 extra", "0 0 2 0 0 0 0",
             "1 44 1 0 0 +-43 0", "1 44 1 0 0 2147483648 0", "1 44 1 0 0 3.0 0",
             "2 44 26 1 -1 0 0 0", "2 44 26 1 0 0 0 6", "2 0 26 1 0 0 0 0",
         }) {
        std::istringstream malformed(request);
        std::ostringstream result;
        try {
            Simulation::geometry_command(malformed, result);
            check(false, "Malformed geometry commands must throw");
        } catch (const std::invalid_argument&) {
            check(result.str().empty(), "Malformed geometry commands have no output");
        }
    }
}

}  // namespace

int main() {
    coordinates();
    conversion();
    turns();
    validity();
    plot_access();
    distance();
    adjacency();
    lookup();
    deltas();
    direction();
    enumeration();
    closures();
    traversal_overloads();
    traversal();
    edges();
    command();
}

// XP2 test 0x2a443f0 IInstance::~IInstance
// XP2 test 0x2a45bd0 ComponentEntry::ComponentEntry
// XP2 test 0x2a45bf0 ComponentEntry::~ComponentEntry
// XP2 test 0x2a46620 ComponentEntry::ComponentEntry
