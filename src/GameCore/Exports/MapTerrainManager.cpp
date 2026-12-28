#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/MapTerrainManager.hpp"
#include "GameCore/Cache/Map/Terrain/Manager.hpp"
#include "GameCore/Map/Reflection/CoastalLowLand1.hpp"
#include "GameCore/Map/Reflection/CoastalLowLandProtection1.hpp"
#include "GameCore/Map/Terrain/Manager.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/CityID.hpp"
#include "au/GameCore/Exports/MapTerrainManager.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8bd40
MapTerrainManager::MapTerrainManager(const GameCore::Map::Terrain::Manager * pkMapTerrainManager)
    : m_pkMapTerrainManager(pkMapTerrainManager), m_pkCacheMapTerrainManager(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8bd80
MapTerrainManager::MapTerrainManager(const GameCore::Cache::Map::Terrain::Manager * pkMapTerrainManager)
    : m_pkMapTerrainManager(nullptr), m_pkCacheMapTerrainManager(pkMapTerrainManager), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8be30
void MapTerrainManager::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c8bfc0
unsigned int MapTerrainManager::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c8bfd0
unsigned int MapTerrainManager::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8bd20
void MapTerrainManager::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c8bd30
void * MapTerrainManager::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c8bdd0
void * MapTerrainManager::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IMapTerrainManager1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IMapTerrainManager1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
MapTerrainManager::~MapTerrainManager() = default;
}
