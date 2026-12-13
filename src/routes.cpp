#include "c6/routes.hpp"
#include "c6/message_stream.hpp"
#include "c6/movement.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::routes {

// Linux XP2 RVA 0x2bceaf0
Connections::Connections() : bits_(0) {}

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

// Linux XP2 RVA 0x2bd11d0
Portal::Portal(const Map& map) : map_(&map), entrance_(0) {}

// Linux XP2 RVA 0x2bcf3a0
void Portal::Initialize(Id entrance) {
    entrance_ = entrance;
    sources_.clear();
}

// Linux XP2 RVA 0x2bd0fe0
Id Portal::GetEntrancePlotIndex() const { return entrance_; }

// Linux XP2 RVA 0x2bcf3b0
PlotCoord Portal::GetEntrancePlotLocation() const { return map_->GetPlotXY(entrance_); }

// Linux XP2 RVA 0x2bcf3e0
const Map::Plot* Portal::GetEntrancePlot() const { return map_->GetPlot(entrance_); }

// Linux XP2 RVA 0x294af30
std::uint32_t Portal::GetExitCount() const { return exits_.size(); }

// Linux XP2 RVA 0x2bcf4b0
PlotCoord Portal::GetExitPlotLocation(std::uint32_t i) const {
    return i < exits_.size() ? map_->GetPlotXY(exits_[i]) : PlotCoord::Default();
}

// Linux XP2 RVA 0x2bcf510
const Map::Plot* Portal::GetExitPlot(std::uint32_t i) const {
    return i < exits_.size() ? map_->GetPlot(exits_[i]) : nullptr;
}

// Linux XP2 RVA 0x2bcf400
bool Portal::HasExitAt(Id index) const {
    return std::ranges::find(exits_, index) != exits_.end();
}

// Linux XP2 RVA 0x2bcf450
bool Portal::HasExitAt(Id x, Id y) const { return HasExitAt(map_->GetPlotIndex(x, y)); }

// Linux XP2 RVA 0x2bcf480
bool Portal::HasExitAt(PlotCoord p) const { return HasExitAt(map_->GetPlotIndex(p)); }

// Linux XP2 RVA 0x2bcf570
void Portal::AddExitAt(Id index) {
    if (index >= 0 && !HasExitAt(index)) exits_.push_back(index);
}

// Linux XP2 RVA 0x2bcf5d0
void Portal::AddExitAt(Id x, Id y) { AddExitAt(map_->GetPlotIndex(x, y)); }

// Linux XP2 RVA 0x2bcf600
void Portal::AddExitAt(PlotCoord p) { AddExitAt(map_->GetPlotIndex(p)); }

// Linux XP2 RVA 0x2bcf630
void Portal::RemoveExitAt(Id index) {
    const auto it = std::ranges::find(exits_, index);
    if (it != exits_.end()) exits_.erase(it);
}

// Linux XP2 RVA 0x2bcf680
void Portal::RemoveExitAt(Id x, Id y) { RemoveExitAt(map_->GetPlotIndex(x, y)); }

// Linux XP2 RVA 0x2bcf6b0
void Portal::RemoveExitAt(PlotCoord p) { RemoveExitAt(map_->GetPlotIndex(p)); }

// Linux XP2 RVA 0x26b1140
const std::vector<Id>& Portal::GetSourcePlots() const { return sources_; }

// Linux XP2 RVA 0x2bcf8b0
bool Portal::HasSourceAt(Id index) const {
    return std::ranges::find(sources_, index) != sources_.end();
}

// Linux XP2 RVA 0x2bcf900
bool Portal::HasSourceAt(Id x, Id y) const { return HasSourceAt(map_->GetPlotIndex(x, y)); }

// Linux XP2 RVA 0x2bcf930
bool Portal::HasSourceAt(PlotCoord p) const { return HasSourceAt(map_->GetPlotIndex(p)); }

// Linux XP2 RVA 0x2bcf6e0
bool Portal::AddSourceAt(Id index) {
    if (index == -1 || HasSourceAt(index)) return false;
    sources_.push_back(index);
    return true;
}

// Linux XP2 RVA 0x2bcf750
bool Portal::AddSourceAt(Id x, Id y) { return AddSourceAt(map_->GetPlotIndex(x, y)); }

// Linux XP2 RVA 0x2bcf790
bool Portal::AddSourceAt(PlotCoord p) { return AddSourceAt(map_->GetPlotIndex(p)); }

