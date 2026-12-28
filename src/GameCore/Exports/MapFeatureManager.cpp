#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/MapFeatureManager.hpp"
#include "GameCore/Cache/Map/Feature/Manager.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Localization/String.hpp"
#include "au/GameCore/Exports/MapFeatureManager.cpp.h"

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
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8af90
void MapFeatureManager::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c8afa0
void * MapFeatureManager::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c8b040
void * MapFeatureManager::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IMapFeatureManager1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IMapFeatureManager1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
MapFeatureManager::~MapFeatureManager() = default;
}
