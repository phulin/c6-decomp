#include "Types/Vector.inl"
#include <algorithm>
#include <cstring>
#include "FAutoVariableAccess.inl"
#include "GameCore/Cache/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Cache/Unit/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::Cache::Map::Player::Visibility {

// Linux XP2 RVA 0x2799f20
bool Instance::IsVisible(uint uiPlotIndex) const {
    return m_pkPlotVisibilityLayer->GetCount(uiPlotIndex) > 0;
}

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
    if (uiPlotCount != m_uiCount) Destroy();
    m_uiCount = uiPlotCount;
    m_uiGridWidth = uiGridWidth;
    if (!uiPlotCount) return;
    if (!m_pCount) m_pCount = new EntryType[uiPlotCount];
    std::fill_n(m_pCount, uiPlotCount, 0);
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
    if (!uiPlotCount) return;
    if (!m_pbRevealed) m_pbRevealed = new bool[uiPlotCount];
    std::fill_n(m_pbRevealed, uiPlotCount, false);
}

// Linux XP2 RVA 0x27f4e90
GameCore::Cache::Map::Player::Visibility::Instance::Layer & Instance::AddLayer(uint uiLayerID) {
    return GetLayer(uiLayerID);
}

// Linux XP2 RVA 0x27f4ed0
const GameCore::Cache::Map::Player::Visibility::Instance::Layer * Instance::FindLayer(uint uiLayerID) const {
    for (unsigned i = 0; i < m_aLayers.size(); ++i)
        if (m_aLayers[i].m_id == uiLayerID) return &m_aLayers[i];
    return nullptr;
}

// Linux XP2 RVA 0x27f5290
Instance::Layer::Layer(uint id)
    : m_id(id), m_uiIndex(UINT32_MAX), m_uiCount(0), m_pCount(nullptr) {}

// Linux XP2 RVA 0x27f5e70
uint Instance::Layer::GetIndex() const {
    return m_uiIndex;
}

// Linux XP2 RVA 0x27f5f50
uint Instance::GetLayerCount() const {
    return m_aLayers.size();
}

// Linux XP2 RVA 0x27f5f60
uint Instance::GetLayerIndexID(uint uiIndex) const {
    return uiIndex < m_aLayers.size() ? m_aLayers[uiIndex].m_id : UINT32_MAX;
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
    const uint count = std::min(pkVisibility->m_uiPlotCount.get(), uiBufferElementSize);
    const auto& revealed = pkVisibility->GetGroupRevealedStateArray(eGroup);
    if (count) std::memcpy(pkBuffer, revealed.data(), count);
}

// Linux XP2 RVA 0x27f4a10
void Instance::Initialize(const GameCore::Map::Player::Visibility::Instance * pkVisibility, bool) {
    m_eOwner = pkVisibility->GetPlayerID();
    constexpr auto group = GameCore::Map::Player::Visibility::COMBINED;
    FillRevealedCache(pkVisibility, group, m_pbRevealed, m_uiPlotCount);
    for (uint i = 0; i < m_aLayers.size(); ++i)
        FillLayerCache(pkVisibility, group, i, m_aLayers[i].m_pCount, m_uiPlotCount);
}

// Linux XP2 RVA 0x27f4ba0
void Instance::Update(const GameCore::Map::Player::Visibility::Instance * pkVisibility, bool) {
    constexpr auto group = GameCore::Map::Player::Visibility::COMBINED;
    FillRevealedCache(pkVisibility, group, m_pbRevealed, m_uiPlotCount);
    for (uint i = 0; i < m_aLayers.size(); ++i)
        FillLayerCache(pkVisibility, group, i, m_aLayers[i].m_pCount, m_uiPlotCount);
}

} // namespace GameCore::Cache::Map::Player::Visibility
