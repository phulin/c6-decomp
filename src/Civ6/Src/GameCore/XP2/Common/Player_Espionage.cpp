#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CapturedSpy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Reconstruction/src/GameCore/InvalidID.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/OffMapSpy.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CityWithSources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/MissionHistoryRecord.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperation.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperation.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/BarbarianKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BlackboardData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BlackboardVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledgeOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotEvaluation.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/CollectionIndexData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/CombatOrders.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAiAnalyzers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DiplomaticEvaluators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/EspionageCityAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/GameEffectAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/GameRequirementAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiUnitEfficiency.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicRegions.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTargetPoint.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationEnemyPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeam.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeamMovement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeamIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionBestOption.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/TacticalUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetListAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechTreeAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/City.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/TradeItem.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.parts/TriggeredTreeInfo.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/WarKnowledgeOpponent.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceOwner.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Discussion.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/Resolution.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstanceProposal.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceState.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/NotificationData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GrievanceParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BuyPlotRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EconomicParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTrade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BombardParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BarbarianCampParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/DistrictPopulationParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TreasuryParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersGoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/RiverDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersStrategy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CombatParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CostEscalation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/OuterDefenseCooldown.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/PossibleEvent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Volcano.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/InstanceDistrictValue.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/OneOffID.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/ScratchPointers.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/IncursionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourceSource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourceSourceSummary.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/TreasuryUnitMaintenance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/ManagerAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.parts/PlayerNotifications.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/EnvironmentalResistance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/ConductRaid.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/WallAttack.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/WMDBlastResistance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/DamageReduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/ForceRetreat.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageOperationEnd.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageEscape.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageEscaping.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageOperation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.inl"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceType.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceCoordinates.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/GreatPersonAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BarbarianTribeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BuildCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/IgnoreRivers.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.parts/DynamicModifierArchive.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/AiTarget.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/ArmyKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/BarbarianKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.parts/DataEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/BeliefAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/BeliefAnalysisJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityBuild.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityEvaluationJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CityPlanner.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotReservationInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CitySettleSiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/CitySiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityTradeInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DealItemEval.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/EspionageCityAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/ExplorationInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/GreatWorkCollectionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/MilitaryDefense.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.parts/Move.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeam.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/TeamDefinition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/TeamRequirement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/PlayerKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/PolicyAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/PolicyAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/Religious.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/RockBandAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/RockBandAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/TacticalUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/Targets.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechTreeAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/CityTradeConnection.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/TriggeredTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitEfficiencyInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitProduction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.parts/VictoryStrategy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/WarKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/CampLocation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/CampLocationEvaluation.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/UniqueUnitClaimData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.parts/Entry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.parts/EntryStatus.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Manager.parts/MovementNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CityIdentityPressure.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/CityReligiousPressure.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.inl"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/GreatWorkBuilding.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.parts/ScoringLineItem.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.parts/TurnPhase.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/ItemCreator.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PendingDeal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerDeals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerWorkingDeals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/WorkingDeal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.parts/PendingAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/EmergencySignal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/ArchaeologicalRecord.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/PlayerAllowances.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/CivicNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Storm.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelations.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/PlayerIndustry.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/ResourceMonopolySummary.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.parts/Occurrence.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/RegistrationEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.parts/ParkData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.parts/SecretSociety.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/TechNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/Techs.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/TempArchaeologicalRecord.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/TempVectorRecord.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/InternedString.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Eruption.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Ice.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/CircumCircleFuncPtr.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/ContinentMarking.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/RegionCell.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/IRiverDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/SparseComponentIDGridEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.parts/StartPosInfo.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/NationalParkID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/PackedCoord.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/ResultNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/WorkingNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/WorkingNodeCacheData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomaticModifierTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictAndBuildingsCreateUnitWithAbilityByClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/GreatPeoplePoints.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.parts/HeroClaimData.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.parts/Heroes.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/MessageData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/NotificationID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/YieldChangePerEarnedGreatPersonClassOnResourceType.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/StormID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Edge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Vertex.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/AttackRangeModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.parts/Command.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.parts/Request.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthReligionModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/InitializationParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.parts/MovementNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Node.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/PreOperationState.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.parts/ArgumentDefinition.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentFunction.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.parts/IRequirementFactory.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.parts/DynamicModifierComparator.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.parts/TypeInfoArgument.auto.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/InitializationParameters.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyListeningPost.h"
#include <algorithm>
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CounterSpyYieldAward.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/TargetCitySpyYieldPercent.auto.inl"

