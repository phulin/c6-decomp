#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingReplace.parts/BuildingReplace.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingExclusions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingGrantFortification.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingRegionalRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingReplace.parts/BuildingReplaceAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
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
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingReplace.parts/BuildingReplace.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationTraits.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingCondition.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderCivilizations.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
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
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/OneOffID.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/ScratchPointers.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/OffMapSpy.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/ExpelOptions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/Functions.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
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
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.parts/DynamicModifierArchive.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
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
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.parts/Command.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.parts/Request.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/GreatWorkBuilding.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInitializationParameters.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_InitializationParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingCondition.parts/BuildingCondition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.parts/CivilizationLevel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/Leader.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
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
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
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
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CapturedSpy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CityWithSources.auto.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/GreatPeoplePoints.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.parts/HeroClaimData.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.parts/Heroes.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/MessageData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/MissionHistoryRecord.auto.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Rules_Cities_Shared.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Cities.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Definition_Properties.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/ExpelOptions.auto.inl"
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
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueEntry.inl"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/CommonData.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/MapSettings.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/MetaData.auto.inl"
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
#include "Reconstruction/auto/Platform/Functions.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/City_InitializationParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Lists.h"
#include <algorithm>
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDStreams.inl"

namespace Serialization {

static const int CurrentVersion = 15;

// Linux XP2 RVA 0x2a579d0
OStream& operator<<(OStream& stream, const GameCore::Player::Cities& value) {
    stream << CurrentVersion;
    stream << value.m_kCities;
    stream << value.m_bCitiesFreshWaterHousingBonus;
    stream << value.m_iCityUrbanDefenses;
    stream << value.m_eHomeContinent;
    stream << value.m_aeSettledContinents;
    stream << value.m_uiPeakCities;
    stream << value.m_iExtraStartingPopulationOffHomeContinent;
    stream << value.m_iPopulationAfterConquest;
    stream << value.m_bannedBuildings;
    stream << value.m_bannedDistricts;
    stream << value.m_bannedDistrictBuildings;
    stream << value.m_bannedProjects;
    stream << value.m_buildingBuildOverrides;
    return stream;
}

// Linux XP2 RVA 0x2a57ac0
IStream& operator>>(IStream& stream, GameCore::Player::Cities& value) {
    int iVersion;
    stream >> iVersion;
    stream >> value.m_kCities;
    ReadVersioned(stream, value.m_bCitiesFreshWaterHousingBonus, iVersion, 3, 0);
    ReadVersioned(stream, value.m_iCityUrbanDefenses, iVersion, 6, 0);
    ReadVersioned(stream, value.m_eHomeContinent, iVersion, 4,
                  static_cast<GameCore::ContinentTypes>(-1));
    ReadVersioned(stream, value.m_aeSettledContinents, iVersion, 4,
                  value.m_aeSettledContinents);

    if (iVersion >= 9) {
        stream >> value.m_uiPeakCities;
    } else {
        bool hasEverHadACity = false;
        if (iVersion >= 5) stream >> hasEverHadACity;
        value.m_uiPeakCities = value.m_kCities.Size() ? value.m_kCities.Size() : hasEverHadACity;
    }

    if (iVersion <= 9) {
        bool tempBool;
        ReadVersioned(stream, tempBool, iVersion, 7, false);
    }
    ReadVersioned(stream, value.m_iExtraStartingPopulationOffHomeContinent, iVersion, 8, 0);
    ReadVersioned(stream, value.m_iPopulationAfterConquest, iVersion, 13, 0);
    ReadVersioned(stream, value.m_bannedBuildings, iVersion, 11,
                  value.m_bannedBuildings.edit());
    ReadVersioned(stream, value.m_bannedDistricts, iVersion, 11,
                  value.m_bannedDistricts.edit());
    ReadVersioned(stream, value.m_bannedDistrictBuildings, iVersion, 12,
                  value.m_bannedDistrictBuildings.edit());
    ReadVersioned(stream, value.m_bannedProjects, iVersion, 11,
                  value.m_bannedProjects.edit());

    if (iVersion == 14) {
        ::Types::Vector<GameCore::BuildingTypes,
                        ::Types::LinearAlloc::Default<1, 0>> aBuildingFreePasses;
        stream >> aBuildingFreePasses;
        for (GameCore::BuildingTypes eBuilding : aBuildingFreePasses) {
            const auto* const pkBuilding = GameCore::Definitions::GetBuildingDefinitions().Find(
                static_cast<unsigned int>(eBuilding));
            if (pkBuilding) {
                for (const auto* const pkBuildingToReplace : pkBuilding->GetReplacesCollection()) {
                    if (pkBuildingToReplace) {
                        GameCore::BuildingTypes eBuildingToReplace =
                            static_cast<GameCore::BuildingTypes>(pkBuildingToReplace->GetCollectionIndex());
                        eastl::pair<GameCore::BuildingTypes, GameCore::BuildingTypes> kPair =
                            eastl::make_pair(eBuildingToReplace, eBuilding);
                        value.m_buildingBuildOverrides.edit().push_back(kPair);
                        break;
                    }
                }
            }
        }
    } else if (iVersion >= 15) {
        stream >> value.m_buildingBuildOverrides;
    }

    value.SetCanEverConstruct();
    return stream;
}

} // namespace Serialization

