#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Component/IInstance.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <charconv>
#include <limits>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <string>

namespace Simulation {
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

void visit_axial(const GameCore::Map::IInstance& map, PlotCoord axial, const GameCore::Map::IInstance::Visitor& visit) {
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

}

namespace GameCore::Map {

// Linux XP2 RVA 0x2c48300
int32_t IInstance::GetPlotDistance(
    int32_t x1, int32_t y1, int32_t x2, int32_t y2, int32_t width,
    int32_t /*height*/, bool wrap_x, bool /*wrap_y*/) {
    const auto q1 = Simulation::Hexspace::PlotXToX(x1, y1);
    const auto q2 = Simulation::Hexspace::PlotXToX(x2, y2);
    const auto dq = Simulation::subtract(q2, q1);
    const auto dr = Simulation::subtract(y2, y1);
    const auto distance = Simulation::Hexspace::Distance(dq, dr);
    return wrap_x ? Simulation::wrapped_distance(distance, dq, dr, width) : distance;
}

// Linux XP2 RVA 0x2c48240
int32_t IInstance::GetPlotDistance(
    Simulation::PlotCoord first, Simulation::PlotCoord second, int32_t width, int32_t height,
    bool wrap_x, bool wrap_y) {
    return GetPlotDistance(first.x, first.y, second.x, second.y, width, height, wrap_x, wrap_y);
}

// Linux XP2 RVA 0x243bb00
int32_t IInstance::CoordRange(int32_t value, int32_t size, bool wrap) {
    if (!wrap || (value >= 0 && value < size)) {
        return value;
    }
    if (size == 0 || (size == -1 && value == std::numeric_limits<int32_t>::min())) {
        throw std::invalid_argument("Coordinate range would fault on signed division");
    }
    // Negative exact multiples range to size, outside a positive map dimension.
    const auto remainder = value % size;
    return value < 0 ? Simulation::add(remainder, size) : remainder;
}

// Linux XP2 RVA 0x2bbc630
Simulation::PlotCoord IInstance::GetAdjacentPlotCoord(
    int32_t x, int32_t y, int32_t direction, int32_t width, int32_t height,
    bool wrap_x, bool wrap_y) {
    if (width <= 0 || height <= 0) {
        throw std::invalid_argument("Geometry dimensions must be positive");
    }
    const auto next = Simulation::step({x, y}, direction);
    const auto ranged_x = CoordRange(next.x, width, wrap_x);
    const auto ranged_y = CoordRange(next.y, height, wrap_y);
    if (ranged_x < 0 || ranged_y < 0 || ranged_x >= width || ranged_y >= height) {
        return Simulation::invalid_plot;
    }
    return {ranged_x, ranged_y};
}

// Linux XP2 RVA 0x2c48160
Simulation::PlotCoord IInstance::GetAdjacentPlotCoord(
    Simulation::PlotCoord origin, int32_t direction, int32_t width, int32_t height,
    bool wrap_x, bool wrap_y) {
    return GetAdjacentPlotCoord(origin.x, origin.y, direction, width, height, wrap_x, wrap_y);
}

// Linux XP2 RVA 0x20f31b0
int32_t IInstance::Plot::GetX() const {
    return static_cast<std::int16_t>(location.x);
}

// Linux XP2 RVA 0x20f31c0
int32_t IInstance::Plot::GetY() const {
    return static_cast<std::int16_t>(location.y);
}

// Linux XP2 RVA 0x1fe2230
Simulation::PlotCoord IInstance::Plot::GetLocation() const {
    return Simulation::PlotCoord::FromXY(GetX(), GetY());
}

// Linux XP2 RVA 0x2bc8d90
int32_t IInstance::Plot::GetIndex(const IInstance& map) const {
    return map.GetPlotIndex(GetX(), GetY());
}

IInstance::IInstance(int32_t width, int32_t height, bool wrap_x, bool wrap_y)
    : owned_{.width_ = width, .height_ = height, .wrap_x_ = wrap_x, .wrap_y_ = wrap_y, .plots_ = {}} {
    const auto count = static_cast<std::int64_t>(width) * height;
    if (width <= 0 || height <= 0 || count > std::numeric_limits<int32_t>::max()) {
        throw std::invalid_argument("Map dimensions must yield a positive signed plot count");
    }
    storage().plots_.reserve(count);
    for (int32_t index = 0; index < count; ++index) {
        storage().plots_.push_back({index, GetPlotXY(index)});
    }
}

// Linux XP2 RVA 0x2004f10
bool IInstance::IsWrapX() const {
    return storage().wrap_x_;
}

// Linux XP2 RVA 0x2166e60
bool IInstance::IsWrapY() const {
    return storage().wrap_y_;
}

// Linux XP2 RVA 0x2004f20
int32_t IInstance::GetGridWidth() const {
    return storage().width_;
}

// Linux XP2 RVA 0x21436d0
int32_t IInstance::GetGridHeight() const {
    return storage().height_;
}

// Linux XP2 RVA 0x2d072d0
std::array<int32_t, 2> IInstance::GetGridDimensions() const {
    return {GetGridWidth(), GetGridHeight()};
}

// Linux XP2 RVA 0x2a44690
int32_t IInstance::GetMaxPlotDistance() const {
    const auto x = IsWrapX() ? GetGridWidth() / 2 : GetGridWidth() - 1;
    const auto y = IsWrapY() ? GetGridHeight() / 2 : GetGridHeight() - 1;
    return std::max(1, GetPlotDistance(0, 0, x, y));
}

// Linux XP2 RVA 0x243d0b0
IInstance::Plot* IInstance::EditPlotFromDelta(Simulation::PlotCoord origin, int32_t dq, int32_t dr) {
    const auto* p = GetPlot(Simulation::translate(origin, dq, dr));
    return p ? &storage().plots_[p->index] : nullptr;
}

// Linux XP2 RVA 0x242d640
IInstance::Plot* IInstance::EditPlotFromDeltaWithRangeCheck(Simulation::PlotCoord origin, int32_t dq, int32_t dr, int32_t range) {
    return Simulation::Hexspace::Distance(dq, dr) > range ? nullptr : EditPlotFromDelta(origin, dq, dr);
}

// Linux XP2 RVA 0x2bd7ae0
IInstance::Plot* IInstance::EditAdjacentPlot(int32_t x, int32_t y, int32_t direction) {
    const auto* p = GetPlot(Simulation::step({x, y}, direction));
    return p ? &storage().plots_[p->index] : nullptr;
}

// Linux XP2 RVA 0x2bd7bd0
IInstance::Plot* IInstance::EditAdjacentPlot(Simulation::PlotCoord origin, int32_t direction) {
    return EditAdjacentPlot(origin.x, origin.y, direction);
}

// Linux XP2 RVA 0x2a45030
void IInstance::IterateEdgeNeighbors(const Simulation::PlotCoord& origin, int32_t direction, EdgeVisitor visit) const {
    if (const auto* p = GetPlot(origin)) IterateEdgeNeighbors(p, direction, visit);
}

// Linux XP2 RVA 0x2a450a0
void IInstance::IterateEdgeNeighbors(const Plot* p, int32_t direction, EdgeVisitor visit) const {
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
void IInstance::IterateEdgeEndpoints(const Simulation::PlotCoord& origin, int32_t direction, EndpointVisitor visit) const {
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
void IInstance::IterateEdgeEndpoints(const Plot* p, int32_t direction, EndpointVisitor visit) const {
    if (p) IterateEdgeEndpoints(p->GetLocation(), direction, visit);
}

// Linux XP2 RVA 0x2036a60
uint32_t IInstance::GetPlotCount() const {
    return static_cast<uint32_t>(storage().width_) * static_cast<uint32_t>(storage().height_);
}

// Linux XP2 RVA 0x2799070
bool IInstance::IsPlot(uint32_t index) const {
    return index < GetPlotCount();
}

// Linux XP2 RVA 0x2143670
bool IInstance::IsPlot(int32_t x, int32_t y) const {
    return x >= 0 && x < storage().width_ && y >= 0 && y < storage().height_;
}

// Linux XP2 RVA 0x27993b0
bool IInstance::IsPlot(Simulation::PlotCoord coord) const {
    return IsPlot(coord.x, coord.y);
}

// Linux XP2 RVA 0x21436b0
int32_t IInstance::GetPlotIndex(int32_t x, int32_t y) const {
    return std::bit_cast<int32_t>(static_cast<uint32_t>(y) * static_cast<uint32_t>(storage().width_) +
                                  static_cast<uint32_t>(x));
}

// Linux XP2 RVA 0x20a8e50
int32_t IInstance::GetPlotIndex(Simulation::PlotCoord coord) const {
    return GetPlotIndex(coord.x, coord.y);
}

// Linux XP2 RVA 0x21a3ee0
Simulation::PlotCoord IInstance::GetPlotXY(int32_t index) const {
    return {index % storage().width_, index / storage().width_};
}

// Linux XP2 RVA 0x2a49730
const IInstance::Plot* IInstance::GetPlot(int32_t index) const {
    return static_cast<uint32_t>(index) < storage().plots_.size() ? &storage().plots_[index] : nullptr;
}

// Linux XP2 RVA 0x2a48a30
const IInstance::Plot* IInstance::GetPlot(int32_t x, int32_t y) const {
    if (x == Simulation::invalid_plot.x || y == Simulation::invalid_plot.y) {
        return nullptr;
    }
    x = CoordRange(x, storage().width_, storage().wrap_x_);
    y = CoordRange(y, storage().height_, storage().wrap_y_);
    return IsPlot(x, y) ? GetPlot(GetPlotIndex(x, y)) : nullptr;
}

// Linux XP2 RVA 0x2a48ba0
const IInstance::Plot* IInstance::GetPlot(Simulation::PlotCoord coord) const {
    return GetPlot(coord.x, coord.y);
}

// Linux XP2 RVA 0x2a49780
const IInstance::Plot* IInstance::GetPlotUnchecked(int32_t index) const {
    return &storage().plots_.at(index);
}

// Linux XP2 RVA 0x2a48db0
const IInstance::Plot* IInstance::GetPlotUnchecked(int32_t x, int32_t y) const {
    return &storage().plots_.at(GetPlotIndex(x, y));
}

// Linux XP2 RVA 0x2a48e10
const IInstance::Plot* IInstance::GetPlotUnchecked(Simulation::PlotCoord coord) const {
    return &storage().plots_.at(GetPlotIndex(coord.x, coord.y));
}

// Linux XP2 RVA 0x2a48ca0
const IInstance::Plot* IInstance::GetPlotCheckInvalid(int32_t x, int32_t y) const {
    if (x == Simulation::invalid_plot.x || y == Simulation::invalid_plot.y) return nullptr;
    return &storage().plots_.at(GetPlotIndex(x, y));
}

// Linux XP2 RVA 0x2a48d20
const IInstance::Plot* IInstance::GetPlotCheckInvalid(Simulation::PlotCoord coord) const {
    if (coord.x == Simulation::invalid_plot.x || coord.y == Simulation::invalid_plot.y) return nullptr;
    return &storage().plots_.at(GetPlotIndex(coord.x, coord.y));
}

// Linux XP2 RVA 0x2a460f0
int32_t IInstance::GetTopLatitude() const { return storage().top_latitude_; }

// Linux XP2 RVA 0x2a46100
int32_t IInstance::GetBottomLatitude() const { return storage().bottom_latitude_; }

// Linux XP2 RVA 0x2799060
uint32_t IInstance::GetMapSize() const { return storage().map_size_; }

// Linux XP2 RVA 0x2103f80
const IInstance::Plot* IInstance::GetPlotAtHex(int32_t q, int32_t r) const {
    return GetPlot(Simulation::Hexspace::XToPlotX(q, r), r);
}

// Linux XP2 RVA 0x2104a50
const IInstance::Plot* IInstance::GetPlotFromDelta(Simulation::PlotCoord origin, int32_t dq, int32_t dr) const {
    return GetPlot(Simulation::translate(origin, dq, dr));
}

// Linux XP2 RVA 0x2103f20
const IInstance::Plot* IInstance::GetPlotFromDeltaWithRangeCheck(
    Simulation::PlotCoord origin, int32_t dq, int32_t dr, int32_t range) const {
    return Simulation::Hexspace::Distance(dq, dr) > range ? nullptr : GetPlotFromDelta(origin, dq, dr);
}

// Linux XP2 RVA 0x2143600
int32_t IInstance::GetPlotIndexFromDelta(Simulation::PlotCoord origin, int32_t dq, int32_t dr) const {
    const auto coord = Simulation::translate(origin, dq, dr);
    return IsPlot(coord) ? GetPlotIndex(coord) : -1;
}

// Linux XP2 RVA 0x2143560
int32_t IInstance::GetPlotIndexFromDeltaWithRangeCheck(
    Simulation::PlotCoord origin, int32_t dq, int32_t dr, int32_t range) const {
    return Simulation::Hexspace::Distance(dq, dr) > range ? -1 : GetPlotIndexFromDelta(origin, dq, dr);
}

// Linux XP2 RVA 0x1fe6bb0
const IInstance::Plot* IInstance::GetAdjacentPlot(int32_t x, int32_t y, int32_t direction) const {
    return GetPlot(Simulation::step({x, y}, direction));
}

// Linux XP2 RVA 0x1fe2450
const IInstance::Plot* IInstance::GetAdjacentPlot(Simulation::PlotCoord origin, int32_t direction) const {
    return GetAdjacentPlot(origin.x, origin.y, direction);
}

// Linux XP2 RVA 0x2426a30
Simulation::PlotCoord IInstance::GetAdjacentPlotLocation(Simulation::PlotCoord origin, int32_t direction) const {
    if (direction == -1) {
        return Simulation::PlotCoord::Copy(origin);
    }
    const auto next = Simulation::step(origin, direction);
    return {CoordRange(next.x, storage().width_, storage().wrap_x_), CoordRange(next.y, storage().height_, storage().wrap_y_)};
}

// Linux XP2 RVA 0x2d61480
int32_t IInstance::GetAdjacentPlotIndex(int32_t index, int32_t direction) const {
    return direction == -1 ? index : GetPlotIndex(GetAdjacentPlotLocation(GetPlotXY(index), direction));
}

// Linux XP2 RVA 0x2167b50
int32_t IInstance::WrapCoordDifference(int32_t delta, uint32_t size, bool wrap) {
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
Simulation::PlotCoord IInstance::GetPlotDelta(
    Simulation::PlotCoord first, Simulation::PlotCoord second, int32_t width, int32_t /*height*/, bool wrap_x, bool /*wrap_y*/) {
    const auto dx = WrapCoordDifference(Simulation::subtract(second.x, first.x), width, wrap_x);
    const auto q1 = Simulation::Hexspace::PlotXToX(first);
    const auto q2 = Simulation::Hexspace::PlotXToX(Simulation::add(first.x, dx), second.y);
    return {WrapCoordDifference(Simulation::subtract(q1, q2), width, wrap_x), Simulation::subtract(first.y, second.y)};
}

// Linux XP2 RVA 0x26b0ee0
int32_t IInstance::GetDirectionToPlot(int32_t x1, int32_t y1, int32_t x2, int32_t y2) const {
    const auto q1 = Simulation::Hexspace::PlotXToX(x1, y1);
    const auto q2 = Simulation::Hexspace::PlotXToX(x2, y2);
    const auto dq = WrapCoordDifference(Simulation::subtract(q2, q1), storage().width_, storage().wrap_x_);
    if (y2 > y1) {
        return dq < 0 ? 5 : 0;
    }
    if (y2 < y1) {
        return dq > 0 ? 2 : 3;
    }
    return dq > 0 ? 1 : (dq < 0 ? 4 : -1);
}

// Linux XP2 RVA 0x285f8a0
int32_t IInstance::GetDirectionToPlot(Simulation::PlotCoord first, Simulation::PlotCoord second) const {
    return GetDirectionToPlot(first.x, first.y, second.x, second.y);
}

// Linux XP2 RVA 0x2d613f0
int32_t IInstance::GetDirectionToPlot(int32_t first, int32_t second) const {
    return GetDirectionToPlot(GetPlotXY(first), GetPlotXY(second));
}

// Linux XP2 RVA 0x2004e60
int32_t IInstance::GetPlotDistance(int32_t x1, int32_t y1, int32_t x2, int32_t y2) const {
    const auto q1 = Simulation::Hexspace::PlotXToX(x1, y1);
    const auto q2 = Simulation::Hexspace::PlotXToX(x2, y2);
    const auto dq = Simulation::subtract(q2, q1);
    const auto dr = Simulation::subtract(y2, y1);
    const auto distance = Simulation::Hexspace::Distance(dq, dr);
    return IsWrapX() ? Simulation::wrapped_distance(distance, dq, dr, GetGridWidth()) : distance;
}

// Linux XP2 RVA 0x2003680
int32_t IInstance::GetPlotDistance(const Simulation::PlotCoord& first, const Simulation::PlotCoord& second) const {
    return GetPlotDistance(first.x, first.y, second.x, second.y);
}

// Linux XP2 RVA 0x21a38c0
int32_t IInstance::GetPlotDistance(int32_t first, int32_t second) const {
    const auto a = GetPlotXY(first);
    const auto b = GetPlotXY(second);
    return GetPlotDistance(a.x, a.y, b.x, b.y);
}

} // namespace GameCore::Map

namespace Simulation {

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

}

namespace GameCore::Map {

// Linux XP2 RVA 0x2a459e0
void IInstance::VisitNeighbor(Simulation::PlotCoord axial, const Visitor& visit) const {
    Simulation::visit_axial(*this, axial, visit);
}

// Linux XP2 RVA 0x2a447f0
void IInstance::IterateNeighbors(int32_t x, int32_t y, uint32_t radius, Visitor visit) const {
    Simulation::Hexspace::EnumerateNeighborhood({Simulation::Hexspace::PlotXToX(x, y), y}, radius,
        [this, &visit](Simulation::PlotCoord point) { VisitNeighbor(point, visit); });
}

// Linux XP2 RVA 0x2a449e0
void IInstance::IterateNeighbors(const Simulation::PlotCoord& center, uint32_t radius, Visitor visit) const {
    const auto [x, y] = center;
    IterateNeighbors(x, y, radius, visit);
}

// Linux XP2 RVA 0x2a44a50
void IInstance::IterateNeighbors(const Plot* center, uint32_t radius, Visitor visit) const {
    const auto x = center->GetX();
    const auto y = center->GetY();
    IterateNeighbors(x, y, radius, visit);
}

// Linux XP2 RVA 0x2a45a40
void IInstance::VisitRing(Simulation::PlotCoord axial, const Visitor& visit) const {
    Simulation::visit_axial(*this, axial, visit);
}

// Linux XP2 RVA 0x2a44ad0
void IInstance::IterateRing(int32_t x, int32_t y, uint32_t radius, Visitor visit) const {
    Simulation::Hexspace::EnumerateRing({Simulation::Hexspace::PlotXToX(x, y), y}, radius,
        [this, &visit](Simulation::PlotCoord point) { VisitRing(point, visit); });
}

// Linux XP2 RVA 0x2a44c90
void IInstance::IterateRing(const Simulation::PlotCoord& center, uint32_t radius, Visitor visit) const {
    const auto [x, y] = center;
    IterateRing(x, y, radius, visit);
}

// Linux XP2 RVA 0x2a44d00
void IInstance::IterateRing(const Plot* center, uint32_t radius, Visitor visit) const {
    const auto x = center->GetX();
    const auto y = center->GetY();
    IterateRing(x, y, radius, visit);
}

// Linux XP2 RVA 0x2a45aa0
void IInstance::VisitRingClockwise(Simulation::PlotCoord axial, const Visitor& visit) const {
    Simulation::visit_axial(*this, axial, visit);
}

// Linux XP2 RVA 0x2a44d80
void IInstance::IterateRingClockwise(int32_t x, int32_t y, uint32_t radius, Visitor visit) const {
    Simulation::Hexspace::EnumerateRingClockwise({Simulation::Hexspace::PlotXToX(x, y), y}, radius,
        [this, &visit](Simulation::PlotCoord point) { VisitRingClockwise(point, visit); });
}

// Linux XP2 RVA 0x2a44f40
void IInstance::IterateRingClockwise(const Simulation::PlotCoord& center, uint32_t radius, Visitor visit) const {
    const auto [x, y] = center;
    IterateRingClockwise(x, y, radius, visit);
}

// Linux XP2 RVA 0x2a44fb0
void IInstance::IterateRingClockwise(const Plot* center, uint32_t radius, Visitor visit) const {
    const auto x = center->GetX();
    const auto y = center->GetY();
    IterateRingClockwise(x, y, radius, visit);
}

} // namespace GameCore::Map

namespace Simulation {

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
            : GameCore::Map::IInstance::GetPlotDistance(first, second, width, 0, wrap, false);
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
        const auto result = GameCore::Map::IInstance::GetAdjacentPlotCoord(origin, direction, width, height, wrap_x, wrap_y);
        output << std::to_string(result.x) << ' ' << std::to_string(result.y) << '\n';
        break;
    }
    default:
        throw std::invalid_argument("Unknown geometry operation");
    }
}

}  // namespace Simulation

namespace GameCore::Map {

// Linux XP2 RVA 0x2a443c0
// Linux XP2 RVA 0x2a443f0
IInstance::~IInstance() {
    // XP2 libc++ destroys the factories in reverse before the live container.
    while (!m_kComponentRegistry.empty()) m_kComponentRegistry.pop_back();
}

// Linux XP2 RVA 0x2a44510
void IInstance::RegisterComponents() {}

// Linux XP2 RVA 0x2a44400
int IInstance::RegisterComponent(const char* name, Factory create) {
    if (!name) return -1;
    const auto hash = GameCore::Utilities::MakeHash(name);
    for (std::size_t i = 0; i < m_kComponentRegistry.size(); ++i) {
        auto& entry = m_kComponentRegistry[i];
        if (entry.hash != hash) continue;
        entry.name = name;
        entry.create = create;
        return static_cast<int>(i);
    }
    ComponentEntry entry;
    entry.hash = hash;
    entry.name = name;
    entry.create = create;
    m_kComponentRegistry.push_back(std::move(entry));
    return static_cast<int>(m_kComponentRegistry.size() - 1);
}

// Linux XP2 RVA 0x2a44520
void IInstance::CreateComponents() {
    for (const auto& entry : m_kComponentRegistry) {
        auto instance = entry.create(this);
        AddComponent(std::move(instance), entry.name.c_str());
    }
}

IInstance::IInstance() = default;
IInstance::IInstance(Storage& grid) : borrowed_(&grid) {}
IInstance::IInstance(const IInstance& source) : owned_(source.storage()) {}
IInstance& IInstance::operator=(const IInstance& source) {
    storage() = source.storage();
    return *this;
}

IInstance::Storage& IInstance::storage() { return borrowed_ ? *borrowed_ : owned_; }
const IInstance::Storage& IInstance::storage() const { return borrowed_ ? *borrowed_ : owned_; }

} // namespace GameCore::Map

namespace Simulation::Map {

LiveCityMap::LiveCityMap() = default;
LiveCityMap::LiveCityMap(const LiveCityMap& source) : IInstance(source) {}
LiveCityMap& LiveCityMap::operator=(const LiveCityMap& source) {
    IInstance::operator=(source);
    return *this;
}

const GameCore::Map::CityContainer& LiveCityMap::GetCities() const { return cities; }
GameCore::Map::CityContainer& LiveCityMap::EditCities() { return cities; }
bool LiveCityMap::IsKindOf(unsigned int type) const { return type == 0; }
bool LiveCityMap::IsFinalKindOf(unsigned int type) const { return type == 0; }

} // namespace Simulation::Map
