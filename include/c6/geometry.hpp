#ifndef C6_GEOMETRY_HPP
#define C6_GEOMETRY_HPP

#include <array>
#include <cstdint>
#include <functional>
#include <iosfwd>
#include <vector>

namespace c6 {

namespace map { struct Instance; }

struct PlotCoord {
    std::int32_t x;
    std::int32_t y;

    // Named constructors retain aggregate initialization for existing callers.
    // Linux XP2 RVA 0x1fcce90
    [[nodiscard]] static constexpr PlotCoord Default() { return {-9999, -9999}; }

    // Linux XP2 RVA 0x1fe6b30
    [[nodiscard]] static constexpr PlotCoord FromXY(std::int32_t x, std::int32_t y) {
        return {x, y};
    }

    // Linux XP2 RVA 0x1fe4d10
    [[nodiscard]] static constexpr PlotCoord Copy(const PlotCoord& source) {
        return {source.x, source.y};
    }

    // Linux XP2 RVA 0x2d084f0
    [[nodiscard]] static constexpr PlotCoord FromInt2(const std::array<std::int32_t, 2>& pair) {
        return {pair[0], pair[1]};
    }

    void SetInvalid();
    void set(std::int32_t new_x, std::int32_t new_y);
    [[nodiscard]] bool IsValid() const;

    // Linux XP2 RVA 0x1fe29c0
    bool operator==(const PlotCoord&) const = default;

    // Linux XP2 RVA 0x2127f00
    constexpr bool operator!=(const PlotCoord& rhs) const { return !(*this == rhs); }

    PlotCoord& operator+=(const PlotCoord& rhs);
    [[nodiscard]] PlotCoord operator-(PlotCoord rhs) const;

#if 0 // XP2 scaffold
// GameCore::TPlotCoord2<int>
public:
    // No separate body
    TPlotCoord2();
    // XP2 declaration 0x1fcda00
    TPlotCoord2(int ii, int jj);
    // No separate body
    GameCore::TPlotCoord2<int> operator*(GameCore::TPlotCoord2<int>) const;
    // No separate body
    GameCore::TPlotCoord2<int> operator*(int) const;
    // No separate body
    GameCore::TPlotCoord2<int> operator+(GameCore::TPlotCoord2<int>) const;
    // No separate body
    GameCore::TPlotCoord2<int> & operator*=(const GameCore::TPlotCoord2<int> &);
    // No separate body
    GameCore::TPlotCoord2<int> & operator*=(int);
    // No separate body
    GameCore::TPlotCoord2<int> & operator+=(int);
    // No separate body
    GameCore::TPlotCoord2<int> & operator-=(const GameCore::TPlotCoord2<int> &);
    // No separate body
    int length_sqr() const;
    // XP2 declaration 0x2ca81a0
    operator int *();
    // XP2 declaration 0x24249e0
    operator const int *() const;
    // No separate body
    TFGXInt2<int> ToFGX() const;
#endif // XP2 scaffold
};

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

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Map::Hexspace::Direction
public:
    // No separate body
    static GameCore::DirectionTypes * TurnLeft();
    // No separate body
    static GameCore::DirectionTypes * TurnRight();
#endif // XP2 scaffold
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

struct Map {
    // Only plot identity and location are needed for geometry.
    struct Plot {
        std::int32_t index;
        PlotCoord location;

        [[nodiscard]] std::int32_t GetX() const;
        [[nodiscard]] std::int32_t GetY() const;
        [[nodiscard]] PlotCoord GetLocation() const;
        [[nodiscard]] std::int32_t GetIndex(const Map& map) const;
    };
    using Visitor = std::function<void(const Plot*)>;

    Map(std::int32_t width, std::int32_t height, bool wrap_x, bool wrap_y);

    [[nodiscard]] bool IsWrapX() const;
    [[nodiscard]] bool IsWrapY() const;
    [[nodiscard]] std::int32_t GetGridWidth() const;
    [[nodiscard]] std::int32_t GetGridHeight() const;
    [[nodiscard]] std::array<std::int32_t, 2> GetGridDimensions() const;
    [[nodiscard]] std::int32_t GetMaxPlotDistance() const;
    [[nodiscard]] std::uint32_t GetPlotCount() const;
    [[nodiscard]] bool IsPlot(std::uint32_t index) const;
    [[nodiscard]] bool IsPlot(std::int32_t x, std::int32_t y) const;
    [[nodiscard]] bool IsPlot(PlotCoord coord) const;
    // These conversions do not check bounds or normalize coordinates.
    [[nodiscard]] std::int32_t GetPlotIndex(std::int32_t x, std::int32_t y) const;
    [[nodiscard]] std::int32_t GetPlotIndex(PlotCoord coord) const;
    [[nodiscard]] PlotCoord GetPlotXY(std::int32_t index) const;

