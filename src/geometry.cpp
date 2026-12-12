#include "c6/geometry.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <charconv>
#include <limits>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <string>

namespace c6 {
namespace {

using std::int32_t;
using std::uint32_t;

constexpr PlotCoord invalid_plot{-9999, -9999};

int32_t add(int32_t left, int32_t right) {
    return std::bit_cast<int32_t>(static_cast<uint32_t>(left) + static_cast<uint32_t>(right));
}

int32_t subtract(int32_t left, int32_t right) {
    return std::bit_cast<int32_t>(static_cast<uint32_t>(left) - static_cast<uint32_t>(right));
}

int32_t absolute(int32_t value) {
    return value < 0 ? subtract(0, value) : value;
}

int32_t row_offset(int32_t y) {
    if (y == std::numeric_limits<int32_t>::min()) {
        // This row produces a positive offset in the stock 32-bit calculation.
        return std::numeric_limits<int32_t>::max() / 2;
    }
    return y / 2 - (y % 2 < 0);
}

int32_t range_coordinate(int32_t value, int32_t size, bool wrap) {
    if (!wrap) {
        return value;
    }
    const auto remainder = value % size;
    // A negative exact multiple maps to size and is rejected by the bounds check.
    return value < 0 ? remainder + size : remainder;
}

PlotCoord translate(PlotCoord origin, int32_t dq, int32_t dr) {
    const auto q = add(subtract(origin.x, row_offset(origin.y)), dq);
    const auto r = add(origin.y, dr);
    return {add(q, row_offset(r)), r};
}

constexpr std::array offsets{
    PlotCoord{0, 1}, PlotCoord{1, 0}, PlotCoord{1, -1},
    PlotCoord{0, -1}, PlotCoord{-1, 0}, PlotCoord{-1, 1},
};

PlotCoord step(PlotCoord origin, int32_t direction) {
    if (direction < -1 || direction >= static_cast<int32_t>(offsets.size())) {
        throw std::invalid_argument("Geometry direction must be -1 or in [0, 5]");
    }
    if (direction == -1) {
        return origin;
    }
    const auto delta = offsets[direction];
    return translate(origin, delta.x, delta.y);
}

void visit_ring(const Map& map, PlotCoord center, uint32_t radius, bool clockwise,
                const Map::Visitor& visit) {
    if (radius == 0) {
        if (const auto* plot = map.GetPlot(center)) {
            visit(plot);
        }
        return;
    }

    // Host translation tables expressed as indices into the axial direction table.
    constexpr std::array regular_order{0, 4, 2, 3, 1, 5};
    constexpr std::array clockwise_order{0, 5, 4, 3, 2, 1};
    constexpr std::array regular_steps{1, 2, 0, 4, 5, 3};
    constexpr std::array clockwise_steps{2, 3, 4, 5, 0, 1};
    const auto& order = clockwise ? clockwise_order : regular_order;
    const auto& steps = clockwise ? clockwise_steps : regular_steps;
    for (std::size_t i = 0; i < order.size(); ++i) {
        const auto corner = offsets[order[i]];
        const auto along = offsets[order[steps[i]]];
        auto dq = std::bit_cast<int32_t>(radius * static_cast<uint32_t>(corner.x));
        auto dr = std::bit_cast<int32_t>(radius * static_cast<uint32_t>(corner.y));
        for (uint32_t j = 0; j < radius; ++j) {
            if (const auto* plot = map.GetPlot(translate(center, dq, dr))) {
                visit(plot);
            }
            dq = add(dq, along.x);
            dr = add(dr, along.y);
        }
    }
}

int32_t read_integer(std::istream& input) {
    std::string token;
    if (!(input >> token)) {
        throw std::invalid_argument("Missing geometry argument");
    }
    const char* begin = token.data();
    const char* end = begin + token.size();
    if (*begin == '+') {
        ++begin;
        if (begin == end || *begin < '0' || *begin > '9') {
            throw std::invalid_argument("Expected a signed 32-bit decimal geometry argument");
        }
    }
    int32_t value;
    const auto [parsed, error] = std::from_chars(begin, end, value, 10);
    if (error != std::errc{} || parsed != end) {
        throw std::invalid_argument("Expected a signed 32-bit decimal geometry argument");
    }
    return value;
}

bool read_wrap(std::istream& input) {
    const auto value = read_integer(input);
    if (value != 0 && value != 1) {
        throw std::invalid_argument("Geometry wrapping flags must be 0 or 1");
    }
    return value == 1;
}

void require_end(std::istream& input) {
    std::string extra;
    if (input >> extra) {
        throw std::invalid_argument("Unexpected extra geometry argument");
    }
}

}  // namespace

bool PlotCoord::IsValid() const {
    return x > invalid_plot.x && y > invalid_plot.y;
}

int32_t Hexspace::Distance(int32_t dq, int32_t dr) {
    const auto abs_q = absolute(dq);
    const auto abs_r = absolute(dr);
    if ((dq < 0) != (dr < 0)) {
        return std::max(abs_q, abs_r);
    }
    return add(abs_q, abs_r);
}

int32_t Map::GetPlotDistance(
    int32_t x1, int32_t y1, int32_t x2, int32_t y2, int32_t width,
    int32_t /*height*/, bool wrap_x, bool /*wrap_y*/) {
    const auto q1 = subtract(x1, row_offset(y1));
    const auto q2 = subtract(x2, row_offset(y2));
    const auto dq = subtract(q2, q1);
    const auto dr = subtract(y2, y1);
    const auto distance = Hexspace::Distance(dq, dr);
    if (!wrap_x) {
        return distance;
    }
    return std::min({distance, Hexspace::Distance(subtract(dq, width), dr),
                     Hexspace::Distance(add(dq, width), dr)});
}

int32_t Map::GetPlotDistance(
    PlotCoord first, PlotCoord second, int32_t width, int32_t height,
    bool wrap_x, bool wrap_y) {
    return GetPlotDistance(first.x, first.y, second.x, second.y, width, height, wrap_x, wrap_y);
}

PlotCoord Map::GetAdjacentPlotCoord(
    int32_t x, int32_t y, int32_t direction, int32_t width, int32_t height,
    bool wrap_x, bool wrap_y) {
    if (width <= 0 || height <= 0) {
        throw std::invalid_argument("Geometry dimensions must be positive");
    }
    const auto next = step({x, y}, direction);
    const auto ranged_x = range_coordinate(next.x, width, wrap_x);
    const auto ranged_y = range_coordinate(next.y, height, wrap_y);
    if (ranged_x < 0 || ranged_y < 0 || ranged_x >= width || ranged_y >= height) {
        return invalid_plot;
    }
    return {ranged_x, ranged_y};
}

PlotCoord Map::GetAdjacentPlotCoord(
    PlotCoord origin, int32_t direction, int32_t width, int32_t height,
    bool wrap_x, bool wrap_y) {
    return GetAdjacentPlotCoord(origin.x, origin.y, direction, width, height, wrap_x, wrap_y);
}

Map::Map(int32_t width, int32_t height, bool wrap_x, bool wrap_y)
    : width_(width), height_(height), wrap_x_(wrap_x), wrap_y_(wrap_y) {
    const auto count = static_cast<std::int64_t>(width) * height;
    if (width <= 0 || height <= 0 || count > std::numeric_limits<int32_t>::max()) {
        throw std::invalid_argument("Map dimensions must yield a positive signed plot count");
    }
    plots_.reserve(count);
    for (int32_t index = 0; index < count; ++index) {
        plots_.push_back({index, GetPlotXY(index)});
    }
}

// Linux XP2 RVA 0x2004f10
bool Map::IsWrapX() const {
    return wrap_x_;
}

// Linux XP2 RVA 0x2166e60
bool Map::IsWrapY() const {
    return wrap_y_;
}

// Linux XP2 RVA 0x2004f20
int32_t Map::GetGridWidth() const {
    return width_;
}

// Linux XP2 RVA 0x21436d0
int32_t Map::GetGridHeight() const {
    return height_;
}

// Linux XP2 RVA 0x2036a60
uint32_t Map::GetPlotCount() const {
    return static_cast<uint32_t>(plots_.size());
}

bool Map::IsPlot(uint32_t index) const {
    return index < GetPlotCount();
}

bool Map::IsPlot(int32_t x, int32_t y) const {
    return x >= 0 && x < width_ && y >= 0 && y < height_;
}

bool Map::IsPlot(PlotCoord coord) const {
    return IsPlot(coord.x, coord.y);
}

int32_t Map::GetPlotIndex(int32_t x, int32_t y) const {
    return std::bit_cast<int32_t>(static_cast<uint32_t>(y) * static_cast<uint32_t>(width_) +
                                  static_cast<uint32_t>(x));
}

int32_t Map::GetPlotIndex(PlotCoord coord) const {
    return GetPlotIndex(coord.x, coord.y);
}

PlotCoord Map::GetPlotXY(int32_t index) const {
    return {index % width_, index / width_};
}

const Map::Plot* Map::GetPlot(int32_t index) const {
    return IsPlot(static_cast<uint32_t>(index)) ? &plots_[index] : nullptr;
}

const Map::Plot* Map::GetPlot(int32_t x, int32_t y) const {
    if (x == invalid_plot.x || y == invalid_plot.y) {
        return nullptr;
    }
    x = range_coordinate(x, width_, wrap_x_);
    y = range_coordinate(y, height_, wrap_y_);
    return IsPlot(x, y) ? &plots_[GetPlotIndex(x, y)] : nullptr;
}

const Map::Plot* Map::GetPlot(PlotCoord coord) const {
    return GetPlot(coord.x, coord.y);
}

const Map::Plot* Map::GetPlotAtHex(int32_t q, int32_t r) const {
    return GetPlot(add(q, row_offset(r)), r);
}

const Map::Plot* Map::GetPlotFromDelta(PlotCoord origin, int32_t dq, int32_t dr) const {
    return GetPlot(translate(origin, dq, dr));
}

const Map::Plot* Map::GetPlotFromDeltaWithRangeCheck(
    PlotCoord origin, int32_t dq, int32_t dr, int32_t range) const {
    return Hexspace::Distance(dq, dr) > range ? nullptr : GetPlotFromDelta(origin, dq, dr);
}

int32_t Map::GetPlotIndexFromDelta(PlotCoord origin, int32_t dq, int32_t dr) const {
    const auto coord = translate(origin, dq, dr);
    return IsPlot(coord) ? GetPlotIndex(coord) : -1;
}

int32_t Map::GetPlotIndexFromDeltaWithRangeCheck(
    PlotCoord origin, int32_t dq, int32_t dr, int32_t range) const {
    return Hexspace::Distance(dq, dr) > range ? -1 : GetPlotIndexFromDelta(origin, dq, dr);
}

const Map::Plot* Map::GetAdjacentPlot(int32_t x, int32_t y, int32_t direction) const {
    return GetPlot(step({x, y}, direction));
}

const Map::Plot* Map::GetAdjacentPlot(PlotCoord origin, int32_t direction) const {
    return GetAdjacentPlot(origin.x, origin.y, direction);
}

PlotCoord Map::GetAdjacentPlotLocation(PlotCoord origin, int32_t direction) const {
    if (direction == -1) {
        return origin;
    }
    const auto next = step(origin, direction);
    return {range_coordinate(next.x, width_, wrap_x_), range_coordinate(next.y, height_, wrap_y_)};
}

int32_t Map::GetAdjacentPlotIndex(int32_t index, int32_t direction) const {
    return direction == -1 ? index : GetPlotIndex(GetAdjacentPlotLocation(GetPlotXY(index), direction));
}

int32_t Map::WrapCoordDifference(int32_t delta, uint32_t size, bool wrap) {
    const auto half = static_cast<int32_t>(size / 2);
    if (wrap && delta > half) {
        return std::bit_cast<int32_t>(static_cast<uint32_t>(delta) - size);
    }
    if (wrap && delta < -half) {
        return std::bit_cast<int32_t>(static_cast<uint32_t>(delta) + size);
    }
    return delta;
}

PlotCoord Map::GetPlotDelta(
    PlotCoord first, PlotCoord second, int32_t width, int32_t /*height*/, bool wrap_x, bool /*wrap_y*/) {
    const auto dx = WrapCoordDifference(subtract(second.x, first.x), width, wrap_x);
    const auto q1 = subtract(first.x, row_offset(first.y));
    const auto q2 = subtract(add(first.x, dx), row_offset(second.y));
    return {WrapCoordDifference(subtract(q1, q2), width, wrap_x), subtract(first.y, second.y)};
}

int32_t Map::GetDirectionToPlot(int32_t x1, int32_t y1, int32_t x2, int32_t y2) const {
    const auto q1 = subtract(x1, row_offset(y1));
    const auto q2 = subtract(x2, row_offset(y2));
    const auto dq = WrapCoordDifference(subtract(q2, q1), width_, wrap_x_);
    if (y2 > y1) {
        return dq < 0 ? 5 : 0;
    }
    if (y2 < y1) {
        return dq > 0 ? 2 : 3;
    }
    return dq > 0 ? 1 : (dq < 0 ? 4 : -1);
}

int32_t Map::GetDirectionToPlot(PlotCoord first, PlotCoord second) const {
    return GetDirectionToPlot(first.x, first.y, second.x, second.y);
}

int32_t Map::GetDirectionToPlot(int32_t first, int32_t second) const {
    return GetDirectionToPlot(GetPlotXY(first), GetPlotXY(second));
}

int32_t Map::GetPlotDistance(int32_t first, int32_t second) const {
    return GetPlotDistance(GetPlotXY(first), GetPlotXY(second), width_, height_, wrap_x_, wrap_y_);
}

void Map::IterateNeighbors(int32_t x, int32_t y, uint32_t radius, Visitor visit) const {
    visit_ring(*this, {x, y}, 0, false, visit);
    for (uint32_t r = 0; r < radius; ++r) {
        visit_ring(*this, {x, y}, r + 1, false, visit);
    }
}

void Map::IterateRing(int32_t x, int32_t y, uint32_t radius, Visitor visit) const {
    visit_ring(*this, {x, y}, radius, false, visit);
}

void Map::IterateRingClockwise(int32_t x, int32_t y, uint32_t radius, Visitor visit) const {
    visit_ring(*this, {x, y}, radius, true, visit);
}

void geometry_command(std::istream& input, std::ostream& output) {
    std::string request;
    std::getline(input, request);
    std::istringstream arguments(request);
    arguments.imbue(std::locale::classic());
    const auto operation = read_integer(arguments);
    const auto width = read_integer(arguments);
    switch (operation) {
    case 0:
    case 1: {
        const auto wrap = read_wrap(arguments);
        const PlotCoord first{read_integer(arguments), read_integer(arguments)};
        const PlotCoord second{read_integer(arguments), read_integer(arguments)};
        require_end(arguments);
        const int32_t result = operation == 0
            ? first.IsValid()
            : Map::GetPlotDistance(first, second, width, 0, wrap, false);
        output << std::to_string(result) << '\n';
        break;
    }
    case 2: {
        const auto height = read_integer(arguments);
        const auto wrap_x = read_wrap(arguments);
        const auto wrap_y = read_wrap(arguments);
        const PlotCoord origin{read_integer(arguments), read_integer(arguments)};
        const auto direction = read_integer(arguments);
        require_end(arguments);
        const auto result = Map::GetAdjacentPlotCoord(origin, direction, width, height, wrap_x, wrap_y);
        output << std::to_string(result.x) << ' ' << std::to_string(result.y) << '\n';
        break;
    }
    default:
        throw std::invalid_argument("Unknown geometry operation");
    }
}

}  // namespace c6
