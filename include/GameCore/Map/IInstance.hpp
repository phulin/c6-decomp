#pragma once

#include "CoreComponentContainer.hpp"
#include "GameCore/Map/CityContainer.hpp"
#include "GameCore/Interfaces/ICore.hpp"
#include "XP2/Types.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <iosfwd>
#include <memory>
#include <string>
#include <vector>

namespace GameCore::Map { struct Instance; }

namespace Simulation {
namespace Components { struct Map; }
namespace Map { struct LiveCityMap; }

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

struct IInstance : Interfaces::ICore, CoreComponentContainer<Component::IInstance> {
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

    // XP2 declaration 0x2a443f0
    ~IInstance() override;
    using Factory = std::function<std::unique_ptr<Component::IInstance>(IInstance*)>;
    int RegisterComponent(const char*, Factory);
    virtual void RegisterComponents();
    virtual void CreateComponents();
    virtual bool ReadComponents(Serialization::IStream&);
    virtual bool WriteComponents(Serialization::OStream&) const;
    [[nodiscard]] virtual const CityContainer& GetCities() const = 0;
    [[nodiscard]] virtual CityContainer& EditCities() = 0;

    // Geometry snapshots never transfer factories, components or storage bindings.
    IInstance(const IInstance&);
    IInstance& operator=(const IInstance&);

    [[nodiscard]] Data::TypedVariantManager* GetPropertyValueManager() const;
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
    friend struct Simulation::Map::LiveCityMap;
    // Only the map interface exists before the first grid is allocated.
    IInstance();
    // Standalone geometry and cache snapshots own their storage. The concrete
    // live map shares the grid already bound to the gameplay builders.
    struct Storage {
        std::int32_t top_latitude_ = 90, bottom_latitude_ = -90;
        std::uint32_t map_size_ = UINT32_MAX;
        std::int32_t width_ = 0, height_ = 0;
        bool wrap_x_ = false, wrap_y_ = false;
        std::vector<Plot> plots_;
    };
    explicit IInstance(Storage&);
    Storage& storage();
    const Storage& storage() const;
    Storage owned_;
    Storage* borrowed_ = nullptr;

public:
    class ComponentEntry;
    std::vector<ComponentEntry> m_kComponentRegistry;
};

} // namespace GameCore::Map

namespace Simulation {

void geometry_command(std::istream& input, std::ostream& output);

}  // namespace Simulation

namespace GameCore::Map {

class IInstance::ComponentEntry {
public:
    using Factory = IInstance::Factory;
    unsigned int hash;
    std::string name;
    Factory create;

    // Linux XP2 RVA 0x2a45bd0
    ComponentEntry() = default;
    // Linux XP2 RVA 0x2a46850
    ComponentEntry(const ComponentEntry&) = default;
    // Linux XP2 RVA 0x2a46620
    ComponentEntry(ComponentEntry&&) noexcept = default;
    // Linux XP2 RVA 0x2a45bf0
    ~ComponentEntry() = default;
};

} // namespace GameCore::Map

namespace Simulation::Map {

// Standalone grids own their geometry. City queries can also borrow the
// gameplay rules for the duration of a lookup.
struct LiveCityMap final : GameCore::Map::IInstance {
    using IInstance::IInstance;
    LiveCityMap();
    explicit LiveCityMap(const GameCore::Map::Improvement::Yields&);
    LiveCityMap(const LiveCityMap&);
    LiveCityMap& operator=(const LiveCityMap&);
    bool IsKindOf(unsigned int) const override;
    bool IsFinalKindOf(unsigned int) const override;
    const GameCore::Map::CityContainer& GetCities() const override;
    GameCore::Map::CityContainer& EditCities() override;
    const GameCore::Map::Improvement::Yields* yields = nullptr;
private:
    GameCore::Map::CityContainer cities{this};
};

} // namespace Simulation::Map
