#include "GameCore/Exports/MapRiverManager.hpp"
#include "GameCore/Cache/Map/River/Manager.hpp"
#include "GameCore/Map/Reflection/RiverFlood1.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Localization/String.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8b800
MapRiverManager::MapRiverManager(const GameCore::Map::River::Manager * pkMapRiverManager)
    : m_pkMapRiverManager(pkMapRiverManager), m_pkCacheMapRiverManager(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8b840
MapRiverManager::MapRiverManager(const GameCore::Cache::Map::River::Manager * pkMapRiverManager)
    : m_pkMapRiverManager(nullptr), m_pkCacheMapRiverManager(pkMapRiverManager), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8b8f0
void MapRiverManager::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c8bcb0
unsigned int MapRiverManager::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c8bcc0
unsigned int MapRiverManager::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
