#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/CultureTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsList.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/GrowthCity.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceYieldAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Area_Container.parts/Container.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Landmass_Container.parts/Container.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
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
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_CityBuild.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_BarbarianTribe_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_CulturalIdentity.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Districts.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Growth.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_EconomicManager.inl"
#include "EASTL/list.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_HeroesManager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Reconstruction/auto/GameCore/Cache/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/PlayerIndustry.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/ResourceMonopolySummary.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameEras_Reflection.parts/PlayerChoices1.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameEras_Reflection.parts/PlayerScores1.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameEras_Reflection.parts/PlayerThresholds1.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/NationalParkID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_CityPlots.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/CampLocation.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/UniqueUnitClaimData.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Reconstruction/inc/GameCore/Cache/Map/Functions.hpp"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"

namespace GameCore::Cache::Map {

// Linux XP2 RVA 0x27c3b20
const GameCore::Map::Area::Container & Instance::GetAreas() const {
    return GameCore::Map::GetInstance().GetAreas();
}

// Linux XP2 RVA 0x27c3b40
GameCore::Map::Area::Container & Instance::EditAreas() {
    return GameCore::Map::EditInstance().EditAreas();
}

// Linux XP2 RVA 0x27c3ba0
const GameCore::Map::Landmass::Container & Instance::GetLandmasses() const {
    return GameCore::Map::GetInstance().GetLandmasses();
}

// Linux XP2 RVA 0x27c3bc0
GameCore::Map::Landmass::Container & Instance::EditLandmasses() {
    return GameCore::Map::EditInstance().EditLandmasses();
}

} // namespace GameCore::Cache::Map

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Reflection.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_EventStream.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Component.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Area_Container.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Landmass_Container.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::Map {

// Linux XP2 RVA 0x27c2ee0
bool Instance::IsKindOf(uint uiType) const {
    return uiType == 0x49ec56a8;
}

// Linux XP2 RVA 0x27c2ef0
bool Instance::IsFinalKindOf(uint uiType) const {
    return uiType == 0x49ec56a8;
}

// Linux XP2 RVA 0x27c3940
void Instance::Get(GameCore::Map::Reflection::Counts1 * pkData, bool bOnlyChanged) const {
    *pkData = m_kCounts;
}

// Linux XP2 RVA 0x27c3950
void Instance::Get(GameCore::Map::Reflection::Resources1 * pkData, bool bOnlyChanged) const {
    pkData->m_aiLandResourceCount = m_kResources.m_aiLandResourceCount;
    pkData->m_aiResourceCount = m_kResources.m_aiResourceCount;
}

// Linux XP2 RVA 0x27c3ab0
int Instance::GetResourceCount(GameCore::ResourceTypes eIndex) const {
    return m_kResources.m_aiResourceCount[unsigned(eIndex)];
}

// Linux XP2 RVA 0x27c3ac0
int Instance::GetLandResourceCount(GameCore::ResourceTypes eIndex) const {
    return m_kResources.m_aiLandResourceCount[unsigned(eIndex)];
}

// Linux XP2 RVA 0x27c3c40
void Instance::RegisterComponents() {
    EditParent().EditParent().RegisterComponents(0x9946ba81);
}

// Linux XP2 RVA 0x27c3d20
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlot(int iX, int iY) const {
    if (iX == PlotCoord::INVALID_COORD || iY == PlotCoord::INVALID_COORD) return nullptr;
    const int x = CoordRange(iX, GetGridWidth(), IsWrapX());
    const int y = CoordRange(iY, GetGridHeight(), IsWrapY());
    return IsPlot(x, y) ? m_aPlots + GetPlotIndex(x, y) : nullptr;
}

// Linux XP2 RVA 0x27c3e80
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlot(const GameCore::PlotCoord & kLocation) const {
    if (kLocation.x == PlotCoord::INVALID_COORD || kLocation.y == PlotCoord::INVALID_COORD) return nullptr;
    const int x = CoordRange(kLocation.x, GetGridWidth(), IsWrapX());
    const int y = CoordRange(kLocation.y, GetGridHeight(), IsWrapY());
    return IsPlot(x, y) ? m_aPlots + GetPlotIndex(x, y) : nullptr;
}

// Linux XP2 RVA 0x27c3f60
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlotCheckInvalid(int iX, int iY) const {
    if (iX == PlotCoord::INVALID_COORD || iY == PlotCoord::INVALID_COORD) return nullptr;
    return m_aPlots + GetPlotIndex(iX, iY);
}

// Linux XP2 RVA 0x27c3fd0
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlotCheckInvalid(const GameCore::PlotCoord & kLocation) const {
    if (kLocation.x == PlotCoord::INVALID_COORD || kLocation.y == PlotCoord::INVALID_COORD) return nullptr;
    return m_aPlots + GetPlotIndex(kLocation.x, kLocation.y);
}

// Linux XP2 RVA 0x27c4030
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlotUnchecked(int iX, int iY) const {
    return m_aPlots + GetPlotIndex(iX, iY);
}

// Linux XP2 RVA 0x27c4080
const GameCore::Cache::Map::Plot::Instance * Instance::GetPlotUnchecked(const GameCore::PlotCoord & kLocation) const {
    return m_aPlots + GetPlotIndex(kLocation.x, kLocation.y);
}

// Linux XP2 RVA 0x27c3ae0
int Instance::GetFeatureCount(GameCore::FeatureTypes eFeature) const {
    return GameCore::Map::GetInstance().GetFeatureCount(eFeature);
}

// Linux XP2 RVA 0x27c3b60
const GameCore::Map::Continent::ContVector & Instance::GetContinents() const {
    return GameCore::Map::GetInstance().GetContinents();
}

// Linux XP2 RVA 0x27c3b80
GameCore::Map::Continent::ContVector & Instance::EditContinents() {
    return GameCore::Map::EditInstance().EditContinents();
}

// Linux XP2 RVA 0x27c3be0
const GameCore::Map::Region::Container & Instance::GetRegions() const {
    return GameCore::Map::GetInstance().GetRegions();
}

// Linux XP2 RVA 0x27c3c00
GameCore::Map::Region::Container & Instance::EditRegions() {
    return GameCore::Map::EditInstance().EditRegions();
}

// Linux XP2 RVA 0x27c3c70
GameCore::Cache::Map::Plot::Instance * Instance::EditPlot(int iX, int iY) {
    if (iX == PlotCoord::INVALID_COORD || iY == PlotCoord::INVALID_COORD) return nullptr;
    const int x = CoordRange(iX, GetGridWidth(), IsWrapX());
    const int y = CoordRange(iY, GetGridHeight(), IsWrapY());
    return IsPlot(x, y) ? m_aPlots + GetPlotIndex(x, y) : nullptr;
}

// Linux XP2 RVA 0x27c3dd0
GameCore::Cache::Map::Plot::Instance * Instance::EditPlot(const GameCore::PlotCoord & kLocation) {
    if (kLocation.x == PlotCoord::INVALID_COORD || kLocation.y == PlotCoord::INVALID_COORD) return nullptr;
    const int x = CoordRange(kLocation.x, GetGridWidth(), IsWrapX());
    const int y = CoordRange(kLocation.y, GetGridHeight(), IsWrapY());
    return IsPlot(x, y) ? m_aPlots + GetPlotIndex(x, y) : nullptr;
}

// Linux XP2 RVA 0x27c3f30
GameCore::Cache::Map::Plot::Instance * Instance::EditPlotCheckInvalid(int iX, int iY) {
    if (iX == PlotCoord::INVALID_COORD || iY == PlotCoord::INVALID_COORD) return nullptr;
    return m_aPlots + GetPlotIndex(iX, iY);
}

// Linux XP2 RVA 0x27c3f90
GameCore::Cache::Map::Plot::Instance * Instance::EditPlotCheckInvalid(const GameCore::PlotCoord & kLocation) {
    if (kLocation.x == PlotCoord::INVALID_COORD || kLocation.y == PlotCoord::INVALID_COORD) return nullptr;
    return m_aPlots + GetPlotIndex(kLocation.x, kLocation.y);
}

// Linux XP2 RVA 0x27c4010
GameCore::Cache::Map::Plot::Instance * Instance::EditPlotUnchecked(int iX, int iY) {
    return m_aPlots + GetPlotIndex(iX, iY);
}

// Linux XP2 RVA 0x27c4050
GameCore::Cache::Map::Plot::Instance * Instance::EditPlotUnchecked(const GameCore::PlotCoord & kLocation) {
    return m_aPlots + GetPlotIndex(kLocation.x, kLocation.y);
}

// Linux XP2 RVA 0x27c3b00
const Instance& GetInstance() {
    return Context::GetMap();
}

// Linux XP2 RVA 0x27c3930
void Instance::Get(GameCore::Map::Reflection::Constants1 * pkData) const {
    *pkData = m_kConstants;
}

// Linux XP2 RVA 0x27c3880
void Instance::Update(const GameCore::Cache::City::EventStream::Entry & kEventEntry) {
    if (kEventEntry.m_kCommon.m_eCommand != City::EventStream::Command::CREATE) return;
    if (auto* plot = EditPlot(kEventEntry.m_kCommon.m_kValues.m_kConstants.m_kLocation)) {
        auto& attributes = plot->EditCityAttributes();
        attributes.SetPlayer(kEventEntry.m_kCommon.m_kValues.m_kVariants.m_eOwner);
        attributes.SetOwningCity(kEventEntry.m_kCommon.m_kValues.m_kConstants.m_id);
    }
}

// Linux XP2 RVA 0x27c38d0
void Instance::Update(const GameCore::Cache::District::EventStream::Entry & kEventEntry) {
    using Command = District::EventStream::Command;
    if (kEventEntry.m_eCommand != Command::CREATE && kEventEntry.m_eCommand != Command::UPDATE) return;
    if (auto* plot = EditPlot(kEventEntry.m_kConstants.m_kLocation)) {
        auto& attributes = plot->EditCityAttributes();
        attributes.SetPlayer(kEventEntry.m_kVariants.m_eOwner);
        attributes.SetDistrict(kEventEntry.m_kConstants.m_id);
    }
}

// Linux XP2 RVA 0x27c2f00
Instance::Instance(GameCore::Cache::Game::Instance* pkParent)
    : GameCore::Map::IInstance(pkParent), m_kUnits(), m_kCities(this),
      m_uiAllocatedGidSize(0), m_aPlots(nullptr), m_kCityPlots(this) {}

// Linux XP2 RVA 0x27c3030
// Linux XP2 RVA 0x27c3100
Instance::~Instance() {
    delete[] m_aPlots;
    m_aPlots = nullptr;
}

// Linux XP2 RVA 0x27c34d0
void Instance::Uninitialize() {
    m_kUnits.Uninitialize();
    m_kCities.Uninitialize();
    m_kCityPlots.Uninitialize();
    m_kPlayerVisibility.Uninitialize();
    delete[] m_aPlots;
    m_aPlots = nullptr;
    m_uiAllocatedGidSize = 0;
}

// Linux XP2 RVA 0x27c3470
void Instance::Fill(const GameCore::Map::Instance * pkMap, GameCore::Map::Reflection::Constants1 * pkData) {
    *pkData = pkMap->m_kConstants;
}

// Linux XP2 RVA 0x27c3480
void Instance::Fill(const GameCore::Map::Instance * pkMap, GameCore::Map::Reflection::Counts1 * pkData, bool) {
    pkData->m_iLandPlots = pkMap->m_iLandPlots.get();
    pkData->m_iOwnedPlots = pkMap->m_iOwnedPlots.get();
    pkData->m_iNaturalWonderCount = pkMap->m_iNaturalWonderCount.get();
}

// Linux XP2 RVA 0x27c34a0
void Instance::Fill(const GameCore::Map::Instance * pkMap, GameCore::Map::Reflection::Resources1 * pkData, bool) {
    pkData->m_aiResourceCount = pkMap->m_aiResourceCount.get();
    pkData->m_aiLandResourceCount = pkMap->m_aiLandResourceCount.get();
}

// Linux XP2 RVA 0x27c3120
void Instance::Initialize(const GameCore::Map::Instance* map, bool initializeChildren) {
    Fill(map, &m_kConstants);
    Fill(map, &m_kCounts, C6_CACHE_FULL);
    Fill(map, &m_kResources, C6_CACHE_FULL);
    if (m_uiAllocatedGidSize != uint(m_kConstants.m_iGridSize) || !m_aPlots) {
        m_uiAllocatedGidSize = m_kConstants.m_iGridSize;
        delete[] m_aPlots;
        constexpr const char* source =
            C6_SRC_CORE_CACHE("Cache_Map_Instance.cpp");
        m_aPlots = new (Platform::GetMemBlockType(), source, 71, 19, 0) Plot::Instance[m_kConstants.m_iGridSize];
    }
    if (!initializeChildren) return;

    m_kCityPlots.Initialize();
    for (int i = 0; i < m_kConstants.m_iGridSize; ++i)
        m_aPlots[i].Initialize(map->GetPlot(i), true);

    m_kUnits.GameCore::Map::UnitContainer::Initialize(m_kConstants.m_iGridWidth, m_kConstants.m_iGridHeight);
    m_kUnits.AddLayer(0);
    const auto& units = map->GetUnits();
    for (int layer = 0; layer < units.GetLayerCount(); ++layer) {
        m_kUnits.AddLayer(units.GetLayerIndexID(layer));
        for (int y = 0; y < m_kConstants.m_iGridHeight; ++y)
            for (int x = 0; x < m_kConstants.m_iGridWidth; ++x)
                m_kUnits.Initialize(x, y, units.GetUnitsByIndex(x, y, layer), layer);
    }
    m_kPlayerVisibility.Initialize(m_kConstants.m_iGridHeight * m_kConstants.m_iGridWidth,
                                   m_kConstants.m_iGridWidth);
    m_kPlayerVisibility.Initialize(GameCore::Context::Globals::GetPlayerVisibility(), initializeChildren);
    InitializeComponents();
}

// Linux XP2 RVA 0x27c3580
void Instance::Update(const GameCore::Map::Instance * pkMap, bool bUpdateChildObjects, bool bSyncCheck) {
    Fill(pkMap, &m_kCounts, C6_CACHE_FULL);
    Fill(pkMap, &m_kResources, C6_CACHE_FULL);
    if (bUpdateChildObjects) {
        for (int i = 0; i < m_kConstants.m_iGridSize; ++i)
            m_aPlots[i].Update(pkMap->GetPlot(i), true);

        const auto& units = pkMap->GetUnits();
        for (int layer = 0; layer < units.GetLayerCount(); ++layer) {
            m_kUnits.AddLayer(units.GetLayerIndexID(layer));
            for (int y = 0; y < m_kConstants.m_iGridHeight; ++y)
                for (int x = 0; x < m_kConstants.m_iGridWidth; ++x)
                    m_kUnits.Update(x, y, units.GetUnitsByIndex(x, y, layer), layer, bSyncCheck);
        }

        m_kPlayerVisibility.Update(GameCore::Context::Globals::GetPlayerVisibility(), bUpdateChildObjects);
        for (uint i = 0; i < GetComponentCount(); ++i)
            static_cast<GameCore::Cache::Map::Component::IInstance *>(EditComponentByIndex(i))->UpdateCache(true, false);
    }
}

// Linux XP2 RVA 0x27c3760
void Instance::Update(const EventStream::PlotEntry& event, const Plot::Instance& plot) {
    const int previous = int(plot.GetResourceType());
    const int current = event.m_kVariants.m_eResourceType;
    if (previous == current) {
        if (previous == -1) return;
        const int delta = event.m_kVariants.m_iResourceNum - plot.GetResourceCount();
        if (!delta) return;
        m_kResources.m_aiResourceCount[previous] += delta;
        if (!plot.IsWater()) m_kResources.m_aiLandResourceCount[current] += delta;
        return;
    }
    if (previous != -1) {
        m_kResources.m_aiResourceCount[previous] -= plot.GetResourceCount();
        if (!plot.IsWater()) m_kResources.m_aiLandResourceCount[previous] -= plot.GetResourceCount();
    }
    if (current != -1) {
        m_kResources.m_aiResourceCount[current] += event.m_kVariants.m_iResourceNum;
        if (!plot.IsWater()) m_kResources.m_aiLandResourceCount[current] += event.m_kVariants.m_iResourceNum;
    }
}

// Linux XP2 RVA 0x27c3b10
GameCore::Cache::Map::Instance & EditInstance() { return GameCore::Cache::Context::EditMap(); }

} // namespace GameCore::Cache::Map

#ifdef _MSC_VER
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
namespace GameCore::Cache::Map {

PlotCoord GetAdjacentPlotCoord(const PlotCoord& location, DirectionTypes direction,
                               int width, int height, bool wrapX, bool wrapY) {
    return GameCore::Map::GetAdjacentPlotCoord(location, direction, width, height, wrapX, wrapY);
}

} // namespace GameCore::Cache::Map
#endif

namespace GameCore::Cache::Map {

// Linux XP2 RVA 0x27c3980
void Instance::InitPlots() {
    if (!m_aPlots) {
        const int count = GetPlotCount();
        if (!count) return;
        constexpr const char* source =
            C6_SRC_CORE_CACHE("Cache_Map_Instance.cpp");
        m_aPlots = new (Platform::GetMemBlockType(), source, 280, 51, 0)
            Plot::Instance[count];
    }
}

// Linux XP2 RVA 0x27c3c20
const GameCore::Cache::Game::Instance & Instance::GetParent() const {
    return *static_cast<GameCore::Cache::Game::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x27c3c30
GameCore::Cache::Game::Instance & Instance::EditParent() {
    return *static_cast<GameCore::Cache::Game::Instance*>(m_pkParent);
}

} // namespace GameCore::Cache::Map
