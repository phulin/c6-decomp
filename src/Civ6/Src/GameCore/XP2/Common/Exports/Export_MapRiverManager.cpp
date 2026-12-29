#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_River_Manager.parts/Manager.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_MapRiverManager.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Reflection.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Reconstruction/inc/Localization/String.hpp"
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

// Linux XP2 RVA 0x2c8bb50
int MapRiverManager::GetNumFloods() const {
    if (m_pkMapRiverManager) return m_pkMapRiverManager->GetNumFloods();
    if (m_pkCacheMapRiverManager) return m_pkCacheMapRiverManager->GetRiverModel().GetNumFloods();
    return 0;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Windows calls the concrete model directly. The cached model always uses
// virtual dispatch, as do both models in the Linux build.
#ifdef _WIN32
#define C6_RIVER_METHOD(name) RiverDataModel::name
#else
#define C6_RIVER_METHOD(name) name
#endif

// Linux XP2 RVA 0x2c8bbe0
bool MapRiverManager::CanBeFlooded(int iPlotIndex) const {
    if (m_pkMapRiverManager) return m_pkMapRiverManager->GetRiverModel().C6_RIVER_METHOD(CanBeFlooded)(iPlotIndex);
    if (m_pkCacheMapRiverManager) return m_pkCacheMapRiverManager->GetRiverModel().CanBeFlooded(iPlotIndex);
    return false;
}

// Linux XP2 RVA 0x2c8bab0
GameCore::PlotCoord MapRiverManager::GetFloodplainLocation(GameCore::NamedRiverTypes eRiver) const {
    if (m_pkMapRiverManager) return m_pkMapRiverManager->GetRiverModel().C6_RIVER_METHOD(GetFloodplainLocation)(eRiver);
    if (m_pkCacheMapRiverManager) return m_pkCacheMapRiverManager->GetRiverModel().GetFloodplainLocation(eRiver);
    return GameCore::PlotCoord();
}

// Linux XP2 RVA 0x2c8bb10
int MapRiverManager::GetNumFloodableRivers() const {
    if (m_pkMapRiverManager) return m_pkMapRiverManager->GetRiverModel().C6_RIVER_METHOD(GetNumFloodableRivers)();
    if (m_pkCacheMapRiverManager) return m_pkCacheMapRiverManager->GetRiverModel().GetNumFloodableRivers();
    return 0;
}

// Linux XP2 RVA 0x2c8b900
uint MapRiverManager::GetNumRivers() const {
    if (m_pkMapRiverManager) return m_pkMapRiverManager->GetRiverModel().C6_RIVER_METHOD(GetNumRivers)();
    if (m_pkCacheMapRiverManager) return m_pkCacheMapRiverManager->GetRiverModel().GetNumRivers();
    return 0;
}

// Linux XP2 RVA 0x2c8bb90
GameCore::NamedRiverTypes MapRiverManager::GetRiverForFloodplain(int iPlotIndex) const {
    if (m_pkMapRiverManager) return m_pkMapRiverManager->GetRiverModel().C6_RIVER_METHOD(GetRiverForFloodplain)(iPlotIndex);
    if (m_pkCacheMapRiverManager) return m_pkCacheMapRiverManager->GetRiverModel().GetRiverForFloodplain(iPlotIndex);
    return static_cast<GameCore::NamedRiverTypes>(-1);
}

// Linux XP2 RVA 0x2c8ba50
Localization::String MapRiverManager::GetRiverName(GameCore::NamedRiverTypes eRiver) const {
    if (m_pkMapRiverManager) return m_pkMapRiverManager->GetRiverModel().C6_RIVER_METHOD(GetRiverName)(eRiver);
    if (m_pkCacheMapRiverManager) return m_pkCacheMapRiverManager->GetRiverModel().GetRiverName(eRiver);
    return Localization::String();
}

// Linux XP2 RVA 0x2c8b9f0
Localization::String MapRiverManager::GetRiverNameString(int iPlotIndex) const {
    if (m_pkMapRiverManager) return m_pkMapRiverManager->GetRiverModel().C6_RIVER_METHOD(GetRiverNameString)(iPlotIndex);
    if (m_pkCacheMapRiverManager) return m_pkCacheMapRiverManager->GetRiverModel().GetRiverNameString(iPlotIndex);
    return Localization::String();
}

// Linux XP2 RVA 0x2c8b940
GameCore::NamedRiverTypes MapRiverManager::GetRiverTypeAtIndex(uint uiIndex) const {
    if (m_pkMapRiverManager) return m_pkMapRiverManager->GetRiverModel().C6_RIVER_METHOD(GetRiverTypeAtIndex)(uiIndex);
    if (m_pkCacheMapRiverManager) return m_pkCacheMapRiverManager->GetRiverModel().GetRiverTypeAtIndex(uiIndex);
    return static_cast<GameCore::NamedRiverTypes>(-1);
}

// Linux XP2 RVA 0x2c8bc30
bool MapRiverManager::IsFlooded(int iPlotIndex, GameCore::Map::Reflection::RiverFlood1 * pkFloodInfo) const {
    if (m_pkMapRiverManager) return m_pkMapRiverManager->GetRiverModel().C6_RIVER_METHOD(IsFlooded)(iPlotIndex, pkFloodInfo);
    if (m_pkCacheMapRiverManager) return m_pkCacheMapRiverManager->GetRiverModel().IsFlooded(iPlotIndex, pkFloodInfo);
    return false;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

GameCore::Map::River::NamedRiverTypesVector MapRiverManager::GetRiverTypes(int iPlotIndex) const {
    if (m_pkMapRiverManager) return m_pkMapRiverManager->GetRiverModel().C6_RIVER_METHOD(GetRiverTypes)(iPlotIndex);
    if (m_pkCacheMapRiverManager) return m_pkCacheMapRiverManager->GetRiverModel().GetRiverTypes(iPlotIndex);
    return GameCore::Map::River::NamedRiverTypesVector();
}

} // namespace GameCore::Exports

#undef C6_RIVER_METHOD
