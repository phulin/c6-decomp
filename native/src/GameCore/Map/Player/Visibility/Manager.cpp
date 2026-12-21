#include "Types/Vector.inl"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Map/Player/Visibility/PlayerTypeCount.hpp"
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
    return index < 64 && m_pPlayerToIndex && m_pPlayerToIndex[static_cast<int>(ePlayer)] != -1;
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

namespace GameCore::Map::Player::Visibility {

// Linux XP2 RVA 0x2bc1510
Manager::~Manager() = default;

// Linux XP2 RVA 0x2bc1800
void Manager::Destroy() {
    m_aAllocatedPlayerVisibility.clear();
    m_uiPlayerCount = 0;
    m_iRevealedImprovementTypeLayerIndex = ~0u;
    m_iRevealedResourceTypeLayerIndex = ~0u;
    m_iRevealedRouteTypeLayerIndex = ~0u;
    m_bIsInitialized = false;
}

// Linux XP2 RVA 0x2bc18c0
const Instance & Manager::GetVisibility(PlayerTypes ePlayer) const {
    if (ePlayer == PlayerTypes::OBSERVER_ID) return *m_pkAllVisibility;
    if (ePlayer == PlayerTypes::NO_PLAYER || ePlayer >= PlayerTypes::MAX_PLAYERS) return *m_pkNoVisibility;
    const int index = m_pPlayerToIndex[static_cast<int>(ePlayer)];
    if (index != -1) return *m_aAllocatedPlayerVisibility[index];
    return *m_pkNoVisibility;
}

// Linux XP2 RVA 0x2bc1960
Instance & Manager::EditVisibility(PlayerTypes ePlayer) {
    if (ePlayer == PlayerTypes::OBSERVER_ID) return *m_pkAllVisibility;
    return *m_aAllocatedPlayerVisibility[m_pPlayerToIndex[static_cast<int>(ePlayer)]];
}

// Linux XP2 RVA 0x2bc5070
uint Manager::GetLayerCount() const {
    return GetVisibility(PlayerTypes::OBSERVER_ID).GetLayerCount();
}

// Linux XP2 RVA 0x2bc5090
uint Manager::GetLayerIndexID(uint uiIndex) const {
    return GetVisibility(PlayerTypes::OBSERVER_ID).GetLayerIndexID(uiIndex);
}

// Linux XP2 RVA 0x2bc36f0
const SharedVisibilityPlayerCount & Manager::GetOutgoingVisibility(PlayerTypes ePlayer) {
    static const SharedVisibilityPlayerCount ms_kEmpty;
    return IsValid(ePlayer) ? GetVisibility(ePlayer).GetOutgoingVisibility() : ms_kEmpty;
}

// Linux XP2 RVA 0x2bc48b0
const SharedVisibilityPlayerCount & Manager::GetOutgoingVisibilityBlockers(PlayerTypes ePlayer) {
    static const SharedVisibilityPlayerCount ms_kEmpty;
    return IsValid(ePlayer) ? GetVisibility(ePlayer).GetOutgoingVisibilityBlockers() : ms_kEmpty;
}

// Linux XP2 RVA 0x2bc4ea0
bool Manager::IsVisibleToAnyPlayer(int iPlotIndex) const {
    for (auto player : GameCore::Player::Manager::GetInstance().GetAliveIDs())
        if (GetVisibility(player).GetVisibilityCount(iPlotIndex) > 0) return true;
    return false;
}

// Linux XP2 RVA 0x2bc4ff0
bool Manager::IsVisibleToNonOwner(const Unit::Instance * pkUnit) const {
    for (auto player : GameCore::Player::Manager::GetInstance().GetAliveIDs())
        if (player != pkUnit->GetOwner() && GetVisibility(player).IsVisible(pkUnit)) return true;
    return false;
}

// Linux XP2 RVA 0x2bc4e10
bool Manager::IsVisibleToAnyHuman(int iPlotIndex) const {
    for (auto* player : GameCore::Player::Manager::GetInstance().GetAlive())
        if (player->IsHuman() && GetVisibility(player->GetID()).GetVisibilityCount(iPlotIndex) > 0) return true;
    return false;
}

// Linux XP2 RVA 0x2bc1880
ImprovementTypes Manager::GetRevealedImprovementType(PlayerTypes ePlayer, int iPlotIndex) const {
    const auto* layer = GetVisibility(ePlayer).GetLayerIndex(EXPLICIT, m_iRevealedImprovementTypeLayerIndex);
    return ImprovementTypes{layer ? layer->GetCount(iPlotIndex) : -1};
}

// Linux XP2 RVA 0x2bc1910
bool Manager::SetRevealedImprovementType(PlayerTypes ePlayer, int iPlotIndex, ImprovementTypes eNewValue) {
    auto* entry = EditVisibility(ePlayer).EditLayerIndexEntry(EXPLICIT, iPlotIndex, m_iRevealedImprovementTypeLayerIndex);
    if (!entry || *entry == static_cast<int>(eNewValue)) return false;
    *entry = static_cast<int16>(eNewValue);
    return true;
}

// Linux XP2 RVA 0x2bc1990
ResourceTypes Manager::GetRevealedResourceType(PlayerTypes ePlayer, int iPlotIndex) const {
    const auto* layer = GetVisibility(ePlayer).GetLayerIndex(EXPLICIT, m_iRevealedResourceTypeLayerIndex);
    return ResourceTypes{layer ? layer->GetCount(iPlotIndex) : -1};
}

// Linux XP2 RVA 0x2bc19d0
bool Manager::SetRevealedResourceType(PlayerTypes ePlayer, int iPlotIndex, ResourceTypes eNewValue) {
    auto* entry = EditVisibility(ePlayer).EditLayerIndexEntry(EXPLICIT, iPlotIndex, m_iRevealedResourceTypeLayerIndex);
    if (!entry || *entry == static_cast<int>(eNewValue)) return false;
    *entry = static_cast<int16>(eNewValue);
    return true;
}

// Linux XP2 RVA 0x2bc1a20
RouteTypes Manager::GetRevealedRouteType(PlayerTypes ePlayer, int iPlotIndex) const {
    const auto* layer = GetVisibility(ePlayer).GetLayerIndex(EXPLICIT, m_iRevealedRouteTypeLayerIndex);
    return RouteTypes{layer ? layer->GetCount(iPlotIndex) : -1};
}

// Linux XP2 RVA 0x2bc1a60
bool Manager::SetRevealedRouteType(PlayerTypes ePlayer, int iPlotIndex, RouteTypes eNewType) {
    auto* entry = EditVisibility(ePlayer).EditLayerIndexEntry(EXPLICIT, iPlotIndex, m_iRevealedRouteTypeLayerIndex);
    if (!entry || *entry == static_cast<int>(eNewType)) return false;
    *entry = static_cast<int16>(eNewType);
    return true;
}

// Linux XP2 RVA 0x2bc3030
bool Manager::SetGroupRevealed(VisibilityGroup eGroup, PlayerTypes ePlayer, int iPlotIndex, bool bNewValue) {
    auto& visibility = EditVisibility(ePlayer);
    const bool changed = visibility.IsRevealedToGroup(eGroup, iPlotIndex) != bNewValue;
    if (changed) visibility.SetGroupRevealed(eGroup, iPlotIndex, bNewValue);
    return changed;
}

// Linux XP2 RVA 0x2bc3080
bool Manager::ChangeGroupHiddenVisibilityCount(VisibilityGroup eGroup, PlayerTypes ePlayer, int iPlotIndex, HiddenVisibilityTypes eHiddenType, int iChange) {
    if (!iChange) return false;
    auto* entry = EditVisibility(ePlayer).EditLayerEntry(eGroup, iPlotIndex, m_aHiddenTypeToLayerID[static_cast<int>(eHiddenType)]);
    if (!entry) return false;
    const bool visible = *entry > 0;
    const int count = *entry + static_cast<int16>(iChange);
    *entry = count > 0 ? static_cast<int16>(count) : 0;
    return visible != (count > 0);
}

} // namespace GameCore::Map::Player::Visibility

namespace GameCore::Map::Player::Visibility {

static Manager* ms_pkInstance;

// Linux XP2 RVA 0x2bc14d0
Manager::Manager()
    : m_uiPlayerCount(0), m_pPlayerToIndex(nullptr),
      m_iRevealedImprovementTypeLayerIndex(~0u), m_iRevealedResourceTypeLayerIndex(~0u),
      m_iRevealedRouteTypeLayerIndex(~0u), m_bIsInitialized(false),
      m_bDisabledVisibilityUpdateMessages(false) {
    ms_pkInstance = this;
}

// Linux XP2 RVA 0x2bc5250
GameCore::Map::Player::Visibility::Manager & Manager::GetInstance() {
    return *ms_pkInstance;
}

} // namespace GameCore::Map::Player::Visibility
