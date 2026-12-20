#include "GameCore/Map/UnitContainer.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/LayeredPlotCoord.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/SparseComponentIDGrid.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Map/SparseComponentIDGridEntry.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x213d060
const GameCore::Map::ComponentIDFixedVector & UnitContainer::GetUnits(const GameCore::PlotCoord & p, uint layer) const {
    return GetUnits(p.x, p.y, layer);
}

// Linux XP2 RVA 0x2167940
int UnitContainer::GetUnitCount(const GameCore::PlotCoord & p) const { return GetUnitCount(p.x, p.y); }

// Linux XP2 RVA 0x21ac9c0
const GameCore::Map::ComponentIDFixedVector & UnitContainer::GetUnits(const GameCore::PlotCoord & p, const GameCore::Map::SparseComponentIDGrid * layer) const {
    return GetUnits(p.x, p.y, layer);
}

// Linux XP2 RVA 0x2424230
const GameCore::Map::ComponentIDFixedVector & UnitContainer::GetUnitsByIndex(const GameCore::PlotCoord & p, int index) const {
    return GetUnitsByIndex(p.x, p.y, index);
}

// Linux XP2 RVA 0x27b5c20
int UnitContainer::GetUnitCount(const GameCore::PlotCoord & p, uint layer) const {
    return GetUnitCount(p.x, p.y, layer);
}

// Linux XP2 RVA 0x27b5c30
int UnitContainer::GetUnitCountByIndex(const GameCore::PlotCoord & p, int index) const {
    return GetUnitCountByIndex(p.x, p.y, index);
}

// Linux XP2 RVA 0x27f3fa0
void UnitContainer::AddUnit(const GameCore::Player::ComponentID & id, const GameCore::PlotCoord & p, uint layer) {
    AddUnit(id, p.x, p.y, layer);
}

// Linux XP2 RVA 0x27f4010
uint UnitContainer::RemoveUnit(const GameCore::Player::ComponentID & id, const GameCore::PlotCoord & p, uint layer) {
    return RemoveUnit(id, p.x, p.y, layer);
}

// Linux XP2 RVA 0x2a4dd00
GameCore::Map::SparseComponentIDGrid * UnitContainer::AddLayer(uint layer) {
    for (const auto& entry : m_aLayers)
        if (entry.m_uiID == layer) return entry.m_pkGrid;
    auto grid = std::make_unique<SparseComponentIDGrid>(m_uiWidth, m_uiHeight, &m_kAllocator);
    m_aLayers.emplace_back(layer, grid.get());
    return grid.release();
}

// Linux XP2 RVA 0x2a4e240
UnitContainer::~UnitContainer() { DestroyLayers(); }

// Linux XP2 RVA 0x2a4e270
void UnitContainer::DestroyLayers() {
    for (const auto& layer : m_aLayers) delete layer.m_pkGrid;
    m_aLayers.clear();
}

// Linux XP2 RVA 0x2a4e2d0
UnitContainer::UnitContainer(const GameCore::Map::UnitContainer & rhs)
    : UnitContainer() {
    *this = rhs;
}

