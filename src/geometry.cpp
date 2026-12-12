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
    const auto dq = subtract(q1, q2);
    const auto dr = subtract(y1, y2);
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
    constexpr std::array offsets{
        PlotCoord{0, 1}, PlotCoord{1, 0}, PlotCoord{1, -1},
        PlotCoord{0, -1}, PlotCoord{-1, 0}, PlotCoord{-1, 1},
    };
    if (direction < -1 || direction >= static_cast<int32_t>(offsets.size())) {
        throw std::invalid_argument("Geometry direction must be -1 or in [0, 5]");
    }
    if (width <= 0 || height <= 0) {
        throw std::invalid_argument("Geometry dimensions must be positive");
    }
    if (direction != -1) {
        const auto delta = offsets[direction];
        const auto q = add(subtract(x, row_offset(y)), delta.x);
        y = add(y, delta.y);
        x = add(q, row_offset(y));
    }
    const auto ranged_x = range_coordinate(x, width, wrap_x);
    const auto ranged_y = range_coordinate(y, height, wrap_y);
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
