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

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8bee0
bool MapTerrainManager::GetCoastalLowlandInfo(int iPlotIndex, GameCore::Map::Reflection::CoastalLowLand1 * pOut) const {
    if (m_pkMapTerrainManager) return m_pkMapTerrainManager->FillCache(iPlotIndex, pOut);
    if (m_pkCacheMapTerrainManager) return m_pkCacheMapTerrainManager->FillCache(iPlotIndex, pOut);
    return false;
}

// Linux XP2 RVA 0x2c8bf10
bool MapTerrainManager::GetCoastalLowlandInfo(int iPlotIndex, GameCore::Map::Reflection::CoastalLowLandProtection1 * pOut) const {
    if (m_pkCacheMapTerrainManager) return m_pkCacheMapTerrainManager->FillCache(iPlotIndex, pOut);
    return false;
}

// Linux XP2 RVA 0x2c8be40
GameCore::CoastalLowlandTypes MapTerrainManager::GetCoastalLowlandType(int iPlotIndex) const {
    if (m_pkMapTerrainManager) return m_pkMapTerrainManager->GetCoastalLowlands().GetCoastalLowlandType(iPlotIndex);
    if (m_pkCacheMapTerrainManager) return m_pkCacheMapTerrainManager->GetCoastalLowlands().GetCoastalLowlandType(iPlotIndex);
    return static_cast<GameCore::CoastalLowlandTypes>(-1);
}

// Linux XP2 RVA 0x2c8bf30
void MapTerrainManager::GetProtectedPlots(GameCore::Interfaces::IMapTerrainManager1::PlotArray & kPlots, const GameCore::Player::CityID & kCityID, GameCore::CoastalLowlandTypes eLowlandType) const {
    if (m_pkMapTerrainManager) m_pkMapTerrainManager->GetCoastalLowlands().GetProtectedPlots(kPlots, kCityID, eLowlandType);
    if (m_pkCacheMapTerrainManager) {
        m_pkCacheMapTerrainManager->GetCoastalLowlands().GetProtectedPlots(kPlots, kCityID, eLowlandType);
        return;
    }
}

// Linux XP2 RVA 0x2c8be80
bool MapTerrainManager::IsFlooded(int iPlotIndex) const {
    if (m_pkMapTerrainManager) return m_pkMapTerrainManager->IsFlooded(iPlotIndex);
    if (m_pkCacheMapTerrainManager) return m_pkCacheMapTerrainManager->IsFlooded(iPlotIndex);
    return false;
}

// Linux XP2 RVA 0x2c8beb0
bool MapTerrainManager::IsSubmerged(int iPlotIndex) const {
    if (m_pkMapTerrainManager) return m_pkMapTerrainManager->IsSubmerged(iPlotIndex);
    if (m_pkCacheMapTerrainManager) return m_pkCacheMapTerrainManager->IsSubmerged(iPlotIndex);
    return false;
}

} // namespace GameCore::Exports
