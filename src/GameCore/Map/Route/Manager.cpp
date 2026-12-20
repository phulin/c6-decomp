#include "GameCore/AI/ValueManager.hpp"
#include "Serialization/Stream.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "Simulation/Components/Map.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
#include "Serialization/MessageStream.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"

#include <algorithm>
#include <stdexcept>

namespace GameCore::Map::Route {

using Simulation::Routes::Id;
namespace wire = Simulation::MessageStream;

// Linux XP2 RVA 0x2bceaf0
Connections::Connections() : bits_(0) {}

// Linux XP2 RVA 0x2bd0d10
Connections::Connections(std::uint64_t bits) : bits_(bits) {}

// Linux XP2 RVA 0x2bcea20
Id Connections::GetHighBits() const { return Id(bits_ >> 32); }

// Linux XP2 RVA 0x2bcea30
Id Connections::GetLowBits() const { return Id(bits_); }

// Linux XP2 RVA 0x2bceb00
void Connections::SetConnection(Id from, Id to) {
    // Each of six rows packs five two-bit entries, skipping its own direction.
    const auto column = std::uint32_t(to) - (from < to);
    const auto shift = 10u * std::uint32_t(from) + 2u * column;
    bits_ |= std::uint64_t{3} << (shift & 63);
}

// Linux XP2 RVA 0x2bceb20
void Connections::SetBits(std::uint64_t bits) { bits_ = bits; }

namespace Portal {

// Linux XP2 RVA 0x2bd11d0
Instance::Instance(const GameCore::Map::IInstance& map) : map_(&map), entrance_(0) {}

// Linux XP2 RVA 0x2bd2ba0
Instance::Instance(const Instance&) = default;

// Linux XP2 RVA 0x2bd14f0
Instance& Instance::operator=(const Instance&) = default;

// Linux XP2 RVA 0x2bd1110, 0x2bd1140
Instance::~Instance() = default;

// Linux XP2 RVA 0x2bcf3a0
void Instance::Initialize(Id entrance) {
    entrance_ = entrance;
    sources_.clear();
}

// Linux XP2 RVA 0x2bd0fe0
Id Instance::GetEntrancePlotIndex() const { return entrance_; }

// Linux XP2 RVA 0x2bcf3b0
Simulation::PlotCoord Instance::GetEntrancePlotLocation() const { return map_->GetPlotXY(entrance_); }

// Linux XP2 RVA 0x2bcf3e0
const GameCore::Map::IInstance::Plot* Instance::GetEntrancePlot() const { return map_->GetPlot(entrance_); }

// Linux XP2 RVA 0x294af30
std::uint32_t Instance::GetExitCount() const { return exits_.size(); }

// Linux XP2 RVA 0x2ccab90
Id Instance::GetExitPlotIndex(std::uint32_t i) const { return exits_[i]; }

// Linux XP2 RVA 0x2bcf4b0
Simulation::PlotCoord Instance::GetExitPlotLocation(std::uint32_t i) const {
    return i < exits_.size() ? map_->GetPlotXY(exits_[i]) : Simulation::PlotCoord::Default();
}

// Linux XP2 RVA 0x2bcf510
const GameCore::Map::IInstance::Plot* Instance::GetExitPlot(std::uint32_t i) const {
    return i < exits_.size() ? map_->GetPlot(exits_[i]) : nullptr;
}

// Linux XP2 RVA 0x2bcf400
bool Instance::HasExitAt(Id index) const {
    return std::ranges::find(exits_, index) != exits_.end();
}

// Linux XP2 RVA 0x2bcf450
bool Instance::HasExitAt(Id x, Id y) const { return HasExitAt(map_->GetPlotIndex(x, y)); }

// Linux XP2 RVA 0x2bcf480
bool Instance::HasExitAt(Simulation::PlotCoord p) const { return HasExitAt(map_->GetPlotIndex(p)); }

// Linux XP2 RVA 0x2bcf570
void Instance::AddExitAt(Id index) {
    if (index >= 0 && !HasExitAt(index)) exits_.push_back(index);
}

// Linux XP2 RVA 0x2bcf5d0
void Instance::AddExitAt(Id x, Id y) { AddExitAt(map_->GetPlotIndex(x, y)); }

// Linux XP2 RVA 0x2bcf600
void Instance::AddExitAt(Simulation::PlotCoord p) { AddExitAt(map_->GetPlotIndex(p)); }

// Linux XP2 RVA 0x2bcf630
void Instance::RemoveExitAt(Id index) {
    const auto it = std::ranges::find(exits_, index);
    if (it != exits_.end()) exits_.erase(it);
}

// Linux XP2 RVA 0x2bcf680
void Instance::RemoveExitAt(Id x, Id y) { RemoveExitAt(map_->GetPlotIndex(x, y)); }

// Linux XP2 RVA 0x2bcf6b0
void Instance::RemoveExitAt(Simulation::PlotCoord p) { RemoveExitAt(map_->GetPlotIndex(p)); }

// Linux XP2 RVA 0x26b1140
const std::vector<Id>& Instance::GetSourcePlots() const { return sources_; }

// Linux XP2 RVA 0x2bcf8b0
bool Instance::HasSourceAt(Id index) const {
    return std::ranges::find(sources_, index) != sources_.end();
}

// Linux XP2 RVA 0x2bcf900
bool Instance::HasSourceAt(Id x, Id y) const { return HasSourceAt(map_->GetPlotIndex(x, y)); }

// Linux XP2 RVA 0x2bcf930
bool Instance::HasSourceAt(Simulation::PlotCoord p) const { return HasSourceAt(map_->GetPlotIndex(p)); }

// Linux XP2 RVA 0x2bcf6e0
bool Instance::AddSourceAt(Id index) {
    if (index == -1 || HasSourceAt(index)) return false;
    sources_.push_back(index);
    return true;
}

// Linux XP2 RVA 0x2bcf750
bool Instance::AddSourceAt(Id x, Id y) { return AddSourceAt(map_->GetPlotIndex(x, y)); }

// Linux XP2 RVA 0x2bcf790
bool Instance::AddSourceAt(Simulation::PlotCoord p) { return AddSourceAt(map_->GetPlotIndex(p)); }

// Linux XP2 RVA 0x2bcf7d0
bool Instance::RemoveSourceAt(Id index) {
    if (index == -1) return false;
    const auto it = std::ranges::find(sources_, index);
    if (it == sources_.end()) return false;
    sources_.erase(it);
    return true;
}

// Linux XP2 RVA 0x2bcf830
bool Instance::RemoveSourceAt(Id x, Id y) { return RemoveSourceAt(map_->GetPlotIndex(x, y)); }

// Linux XP2 RVA 0x2bcf870
bool Instance::RemoveSourceAt(Simulation::PlotCoord p) { return RemoveSourceAt(map_->GetPlotIndex(p)); }

// Linux XP2 RVA 0x2bd0f90
AreaInstance::AreaInstance(const GameCore::Map::IInstance& map, const Simulation::Routes::Layers& layers) : Instance(map), layers_(layers) {}

// Linux XP2 RVA 0x2bd2b40
AreaInstance::AreaInstance(AreaInstance&& other)
    : Instance(other), layers_(other.layers_), areas_(other.areas_) {}

// Linux XP2 RVA 0x2bd0ff0
AreaInstance& AreaInstance::operator=(AreaInstance&& other) {
    Instance::operator=(other);
    layers_ = other.layers_;
    // Distinct fixed-vector allocators move each pointer, leaving the source intact.
    areas_ = other.areas_;
    return *this;
}

// Linux XP2 RVA 0x2bd1020, 0x2bd1160
AreaInstance::~AreaInstance() = default;

// Linux XP2 RVA 0x2bcf960
bool AreaInstance::AddSourceAt(Id index) {
    if (!Instance::AddSourceAt(index)) return false;
    AttachAreas();
    return true;
}

// Linux XP2 RVA 0x2bcf980
void AreaInstance::AttachAreas() {
    for (Id index : sources_) {
        const auto* p = map_->GetPlot(index);
        if (!p) continue;
        const auto* area = layers_.area(*p);
        if (area && area->IsMountains() && !LinksArea(area)) AddArea(area);
    }
}

// Linux XP2 RVA 0x2bcfa30
bool AreaInstance::RemoveSourceAt(Id index) {
    if (!Instance::RemoveSourceAt(index)) return false;
    areas_.clear();
    AttachAreas();
    return true;
}

// Linux XP2 RVA 0x2bcfa60
bool AreaInstance::LinksArea(const GameCore::Map::Area::Instance* area) const {
    return std::ranges::find(areas_, area) != areas_.end();
}

// Linux XP2 RVA 0x2bcfab0
void AreaInstance::AddArea(const GameCore::Map::Area::Instance* area) { areas_.push_back(area); }

// Linux XP2 RVA 0x2bcfad0
bool AreaInstance::LinksAnyArea(const std::vector<const GameCore::Map::Area::Instance*>& other) const {
    for (const auto* area : areas_)
        if (std::ranges::find(other, area) != other.end()) return true;
    return false;
}

// Linux XP2 RVA 0x2bd1100
const std::vector<const GameCore::Map::Area::Instance*>& AreaInstance::GetAreas() const { return areas_; }

// Linux XP2 RVA 0x2bcfb60
bool AreaInstance::Read(std::istream& in, std::uint32_t version) {
    if (version != 1 && version != 2) return false;
    wire::Read(in, entrance_);
    auto append = [&](std::vector<Id>& values) {
        std::uint32_t count;
        wire::Read(in, count);
        for (std::uint32_t i = 0; i < count; ++i) {
            Id index;
            wire::Read(in, index);
            values.push_back(index);
        }
    };
    append(exits_);
    if (version == 2) {
        append(sources_);
    } else {
        sources_.clear();
        const Id improvement = layers_.improvement_index(0xb94f099c);
        map_->IterateNeighbors(map_->GetPlotXY(entrance_), 1, [&](const GameCore::Map::IInstance::Plot* p) {
            if (p) VisitLegacySource(*p, improvement);
        });
    }
    AttachAreas();
    return true;
}

// Linux XP2 RVA 0x2bd0b20
void AreaInstance::VisitLegacySource(const GameCore::Map::IInstance::Plot& p, Id improvement) {
    if (layers_.improvement_type(p) == improvement) sources_.push_back(p.index);
}

// Linux XP2 RVA 0x2bcfd00
bool AreaInstance::Write(std::ostream& out) const {
    wire::Write(out, entrance_);
    for (const auto* plots : {&exits_, &sources_}) {
        wire::Write(out, std::uint32_t(plots->size()));
        for (Id index : *plots) wire::Write(out, index);
    }
    return true;
}

} // namespace Portal

// Linux XP2 RVA 0x2bcfde0
const Manager* Manager::Get(const Simulation::Initialization::Initializer& game) {
    return Get(game.components ? game.components->map.get() : nullptr);
}

// Linux XP2 RVA 0x2bcfe00
const Manager* Manager::Get(const Simulation::Components::Map* owner) {
    return owner ? Get(*owner) : nullptr;
}

// Linux XP2 RVA 0x2bcfe20
const Manager* Manager::Get(const Simulation::Components::Map& owner) {
    return dynamic_cast<const Manager*>(owner.GetComponentByIndex(owner.route_index));
}

// Linux XP2 RVA 0x2bcfe40
Manager* Manager::Edit(Simulation::Initialization::Initializer& game) {
    return Edit(game.components ? game.components->map.get() : nullptr);
}

// Linux XP2 RVA 0x2bcfe60
Manager* Manager::Edit(Simulation::Components::Map* owner) {
    return owner ? Edit(*owner) : nullptr;
}

// Linux XP2 RVA 0x2bcfe80
Manager* Manager::Edit(Simulation::Components::Map& owner) {
    return dynamic_cast<Manager*>(owner.EditComponentByIndex(owner.route_index));
}

// Linux XP2 RVA 0x2bcfea0
void Manager::RegisterComponent(Simulation::Components::Map& owner, const char* name, Simulation::Components::MapFactory make) {
    owner.route_index = owner.RegisterComponent(name, std::move(make));
}

// Linux XP2 RVA 0x2bcff10
std::unique_ptr<Manager> Manager::CreateComponent(GameCore::Map::Instance* parent) {
    Simulation::Routes::Layers layers{
        [parent](const GameCore::Map::IInstance::Plot& plot) {
            return parent->GetAreas().Get(parent->build.tiles.at(plot.index).area);
        },
        [parent](std::uint32_t hash) -> Id {
            const auto& rows = parent->build.yields.defs.improvements;
            for (std::size_t i = 0; i < rows.size(); ++i)
                if (rows[i].hash == hash) return Id(i);
            return -1;
        },
        [parent](const GameCore::Map::IInstance::Plot& plot) {
            return parent->build.yields.plots.at(plot.index).GetImprovementType();
        }
    };
    auto manager = std::make_unique<Manager>(parent->grid, layers);
    manager->parent_ = parent;
    return manager;
}

// Linux XP2 RVA 0x2bd0070
Data::TypedVariantManager* Manager::GetPropertyValueManager() {
    return Map::GetInstance().grid.GetPropertyValueManager();
}

// Linux XP2 RVA 0x2bd1180, 0x2bd11b0
Manager::~Manager() = default;

// Linux XP2 RVA 0x2ccc7e0
std::uint32_t Manager::GetPortalCount() const { return table_.GetInstanceCount(); }

void Manager::Initialize() {
    if (!parent_) throw std::logic_error("route component needs a map instance");
    Initialize(parent_->grid, [this](std::string_view name) {
        parent_->grid.GetPropertyValueManager()->RegisterKey(name.data());
        if (parent_->register_key) parent_->register_key(name);
    });
}

// Linux XP2 RVA 0x2bcff90
Manager::Manager(GameCore::Map::IInstance& map, const Simulation::Routes::Layers& layers)
    : GameCore::Map::Component::IInstance(&map), map_(&map), layers_(layers) {}

// Linux XP2 RVA 0x2bd0020
void Manager::Initialize(const GameCore::Map::IInstance& map, const std::function<void(std::string_view)>& register_key) {
    map_ = &map;
    register_key("Route");
    table_.Initialize(map.GetGridWidth(), map.GetGridHeight());
}

// Linux XP2 RVA 0x2bd00d0
void Manager::Uninitialize() {}

// Linux XP2 RVA 0x2bd00e0
void Manager::Reset() {}

// Linux XP2 RVA 0x2bd0420
const Portal::AreaInstance* Manager::GetPortalAtPlot(Id index) const { return table_.GetAt(index); }

// Linux XP2 RVA 0x2bd0480
const Portal::AreaInstance* Manager::GetPortalAtPlot(Id x, Id y) const { return table_.GetAt(x, y); }

// Linux XP2 RVA 0x2bd04a0
const Portal::AreaInstance* Manager::GetPortalAtPlot(Simulation::PlotCoord p) const { return table_.GetAt(p.x, p.y); }

// Linux XP2 RVA 0x2bd04b0
const Portal::AreaInstance* Manager::GetPortalAtPlot(const GameCore::Map::IInstance::Plot* p) const {
    return p ? table_.GetAt(p->GetX(), p->GetY()) : nullptr;
}

// Linux XP2 RVA 0x2bd08d0
const Portal::AreaInstance* Manager::GetIndexedPortal(std::uint32_t i) const {
    return table_.GetAtInstanceIndex(i);
}

// Linux XP2 RVA 0x2bd04f0
Portal::AreaInstance* Manager::AddPortalAtPlot(Simulation::PlotCoord entrance, Simulation::PlotCoord source) {
    auto* portal = table_.EditAt(entrance);
    if (!portal) {
        portal = table_.AddAt(entrance, *map_, layers_);
        if (!portal) throw std::out_of_range("invalid portal entrance");
        portal->Initialize(map_->GetPlotIndex(entrance));
    }
    portal->AddSourceAt(source);
    AddPortalLinks(entrance, portal);
    return portal;
}

// Linux XP2 RVA 0x2bd0590
void Manager::AddPortalLinks(Simulation::PlotCoord entrance, Portal::AreaInstance* portal) {
    if (!portal) return;
    const Simulation::Movement::Grid grid{map_->GetGridWidth(), map_->GetGridHeight(),
                              map_->IsWrapX(), map_->IsWrapY()};
    for (auto& other : table_) {
        if (&other == portal || !other.LinksAnyArea(portal->GetAreas())) continue;
        if (grid.IsAdjacentPlotCoord(other.GetEntrancePlotLocation(), entrance)) continue;
        other.AddExitAt(entrance);
        portal->AddExitAt(other.GetEntrancePlotLocation());
    }
}

// Linux XP2 RVA 0x2bd06c0
void Manager::RemovePortalAtPlot(Simulation::PlotCoord entrance, Simulation::PlotCoord source) {
    auto* portal = table_.EditAt(entrance);
    if (!portal) return;
    if (portal->RemoveSourceAt(source)) RemovePortalLinks(portal);
    if (portal->GetSourcePlots().empty()) table_.RemoveAt(entrance);
}

// Linux XP2 RVA 0x2bd0730
void Manager::RemovePortalLinks(const Portal::AreaInstance* portal) {
    // Only other entrances lose their exit. A retained portal keeps its outgoing list.
    for (auto& other : table_) {
        if (&other != portal && !other.LinksAnyArea(portal->GetAreas()))
            other.RemoveExitAt(portal->GetEntrancePlotIndex());
    }
}

// Linux XP2 RVA 0x2bd07b0
void Manager::RemoveAllPortalsAtPlot(Simulation::PlotCoord entrance) {
    auto* portal = table_.EditAt(entrance);
    if (!portal) return;
    const auto sources = portal->GetSourcePlots();
    bool removed = false;
    for (Id source : sources)
        if (portal->RemoveSourceAt(source)) removed = true;
    if (removed) RemovePortalLinks(portal);
    if (portal->GetSourcePlots().empty()) table_.RemoveAt(entrance);
}

// Linux XP2 RVA 0x2bd0910
const GameCore::Map::Area::Instance* Manager::GetSharedArea(Simulation::PlotCoord first, Simulation::PlotCoord second) const {
    const auto* a = GetPortalAtPlot(first);
    const auto* b = GetPortalAtPlot(second);
    if (a && b)
        for (const auto* area : a->GetAreas())
            if (area && b->LinksArea(area)) return area;
    return nullptr;
}

// Linux XP2 RVA 0x2bd09b0
Id Manager::GetSourcePlotInArea(const GameCore::Map::Area::Instance* area, const std::vector<Id>& sources) const {
    for (Id index : sources) {
        const auto* p = map_->GetPlot(index);
        if (p && layers_.area(*p) == area) return index;
    }
    return -1;
}

bool Manager::Read(Serialization::IStream& input, unsigned size) { return Read(input.bytes, size); }
bool Manager::Write(Serialization::OStream& output) const { return Write(output.bytes); }

// Linux XP2 RVA 0x2bd00f0
bool Manager::Read(std::istream& in, std::uint32_t version) {
    if (version) {
        std::uint32_t component;
        wire::Read(in, component);
        ReadPortals(in);
    }
    return true;
}

// Linux XP2 RVA 0x2bd0120
bool Manager::ReadPortals(std::istream& in) {
    std::uint32_t version, width, height, count;
    wire::Read(in, version);
    if (!version) return true;
    wire::Read(in, width);
    wire::Read(in, height);
    wire::Read(in, count);
    table_.Initialize(width, height);
    if (!count) return true;

    table_.Reserve(count);
    std::uint32_t record_version;
    wire::Read(in, record_version);
    for (std::uint32_t i = 0; i < count; ++i) {
        Portal::AreaInstance record(*map_, layers_);
        record.Read(in, record_version);
        auto* portal = table_.AddAt(record.GetEntrancePlotIndex(), *map_, layers_);
        if (!portal) throw std::out_of_range("invalid saved portal entrance");
        *portal = std::move(record);
    }
    return true;
}

// Linux XP2 RVA 0x2bd0230
bool Manager::Write(std::ostream& out) const {
    wire::Write(out, 1u);
    WritePortals(out);
    return true;
}

// Linux XP2 RVA 0x2bd0260
bool Manager::WritePortals(std::ostream& out) const {
    wire::Write(out, 1u);
    wire::Write(out, table_.GetWidth());
    wire::Write(out, table_.GetHeight());
    wire::Write(out, table_.GetInstanceCount());
    if (table_.GetInstanceCount()) {
        wire::Write(out, 2u);
        for (const auto& portal : table_) portal.Write(out);
    }
    return true;
}

void Manager::BindExits(Simulation::Movement::PathQueries& queries) const { queries.portals = this; }

void Manager::BindMovement(Simulation::SkipTurn::MoveServices& services) const {
    auto& queries = services.finder->path.queries;
    BindExits(queries);
    queries.edge = services.edge = [this, edge = services.edge](Simulation::PlotCoord from, Simulation::PlotCoord to) {
        auto step = edge(from, to);
        const auto* portal = GetPortalAtPlot(from);
        step.portal_has_exit = portal && portal->HasExitAt(to);
        return step;
    };
}

} // namespace GameCore::Map::Route
