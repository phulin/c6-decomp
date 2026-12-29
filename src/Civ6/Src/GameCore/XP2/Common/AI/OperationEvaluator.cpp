#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledgeOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/BarbarianKnowledge.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/Lua_Args_Handle.h"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicRegions.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTargetPoint.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationEnemyPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetListAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/City.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/PossibleEvent.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Volcano.inl"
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
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditTreasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditEspionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Alive.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/FormationsAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/BoostSupportAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ErasAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/EspionageAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/ArmyKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/BarbarianKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityBuild.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityEvaluationJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CityPlanner.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityTradeInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTarget.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/Targets.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitProduction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.parts/VictoryStrategy.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/RandomEvents.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Eruption.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/IVolcano.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Ice.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"

#include <algorithm>
#include <cmath>

namespace GameCore::AI {
extern AiTargetType TARGET_MY_CITY;
extern AiTargetType TARGET_ENEMY_COMBAT_DISTRICT;
extern AiTargetType TARGET_ENEMY_PASSIVE_DISTRICT;
extern AiTargetType TARGET_BARBARIAN_CAMP;
extern AiTargetType TARGET_SETTLE_LOCATION;
extern AiTargetType TARGET_ALLY_SUPPORT;
extern AiTargetType TARGET_NAVAL_SUPERIORITY;
extern AiTargetType TARGET_SCRIPT_SUPPLIED;
extern AiTargetType TARGET_DISASTER_CAPABLE;
}