// Linux XP2 RVA 0x2a4e480
void UnitContainer::Initialize(uint width, uint height) {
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

// Linux XP2 RVA 0x2a4e530
int UnitContainer::GetLayerCount() const { return static_cast<int>(m_aLayers.size()); }

// Linux XP2 RVA 0x2a4e540
int UnitContainer::GetLayerIDIndex(uint layer) const {
    for (unsigned i = 0; i < m_aLayers.size(); ++i)
        if (m_aLayers[i].m_uiID == layer) return static_cast<int>(i);
    return -1;
}

// Linux XP2 RVA 0x2a4e5b0
uint UnitContainer::GetLayerIndexID(int index) const {
    return index >= 0 && index < GetLayerCount() ? m_aLayers[index].GetID() : UINT32_MAX;
}

// Linux XP2 RVA 0x2a4e600
GameCore::Map::SparseComponentIDGrid * UnitContainer::FindLayer(uint layer) {
    for (auto& entry : m_aLayers)
        if (entry.m_uiID == layer) return entry.m_pkGrid;
    return nullptr;
}

// Linux XP2 RVA 0x2a4e660
const GameCore::Map::SparseComponentIDGrid * UnitContainer::FindLayer(uint layer) const {
    for (const auto& entry : m_aLayers)
        if (entry.m_uiID == layer) return entry.m_pkGrid;
    return nullptr;
}

// Linux XP2 RVA 0x2a4e6c0
const GameCore::Map::ComponentIDFixedVector & UnitContainer::GetUnits(int x, int y, uint layer) const {
    if (layer != UINT32_MAX) {
        for (const auto& entry : m_aLayers)
            if (entry.m_uiID == layer)
                if (const auto* units = entry.m_pkGrid->Get(x, y)) return *units;
    }
    return m_kEmpty;
}

// Linux XP2 RVA 0x2a4e740
const GameCore::Map::ComponentIDFixedVector & UnitContainer::GetUnits(int x, int y, const GameCore::Map::SparseComponentIDGrid * layer) const {
    if (layer)
        if (const auto* units = layer->Get(x, y)) return *units;
    return m_kEmpty;
}

// Linux XP2 RVA 0x2a4e770
const GameCore::Map::ComponentIDFixedVector & UnitContainer::GetUnitsByIndex(int x, int y, int index) const {
    if (index >= 0 && index < GetLayerCount())
        if (const auto* units = m_aLayers[index].GetGrid()->Get(x, y)) return *units;
    return m_kEmpty;
}

// Linux XP2 RVA 0x2a4e7d0
const GameCore::Map::ComponentIDFixedVector & UnitContainer::GetUnits(const GameCore::PlotCoord & p) const {
    return GetUnits(p.x, p.y, 0u);
}

// Linux XP2 RVA 0x2a4e7f0
void UnitContainer::AddUnit(const GameCore::Player::ComponentID & id, int x, int y, uint layer) {
    if (auto* grid = AddLayer(layer)) grid->Add(id, x, y);
}

// Linux XP2 RVA 0x2a4e820
uint UnitContainer::RemoveUnit(const GameCore::Player::ComponentID & id, int x, int y, uint layer) {
    if (layer != UINT32_MAX) {
        auto* grid = FindLayer(layer);
        return grid && grid->Remove(id, x, y) ? layer : UINT32_MAX;
    }
    unsigned last = UINT32_MAX;
    for (auto& entry : m_aLayers)
        if (entry.GetGrid()->Remove(id, x, y)) last = entry.GetID();
    return last;
}

// Linux XP2 RVA 0x2a4e8f0
bool UnitContainer::IsUnitAt(const GameCore::Player::ComponentID & id, int x, int y, uint layer) const {
    if (layer != UINT32_MAX) {
        const auto* grid = FindLayer(layer);
        return grid && grid->Contains(id, x, y);
    }
    for (const auto& entry : m_aLayers)
        if (entry.GetGrid()->Contains(id, x, y)) return true;
    return false;
}

// Linux XP2 RVA 0x2a4e990
uint UnitContainer::GetUnitLayerID(const GameCore::Player::ComponentID & id, int x, int y) const {
    for (int i = 0; i < GetLayerCount(); ++i)
        if (m_aLayers[i].GetGrid()->Contains(id, x, y)) return GetLayerIndexID(i);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2a4ea30
int UnitContainer::GetUnitCount(int x, int y, uint layer) const {
    if (const auto* grid = FindLayer(layer))
        if (const auto* units = grid->Get(x, y)) return static_cast<int>(units->size());
    return 0;
}

// Linux XP2 RVA 0x2a4ea70
int UnitContainer::GetUnitCount(int x, int y) const {
    // The implicit count selects the first layer even if its ID is nonzero.
    if (!m_aLayers.empty())
        if (const auto* units = m_aLayers[0].m_pkGrid->Get(x, y)) return static_cast<int>(units->size());
    return 0;
}

// Linux XP2 RVA 0x2a4eab0
int UnitContainer::GetUnitCountByIndex(int x, int y, int index) const {
    if (index >= 0 && index < GetLayerCount())
        if (const auto* units = m_aLayers[index].GetGrid()->Get(x, y)) return static_cast<int>(units->size());
    return 0;
}

// Linux XP2 RVA 0x2a4eb90
void UnitContainer::Clear() {
    for (const auto& layer : m_aLayers) layer.m_pkGrid->Clear();
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x21a3c30
const GameCore::Map::ComponentIDFixedVector & UnitContainer::GetUnits(const GameCore::LayeredPlotCoord & kLayeredLocation) const {
    return GetUnits(kLayeredLocation.x, kLayeredLocation.y, kLayeredLocation.hLayerID);
}

} // namespace GameCore::Map
