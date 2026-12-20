#include "GameCore/Cache/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Cache/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Cache/Unit/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::Cache::Map::Player::Visibility {

// Linux XP2 RVA 0x27f5680
void Manager::Initialize(uint uiPlotCount, uint uiGridWidth) {
    m_uiGridWidth = uiGridWidth;
    m_uiGridHeight = uiGridWidth ? uiPlotCount / uiGridWidth : 0;
    m_uiPlotCount = uiPlotCount;
}

// Linux XP2 RVA 0x27f56a0
void Manager::Destroy() {
    while (!m_aAllocatedPlayerVisibility.empty()) m_aAllocatedPlayerVisibility.pop_back();
    m_bIsInitialized = false;
}

// Linux XP2 RVA 0x27f5b00
void Manager::Uninitialize() {
    Destroy();
}

// Linux XP2 RVA 0x27f5b10
void Manager::Update(const GameCore::Map::Player::Visibility::Manager & kManager, bool bUpdateChildObjects) {
    for (unsigned i = 0; i < m_uiPlayerCount; ++i) {
        if (auto& player = m_aAllocatedPlayerVisibility.at(i))
            player->Update(&kManager.GetVisibilityByIndex(i), bUpdateChildObjects);
    }
    if (m_pkAllVisibility)
        m_pkAllVisibility->Update(&kManager.GetAllVisibilityInstance(), bUpdateChildObjects);
}

// Linux XP2 RVA 0x27f5e00
uint Manager::GetLayerCount() const {
    return m_aAllocatedPlayerVisibility.empty() ? 0 : m_aAllocatedPlayerVisibility.front()->GetLayerCount();
}

// Linux XP2 RVA 0x27f5e20
uint Manager::GetLayerIndexID(uint uiIndex) const {
    return m_aAllocatedPlayerVisibility.empty() ? 0 : m_aAllocatedPlayerVisibility.front()->GetLayerIndexID(uiIndex);
}

// Linux XP2 RVA 0x2c91eb0
bool Manager::IsValid(int iX, int iY) const {
    return unsigned(iX) < m_uiGridWidth && unsigned(iY) < m_uiGridHeight;
}

// Linux XP2 RVA 0x2c91f10
bool Manager::IsValid(uint uiPlotIndex) const {
    return uiPlotIndex < m_uiGridWidth * m_uiGridHeight;
}

} // namespace GameCore::Cache::Map::Player::Visibility