namespace GameCore::AI::Operation {

static Data::TypedVariantManager ms_kVariantManager;

// Linux XP2 RVA 0x216fe00
OperationEvaluator::OperationEvaluator(const GameCore::Player::Instance * player)
    : Platform::Job(),
      m_operation(nullptr),
      m_owner(player),
      m_enemy(nullptr),
      m_searchPoint(),
      m_combatStrength(-1),
      m_operationBackupId(UINT32_MAX),
      m_isValid(false),
      m_successRate(0.0f),
      m_presentValue(0),
      m_rally(),
      m_target() {}

// Linux XP2 RVA 0x216fdf0
void OperationEvaluator::ShutdownGame() {
    ms_kVariantManager.Clear();
}

} // namespace GameCore::AI::Operation

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x216ff40
void OperationEvaluator::Execute(uint32 threadId) {
    if (!m_operation || !m_owner) {
        m_isValid = false;
        return;
    }
    if (m_operation->MustBeAtWar &&
        (!m_enemy || !m_owner->IsAtWarWith(m_enemy->GetID()))) {
        m_isValid = false;
        return;
    }
    if (m_operation->MustHaveNukes && m_owner->GetWMDs().GetAllWMDCounts() <= 0) {
        m_isValid = false;
        return;
    }
    if (m_operation->MustHaveMinUnits > 0 &&
        m_owner->GetUnits().GetCount() < static_cast<uint>(m_operation->MustHaveMinUnits)) {
        m_isValid = false;
        return;
    }

    const float TIME_DISCOUNT = 0.75f;
    const GameCore::Map::Instance * map = GameCore::Context::Globals::GetMap();
    const GameCore::AI::CivKnowledge & knowledge = m_owner->GetTargets().GetKnowledgeBase();
    m_successRate = -1.0f;
    int targetIndex = 0;
    int opponentStrength = 0;
    GameCore::PlotCoord targetLocation;
    GameCore::FixedPoint targetValue{0};

    while (GetNextPotentialTarget(targetIndex, targetLocation, opponentStrength, targetValue)) {
        if (m_enemy && targetValue <= GameCore::FixedPoint{0})
            continue;

        const GameCore::Map::Plot::Instance * targetPlot = map->GetPlot(targetLocation);
        if (!targetPlot && m_operation->TargetType != GameCore::AI::TARGET_SCRIPT_SUPPLIED) {
            return;
        }

        for (GameCore::PlotCoord originLocation : m_owner->GetTargets().GetOperationStartPoints()) {
            if (m_searchPoint.IsValid())
                originLocation = m_searchPoint;
            const int dist = map->GetPlotDistance(originLocation, targetLocation);
            if (dist == 0 && m_operation->TargetType != GameCore::AI::TARGET_MY_CITY)
                continue;

            const GameCore::Map::Plot::Instance * cityPlot = map->GetPlot(originLocation);
            if (!cityPlot)
                continue;

            if (m_operation->TargetType != GameCore::AI::TARGET_SCRIPT_SUPPLIED) {
                if (cityPlot->GetArea() == targetPlot->GetArea()) {
                    if (cityPlot->GetRegion() == targetPlot->GetRegion()) {
                        if (m_operation->MaxDistInRegion >= 0 && dist > m_operation->MaxDistInRegion)
                            continue;
                    } else if (m_operation->MaxDistInArea >= 0 && dist > m_operation->MaxDistInArea) {
                        continue;
                    }
                } else if (m_operation->MaxDistInWorld >= 0 && dist > m_operation->MaxDistInWorld) {
                    continue;
                }
            }

            int combat;
            if (m_combatStrength >= 0) {
                combat = m_combatStrength;
            } else {
                GameCore::AI::CivKnowledge::ArmyInfo armyInfo;
                combat = knowledge.GetArmyAt(m_owner->GetID(), originLocation, 10, armyInfo, 0, 2, false);
            }

            const int enemy = m_enemy ? std::max(m_enemy->GetStats().GetMaxMeleeStrengthTrained(), 1) : 1;
            const int own = std::max(m_owner->GetStats().GetMaxMeleeStrengthTrained(), 1);
            const int baseUnitStrength = std::min(enemy, own);
            const int advantage = static_cast<int>(static_cast<unsigned>(combat) - static_cast<unsigned>(opponentStrength));
            const float base = std::min(
                (static_cast<float>(advantage) / static_cast<float>(baseUnitStrength) + 1.0f) * 0.5f, 0.9f);
            const int deficit = std::max(0, static_cast<int>(static_cast<unsigned>(opponentStrength) - static_cast<unsigned>(combat)));
            const int delay = static_cast<int>(static_cast<unsigned>(deficit) +
                static_cast<unsigned>(static_cast<int>(static_cast<float>(dist) * TIME_DISCOUNT)));
            float odds = std::pow(0.97f, static_cast<float>(delay)) * base;

            if (m_enemy) {
                if (enemy > own)
                    odds = std::min(odds, static_cast<float>(enemy - own) * -0.75f / 25.0f + 1.0f);
                else
                    odds = std::max(odds, std::min(1.0f, static_cast<float>(own - enemy) * 0.75f / 25.0f));
            }

            if ((m_operation->MinOddsOfSuccess <= 0.0f || odds > m_operation->MinOddsOfSuccess) &&
                (!m_target.IsValid() ||
                 targetValue * GameCore::FixedPoint{odds} >= m_presentValue * GameCore::FixedPoint{m_successRate})) {
                m_isValid = true;
                m_successRate = odds;
                m_target = targetLocation;
                m_rally = originLocation;
                m_presentValue = targetValue;
            }

            if (m_searchPoint.IsValid())
                break;
        }

        if (m_operation->TargetType == GameCore::AI::TARGET_SCRIPT_SUPPLIED) {
            m_successRate = 1.0f;
            m_target = targetLocation;
            m_rally = targetLocation;
            m_presentValue = targetValue;
            m_isValid = m_target.IsValid();
        }
    }
}