    [[nodiscard]] const Plot* GetPlot(std::int32_t index) const;
    [[nodiscard]] const Plot* GetPlot(std::int32_t x, std::int32_t y) const;
    [[nodiscard]] const Plot* GetPlot(PlotCoord coord) const;
    // Raw addressing accepts a valid dense index even across a row boundary.
    [[nodiscard]] const Plot* GetPlotUnchecked(std::int32_t index) const;
    [[nodiscard]] const Plot* GetPlotUnchecked(std::int32_t x, std::int32_t y) const;
    [[nodiscard]] const Plot* GetPlotUnchecked(PlotCoord coord) const;
    [[nodiscard]] const Plot* GetPlotCheckInvalid(std::int32_t x, std::int32_t y) const;
    [[nodiscard]] const Plot* GetPlotCheckInvalid(PlotCoord coord) const;
    [[nodiscard]] std::int32_t GetTopLatitude() const;
    [[nodiscard]] std::int32_t GetBottomLatitude() const;
    [[nodiscard]] std::uint32_t GetMapSize() const;

    [[nodiscard]] const Plot* GetPlotAtHex(std::int32_t q, std::int32_t r) const;
    [[nodiscard]] const Plot* GetPlotFromDelta(
        PlotCoord origin, std::int32_t dq, std::int32_t dr) const;
    [[nodiscard]] const Plot* GetPlotFromDeltaWithRangeCheck(
        PlotCoord origin, std::int32_t dq, std::int32_t dr, std::int32_t range) const;
    [[nodiscard]] Plot* EditPlotFromDelta(PlotCoord origin, std::int32_t dq, std::int32_t dr);
    [[nodiscard]] Plot* EditPlotFromDeltaWithRangeCheck(
        PlotCoord origin, std::int32_t dq, std::int32_t dr, std::int32_t range);
    [[nodiscard]] Plot* EditAdjacentPlot(std::int32_t x, std::int32_t y, std::int32_t direction);
    [[nodiscard]] Plot* EditAdjacentPlot(PlotCoord origin, std::int32_t direction);
    // Delta-to-index queries reject seam crossings even on a wrapping map.
    [[nodiscard]] std::int32_t GetPlotIndexFromDelta(
        PlotCoord origin, std::int32_t dq, std::int32_t dr) const;
    [[nodiscard]] std::int32_t GetPlotIndexFromDeltaWithRangeCheck(
        PlotCoord origin, std::int32_t dq, std::int32_t dr, std::int32_t range) const;

    [[nodiscard]] const Plot* GetAdjacentPlot(
        std::int32_t x, std::int32_t y, std::int32_t direction) const;
    [[nodiscard]] const Plot* GetAdjacentPlot(PlotCoord origin, std::int32_t direction) const;
    [[nodiscard]] PlotCoord GetAdjacentPlotLocation(PlotCoord origin, std::int32_t direction) const;
    [[nodiscard]] std::int32_t GetAdjacentPlotIndex(std::int32_t index, std::int32_t direction) const;
    [[nodiscard]] std::int32_t GetDirectionToPlot(PlotCoord first, PlotCoord second) const;
    [[nodiscard]] std::int32_t GetDirectionToPlot(std::int32_t first, std::int32_t second) const;
    [[nodiscard]] std::int32_t GetDirectionToPlot(
        std::int32_t x1, std::int32_t y1, std::int32_t x2, std::int32_t y2) const;
    [[nodiscard]] std::int32_t GetPlotDistance(std::int32_t first, std::int32_t second) const;

    [[nodiscard]] std::int32_t GetPlotDistance(
        std::int32_t x1, std::int32_t y1, std::int32_t x2, std::int32_t y2) const;
    [[nodiscard]] std::int32_t GetPlotDistance(const PlotCoord& first, const PlotCoord& second) const;

    // Each native closure receives one axial coordinate from its enumerator.
    void VisitNeighbor(PlotCoord axial, const Visitor& visit) const;
    void VisitRing(PlotCoord axial, const Visitor& visit) const;
    void VisitRingClockwise(PlotCoord axial, const Visitor& visit) const;

