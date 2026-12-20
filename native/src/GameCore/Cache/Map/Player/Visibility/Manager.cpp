#include "GameCore/Cache/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Cache/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Cache/Unit/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::Cache::Map::Player::Visibility {

static Manager* ms_pkInstance;

// Linux XP2 RVA 0x27f5660
Manager::Manager() : m_bIsInitialized(false) {
    ms_pkInstance = this;
}

// Linux XP2 RVA 0x27f5e40
Manager& Manager::GetInstance() {
    return *ms_pkInstance;
}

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

namespace GameCore::Cache::Map::Player::Visibility {

// Linux XP2 RVA 0x2c91ee0
bool Manager::IsValid(GameCore::PlotCoord kLocation) const {
    return unsigned(kLocation.x) < m_uiGridWidth && unsigned(kLocation.y) < m_uiGridHeight;
}

// Linux XP2 RVA 0x2722790
bool Manager::IsValid(GameCore::PlayerTypes ePlayer) const {
    return unsigned(ePlayer) < 64 && GetPlayerToIndex()[int(ePlayer)] != -1;
}

// Linux XP2 RVA 0x27227d0
GameCore::Cache::Map::Player::Visibility::Instance & Manager::EditVisibility(GameCore::PlayerTypes ePlayer) {
    if (ePlayer == PlayerTypes::NO_PLAYER) return *m_pkNoVisibility;
    if (ePlayer == PlayerTypes::OBSERVER_ID) return *m_pkAllVisibility;
    const int player = static_cast<int>(ePlayer);
    if (GetPlayerToIndex()[player] == -1) return *m_pkNoVisibility;
    return *m_aAllocatedPlayerVisibility[GetPlayerToIndex()[player]];
}

// Linux XP2 RVA 0x2722830
const GameCore::Cache::Map::Player::Visibility::Instance & Manager::GetVisibility(GameCore::PlayerTypes ePlayer) const {
    if (ePlayer == PlayerTypes::NO_PLAYER) return *m_pkNoVisibility;
    if (ePlayer == PlayerTypes::OBSERVER_ID) return *m_pkAllVisibility;
    const int player = static_cast<int>(ePlayer);
    if (GetPlayerToIndex()[player] == -1) return *m_pkNoVisibility;
    return *m_aAllocatedPlayerVisibility[GetPlayerToIndex()[player]];
}

// Linux XP2 RVA 0x27f5ab0
void Manager::UninitializePlayer(GameCore::PlayerTypes ePlayer) {
    if (!m_bIsInitialized) return;
    GameCore::Map::Player::Visibility::Manager::GetInstance().GetLayerCount();
    const int index = GetPlayerToIndex()[int(ePlayer)];
    if (index >= 0 && m_aAllocatedPlayerVisibility[index])
        m_aAllocatedPlayerVisibility[index]->Destroy();
}

} // namespace GameCore::Cache::Map::Player::Visibility
