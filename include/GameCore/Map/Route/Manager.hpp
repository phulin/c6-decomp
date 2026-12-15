#pragma once

#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Route/Connections.hpp"
#include "Data/TypedVariantManager.hpp"
#include "GameCore/Map/Component/IInstance.hpp"
#include "Simulation/Components/MapFactory.hpp"
#include <span>
#include <string_view>

namespace Simulation::Initialization { struct Initializer; }
namespace Simulation::Movement { struct PathQueries; }
namespace Simulation::SkipTurn { struct MoveServices; }
namespace GameCore::Map::Area { struct Instance; }

namespace Simulation::Routes {

using Id = std::int32_t;

// Area pointer identity must be stable across additions and removals.
using Area = GameCore::Map::Area::Instance;

struct Layers {
    std::function<const Area*(const GameCore::Map::IInstance::Plot&)> area;
    // Used only by record version 1.
    std::function<Id(std::uint32_t)> improvement_index{};
    std::function<Id(const GameCore::Map::IInstance::Plot&)> improvement_type{};
};

} // namespace Simulation::Routes

namespace GameCore::Map::Route::Portal {

class Instance {
public:
    explicit Instance(const GameCore::Map::IInstance&);
    Instance(const Instance&);
    Instance& operator=(const Instance&);
    virtual ~Instance();
    void Initialize(Simulation::Routes::Id entrance);
    [[nodiscard]] Simulation::Routes::Id GetEntrancePlotIndex() const;
    [[nodiscard]] Simulation::PlotCoord GetEntrancePlotLocation() const;
    [[nodiscard]] const GameCore::Map::IInstance::Plot* GetEntrancePlot() const;
    [[nodiscard]] std::uint32_t GetExitCount() const;
    [[nodiscard]] Simulation::Routes::Id GetExitPlotIndex(std::uint32_t) const;
    [[nodiscard]] Simulation::PlotCoord GetExitPlotLocation(std::uint32_t) const;
    [[nodiscard]] const GameCore::Map::IInstance::Plot* GetExitPlot(std::uint32_t) const;
    [[nodiscard]] bool HasExitAt(Simulation::Routes::Id) const;
    [[nodiscard]] bool HasExitAt(Simulation::Routes::Id x, Simulation::Routes::Id y) const;
    [[nodiscard]] bool HasExitAt(Simulation::PlotCoord) const;
    void AddExitAt(Simulation::Routes::Id);
    void AddExitAt(Simulation::Routes::Id x, Simulation::Routes::Id y);
    void AddExitAt(Simulation::PlotCoord);
    void RemoveExitAt(Simulation::Routes::Id);
    void RemoveExitAt(Simulation::Routes::Id x, Simulation::Routes::Id y);
    void RemoveExitAt(Simulation::PlotCoord);
    [[nodiscard]] const std::vector<Simulation::Routes::Id>& GetSourcePlots() const;
    [[nodiscard]] bool HasSourceAt(Simulation::Routes::Id) const;
    [[nodiscard]] bool HasSourceAt(Simulation::Routes::Id x, Simulation::Routes::Id y) const;
    [[nodiscard]] bool HasSourceAt(Simulation::PlotCoord) const;
    virtual bool AddSourceAt(Simulation::Routes::Id);
    bool AddSourceAt(Simulation::Routes::Id x, Simulation::Routes::Id y);
    bool AddSourceAt(Simulation::PlotCoord);
    virtual bool RemoveSourceAt(Simulation::Routes::Id);
    bool RemoveSourceAt(Simulation::Routes::Id x, Simulation::Routes::Id y);
    bool RemoveSourceAt(Simulation::PlotCoord);

protected:
    const GameCore::Map::IInstance* map_;
    Simulation::Routes::Id entrance_;
    std::vector<Simulation::Routes::Id> sources_, exits_;
};

class AreaInstance final : public Instance {
public:
    AreaInstance(const GameCore::Map::IInstance&, const Simulation::Routes::Layers&);
    AreaInstance(AreaInstance&&);
    AreaInstance& operator=(AreaInstance&&);
    ~AreaInstance() override;
    using Instance::AddSourceAt;
    using Instance::RemoveSourceAt;
    bool AddSourceAt(Simulation::Routes::Id) override;
    bool RemoveSourceAt(Simulation::Routes::Id) override;
    void AttachAreas();
    void AddArea(const GameCore::Map::Area::Instance*);
    [[nodiscard]] bool LinksArea(const GameCore::Map::Area::Instance*) const;
    [[nodiscard]] bool LinksAnyArea(const std::vector<const GameCore::Map::Area::Instance*>&) const;
    [[nodiscard]] const std::vector<const GameCore::Map::Area::Instance*>& GetAreas() const;
    bool Read(std::istream&, std::uint32_t version);
    bool Write(std::ostream&) const;
    void VisitLegacySource(const GameCore::Map::IInstance::Plot&, Simulation::Routes::Id improvement);

private:
    Simulation::Routes::Layers layers_;
    std::vector<const GameCore::Map::Area::Instance*> areas_;
};

} // namespace GameCore::Map::Route::Portal

