#include "GameCore/Exports/PlayerVisibilityManager.hpp"
#include "GameCore/Cache/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Interfaces/IPlayerVisibility1.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/PlotCoord.hpp"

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
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
