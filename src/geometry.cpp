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

constexpr auto invalid_plot = PlotCoord::Default();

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

int32_t wrapped_distance(int32_t distance, int32_t dq, int32_t dr, int32_t width) {
    return std::min({distance, Hexspace::Distance(subtract(dq, width), dr),
                     Hexspace::Distance(add(dq, width), dr)});
}

PlotCoord translate(PlotCoord origin, int32_t dq, int32_t dr) {
    const auto q = add(Hexspace::PlotXToX(origin), dq);
    const auto r = add(origin.y, dr);
    return {Hexspace::XToPlotX(q, r), r};
}

PlotCoord step(PlotCoord origin, int32_t direction) {
    if (direction == -1) {
        return PlotCoord::Copy(origin);
    }
    return translate(origin, Hexspace::Direction::X(direction), Hexspace::Direction::Y(direction));
}

void enumerate_sides(PlotCoord center, uint32_t radius, bool clockwise,
                     const Hexspace::Visitor& visit) {
    // Host translation tables expressed as indices into the axial direction table.
    constexpr std::array regular_order{0, 4, 2, 3, 1, 5};
    constexpr std::array clockwise_order{0, 5, 4, 3, 2, 1};
    constexpr std::array regular_steps{1, 2, 0, 4, 5, 3};
    constexpr std::array clockwise_steps{2, 3, 4, 5, 0, 1};
    const auto& order = clockwise ? clockwise_order : regular_order;
    const auto& steps = clockwise ? clockwise_steps : regular_steps;
    const auto& x = Hexspace::Direction::X();
    const auto& y = Hexspace::Direction::Y();
    for (std::size_t i = 0; i < order.size(); ++i) {
        const auto corner = order[i];
        const auto along = order[steps[i]];
        const auto dq = std::bit_cast<int32_t>(radius * static_cast<uint32_t>(x[corner]));
        const auto dr = std::bit_cast<int32_t>(radius * static_cast<uint32_t>(y[corner]));
        PlotCoord point{add(center.x, dq), add(center.y, dr)};
        visit(point);
        for (uint32_t j = 1; j < radius; ++j) {
            point += {x[along], y[along]};
            visit(point);
        }
    }
}

