#include "GameCore/Map/UnitContainer.hpp"
#include "XP2/Types.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "AutoVariableString.hpp"
#include "Serialization/MessageStream.hpp"
#include "Serialization/Stream.hpp"

namespace GameCore {

// Linux XP2 RVA 0x2beef60
unsigned LayeredPlotCoord::GetLayerID() const { return layer; }

} // namespace GameCore

namespace GameCore::Map {

// Linux XP2 RVA 0x2a4f050
SparseComponentIDGridEntry::SparseComponentIDGridEntry(unsigned id, SparseComponentIDGrid* grid)
    : m_uiID(id), m_pkGrid(grid) {}

// Linux XP2 RVA 0x2a4ec80
unsigned SparseComponentIDGridEntry::GetID() const { return m_uiID; }

// Linux XP2 RVA 0x27c4550
SparseComponentIDGrid* SparseComponentIDGridEntry::GetGrid() const { return m_pkGrid; }

// Linux XP2 RVA 0x2a4e1e0
UnitContainer::UnitContainer() = default;

// Linux XP2 RVA 0x2a4e240
UnitContainer::~UnitContainer() { DestroyLayers(); }

// Linux XP2 RVA 0x2a4e2d0
UnitContainer::UnitContainer(const UnitContainer& rhs) : UnitContainer() {
    *this = rhs;
}

// Linux XP2 RVA 0x2a4e350
UnitContainer& UnitContainer::operator=(const UnitContainer& rhs) {
    if (this == &rhs) return *this;
    DestroyLayers();
    m_uiWidth = rhs.m_uiWidth;
    m_uiHeight = rhs.m_uiHeight;
    for (const auto& entry : rhs.m_aLayers) {
        auto* dest = AddLayer(entry.GetID());
        if (!dest) continue;
        const auto* source = entry.GetGrid();
        if (!source) continue;
        const auto size = source->GetGridSize();
        for (unsigned i = 0; i < size; ++i) {
            if (const auto* cell = source->Get(i))
                for (const auto& id : *cell) dest->Add(id, i);
        }
    }
    return *this;
}

// Linux XP2 RVA 0x2a4dd00
SparseComponentIDGrid* UnitContainer::AddLayer(unsigned layer) {
    for (const auto& entry : m_aLayers)
        if (entry.m_uiID == layer) return entry.m_pkGrid;
    auto grid = std::make_unique<SparseComponentIDGrid>(m_uiWidth, m_uiHeight, &m_kAllocator);
    m_aLayers.emplace_back(layer, grid.get());
    return grid.release();
}

// Linux XP2 RVA 0x2a4e270
void UnitContainer::DestroyLayers() {
    for (const auto& layer : m_aLayers) delete layer.m_pkGrid;
    m_aLayers.clear();
}

// Linux XP2 RVA 0x2a4e480
void UnitContainer::Initialize(unsigned width, unsigned height) {
    if (!m_aLayers.empty()) {
        const auto* grid = m_aLayers[0].m_pkGrid;
        if (grid && (grid->GetAllocationCount() || grid->GetWidth() != width || grid->GetHeight() != height))
            DestroyLayers();
    }
    m_uiWidth = width;
    m_uiHeight = height;
}

// Linux XP2 RVA 0x2a4e520
void UnitContainer::Uninitialize() { DestroyLayers(); }

// Linux XP2 RVA 0x2a4eb90
void UnitContainer::Clear() {
    for (const auto& layer : m_aLayers) layer.m_pkGrid->Clear();
}

// Linux XP2 RVA 0x2a4e530
int UnitContainer::GetLayerCount() const { return static_cast<int>(m_aLayers.size()); }

// Linux XP2 RVA 0x2a4e540
int UnitContainer::GetLayerIDIndex(unsigned layer) const {
    for (unsigned i = 0; i < m_aLayers.size(); ++i)
        if (m_aLayers[i].m_uiID == layer) return static_cast<int>(i);
    return -1;
}

// Linux XP2 RVA 0x2a4e5b0
unsigned UnitContainer::GetLayerIndexID(int index) const {
    return index >= 0 && index < GetLayerCount() ? m_aLayers[index].GetID() : UINT32_MAX;
}

// Linux XP2 RVA 0x2a4e600
SparseComponentIDGrid* UnitContainer::FindLayer(unsigned layer) {
    for (auto& entry : m_aLayers)
        if (entry.m_uiID == layer) return entry.m_pkGrid;
    return nullptr;
}

// Linux XP2 RVA 0x2a4e660
const SparseComponentIDGrid* UnitContainer::FindLayer(unsigned layer) const {
    for (const auto& entry : m_aLayers)
        if (entry.m_uiID == layer) return entry.m_pkGrid;
    return nullptr;
}

// Linux XP2 RVA 0x2a4e8f0
bool UnitContainer::IsUnitAt(const GameCore::Player::ComponentID& id, int x, int y, unsigned layer) const {
    if (layer != UINT32_MAX) {
        const auto* grid = FindLayer(layer);
        return grid && grid->Contains(id, x, y);
    }
    for (const auto& entry : m_aLayers)
        if (entry.GetGrid()->Contains(id, x, y)) return true;
    return false;
}

// Linux XP2 RVA 0x2a4e990
unsigned UnitContainer::GetUnitLayerID(const GameCore::Player::ComponentID& id, int x, int y) const {
    for (int i = 0; i < GetLayerCount(); ++i)
        if (m_aLayers[i].GetGrid()->Contains(id, x, y)) return GetLayerIndexID(i);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2a4e6c0
const ComponentIDFixedVector& UnitContainer::GetUnits(int x, int y, unsigned layer) const {
    if (layer != UINT32_MAX) {
        for (const auto& entry : m_aLayers)
            if (entry.m_uiID == layer)
                if (const auto* units = entry.m_pkGrid->Get(x, y)) return *units;
    }
    return m_kEmpty;
}

// Linux XP2 RVA 0x2a4e740
const ComponentIDFixedVector& UnitContainer::GetUnits(int x, int y, const SparseComponentIDGrid* layer) const {
    if (layer)
        if (const auto* units = layer->Get(x, y)) return *units;
    return m_kEmpty;
}

// Linux XP2 RVA 0x21ac9c0
const ComponentIDFixedVector& UnitContainer::GetUnits(const PlotCoord& p, const SparseComponentIDGrid* layer) const {
    return GetUnits(p.x, p.y, layer);
}

// Linux XP2 RVA 0x2a4e7d0
const ComponentIDFixedVector& UnitContainer::GetUnits(const PlotCoord& p) const {
    return GetUnits(p.x, p.y, 0u);
}

// Linux XP2 RVA 0x21a3c30
const ComponentIDFixedVector& UnitContainer::GetUnits(const LayeredPlotCoord& p) const {
    return GetUnits(p.location.x, p.location.y, p.GetLayerID());
}

// Linux XP2 RVA 0x213d060
const ComponentIDFixedVector& UnitContainer::GetUnits(const PlotCoord& p, unsigned layer) const {
    return GetUnits(p.x, p.y, layer);
}

// Linux XP2 RVA 0x2424230
const ComponentIDFixedVector& UnitContainer::GetUnitsByIndex(const PlotCoord& p, int index) const {
    return GetUnitsByIndex(p.x, p.y, index);
}

// Linux XP2 RVA 0x2a4e770
const ComponentIDFixedVector& UnitContainer::GetUnitsByIndex(int x, int y, int index) const {
    if (index >= 0 && index < GetLayerCount())
        if (const auto* units = m_aLayers[index].GetGrid()->Get(x, y)) return *units;
    return m_kEmpty;
}

// Linux XP2 RVA 0x2a4ea30
int UnitContainer::GetUnitCount(int x, int y, unsigned layer) const {
    if (const auto* grid = FindLayer(layer))
        if (const auto* units = grid->Get(x, y)) return static_cast<int>(units->size());
    return 0;
}

// Linux XP2 RVA 0x27b5c20
int UnitContainer::GetUnitCount(const PlotCoord& p, unsigned layer) const {
    return GetUnitCount(p.x, p.y, layer);
}

// Linux XP2 RVA 0x2a4ea70
int UnitContainer::GetUnitCount(int x, int y) const {
    // The implicit count selects the first layer even if its ID is nonzero.
    if (!m_aLayers.empty())
        if (const auto* units = m_aLayers[0].m_pkGrid->Get(x, y)) return static_cast<int>(units->size());
    return 0;
}

// Linux XP2 RVA 0x2167940
int UnitContainer::GetUnitCount(const PlotCoord& p) const { return GetUnitCount(p.x, p.y); }

// Linux XP2 RVA 0x2a4eab0
int UnitContainer::GetUnitCountByIndex(int x, int y, int index) const {
    if (index >= 0 && index < GetLayerCount())
        if (const auto* units = m_aLayers[index].GetGrid()->Get(x, y)) return static_cast<int>(units->size());
    return 0;
}

// Linux XP2 RVA 0x27b5c30
int UnitContainer::GetUnitCountByIndex(const PlotCoord& p, int index) const {
    return GetUnitCountByIndex(p.x, p.y, index);
}

// Linux XP2 RVA 0x27f3fa0
void UnitContainer::AddUnit(const GameCore::Player::ComponentID& id, const PlotCoord& p, unsigned layer) {
    AddUnit(id, p.x, p.y, layer);
}

// Linux XP2 RVA 0x2a4e7f0
void UnitContainer::AddUnit(const GameCore::Player::ComponentID& id, int x, int y, unsigned layer) {
    if (auto* grid = AddLayer(layer)) grid->Add(id, x, y);
}

void UnitContainer::AddUnit(const GameCore::Player::ComponentID& id, const PlotCoord& p, unsigned layer, const IInstance& map) {
    if (!m_uiWidth && !m_uiHeight) Initialize(map.GetGridWidth(), map.GetGridHeight());
    AddUnit(id, p, layer);
}

void UnitContainer::AddUnit(const GameCore::Player::ComponentID& id, int x, int y, unsigned layer, const IInstance& map) {
    AddUnit(id, {x, y}, layer, map);
}

// Linux XP2 RVA 0x27f4010
unsigned UnitContainer::RemoveUnit(const GameCore::Player::ComponentID& id, const PlotCoord& p, unsigned layer) {
    return RemoveUnit(id, p.x, p.y, layer);
}

// Linux XP2 RVA 0x2a4e820
unsigned UnitContainer::RemoveUnit(const GameCore::Player::ComponentID& id, int x, int y, unsigned layer) {
    if (layer != UINT32_MAX) {
        auto* grid = FindLayer(layer);
        return grid && grid->Remove(id, x, y) ? layer : UINT32_MAX;
    }
    unsigned last = UINT32_MAX;
    for (auto& entry : m_aLayers)
        if (entry.GetGrid()->Remove(id, x, y)) last = entry.GetID();
    return last;
}

// Linux XP2 RVA 0x2a4eb20
bool UnitContainer::ChangeUnitLayer(const GameCore::Player::ComponentID& id, const PlotCoord& p, unsigned from, unsigned to,
                                    const IInstance& map, std::map<int, std::uint8_t>& layerZeroCounts) {
    if (RemoveUnit(id, p, from) == 0) --layerZeroCounts[map.GetPlotIndex(p)];
    AddUnit(id, p, to);
    if (!to) ++layerZeroCounts[map.GetPlotIndex(p)];
    return true;
}

// XP2 pending 0x2a4ebe0
AutoVariableString UnitContainer::toString() const {
    /* XP2 assembly
    0x2a4ebe0: push   rbx
    0x2a4ebe1: mov    rbx,rdi
    0x2a4ebe4: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a4ebe9: mov    rax,rbx
    0x2a4ebec: pop    rbx
    0x2a4ebed: ret
    */
    ::xp2::unimplemented(0x2a4ebe0);
}

const SparseComponentIDGridVector& UnitContainer::GetLayers() const { return m_aLayers; }

} // namespace GameCore::Map

namespace Serialization {

// Linux XP2 RVA 0x2a4dab0
OStream& operator<<(OStream& stream, const GameCore::Map::UnitContainer& units) {
    using Simulation::MessageStream::Write;
    Write(stream.bytes, 1);
    Write(stream.bytes, units.m_uiWidth);
    Write(stream.bytes, units.m_uiHeight);
    Write(stream.bytes, unsigned(units.m_aLayers.size()));
    for (const auto& entry : units.m_aLayers) {
        Write(stream.bytes, entry.GetID());
        entry.GetGrid()->Write(stream);
    }
    return stream;
}

// Linux XP2 RVA 0x2a4dc50
IStream& operator>>(IStream& stream, GameCore::Map::UnitContainer& units) {
    using Simulation::MessageStream::Read;
    int version;
    unsigned count;
    Read(stream.bytes, version);
    Read(stream.bytes, units.m_uiWidth);
    Read(stream.bytes, units.m_uiHeight);
    Read(stream.bytes, count);
    if (units.m_uiWidth > 32768 || units.m_uiHeight > 32768)
        throw std::runtime_error("invalid unit layer dimensions");
    while (count--) {
        unsigned layer;
        Read(stream.bytes, layer);
        auto* grid = units.AddLayer(layer);
        grid->Clear();
        grid->Read(stream);
    }
    return stream;
}

} // namespace Serialization
