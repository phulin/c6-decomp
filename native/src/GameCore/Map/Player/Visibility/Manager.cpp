#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"

// Linux XP2 RVA 0x2bc13d0
void GameCore::Map::Player::Visibility::Manager::Validate() {
}

namespace GameCore::Map {

// Linux XP2 RVA 0x2bc0fd0
const GameCore::Map::Player::Visibility::Instance & Player::Visibility::Manager::GetVisibilityByIndex(uint uiIndex) const {
    return *m_aAllocatedPlayerVisibility[uiIndex];
}

// Linux XP2 RVA 0x2bc5210
const GameCore::Map::Player::Visibility::Instance & Player::Visibility::Manager::GetNoVisibilityInstance() const {
    return *m_pkNoVisibility;
}

// Linux XP2 RVA 0x2bc5230
const GameCore::Map::Player::Visibility::Instance & Player::Visibility::Manager::GetAllVisibilityInstance() const {
    return *m_pkAllVisibility;
}

// Linux XP2 RVA 0x27227b0
bool Player::Visibility::Manager::IsValid(GameCore::PlayerTypes ePlayer) const {
    const auto index = static_cast<uint>(ePlayer);
    return index < 64 && m_pPlayerToIndex && m_pPlayerToIndex[index] != -1;
}

// Linux XP2 RVA 0x2c91ea0
bool Player::Visibility::Manager::IsValid(int iX, int iY) const {
    return static_cast<uint>(iX) < m_uiGridWidth && static_cast<uint>(iY) < m_uiGridHeight;
}

// Linux XP2 RVA 0x2c91ec0
bool Player::Visibility::Manager::IsValid(GameCore::PlotCoord kLocation) const {
    return static_cast<uint>(kLocation.x) < m_uiGridWidth && static_cast<uint>(kLocation.y) < m_uiGridHeight;
}

// Linux XP2 RVA 0x2c91f00
bool Player::Visibility::Manager::IsValid(uint uiPlotIndex) const {
    return uiPlotIndex < m_uiGridWidth * m_uiGridHeight;
}

// Linux XP2 RVA 0x2c91f20
bool Player::Visibility::Manager::IsVisibleToAnyHuman(int iX, int iY) const {
    return IsVisibleToAnyHuman(iX + iY * m_uiGridWidth);
}

// Linux XP2 RVA 0x2c91f40
bool Player::Visibility::Manager::IsVisibleToAnyPlayer(int iX, int iY) const {
    return IsVisibleToAnyPlayer(iX + iY * m_uiGridWidth);
}

// Linux XP2 RVA 0x26b0d00
bool Player::Visibility::Manager::AreVisibilityUpdateMessagesDisabled() const {
    return m_bDisabledVisibilityUpdateMessages;
}

// Linux XP2 RVA 0x28e04d0
uint Player::Visibility::Manager::GetHiddenVisibilityLayerID(GameCore::HiddenVisibilityTypes eType) const {
    return m_aHiddenTypeToLayerID[static_cast<int>(eType)];
}

// Linux XP2 RVA 0x27f5e60
uint Player::Visibility::Manager::GetPlayerCount() const {
    return m_uiPlayerCount;
}

// Linux XP2 RVA 0x2bc1170
GameCore::Map::Player::Visibility::Instance & Player::Visibility::Manager::EditVisibilityByIndex(uint uiIndex) {
    return *m_aAllocatedPlayerVisibility[uiIndex];
}

// Linux XP2 RVA 0x2bc5220
GameCore::Map::Player::Visibility::Instance & Player::Visibility::Manager::EditNoVisibilityInstance() {
    return *m_pkNoVisibility;
}

// Linux XP2 RVA 0x2bc5240
GameCore::Map::Player::Visibility::Instance & Player::Visibility::Manager::EditAllVisibilityInstance() {
    return *m_pkAllVisibility;
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2da30f0
bool Player::Visibility::Manager::IsVisibleToAnyHuman(const GameCore::PlotCoord & kLocation) const {
    return IsVisibleToAnyHuman(kLocation.x + kLocation.y * m_uiGridWidth);
}

// Linux XP2 RVA 0x29fb8c0
bool Player::Visibility::Manager::DisableVisibilityUpdateMessages(bool bState) {
    const bool previous = m_bDisabledVisibilityUpdateMessages;
    m_bDisabledVisibilityUpdateMessages = bState;
    return previous;
}

} // namespace GameCore::Map