namespace Serialization {

static const int CurrentVersion = 17;

// Linux XP2 RVA 0x2aefe20
OStream& operator<<(OStream& stream, const GameCore::Player::CapturedSpy& value) {
    stream << CurrentVersion;
    stream << value.m_eOwningPlayer;
    stream << value.m_eUnitTypeHash;
    stream << value.m_iNameIndex;
    stream << value.m_iLevel;
    stream << value.m_ePromotion;
    stream << value.m_ePromotions;
    return stream;
}

// Linux XP2 RVA 0x2aefe90
IStream& operator>>(IStream& stream, GameCore::Player::CapturedSpy& value) {
    int version;
    stream >> version;
    stream >> value.m_eOwningPlayer;
    ReadVersioned(stream, value.m_eUnitTypeHash, version, 7, 0);
    stream >> value.m_iNameIndex;
    ReadVersioned(stream, value.m_iLevel, version, 7, 1);
    ReadVersioned(stream, value.m_ePromotion, version, 7, static_cast<GameCore::UnitPromotionTypes>(-1));
    ReadVersioned(stream, value.m_ePromotions, version, 8, value.m_ePromotions);
    return stream;
}

// Linux XP2 RVA 0x2aeff70
OStream& operator<<(OStream& stream, const GameCore::Player::OffMapSpy& value) {
    stream << CurrentVersion;
    stream << value.m_eUnitTypeHash;
    stream << value.m_iNameIndex;
    stream << value.m_iLevel;
    stream << value.m_iExperiencePoints;
    stream << value.m_iReturnTurn;
    stream << value.m_kReturnLocation;
    stream << value.m_eReturnCityOwner;
    stream << value.m_aiController;
    stream << value.m_ePromotions;
    stream << value.m_iOldUnitID;
    return stream;
}

// Linux XP2 RVA 0x2af0010
IStream& operator>>(IStream& stream, GameCore::Player::OffMapSpy& value) {
    int version;
    stream >> version;
    stream >> value.m_eUnitTypeHash;
    stream >> value.m_iNameIndex;
    stream >> value.m_iLevel;
    ReadVersioned(stream, value.m_iExperiencePoints, version, 12, 0);
    if (version <= 12) {
        GameCore::UnitPromotionTypes discarded;
        stream >> discarded;
    }
    stream >> value.m_iReturnTurn;
    stream >> value.m_kReturnLocation;
    ReadVersioned(stream, value.m_eReturnCityOwner, version, 13, static_cast<GameCore::PlayerTypes>(-1));
    ReadVersioned(stream, value.m_aiController, version, 5, GameCore::INVALID_ID);
    ReadVersioned(stream, value.m_ePromotions, version, 8, value.m_ePromotions);
    ReadVersioned(stream, value.m_iOldUnitID, version, 14, GameCore::INVALID_ID);
    return stream;
}

// Linux XP2 RVA 0x2af0150
OStream& operator<<(OStream& stream, const GameCore::Player::CityWithSources& value) {
    stream << CurrentVersion;
    stream << value.m_ePlayer;
    stream << value.m_uiID;
    stream << value.m_iExpireTurn;
    return stream;
}

// Linux XP2 RVA 0x2af01a0
IStream& operator>>(IStream& stream, GameCore::Player::CityWithSources& value) {
    int version;
    stream >> version;
    stream >> value.m_ePlayer;
    stream >> value.m_uiID;
    stream >> value.m_iExpireTurn;
    return stream;
}

// Linux XP2 RVA 0x2af03a0
OStream& operator<<(OStream& stream, const GameCore::Player::CounterSpyYieldAward& value) {
    stream << CurrentVersion;
    stream << value.m_eYieldType;
    stream << value.m_iAmount;
    stream << value.m_iPerXLevel;
    return stream;
}

// Linux XP2 RVA 0x2af03f0
IStream& operator>>(IStream& stream, GameCore::Player::CounterSpyYieldAward& value) {
    int version;
    stream >> version;
    stream >> value.m_eYieldType;
    stream >> value.m_iAmount;
    stream >> value.m_iPerXLevel;
    return stream;
}

// Linux XP2 RVA 0x2af0440
OStream& operator<<(OStream& stream, const GameCore::Player::TargetCitySpyYieldPercent& value) {
    stream << CurrentVersion;
    stream << value.m_eYieldType;
    stream << value.m_iPercent;
    return stream;
}

// Linux XP2 RVA 0x2af0480
IStream& operator>>(IStream& stream, GameCore::Player::TargetCitySpyYieldPercent& value) {
    int version;
    stream >> version;
    stream >> value.m_eYieldType;
    stream >> value.m_iPercent;
    return stream;
}

// Linux XP2 RVA 0x2af04c0
OStream& operator<<(OStream& stream, const GameCore::Player::Espionage& value) {
    stream << CurrentVersion;
    stream << value.m_iSpyCapacity;
    stream << value.m_CapturedSpies;
    stream << value.m_OffMapSpies;
    stream << value.m_CitiesWithSources;
    stream << value.m_iGlobalOffenseBonus;
    stream << value.m_iGlobalDefenseBonus;
    stream << value.m_iExtraStealTechBoosts;
    stream << value.m_MissionHistories;
    stream << value.m_aCounterSpyYieldAward;
    stream << value.m_aTargetCitySpyYieldPercent;
    return stream;
}

// Linux XP2 RVA 0x2af0580
IStream& operator>>(IStream& stream, GameCore::Player::Espionage& value) {
    int version;
    stream >> version;
    stream >> value.m_iSpyCapacity;
    stream >> value.m_CapturedSpies;
    ReadVersioned(stream, value.m_OffMapSpies, version, 3, value.m_OffMapSpies);
    ReadVersioned(stream, value.m_CitiesWithSources, version, 4, value.m_CitiesWithSources);
    ReadVersioned(stream, value.m_iGlobalOffenseBonus, version, 2, 0);
    ReadVersioned(stream, value.m_iGlobalDefenseBonus, version, 2, 0);
    ReadVersioned(stream, value.m_iExtraStealTechBoosts, version, 6, 0);
    ReadVersioned(stream, value.m_MissionHistories, version, 10, value.m_MissionHistories);
    ReadVersioned(stream, value.m_aCounterSpyYieldAward, version, 16, value.m_aCounterSpyYieldAward);
    ReadVersioned(stream, value.m_aTargetCitySpyYieldPercent, version, 17, value.m_aTargetCitySpyYieldPercent);
    return stream;
}

// Linux XP2 RVA 0x2af01f0
OStream& operator<<(OStream& stream, const GameCore::Player::MissionHistoryRecord& value) {
    stream << CurrentVersion;
    stream << value.m_iNameIndex;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eOperation), GameCore::Definitions::GetUnitOperationDefinitions());
    stream << value.m_uiTargetCityID;
    stream << value.m_eTargetPlayer;
    stream << value.m_iTargetPlotIndex;
    stream << value.m_iCompletionTurn;
    EnumToStream(stream, value.m_eInitialResult);
    EnumToStream(stream, value.m_eEscapeResult);
    stream << value.m_iLevelAfterMission;
    stream << value.m_iLootInfo;
    return stream;
}

