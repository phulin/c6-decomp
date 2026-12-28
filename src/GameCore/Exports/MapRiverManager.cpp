#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/MapRiverManager.hpp"
#include "GameCore/Cache/Map/River/Manager.hpp"
#include "GameCore/Map/Reflection/RiverFlood1.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Localization/String.hpp"
#include "au/GameCore/Exports/MapRiverManager.cpp.h"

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
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8b7e0
void MapRiverManager::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c8b7f0
void * MapRiverManager::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c8b890
void * MapRiverManager::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IMapRiverManager1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IMapRiverManager1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
MapRiverManager::~MapRiverManager() = default;
}
