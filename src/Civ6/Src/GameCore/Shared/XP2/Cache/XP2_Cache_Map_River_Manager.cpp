#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_River_Manager.h"
#include "Reconstruction/inc/GameCore/Cache/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_River_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Reconstruction/auto/GameCore/Cache/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/IRiverDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_River_Manager.parts/Manager.auto.inl"

namespace GameCore::Cache::Map::River {

uint Manager::ms_uiComponentIndex = ~0u;

// Linux XP2 RVA 0x28150f0
const Manager& Manager::Get() {
    return *static_cast<const Manager*>(Map::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2815150
Manager& Manager::Edit() {
    return *static_cast<Manager*>(Map::EditInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x28151b0
void Manager::RegisterComponent(const char* pszComponentID, GameCore::Map::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Map::EditInstance().RegisterComponent(pszComponentID, kFunc);
}

// Linux XP2 RVA 0x2815220
Manager* Manager::CreateComponent(GameCore::Map::IInstance* pkParent) {
    return new (Platform::GetMemBlockType(),
                C6_SRC_SHARED_XP2_CACHE("XP2_Cache_Map_River_Manager.cpp"), 21, 51, 0) Manager(pkParent);
}

// Linux XP2 RVA 0x28152d0
void Manager::Initialize(GameCore::Map::IInstance* pkParent) {
    m_pkParent = pkParent;
    InitializeCache(true);
}

// Linux XP2 RVA 0x2815310
void Manager::InitializeCache(bool bInitailizeChildObjects) {
    UpdateCache(bInitailizeChildObjects, false);
}

// Linux XP2 RVA 0x2815330
uint RiverDataModel::GetNumRivers() const {
    return GameCore::Map::River::Manager::Get().GetRiverModel().GameCore::Map::River::RiverDataModel::GetNumRivers();
}

// Linux XP2 RVA 0x2815350
NamedRiverTypes RiverDataModel::GetRiverTypeAtIndex(uint uiIndex) const {
    return GameCore::Map::River::Manager::Get().GetRiverModel().GameCore::Map::River::RiverDataModel::GetRiverTypeAtIndex(uiIndex);
}

// Linux XP2 RVA 0x2815370
RiverID RiverDataModel::GetRiverIDAtIndex(uint uiIndex) const {
    return GameCore::Map::River::Manager::Get().GetRiverModel().GameCore::Map::River::RiverDataModel::GetRiverIDAtIndex(uiIndex);
}

// Linux XP2 RVA 0x2815390
int RiverDataModel::GetRiverIndexByID(RiverID kID) const {
    return GameCore::Map::River::Manager::Get().GetRiverModel().GameCore::Map::River::RiverDataModel::GetRiverIndexByID(kID);
}

// Linux XP2 RVA 0x28153b0
NamedRiverTypesVector RiverDataModel::GetRiverTypes(int iPlotIndex) const {
    return GameCore::Map::River::Manager::Get().GetRiverModel().GameCore::Map::River::RiverDataModel::GetRiverTypes(iPlotIndex);
}

// Linux XP2 RVA 0x28153e0
const RiverIDVector& RiverDataModel::GetRiverIDs(int iPlotIndex) const {
    return GameCore::Map::River::Manager::Get().GetRiverModel().GameCore::Map::River::RiverDataModel::GetRiverIDs(iPlotIndex);
}

// Linux XP2 RVA 0x2815400
RiverID RiverDataModel::GetRiverIDAtEdge(int iPlotIndex, DirectionTypes eEdgeDirection) const {
    return GameCore::Map::River::Manager::Get().GetRiverModel().GameCore::Map::River::RiverDataModel::GetRiverIDAtEdge(iPlotIndex, eEdgeDirection);
}

// Linux XP2 RVA 0x2815430
Localization::String RiverDataModel::GetRiverNameString(int iPlotIndex) const {
    return GameCore::Map::River::Manager::Get().GetRiverModel().GameCore::Map::River::RiverDataModel::GetRiverNameString(iPlotIndex);
}

// Linux XP2 RVA 0x2815460
Localization::String RiverDataModel::GetRiverName(NamedRiverTypes eRiver) const {
    return GameCore::Map::River::Manager::Get().GetRiverModel().GameCore::Map::River::RiverDataModel::GetRiverName(eRiver);
}

// Linux XP2 RVA 0x2815490
PlotIndexPairVectorPtr RiverDataModel::GetRiverEdges(NamedRiverTypes eRiver) const {
    return GameCore::Map::River::Manager::Get().GetRiverModel().GameCore::Map::River::RiverDataModel::GetRiverEdges(eRiver);
}

// Linux XP2 RVA 0x28154b0
PlotIndexPairVectorPtr RiverDataModel::GetRiverEdgesAtIndex(uint uiIndex) const {
    return GameCore::Map::River::Manager::Get().GetRiverModel().GameCore::Map::River::RiverDataModel::GetRiverEdgesAtIndex(uiIndex);
}

// Linux XP2 RVA 0x28154d0
PlotIndexVectorPtr RiverDataModel::GetRiverPlotsAtIndex(uint uiIndex) const {
    return GameCore::Map::River::Manager::Get().GetRiverModel().GameCore::Map::River::RiverDataModel::GetRiverPlotsAtIndex(uiIndex);
}

// Linux XP2 RVA 0x28154f0
PlotCoord RiverDataModel::GetFloodplainLocation(NamedRiverTypes eRiver) const {
    return GameCore::Map::River::Manager::Get().GetRiverModel().GameCore::Map::River::RiverDataModel::GetFloodplainLocation(eRiver);
}

// Linux XP2 RVA 0x2815520
PlotIndexVectorPtr RiverDataModel::GetFloodplainPlots(NamedRiverTypes eRiver) const {
    return GameCore::Map::River::Manager::Get().GetRiverModel().GameCore::Map::River::RiverDataModel::GetFloodplainPlots(eRiver);
}

// Linux XP2 RVA 0x2815540
PlotIndexVectorPtr RiverDataModel::GetFloodplainPlotsAtIndex(uint uiIndex) const {
    return GameCore::Map::River::Manager::Get().GetRiverModel().GameCore::Map::River::RiverDataModel::GetFloodplainPlotsAtIndex(uiIndex);
}

// Linux XP2 RVA 0x2815560
int RiverDataModel::GetNumFloodableRivers() const {
    return GameCore::Map::River::Manager::Get().GetRiverModel().GameCore::Map::River::RiverDataModel::GetNumFloodableRivers();
}

// Linux XP2 RVA 0x2815580
int RiverDataModel::GetNumFloods() const {
    return GameCore::Map::River::Manager::Get().GetRiverModel().GameCore::Map::River::RiverDataModel::GetNumFloods();
}

// Linux XP2 RVA 0x28155a0
NamedRiverTypes RiverDataModel::GetRiverForFloodplain(int iPlotIndex) const {
    return GameCore::Map::River::Manager::Get().GetRiverModel().GameCore::Map::River::RiverDataModel::GetRiverForFloodplain(iPlotIndex);
}

// Linux XP2 RVA 0x28155c0
bool RiverDataModel::CanBeFlooded(int iPlotIndex) const {
    return GameCore::Map::River::Manager::Get().GetRiverModel().GameCore::Map::River::RiverDataModel::CanBeFlooded(iPlotIndex);
}

// Linux XP2 RVA 0x28155e0
bool RiverDataModel::IsFlooded(int iPlotIndex, FloodInfo* pkFloodInfo) const {
    return GameCore::Map::River::Manager::Get().GetRiverModel().GameCore::Map::River::RiverDataModel::IsFlooded(iPlotIndex, pkFloodInfo);
}

// Linux XP2 RVA 0x2815610
bool RiverDataModel::HasDistrictOnFloodplain(DistrictTypes eDistrict, NamedRiverTypes eRiver, bool bMustBeCompleted, PlayerTypes eFilterByPlayer, PlayerTypes& eOwningPlayer) const {
    return GameCore::Map::River::Manager::Get().GetRiverModel().GameCore::Map::River::RiverDataModel::HasDistrictOnFloodplain(eDistrict, eRiver, bMustBeCompleted, eFilterByPlayer, eOwningPlayer);
}

// Linux XP2 RVA 0x2815650
bool RiverDataModel::HasWonderOnFloodplain(BuildingTypes eBuilding, NamedRiverTypes eRiver, bool bMustBeCompleted, PlayerTypes eFilterByPlayer, PlayerTypes& eOwningPlayer) const {
    return GameCore::Map::River::Manager::Get().GetRiverModel().GameCore::Map::River::RiverDataModel::HasWonderOnFloodplain(eBuilding, eRiver, bMustBeCompleted, eFilterByPlayer, eOwningPlayer);
}

// Linux XP2 RVA 0x2815690
bool RiverDataModel::AvoidsRandomEvent(int iPlotIndex, RandomEventTypes eEvent) const {
    return GameCore::Map::River::Manager::Get().GetRiverModel().GameCore::Map::River::RiverDataModel::AvoidsRandomEvent(iPlotIndex, eEvent);
}

// Linux XP2 RVA 0x28152a0
Manager::Manager(ParentType* pkParent) : GameCore::Cache::Map::Component::IInstance(pkParent) {}

// Linux XP2 RVA 0x28152f0
void Manager::Uninitialize() {}

// Linux XP2 RVA 0x2815300
void Manager::Reset() {}

// Linux XP2 RVA 0x2815320
void Manager::UpdateCache(bool, bool) {}

} // namespace GameCore::Cache::Map::River
