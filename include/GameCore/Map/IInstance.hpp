#pragma once

#include "XP2/Types.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <iosfwd>
#include <type_traits>
#include <vector>

namespace GameCore::Map { struct Instance; }

namespace Simulation {
namespace Components { struct Map; }

template<class Scalar>
// Linux XP2 template TPlotCoord2.TPlotCoord2
// Linux XP2 template TPlotCoord2.operator=
struct TPlotCoord2 {
    Scalar x;
    Scalar y;

    // Linux XP2 template TPlotCoord2.data
    constexpr operator Scalar*() { return &x; }
    constexpr operator const Scalar*() const { return &x; }

    // Named constructors retain aggregate initialization for existing callers.
    // Linux XP2 RVA 0x1fcce90
    [[nodiscard]] static constexpr TPlotCoord2 Default() { return {-9999, -9999}; }

    // Linux XP2 RVA 0x1fe6b30
    [[nodiscard]] static constexpr TPlotCoord2 FromXY(Scalar x, Scalar y) {
        return {x, y};
    }

    // Linux XP2 RVA 0x1fe4d10
    [[nodiscard]] static constexpr TPlotCoord2 Copy(const TPlotCoord2& source) {
        return {source.x, source.y};
    }

    // Linux XP2 RVA 0x2d084f0
    [[nodiscard]] static constexpr TPlotCoord2 FromInt2(const std::array<Scalar, 2>& pair) {
        return {pair[0], pair[1]};
    }

    // Linux XP2 RVA 0x1fe5510
    void SetInvalid() { *this = Default(); }

    // Linux XP2 RVA 0x2c482f0
    void set(Scalar new_x, Scalar new_y) {
        x = new_x;
        y = new_y;
    }

    // Linux XP2 RVA 0x1fe2340
    [[nodiscard]] bool IsValid() const { return x > Default().x && y > Default().y; }

    // Linux XP2 RVA 0x1fe29c0
    // Linux XP2 template TPlotCoord2.operator==
    bool operator==(const TPlotCoord2&) const = default;

    // Linux XP2 RVA 0x2127f00
    constexpr bool operator!=(const TPlotCoord2& rhs) const { return !(*this == rhs); }

    // Linux XP2 RVA 0x2d027b0
    TPlotCoord2& operator+=(const TPlotCoord2& rhs) {
        using Unsigned = std::make_unsigned_t<Scalar>;
        x = static_cast<Scalar>(Unsigned(x) + Unsigned(rhs.x));
        y = static_cast<Scalar>(Unsigned(y) + Unsigned(rhs.y));
        return *this;
    }

    // Linux XP2 RVA 0x2d03240
    [[nodiscard]] TPlotCoord2 operator-(TPlotCoord2 rhs) const {
        using Unsigned = std::make_unsigned_t<Scalar>;
        return {static_cast<Scalar>(Unsigned(x) - Unsigned(rhs.x)),
                static_cast<Scalar>(Unsigned(y) - Unsigned(rhs.y))};
    }
};

using PlotCoord = TPlotCoord2<std::int32_t>;

struct Hexspace {
    struct Direction {
        using Offsets = std::array<std::int32_t, 6>;
        [[nodiscard]] static const Offsets& X();
        [[nodiscard]] static const Offsets& Y();
        [[nodiscard]] static std::int32_t X(std::int32_t direction);
        [[nodiscard]] static std::int32_t Y(std::int32_t direction);
        [[nodiscard]] static std::int32_t TurnAround(std::int32_t direction);
        [[nodiscard]] static std::int32_t TurnRight(std::int32_t direction);
        [[nodiscard]] static std::int32_t TurnLeft(std::int32_t direction);

    };

    [[nodiscard]] static std::int32_t PlotXToX(std::int32_t x, std::int32_t y);
    [[nodiscard]] static std::int32_t PlotXToX(const PlotCoord& plot);
    [[nodiscard]] static std::int32_t XToPlotX(std::int32_t q, std::int32_t r);
    [[nodiscard]] static std::int32_t XToPlotX(const PlotCoord& axial);

    // Both center and emitted coordinates are axial. No map filtering here.
    using Visitor = std::function<void(PlotCoord)>;
    static void EnumerateNeighborhood(PlotCoord center, std::uint32_t radius, const Visitor& visit);
    static void EnumerateRing(PlotCoord center, std::uint32_t radius, const Visitor& visit);
    static void EnumerateRingClockwise(PlotCoord center, std::uint32_t radius, const Visitor& visit);

    [[nodiscard]] static std::int32_t Distance(std::int32_t dq, std::int32_t dr);
};

}

namespace GameCore::Map {

struct IInstance {
    // Only plot identity and location are needed for geometry.
    struct Plot {
        std::int32_t index;
        Simulation::PlotCoord location;

        [[nodiscard]] std::int32_t GetX() const;
        [[nodiscard]] std::int32_t GetY() const;
        [[nodiscard]] Simulation::PlotCoord GetLocation() const;
        [[nodiscard]] std::int32_t GetIndex(const IInstance& map) const;
    };
    using Visitor = std::function<void(const Plot*)>;

