#pragma once

#include "c6/geometry.hpp"
#include "c6/variant_keys.hpp"
#include "c6/world_turn.hpp"
#include <span>
#include <string_view>

namespace c6::initialization { struct Initializer; }
namespace c6::map { struct Area; }

namespace c6::routes {

using Id = std::int32_t;

class Connections {
public:
    Connections();
    explicit Connections(std::uint64_t);
    [[nodiscard]] Id GetHighBits() const;
    [[nodiscard]] Id GetLowBits() const;
    void SetConnection(Id from, Id to);
    void SetBits(std::uint64_t bits);

private:
    std::uint64_t bits_;
};

// Area pointer identity must be stable across additions and removals.
using Area = map::Area;

struct Layers {
    std::function<const Area*(const Map::Plot&)> area;
    // Used only by record version 1.
    std::function<Id(std::uint32_t)> improvement_index{};
    std::function<Id(const Map::Plot&)> improvement_type{};
};

class Portal {
public:
    explicit Portal(const Map&);
    Portal(const Portal&);
    Portal& operator=(const Portal&);
    virtual ~Portal();
    void Initialize(Id entrance);
    [[nodiscard]] Id GetEntrancePlotIndex() const;
    [[nodiscard]] PlotCoord GetEntrancePlotLocation() const;
    [[nodiscard]] const Map::Plot* GetEntrancePlot() const;
    [[nodiscard]] std::uint32_t GetExitCount() const;
    [[nodiscard]] Id GetExitPlotIndex(std::uint32_t) const;
    [[nodiscard]] PlotCoord GetExitPlotLocation(std::uint32_t) const;
    [[nodiscard]] const Map::Plot* GetExitPlot(std::uint32_t) const;
    [[nodiscard]] bool HasExitAt(Id) const;
    [[nodiscard]] bool HasExitAt(Id x, Id y) const;
    [[nodiscard]] bool HasExitAt(PlotCoord) const;
    void AddExitAt(Id);
    void AddExitAt(Id x, Id y);
    void AddExitAt(PlotCoord);
    void RemoveExitAt(Id);
    void RemoveExitAt(Id x, Id y);
    void RemoveExitAt(PlotCoord);
    [[nodiscard]] const std::vector<Id>& GetSourcePlots() const;
    [[nodiscard]] bool HasSourceAt(Id) const;
    [[nodiscard]] bool HasSourceAt(Id x, Id y) const;
    [[nodiscard]] bool HasSourceAt(PlotCoord) const;
    virtual bool AddSourceAt(Id);
    bool AddSourceAt(Id x, Id y);
    bool AddSourceAt(PlotCoord);
    virtual bool RemoveSourceAt(Id);
    bool RemoveSourceAt(Id x, Id y);
    bool RemoveSourceAt(PlotCoord);

protected:
    const Map* map_;
    Id entrance_;
    std::vector<Id> sources_, exits_;
};

class AreaPortal final : public Portal {
public:
    AreaPortal(const Map&, const Layers&);
    AreaPortal(AreaPortal&&);
    AreaPortal& operator=(AreaPortal&&);
    ~AreaPortal() override;
    using Portal::AddSourceAt;
    using Portal::RemoveSourceAt;
    bool AddSourceAt(Id) override;
    bool RemoveSourceAt(Id) override;
    void AttachAreas();
    void AddArea(const Area*);
    [[nodiscard]] bool LinksArea(const Area*) const;
    [[nodiscard]] bool LinksAnyArea(const std::vector<const Area*>&) const;
    [[nodiscard]] const std::vector<const Area*>& GetAreas() const;
    bool Read(std::istream&, std::uint32_t version);
    bool Write(std::ostream&) const;
    void VisitLegacySource(const Map::Plot&, Id improvement);

private:
    Layers layers_;
    std::vector<const Area*> areas_;
};

struct PortalTable {
    PortalTable();
    ~PortalTable();
    using iterator = std::vector<AreaPortal>::iterator;
    using const_iterator = std::vector<AreaPortal>::const_iterator;
    iterator begin();
    iterator end();
    const_iterator begin() const;
    const_iterator end() const;
    [[nodiscard]] std::uint32_t GetWidth() const;
    [[nodiscard]] std::uint32_t GetHeight() const;
    [[nodiscard]] std::uint32_t GetInstanceCount() const;
    void Reserve(std::uint32_t);

    std::uint32_t width = 0, height = 0;
    std::vector<std::uint16_t> slots{};
    std::vector<AreaPortal> portals{};

    void Initialize(std::uint32_t width, std::uint32_t height);
    const AreaPortal* GetAt(Id) const;
    const AreaPortal* GetAt(Id x, Id y) const;
    const AreaPortal* GetAtInstanceIndex(std::uint32_t) const;
    AreaPortal* EditAt(Id);
    AreaPortal* EditAt(PlotCoord);
    AreaPortal* AddAt(Id, const Map&, const Layers&);
    AreaPortal* AddAt(PlotCoord, const Map&, const Layers&);
    void RemoveAt(Id);
    void RemoveAt(PlotCoord);
};

class Manager final : public components::MapComponent {
public:
    static const Manager* Get(const initialization::Initializer&);
    static const Manager* Get(const components::Map*);
    static const Manager* Get(const components::Map&);
    static Manager* Edit(initialization::Initializer&);
    static Manager* Edit(components::Map*);
    static Manager* Edit(components::Map&);
    static void RegisterComponent(components::Map&, const char*, components::MapFactory);
    static std::unique_ptr<Manager> CreateComponent(map::Instance*);
    static VariantKeys* GetPropertyValueManager(const initialization::Initializer&);

    ~Manager() override;
    void Initialize() override;
    [[nodiscard]] std::uint32_t GetPortalCount() const;
    Manager(const Map&, const Layers&);
    void Initialize(const Map&, const std::function<void(std::string_view)>& register_key);
    void Reset();
    void Uninitialize() override;
    const AreaPortal* GetPortalAtPlot(Id) const;
    const AreaPortal* GetPortalAtPlot(Id x, Id y) const;
    const AreaPortal* GetPortalAtPlot(PlotCoord) const;
    const AreaPortal* GetPortalAtPlot(const Map::Plot*) const;
    const AreaPortal* GetIndexedPortal(std::uint32_t) const;
    AreaPortal* AddPortalAtPlot(PlotCoord entrance, PlotCoord source);
    void AddPortalLinks(PlotCoord, AreaPortal*);
    void RemovePortalAtPlot(PlotCoord entrance, PlotCoord source);
    void RemovePortalLinks(const AreaPortal*);
    void RemoveAllPortalsAtPlot(PlotCoord entrance);
    const Area* GetSharedArea(PlotCoord, PlotCoord) const;
    Id GetSourcePlotInArea(const Area*, const std::vector<Id>& sources) const;
    bool Write(std::ostream&) const;
    bool WritePortals(std::ostream&) const;
    bool Read(std::istream&, std::uint32_t version);
    bool ReadPortals(std::istream&);
    void BindExits(movement::PathQueries&) const;
    void BindMovement(skip_turn::MoveServices&) const;

private:
    const Map* map_;
    Layers layers_;
    PortalTable table_;
    map::Instance* parent_ = nullptr;
};

} // namespace c6::routes