// Linux XP2 RVA 0x2170530
bool OperationEvaluator::GetNextPotentialTarget(int & i, GameCore::PlotCoord & location,
                                                 int & strength, GameCore::FixedPoint & targetValue) const {
    targetValue = 0;
    const float TARGET_STRENGTH_RATE = 30.0f;
    const GameCore::AI::Targets & targets = m_owner->GetTargets();
    const GameCore::AI::CivKnowledge & knowledge = targets.GetKnowledgeBase();
    bool hasTarget = false;
    const GameCore::AI::Operation::Operation * operationBackup = m_operationBackupId == UINT32_MAX
        ? nullptr : m_owner->GetMilitaryAI().GetOperation(m_operationBackupId);
    while (!hasTarget) {
        float targetStrength = 0.0f;
        bool getEnemyStrength = !m_enemy ||
            m_enemy->GetStats().GetMaxMeleeStrengthTrained() + static_cast<int>(TARGET_STRENGTH_RATE) <
            m_owner->GetStats().GetMaxMeleeStrengthTrained();

        if (m_operation->TargetType == GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT ||
            m_operation->TargetType == GameCore::AI::TARGET_ENEMY_PASSIVE_DISTRICT) {
            if (!m_enemy || i >= static_cast<int>(knowledge.NumKnownCities()))
                return false;
            const auto * city = &knowledge.GetKnownCity(static_cast<uint>(i));
            while (i++ < static_cast<int>(knowledge.NumKnownCities())) {
                if (city->OwnedBy(m_enemy->GetID()) && city->GetLocation().IsValid()) {
                    if (!m_operation->TargetParameter && city->GetNumDefenses() > city->GetNumDefensiveDistricts())
                        continue;
                    if (operationBackup && city->GetLocation() == operationBackup->GetTargetPoint())
                        continue;
                    if (m_owner->GetMilitaryAI().IsActivelyTargeting(city->GetLocation()))
                        continue;

                    bool hasPath = false;
                    for (const auto & ownCity : m_owner->GetCities()) {
                        if (ownCity.GetCityBuildAI().GetTrade().HasTradePathTo(city->GetId())) {
                            hasPath = true;
                            break;
                        }
                    }
                    if (!hasPath) continue;
                    location = city->GetLocation();
                    if (!m_operation->MustHaveNukes ||
                        !GameCore::Game::Fallout::Manager::Get().HasFallout(location)) {
                        targetValue = GameCore::AI::ValueManager::CityCaptureValue(
                            city->GetId(), m_owner->GetGrandStrategicAI().GetPlayerDiscount(),
                            *m_owner, m_operation->MustHaveNukes, true);
                    }
                    break;
                }
                if (i >= static_cast<int>(knowledge.NumKnownCities())) return false;
                city = &knowledge.GetKnownCity(static_cast<uint>(i));
            }
        } else if (m_operation->TargetType == GameCore::AI::TARGET_ALLY_SUPPORT) {
            if (!m_enemy || i >= static_cast<int>(knowledge.NumKnownCities()))
                return false;

            const auto * city = &knowledge.GetKnownCity(static_cast<uint>(i));
            const int ALLY_SEARCH_RADIUS = 5;
            const int DEFAULT_ALLY_VALUE = 100;
            GameCore::AI::CivKnowledge::ArmyInfo enemyInfo;
            while (i++ < static_cast<int>(knowledge.NumKnownCities())) {
                if (city->OwnedBy(m_enemy->GetID()) && m_owner->GetDiplomacy().HasAllied(m_enemy->GetID())) {
                    for (const auto & aliveMajor : GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
                        if (m_owner->GetDiplomacy().IsAtWarWith(aliveMajor))
                            targetStrength += static_cast<float>(knowledge.GetArmyAt(
                                aliveMajor, city->GetLocation(), ALLY_SEARCH_RADIUS, enemyInfo, 0, 2, false));
                    }
                    if (targetStrength > 0.0f) {
                        targetValue = DEFAULT_ALLY_VALUE;
                        location = city->GetLocation();
                        break;
                    }
                } else if (m_owner->GetDiplomacy().IsAtWarWith(city->GetOwner())) {
                    targetStrength += static_cast<float>(knowledge.GetArmyAt(
                        m_enemy->GetID(), city->GetLocation(), ALLY_SEARCH_RADIUS, enemyInfo, 0, 2, false));
                    if (targetStrength > 0.0f) {
                        targetValue = DEFAULT_ALLY_VALUE;
                        location = city->GetLocation();
                        break;
                    }
                }
            }
            getEnemyStrength = false;
        } else if (m_operation->TargetType == GameCore::AI::TARGET_MY_CITY) {
            if (m_enemy || i >= static_cast<int>(knowledge.NumKnownCities())) return false;
            const auto * city = &knowledge.GetKnownCity(static_cast<uint>(i));
            while (i++ < static_cast<int>(knowledge.NumKnownCities())) {
                if (city->OwnedBy(m_owner->GetID())) {
                    const auto * cityInstance = GameCore::City::CManager::GetCity(city->GetId());
                    if (!cityInstance || (m_operation->TargetParameter > 0 && !cityInstance->GetCityBuildAI().IsUnderThreat()))
                        continue;
                    targetStrength = static_cast<float>(city->GetDefense(false));
                    if (city->GetNumDefenses() >= 2)
                        targetStrength *= 1.5f;
                    if (city->GetNumDefensiveDistricts() >= 2)
                        targetStrength *= 1.5f;
                    if (m_operation->MaxTargetStrength >= 0 &&
                        targetStrength > static_cast<float>(m_operation->MaxTargetStrength))
                        continue;
                    location = city->GetLocation();
                    break;
                }
                if (i >= static_cast<int>(knowledge.NumKnownCities())) return false;
                city = &knowledge.GetKnownCity(static_cast<uint>(i));
            }
        } else if (m_operation->TargetType == GameCore::AI::TARGET_SETTLE_LOCATION) {
            GameCore::PlotCoord backup = operationBackup ? operationBackup->GetTargetPoint() : GameCore::PlotCoord{};
            if (i++)
                return false;
            targetValue = m_owner->GetGrandStrategicAI().GetBestSettleLocation(location, backup);
            if (targetValue <= GameCore::FixedPoint{0})
                return false;
        } else if (m_operation->TargetType == GameCore::AI::TARGET_BARBARIAN_CAMP) {
            const auto & camps = knowledge.GetKnownBarbCamps();
            if (i >= static_cast<int>(camps.size()))
                return false;
            if (!m_owner->IsBarbarian() && m_enemy && !m_enemy->IsBarbarian())
                return false;

            const GameCore::AI::BarbarianKnowledge & camp = camps[i++];
            targetStrength = 6.0f;
            if (!m_owner->IsBarbarian() && !m_enemy) {
                GameCore::AI::CivKnowledge::ArmyInfo enemyInfo;
                for (GameCore::PlayerTypes barbarian : GameCore::Player::Manager::GetInstance().GetAliveBarbarianIDs())
                    targetStrength += static_cast<float>(knowledge.GetArmyAt(
                        barbarian, camp.GetLocation(), 3, enemyInfo, 0, 2, false));
            }
            location = camp.GetLocation();
            targetValue = static_cast<int>(camps.size() * 50u);
        } else if (m_operation->TargetType == GameCore::AI::TARGET_NAVAL_SUPERIORITY) {
            if (i++)
                return false;
            const GameCore::Map::Instance * map = GameCore::Context::Globals::GetMap();
            int biggestCitySize = 0;
            for (const GameCore::City::Instance & city : m_owner->GetCities()) {
                if (city.GetPopulation() <= biggestCitySize || !city.CanBuildUnitsOfDomain(static_cast<GameCore::DomainTypes>(0)))
                    continue;
                GameCore::PlotCoord nearestSeaLocation;
                const GameCore::Map::Plot::Instance * cityPlot = city.GetPlot();
                map->IterateNeighbors(cityPlot, 4, [&](const GameCore::Map::Plot::Instance * plot) {
                    if (!nearestSeaLocation.IsValid() && plot->IsWater() && !plot->IsLake())
                        nearestSeaLocation = plot->GetLocation();
                });
                if (!nearestSeaLocation.IsValid())
                    continue;
                biggestCitySize = city.GetPopulation();
                location = nearestSeaLocation;
            }
            if (location.IsValid()) {
                for (const auto & major : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
                    targetStrength = std::max(targetStrength,
                        static_cast<float>(major->GetStats().GetMaxMeleeStrengthTrained()));
                }
                targetValue = 100;
            }
        } else if (m_operation->TargetType == GameCore::AI::TARGET_DISASTER_CAPABLE) {
            if (m_enemy && (m_enemy->IsBarbarian() || m_enemy->IsFreeCities()))
                return false;

            ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> possibleDisasterLocations;
            if (m_enemy) {
                GameCore::Game::RandomEvents::Get().GetLocationsForPossibleTriggerableEvents(
                    m_owner->GetID(), possibleDisasterLocations, m_enemy ? m_enemy->GetID() : m_owner->GetID());
            } else {
                GameCore::Map::Feature::Manager::Get().GetEruptionSusceptibleTiles(
                    m_owner->GetID(), possibleDisasterLocations);
            }
            if (i >= static_cast<int>(possibleDisasterLocations.size()))
                return false;
            const GameCore::Map::Plot::Instance * plot = GameCore::Context::Globals::GetMap()->GetPlot(
                possibleDisasterLocations[i++]);
            location = plot->GetLocation();
            targetValue = 1000;
        } else if (m_operation->TargetType == GameCore::AI::TARGET_SCRIPT_SUPPLIED) {
            if (i++)
                return false;

            const auto & scriptHook = m_operation->TargetLuaScript;
            GameCore::PlotCoord plotIndex;
            Data::TypedVariantMap targetInfo(&ms_kVariantManager);
            GameCore::Lua::Args::Handle args;
            GameCore::Interfaces::IScriptSystem1 * scriptSystem = GameCore::Context::Globals::GetScriptSystem();
            if (GameCore::Lua::Utility::CallProcessor(scriptSystem, scriptHook.c_str(),
                                                      args.get(), targetInfo)) {
                if (const Data::TypedVariant * x = targetInfo.FindVariant(0x1d5666bbu)) {
                    location.x = static_cast<int>(*x);
                    location.y = static_cast<int>(targetInfo.GetVariant(0x6a51562du));
                    (void)static_cast<int>(targetInfo.GetVariant(0x7301dd9eu));
                }
            }
        }

        strength = static_cast<int>(targetStrength);
        if (m_enemy && getEnemyStrength) {
            GameCore::AI::CivKnowledge::ArmyInfo enemyInfo;
            strength += knowledge.GetArmyAt(m_enemy->GetID(), location, 3, enemyInfo, 0, 2, false);
            if (m_operation->MaxTargetDefense >= 0 && strength > m_operation->MaxTargetDefense)
                continue;
        }
        hasTarget = true;
    }
    return location.IsValid() || m_operation->TargetType == GameCore::AI::TARGET_SCRIPT_SUPPLIED;
}

} // namespace GameCore::AI::Operation

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x216fee0
void OperationEvaluator::Initialize(const GameCore::AI::Operation::OperationDef & op, GameCore::PlayerTypes enemy) {
    m_operation = &op;
    m_enemy = Player::Manager::GetInstance().GetValidPlayer(enemy);
    m_isValid = false;
    m_operationBackupId = UINT32_MAX;
}

// Linux XP2 RVA 0x216ff20
void OperationEvaluator::SetBackupTargetSearch(const GameCore::PlotCoord & searchFrom, int searchStrength, GameCore::AI::Operation::Operation * op) {
    m_searchPoint = searchFrom;
    m_combatStrength = searchStrength;
    m_operationBackupId = op->GetControlId();
}

// Linux XP2 RVA 0x2171420
GameCore::PlayerTypes OperationEvaluator::GetEnemy() const {
    return m_enemy ? m_enemy->GetID() : PlayerTypes::NO_PLAYER;
}

} // namespace GameCore::AI::Operation

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"

namespace GameCore::AI::Operation {
OperationEvaluator::~OperationEvaluator() = default;
}