    IInstance(std::int32_t width, std::int32_t height, bool wrap_x, bool wrap_y);

    [[nodiscard]] bool IsWrapX() const;
    [[nodiscard]] bool IsWrapY() const;
    [[nodiscard]] std::int32_t GetGridWidth() const;
    [[nodiscard]] std::int32_t GetGridHeight() const;
    [[nodiscard]] std::array<std::int32_t, 2> GetGridDimensions() const;
    [[nodiscard]] std::int32_t GetMaxPlotDistance() const;
    [[nodiscard]] std::uint32_t GetPlotCount() const;
    [[nodiscard]] bool IsPlot(std::uint32_t index) const;
    [[nodiscard]] bool IsPlot(std::int32_t x, std::int32_t y) const;
    [[nodiscard]] bool IsPlot(Simulation::PlotCoord coord) const;
    // These conversions do not check bounds or normalize coordinates.
    [[nodiscard]] std::int32_t GetPlotIndex(std::int32_t x, std::int32_t y) const;
    [[nodiscard]] std::int32_t GetPlotIndex(Simulation::PlotCoord coord) const;
    [[nodiscard]] Simulation::PlotCoord GetPlotXY(std::int32_t index) const;

    [[nodiscard]] const Plot* GetPlot(std::int32_t index) const;
    [[nodiscard]] const Plot* GetPlot(std::int32_t x, std::int32_t y) const;
    [[nodiscard]] const Plot* GetPlot(Simulation::PlotCoord coord) const;
    // Raw addressing accepts a valid dense index even across a row boundary.
    [[nodiscard]] const Plot* GetPlotUnchecked(std::int32_t index) const;
    [[nodiscard]] const Plot* GetPlotUnchecked(std::int32_t x, std::int32_t y) const;
    [[nodiscard]] const Plot* GetPlotUnchecked(Simulation::PlotCoord coord) const;
    [[nodiscard]] const Plot* GetPlotCheckInvalid(std::int32_t x, std::int32_t y) const;
    [[nodiscard]] const Plot* GetPlotCheckInvalid(Simulation::PlotCoord coord) const;
    [[nodiscard]] std::int32_t GetTopLatitude() const;
    [[nodiscard]] std::int32_t GetBottomLatitude() const;
    [[nodiscard]] std::uint32_t GetMapSize() const;

    [[nodiscard]] const Plot* GetPlotAtHex(std::int32_t q, std::int32_t r) const;
    [[nodiscard]] const Plot* GetPlotFromDelta(
        Simulation::PlotCoord origin, std::int32_t dq, std::int32_t dr) const;
    [[nodiscard]] const Plot* GetPlotFromDeltaWithRangeCheck(
        Simulation::PlotCoord origin, std::int32_t dq, std::int32_t dr, std::int32_t range) const;
    [[nodiscard]] Plot* EditPlotFromDelta(Simulation::PlotCoord origin, std::int32_t dq, std::int32_t dr);
    [[nodiscard]] Plot* EditPlotFromDeltaWithRangeCheck(
        Simulation::PlotCoord origin, std::int32_t dq, std::int32_t dr, std::int32_t range);
    [[nodiscard]] Plot* EditAdjacentPlot(std::int32_t x, std::int32_t y, std::int32_t direction);
    [[nodiscard]] Plot* EditAdjacentPlot(Simulation::PlotCoord origin, std::int32_t direction);
    // Delta-to-index queries reject seam crossings even on a wrapping map.
    [[nodiscard]] std::int32_t GetPlotIndexFromDelta(
        Simulation::PlotCoord origin, std::int32_t dq, std::int32_t dr) const;
    [[nodiscard]] std::int32_t GetPlotIndexFromDeltaWithRangeCheck(
        Simulation::PlotCoord origin, std::int32_t dq, std::int32_t dr, std::int32_t range) const;

    [[nodiscard]] const Plot* GetAdjacentPlot(
        std::int32_t x, std::int32_t y, std::int32_t direction) const;
    [[nodiscard]] const Plot* GetAdjacentPlot(Simulation::PlotCoord origin, std::int32_t direction) const;
    [[nodiscard]] Simulation::PlotCoord GetAdjacentPlotLocation(Simulation::PlotCoord origin, std::int32_t direction) const;
    [[nodiscard]] std::int32_t GetAdjacentPlotIndex(std::int32_t index, std::int32_t direction) const;
    [[nodiscard]] std::int32_t GetDirectionToPlot(Simulation::PlotCoord first, Simulation::PlotCoord second) const;
    [[nodiscard]] std::int32_t GetDirectionToPlot(std::int32_t first, std::int32_t second) const;
    [[nodiscard]] std::int32_t GetDirectionToPlot(
        std::int32_t x1, std::int32_t y1, std::int32_t x2, std::int32_t y2) const;
    [[nodiscard]] std::int32_t GetPlotDistance(std::int32_t first, std::int32_t second) const;