namespace GameCore::Player {

// Linux XP2 RVA 0x2a5a1d0
void Cities::ChangeExtraStartingPopulationOffHomeContinent(int iChange) {
    if (iChange) m_iExtraStartingPopulationOffHomeContinent = static_cast<int>(
        static_cast<uint>(m_iExtraStartingPopulationOffHomeContinent.get()) + iChange);
}

// Linux XP2 RVA 0x2a5a200
void Cities::SetPopulationAfterConquest(int iPercent) {
    if (iPercent) m_iPopulationAfterConquest = iPercent;
}

// Linux XP2 RVA 0x2a5a740
void Cities::SetDistrictBuildingBanned(DistrictTypes eDistrict, bool bBan) {
    if (eDistrict == DistrictTypes(-1)) return;
    if (bBan) {
        m_bannedDistrictBuildings.edit().push_back(eDistrict);
    } else {
        for (auto it = m_bannedDistrictBuildings.edit().begin(); it != m_bannedDistrictBuildings.edit().end(); ++it) {
            if (*it == eDistrict) {
                m_bannedDistrictBuildings.edit().erase(it);
                break;
            }
        }
    }
}

// Linux XP2 RVA 0x2a5b280
void Cities::DoTurnDeactivate() {
    CheckUnhandledCityDecisions();
}

// Linux XP2 RVA 0x2a5af10
bool Cities::HasCityOnContinent(ContinentTypes continent) const {
    return std::find(m_aeSettledContinents.get().begin(), m_aeSettledContinents.get().end(), continent) != m_aeSettledContinents.get().end();
}

// Linux XP2 RVA 0x2a5b570
void Cities::RemoveUnassignedProductionOverflow() {
    for (auto it = m_kCities.Begin(); it != m_kCities.End(); ++it) {
        auto* city = Find(it->GetID());
        if (!city->GetBuildQueue().Front()) city->EditBuildQueue().ClearOverflow();
    }
}

// Linux XP2 RVA 0x2a59a90
const City::Instance * Cities::GetOriginalCapitalCity() const {
    const auto owner = m_pPlayer->GetID();
    for (auto* player : Manager::GetInstance().GetWasEverAlive()) {
        auto& cities = player->GetCities();
        CityList::const_iterator it;
        it = cities.Begin();
        while (it != cities.End()) {
            auto* city = &*it;
            if (city->IsOriginalCapital() && city->GetOriginalOwner() == owner) return city;
            it++;
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a59ba0
City::Instance * Cities::EditOriginalCapitalCity() {
    const auto owner = m_pPlayer->GetID();
    for (auto* player : Manager::GetInstance().GetWasEverAlive()) {
        auto& cities = player->EditCities();
        CityList::iterator it;
        it = cities.Begin();
        while (it != cities.End()) {
            auto* city = &*it;
            if (city->IsOriginalCapital() && city->GetOriginalOwner() == owner) return city;
            it++;
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a59930
City::Instance * Cities::GetCapitalCity() const {
    CityList::const_iterator it;
    it = Begin();
    while (it != End()) {
        auto* city = &*it;
        if (city->IsCapital()) return const_cast<City::Instance*>(city);
        it++;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a599e0
City::Instance * Cities::EditCapitalCity() {
    CityList::iterator it;
    it = Begin();
    while (it != End()) {
        auto* city = &*it;
        if (city->IsCapital()) return city;
        it++;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a5b0e0
int Cities::GetNumOriginalCapitalsCaptured() const {
    int count = 0;
    auto it = m_kCities.begin();
    const auto end = m_kCities.end();
    for (; it != end; ++it) {
        const auto& city = *it;
        if (city.GetOwner() != city.GetOriginalOwner() && city.IsOriginalCapital()) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2a5af60
int Cities::GetNumCapturedCityStates() const {
    int count = 0;
    auto it = m_kCities.begin();
    const auto end = m_kCities.end();
    for (; it != end; ++it) {
        const auto& city = *it;
        if (city.GetOwner() != city.GetOriginalOwner() &&
            !Context::Globals::GetPlayer(city.GetOriginalOwner()).IsMajor() &&
            !Context::Globals::GetPlayer(city.GetOriginalOwner()).IsBarbarian()) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2a5b4b0
int Cities::GetNumBuildings(BuildingTypes eBuilding) const {
    int count = 0;
    CityList::const_iterator it;
    it = Begin();
    while (it != End()) {
        if (it->GetBuildings().HasBuilding(eBuilding)) ++count;
        ++it;
    }
    return count;
}

// Linux XP2 RVA 0x2a5b640
void Cities::DoSetTurnComplete(Events::TurnRequest::RequestSubTypes eRequestType) {
    using Request = Events::TurnRequest::RequestSubTypes;
    if ((eRequestType == Request::UserForced || eRequestType == Request::TurnTimerExpired) && GetPlayer().IsHuman()) {
        RemoveUnassignedProductionOverflow();
    }
}

// Linux XP2 RVA 0x2a5a830
bool Cities::HasSlotForGreatWork(GreatWorkListIndex iIndex) const {
    CityList::const_iterator it;
    it = Begin();
    while (it != End()) {
        if ((*it).GetBuildings().CanAddGreatWork(iIndex, nullptr)) return true;
        it++;
    }
    return false;
}

// Linux XP2 RVA 0x2a5a8f0
void Cities::AddGreatWork(GreatWorkListIndex iIndex) {
    CityList::iterator it;
    it = Begin();
    while (it != End()) {
        auto& city = *it;
        if (city.GetBuildings().CanAddGreatWork(iIndex, nullptr)) {
            city.EditBuildings().AddGreatWork(iIndex);
            return;
        }
        it++;
    }
}

} // namespace GameCore::Player

#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_Destroy.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Initializer.h"
#include "Reconstruction/inc/GameCore/Rules/Cities/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Reconstruction/inc/GameCore/Rules/Placement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Reconstruction/inc/GameCore/Rules/Improvements/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_Math.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2a58540
Cities::Cities(GameCore::Player::Instance * pPlayer)
    : m_syncArchive(*this, "Player::Cities", AutoVariable::GetSyncManager()),
      m_pPlayer(pPlayer),
      m_kCities(),
      m_Initialized(false),
      m_uiPeakCities(0),
      m_bCitiesFreshWaterHousingBonus(false),
      m_iCityUrbanDefenses(0),
      m_kOnGameStateLocked(),
      m_eHomeContinent("m_eHomeContinent", m_syncArchive, GameCore::ContinentTypes(-1), false),
      m_aeSettledContinents("m_aeSettledContinents", m_syncArchive),
      m_buildingBuildMap("m_buildingBuildMap", m_syncArchive),
      m_buildingBuildOverrides("m_buildingBuildOverrides", m_syncArchive),
      m_iExtraStartingPopulationOffHomeContinent(
          "m_iExtraStartingPopulationOffHomeContinent", m_syncArchive, 0, false),
      m_iPopulationAfterConquest("m_iPopulationAfterConquest", m_syncArchive, 0, false),
      m_bannedBuildings("m_bannedBuildings", m_syncArchive),
      m_bannedDistricts("m_bannedDistricts", m_syncArchive),
      m_bannedDistrictBuildings("m_bannedDistrictBuildings", m_syncArchive),
      m_bannedProjects("m_bannedProjects", m_syncArchive) {}

// Linux XP2 RVA 0x2a58a70
void Cities::Reset() {
    m_kCities.Clear();
    m_buildingBuildOverrides.edit().clear();
    SetCanEverConstruct();
    m_bCitiesFreshWaterHousingBonus = false;
    m_iCityUrbanDefenses = 0;
    m_uiPeakCities = 0;
    m_eHomeContinent = GameCore::ContinentTypes(-1);
    m_aeSettledContinents.edit().clear();
    m_iExtraStartingPopulationOffHomeContinent = 0;
    m_iPopulationAfterConquest = 0;
    m_bannedBuildings.edit().clear();
    m_bannedDistricts.edit().clear();
    m_bannedDistrictBuildings.edit().clear();
    m_bannedProjects.edit().clear();
}

// Linux XP2 RVA 0x2a58b80
void Cities::Initialize(GameCore::Player::Instance * pPlayer) {
    m_pPlayer = GameCore::ParentPtr<GameCore::Player::Instance>(pPlayer);
    if (m_pPlayer->IsParticipant()) {
        m_syncArchive.SetID(GameCore::Player::ComponentID(
            GetPlayer().GetID(), 0, GameCore::Player::ComponentID::PLAYER_CITIES).GetBits());
    } else {
        m_syncArchive.SetID(uint(-1));
    }
    Reset();
    m_kOnGameStateLocked = GameCore::Game::GetInstance().GetSignals().OnGameStateLocked.Subscribe(
        GameCore::Message::Slot(this, &Cities::OnGameStateLocked));
    m_Initialized = true;
}

// Linux XP2 RVA 0x2a58ca0
void Cities::OnGameStateLocked(bool bState) {
    auto it = m_kCities.begin();
    const auto end = m_kCities.end();
    for (; it != end; ++it) {
        (*it).OnGameStateLocked(bState);
    }
}

// Linux XP2 RVA 0x2a58d30
void Cities::Uninitialize() {
    m_syncArchive.SetID(uint(-1));
    auto * pGame = GameCore::Context::Globals::GetGame();
    if (pGame) {
        auto & gameSignals = pGame->GetSignals();
        for (auto & city : m_kCities) {
            gameSignals.OnCityDestroyed.Dispatch(&city);
        }
    }
    Reset();
    m_kOnGameStateLocked.Unsubscribe();
    m_Initialized = false;
}

// Linux XP2 RVA 0x2a58e10
GameCore::City::Instance * Cities::Create(
    const GameCore::City::InitializationParameters & kParameters) {
    GameCore::City::Instance * pkCity = nullptr;
    const auto id = m_kCities.Add(&pkCity);
    if (pkCity) {
        m_uiPeakCities = Platform::Max(m_uiPeakCities, m_kCities.Size());
        const GameCore::PlayerTypes eOwner = GetPlayer().GetID();
        pkCity->SetComponentID(eOwner, id);
        pkCity->m_eOriginalOwner = kParameters.m_eOriginalOwner == GameCore::PlayerTypes(-1)
                                       ? eOwner
                                       : kParameters.m_eOriginalOwner;
        pkCity->m_bOriginalCapital = kParameters.m_bOriginalCapital;
        pkCity->Initialize(kParameters);
    }
    return pkCity;
}

// Linux XP2 RVA 0x2a58ef0
GameCore::City::Instance * Cities::Create(
    const GameCore::City::InitializationParameters & kParameters,
    const GameCore::City::Placement::Parameters & kPlacement,
    bool bCopyingCity) {
    auto * pkCity = Create(kParameters);
    if (!pkCity) return nullptr;

    const auto & kPlayer = GameCore::Context::Globals::GetPlayer(pkCity->GetOwner());
    GameCore::LocalizationString szName;
    if (!kParameters.m_szName.c_str()[0]) {
        GameCore::Game::NameManager::Edit().GenerateCityName(
            kPlayer, kParameters.m_bCapital, kPlacement.m_kWhere, szName);
    } else {
        szName = kParameters.m_szName;
        GameCore::Game::NameManager::Edit().MarkCityNamedAsUsed(szName);
    }
    pkCity->SetName(szName.c_str());

    if (GameCore::City::Placement::Set(pkCity, kPlacement.m_kWhere, bCopyingCity) != 1) {
        Destroy(pkCity, true);
        return nullptr;
    }

    GameCore::Game::Instance * pGame = GameCore::Context::Globals::GetGame();
    auto & cityBuiltInstance = pGame->GetSignals().OnCityBuilt;
    cityBuiltInstance.Dispatch(pkCity, bCopyingCity);
    auto cityContinent = pkCity->GetPlot()->GetContinentType();
    if (m_kCities.Size() == 1) m_eHomeContinent = cityContinent;
    if (std::find(m_aeSettledContinents.get().begin(), m_aeSettledContinents.get().end(), cityContinent) ==
        m_aeSettledContinents.get().end()) {
        m_aeSettledContinents.edit().push_back(cityContinent);
        if (!bCopyingCity) {
            GameCore::Game::Instance * pGame = GameCore::Context::Globals::GetGame();
            auto & cityFoundedNewContinentInstance = pGame->GetSignals().OnCityFoundedNewContinent;
            cityFoundedNewContinentInstance.Dispatch(pkCity, cityContinent);
        }
    }
    if (kParameters.m_bCapital && !GetPlayer().IsFreeCities()) {
        pkCity->SetAsCapital(true);
        if (pkCity->IsCapital()) AddPalace(pkCity);
    }
    pkCity->EditCulturalIdentity().DoCityCreated();
    pkCity->EditBuildQueue().CheckProduction();
    return pkCity;
}

// Linux XP2 RVA 0x2a59150
void Cities::AddPalace(GameCore::City::Instance * pCity) {
    const auto & kBuildingDefinitions = GameCore::Definitions::GetBuildingDefinitions();
    auto bldgIt = kBuildingDefinitions.begin();
    for (; bldgIt != kBuildingDefinitions.end(); ++bldgIt) {
        if ((*bldgIt)->IsCapital()) {
            const GameCore::PlotCoord & kPlotCoord = pCity->GetLocation();
            const auto eBuilding = static_cast<GameCore::BuildingTypes>((*bldgIt)->GetCollectionIndex());
            pCity->EditBuildQueue().CreateBuilding(eBuilding, kPlotCoord, 100, false, false);
        }
    }
}

// Linux XP2 RVA 0x2a59720
GameCore::City::Instance * Cities::Create(
    const GameCore::City::InitializationParameters & kParameters, int iX, int iY,
    const GameCore::City::Placement::Parameters * pkPlacement) {
    GameCore::City::Placement::Parameters kPlacementParams;
    if (pkPlacement) kPlacementParams = *pkPlacement;
    kPlacementParams.m_kWhere = GameCore::PlotCoord(iX, iY);
    return Create(kParameters, kPlacementParams, false);
}

// Linux XP2 RVA 0x2a59790
GameCore::City::Instance * Cities::CreateAt(GameCore::IDType listID) {
    return m_kCities.AddAt(listID);
}

// Linux XP2 RVA 0x2a597e0
City::Instance * Cities::Find(IDType id) const {
    return m_kCities.Find(id);
}

// Linux XP2 RVA 0x2a597f0
GameCore::City::Instance * Cities::FindClosest(
    const GameCore::Map::Plot::Instance * pkPlot, bool bCheckOwner,
    GameCore::PlayerTypes eOwningPlayer) const {
    if (bCheckOwner && pkPlot->GetOwner() == eOwningPlayer) {
        const auto cityID = pkPlot->GetCityAttributes().GetOwningCity().GetID();
        if (cityID != uint(-1)) {
            auto * pkCity = Find(cityID);
            if (pkCity) return pkCity;
        }
    }
    const auto & kMap = GameCore::Map::GetInstance();
    const auto kFromLocation = pkPlot->GetLocation();
    GameCore::City::Instance * pkClosestCity = nullptr;
    int iClosestDistance = 0x7fffffff;
    decltype(Begin()) it;
    it = Begin();
    while (it != End()) {
        const auto & kCity = *it;
        const int iDistance = kMap.GetPlotDistance(kFromLocation, kCity.GetLocation());
        if (iDistance < iClosestDistance) {
            iClosestDistance = iDistance;
            pkClosestCity = const_cast<GameCore::City::Instance *>(&kCity);
        }
        it++;
    }
    return pkClosestCity;
}

// Linux XP2 RVA 0x2a59cb0
GameCore::IDType Cities::GetNextCapturedCityID() const {
    decltype(Begin()) it;
    it = Begin();
    while (it != End()) {
        const auto & kCity = *it;
        if (kCity.GetJustConqueredFrom() != GameCore::PlayerTypes(-1)) return kCity.GetID();
        it++;
    }
    return GameCore::IDType(-1);
}

// Linux XP2 RVA 0x2a59d70
GameCore::IDType Cities::GetNextRebelledCityID() const {
    decltype(Begin()) it;
    it = Begin();
    while (it != End()) {
        const auto & kCity = *it;
        if (kCity.GetJustRebelledFrom() != GameCore::PlayerTypes(-1)) return kCity.GetID();
        it++;
    }
    return GameCore::IDType(-1);
}

// Linux XP2 RVA 0x2a59e30
GameCore::IDType Cities::GetFirstRangedAttackCityID() const {
    decltype(Begin()) it;
    for (it = Begin(); it != End(); it++) {
        const auto & kCity = *it;
        if (!kCity.GetDistricts().GetDistrictAt(kCity.GetLocation())) continue;

        const auto & kCityCenter = kCity.GetDistrict();
        GameCore::City::Commands::Request kRequest;
        const Data::TypedVariantMap kParameters;
        if (GameCore::City::Commands::Manager::Get().MakeRequest(
                GameCore::City::Commands::Types::RANGE_ATTACK, kParameters, &kRequest)) {
            if (GameCore::City::Commands::Manager::Edit().CanStart(
                    &kCity, const_cast<GameCore::District::Instance *>(&kCityCenter),
                    kRequest, false, nullptr)) {
                return kCity.GetID();
            }
        }
    }
    return GameCore::IDType(-1);
}

// Linux XP2 RVA 0x2a59fd0
uint Cities::GetAICitiesCaptured(bool neverHuman) const {
    uint aiCitiesCaptured = 0;
    decltype(Begin()) it;
    const auto & kGameConfig = GameCore::Context::Globals::GetContext()->GetConfiguration();
    it = Begin();
    while (it != End()) {
        const auto & kCity = *it;
        if (!kCity.IsDelayedDeath()) {
            const auto originalOwner = kCity.GetOriginalOwner();
            if (originalOwner != GameCore::PlayerTypes(-1) && originalOwner != GetPlayer().GetID()) {
                auto & player = GameCore::Context::Globals::GetPlayer(originalOwner);
                if (player.IsAI() && player.IsMajor()) {
                    if (!neverHuman) {
                        ++aiCitiesCaptured;
                    } else {
                        const char * nickname = kGameConfig.GetPlayerConfiguration(
                            static_cast<uint>(originalOwner)).GetNickName();
                        if (!nickname || !nickname[0]) ++aiCitiesCaptured;
                    }
                }
            }
        }
        it++;
    }
    return aiCitiesCaptured;
}

// Linux XP2 RVA 0x2a5a120
int Cities::CityPopulationAfterConquest(int oldPopulation) const {
    if (m_iPopulationAfterConquest != 0) {
        const int population = oldPopulation * m_iPopulationAfterConquest.get();
        return population >= 200 ? static_cast<uint>(population) / 100 : 1;
    }
    const auto loss = GameCore::Context::Globals::GetParameters()->
                          CITY_POPULATION_LOSS_TO_CONQUEST_PERCENTAGE();
    const int population = static_cast<int>((1.0f - loss) * oldPopulation);
    if (population > 1) return static_cast<int>((1.0f - GameCore::Context::Globals::GetParameters()->
                                                CITY_POPULATION_LOSS_TO_CONQUEST_PERCENTAGE()) *
                            oldPopulation);
    return 1;
}

// Linux XP2 RVA 0x2a5a220
void Cities::SetCityProductionBanned(GameCore::BuildingTypes eBuilding, bool bBan) {
    if (eBuilding == GameCore::BuildingTypes(-1)) return;
    if (bBan) {
        m_bannedBuildings.edit().push_back(eBuilding);
        decltype(Begin()) it;
        it = Begin();
        while (it != End()) {
            auto & kCity = *it;
            bool bQueueChanged = false;
            if (kCity.GetBuildQueue().GetCurrentProductionBuilding() == eBuilding) {
                bQueueChanged = kCity.EditBuildQueue().RemoveBuilding(eBuilding);
            }
            if (bQueueChanged) {
                kCity.EditBuildQueue().CheckActiveProduction();
            }
            it++;
        }
    } else {
        auto itr = m_bannedBuildings.edit().begin();
        for (; itr != m_bannedBuildings.edit().end(); ++itr) {
            if (*itr == eBuilding) {
                m_bannedBuildings.edit().erase(itr);
                break;
            }
        }
    }
}

// Linux XP2 RVA 0x2a5a390
void Cities::SetCityProductionBanned(GameCore::DistrictTypes eDistrict, bool bBan) {
    if (eDistrict == GameCore::DistrictTypes(-1)) return;
    if (bBan) {
        m_bannedDistricts.edit().push_back(eDistrict);
        decltype(Begin()) it;
        it = Begin();
        while (it != End()) {
            auto & kCity = *it;
            if (kCity.GetBuildQueue().GetCurrentProductionDistrict() == eDistrict) {
                kCity.EditBuildQueue().RemoveDistrict(eDistrict);
            }
            it++;
        }
    } else {
        auto itr = m_bannedDistricts.edit().begin();
        for (; itr != m_bannedDistricts.edit().end(); ++itr) {
            if (*itr == eDistrict) {
                m_bannedDistricts.edit().erase(itr);
                break;
            }
        }
    }
}

// Linux XP2 RVA 0x2a5a4f0
void Cities::SetCityProductionBanned(GameCore::ProjectTypes eProject, bool bBan) {
    if (eProject == GameCore::ProjectTypes(-1)) return;
    if (bBan) {
        m_bannedProjects.edit().push_back(eProject);
        decltype(Begin()) it;
        it = Begin();
        while (it != End()) {
            auto & kCity = *it;
            if (kCity.GetBuildQueue().GetCurrentProductionProject() == eProject) {
                kCity.EditBuildQueue().RemoveProject(eProject);
            }
            it++;
        }
    } else {
        auto itr = m_bannedProjects.edit().begin();
        for (; itr != m_bannedProjects.edit().end(); ++itr) {
            if (*itr == eProject) {
                m_bannedProjects.edit().erase(itr);
                break;
            }
        }
    }
}

// Linux XP2 RVA 0x2a57e70
void Cities::SetCanEverConstruct() {
    const GameCore::Definition::BuildingCollection & buildings =
        GameCore::Definitions::GetBuildingDefinitions();
    m_buildingBuildMap.edit().clear();
    m_buildingBuildMap.edit().resize(buildings.GetCount(), GameCore::BuildingTypes(-1));

    const auto & kGameConfig = GameCore::Context::Globals::GetContext()->GetConfiguration();
    GameCore::CivilizationTypes eCivilization = kGameConfig.GetPlayerConfiguration(
        static_cast<uint>(GetPlayer().GetID())).GetCivilizationTypeID();
    const GameCore::Definition::CivilizationCollection & kCivs =
        GameCore::Definitions::GetCivilizationDefinitions();
    const GameCore::Definition::CivilizationReference civ =
        kCivs.Find(static_cast<uint>(eCivilization));
    GameCore::CivilizationLevelTypes eCivilizationLevel = GetPlayer().GetLevel();
    const GameCore::Definition::CivilizationLevelCollection & kCivLevels =
        GameCore::Definitions::GetCivilizationLevelDefinitions();
    const GameCore::Definition::CivilizationLevelReference civLevel =
        kCivLevels.Find(static_cast<uint>(eCivilizationLevel));
    GameCore::LeaderTypes eLeader = kGameConfig.GetPlayerConfiguration(
        static_cast<uint>(GetPlayer().GetID())).GetLeaderTypeID();
    const GameCore::Definition::LeaderCollection & kLeaders =
        GameCore::Definitions::GetLeaderDefinitions();
    const GameCore::Definition::LeaderReference leader =
        kLeaders.Find(static_cast<uint>(eLeader));
    if (civ || leader) {
        eastl::fixed_vector<GameCore::BuildingTypes, 4, true, eastl::allocator> playerUniques;
        for (const auto & bldgDef : buildings) {
            bool bUnlocksFromEffect = false;
            const auto & buildingConditions = GameCore::Definitions::GetBuildingConditionDefinitions();
            for (const auto bldgConditionDef : buildingConditions) {
                if (bldgConditionDef &&
                    bldgDef->GetBuildingTypeHash() == bldgConditionDef->GetBuildingTypeHash() &&
                    bldgConditionDef->IsUnlocksFromEffect()) {
                    bUnlocksFromEffect = true;
                    break;
                }
            }
            if (bUnlocksFromEffect) {
                m_buildingBuildMap.edit()[static_cast<uint>(bldgDef->GetCollectionIndex())] =
                    GameCore::BuildingTypes(-1);
                continue;
            }

            auto * pkPlayer = &GameCore::Context::Globals::GetPlayer(GetPlayer().GetID());
            bool bOsbolete = GameCore::Player::Initializer::ObsoleteWonders(
                kGameConfig, pkPlayer,
                static_cast<GameCore::BuildingTypes>(bldgDef->GetCollectionIndex()));
            if (bOsbolete == true) {
                m_buildingBuildMap.edit()[static_cast<uint>(bldgDef->GetCollectionIndex())] =
                    GameCore::BuildingTypes(-1);
            } else {
                if (m_buildingBuildMap.get()[bldgDef->GetCollectionIndex()] != GameCore::BuildingTypes(-1))
                    continue;
                m_buildingBuildMap.edit()[bldgDef->GetCollectionIndex()] =
                    static_cast<GameCore::BuildingTypes>(bldgDef->GetCollectionIndex());
            }
            if (bldgDef->GetTraitReference()) {
                m_buildingBuildMap.edit()[static_cast<uint>(bldgDef->GetCollectionIndex())] =
                    GameCore::BuildingTypes(-1);
                if (civ) {
                    const auto & civTraitCollection = civ->GetTraitCollection();
                    for (const auto * const & trait : civTraitCollection) {
                        if (trait == bldgDef->GetTraitReference()) {
                            playerUniques.base_type::push_back(
                                static_cast<GameCore::BuildingTypes>(bldgDef->GetCollectionIndex()));
                            m_buildingBuildMap.edit()[static_cast<uint>(bldgDef->GetCollectionIndex())] =
                                static_cast<GameCore::BuildingTypes>(bldgDef->GetCollectionIndex());
                            const auto & replaces = bldgDef->GetReplacesCollection();
                            for (const auto * const & buildingReplace : replaces) {
                                if (!buildingReplace) continue;
                                const auto * buildingReference = buildingReplace->GetBaseBuildingReference();
                                if (!buildingReference) continue;
                                const auto replacedBldg = buildingReference->GetCollectionIndex();
                                m_buildingBuildMap.edit()[replacedBldg] =
                                    static_cast<GameCore::BuildingTypes>(bldgDef->GetCollectionIndex());
                            }
                        }
                    }
                }
                if (leader) {
                    const auto & leaderTraitCollection = leader->GetTraitCollection();
                    for (const auto * const & ldrTrait : leaderTraitCollection) {
                        if (ldrTrait == bldgDef->GetTraitReference()) {
                            playerUniques.base_type::push_back(
                                static_cast<GameCore::BuildingTypes>(bldgDef->GetCollectionIndex()));
                            m_buildingBuildMap.edit()[static_cast<uint>(bldgDef->GetCollectionIndex())] =
                                static_cast<GameCore::BuildingTypes>(bldgDef->GetCollectionIndex());
                            const auto & replaces = bldgDef->GetReplacesCollection();
                            for (const auto * const & buildingReplace : replaces) {
                                if (!buildingReplace) continue;
                                const auto * buildingReference = buildingReplace->GetBaseBuildingReference();
                                if (!buildingReference) continue;
                                const auto replacedBldg = buildingReference->GetCollectionIndex();
                                m_buildingBuildMap.edit()[replacedBldg] =
                                    static_cast<GameCore::BuildingTypes>(bldgDef->GetCollectionIndex());
                            }
                        }
                    }
                }
            }
        }

        for (const auto & kOverridePair : m_buildingBuildOverrides.get()) {
            m_buildingBuildMap.edit()[static_cast<size_t>(kOverridePair.first)] = kOverridePair.second;
            for (GameCore::BuildingTypes uniqueBuilding : playerUniques) {
                const GameCore::Definition::BuildingCollection & uniqueBuildingDefinitions =
                    GameCore::Definitions::GetBuildingDefinitions();
                const GameCore::Definition::Building * const pkUniqueBuildingInfo = uniqueBuildingDefinitions.Find(
                    static_cast<uint>(uniqueBuilding));
                if (!pkUniqueBuildingInfo) continue;
                const auto & replaces = pkUniqueBuildingInfo->GetReplacesCollection();
                for (const auto * const pkReplacementInfo : replaces) {
                    if (!pkReplacementInfo) continue;
                    if (!pkReplacementInfo->GetBaseBuildingReference()) continue;
                    const auto replacedBldg = pkReplacementInfo->GetBaseBuildingReference()->GetCollectionIndex();
                    if (replacedBldg == static_cast<uint>(kOverridePair.first)) {
                        m_buildingBuildMap.edit()[static_cast<uint>(uniqueBuilding)] = kOverridePair.second;
                    }
                }
            }
            m_buildingBuildMap.edit()[static_cast<size_t>(kOverridePair.second)] = kOverridePair.second;
        }
    }
}

// Linux XP2 RVA 0x2a591e0
void Cities::Destroy(GameCore::City::Instance * pkCity, bool toStayCity) {
    if (!pkCity) return;
    uint id = pkCity->GetID();
    pkCity->m_bDelayedDeath = true;
    pkCity->m_bTransferring = toStayCity;
    const GameCore::Map::Plot::Instance * const cityPlot = pkCity->GetPlot();
    GameCore::Context::Globals::GetGame()->GetSignals().OnCityDestroyed.Dispatch(pkCity);
    if (!toStayCity) {
        GameCore::Rules::Espionage::Get().DisplaceSpiesOnCityDestroy(pkCity);
    }
    if (GameCore::WorldBuilder::Manager::GetInstance().IsActive()) {
        GameCore::Game::NameManager::Edit().MarkCityNamedAsUnused(pkCity->GetLocalizedName());
    }

    auto & kPlayerManager = GameCore::Player::Manager::GetInstance();
    const GameCore::Player::IDList playerList = kPlayerManager.GetAliveMajorIDs();
    for (GameCore::PlayerTypes ePlayer : playerList) {
        auto & kPlayerGovernors = GameCore::Player::Governors::Edit(ePlayer);
        kPlayerGovernors.RemoveGovernorFromCity(pkCity);
    }

    const auto & kCityDistricts = pkCity->GetDistricts();
    for (const auto & districtID : kCityDistricts) {
        const auto * district = kCityDistricts.GetDistrictByID(districtID);
        if (district) {
            GameCore::Rules::Placement::GetInstance().ExecuteForcedUnitRebase(
                district->GetComponentID(), district->GetLocation());
        }
    }

    auto & kMapCityPlots = GameCore::Context::Globals::EditMap()->GetCityPlots();
    GameCore::Map::CityPlotArray kPlots;
    kMapCityPlots.GetPurchasedPlots(pkCity->GetComponentID(), kPlots);
    for (int kCityPlot : kPlots) {
        auto * pkPlot = GameCore::Context::Globals::EditMap()->EditPlot(kCityPlot);
        if (pkPlot->GetImprovementType() != GameCore::ImprovementTypes(-1) &&
            pkPlot->GetImprovementOwner() == pkCity->GetOwner()) {
            GameCore::Rules::Placement::GetInstance().ExecuteForcedUnitRebase(
                pkPlot->GetImprovementID(), pkPlot->GetLocation());
        }
    }
    if (!toStayCity) GameCore::Game::NationalParks::Edit().RemoveParks(pkCity);
    GameCore::City::Placement::Remove(pkCity);
    m_kCities.Remove(id);

    if (!toStayCity) {
        const GameCore::Map::Instance * const pkMap = GameCore::Context::Globals::GetMap();
        uint uiLayerID = 0;
        const GameCore::Map::LayerUnitIDVector plotUnits =
            pkMap->GetUnits().GetUnits(cityPlot->GetLocation(), uiLayerID);
        for (const auto & unitId : plotUnits) {
            auto * pkUnit = GameCore::Unit::CManager::EditUnit(unitId);
            if (!pkUnit || pkUnit->IsDelayedDeath() || pkUnit->GetDomain() != GameCore::DomainTypes(0)) continue;
            GameCore::PlotCoord goodLocation;
            // Linux XP2 RVA 0x2a5b750
            auto validSpot = [pkMap, &goodLocation, &pkUnit, uiLayerID](
                                 const GameCore::Map::Plot::Instance * pkPlot) {
                const GameCore::Map::ComponentIDFixedVector kPlotUnits =
                    pkMap->GetUnits().GetUnits(pkPlot->GetLocation(), uiLayerID);
                if (!goodLocation.IsValid() && pkPlot->IsWater()) {
                    if (GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(pkUnit, kPlotUnits, false) <
                        GameCore::Context::Globals::GetParameters()->PLOT_UNIT_LIMIT()) {
                        goodLocation = pkPlot->GetLocation();
                    }
                }
            };
            pkMap->IterateRing(cityPlot, 1, validSpot);
            if (goodLocation.IsValid()) {
                GameCore::Unit::Placement::Set(pkUnit, goodLocation, 1, 0);
            } else {
                GameCore::Unit::Manager::Edit().Kill(pkUnit, true, GameCore::PlayerTypes(-1));
            }
        }
    }
}

// Linux XP2 RVA 0x2a5b190
void Cities::DoEndTurn() {
    if (m_kCities.Size() == 0) return;
    auto itr = m_kCities.Begin();
    for (; itr != m_kCities.End(); ++itr) {
        auto * pCity = Find(itr->GetID());
        GameCore::City::Manager::Heal(pCity);
    }
}

// Linux XP2 RVA 0x2a5b290
void Cities::CheckUnhandledCityDecisions() {
    auto itr = m_kCities.Begin();
    ::Types::Vector<uint, ::Types::LinearAlloc::DefaultInline<uint, 16, 51, 0> > aCities;
    for (; itr != m_kCities.End(); ++itr) {
        auto * pCity = Find(itr->GetID());
        if (pCity->GetJustConqueredFrom() != GameCore::PlayerTypes(-1) ||
            pCity->GetJustRebelledFrom() != GameCore::PlayerTypes(-1)) {
            aCities.push_back(itr->GetID());
        }
    }
    for (const uint cityID : aCities) {
        auto * pCity = Find(cityID);
        if (!pCity) continue;
        if (GetPlayer().IsHuman()) {
            GameCore::City::Commands::Request kCommand;
            GameCore::City::Commands::Destroy::MakeRequest(
                GameCore::City::Commands::Destroy::DirectiveTypes::KEEP, &kCommand);
            GameCore::City::Commands::Manager::Edit().Start(pCity, nullptr, kCommand);
        } else {
            pCity->SetJustConqueredFrom(GameCore::PlayerTypes(-1));
            pCity->SetJustRebelledFrom(GameCore::PlayerTypes(-1));
        }
    }
}

// Linux XP2 RVA 0x2a5b460
void Cities::SetCityUrbanDefenses(int iDefenseValue) {
    m_iCityUrbanDefenses = iDefenseValue;
    GameCore::Reporting::Event::Send(0x93556d2d,
                                     static_cast<int>(m_pPlayer->GetID()), iDefenseValue);
}

} // namespace GameCore::Player

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Player {
Cities::~Cities() = default;
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2a5a650
bool Cities::IsCityProductionBanned(BuildingTypes eBuilding) const {
    const auto& entries = m_bannedBuildings.get();
    auto it = entries.begin();
    const auto end = entries.end();
    while (it != end) {
        if (*it == eBuilding) return true;
        ++it;
    }
    return false;
}

// Linux XP2 RVA 0x2a5a6a0
bool Cities::IsCityProductionBanned(DistrictTypes eDistrict) const {
    const auto& entries = m_bannedDistricts.get();
    auto it = entries.begin();
    const auto end = entries.end();
    while (it != end) {
        if (*it == eDistrict) return true;
        ++it;
    }
    return false;
}

// Linux XP2 RVA 0x2a5a6f0
bool Cities::IsCityProductionBanned(ProjectTypes eProject) const {
    const auto& entries = m_bannedProjects.get();
    auto it = entries.begin();
    const auto end = entries.end();
    while (it != end) {
        if (*it == eProject) return true;
        ++it;
    }
    return false;
}

// Linux XP2 RVA 0x2a5a7e0
bool Cities::IsDistrictBuildingBanned(DistrictTypes eDistrict) const {
    const auto& entries = m_bannedDistrictBuildings.get();
    auto it = entries.begin();
    const auto end = entries.end();
    while (it != end) {
        if (*it == eDistrict) return true;
        ++it;
    }
    return false;
}

} // namespace GameCore::Player

namespace Serialization {

template OStream& operator<<(OStream&, const RecycledIDContainer<GameCore::City::Instance, 8, 16>&);
template IStream& operator>>(IStream&, RecycledIDContainer<GameCore::City::Instance, 8, 16>&);
template OStream& operator<<(OStream&, const RecycledIDContainer<GameCore::District::Instance, 8, 16>&);
template IStream& operator>>(IStream&, RecycledIDContainer<GameCore::District::Instance, 8, 16>&);
template OStream& operator<<(OStream&, const RecycledIDContainer<GameCore::Formation::Instance, 8, 16>&);
template IStream& operator>>(IStream&, RecycledIDContainer<GameCore::Formation::Instance, 8, 16>&);
template OStream& operator<<(OStream&, const RecycledIDContainer<GameCore::Governor::Instance, 8, 16>&);
template IStream& operator>>(IStream&, RecycledIDContainer<GameCore::Governor::Instance, 8, 16>&);
template OStream& operator<<(OStream&, const RecycledIDContainer<GameCore::Unit::Instance, 8, 16>&);
template IStream& operator>>(IStream&, RecycledIDContainer<GameCore::Unit::Instance, 8, 16>&);

} // namespace Serialization

namespace GameCore::Player {

// Linux XP2 RVA 0x2a5a9c0
void Cities::AddBuildingReplacementOverride(GameCore::BuildingTypes eBuildingToReplace,
                                            GameCore::BuildingTypes eBuildingOverride) {
    if (eBuildingToReplace == GameCore::BuildingTypes(-1) ||
        eBuildingOverride == GameCore::BuildingTypes(-1)) return;
    const auto & overrides = m_buildingBuildOverrides.get();
    const auto * const pFound = eastl::find_if(
        overrides.begin(), overrides.end(),
        // Linux XP2 RVA 0x2a5b820
        [eBuildingToReplace, eBuildingOverride](const eastl::pair<GameCore::BuildingTypes,
                                                                     GameCore::BuildingTypes> & kPair) {
            if (kPair.first == eBuildingToReplace && kPair.second != eBuildingOverride) return true;
            if (kPair.first != eBuildingToReplace && kPair.second == eBuildingOverride) return true;
            return false;
        });
    if (pFound && pFound != overrides.end()) return;

    const auto k = eastl::make_pair<GameCore::BuildingTypes, GameCore::BuildingTypes>(
        GameCore::BuildingTypes(eBuildingToReplace), GameCore::BuildingTypes(eBuildingOverride));
    m_buildingBuildOverrides.edit().push_back(k);
    GameCore::BuildingTypes eOldBuildBuilding = GetBuildBuilding(eBuildingToReplace);
    SetCanEverConstruct();
    GameCore::BuildingTypes eNewBuildBuilding = GetBuildBuilding(eBuildingToReplace);
    if (eOldBuildBuilding != eNewBuildBuilding) {
        auto it = Begin();
        while (it != End()) {
            auto & kCity = *it;
            const auto & kCityBuildings = kCity.GetBuildings();
            if (kCityBuildings.HasBuilding(eOldBuildBuilding)) {
                eastl::vector<GameCore::GreatWorkListIndex, eastl::allocator> aGreatWorkIndices;
                for (int i = 0; i < kCityBuildings.GetNumGreatWorkSlots(eOldBuildBuilding); ++i) {
                    GameCore::GreatWorkListIndex iW = kCityBuildings.GetGreatWorkInSlot(eOldBuildBuilding, i);
                    if (iW != GameCore::GreatWorkListIndex(-1)) aGreatWorkIndices.push_back(iW);
                }
                kCity.EditBuildings().ReplaceBuilding(eOldBuildBuilding, eNewBuildBuilding);
                GameCore::Rules::Cities::Get().OnCityBuildingOverrideAdded(
                    kCity, eOldBuildBuilding, eNewBuildBuilding);
                GameCore::Rules::Cities::Get().RelocateBuildingGreatWorks(kCity, aGreatWorkIndices);
            } else {
                kCity.EditBuildQueue().RemoveBuilding(eOldBuildBuilding);
            }
            it++;
        }
    }
    GameCore::Reporting::Event::Send(0xa8dbf775,
                                     static_cast<int>(m_pPlayer->GetID()));
}

// Linux XP2 RVA 0x2a5ac80
void Cities::RemoveBuildingReplacementOverride(GameCore::BuildingTypes eBuildingToReplace,
                                               GameCore::BuildingTypes eBuildingOverride) {
    BuildingOverrideList vOldList(m_buildingBuildOverrides.get());
    m_buildingBuildOverrides.edit().clear();
    bool bRemoved = false;
    for (const auto & k : vOldList) {
        if (!bRemoved && k.first == eBuildingToReplace && k.second == eBuildingOverride) {
            bRemoved = true;
        } else {
            m_buildingBuildOverrides.edit().push_back(k);
        }
    }

    GameCore::BuildingTypes eOldBuildBuilding = GetBuildBuilding(eBuildingToReplace);
    SetCanEverConstruct();
    GameCore::BuildingTypes eNewBuildBuilding = GetBuildBuilding(eBuildingToReplace);
    if (eOldBuildBuilding != eNewBuildBuilding) {
        for (auto it = Begin(); it != End(); it++) {
            auto & kCity = *it;
            const auto & kCityBuildings = kCity.GetBuildings();
            if (kCityBuildings.HasBuilding(eOldBuildBuilding)) {
                eastl::vector<GameCore::GreatWorkListIndex, eastl::allocator> aGreatWorkIndices;
                for (int i = 0; i < kCityBuildings.GetNumGreatWorkSlots(eOldBuildBuilding); ++i) {
                    GameCore::GreatWorkListIndex iW = kCityBuildings.GetGreatWorkInSlot(eOldBuildBuilding, i);
                    if (iW != GameCore::GreatWorkListIndex(-1)) aGreatWorkIndices.push_back(iW);
                }
                kCity.EditBuildings().ReplaceBuilding(eOldBuildBuilding, eNewBuildBuilding);
                GameCore::Rules::Cities::Get().OnCityBuildingOverrideRemoved(
                    kCity, eOldBuildBuilding, eNewBuildBuilding);
                GameCore::Rules::Cities::Get().RelocateBuildingGreatWorks(kCity, aGreatWorkIndices);
            } else {
                kCity.EditBuildQueue().RemoveBuilding(eOldBuildBuilding);
            }
        }
    }
    GameCore::Reporting::Event::Send(0xa8dbf775,
                                     static_cast<int>(m_pPlayer->GetID()));
}

// Linux XP2 RVA 0x2a5b040
int Cities::GetNumOriginalCities() const {
    int count = 0;
    auto it = m_kCities.begin();
    const auto end = m_kCities.end();
    for (; it != end; ++it) {
        const auto& city = *it;
        count += city.GetOwner() == city.GetOriginalOwner();
    }
    return count;
}

// Linux XP2 RVA 0x2a5b250
void Cities::DoTurnActivate() {
    GameCore::Rules::Improvements::Get().HandleImprovementVisResets(GetPlayer().GetID());
}

} // namespace GameCore::Player
