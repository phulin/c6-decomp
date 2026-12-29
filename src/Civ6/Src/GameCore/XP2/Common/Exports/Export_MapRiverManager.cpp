#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_MapRiverManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Reflection.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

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

// Linux XP2 RVA 0x2c8bb50
int MapRiverManager::GetNumFloods() const {
    if (m_pkMapRiverManager) return m_pkMapRiverManager->GetNumFloods();
    if (m_pkCacheMapRiverManager) return m_pkCacheMapRiverManager->GetRiverModel().GetNumFloods();
    return 0;
}

// Linux XP2 RVA 0x2c8bbe0
bool MapRiverManager::CanBeFlooded(int iPlotIndex) const {
    if (m_pkMapRiverManager) return m_pkMapRiverManager->GetRiverModel().RiverDataModel::CanBeFlooded(iPlotIndex);
    if (m_pkCacheMapRiverManager) return m_pkCacheMapRiverManager->GetRiverModel().CanBeFlooded(iPlotIndex);
    return false;
}

// Linux XP2 RVA 0x2c8bab0
GameCore::PlotCoord MapRiverManager::GetFloodplainLocation(GameCore::NamedRiverTypes eRiver) const {
    if (m_pkMapRiverManager) return m_pkMapRiverManager->GetRiverModel().RiverDataModel::GetFloodplainLocation(eRiver);
    if (m_pkCacheMapRiverManager) return m_pkCacheMapRiverManager->GetRiverModel().GetFloodplainLocation(eRiver);
    return GameCore::PlotCoord();
}

// Linux XP2 RVA 0x2c8bb10
int MapRiverManager::GetNumFloodableRivers() const {
    if (m_pkMapRiverManager) return m_pkMapRiverManager->GetRiverModel().RiverDataModel::GetNumFloodableRivers();
    if (m_pkCacheMapRiverManager) return m_pkCacheMapRiverManager->GetRiverModel().GetNumFloodableRivers();
    return 0;
}

// Linux XP2 RVA 0x2c8b900
uint MapRiverManager::GetNumRivers() const {
    if (m_pkMapRiverManager) return m_pkMapRiverManager->GetRiverModel().RiverDataModel::GetNumRivers();
    if (m_pkCacheMapRiverManager) return m_pkCacheMapRiverManager->GetRiverModel().GetNumRivers();
    return 0;
}

// Linux XP2 RVA 0x2c8bb90
GameCore::NamedRiverTypes MapRiverManager::GetRiverForFloodplain(int iPlotIndex) const {
    if (m_pkMapRiverManager) return m_pkMapRiverManager->GetRiverModel().RiverDataModel::GetRiverForFloodplain(iPlotIndex);
    if (m_pkCacheMapRiverManager) return m_pkCacheMapRiverManager->GetRiverModel().GetRiverForFloodplain(iPlotIndex);
    return static_cast<GameCore::NamedRiverTypes>(-1);
}

// Linux XP2 RVA 0x2c8ba50
Localization::String MapRiverManager::GetRiverName(GameCore::NamedRiverTypes eRiver) const {
    if (m_pkMapRiverManager) return m_pkMapRiverManager->GetRiverModel().RiverDataModel::GetRiverName(eRiver);
    if (m_pkCacheMapRiverManager) return m_pkCacheMapRiverManager->GetRiverModel().GetRiverName(eRiver);
    return Localization::String();
}

// Linux XP2 RVA 0x2c8b9f0
Localization::String MapRiverManager::GetRiverNameString(int iPlotIndex) const {
    if (m_pkMapRiverManager) return m_pkMapRiverManager->GetRiverModel().RiverDataModel::GetRiverNameString(iPlotIndex);
    if (m_pkCacheMapRiverManager) return m_pkCacheMapRiverManager->GetRiverModel().GetRiverNameString(iPlotIndex);
    return Localization::String();
}

// Linux XP2 RVA 0x2c8b940
GameCore::NamedRiverTypes MapRiverManager::GetRiverTypeAtIndex(uint uiIndex) const {
    if (m_pkMapRiverManager) return m_pkMapRiverManager->GetRiverModel().RiverDataModel::GetRiverTypeAtIndex(uiIndex);
    if (m_pkCacheMapRiverManager) return m_pkCacheMapRiverManager->GetRiverModel().GetRiverTypeAtIndex(uiIndex);
    return static_cast<GameCore::NamedRiverTypes>(-1);
}

// Linux XP2 RVA 0x2c8bc30
bool MapRiverManager::IsFlooded(int iPlotIndex, GameCore::Map::Reflection::RiverFlood1 * pkFloodInfo) const {
    if (m_pkMapRiverManager) return m_pkMapRiverManager->GetRiverModel().RiverDataModel::IsFlooded(iPlotIndex, pkFloodInfo);
    if (m_pkCacheMapRiverManager) return m_pkCacheMapRiverManager->GetRiverModel().IsFlooded(iPlotIndex, pkFloodInfo);
    return false;
}

GameCore::Map::River::NamedRiverTypesVector MapRiverManager::GetRiverTypes(int iPlotIndex) const {
    if (m_pkMapRiverManager) return m_pkMapRiverManager->GetRiverModel().RiverDataModel::GetRiverTypes(iPlotIndex);
    if (m_pkCacheMapRiverManager) return m_pkCacheMapRiverManager->GetRiverModel().GetRiverTypes(iPlotIndex);
    return GameCore::Map::River::NamedRiverTypesVector();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

MapRiverManager::~MapRiverManager() = default;

} // namespace GameCore::Exports