void visit_axial(const Map& map, PlotCoord axial, const Map::Visitor& visit) {
    const auto coord = PlotCoord::FromXY(Hexspace::XToPlotX(axial.x, axial.y), axial.y);
    if (const auto* plot = map.GetPlot(coord)) {
        visit(plot);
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

// Linux XP2 RVA 0x1fe5510
void PlotCoord::SetInvalid() {
    *this = invalid_plot;
}

// Linux XP2 RVA 0x2c482f0
void PlotCoord::set(int32_t new_x, int32_t new_y) {
    x = new_x;
    y = new_y;
}

// Linux XP2 RVA 0x2d027b0
PlotCoord& PlotCoord::operator+=(const PlotCoord& rhs) {
    x = add(x, rhs.x);
    y = add(y, rhs.y);
    return *this;
}

// Linux XP2 RVA 0x2d03240
PlotCoord PlotCoord::operator-(PlotCoord rhs) const {
    return {subtract(x, rhs.x), subtract(y, rhs.y)};
}

// Linux XP2 RVA 0x1fe2340
bool PlotCoord::IsValid() const {
    return x > invalid_plot.x && y > invalid_plot.y;
}

// Linux XP2 RVA 0x1fe6c30
int32_t Hexspace::PlotXToX(int32_t x, int32_t y) {
    return subtract(x, row_offset(y));
}

// Linux XP2 RVA 0x2166b00
int32_t Hexspace::PlotXToX(const PlotCoord& plot) {
    return subtract(plot.x, row_offset(plot.y));
}

// Linux XP2 RVA 0x1fe6c70
int32_t Hexspace::XToPlotX(int32_t q, int32_t r) {
    return add(q, row_offset(r));
}

// Linux XP2 RVA 0x2cfc410
int32_t Hexspace::XToPlotX(const PlotCoord& axial) {
    return add(axial.x, row_offset(axial.y));
}

// Linux XP2 RVA 0x2c482d0
const Hexspace::Direction::Offsets& Hexspace::Direction::X() {
    static constexpr Offsets offsets{0, 1, 1, 0, -1, -1};
    return offsets;
}

// Linux XP2 RVA 0x2c482e0
const Hexspace::Direction::Offsets& Hexspace::Direction::Y() {
    static constexpr Offsets offsets{1, 0, -1, -1, 0, 1};
    return offsets;
}

// Linux XP2 RVA 0x1fe6c50
int32_t Hexspace::Direction::X(int32_t direction) {
    if (static_cast<uint32_t>(direction) >= X().size()) {
        throw std::invalid_argument("Hex direction must be in [0, 5]");
    }
    return X()[direction];
}

// Linux XP2 RVA 0x1fe6c60
int32_t Hexspace::Direction::Y(int32_t direction) {
    if (static_cast<uint32_t>(direction) >= Y().size()) {
        throw std::invalid_argument("Hex direction must be in [0, 5]");
    }
    return Y()[direction];
}

// Linux XP2 RVA 0x2424340
int32_t Hexspace::Direction::TurnAround(int32_t direction) {
    return static_cast<uint32_t>(direction) < 6 ? (direction + 3) % 6 : -1;
}

// Linux XP2 RVA 0x28e12c0
int32_t Hexspace::Direction::TurnRight(int32_t direction) {
    constexpr std::array right{1, 2, 3, 4, 5, 0};
    return static_cast<uint32_t>(direction) < right.size() ? right[direction] : -1;
}

// Linux XP2 RVA 0x28e12e0
int32_t Hexspace::Direction::TurnLeft(int32_t direction) {
    constexpr std::array left{5, 0, 1, 2, 3, 4};
    return static_cast<uint32_t>(direction) < left.size() ? left[direction] : -1;
}

// Linux XP2 RVA 0x2004ef0
int32_t Hexspace::Distance(int32_t dq, int32_t dr) {
    const auto abs_q = absolute(dq);
    const auto abs_r = absolute(dr);
    if ((dq < 0) != (dr < 0)) {
        return std::max(abs_q, abs_r);
    }
    return add(abs_q, abs_r);
}

// Linux XP2 RVA 0x2c48300
int32_t Map::GetPlotDistance(
    int32_t x1, int32_t y1, int32_t x2, int32_t y2, int32_t width,
    int32_t /*height*/, bool wrap_x, bool /*wrap_y*/) {
    const auto q1 = Hexspace::PlotXToX(x1, y1);
    const auto q2 = Hexspace::PlotXToX(x2, y2);
    const auto dq = subtract(q2, q1);
    const auto dr = subtract(y2, y1);
    const auto distance = Hexspace::Distance(dq, dr);
    return wrap_x ? wrapped_distance(distance, dq, dr, width) : distance;
}

// Linux XP2 RVA 0x2c48240
int32_t Map::GetPlotDistance(
    PlotCoord first, PlotCoord second, int32_t width, int32_t height,
    bool wrap_x, bool wrap_y) {
    return GetPlotDistance(first.x, first.y, second.x, second.y, width, height, wrap_x, wrap_y);
}

// Linux XP2 RVA 0x243bb00
int32_t Map::CoordRange(int32_t value, int32_t size, bool wrap) {
    if (!wrap || (value >= 0 && value < size)) {
        return value;
    }
    if (size == 0 || (size == -1 && value == std::numeric_limits<int32_t>::min())) {
        throw std::invalid_argument("Coordinate range would fault on signed division");
    }
    // Negative exact multiples range to size, outside a positive map dimension.
    const auto remainder = value % size;
    return value < 0 ? add(remainder, size) : remainder;
}

// Linux XP2 RVA 0x2bbc630
PlotCoord Map::GetAdjacentPlotCoord(
    int32_t x, int32_t y, int32_t direction, int32_t width, int32_t height,
    bool wrap_x, bool wrap_y) {
    if (width <= 0 || height <= 0) {
        throw std::invalid_argument("Geometry dimensions must be positive");
    }
    const auto next = step({x, y}, direction);
    const auto ranged_x = CoordRange(next.x, width, wrap_x);
    const auto ranged_y = CoordRange(next.y, height, wrap_y);
    if (ranged_x < 0 || ranged_y < 0 || ranged_x >= width || ranged_y >= height) {
        return invalid_plot;
    }
    return {ranged_x, ranged_y};
}

// Linux XP2 RVA 0x2c48160
PlotCoord Map::GetAdjacentPlotCoord(
    PlotCoord origin, int32_t direction, int32_t width, int32_t height,
    bool wrap_x, bool wrap_y) {
    return GetAdjacentPlotCoord(origin.x, origin.y, direction, width, height, wrap_x, wrap_y);
}

// Linux XP2 RVA 0x20f31b0
int32_t Map::Plot::GetX() const {
    return static_cast<std::int16_t>(location.x);
}

// Linux XP2 RVA 0x20f31c0
int32_t Map::Plot::GetY() const {
    return static_cast<std::int16_t>(location.y);
}

// Linux XP2 RVA 0x1fe2230
PlotCoord Map::Plot::GetLocation() const {
    return PlotCoord::FromXY(GetX(), GetY());
}

// Linux XP2 RVA 0x2bc8d90
int32_t Map::Plot::GetIndex(const Map& map) const {
    return map.GetPlotIndex(GetX(), GetY());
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

// Linux XP2 RVA 0x2d072d0
std::array<int32_t, 2> Map::GetGridDimensions() const {
    return {GetGridWidth(), GetGridHeight()};
}

// Linux XP2 RVA 0x2a44690
int32_t Map::GetMaxPlotDistance() const {
    const auto x = IsWrapX() ? GetGridWidth() / 2 : GetGridWidth() - 1;
    const auto y = IsWrapY() ? GetGridHeight() / 2 : GetGridHeight() - 1;
    return std::max(1, GetPlotDistance(0, 0, x, y));
}

// Linux XP2 RVA 0x243d0b0
Map::Plot* Map::EditPlotFromDelta(PlotCoord origin, int32_t dq, int32_t dr) {
    const auto* p = GetPlot(translate(origin, dq, dr));
    return p ? &plots_[p->index] : nullptr;
}

// Linux XP2 RVA 0x242d640
Map::Plot* Map::EditPlotFromDeltaWithRangeCheck(PlotCoord origin, int32_t dq, int32_t dr, int32_t range) {
    return Hexspace::Distance(dq, dr) > range ? nullptr : EditPlotFromDelta(origin, dq, dr);
}

// Linux XP2 RVA 0x2bd7ae0
Map::Plot* Map::EditAdjacentPlot(int32_t x, int32_t y, int32_t direction) {
    const auto* p = GetPlot(step({x, y}, direction));
    return p ? &plots_[p->index] : nullptr;
}

// Linux XP2 RVA 0x2bd7bd0
Map::Plot* Map::EditAdjacentPlot(PlotCoord origin, int32_t direction) {
    return EditAdjacentPlot(origin.x, origin.y, direction);
}

// Linux XP2 RVA 0x2a45030
void Map::IterateEdgeNeighbors(const PlotCoord& origin, int32_t direction, EdgeVisitor visit) const {
    if (const auto* p = GetPlot(origin)) IterateEdgeNeighbors(p, direction, visit);
}

// Linux XP2 RVA 0x2a450a0
void Map::IterateEdgeNeighbors(const Plot* p, int32_t direction, EdgeVisitor visit) const {
    const auto loc = p->GetLocation();
    if (direction < 0 || direction > 5) return;
    // Edges are stored on the east, southeast or southwest side of a plot.
    if (direction == 0 || direction >= 4) {
        if (const auto* other = GetAdjacentPlot(loc, direction))
            IterateEdgeNeighbors(other, (direction + 3) % 6, visit);
    } else if (direction == 1) {
        const auto* e = GetAdjacentPlot(loc, 1);
        const auto* ne = GetAdjacentPlot(loc, 0);
        if (ne) visit(ne, 2, 1);
        if (e) visit(e, 3, 3);
        visit(p, 2, 5);
        if (ne) visit(ne, 3, 7);
    } else if (direction == 2) {
        const auto* e = GetAdjacentPlot(loc, 1);
        const auto* sw = GetAdjacentPlot(loc, 3);
        visit(p, 1, 0);
        if (e) visit(e, 3, 2);
        if (sw) visit(sw, 1, 4);
        visit(p, 3, 6);
    } else {
        const auto* w = GetAdjacentPlot(loc, 4);
        const auto* sw = GetAdjacentPlot(loc, 3);
        if (w) visit(w, 1, 0);
        visit(p, 2, 2);
        if (sw) visit(sw, 1, 4);
        if (w) visit(w, 2, 6);
    }
}

// Linux XP2 RVA 0x2a453a0
void Map::IterateEdgeEndpoints(const PlotCoord& origin, int32_t direction, EndpointVisitor visit) const {
    if (direction < 0 || direction > 5) return;
    if (direction == 0 || direction >= 4) {
        if (const auto* other = GetAdjacentPlot(origin, direction))
            IterateEdgeEndpoints(other->GetLocation(), (direction + 3) % 6, visit);
        return;
    }
    const int32_t first = direction == 1 ? 0 : direction == 2 ? 1 : 3;
    if (const auto* p = GetAdjacentPlot(origin, direction - 1)) visit(p, first);
    if (const auto* p = GetAdjacentPlot(origin, direction + 1)) visit(p, first + 4);
}

// Linux XP2 RVA 0x2a455f0
void Map::IterateEdgeEndpoints(const Plot* p, int32_t direction, EndpointVisitor visit) const {
    if (p) IterateEdgeEndpoints(p->GetLocation(), direction, visit);
}

// Linux XP2 RVA 0x2036a60
uint32_t Map::GetPlotCount() const {
    return static_cast<uint32_t>(width_) * static_cast<uint32_t>(height_);
}

// Linux XP2 RVA 0x2799070
bool Map::IsPlot(uint32_t index) const {
    return index < GetPlotCount();
}

// Linux XP2 RVA 0x2143670
bool Map::IsPlot(int32_t x, int32_t y) const {
    return x >= 0 && x < width_ && y >= 0 && y < height_;
}

// Linux XP2 RVA 0x27993b0
bool Map::IsPlot(PlotCoord coord) const {
    return IsPlot(coord.x, coord.y);
}

// Linux XP2 RVA 0x21436b0
int32_t Map::GetPlotIndex(int32_t x, int32_t y) const {
    return std::bit_cast<int32_t>(static_cast<uint32_t>(y) * static_cast<uint32_t>(width_) +
                                  static_cast<uint32_t>(x));
}

// Linux XP2 RVA 0x20a8e50
int32_t Map::GetPlotIndex(PlotCoord coord) const {
    return GetPlotIndex(coord.x, coord.y);
}

// Linux XP2 RVA 0x21a3ee0
PlotCoord Map::GetPlotXY(int32_t index) const {
    return {index % width_, index / width_};
}

// Linux XP2 RVA 0x2a49730
const Map::Plot* Map::GetPlot(int32_t index) const {
    return static_cast<uint32_t>(index) < plots_.size() ? &plots_[index] : nullptr;
}

// Linux XP2 RVA 0x2a48a30
const Map::Plot* Map::GetPlot(int32_t x, int32_t y) const {
    if (x == invalid_plot.x || y == invalid_plot.y) {
        return nullptr;
    }
    x = CoordRange(x, width_, wrap_x_);
    y = CoordRange(y, height_, wrap_y_);
    return IsPlot(x, y) ? GetPlot(GetPlotIndex(x, y)) : nullptr;
}

// Linux XP2 RVA 0x2a48ba0
const Map::Plot* Map::GetPlot(PlotCoord coord) const {
    return GetPlot(coord.x, coord.y);
}

// Linux XP2 RVA 0x2a49780
const Map::Plot* Map::GetPlotUnchecked(int32_t index) const {
    return &plots_.at(index);
}

// Linux XP2 RVA 0x2a48db0
const Map::Plot* Map::GetPlotUnchecked(int32_t x, int32_t y) const {
    return &plots_.at(GetPlotIndex(x, y));
}

// Linux XP2 RVA 0x2a48e10
const Map::Plot* Map::GetPlotUnchecked(PlotCoord coord) const {
    return &plots_.at(GetPlotIndex(coord.x, coord.y));
}

// Linux XP2 RVA 0x2a48ca0
const Map::Plot* Map::GetPlotCheckInvalid(int32_t x, int32_t y) const {
    if (x == invalid_plot.x || y == invalid_plot.y) return nullptr;
    return &plots_.at(GetPlotIndex(x, y));
}

// Linux XP2 RVA 0x2a48d20
const Map::Plot* Map::GetPlotCheckInvalid(PlotCoord coord) const {
    if (coord.x == invalid_plot.x || coord.y == invalid_plot.y) return nullptr;
    return &plots_.at(GetPlotIndex(coord.x, coord.y));
}

// Linux XP2 RVA 0x2a460f0
int32_t Map::GetTopLatitude() const { return top_latitude_; }

// Linux XP2 RVA 0x2a46100
int32_t Map::GetBottomLatitude() const { return bottom_latitude_; }

// Linux XP2 RVA 0x2799060
uint32_t Map::GetMapSize() const { return map_size_; }

// Linux XP2 RVA 0x2103f80
const Map::Plot* Map::GetPlotAtHex(int32_t q, int32_t r) const {
    return GetPlot(Hexspace::XToPlotX(q, r), r);
}

// Linux XP2 RVA 0x2104a50
const Map::Plot* Map::GetPlotFromDelta(PlotCoord origin, int32_t dq, int32_t dr) const {
    return GetPlot(translate(origin, dq, dr));
}

// Linux XP2 RVA 0x2103f20
const Map::Plot* Map::GetPlotFromDeltaWithRangeCheck(
    PlotCoord origin, int32_t dq, int32_t dr, int32_t range) const {
    return Hexspace::Distance(dq, dr) > range ? nullptr : GetPlotFromDelta(origin, dq, dr);
}

// Linux XP2 RVA 0x2143600
int32_t Map::GetPlotIndexFromDelta(PlotCoord origin, int32_t dq, int32_t dr) const {
    const auto coord = translate(origin, dq, dr);
    return IsPlot(coord) ? GetPlotIndex(coord) : -1;
}

// Linux XP2 RVA 0x2143560
int32_t Map::GetPlotIndexFromDeltaWithRangeCheck(
    PlotCoord origin, int32_t dq, int32_t dr, int32_t range) const {
    return Hexspace::Distance(dq, dr) > range ? -1 : GetPlotIndexFromDelta(origin, dq, dr);
}

// Linux XP2 RVA 0x1fe6bb0
const Map::Plot* Map::GetAdjacentPlot(int32_t x, int32_t y, int32_t direction) const {
    return GetPlot(step({x, y}, direction));
}

// Linux XP2 RVA 0x1fe2450
const Map::Plot* Map::GetAdjacentPlot(PlotCoord origin, int32_t direction) const {
    return GetAdjacentPlot(origin.x, origin.y, direction);
}

// Linux XP2 RVA 0x2426a30
PlotCoord Map::GetAdjacentPlotLocation(PlotCoord origin, int32_t direction) const {
    if (direction == -1) {
        return PlotCoord::Copy(origin);
    }
    const auto next = step(origin, direction);
    return {CoordRange(next.x, width_, wrap_x_), CoordRange(next.y, height_, wrap_y_)};
}

// Linux XP2 RVA 0x2d61480
int32_t Map::GetAdjacentPlotIndex(int32_t index, int32_t direction) const {
    return direction == -1 ? index : GetPlotIndex(GetAdjacentPlotLocation(GetPlotXY(index), direction));
}

// Linux XP2 RVA 0x2167b50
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

// Linux XP2 RVA 0x2166e70
PlotCoord Map::GetPlotDelta(
    PlotCoord first, PlotCoord second, int32_t width, int32_t /*height*/, bool wrap_x, bool /*wrap_y*/) {
    const auto dx = WrapCoordDifference(subtract(second.x, first.x), width, wrap_x);
    const auto q1 = Hexspace::PlotXToX(first);
    const auto q2 = Hexspace::PlotXToX(add(first.x, dx), second.y);
    return {WrapCoordDifference(subtract(q1, q2), width, wrap_x), subtract(first.y, second.y)};
}

// Linux XP2 RVA 0x26b0ee0
int32_t Map::GetDirectionToPlot(int32_t x1, int32_t y1, int32_t x2, int32_t y2) const {
    const auto q1 = Hexspace::PlotXToX(x1, y1);
    const auto q2 = Hexspace::PlotXToX(x2, y2);
    const auto dq = WrapCoordDifference(subtract(q2, q1), width_, wrap_x_);
    if (y2 > y1) {
        return dq < 0 ? 5 : 0;
    }
    if (y2 < y1) {
        return dq > 0 ? 2 : 3;
    }
    return dq > 0 ? 1 : (dq < 0 ? 4 : -1);
}

// Linux XP2 RVA 0x285f8a0
int32_t Map::GetDirectionToPlot(PlotCoord first, PlotCoord second) const {
    return GetDirectionToPlot(first.x, first.y, second.x, second.y);
}

// Linux XP2 RVA 0x2d613f0
int32_t Map::GetDirectionToPlot(int32_t first, int32_t second) const {
    return GetDirectionToPlot(GetPlotXY(first), GetPlotXY(second));
}

// Linux XP2 RVA 0x2004e60
int32_t Map::GetPlotDistance(int32_t x1, int32_t y1, int32_t x2, int32_t y2) const {
    const auto q1 = Hexspace::PlotXToX(x1, y1);
    const auto q2 = Hexspace::PlotXToX(x2, y2);
    const auto dq = subtract(q2, q1);
    const auto dr = subtract(y2, y1);
    const auto distance = Hexspace::Distance(dq, dr);
    return IsWrapX() ? wrapped_distance(distance, dq, dr, GetGridWidth()) : distance;
}

// Linux XP2 RVA 0x2003680
int32_t Map::GetPlotDistance(const PlotCoord& first, const PlotCoord& second) const {
    return GetPlotDistance(first.x, first.y, second.x, second.y);
}

// Linux XP2 RVA 0x21a38c0
int32_t Map::GetPlotDistance(int32_t first, int32_t second) const {
    const auto a = GetPlotXY(first);
    const auto b = GetPlotXY(second);
    return GetPlotDistance(a.x, a.y, b.x, b.y);
}

// Linux XP2 RVA 0x2a44850
void Hexspace::EnumerateNeighborhood(PlotCoord center, uint32_t radius, const Visitor& visit) {
    visit(center);
    // Native unsigned comparison repeats after rollover at UINT32_MAX.
    for (uint32_t r = 1; r <= radius; ++r) {
        enumerate_sides(center, r, false, visit);
    }
}

// Linux XP2 RVA 0x2a44b30
void Hexspace::EnumerateRing(PlotCoord center, uint32_t radius, const Visitor& visit) {
    if (radius == 0) {
        visit(center);
        return;
    }
    enumerate_sides(center, radius, false, visit);
}

// Linux XP2 RVA 0x2a44de0
void Hexspace::EnumerateRingClockwise(PlotCoord center, uint32_t radius, const Visitor& visit) {
    if (radius == 0) {
        visit(center);
        return;
    }
    enumerate_sides(center, radius, true, visit);
}

// Linux XP2 RVA 0x2a459e0
void Map::VisitNeighbor(PlotCoord axial, const Visitor& visit) const {
    visit_axial(*this, axial, visit);
}

// Linux XP2 RVA 0x2a447f0
void Map::IterateNeighbors(int32_t x, int32_t y, uint32_t radius, Visitor visit) const {
    Hexspace::EnumerateNeighborhood({Hexspace::PlotXToX(x, y), y}, radius,
        [this, &visit](PlotCoord point) { VisitNeighbor(point, visit); });
}

// Linux XP2 RVA 0x2a449e0
void Map::IterateNeighbors(const PlotCoord& center, uint32_t radius, Visitor visit) const {
    const auto [x, y] = center;
    IterateNeighbors(x, y, radius, visit);
}

// Linux XP2 RVA 0x2a44a50
void Map::IterateNeighbors(const Plot* center, uint32_t radius, Visitor visit) const {
    const auto x = center->GetX();
    const auto y = center->GetY();
    IterateNeighbors(x, y, radius, visit);
}

// Linux XP2 RVA 0x2a45a40
void Map::VisitRing(PlotCoord axial, const Visitor& visit) const {
    visit_axial(*this, axial, visit);
}

// Linux XP2 RVA 0x2a44ad0
void Map::IterateRing(int32_t x, int32_t y, uint32_t radius, Visitor visit) const {
    Hexspace::EnumerateRing({Hexspace::PlotXToX(x, y), y}, radius,
        [this, &visit](PlotCoord point) { VisitRing(point, visit); });
}

// Linux XP2 RVA 0x2a44c90
void Map::IterateRing(const PlotCoord& center, uint32_t radius, Visitor visit) const {
    const auto [x, y] = center;
    IterateRing(x, y, radius, visit);
}

// Linux XP2 RVA 0x2a44d00
void Map::IterateRing(const Plot* center, uint32_t radius, Visitor visit) const {
    const auto x = center->GetX();
    const auto y = center->GetY();
    IterateRing(x, y, radius, visit);
}

// Linux XP2 RVA 0x2a45aa0
void Map::VisitRingClockwise(PlotCoord axial, const Visitor& visit) const {
    visit_axial(*this, axial, visit);
}

// Linux XP2 RVA 0x2a44d80
void Map::IterateRingClockwise(int32_t x, int32_t y, uint32_t radius, Visitor visit) const {
    Hexspace::EnumerateRingClockwise({Hexspace::PlotXToX(x, y), y}, radius,
        [this, &visit](PlotCoord point) { VisitRingClockwise(point, visit); });
}

// Linux XP2 RVA 0x2a44f40
void Map::IterateRingClockwise(const PlotCoord& center, uint32_t radius, Visitor visit) const {
    const auto [x, y] = center;
    IterateRingClockwise(x, y, radius, visit);
}

// Linux XP2 RVA 0x2a44fb0
void Map::IterateRingClockwise(const Plot* center, uint32_t radius, Visitor visit) const {
    const auto x = center->GetX();
    const auto y = center->GetY();
    IterateRingClockwise(x, y, radius, visit);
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

#if 0 // XP2 scaffold
// GameCore::Map::IInstance
// XP2 pending 0x2a443f0
c6::Map::~Map() {
    /* XP2 assembly
    0x2a443f0: ud2
    */
    throw "TODO: reconstruct 0x2a443f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::IInstance::ComponentEntry
// XP2 pending 0x2a45bd0
GameCore::Map::IInstance::ComponentEntry::ComponentEntry() {
    /* XP2 assembly
    0x2a45bd0: push   rbx
    0x2a45bd1: mov    rbx,rdi
    0x2a45bd4: lea    rdi,[rbx+0x8]
    0x2a45bd8: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2a45bdd: mov    QWORD PTR [rbx+0x30],0x0
    0x2a45be5: pop    rbx
    0x2a45be6: ret
    */
    throw "TODO: reconstruct 0x2a45bd0";
}
// XP2 pending 0x2a45bf0
GameCore::Map::IInstance::ComponentEntry::~ComponentEntry() {
    /* XP2 assembly
    0x2a45bf0: push   rbx
    0x2a45bf1: mov    rbx,rdi
    0x2a45bf4: lea    rdi,[rbx+0x10]
    0x2a45bf8: call   1f8dba0 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::~function()@plt>
    0x2a45bfd: add    rbx,0x8
    0x2a45c01: mov    rdi,rbx
    0x2a45c04: pop    rbx
    0x2a45c05: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x2a45bf0";
}
// XP2 pending 0x2a46620
GameCore::Map::IInstance::ComponentEntry::ComponentEntry(GameCore::Map::IInstance::ComponentEntry &&) {
    /* XP2 assembly
    0x2a46620: push   r14
    0x2a46622: push   rbx
    0x2a46623: push   rax
    0x2a46624: mov    r14,rsi
    0x2a46627: mov    rbx,rdi
    0x2a4662a: mov    eax,DWORD PTR [r14]
    0x2a4662d: mov    DWORD PTR [rbx],eax
    0x2a4662f: lea    rdi,[rbx+0x8]
    0x2a46633: lea    rsi,[r14+0x8]
    0x2a46637: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2a4663c: add    rbx,0x10
    0x2a46640: add    r14,0x10
    0x2a46644: mov    rdi,rbx
    0x2a46647: mov    rsi,r14
    0x2a4664a: add    rsp,0x8
    0x2a4664e: pop    rbx
    0x2a4664f: pop    r14
    0x2a46651: jmp    1f698d0 <std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>::function(std::__1::function<GameCore::Map::Component::IInstance* (GameCore::Map::IInstance*)>&&)@plt>
    */
    throw "TODO: reconstruct 0x2a46620";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::TPlotCoord2<int>
// XP2 pending 0x1fcda00
c6::PlotCoord::TPlotCoord2(int ii, int jj) {
    /* XP2 assembly
    0x1fcda00: mov    DWORD PTR [rdi],esi
    0x1fcda02: mov    DWORD PTR [rdi+0x4],edx
    0x1fcda05: ret
    */
    throw "TODO: reconstruct 0x1fcda00";
}
// XP2 pending 0x2ca81a0
c6::PlotCoord::operator int *() {
    /* XP2 assembly
    0x2ca81a0: mov    rax,rdi
    0x2ca81a3: ret
    */
    throw "TODO: reconstruct 0x2ca81a0";
}
// XP2 pending 0x24249e0
c6::PlotCoord::operator const int *() const {
    /* XP2 assembly
    0x24249e0: mov    rax,rdi
    0x24249e3: ret
    */
    throw "TODO: reconstruct 0x24249e0";
}
#endif // XP2 scaffold