namespace GameCore::Map {

// XP2's anonymous map template needs a shared type here because Manager owns it by value.
template<class T>
struct SparseAttributeTable {
    using iterator = typename std::vector<T>::iterator;
    using const_iterator = typename std::vector<T>::const_iterator;
    std::uint32_t width = 0, height = 0;
    std::vector<std::uint16_t> slots{};
    std::vector<T> portals{};

    // Linux XP2 RVA 0x2bd0080
    void Initialize(std::uint32_t w, std::uint32_t h) {
        width = w;
        height = h;
        slots.assign(w * h, 0);
    }

    // Linux XP2 RVA 0x2bd03d0
    std::uint32_t GetWidth() const { return width; }

    // Linux XP2 RVA 0x2bd03e0
    std::uint32_t GetHeight() const { return height; }

    // Linux XP2 RVA 0x2bd03f0, 0x2ccc790
    std::uint32_t GetInstanceCount() const { return portals.size(); }

    // Linux XP2 RVA 0x2bd0340
    void Reserve(std::uint32_t count) { portals.reserve(count); }

    // Linux XP2 RVA 0x2bd0430
    const T* GetAt(Simulation::Routes::Id index) const {
        if (std::uint32_t(index) >= slots.size() || !slots[index]) return nullptr;
        return &portals[slots[index] - 1];
    }

    // Linux XP2 RVA 0x2bd0490
    const T* GetAt(Simulation::Routes::Id x, Simulation::Routes::Id y) const { return GetAt(Simulation::Routes::Id(x + width * y)); }

    // Linux XP2 RVA 0x2bd08e0
    const T* GetAtInstanceIndex(std::uint32_t i) const {
        return i < portals.size() ? &portals[i] : nullptr;
    }

    // Linux XP2 RVA 0x2bd0b70
    T* EditAt(Simulation::Routes::Id index) {
        if (std::uint32_t(index) >= slots.size() || !slots[index]) return nullptr;
        return &portals[slots[index] - 1];
    }

    // Linux XP2 RVA 0x2bd0570
    T* EditAt(Simulation::PlotCoord p) { return EditAt(Simulation::Routes::Id(p.x + width * p.y)); }

    // Linux XP2 RVA 0x2bd0350
    T* AddAt(Simulation::Routes::Id index, const GameCore::Map::IInstance& map, const Simulation::Routes::Layers& layers) {
        if (std::uint32_t(index) >= slots.size()) return nullptr;
        auto& slot = slots[index];
        if (slot) return &portals[slot - 1];
        portals.emplace_back(map, layers);
        slot = std::uint16_t(portals.size());
        return &portals.back();
    }

    // Linux XP2 RVA 0x2bd0580
    T* AddAt(Simulation::PlotCoord p, const GameCore::Map::IInstance& map, const Simulation::Routes::Layers& layers) {
        return AddAt(Simulation::Routes::Id(p.x + width * p.y), map, layers);
    }

    // Linux XP2 RVA 0x2bd0bc0
    void RemoveAt(Simulation::Routes::Id index) {
        if (std::uint32_t(index) >= slots.size() || !slots[index]) return;
        const auto slot = slots[index];
        slots[index] = 0;
        if (slot != portals.size()) {
            portals[slot - 1] = std::move(portals.back());
            for (auto& entry : slots)
                if (entry == portals.size()) entry = slot;
        }
        portals.pop_back();
    }