    [[nodiscard]] std::int32_t GetPlotDistance(
        std::int32_t x1, std::int32_t y1, std::int32_t x2, std::int32_t y2) const;
    [[nodiscard]] std::int32_t GetPlotDistance(const Simulation::PlotCoord& first, const Simulation::PlotCoord& second) const;

    // Each native closure receives one axial coordinate from its enumerator.
    void VisitNeighbor(Simulation::PlotCoord axial, const Visitor& visit) const;
    void VisitRing(Simulation::PlotCoord axial, const Visitor& visit) const;
    void VisitRingClockwise(Simulation::PlotCoord axial, const Visitor& visit) const;

    // With UINT32_MAX the neighborhood radius counter rolls over and repeats.
    void IterateNeighbors(std::int32_t x, std::int32_t y, std::uint32_t radius, Visitor visit) const;
    void IterateNeighbors(const Simulation::PlotCoord& center, std::uint32_t radius, Visitor visit) const;
    void IterateNeighbors(const Plot* center, std::uint32_t radius, Visitor visit) const;
    void IterateRing(std::int32_t x, std::int32_t y, std::uint32_t radius, Visitor visit) const;
    void IterateRing(const Simulation::PlotCoord& center, std::uint32_t radius, Visitor visit) const;
    void IterateRing(const Plot* center, std::uint32_t radius, Visitor visit) const;
    void IterateRingClockwise(
        std::int32_t x, std::int32_t y, std::uint32_t radius, Visitor visit) const;
    void IterateRingClockwise(const Simulation::PlotCoord& center, std::uint32_t radius, Visitor visit) const;
    void IterateRingClockwise(const Plot* center, std::uint32_t radius, Visitor visit) const;

    using EdgeVisitor = std::function<void(const Plot*, std::int32_t, std::int32_t)>;
    using EndpointVisitor = std::function<void(const Plot*, std::int32_t)>;
    void IterateEdgeNeighbors(const Simulation::PlotCoord&, std::int32_t direction, EdgeVisitor) const;
    void IterateEdgeNeighbors(const Plot*, std::int32_t direction, EdgeVisitor) const;
    void IterateEdgeEndpoints(const Simulation::PlotCoord&, std::int32_t direction, EndpointVisitor) const;
    void IterateEdgeEndpoints(const Plot*, std::int32_t direction, EndpointVisitor) const;

    [[nodiscard]] static std::int32_t CoordRange(std::int32_t value, std::int32_t size, bool wrap);
    [[nodiscard]] static std::int32_t WrapCoordDifference(
        std::int32_t delta, std::uint32_t size, bool wrap);
    [[nodiscard]] static Simulation::PlotCoord GetPlotDelta(
        Simulation::PlotCoord first, Simulation::PlotCoord second, std::int32_t width, std::int32_t height,
        bool wrap_x, bool wrap_y);
    [[nodiscard]] static std::int32_t GetPlotDistance(
        std::int32_t x1, std::int32_t y1, std::int32_t x2, std::int32_t y2,
        std::int32_t width, std::int32_t height, bool wrap_x, bool wrap_y);
    [[nodiscard]] static std::int32_t GetPlotDistance(
        Simulation::PlotCoord first, Simulation::PlotCoord second, std::int32_t width, std::int32_t height,
        bool wrap_x, bool wrap_y);

    [[nodiscard]] static Simulation::PlotCoord GetAdjacentPlotCoord(
        std::int32_t x, std::int32_t y, std::int32_t direction,
        std::int32_t width, std::int32_t height, bool wrap_x, bool wrap_y);
    [[nodiscard]] static Simulation::PlotCoord GetAdjacentPlotCoord(
        Simulation::PlotCoord origin, std::int32_t direction, std::int32_t width,
        std::int32_t height, bool wrap_x, bool wrap_y);
private:
    friend struct Instance;
    friend class GameCore::Cache::Map::Instance;
    friend struct Simulation::Components::Map;
    // Only the map interface exists before the first grid is allocated.
    IInstance() : width_(0), height_(0), wrap_x_(false), wrap_y_(false) {}
    std::int32_t top_latitude_ = 90, bottom_latitude_ = -90;
    std::uint32_t map_size_ = UINT32_MAX;
    std::int32_t width_;
    std::int32_t height_;
    bool wrap_x_;
    bool wrap_y_;
    std::vector<Plot> plots_;

public:
    class ComponentEntry;
    // XP2 declaration 0x2a443f0
    void Destruct();
};

} // namespace GameCore::Map

namespace Simulation {

void geometry_command(std::istream& input, std::ostream& output);

}  // namespace Simulation

namespace GameCore::Map {

class IInstance::ComponentEntry {
public:
    // XP2 declaration 0x2a45bd0
    ComponentEntry();
    // XP2 declaration 0x2a45bf0
    ~ComponentEntry();
    // XP2 declaration 0x2a46620
    ComponentEntry(IInstance::ComponentEntry &&);
private:
    unsigned int m_uiID;  // 0x0
    String::BasicA m_szID;  // 0x8
    GameCore::Map::CreateComponentFunc m_kCreator;  // 0x10
};

} // namespace GameCore::Map