    // With UINT32_MAX the neighborhood radius counter rolls over and repeats.
    void IterateNeighbors(std::int32_t x, std::int32_t y, std::uint32_t radius, Visitor visit) const;
    void IterateNeighbors(const PlotCoord& center, std::uint32_t radius, Visitor visit) const;
    void IterateNeighbors(const Plot* center, std::uint32_t radius, Visitor visit) const;
    void IterateRing(std::int32_t x, std::int32_t y, std::uint32_t radius, Visitor visit) const;
    void IterateRing(const PlotCoord& center, std::uint32_t radius, Visitor visit) const;
    void IterateRing(const Plot* center, std::uint32_t radius, Visitor visit) const;
    void IterateRingClockwise(
        std::int32_t x, std::int32_t y, std::uint32_t radius, Visitor visit) const;
    void IterateRingClockwise(const PlotCoord& center, std::uint32_t radius, Visitor visit) const;
    void IterateRingClockwise(const Plot* center, std::uint32_t radius, Visitor visit) const;

    using EdgeVisitor = std::function<void(const Plot*, std::int32_t, std::int32_t)>;
    using EndpointVisitor = std::function<void(const Plot*, std::int32_t)>;
    void IterateEdgeNeighbors(const PlotCoord&, std::int32_t direction, EdgeVisitor) const;
    void IterateEdgeNeighbors(const Plot*, std::int32_t direction, EdgeVisitor) const;
    void IterateEdgeEndpoints(const PlotCoord&, std::int32_t direction, EndpointVisitor) const;
    void IterateEdgeEndpoints(const Plot*, std::int32_t direction, EndpointVisitor) const;

    [[nodiscard]] static std::int32_t CoordRange(std::int32_t value, std::int32_t size, bool wrap);
    [[nodiscard]] static std::int32_t WrapCoordDifference(
        std::int32_t delta, std::uint32_t size, bool wrap);
    [[nodiscard]] static PlotCoord GetPlotDelta(
        PlotCoord first, PlotCoord second, std::int32_t width, std::int32_t height,
        bool wrap_x, bool wrap_y);
    [[nodiscard]] static std::int32_t GetPlotDistance(
        std::int32_t x1, std::int32_t y1, std::int32_t x2, std::int32_t y2,
        std::int32_t width, std::int32_t height, bool wrap_x, bool wrap_y);
    [[nodiscard]] static std::int32_t GetPlotDistance(
        PlotCoord first, PlotCoord second, std::int32_t width, std::int32_t height,
        bool wrap_x, bool wrap_y);

