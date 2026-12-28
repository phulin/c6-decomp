#include "GameCore/Functions.hpp"
#include "Types/Vector.inl"
#include <cstring>
#include "FAutoVariableAccess.inl"
#include "GameCore/Cache/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Cache/Unit/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.inl"
#include "GameCore/PlotCoord.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Cache/Map/Player/Visibility/Instance.cpp.h"

namespace GameCore::Cache::Map::Player::Visibility {

// Linux XP2 RVA 0x2799f40
bool Instance::IsRevealed(uint uiPlotIndex) const {
    return m_pbRevealed[uiPlotIndex];
}

// Linux XP2 RVA 0x27f49d0
Instance::Layer::~Layer() {
    Destroy();
}

// Linux XP2 RVA 0x27f49e0
void Instance::Layer::Destroy() {
    delete[] m_pCount;
    m_pCount = nullptr;
    m_uiCount = 0;
}

// Linux XP2 RVA 0x27f4c30
void Instance::Layer::Initialize(uint uiPlotCount, uint uiGridWidth) {
    if (m_uiCount != uiPlotCount) Destroy();
    m_uiCount = uiPlotCount;
    m_uiGridWidth = uiGridWidth;
    if (!uiPlotCount) return;
    if (!m_pCount) {
        m_pCount = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.cpp",
            89, 51, 0) EntryType[uiPlotCount];
    }
    Platform::memset(m_pCount, 0, uiPlotCount * sizeof(EntryType));
}

// Linux XP2 RVA 0x27f4cb0
Instance::Instance()
    : m_uiPlotCount(0), m_pbRevealed(nullptr) {}

// Linux XP2 RVA 0x27f4cd0
Instance::~Instance() {
    Destroy();
}

// Linux XP2 RVA 0x27f4cf0
void Instance::Destroy() {
    m_aLayers.clear();
    delete[] m_pbRevealed;
    m_pbRevealed = nullptr;
    m_uiPlotCount = 0;
}

// Linux XP2 RVA 0x27f4d20
void Instance::Initialize(uint uiPlotCount, uint uiGridWidth) {
    if (m_uiPlotCount && m_uiPlotCount != uiPlotCount) Destroy();
    m_uiPlotCount = uiPlotCount;
    m_uiGridWidth = uiGridWidth;
    m_uiGridHeight = uiGridWidth ? uiPlotCount / uiGridWidth : 0;
    m_aLayers.clear();
    m_pkPlotVisibilityLayer = &GetLayer(0x11351026);
    if (m_uiPlotCount) {
        if (!m_pbRevealed) m_pbRevealed = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.cpp",
            131, 51, 0) bool[uiPlotCount];
        Platform::memset(m_pbRevealed, 0, uiPlotCount * sizeof(bool));
    }
}

// Linux XP2 RVA 0x27f4e90
GameCore::Cache::Map::Player::Visibility::Instance::Layer & Instance::AddLayer(uint uiLayerID) {
    return GetLayer(uiLayerID);
}

// Linux XP2 RVA 0x27f4dd0
Instance::Layer & Instance::GetLayer(uint uiLayerID) {
    for (auto layer = m_aLayers.begin(); layer != m_aLayers.end(); ++layer)
        if (layer->m_id == uiLayerID) return *layer;
    {
        Instance::Layer layer(uiLayerID);
        m_aLayers.push_back(std::move(layer));
    }
    m_aLayers.back().m_uiIndex = m_aLayers.size() - 1;
    m_aLayers.back().Initialize(m_uiPlotCount, m_uiGridWidth);
    return m_aLayers.back();
}

// Linux XP2 RVA 0x27f4ed0
const GameCore::Cache::Map::Player::Visibility::Instance::Layer * Instance::FindLayer(uint uiLayerID) const {
    for (auto layer = m_aLayers.begin(); layer != m_aLayers.end(); ++layer)
        if (layer->m_id == uiLayerID) return layer;
    return nullptr;
}

// Linux XP2 RVA 0x27f5290
Instance::Layer::Layer(uint id)
    : m_id(id), m_uiIndex(UINT32_MAX), m_uiCount(0), m_pCount(nullptr) {}

// Linux XP2 RVA 0x27f5e70
uint Instance::Layer::GetIndex() const {
    return m_uiIndex;
}





} // namespace GameCore::Cache::Map::Player::Visibility

