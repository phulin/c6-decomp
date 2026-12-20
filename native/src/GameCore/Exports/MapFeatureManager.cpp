#include "GameCore/Exports/MapFeatureManager.hpp"
#include "GameCore/Cache/Map/Feature/Manager.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Localization/String.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8afb0
MapFeatureManager::MapFeatureManager(const GameCore::Map::Feature::Manager * pkMapFeatureManager)
    : m_pkMapFeatureManager(pkMapFeatureManager), m_pkCacheMapFeatureManager(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8aff0
MapFeatureManager::MapFeatureManager(const GameCore::Cache::Map::Feature::Manager * pkMapFeatureManager)
    : m_pkMapFeatureManager(nullptr), m_pkCacheMapFeatureManager(pkMapFeatureManager), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8b0a0
void MapFeatureManager::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c8b4d0
unsigned int MapFeatureManager::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c8b4e0
unsigned int MapFeatureManager::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