    // Linux XP2 RVA 0x2bd07a0
    void RemoveAt(Simulation::PlotCoord p) { RemoveAt(Simulation::Routes::Id(p.x + width * p.y)); }

    // Linux XP2 RVA 0x2bd08b0
    iterator begin() { return portals.begin(); }

    // Linux XP2 RVA 0x2bd08c0
    iterator end() { return portals.end(); }

    // Linux XP2 RVA 0x2bd0400
    const_iterator begin() const { return portals.begin(); }

    // Linux XP2 RVA 0x2bd0410
    const_iterator end() const { return portals.end(); }

    // Linux XP2 RVA 0x2bd0a30
    ~SparseAttributeTable() = default;

    // Linux XP2 RVA 0x2bcffd0
    SparseAttributeTable() = default;
};

} // namespace GameCore::Map

namespace GameCore::Map::Route {

class Manager final : public GameCore::Map::Component::IInstance {
public:
    static const Manager* Get(const Simulation::Initialization::Initializer&);
    static const Manager* Get(const Simulation::Components::Map*);
    static const Manager* Get(const Simulation::Components::Map&);
    static Manager* Edit(Simulation::Initialization::Initializer&);
    static Manager* Edit(Simulation::Components::Map*);
    static Manager* Edit(Simulation::Components::Map&);
    static void RegisterComponent(Simulation::Components::Map&, const char*, Simulation::Components::MapFactory);
    static std::unique_ptr<Manager> CreateComponent(GameCore::Map::Instance*);
    static Data::TypedVariantManager* GetPropertyValueManager();

    ~Manager() override;
    void Initialize() override;
    [[nodiscard]] std::uint32_t GetPortalCount() const;
    Manager(GameCore::Map::IInstance&, const Simulation::Routes::Layers&);
    void Initialize(const GameCore::Map::IInstance&, const std::function<void(std::string_view)>& register_key);
    void Reset();
    void Uninitialize() override;
    const Portal::AreaInstance* GetPortalAtPlot(Simulation::Routes::Id) const;
    const Portal::AreaInstance* GetPortalAtPlot(Simulation::Routes::Id x, Simulation::Routes::Id y) const;
    const Portal::AreaInstance* GetPortalAtPlot(Simulation::PlotCoord) const;
    const Portal::AreaInstance* GetPortalAtPlot(const GameCore::Map::IInstance::Plot*) const;
    const Portal::AreaInstance* GetIndexedPortal(std::uint32_t) const;
    Portal::AreaInstance* AddPortalAtPlot(Simulation::PlotCoord entrance, Simulation::PlotCoord source);
    void AddPortalLinks(Simulation::PlotCoord, Portal::AreaInstance*);
    void RemovePortalAtPlot(Simulation::PlotCoord entrance, Simulation::PlotCoord source);
    void RemovePortalLinks(const Portal::AreaInstance*);
    void RemoveAllPortalsAtPlot(Simulation::PlotCoord entrance);
    const GameCore::Map::Area::Instance* GetSharedArea(Simulation::PlotCoord, Simulation::PlotCoord) const;
    Simulation::Routes::Id GetSourcePlotInArea(const GameCore::Map::Area::Instance*, const std::vector<Simulation::Routes::Id>& sources) const;
    bool Write(std::ostream&) const;
    bool WritePortals(std::ostream&) const;
    bool Read(std::istream&, std::uint32_t version);
    bool Read(Serialization::IStream&, unsigned) override;
    bool Write(Serialization::OStream&) const override;
    bool ReadPortals(std::istream&);
    void BindExits(Simulation::Movement::PathQueries&) const;
    void BindMovement(Simulation::SkipTurn::MoveServices&) const;

private:
    const GameCore::Map::IInstance* map_;
    Simulation::Routes::Layers layers_;
    SparseAttributeTable<Portal::AreaInstance> table_;
    GameCore::Map::Instance* parent_ = nullptr;
};

} // namespace GameCore::Map::Route