namespace GameCore::Cache::Map::Player::Visibility {

// Linux XP2 RVA 0x27f5f40
GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType Instance::GetVisibilityCount(uint uiPlotIndex) const {
    return m_pkPlotVisibilityLayer->GetCount(uiPlotIndex);
}

// Linux XP2 RVA 0x2c91930
GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType Instance::GetVisibilityCount(uint uiPlotIndex, uint uiLayerID) const {
    const auto* layer = FindLayer(uiLayerID);
    return layer ? layer->GetCount(uiPlotIndex) : 0;
}

// Linux XP2 RVA 0x2799700
GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType Instance::Layer::GetCount(uint uiPlotIndex) const {
    return m_pCount[uiPlotIndex];
}

// Linux XP2 RVA 0x27bdad0
void Instance::Layer::SetCount(uint uiPlotIndex, GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType eValue) {
    m_pCount[uiPlotIndex] = eValue;
}

// Linux XP2 RVA 0x27aa900
const GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType * Instance::Layer::GetEntry(uint uiPlotIndex) const {
    return m_pCount + uiPlotIndex;
}

// Linux XP2 RVA 0x27f4aa0
void Instance::FillRevealedCache(const GameCore::Map::Player::Visibility::Instance * pkVisibility, GameCore::Map::Player::Visibility::VisibilityGroup eGroup, bool * pkBuffer, uint uiBufferElementSize) {
    uint count = pkVisibility->m_uiPlotCount.get();
    if (count >= uiBufferElementSize) count = uiBufferElementSize;
    const auto& revealed = pkVisibility->GetGroupRevealedStateArray(eGroup);
    std::memcpy(pkBuffer, revealed.data(), count);
}

// Linux XP2 RVA 0x27f4a10
void Instance::Initialize(const GameCore::Map::Player::Visibility::Instance * pkVisibility, bool) {
    m_eOwner = pkVisibility->GetPlayerID();
    constexpr auto group = GameCore::Map::Player::Visibility::COMBINED;
    FillRevealedCache(pkVisibility, group, m_pbRevealed, m_uiPlotCount);
    for (uint i = 0; i < m_aLayers.size(); ++i)
        FillLayerCache(pkVisibility, group, i, m_aLayers[i].m_pCount, m_uiPlotCount);
}

// Linux XP2 RVA 0x27f4ae0
void Instance::FillLayerCache(const GameCore::Map::Player::Visibility::Instance * pkVisibility, GameCore::Map::Player::Visibility::VisibilityGroup eGroup, uint uiLayerIndex, Instance::Layer::EntryType * pkBuffer, uint uiBufferSize) {
    if (!pkBuffer) return;
    const auto* layer = pkVisibility->GetLayerIndex(eGroup, uiLayerIndex);
    if ((!layer || !layer->IsInitialized()) &&
        eGroup == GameCore::Map::Player::Visibility::COMBINED)
        layer = pkVisibility->GetLayerIndex(GameCore::Map::Player::Visibility::EXPLICIT, uiLayerIndex);
    if (!layer || !layer->IsInitialized()) return;
    if (layer->GetSize() < uiBufferSize) uiBufferSize = layer->GetSize();
    std::memcpy(pkBuffer, layer->m_pCount, uiBufferSize * sizeof(Instance::Layer::EntryType));
}

// Linux XP2 RVA 0x27f4ba0
void Instance::Update(const GameCore::Map::Player::Visibility::Instance * pkVisibility, bool) {
    constexpr auto group = GameCore::Map::Player::Visibility::COMBINED;
    FillRevealedCache(pkVisibility, group, m_pbRevealed, m_uiPlotCount);
    for (uint i = 0; i < m_aLayers.size(); ++i)
        FillLayerCache(pkVisibility, group, i, m_aLayers[i].m_pCount, m_uiPlotCount);
}

// Linux XP2 RVA 0x27aa890
const Instance::Layer::EntryType* Instance::GetLayerEntry(uint uiPlotIndex, uint uiLayerID) const {
    const auto* layer = FindLayer(uiLayerID);
    return layer ? layer->GetEntry(uiPlotIndex) : nullptr;
}

} // namespace GameCore::Cache::Map::Player::Visibility

namespace GameCore::Cache::Map::Player::Visibility {

} // namespace GameCore::Cache::Map::Player::Visibility

namespace GameCore::Cache::Map::Player::Visibility {

} // namespace GameCore::Cache::Map::Player::Visibility

namespace GameCore::Cache::Map::Player::Visibility {

// Linux XP2 RVA 0x27f4ea0
bool Instance::IsLayerVisible(uint uiPlotIndex, uint uiLayerID) const {
    auto* layer = FindLayer(uiLayerID);
    if (layer) return layer->GetCount(uiPlotIndex) > 0;
    return false;
}

// Linux XP2 RVA 0x2c91920
bool Instance::IsLayerVisible(int iX, int iY, uint uiLayerID) const {
    return IsLayerVisible(iX + (iY * m_uiGridWidth), uiLayerID);
}

// Linux XP2 RVA 0x27aa840
bool Instance::IsVisible(const GameCore::PlotCoord & kCoord) const {
    return m_pkPlotVisibilityLayer->GetCount((m_uiGridWidth * kCoord.y) + kCoord.x) > 0;
}

// Linux XP2 RVA 0x2799370
bool Instance::IsVisible(int iX, int iY) const {
    return m_pkPlotVisibilityLayer->GetCount(iX + (iY * m_uiGridWidth)) > 0;
}

// Linux XP2 RVA 0x2799f20
bool Instance::IsVisible(uint uiPlotIndex) const {
    return m_pkPlotVisibilityLayer->GetCount(uiPlotIndex) > 0;
}

} // namespace GameCore::Cache::Map::Player::Visibility