// Linux XP2 RVA 0x2bcf7d0
bool Portal::RemoveSourceAt(Id index) {
    if (index == -1) return false;
    const auto it = std::ranges::find(sources_, index);
    if (it == sources_.end()) return false;
    sources_.erase(it);
    return true;
}

// Linux XP2 RVA 0x2bcf830
bool Portal::RemoveSourceAt(Id x, Id y) { return RemoveSourceAt(map_->GetPlotIndex(x, y)); }

// Linux XP2 RVA 0x2bcf870
bool Portal::RemoveSourceAt(PlotCoord p) { return RemoveSourceAt(map_->GetPlotIndex(p)); }

// Linux XP2 RVA 0x2bd0f90
AreaPortal::AreaPortal(const Map& map, const Layers& layers) : Portal(map), layers_(layers) {}

// Linux XP2 RVA 0x2bcf960
bool AreaPortal::AddSourceAt(Id index) {
    if (!Portal::AddSourceAt(index)) return false;
    AttachAreas();
    return true;
}

// Linux XP2 RVA 0x2bcf980
void AreaPortal::AttachAreas() {
    for (Id index : sources_) {
        const auto* p = map_->GetPlot(index);
        if (!p) continue;
        const auto* area = layers_.area(*p);
        if (area && area->mountains && !LinksArea(area)) AddArea(area);
    }
}

// Linux XP2 RVA 0x2bcfa30
bool AreaPortal::RemoveSourceAt(Id index) {
    if (!Portal::RemoveSourceAt(index)) return false;
    areas_.clear();
    AttachAreas();
    return true;
}

// Linux XP2 RVA 0x2bcfa60
bool AreaPortal::LinksArea(const Area* area) const {
    return std::ranges::find(areas_, area) != areas_.end();
}

// Linux XP2 RVA 0x2bcfab0
void AreaPortal::AddArea(const Area* area) { areas_.push_back(area); }

// Linux XP2 RVA 0x2bcfad0
bool AreaPortal::LinksAnyArea(const std::vector<const Area*>& other) const {
    for (const auto* area : areas_)
        if (std::ranges::find(other, area) != other.end()) return true;
    return false;
}

// Linux XP2 RVA 0x2bd1100
const std::vector<const Area*>& AreaPortal::GetAreas() const { return areas_; }

namespace wire = message_stream;

// Linux XP2 RVA 0x2bcfb60
bool AreaPortal::Read(std::istream& in, std::uint32_t version) {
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
        map_->IterateNeighbors(map_->GetPlotXY(entrance_), 1, [&](const Map::Plot* p) {
            if (p) VisitLegacySource(*p, improvement);
        });
    }
    AttachAreas();
    return true;
}

// Linux XP2 RVA 0x2bd0b20
void AreaPortal::VisitLegacySource(const Map::Plot& p, Id improvement) {
    if (layers_.improvement_type(p) == improvement) sources_.push_back(p.index);
}

// Linux XP2 RVA 0x2bcfd00
bool AreaPortal::Write(std::ostream& out) const {
    wire::Write(out, entrance_);
    for (const auto* plots : {&exits_, &sources_}) {
        wire::Write(out, std::uint32_t(plots->size()));
        for (Id index : *plots) wire::Write(out, index);
    }
    return true;
}

// Linux XP2 RVA 0x2bd0080
void PortalTable::Initialize(std::uint32_t w, std::uint32_t h) {
    width = w;
    height = h;
    slots.assign(w * h, 0);
}

// Linux XP2 RVA 0x2bd0350
AreaPortal* PortalTable::AddAt(Id index, const Map& map, const Layers& layers) {
    if (std::uint32_t(index) >= slots.size()) return nullptr;
    auto& slot = slots[index];
    if (slot) return &portals[slot - 1];
    portals.emplace_back(map, layers);
    slot = std::uint16_t(portals.size());
    return &portals.back();
}

// Linux XP2 RVA 0x2bd0580
AreaPortal* PortalTable::AddAt(PlotCoord p, const Map& map, const Layers& layers) {
    return AddAt(Id(p.x + width * p.y), map, layers);
}

// Linux XP2 RVA 0x2bd0430
const AreaPortal* PortalTable::GetAt(Id index) const {
    if (std::uint32_t(index) >= slots.size() || !slots[index]) return nullptr;
    return &portals[slots[index] - 1];
}

// Linux XP2 RVA 0x2bd0490
const AreaPortal* PortalTable::GetAt(Id x, Id y) const { return GetAt(Id(x + width * y)); }

