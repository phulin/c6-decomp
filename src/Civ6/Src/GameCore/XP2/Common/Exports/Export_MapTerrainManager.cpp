#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_MapTerrainManager.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Reflection.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Reconstruction/auto/Types/Functions.inl"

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