    [[nodiscard]] static PlotCoord GetAdjacentPlotCoord(
        std::int32_t x, std::int32_t y, std::int32_t direction,
        std::int32_t width, std::int32_t height, bool wrap_x, bool wrap_y);
    [[nodiscard]] static PlotCoord GetAdjacentPlotCoord(
        PlotCoord origin, std::int32_t direction, std::int32_t width,
        std::int32_t height, bool wrap_x, bool wrap_y);
private:
    friend struct map::Instance;
    std::int32_t top_latitude_ = 90, bottom_latitude_ = -90;
    std::uint32_t map_size_ = UINT32_MAX;
    std::int32_t width_;
    std::int32_t height_;
    bool wrap_x_;
    bool wrap_y_;
    std::vector<Plot> plots_;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Map::IInstance
public:
    // No separate body
    Map();
    // XP2 declaration 0x2a443f0
    virtual ~Map();  // virtual slot 0
    // No separate body
    virtual GameCore::Map::Plot::Instance * EditPlot(int) = 0;  // virtual slot 8
    // No separate body
    virtual const GameCore::Map::Plot::Instance * GetPlot(int) const = 0;  // virtual slot 9
    // No separate body
    virtual GameCore::Map::Plot::Instance * EditPlotUnchecked(int) = 0;  // virtual slot 10
    // No separate body
    virtual const GameCore::Map::Plot::Instance * GetPlotUnchecked(int) const = 0;  // virtual slot 11
    // No separate body
    virtual GameCore::Map::Plot::Instance * EditPlot(int, int) = 0;  // virtual slot 12
    // No separate body
    virtual const GameCore::Map::Plot::Instance * GetPlot(int, int) const = 0;  // virtual slot 13
    // No separate body
    virtual GameCore::Map::Plot::Instance * EditPlot(const GameCore::PlotCoord &) = 0;  // virtual slot 14
    // No separate body
    virtual const GameCore::Map::Plot::Instance * GetPlot(const GameCore::PlotCoord &) const = 0;  // virtual slot 15
    // No separate body
    GameCore::Map::Plot::Instance * EditPlot(const HEXVec_i &);
    // No separate body
    const GameCore::Map::Plot::Instance * GetPlot(const HEXVec_i & kLocation) const;
    // No separate body
    virtual GameCore::Map::Plot::Instance * EditPlotCheckInvalid(int, int) = 0;  // virtual slot 16
    // No separate body
    virtual const GameCore::Map::Plot::Instance * GetPlotCheckInvalid(int, int) const = 0;  // virtual slot 17
    // No separate body
    virtual GameCore::Map::Plot::Instance * EditPlotCheckInvalid(const GameCore::PlotCoord &) = 0;  // virtual slot 18
    // No separate body
    virtual const GameCore::Map::Plot::Instance * GetPlotCheckInvalid(const GameCore::PlotCoord &) const = 0;  // virtual slot 19
    // No separate body
    virtual GameCore::Map::Plot::Instance * EditPlotUnchecked(int, int) = 0;  // virtual slot 20
    // No separate body
    virtual const GameCore::Map::Plot::Instance * GetPlotUnchecked(int, int) const = 0;  // virtual slot 21
    // No separate body
    virtual GameCore::Map::Plot::Instance * EditPlotUnchecked(const GameCore::PlotCoord &) = 0;  // virtual slot 22
    // No separate body
    virtual const GameCore::Map::Plot::Instance * GetPlotUnchecked(const GameCore::PlotCoord &) const = 0;  // virtual slot 23
    // No separate body
    const GameCore::Map::Plot::Instance * GetAdjacentPlot(int, GameCore::DirectionTypes) const;
    // No separate body
    GameCore::PlotCoord GetAdjacentPlotLocation(int, int, GameCore::DirectionTypes) const;
    // No separate body
    GameCore::Map::Plot::Instance * EditPlotAtHex(int, int);
    // No separate body
    virtual const GameCore::Map::UnitContainer & GetUnits() const = 0;  // virtual slot 24
    // No separate body
    virtual GameCore::Map::UnitContainer & EditUnits() = 0;  // virtual slot 25
    // No separate body
    virtual const GameCore::Map::CityContainer & GetCities() const = 0;  // virtual slot 26
    // No separate body
    virtual GameCore::Map::CityContainer & EditCities() = 0;  // virtual slot 27
    // No separate body
    virtual const GameCore::Map::Area::Container & GetAreas() const = 0;  // virtual slot 28
    // No separate body
    virtual GameCore::Map::Area::Container & EditAreas() = 0;  // virtual slot 29
    // No separate body
    virtual const GameCore::Map::Continent::ContVector & GetContinents() const = 0;  // virtual slot 30
    // No separate body
    virtual GameCore::Map::Continent::ContVector & EditContinents() = 0;  // virtual slot 31
    // No separate body
    virtual const GameCore::Map::Landmass::Container & GetLandmasses() const = 0;  // virtual slot 32
    // No separate body
    virtual GameCore::Map::Landmass::Container & EditLandmasses() = 0;  // virtual slot 33
    // No separate body
    virtual const GameCore::Map::Region::Container & GetRegions() const = 0;  // virtual slot 34
    // No separate body
    virtual GameCore::Map::Region::Container & EditRegions() = 0;  // virtual slot 35
    // No separate body
    virtual int GetLandPlotCount() const = 0;  // virtual slot 36
    // No separate body
    virtual int GetOwnedPlotCount() const = 0;  // virtual slot 37
    // No separate body
    virtual int GetResourceCount(GameCore::ResourceTypes) const = 0;  // virtual slot 38
    // No separate body
    virtual int GetLandResourceCount(GameCore::ResourceTypes) const = 0;  // virtual slot 39
    // No separate body
    virtual int GetFeatureCount(GameCore::FeatureTypes) const = 0;  // virtual slot 40
    // No separate body
    virtual int GetNaturalWonderCount() const = 0;  // virtual slot 41
#endif // XP2 scaffold
};

void geometry_command(std::istream& input, std::ostream& output);

}  // namespace c6

#endif

#if 0 // XP2 scaffold
// GameCore::Map::IInstance::ComponentEntry
namespace GameCore::Map {
struct IInstance::ComponentEntry {
public:
    // XP2 declaration 0x2a45bd0
    ComponentEntry();
    // XP2 declaration 0x2a45bf0
    ~ComponentEntry();
    // XP2 declaration 0x2a46620
    ComponentEntry(GameCore::Map::IInstance::ComponentEntry &&);
    // XP2 declaration 0x2a46850
    ComponentEntry(const GameCore::Map::IInstance::ComponentEntry &);
    uint m_uiID;  // offset 0x0
    String::BasicA m_szID;  // offset 0x8
    GameCore::Map::CreateComponentFunc m_kCreator;  // offset 0x10
};
}
#endif // XP2 scaffold