// Linux XP2 RVA 0x2bd08e0
const AreaPortal* PortalTable::GetAtInstanceIndex(std::uint32_t i) const {
    return i < portals.size() ? &portals[i] : nullptr;
}

// Linux XP2 RVA 0x2bd0b70
AreaPortal* PortalTable::EditAt(Id index) {
    if (std::uint32_t(index) >= slots.size() || !slots[index]) return nullptr;
    return &portals[slots[index] - 1];
}

// Linux XP2 RVA 0x2bd0570
AreaPortal* PortalTable::EditAt(PlotCoord p) { return EditAt(Id(p.x + width * p.y)); }

// Linux XP2 RVA 0x2bd0bc0
void PortalTable::RemoveAt(Id index) {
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
void PortalTable::RemoveAt(PlotCoord p) { RemoveAt(Id(p.x + width * p.y)); }

// Linux XP2 RVA 0x2bcff90
Manager::Manager(const Map& map, const Layers& layers) : map_(&map), layers_(layers) {}

// Linux XP2 RVA 0x2bd0020
void Manager::Initialize(const Map& map, const std::function<void(std::string_view)>& register_key) {
    map_ = &map;
    register_key("Route");
    table_.Initialize(map.GetGridWidth(), map.GetGridHeight());
}

// Linux XP2 RVA 0x2bd00d0
void Manager::Uninitialize() {}

// Linux XP2 RVA 0x2bd00e0
void Manager::Reset() {}

// Linux XP2 RVA 0x2bd0420
const AreaPortal* Manager::GetPortalAtPlot(Id index) const { return table_.GetAt(index); }

// Linux XP2 RVA 0x2bd0480
const AreaPortal* Manager::GetPortalAtPlot(Id x, Id y) const { return table_.GetAt(x, y); }

// Linux XP2 RVA 0x2bd04a0
const AreaPortal* Manager::GetPortalAtPlot(PlotCoord p) const { return table_.GetAt(p.x, p.y); }

// Linux XP2 RVA 0x2bd04b0
const AreaPortal* Manager::GetPortalAtPlot(const Map::Plot* p) const {
    return p ? table_.GetAt(p->GetX(), p->GetY()) : nullptr;
}

// Linux XP2 RVA 0x2bd08d0
const AreaPortal* Manager::GetIndexedPortal(std::uint32_t i) const {
    return table_.GetAtInstanceIndex(i);
}

// Linux XP2 RVA 0x2bd04f0
AreaPortal* Manager::AddPortalAtPlot(PlotCoord entrance, PlotCoord source) {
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
void Manager::AddPortalLinks(PlotCoord entrance, AreaPortal* portal) {
    if (!portal) return;
    const movement::Grid grid{map_->GetGridWidth(), map_->GetGridHeight(),
                              map_->IsWrapX(), map_->IsWrapY()};
    for (auto& other : table_.portals) {
        if (&other == portal || !other.LinksAnyArea(portal->GetAreas())) continue;
        if (grid.IsAdjacentPlotCoord(other.GetEntrancePlotLocation(), entrance)) continue;
        other.AddExitAt(entrance);
        portal->AddExitAt(other.GetEntrancePlotLocation());
    }
}

// Linux XP2 RVA 0x2bd06c0
void Manager::RemovePortalAtPlot(PlotCoord entrance, PlotCoord source) {
    auto* portal = table_.EditAt(entrance);
    if (!portal) return;
    if (portal->RemoveSourceAt(source)) RemovePortalLinks(portal);
    if (portal->GetSourcePlots().empty()) table_.RemoveAt(entrance);
}

// Linux XP2 RVA 0x2bd0730
void Manager::RemovePortalLinks(const AreaPortal* portal) {
    // Only other entrances lose their exit. A retained portal keeps its outgoing list.
    for (auto& other : table_.portals) {
        if (&other != portal && !other.LinksAnyArea(portal->GetAreas()))
            other.RemoveExitAt(portal->GetEntrancePlotIndex());
    }
}

// Linux XP2 RVA 0x2bd07b0
void Manager::RemoveAllPortalsAtPlot(PlotCoord entrance) {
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
const Area* Manager::GetSharedArea(PlotCoord first, PlotCoord second) const {
    const auto* a = GetPortalAtPlot(first);
    const auto* b = GetPortalAtPlot(second);
    if (a && b)
        for (const auto* area : a->GetAreas())
            if (area && b->LinksArea(area)) return area;
    return nullptr;
}

// Linux XP2 RVA 0x2bd09b0
Id Manager::GetSourcePlotInArea(const Area* area, const std::vector<Id>& sources) const {
    for (Id index : sources) {
        const auto* p = map_->GetPlot(index);
        if (p && layers_.area(*p) == area) return index;
    }
    return -1;
}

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

    table_.portals.reserve(count);
    std::uint32_t record_version;
    wire::Read(in, record_version);
    for (std::uint32_t i = 0; i < count; ++i) {
        AreaPortal record(*map_, layers_);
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
    wire::Write(out, table_.width);
    wire::Write(out, table_.height);
    wire::Write(out, std::uint32_t(table_.portals.size()));
    if (!table_.portals.empty()) {
        wire::Write(out, 2u);
        for (const auto& portal : table_.portals) portal.Write(out);
    }
    return true;
}

void Manager::BindExits(movement::PathQueries& queries) const {
    queries.portal_exits = [this, exits = std::vector<PlotCoord>{}](PlotCoord p) mutable {
        exits.clear();
        if (const auto* portal = GetPortalAtPlot(p)) {
            for (std::uint32_t i = 0; i < portal->GetExitCount(); ++i)
                exits.push_back(portal->GetExitPlotLocation(i));
        }
        return std::span<const PlotCoord>{exits};
    };
}

} // namespace c6::routes

#if 0 // XP2 scaffold
// GameCore::Map::(anonymous namespace in Lua_IMapRoutes.cpp:0)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>
// XP2 pending 0x2bd03d0
uint GameCore::Map::(anonymous namespace in Lua_IMapRoutes.cpp:0)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::GetWidth() const {
    throw "TODO: reconstruct 0x2bd03d0";
}
// XP2 pending 0x2bd03e0
uint GameCore::Map::(anonymous namespace in Lua_IMapRoutes.cpp:0)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::GetHeight() const {
    throw "TODO: reconstruct 0x2bd03e0";
}
// XP2 pending 0x2bd03f0
uint GameCore::Map::(anonymous namespace in Lua_IMapRoutes.cpp:0)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::GetInstanceCount() const {
    throw "TODO: reconstruct 0x2bd03f0";
}
// XP2 pending 0x2ccc790
uint GameCore::Map::(anonymous namespace in Lua_IMapRoutes.cpp:0)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::GetInstanceCount() const {
    throw "TODO: reconstruct 0x2ccc790";
}
// XP2 pending 0x2bd0340
void GameCore::Map::(anonymous namespace in Lua_IMapRoutes.cpp:0)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::Reserve(uint) {
    throw "TODO: reconstruct 0x2bd0340";
}
// XP2 pending 0x2bd08b0
GameCore::Map::(anonymous namespace in Lua_IMapRoutes.cpp:0)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::iterator GameCore::Map::(anonymous namespace in Lua_IMapRoutes.cpp:0)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::begin() {
    throw "TODO: reconstruct 0x2bd08b0";
}
// XP2 pending 0x2bd08c0
GameCore::Map::(anonymous namespace in Lua_IMapRoutes.cpp:0)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::iterator GameCore::Map::(anonymous namespace in Lua_IMapRoutes.cpp:0)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::end() {
    throw "TODO: reconstruct 0x2bd08c0";
}
// XP2 pending 0x2bd0400
GameCore::Map::(anonymous namespace in Lua_IMapRoutes.cpp:0)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::const_iterator GameCore::Map::(anonymous namespace in Lua_IMapRoutes.cpp:0)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::begin() const {
    throw "TODO: reconstruct 0x2bd0400";
}
// XP2 pending 0x2bd0410
GameCore::Map::(anonymous namespace in Lua_IMapRoutes.cpp:0)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::const_iterator GameCore::Map::(anonymous namespace in Lua_IMapRoutes.cpp:0)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::end() const {
    throw "TODO: reconstruct 0x2bd0410";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::(anonymous namespace in Route_Instance.cpp:0)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>
// XP2 pending 0x2bd0a30
GameCore::Map::(anonymous namespace in Route_Instance.cpp:0)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::~SparseAttributeTable() {
    throw "TODO: reconstruct 0x2bd0a30";
}
// XP2 pending 0x2bcffd0
GameCore::Map::(anonymous namespace in Route_Instance.cpp:0)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::SparseAttributeTable() {
    throw "TODO: reconstruct 0x2bcffd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Route::Connections
// XP2 pending 0x2bd0d10
c6::routes::Connections::Connections(c6::routes::Connections::Bits kSource) {
    throw "TODO: reconstruct 0x2bd0d10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Route::Manager
// XP2 pending 0x2bd1180
c6::routes::Manager::~Manager() {
    throw "TODO: reconstruct 0x2bd1180";
}
// XP2 pending 0x2bd11b0
c6::routes::Manager::~Manager() {
    throw "TODO: reconstruct 0x2bd11b0";
}
// XP2 pending 0x2bcfde0
const GameCore::Map::Route::Manager & c6::routes::Manager::Get() {
    throw "TODO: reconstruct 0x2bcfde0";
}
// XP2 pending 0x2bcfe00
const GameCore::Map::Route::Manager & c6::routes::Manager::Get(const GameCore::Map::IInstance * pkParent) {
    throw "TODO: reconstruct 0x2bcfe00";
}
// XP2 pending 0x2bcfe20
const GameCore::Map::Route::Manager & c6::routes::Manager::Get(const GameCore::Map::IInstance & kParent) {
    throw "TODO: reconstruct 0x2bcfe20";
}
// XP2 pending 0x2bcfe40
GameCore::Map::Route::Manager & c6::routes::Manager::Edit() {
    throw "TODO: reconstruct 0x2bcfe40";
}
// XP2 pending 0x2bcfe60
GameCore::Map::Route::Manager & c6::routes::Manager::Edit(GameCore::Map::IInstance * pkParent) {
    throw "TODO: reconstruct 0x2bcfe60";
}
// XP2 pending 0x2bcfe80
GameCore::Map::Route::Manager & c6::routes::Manager::Edit(GameCore::Map::IInstance & kParent) {
    throw "TODO: reconstruct 0x2bcfe80";
}
// XP2 pending 0x2bcfea0
void c6::routes::Manager::RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc) {
    throw "TODO: reconstruct 0x2bcfea0";
}
// XP2 pending 0x2bcff10
GameCore::Map::Route::Manager * c6::routes::Manager::CreateComponent(GameCore::Map::IInstance * pkParent) {
    throw "TODO: reconstruct 0x2bcff10";
}
// XP2 pending 0x2bd0070
Data::TypedVariantManager * c6::routes::Manager::GetPropertyValueManager() {
    throw "TODO: reconstruct 0x2bd0070";
}
// XP2 pending 0x2ccc7e0
uint c6::routes::Manager::GetPortalCount() const {
    throw "TODO: reconstruct 0x2ccc7e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Route::Portal::AreaInstance
// XP2 pending 0x2bd0ff0
GameCore::Map::Route::Portal::AreaInstance & c6::routes::AreaPortal::operator=(GameCore::Map::Route::Portal::AreaInstance &&) {
    throw "TODO: reconstruct 0x2bd0ff0";
}
// XP2 pending 0x2bd1020
c6::routes::AreaPortal::~AreaPortal() {
    throw "TODO: reconstruct 0x2bd1020";
}
// XP2 pending 0x2bd1160
c6::routes::AreaPortal::~AreaPortal() {
    throw "TODO: reconstruct 0x2bd1160";
}
// XP2 pending 0x2bd2b40
c6::routes::AreaPortal::AreaPortal(GameCore::Map::Route::Portal::AreaInstance &&) {
    throw "TODO: reconstruct 0x2bd2b40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Route::Portal::Instance
// XP2 pending 0x2bd14f0
GameCore::Map::Route::Portal::Instance & c6::routes::Portal::operator=(const GameCore::Map::Route::Portal::Instance &) {
    throw "TODO: reconstruct 0x2bd14f0";
}
// XP2 pending 0x2bd2ba0
c6::routes::Portal::Portal(const GameCore::Map::Route::Portal::Instance &) {
    throw "TODO: reconstruct 0x2bd2ba0";
}
// XP2 pending 0x2bd1110
c6::routes::Portal::~Portal() {
    throw "TODO: reconstruct 0x2bd1110";
}
// XP2 pending 0x2bd1140
c6::routes::Portal::~Portal() {
    throw "TODO: reconstruct 0x2bd1140";
}
// XP2 pending 0x2ccab90
int c6::routes::Portal::GetExitPlotIndex(uint uiExitIndex) const {
    throw "TODO: reconstruct 0x2ccab90";
}
#endif // XP2 scaffold