// Linux XP2 RVA 0x2af02a0
IStream& operator>>(IStream& stream, GameCore::Player::MissionHistoryRecord& value) {
    int version;
    stream >> version;
    stream >> value.m_iNameIndex;
    value.m_eOperation = static_cast<GameCore::UnitOperationTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetUnitOperationDefinitions(), version, 9, -1));
    stream >> value.m_uiTargetCityID;
    stream >> value.m_eTargetPlayer;
    ReadVersioned(stream, value.m_iTargetPlotIndex, version, 15, -1);
    stream >> value.m_iCompletionTurn;
    EnumFromStream(stream, value.m_eInitialResult);
    EnumFromStream(stream, value.m_eEscapeResult);
    stream >> value.m_iLevelAfterMission;
    ReadVersioned(stream, value.m_iLootInfo, version, 11, -1);
    return stream;
}

} // namespace Serialization

namespace GameCore::Player {

// Linux XP2 RVA 0x2af1f30
void Espionage::ChangeSpyCapacity(int iDelta) {
    if (m_pPlayer->IsMajor()) {
        m_iSpyCapacity += iDelta;
    } else {
        m_iSpyCapacity = 0;
    }
}

// Linux XP2 RVA 0x2af0700
Espionage::Espionage()
    : m_syncArchive(*this, AutoVariableString("PlayerEspionage"), AutoVariable::GetSyncManager()),
      m_pPlayer(),
      m_iGlobalOffenseBonus(AutoVariableString("m_iGlobalOffenseBonus"), m_syncArchive),
      m_iGlobalDefenseBonus(AutoVariableString("m_iGlobalDefenseBonus"), m_syncArchive),
      m_iExtraStealTechBoosts(AutoVariableString("m_iExtraStealTechBoosts"), m_syncArchive),
      m_iSpyCapacity(AutoVariableString("m_iSpyCapacity"), m_syncArchive),
      m_CapturedSpies(AutoVariableString("m_CapturedSpies"), m_syncArchive),
      m_OffMapSpies(AutoVariableString("m_OffMapSpies"), m_syncArchive),
      m_CitiesWithSources(AutoVariableString("m_CitiesWithSources"), m_syncArchive),
      m_MissionHistories(AutoVariableString("m_MissionHistories"), m_syncArchive),
      m_aCounterSpyYieldAward(AutoVariableString("m_aCounterSpyYieldAward"), m_syncArchive),
      m_aTargetCitySpyYieldPercent(AutoVariableString("m_aTargetCitySpyYieldPercent"), m_syncArchive) {
    Reset();
}

// Linux XP2 RVA 0x2af0d00
void Espionage::Reset() {
    m_iSpyCapacity = 0;
    m_iGlobalOffenseBonus = 0;
    m_iGlobalDefenseBonus = 0;
    m_iExtraStealTechBoosts = 0;
    m_CapturedSpies.edit().clear();
    m_OffMapSpies.edit().clear();
    m_CitiesWithSources.edit().clear();
    m_MissionHistories.edit().clear();
    m_aCounterSpyYieldAward.edit().clear();
    m_aTargetCitySpyYieldPercent.edit().clear();
}

// Linux XP2 RVA 0x2af0f20
GameCore::Player::Espionage & Espionage::operator=(const GameCore::Player::Espionage & rhs) {
    CopyAssignment(m_iSpyCapacity, rhs.m_iSpyCapacity.get());
    CopyAssignment(m_CapturedSpies, rhs.m_CapturedSpies.get());
    CopyAssignment(m_OffMapSpies, rhs.m_OffMapSpies.get());
    CopyAssignment(m_CitiesWithSources, rhs.m_CitiesWithSources.get());
    CopyAssignment(m_MissionHistories, rhs.m_MissionHistories.get());
    CopyAssignment(m_aCounterSpyYieldAward, rhs.m_aCounterSpyYieldAward.get());
    CopyAssignment(m_aTargetCitySpyYieldPercent, rhs.m_aTargetCitySpyYieldPercent.get());
    CopyAssignment(m_iGlobalOffenseBonus, rhs.m_iGlobalOffenseBonus.get());
    CopyAssignment(m_iGlobalDefenseBonus, rhs.m_iGlobalDefenseBonus.get());
    CopyAssignment(m_iExtraStealTechBoosts, rhs.m_iExtraStealTechBoosts.get());
    return *this;
}

// Linux XP2 RVA 0x2af1000
void Espionage::Initialize(GameCore::Player::Instance * pPlayer) {
    m_pPlayer = pPlayer;
    m_cityOccupiedHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnCityOccupied.Subscribe(
        GameCore::Message::Slot(this, &Espionage::OnCityCaptured));
    m_playerDefeatedHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerDestroyed.Subscribe(
        GameCore::Message::Slot(this, &Espionage::OnPlayerDestroyed));
    m_spyDisruptRocketryHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnSpyDisruptRocketry.Subscribe(
        GameCore::Message::Slot(this, &Espionage::OnSpySuccessful));
    m_spyGreatWorkHeistHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnSpyGreatWorkHeist.Subscribe(
        GameCore::Message::Slot(this, &Espionage::OnSpySuccessful));
    m_spyRecruitPartisansHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnSpyRecruitPartisans.Subscribe(
        GameCore::Message::Slot(this, &Espionage::OnSpySuccessful));
    m_spySabotageProductionHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnSpySabotageProduction.Subscribe(
        GameCore::Message::Slot(this, &Espionage::OnSpySuccessful));
    m_spySiphonFundsHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnSpySiphonFunds.Subscribe(
        GameCore::Message::Slot(this, &Espionage::OnSpySuccessful));
    m_spyStealTechBoostHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnSpyStealTechBoost.Subscribe(
        GameCore::Message::Slot(this, &Espionage::OnSpySuccessful));
    m_spyFabricateScandalHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnSpyFabricateScandal.Subscribe(
        GameCore::Message::Slot(this, &Espionage::OnSpySuccessful));
    m_spyFomentUnrestHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnSpyFomentUnrest.Subscribe(
        GameCore::Message::Slot(this, &Espionage::OnSpySuccessful));
    m_spyNeutralizeGovernorHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnSpyNeutralizeGovernor.Subscribe(
        GameCore::Message::Slot(this, &Espionage::OnSpySuccessful));
    m_spyBreachDamHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnSpyBreachDam.Subscribe(
        GameCore::Message::Slot(this, &Espionage::OnSpySuccessful));
    GameCore::Player::ComponentID id(GetPlayer().GetID(), 0,
                                     GameCore::Player::ComponentID::PLAYER_ESPIONAGE);
    m_syncArchive.SetID(id.GetBits());
    Reset();
}

// Linux XP2 RVA 0x2af19f0
void Espionage::Uninitialize() {
    m_cityOccupiedHandle.Unsubscribe();
    m_playerDefeatedHandle.Unsubscribe();
    m_spyDisruptRocketryHandle.Unsubscribe();
    m_spyGreatWorkHeistHandle.Unsubscribe();
    m_spyRecruitPartisansHandle.Unsubscribe();
    m_spySabotageProductionHandle.Unsubscribe();
    m_spySiphonFundsHandle.Unsubscribe();
    m_spyStealTechBoostHandle.Unsubscribe();
    m_spyFabricateScandalHandle.Unsubscribe();
    m_spyFomentUnrestHandle.Unsubscribe();
    m_spyNeutralizeGovernorHandle.Unsubscribe();
    m_spyBreachDamHandle.Unsubscribe();
    m_syncArchive.SetID(0xffffffff);
    m_pPlayer = nullptr;
}

// Linux XP2 RVA 0x2af16b0
void Espionage::OnCityCaptured(GameCore::PlayerTypes, const GameCore::City::Instance * city) {
    if (!m_pPlayer->IsAlive()) return;
    const GameCore::PlayerTypes cityOwner = city->GetOwner();
    if (cityOwner != m_pPlayer->GetID() &&
        !m_pPlayer->GetDiplomacy().HasAllied(city->GetOwner())) return;
    GameCore::Player::Units & units = m_pPlayer->EditUnits();
    for (GameCore::Unit::Instance & unit : units) {
        if (unit.GetPlot() &&
            unit.GetPlot()->GetCityAttributes().GetOwningCity() == city->GetComponentID() &&
            unit.GetDefinition()->IsSpy()) {
            const GameCore::UnitOperationTypes operation = unit.GetEspionage().GetOperation();
            if (operation != static_cast<GameCore::UnitOperationTypes>(-1)) {
                GameCore::Unit::Operations::Manager::Edit().Clear(&unit);
                GameCore::Rules::Espionage::Get().AbortMission(operation, &unit);
            }
        }
    }
}

// Linux XP2 RVA 0x2af1870
void Espionage::OnPlayerDestroyed(GameCore::Player::Instance * destroyedPlayer) {
    const GameCore::PlayerTypes destroyedID = destroyedPlayer->GetID();
    GameCore::Player::CapturedSpyList::iterator newEnd = std::remove_if(
        m_CapturedSpies.edit().begin(), m_CapturedSpies.edit().end(),
        [destroyedID](const GameCore::Player::CapturedSpy & spy) {
            return spy.m_eOwningPlayer == destroyedID;
        });
    m_CapturedSpies.edit().erase(newEnd, m_CapturedSpies.edit().end());
}

// Linux XP2 RVA 0x2af1ad0
void Espionage::DoTurn() {
    TurnStartExpireSources();
    TurnStartReturnSpies();
    CheckNotifications();
}

// Linux XP2 RVA 0x2af1af0
void Espionage::TurnStartExpireSources() {
    if (m_CitiesWithSources.get().size()) {
        auto aTemp = m_CitiesWithSources.edit();
        m_CitiesWithSources.edit().clear();
        for (GameCore::Player::CityWithSources & kCity : aTemp) {
            const int expireTurn = kCity.m_iExpireTurn;
            if (expireTurn > GameCore::Context::Globals::GetGame()->GetCurrentGameTurn())
                m_CitiesWithSources.edit().push_back(kCity);
        }
    }
}

// Linux XP2 RVA 0x2af1bc0
void Espionage::TurnStartReturnSpies() {
    if (!m_OffMapSpies.get().size()) return;
    auto aTemp = m_OffMapSpies.edit();
    m_OffMapSpies.edit().clear();
    for (GameCore::Player::OffMapSpy & kSpy : aTemp) {
        const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCityAt(kSpy.m_kReturnLocation);
        if (kSpy.m_iReturnTurn != -1 &&
            (!pkCity ||
             (kSpy.m_eReturnCityOwner != static_cast<GameCore::PlayerTypes>(-1) &&
              (pkCity->GetOwner() != kSpy.m_eReturnCityOwner ||
               GameCore::Context::Globals::GetPlayer(kSpy.m_eReturnCityOwner)
                   .GetDiplomacy().HasAllied(pkCity->GetOwner()))))) {
            GameCore::City::Instance * pkCapital = m_pPlayer->GetCities().GetCapitalCity();
            if (!pkCapital) continue;
            kSpy.m_kReturnLocation = pkCapital->GetLocation();
            AddReturningSpy(&kSpy);
            Localization::String szSummary;
            {
                const Localization::String summary =
                    Localization::Lookup("LOC_NOTIFICATION_SPY_MISSION_ABORTED_TO_CAPITAL");
                szSummary = summary;
            }
            szSummary << EditPlayer().GetNameManager().GetCitizenNameFromIndex(kSpy.m_iNameIndex);
            Localization::String szMessage;
            {
                const Localization::String message =
                    Localization::Lookup("LOC_NOTIFICATION_SPY_MISSION_ABORTED_MESSAGE");
                szMessage = message;
            }
            GameCore::Reporting::Notification::Send(
                GetPlayer().GetID(), 0xc50ce99b,
                pkCapital->GetLocation(), szMessage, szSummary);
            continue;
        }
        if (!(kSpy.m_iReturnTurn == -1 ||
              kSpy.m_iReturnTurn > GameCore::Context::Globals::GetGame()->GetCurrentGameTurn())) {
            AddReturningSpy(&kSpy);
            continue;
        }
        m_OffMapSpies.edit().push_back(kSpy);
    }
}

// Linux XP2 RVA 0x2af1ec0
void Espionage::CheckNotifications() {
    GameCore::Reporting::Notification::Send(
        GetPlayer().GetID(), 0x23d49db5);
    GameCore::Reporting::Notification::Send(
        GetPlayer().GetID(), 0x652183a2);
}

// Linux XP2 RVA 0x2af1f90
int Espionage::GetSpyingOnLevel(GameCore::PlayerTypes eOpponent) const {
    const auto & definitions = GameCore::Definitions::GetUnitDefinitions();
    for (auto it = GetPlayer().GetUnits().Begin(); it != GetPlayer().GetUnits().End(); ++it) {
        if (it->IsDelayedDeath()) continue;
        if (it->GetType() == static_cast<GameCore::UnitTypes>(-1)) continue;
        if (!definitions.At(static_cast<unsigned int>(it->GetType()))->IsSpy()) continue;
        const GameCore::PlotCoord kLocation = it->GetLocation();
        if (!kLocation.IsValid()) continue;
        if (it->GetPlot()->GetOwner() != eOpponent) continue;
        if (!it->HasPendingOperations()) continue;
        if (it->GetOperationQueue().Front()->eOperation !=
            GameCore::Unit::Operations::SpyListeningPost::GetOperationType()) continue;
        return it->GetExperience().GetLevel();
    }
    return 0;
}

// Linux XP2 RVA 0x2af2160
int Espionage::GetPromotionGlobalOffenseBonus() const {
    const auto & definitions = GameCore::Definitions::GetUnitDefinitions();
    int total = 0;
    for (auto it = GetPlayer().GetUnits().Begin(); it != GetPlayer().GetUnits().End(); ++it) {
        if (it->IsDelayedDeath()) continue;
        if (!definitions.At(static_cast<unsigned int>(it->GetType()))->IsSpy()) continue;
        if (!it->GetPlot()) continue;
        if (it->GetPlot()->GetOwner() != GetPlayer().GetID()) continue;
        total += it->GetEspionage().GetBoostAllSpies();
    }
    return total;
}

// Linux XP2 RVA 0x2af22d0
int Espionage::GetPromotionGlobalDefenseBonus() const {
    const auto & definitions = GameCore::Definitions::GetUnitDefinitions();
    int total = 0;
    for (auto it = GetPlayer().GetUnits().Begin(); it != GetPlayer().GetUnits().End(); ++it) {
        if (it->IsDelayedDeath()) continue;
        if (!definitions.At(static_cast<unsigned int>(it->GetType()))->IsSpy()) continue;
        if (!it->GetPlot()) continue;
        if (it->GetPlot()->GetOwner() != GetPlayer().GetID()) continue;
        total += it->GetEspionage().GetNerfAllEnemySpies();
    }
    return total;
}

// Linux XP2 RVA 0x2af2440
int Espionage::GetSpyNameIndex(GameCore::PlayerTypes eOpponent) const {
    const auto & definitions = GameCore::Definitions::GetUnitDefinitions();
    for (auto it = GetPlayer().GetUnits().Begin(); it != GetPlayer().GetUnits().End(); ++it) {
        if (it->IsDelayedDeath()) continue;
        if (!definitions.At(static_cast<unsigned int>(it->GetType()))->IsSpy()) continue;
        if (!it->GetPlot()) continue;
        if (it->GetPlot()->GetOwner() != eOpponent) continue;
        if (!it->HasPendingOperations()) continue;
        if (it->GetOperationQueue().Front()->eOperation !=
            GameCore::Unit::Operations::SpyListeningPost::GetOperationType()) continue;
        return GetPlayer().GetNameManager().GetIndexFromCitizenName(it->GetName());
    }
    return -1;
}

// Linux XP2 RVA 0x2af25f0
void Espionage::MoveSpyOffMap(GameCore::Unit::Instance * pkSpy, int iReturnTurn,
                              GameCore::PlotCoord kReturnLocation) {
    const auto & definitions = GameCore::Definitions::GetUnitDefinitions();
    GameCore::Player::OffMapSpy spyRecord;
    spyRecord.m_eUnitTypeHash = definitions.At(static_cast<unsigned int>(pkSpy->GetType()))->GetUnitTypeHash();
    spyRecord.m_iNameIndex = GetPlayer().GetNameManager().GetIndexFromCitizenName(pkSpy->GetName());
    spyRecord.m_iLevel = pkSpy->GetExperience().GetLevel();
    spyRecord.m_iExperiencePoints = pkSpy->GetExperience().GetExperiencePoints();
    if (pkSpy->GetExperience().GetPromotions().size())
        spyRecord.m_ePromotions = pkSpy->GetExperience().GetPromotions();
    spyRecord.m_iReturnTurn = iReturnTurn;
    spyRecord.m_kReturnLocation = kReturnLocation;
    if (const GameCore::City::Instance * city = GameCore::City::CManager::GetCityAt(kReturnLocation))
        spyRecord.m_eReturnCityOwner = city->GetOwner();
    spyRecord.m_aiController = pkSpy->GetAiController();
    spyRecord.m_iOldUnitID = pkSpy->GetID();
    m_OffMapSpies.edit().push_back(spyRecord);
    GameCore::Unit::Manager::Edit().Kill(pkSpy, true, static_cast<GameCore::PlayerTypes>(-1));
}

// Linux XP2 RVA 0x2af27b0
GameCore::Unit::Instance * Espionage::AddReturningSpy(GameCore::Player::OffMapSpy * pkSpy) {
    GameCore::Unit::InitializationParameters kParams;
    kParams.m_bDoNotName = true;
    kParams.m_eUnitTypeHash = pkSpy->m_eUnitTypeHash;
    GameCore::Unit::Instance * pkReturningUnit = GameCore::Unit::Manager::Edit().InitUnit(
        &EditPlayer(), pkSpy->m_kReturnLocation, kParams);
    if (reinterpret_cast<std::uintptr_t>(pkReturningUnit) > 0) {
        pkReturningUnit->EditExperience().SetVeteranName(
            EditPlayer().GetNameManager().GetCitizenNameFromIndex(pkSpy->m_iNameIndex));
        const GameCore::IDType iOldUnitID = pkSpy->m_iOldUnitID;
        if (iOldUnitID != static_cast<GameCore::IDType>(-1))
            m_pPlayer->EditUnits().SwapProposedPromotionUnitID(iOldUnitID, pkReturningUnit->GetID());
        pkReturningUnit->EditExperience().SetLevelAndExperience(pkSpy->m_iLevel, pkSpy->m_iExperiencePoints);
        for (auto itr = pkSpy->m_ePromotions.begin(); itr != pkSpy->m_ePromotions.end(); ++itr)
            pkReturningUnit->EditExperience().GrantPromotion(*itr, true);
        GameCore::AI::Control::Manager & controls = m_pPlayer->GetAiControlManager();
        if (controls.Find(pkSpy->m_aiController)) pkReturningUnit->SetAiController(pkSpy->m_aiController);
        GameCore::Context::Globals::GetGame()->GetSignals().OnUnitInitialized.Dispatch(pkReturningUnit, nullptr);
        GameCore::Reporting::Event::Type type(0xb653d624, 0x79f8c073);
        GameCore::Reporting::Event::Send(type, pkReturningUnit->GetComponentID());
        return pkReturningUnit;
    }
    return pkReturningUnit;
}

// Linux XP2 RVA 0x2af29b0
void Espionage::RemoveOffMapSpy(GameCore::Player::OffMapSpy * pkSpy) {
    auto newEnd = std::remove_if(
        m_OffMapSpies.edit().begin(), m_OffMapSpies.edit().end(),
        [pkSpy](const GameCore::Player::OffMapSpy & spy) {
            return spy.m_iNameIndex == pkSpy->m_iNameIndex;
        });
    m_OffMapSpies.edit().erase(newEnd, m_OffMapSpies.edit().end());
}

// Linux XP2 RVA 0x2af2ac0
void Espionage::AddCapturedSpy(GameCore::Unit::Instance * pkSpy) {
    const GameCore::Definition::UnitCollection & units = GameCore::Definitions::GetUnitDefinitions();
    GameCore::Player::CapturedSpy spyRecord;
    spyRecord.m_eOwningPlayer = pkSpy->GetOwner();
    spyRecord.m_eUnitTypeHash = units.At(static_cast<unsigned int>(pkSpy->GetType()))->GetUnitTypeHash();
    spyRecord.m_iNameIndex = GameCore::Context::Globals::GetPlayer(pkSpy->GetOwner())
                                 .GetNameManager().GetIndexFromCitizenName(pkSpy->GetName());
    spyRecord.m_iLevel = pkSpy->GetExperience().GetLevel();
    if (pkSpy->GetExperience().GetPromotions().size())
        spyRecord.m_ePromotions = pkSpy->GetExperience().GetPromotions();
    m_CapturedSpies.edit().push_back(spyRecord);
}

// Linux XP2 RVA 0x2af2c00
void Espionage::RemoveCapturedSpy(GameCore::PlayerTypes eOwner, int iNameIndex) {
    auto aTemp = m_CapturedSpies.edit();
    m_CapturedSpies.edit().clear();
    for (const GameCore::Player::CapturedSpy & spy : aTemp) {
        if (spy.m_eOwningPlayer == eOwner && spy.m_iNameIndex == iNameIndex) continue;
        m_CapturedSpies.edit().push_back(spy);
    }
}

// Linux XP2 RVA 0x2af2cc0
const GameCore::Player::CapturedSpy * Espionage::GetCapturedSpy(GameCore::PlayerTypes eOwner,
                                                                 int iNameIndex) const {
    for (const GameCore::Player::CapturedSpy & spy : m_CapturedSpies.get())
        if (spy.m_eOwningPlayer == eOwner && spy.m_iNameIndex == iNameIndex) return &spy;
    return nullptr;
}

// Linux XP2 RVA 0x2af2d20
void Espionage::ReturnAllCapturedSpies() {
    auto aTemp = m_CapturedSpies.edit();
    m_CapturedSpies.edit().clear();
    for (const GameCore::Player::CapturedSpy & kSpy : aTemp) {
        if (!GameCore::Player::Manager::GetInstance().IsAlive(kSpy.m_eOwningPlayer)) continue;
        GameCore::Player::Instance & kReceivingPlayer =
            GameCore::Player::Manager::GetInstance().GetPlayer(kSpy.m_eOwningPlayer);
        if (!kReceivingPlayer.GetCities().GetCapitalCity()) continue;
        GameCore::Player::OffMapSpy kOffMapSpy;
        kOffMapSpy.m_eUnitTypeHash = kSpy.m_eUnitTypeHash;
        kOffMapSpy.m_ePromotions = kSpy.m_ePromotions;
        kOffMapSpy.m_iLevel = kSpy.m_iLevel;
        kOffMapSpy.m_iNameIndex = kSpy.m_iNameIndex;
        kOffMapSpy.m_kReturnLocation = kReceivingPlayer.GetCities().GetCapitalCity()->GetLocation();
        kOffMapSpy.m_aiController = static_cast<uint>(-1);
        kReceivingPlayer.EditEspionage().AddReturningSpy(&kOffMapSpy);
    }
}

// Linux XP2 RVA 0x2af2ea0
void Espionage::AddCityWithSources(GameCore::Player::CityID kID) {
    const auto & definitions = GameCore::Definitions::GetUnitOperationDefinitions();
    GameCore::Player::CityWithSources source;
    source.m_ePlayer = kID.GetPlayer();
    source.m_uiID = kID.GetID();
    const int turns = definitions.Find(GameCore::Utilities::MakeHash("UNITOPERATION_SPY_GAIN_SOURCES"))->GetTurns();
    const int multiplier = GameCore::Context::Globals::GetParameters()->ESPIONAGE_GAIN_SOURCES_DURATION_MULTIPLIER();
    const int duration = turns * multiplier;
    const int adjusted = GameCore::Rules::Economic::Get().AdjustForGameSpeed(duration);
    source.m_iExpireTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn() + adjusted;
    m_CitiesWithSources.edit().push_back(source);
}

// Linux XP2 RVA 0x2af2f60
bool Espionage::IsCityWithSources(GameCore::Player::CityID kID) const {
    for (const GameCore::Player::CityWithSources & source : m_CitiesWithSources.get())
        if (source.m_ePlayer == kID.GetPlayer() && source.m_uiID == kID.GetID()) return true;
    return false;
}

// Linux XP2 RVA 0x2af2fd0
int Espionage::GetSourceTurnsRemaining(GameCore::City::Instance * pkCity) const {
    if (pkCity) {
        for (const GameCore::Player::CityWithSources & source : m_CitiesWithSources.get()) {
            if (source.m_ePlayer != pkCity->GetOwner() || source.m_uiID != pkCity->GetID()) continue;
            return source.m_iExpireTurn - GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2af3420
bool Espionage::HasEscapingSpy() const {
    const auto & definitions = GameCore::Definitions::GetUnitDefinitions();
    for (auto it = GetPlayer().GetUnits().Begin(); it != GetPlayer().GetUnits().End(); ++it) {
        if (it->IsDelayedDeath()) continue;
        if (!definitions.At(static_cast<unsigned int>(it->GetType()))->IsSpy()) continue;
        if (it->GetEspionage().IsEscapingSpy()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2af3540
bool Espionage::IsTrackingSpy() const {
    const GameCore::Definition::UnitCollection & units = GameCore::Definitions::GetUnitDefinitions();
    for (GameCore::Player::Instance * const & majorCiv :
         GameCore::Player::Manager::GetInstance().EditAliveMajors()) {
        GameCore::Player::Units & kPlayerUnits = majorCiv->EditUnits();
        for (auto it = kPlayerUnits.Begin(); it != kPlayerUnits.End(); ++it) {
            if (it->GetOwner() == GetPlayer().GetID()) continue;
            if (it->IsDelayedDeath()) continue;
            if (!units.At(static_cast<unsigned int>(it->GetType()))->IsSpy()) continue;
            GameCore::PlotCoord kLocation = it->GetLocation();
            if (kLocation.IsValid() && it->GetPlot()->GetOwner() == GetPlayer().GetID() &&
                it->GetEspionage().IsEscapingSpy()) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2af3700
const GameCore::Unit::Instance * Espionage::GetNextEscapingSpy() const {
    const auto & definitions = GameCore::Definitions::GetUnitDefinitions();
    const GameCore::Player::Units & units = GetPlayer().GetUnits();
    for (auto it = units.Begin(); it != units.End(); ++it) {
        if (it->IsDelayedDeath()) continue;
        if (!definitions.At(static_cast<unsigned int>(it->GetType()))->IsSpy()) continue;
        if (it->GetEspionage().IsEscapingSpy()) return &*it;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2af3810
const GameCore::Unit::Instance * Espionage::GetNextPursuedSpy() const {
    const GameCore::Definition::UnitCollection & units = GameCore::Definitions::GetUnitDefinitions();
    for (GameCore::Player::Instance * const & majorCiv :
         GameCore::Player::Manager::GetInstance().EditAliveMajors()) {
        GameCore::Player::Units & kPlayerUnits = majorCiv->EditUnits();
        for (auto it = kPlayerUnits.Begin(); it != kPlayerUnits.End(); ++it) {
            if (it->GetOwner() == GetPlayer().GetID()) continue;
            if (it->IsDelayedDeath()) continue;
            if (!units.At(static_cast<unsigned int>(it->GetType()))->IsSpy()) continue;
            GameCore::PlotCoord kLocation = it->GetLocation();
            if (kLocation.IsValid() && it->GetPlot()->GetOwner() == GetPlayer().GetID() &&
                it->GetEspionage().IsEscapingSpy()) return &*it;
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2af39e0
void Espionage::AddSpyMission(int iNameIndex, GameCore::UnitOperationTypes eOperation,
                              GameCore::PlayerTypes eTarget, int iPlotIndex, uint cityID,
                              GameCore::Rules::EspionageResultTypes eInitialResult,
                              int iNewLevel, int iLootInfo) {
    GameCore::Player::MissionHistoryRecord kRec;
    kRec.m_iNameIndex = iNameIndex;
    kRec.m_eOperation = GameCore::Types::GetIndex(eOperation);
    kRec.m_eTargetPlayer = eTarget;
    kRec.m_iTargetPlotIndex = iPlotIndex;
    kRec.m_uiTargetCityID = cityID;
    kRec.m_eInitialResult = eInitialResult;
    kRec.m_iLevelAfterMission = iNewLevel;
    kRec.m_iLootInfo = iLootInfo;
    kRec.m_iCompletionTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    m_MissionHistories.edit().push_back(kRec);
    if (eInitialResult != static_cast<GameCore::Rules::EspionageResultTypes>(2) &&
        eInitialResult != static_cast<GameCore::Rules::EspionageResultTypes>(4)) {
        GameCore::Reporting::Event::Type type(0x19087a58, 0x81c5bd7e);
        const int index = static_cast<int>(m_MissionHistories.edit().size()) - 1;
        GameCore::Reporting::Event::Send(type, static_cast<int>(GetPlayer().GetID()), index);
    }
}

// Linux XP2 RVA 0x2af3ae0
void Espionage::UpdateWithEscapeResult(int iNameIndex, GameCore::UnitOperationTypes eOperation,
                                       GameCore::PlayerTypes eTarget, uint cityID,
                                       GameCore::Rules::EspionageResultTypes eEscapeResult,
                                       int iNewLevel) {
    int iIndex = static_cast<int>(m_MissionHistories.edit().size()) - 1;
    for (GameCore::Player::MissionHistoryList::reverse_iterator itr = m_MissionHistories.edit().rbegin();
         itr != m_MissionHistories.edit().rend(); ++itr, --iIndex) {
        if (itr->m_iNameIndex != iNameIndex || itr->m_eOperation != eOperation ||
            itr->m_eTargetPlayer != eTarget || itr->m_uiTargetCityID != cityID) continue;
        itr->m_eEscapeResult = eEscapeResult;
        if (iNewLevel > itr->m_iLevelAfterMission) itr->m_iLevelAfterMission = iNewLevel;
        GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x19087a58, 0x81c5bd7e),
                                         static_cast<int>(GetPlayer().GetID()), iIndex);
        return;
    }
}

} // namespace GameCore::Player

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Player {
Espionage::~Espionage() = default;
}

namespace GameCore::Player {

void Espionage::AddCounterSpyYieldAwardPerLevel(GameCore::YieldTypes eYield, int iAmount,
                                                 int iPerXAmount) {
    const CounterSpyYieldAward entry{eYield, iAmount, iPerXAmount};
    m_aCounterSpyYieldAward.edit().push_back(entry);
}

void Espionage::OnSpySuccessful(GameCore::PlayerTypes ePlayer, GameCore::City::Instance * pkCity, bool) {
    if (ePlayer == static_cast<GameCore::PlayerTypes>(-1) || ePlayer != GetPlayer().GetID() || !pkCity) return;
    const auto & yields = m_aTargetCitySpyYieldPercent.get();
    for (const GameCore::Player::TargetCitySpyYieldPercent & entry : yields) {
        const GameCore::FixedPoint base = pkCity->GetYield(entry.m_eYieldType);
        const GameCore::FixedPoint amount =
            base.ScaleByPercentage(GameCore::FixedPoint(entry.m_iPercent), nullptr);
        EditPlayer().GrantYield(entry.m_eYieldType, amount);
    }
}

GameCore::FixedPoint Espionage::GetCounterSpyYieldAwardPerLevel(GameCore::YieldTypes eYield) const {
    const GameCore::YieldTypes yield = GameCore::Types::GetIndex(eYield);
    GameCore::FixedPoint result(0);
    for (auto it = m_aCounterSpyYieldAward.get().begin();
         it != m_aCounterSpyYieldAward.get().end(); ++it) {
        if (it->m_eYieldType != yield || it->m_iPerXLevel <= 0) continue;
        result += GameCore::FixedPoint(it->m_iAmount) / GameCore::FixedPoint(it->m_iPerXLevel);
    }
    return result;
}

void Espionage::ChangeTargetCitySpyYieldPercent(GameCore::YieldTypes eYield, int iPercent) {
    if (eYield == static_cast<GameCore::YieldTypes>(-1)) return;
    const GameCore::YieldTypes yield = GameCore::Types::GetIndex(eYield);
    GameCore::Player::TargetCitySpyYieldPercent * found = eastl::find_if(
        m_aTargetCitySpyYieldPercent.edit().begin(), m_aTargetCitySpyYieldPercent.edit().end(),
        [yield](const GameCore::Player::TargetCitySpyYieldPercent & row) {
            return row.m_eYieldType == yield;
        });
    if (found) {
        if (found != m_aTargetCitySpyYieldPercent.get().end()) {
            found->m_iPercent += iPercent;
            return;
        }
    }
    GameCore::Player::TargetCitySpyYieldPercent k;
    k.m_eYieldType = yield;
    k.m_iPercent = iPercent;
    m_aTargetCitySpyYieldPercent.edit().push_back(k);
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2af3cf0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::CapturedSpy & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/OffMapSpy.auto.inl"

// Linux XP2 RVA 0x2af3d40
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::OffMapSpy & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2af3d90
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::CityWithSources & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2af3de0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::MissionHistoryRecord & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2af3e30
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::CounterSpyYieldAward & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2af3e80
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::TargetCitySpyYieldPercent & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2af3090
void Espionage::RemoveCounterSpyYieldAwardPerLevel(GameCore::YieldTypes eYield, int iAmount,
                                                    int iPerXAmount) {
    const GameCore::YieldTypes yield = GameCore::Types::GetIndex(eYield);
    eastl::vector<GameCore::Player::CounterSpyYieldAward, eastl::allocator> aTemp;
    aTemp = m_aCounterSpyYieldAward.get();
    m_aCounterSpyYieldAward.edit().clear();
    bool removed = false;
    for (auto it = aTemp.begin(); it != aTemp.end(); ++it) {
        if (!removed && (it->m_eYieldType == yield || it->m_iAmount == iAmount ||
                         it->m_iPerXLevel == iPerXAmount)) {
            removed = true;
        } else {
            m_aCounterSpyYieldAward.edit().push_back(*it);
        }
    }
}

// Linux XP2 RVA 0x2af3360
int Espionage::GetTargetCitySpyYieldPercent(GameCore::YieldTypes eYield) const {
    if (eYield == static_cast<GameCore::YieldTypes>(-1)) return 0;
    const GameCore::YieldTypes yield = GameCore::Types::GetIndex(eYield);
    const auto & entries = m_aTargetCitySpyYieldPercent.get();
    auto it = eastl::find_if(
        entries.begin(), entries.end(), [yield](const GameCore::Player::TargetCitySpyYieldPercent & row) {
            return row.m_eYieldType == yield;
        });
    if (!it) return 0;
    if (it == entries.end()) return 0;
    return it->m_iPercent;
}

} // namespace GameCore::Player
