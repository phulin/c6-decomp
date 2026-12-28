#include "GameCore/Cache/Map/Player/Visibility/Manager.inl"
#include "GameCore/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Exports/PlayerVisibility.hpp"
#include "GameCore/VisibilityLayerTypes.hpp"
#include "auto/GameCore/Map/Player/Visibility/Instance.inl"
#include "GameCore/PlotCoordDefault.inl"
#include "GameCore/PlotCoordXY.inl"
#include "GameCore/Cache/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/PlayerVisibilityManager.hpp"
#include "GameCore/Cache/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Interfaces/IPlayerVisibility1.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "au/GameCore/Exports/PlayerVisibilityManager.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c91970
PlayerVisibilityManager::PlayerVisibilityManager(GameCore::Map::Player::Visibility::Manager * pkPlayerVisibilityManager)
    : m_pkPlayerVisibilityManager(pkPlayerVisibilityManager), m_pkCachePlayerVisibilityManager(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c919b0
PlayerVisibilityManager::PlayerVisibilityManager(const GameCore::Cache::Map::Player::Visibility::Manager * pkPlayerVisibilityManager)
    : m_pkPlayerVisibilityManager(nullptr), m_pkCachePlayerVisibilityManager(pkPlayerVisibilityManager), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c91a60
void PlayerVisibilityManager::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c91e70
unsigned int PlayerVisibilityManager::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c91e80
unsigned int PlayerVisibilityManager::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c91950
void PlayerVisibilityManager::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c91960
void * PlayerVisibilityManager::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c91a00
void * PlayerVisibilityManager::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IPlayerVisibilityManager1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlayerVisibilityManager1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
PlayerVisibilityManager::~PlayerVisibilityManager() = default;
}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c91d30
uint PlayerVisibilityManager::GetLayerCount() const {
    if (m_pkPlayerVisibilityManager) return m_pkPlayerVisibilityManager->GetLayerCount();
    return m_pkCachePlayerVisibilityManager->GetLayerCount();
}

// Linux XP2 RVA 0x2c91d50
uint PlayerVisibilityManager::GetLayerIndexID(uint uiIndex) const {
    if (m_pkPlayerVisibilityManager) return m_pkPlayerVisibilityManager->GetLayerIndexID(uiIndex);
    return m_pkCachePlayerVisibilityManager->GetLayerIndexID(uiIndex);
}

// Linux XP2 RVA 0x2c91bf0
bool PlayerVisibilityManager::IsVisibleToAnyHuman(int iX, int iY) const {
    if (m_pkPlayerVisibilityManager) return m_pkPlayerVisibilityManager->IsVisibleToAnyHuman(iX, iY);
    return m_pkCachePlayerVisibilityManager->IsVisibleToAnyHuman(iX, iY);
}

// Linux XP2 RVA 0x2c91c10
bool PlayerVisibilityManager::IsVisibleToAnyPlayer(int iX, int iY) const {
    if (m_pkPlayerVisibilityManager) return m_pkPlayerVisibilityManager->IsVisibleToAnyPlayer(iX, iY);
    return m_pkCachePlayerVisibilityManager->IsVisibleToAnyPlayer(iX, iY);
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c91ba0
bool PlayerVisibilityManager::IsLayerVisible(GameCore::PlayerTypes ePlayer, int iX, int iY, GameCore::VisibilityLayerTypes eLayer) const {
    if (m_pkPlayerVisibilityManager) return m_pkPlayerVisibilityManager->GetVisibility(ePlayer).IsLayerVisible(iX, iY, static_cast<unsigned int>(eLayer));
    return m_pkCachePlayerVisibilityManager->GetVisibility(ePlayer).IsLayerVisible(iX, iY, static_cast<unsigned int>(eLayer));
}

// Linux XP2 RVA 0x2c91b00
bool PlayerVisibilityManager::IsRevealed(GameCore::PlayerTypes ePlayer, int iX, int iY) const {
    if (m_pkPlayerVisibilityManager) return m_pkPlayerVisibilityManager->GetVisibility(ePlayer).IsRevealed(iX, iY);
    return m_pkCachePlayerVisibilityManager->GetVisibility(ePlayer).IsRevealed(iX, iY);
}

// Linux XP2 RVA 0x2c91a90
bool PlayerVisibilityManager::IsValid(GameCore::PlotCoord kLocation) const {
    if (m_pkPlayerVisibilityManager) return m_pkPlayerVisibilityManager->IsValid(kLocation);
    return m_pkCachePlayerVisibilityManager->IsValid(kLocation);
}

// Linux XP2 RVA 0x2c91a70
bool PlayerVisibilityManager::IsValid(int iX, int iY) const {
    if (m_pkPlayerVisibilityManager) return m_pkPlayerVisibilityManager->IsValid(iX, iY);
    return m_pkCachePlayerVisibilityManager->IsValid(iX, iY);
}

// Linux XP2 RVA 0x2c91ae0
bool PlayerVisibilityManager::IsValid(uint uiPlotIndex) const {
    if (m_pkPlayerVisibilityManager) return m_pkPlayerVisibilityManager->IsValid(uiPlotIndex);
    return m_pkCachePlayerVisibilityManager->IsValid(uiPlotIndex);
}

// Linux XP2 RVA 0x2c91b50
bool PlayerVisibilityManager::IsVisible(GameCore::PlayerTypes ePlayer, int iX, int iY) const {
    if (m_pkPlayerVisibilityManager) return m_pkPlayerVisibilityManager->GetVisibility(ePlayer).IsVisible(iX, iY);
    return m_pkCachePlayerVisibilityManager->GetVisibility(ePlayer).IsVisible(iX, iY);
}

} // namespace GameCore::Exports
