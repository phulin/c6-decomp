#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Tree.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.parts/GreatWorkObjectType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.parts/GovernmentTier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.parts/GreatWorkObjectType.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.inl"
#include "Reconstruction/src/Serialization/GameContainers.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDStreams.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_STL.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesArray.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Reconstruction/src/FAutoVariableArithmetic.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttributeModifier.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingExclusions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingGrantFortification.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingRegionalRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic_XP2.parts/Civic_XP2.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.parts/GovernmentSlot.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassName.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_XP1.parts/Policy_XP1.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyReferences.inl"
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
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorOr.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/EspionageAccess.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/TreasuryUnitMaintenance.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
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
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.parts/DynamicModifierArchive.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashMap.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Reconstruction/inc/GameCore/Rules/Districts/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "CivTech/Libs/Telemetry/src/Telemetry.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic_XP2.parts/Civic_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.parts/GameSpeed.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.parts/GovernmentSlot.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_SlotCount.parts/Government_SlotCount.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.parts/Improvement_Tourism.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ObsoletePolicy.parts/ObsoletePolicy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_GovernmentExclusive_XP2.parts/Policy_GovernmentExclusive_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_XP1.parts/Policy_XP1.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.parts/ScoringLineItem.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingCivic.parts/StartingCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.parts/TurnPhase.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/TechNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/Techs.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/TempArchaeologicalRecord.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/TempVectorRecord.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.inl"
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
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/SparseComponentIDGridEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.parts/StartPosInfo.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/NationalParkID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/PackedCoord.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/ResultNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/WorkingNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/WorkingNodeCacheData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CapturedSpy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CityWithSources.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomaticModifierTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictAndBuildingsCreateUnitWithAbilityByClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.parts/Eras.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/GreatPeoplePoints.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.parts/HeroClaimData.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.parts/Heroes.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/MessageData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/MissionHistoryRecord.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/NotificationID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/YieldChangePerEarnedGreatPersonClassOnResourceType.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/StormID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Edge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.parts/Manager.auto.inl"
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

#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PreviousGovernmentPolicySort.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
namespace GameCore::Player {
inline bool PreviousGovernmentPolicySort::operator()(const GovernmentSlot & a, const GovernmentSlot & b) {
    if (a.m_ePolicyType == GameCore::PolicyTypes(-1) || b.m_ePolicyType == GameCore::PolicyTypes(-1)) {
        return a.m_ePolicyType > b.m_ePolicyType;
    }

    const auto & kPolicies = GameCore::Definitions::GetPolicyDefinitions();
    const GameCore::Definition::PolicyReference kPolicyA =
        kPolicies.At(static_cast<unsigned int>(a.m_ePolicyType));
    const GameCore::Definition::PolicyReference kPolicyB =
        kPolicies.At(static_cast<unsigned int>(b.m_ePolicyType));
    const GameCore::Definition::Civic * prereqCivicA =
        kPolicyA ? kPolicyA->GetPrereqCivicReference() : nullptr;
    const GameCore::Definition::Civic * prereqCivicB =
        kPolicyB ? kPolicyB->GetPrereqCivicReference() : nullptr;

    if (prereqCivicA != nullptr && prereqCivicB != nullptr) {
        return prereqCivicA->GetCost() > prereqCivicB->GetCost();
    }
    return prereqCivicA != nullptr && prereqCivicB == nullptr;
}
}

#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GovernmentSlotReplacement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismLocation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GovernmentSlot.auto.inl"

namespace Serialization {

// Linux XP2 RVA 0x2a6dde0
IStream& operator>>(IStream& stream, GameCore::Player::GovernmentSlotReplacement& value) {
    int version;
    stream >> version;
    stream >> value.m_eReplacedSlotType;
    stream >> value.m_eAddedSlotType;
    ReadVersioned(stream, value.m_bReplacesAll, version, 27, false);
    return stream;
}

static const int CurrentVersion = 45;

// Linux XP2 RVA 0x2a6dd90
OStream& operator<<(OStream& stream, const GameCore::Player::GovernmentSlotReplacement& value) {
    stream << CurrentVersion;
    stream << value.m_eReplacedSlotType;
    stream << value.m_eAddedSlotType;
    stream << value.m_bReplacesAll;
    return stream;
}

// Linux XP2 RVA 0x2a6de50
OStream& operator<<(OStream& stream, const GameCore::Player::GovernmentTypeSlotModifier& value) {
    stream << CurrentVersion;
    stream << value.m_eGovernmentType;
    stream << value.m_eSlotType;
    stream << value.m_iDelta;
    return stream;
}

// Linux XP2 RVA 0x2a6dea0
IStream& operator>>(IStream& stream, GameCore::Player::GovernmentTypeSlotModifier& value) {
    int version;
    stream >> version;
    stream >> value.m_eGovernmentType;
    stream >> value.m_eSlotType;
    stream >> value.m_iDelta;
    return stream;
}

// Linux XP2 RVA 0x2a6dfd0
OStream& operator<<(OStream& stream, const GameCore::Player::CultureBombTrigger& value) {
    stream << CurrentVersion;
    stream << value.m_eBuilding;
    stream << value.m_eDistrict;
    stream << value.m_eImprovement;
    stream << value.m_bCapturesOwnedTerritory;
    return stream;
}

// Linux XP2 RVA 0x2a6e090
OStream& operator<<(OStream& stream, const GameCore::Player::FeatureUnlock& value) {
    stream << CurrentVersion;
    stream << value.m_eFeature;
    stream << value.m_eCivic;
    return stream;
}

// Linux XP2 RVA 0x2a6e0d0
IStream& operator>>(IStream& stream, GameCore::Player::FeatureUnlock& value) {
    int version;
    stream >> version;
    stream >> value.m_eFeature;
    stream >> value.m_eCivic;
    return stream;
}

// Linux XP2 RVA 0x2a6e110
OStream& operator<<(OStream& stream, const GameCore::Player::TourismIntoFavor& value) {
    stream << CurrentVersion;
    stream << value.m_iTourism;
    stream << value.m_iFavor;
    return stream;
}

// Linux XP2 RVA 0x2a6e150
IStream& operator>>(IStream& stream, GameCore::Player::TourismIntoFavor& value) {
    int version;
    stream >> version;
    stream >> value.m_iTourism;
    stream >> value.m_iFavor;
    return stream;
}

// Linux XP2 RVA 0x2a6e190
OStream& operator<<(OStream& stream, const GameCore::Player::GreatWorkObjectTourismModifier& value) {
    stream << CurrentVersion;
    stream << value.m_eGreatWorkObjectType;
    stream << value.m_iTourismMod;
    stream << value.m_bNoTourism;
    return stream;
}

// Linux XP2 RVA 0x2a6e1e0
IStream& operator>>(IStream& stream, GameCore::Player::GreatWorkObjectTourismModifier& value) {
    int version;
    stream >> version;
    stream >> value.m_eGreatWorkObjectType;
    stream >> value.m_iTourismMod;
    stream >> value.m_bNoTourism;
    return stream;
}

// Linux XP2 RVA 0x2a6e230
OStream& operator<<(OStream& stream, const GameCore::Player::PolicyFavor& value) {
    stream << CurrentVersion;
    stream << value.m_ePolicy;
    stream << value.m_iFavorPerTurn;
    return stream;
}

// Linux XP2 RVA 0x2a6e270
IStream& operator>>(IStream& stream, GameCore::Player::PolicyFavor& value) {
    int version;
    stream >> version;
    stream >> value.m_ePolicy;
    stream >> value.m_iFavorPerTurn;
    return stream;
}

// Linux XP2 RVA 0x2a6e2b0
OStream& operator<<(OStream& stream, const GameCore::Player::BuildingFavor& value) {
    stream << CurrentVersion;
    stream << value.m_eBuilding;
    stream << value.m_iFavorPerTurn;
    return stream;
}

// Linux XP2 RVA 0x2a6e2f0
IStream& operator>>(IStream& stream, GameCore::Player::BuildingFavor& value) {
    int version;
    stream >> version;
    stream >> value.m_eBuilding;
    stream >> value.m_iFavorPerTurn;
    return stream;
}

// Linux XP2 RVA 0x2a6e030
IStream& operator>>(IStream& stream, GameCore::Player::CultureBombTrigger& value) {
    int version;
    stream >> version;
    stream >> value.m_eBuilding;
    stream >> value.m_eDistrict;
    stream >> value.m_eImprovement;
    value.m_bCapturesOwnedTerritory = true;
    if (version >= 44) stream >> value.m_bCapturesOwnedTerritory;
    return stream;
}

// Linux XP2 RVA 0x2a6e330
OStream& operator<<(OStream& stream, const GameCore::Player::Culture& value) {
    stream << CurrentVersion;
    stream << value.m_eCurrentGovernment;
    stream << value.m_ePostAnarchyGovernment;
    stream << value.m_iAnarchyEndTurn;
    stream << value.m_iTurnAdopted;
    stream << value.m_iModifiedBoost;
    stream << value.m_bGovernmentChangeConsidered;

    WriteIndexHashArray(stream, &value.m_abGovernmentUnlocked.get().front(),
                        GameCore::Definitions::GetGovernmentDefinitions());
    WriteIndexHashArray(stream, &value.m_aiGovernmentUsageCount.get().front(),
                        GameCore::Definitions::GetGovernmentDefinitions());
    WriteIndexHashArray(stream, &value.m_aLastGovernmentUsed.get().front(),
                        GameCore::Definitions::GetGovernmentTierDefinitions());
    WriteIndexHashArray(stream, &value.m_abPolicyUnlocked.get().front(),
                        GameCore::Definitions::GetPolicyDefinitions());
    WriteIndexHashArray(stream, &value.m_abPolicyPurchased.get().front(),
                        GameCore::Definitions::GetPolicyDefinitions());
    WriteIndexHashArray(stream, &value.m_abPolicyHasBeenEnacted.get().front(),
                        GameCore::Definitions::GetPolicyDefinitions());
    WriteIndexHashArray(stream, &value.m_abPolicyIsInPlace.get().front(),
                        GameCore::Definitions::GetPolicyDefinitions());
    WriteIndexHashArray(stream, &value.m_abPolicyBanned.get().front(),
                        GameCore::Definitions::GetPolicyDefinitions());

    int activePoliciesCount = static_cast<int>(value.m_aActivePolicies.get().size());
    stream << activePoliciesCount;
    WriteArray(stream, &value.m_aActivePolicies.get().front(), activePoliciesCount);
    int modifiedSlotsCount = static_cast<int>(value.m_aModifiedSlots.get().size());
    stream << modifiedSlotsCount;
    WriteArray(stream, &value.m_aModifiedSlots.get().front(), modifiedSlotsCount);
    int modifiedRemovedSlotsCount =
        static_cast<int>(value.m_aModifiedRemovedSlots.get().size());
    stream << modifiedRemovedSlotsCount;
    WriteArray(stream, &value.m_aModifiedRemovedSlots.get().front(),
               modifiedRemovedSlotsCount);

    WriteIndexHashArray(stream, &value.m_abHasCivic.get().front(),
                        GameCore::Definitions::GetCivicDefinitions());
    WriteIndexHashArray(stream, &value.m_abBoostTriggered.get().front(),
                        GameCore::Definitions::GetCivicDefinitions());
    WriteIndexHashArray(stream, &value.m_axCulturalProgress.get().front(),
                        GameCore::Definitions::GetCivicDefinitions());
    stream << value.m_kCivicQueue;
    stream << value.m_xCulturalOverflow;
    stream << value.m_xCultureRateChange;
    stream << value.m_bCivicCompletedThisTurn;
    stream << value.m_eCivicCompletedThisTurn;
    stream << value.m_iTurnLastPolicyChange;
    stream << value.m_iNumRandomCivicBoostsOnNewEra;
    stream << value.m_iFreeCivicBoostWonderEra;
    stream << value.m_axTourismOn;
    stream << value.m_abDominantOver;
    stream << value.m_aiTurnsUntilDominant;
    stream << value.m_iTourismModifier;
    stream << value.m_axCachedAllianceTourismBonus;
    stream << value.m_axCachedAllianceCultureBonus;
    stream << value.m_iReligiousTourismReduction;
    stream << value.m_iOverallTourismReduction;
    stream << value.m_bAlwaysFullReligiousTourism;
    stream << value.m_xLifetimeCulture;
    stream << value.m_iStaycationers;
    stream << value.m_iLastTurnStaycationers;
    stream << value.m_iLastTurnTouristsTo;
    stream << value.m_aTouristsFrom;
    stream << value.m_iExtraTradeRouteTourismModifier;
    stream << value.m_eAutoThemedBuilding;
    stream << value.m_aTourismLocations;
    stream << value.m_aCultureBombTriggers;
    stream << value.m_aTourismIntoFavor;
    stream << value.m_bCultureBombConvertsCity;
    stream << value.m_aUnlockFeatures;
    stream << value.m_xTourismNationalParksModifier;
    stream << value.m_aGreatWorkObjectTourismModifiers;
    stream << value.m_aPolicyFavorList;
    stream << value.m_aBuildingFavorList;
    stream << value.m_iOtherGovernmentIntoleranceMultiplier;
    stream << value.m_iOtherGovernmentIntoleranceModifier;

    int previousGovernmentPoliciesCount =
        static_cast<int>(value.m_aPreviousGovernmentPolicies.get().size());
    stream << previousGovernmentPoliciesCount;
    WriteArray(stream, &value.m_aPreviousGovernmentPolicies.get().front(),
               previousGovernmentPoliciesCount);
    stream << value.m_iNumCivicsRepeated;
    stream << value.m_iAutoThemedBuildingsWithXSlots;
    stream << value.m_iAutoThemedWondersWithXSlots;
    stream << value.m_iAllGreatWorksTourismModifier;
    stream << value.m_iAllGreatWorksYieldModifier;
    stream << value.m_aReplacedSlots;
    stream << value.m_aGovernmentTypeModifiedSlots;
    return stream;
}

// Linux XP2 RVA 0x2a6e880
IStream& operator>>(IStream& stream, GameCore::Player::Culture& value) {
    int iVersion;
    stream >> iVersion;
    value.Reset();
    stream >> value.m_eCurrentGovernment;
    ReadVersioned(stream, value.m_ePostAnarchyGovernment, iVersion, 10,
                  GameCore::GovernmentTypes(-1));
    ReadVersioned(stream, value.m_iAnarchyEndTurn, iVersion, 14, -1);
    stream >> value.m_iTurnAdopted;
    ReadVersioned(stream, value.m_iModifiedBoost.edit(), iVersion, 11, 0);
    ReadVersioned(stream, value.m_bGovernmentChangeConsidered, iVersion, 8, false);

    ReadIndexHashArray(stream, &value.m_abGovernmentUnlocked.edit().front(),
                       GameCore::Definitions::GetGovernmentDefinitions());
    int governmentUnlockVersion = iVersion;
    if (governmentUnlockVersion == 25) {
        Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > m_abGovBuildingBuilt;
        m_abGovBuildingBuilt.resize(
            GameCore::Definitions::GetGovernmentDefinitions().GetCount());
        ReadIndexHashArray(stream, &m_abGovBuildingBuilt.front(),
                           GameCore::Definitions::GetGovernmentDefinitions());
    }

    int governmentVersion = iVersion;
    auto& governmentUsage = value.m_aiGovernmentUsageCount.edit();
    if (governmentVersion >= 9) {
        ReadIndexHashArray(stream, &governmentUsage.front(),
                           GameCore::Definitions::GetGovernmentDefinitions());
    } else {
        governmentUsage.clear();
        value.m_aiGovernmentUsageCount.edit().resize(
            GameCore::Definitions::GetGovernmentDefinitions().GetCount(), 0);
    }
    if (iVersion >= 26) {
        ReadIndexHashArray(stream, &value.m_aLastGovernmentUsed.edit().front(),
                           GameCore::Definitions::GetGovernmentTierDefinitions());
    }

    ReadIndexHashArray(stream, &value.m_abPolicyUnlocked.edit().front(),
                       GameCore::Definitions::GetPolicyDefinitions());
    ReadIndexHashArray(stream, &value.m_abPolicyPurchased.edit().front(),
                       GameCore::Definitions::GetPolicyDefinitions());
    ReadIndexHashArray(stream, &value.m_abPolicyHasBeenEnacted.edit().front(),
                       GameCore::Definitions::GetPolicyDefinitions());
    ReadIndexHashArray(stream, &value.m_abPolicyIsInPlace.edit().front(),
                       GameCore::Definitions::GetPolicyDefinitions());
    ReadIndexHashArrayVersioned(stream, &value.m_abPolicyBanned.edit().front(),
                                GameCore::Definitions::GetPolicyDefinitions(),
                                iVersion, 37, 0);

    int iActivePoliciesSize;
    stream >> iActivePoliciesSize;
    value.m_aActivePolicies.edit().resize(static_cast<size_t>(iActivePoliciesSize));
    ReadArray(stream, &value.m_aActivePolicies.edit().front(),
              static_cast<size_t>(iActivePoliciesSize));
    int iModifiedSlotsSize;
    stream >> iModifiedSlotsSize;
    value.m_aModifiedSlots.edit().resize(static_cast<size_t>(iModifiedSlotsSize));
    ReadArray(stream, &value.m_aModifiedSlots.edit().front(),
              static_cast<size_t>(iModifiedSlotsSize));
    if (iVersion >= 38) {
        int iModifiedRemovedSlotsSize;
        stream >> iModifiedRemovedSlotsSize;
        value.m_aModifiedRemovedSlots.edit().resize(
            static_cast<size_t>(iModifiedRemovedSlotsSize));
        ReadArray(stream, &value.m_aModifiedRemovedSlots.edit().front(),
                  static_cast<size_t>(iModifiedRemovedSlotsSize));
    }

    ReadIndexHashArray(stream, &value.m_abHasCivic.edit().front(),
                       GameCore::Definitions::GetCivicDefinitions());
    ReadIndexHashArray(stream, &value.m_abBoostTriggered.edit().front(),
                       GameCore::Definitions::GetCivicDefinitions());
    ReadIndexHashArray(stream, &value.m_axCulturalProgress.edit().front(),
                       GameCore::Definitions::GetCivicDefinitions());
    stream >> value.m_kCivicQueue;
    stream >> value.m_xCulturalOverflow;
    stream >> value.m_xCultureRateChange;
    stream >> value.m_bCivicCompletedThisTurn;
    ReadVersioned(stream, value.m_eCivicCompletedThisTurn, iVersion, 3,
                  GameCore::CivicTypes(-1));
    stream >> value.m_iTurnLastPolicyChange;
    if (iVersion <= 30) {
        GameCore::Player::TreeManagement kTreeManagement;
        stream >> kTreeManagement;
    }
    ReadVersioned(stream, value.m_iNumRandomCivicBoostsOnNewEra.edit(), iVersion, 2, 0);
    ReadVersioned(stream, value.m_iFreeCivicBoostWonderEra.edit(), iVersion, 45, 0);

    ReadVersioned(stream, value.m_axTourismOn.edit(), iVersion, 4,
                  value.m_axTourismOn.edit());
    ReadVersioned(stream, value.m_abDominantOver.edit(), iVersion, 18,
                  value.m_abDominantOver.edit());
    ReadVersioned(stream, value.m_aiTurnsUntilDominant.edit(), iVersion, 41,
                  value.m_aiTurnsUntilDominant.edit());
    ReadVersioned(stream, value.m_iTourismModifier.edit(), iVersion, 5, 0);
    ReadVersioned(stream, value.m_axCachedAllianceTourismBonus.edit(), iVersion, 24, 0);
    ReadVersioned(stream, value.m_axCachedAllianceCultureBonus.edit(), iVersion, 28, 0);
    ReadVersioned(stream, value.m_iReligiousTourismReduction.edit(), iVersion, 6, 0);
    ReadVersioned(stream, value.m_iOverallTourismReduction.edit(), iVersion, 35, 0);
    ReadVersioned(stream, value.m_bAlwaysFullReligiousTourism.edit(), iVersion, 6, 0);
    ReadVersioned(stream, value.m_xLifetimeCulture.edit(), iVersion, 7, 0);
    ReadVersioned(stream, value.m_iStaycationers.edit(), iVersion, 7, 0);
    ReadVersioned(stream, value.m_iLastTurnStaycationers.edit(), iVersion, 41, 0);
    ReadVersioned(stream, value.m_iLastTurnTouristsTo.edit(), iVersion, 41, 0);
    ReadVersioned(stream, value.m_aTouristsFrom.edit(), iVersion, 7,
                  value.m_aTouristsFrom.edit());
    ReadVersioned(stream, value.m_iExtraTradeRouteTourismModifier.edit(), iVersion, 12, 0);
    ReadVersioned(stream, value.m_eAutoThemedBuilding, iVersion, 19,
                  GameCore::BuildingTypes(-1));
    ReadVersioned(stream, value.m_aTourismLocations, iVersion, 20, value.m_aTourismLocations);
    ReadVersioned(stream, value.m_aCultureBombTriggers, iVersion, 22,
                  value.m_aCultureBombTriggers);
    ReadVersioned(stream, value.m_aTourismIntoFavor, iVersion, 34,
                  value.m_aTourismIntoFavor);
    ReadVersioned(stream, value.m_bCultureBombConvertsCity, iVersion, 23, false);
    ReadVersioned(stream, value.m_aUnlockFeatures.edit(), iVersion, 43,
                  value.m_aUnlockFeatures.edit());
    ReadVersioned(stream, value.m_xTourismNationalParksModifier, iVersion, 30, 0);

    if (iVersion >= 36 && iVersion <= 38) {
        ReadVersioned(stream, value.m_aGreatWorkObjectTourismModifiers, iVersion, 36,
                      value.m_aGreatWorkObjectTourismModifiers);
        const auto& gwObjectDefs = GameCore::Definitions::GetGreatWorkObjectTypeDefinitions();
        value.m_aGreatWorkObjectTourismModifiers.edit().clear();
        for (const auto& pGWDef : gwObjectDefs) {
            GameCore::Player::GreatWorkObjectTourismModifier modifier;
            modifier.m_eGreatWorkObjectType = static_cast<GameCore::GreatWorkObjectTypes>(
                pGWDef->GetCollectionIndex());
            value.m_aGreatWorkObjectTourismModifiers.edit().push_back(modifier);
        }
    } else {
        ReadVersioned(stream, value.m_aGreatWorkObjectTourismModifiers, iVersion, 39,
                      value.m_aGreatWorkObjectTourismModifiers);
    }
    ReadVersioned(stream, value.m_aPolicyFavorList, iVersion, 37, value.m_aPolicyFavorList);
    ReadVersioned(stream, value.m_aBuildingFavorList, iVersion, 42,
                  value.m_aBuildingFavorList);
    ReadVersioned(stream, value.m_iOtherGovernmentIntoleranceMultiplier.edit(), iVersion, 15, 1);
    ReadVersioned(stream, value.m_iOtherGovernmentIntoleranceModifier.edit(), iVersion, 15, 0);

    int iSize3 = 0;
    ReadVersioned(stream, iSize3, iVersion, 13, 0);
    value.m_aPreviousGovernmentPolicies.edit().resize(
        static_cast<size_t>(iSize3));
    ReadArrayVersioned(stream, &value.m_aPreviousGovernmentPolicies.edit().front(),
                       static_cast<size_t>(iSize3), iVersion, 13,
                       GameCore::Player::GovernmentSlot());
    ReadVersioned(stream, value.m_iNumCivicsRepeated.edit(), iVersion, 17, 0);
    if (iVersion <= 32) {
        ReadVersioned(stream, value.m_iAutoThemedBuildingsWithXSlots.edit(), iVersion, 32, 0);
    } else {
        ReadVersioned(stream, value.m_iAutoThemedBuildingsWithXSlots.edit(), iVersion, 33,
                      0x7fffffff);
    }
    ReadVersioned(stream, value.m_iAutoThemedWondersWithXSlots.edit(), iVersion, 40,
                  0x7fffffff);
    ReadVersioned(stream, value.m_iAllGreatWorksTourismModifier.edit(), iVersion, 33, 0);
    ReadVersioned(stream, value.m_iAllGreatWorksYieldModifier.edit(), iVersion, 33, 0);
    ReadVersioned(stream, value.m_aReplacedSlots.edit(), iVersion, 21,
                  value.m_aReplacedSlots.edit());
    ReadVersioned(stream, value.m_aGovernmentTypeModifiedSlots.edit(), iVersion, 38,
                  value.m_aGovernmentTypeModifiedSlots.edit());
    return stream;
}

// Linux XP2 RVA 0x2a6df50
OStream& operator<<(OStream& stream, const GameCore::Player::TourismLocation& value) {
    stream << value.m_iPlotIndex;
    stream << value.m_iLifetimeTourism;
    stream << value.m_aTouristCounts;
    return stream;
}

// Linux XP2 RVA 0x2a6df90
IStream& operator>>(IStream& stream, GameCore::Player::TourismLocation& value) {
    stream >> value.m_iPlotIndex;
    stream >> value.m_iLifetimeTourism;
    stream >> value.m_aTouristCounts;
    return stream;
}

} // namespace Serialization

namespace GameCore::Player {

// Linux XP2 RVA 0x2a6fdd0
Culture::Culture(GameCore::Player::Instance * pPlayer)
    : m_syncArchive(*this, AutoVariableString("PlayerCulture"), AutoVariable::GetSyncManager()),
      m_pPlayer(pPlayer),
      m_iModifiedBoost("m_iModifiedBoost", m_syncArchive),
      m_eCurrentGovernment("m_eCurrentGovernment", m_syncArchive),
      m_ePostAnarchyGovernment("m_ePostAnarchyGovernment", m_syncArchive),
      m_iTurnAdopted("m_iTurnAdopted", m_syncArchive),
      m_iAnarchyEndTurn("m_iAnarchyEndTurn", m_syncArchive),
      m_abGovernmentUnlocked("m_abGovernmentUnlocked", m_syncArchive),
      m_aiGovernmentUsageCount("m_aiGovernmentUsageCount", m_syncArchive),
      m_aLastGovernmentUsed("m_aLastGovernmentUsed", m_syncArchive),
      m_aActivePolicies("m_aActivePolicies", m_syncArchive),
      m_aPreviousGovernmentPolicies("m_aPreviousGovernmentPolicies", m_syncArchive),
      m_aModifiedSlots("m_aModifiedSlots", m_syncArchive),
      m_aModifiedRemovedSlots("m_aModifiedRemovedSlots", m_syncArchive),
      m_aReplacedSlots("m_aReplacedSlots", m_syncArchive),
      m_aGovernmentTypeModifiedSlots("m_aGovernmentTypeModifiedSlots", m_syncArchive),
      m_abPolicyUnlocked("m_abPolicyUnlocked", m_syncArchive),
      m_abPolicyPurchased("m_abPolicyPurchased", m_syncArchive),
      m_abPolicyHasBeenEnacted("m_abPolicyHasBeenEnacted", m_syncArchive),
      m_abPolicyIsInPlace("m_abPolicyIsInPlace", m_syncArchive),
      m_abPolicyBanned("m_abPolicyBanned", m_syncArchive),
      m_abHasCivic("m_abHasCivic", m_syncArchive),
      m_abBoostTriggered("m_abBoostTriggered", m_syncArchive),
      m_axCulturalProgress("m_axCulturalProgress", m_syncArchive),
      m_uiCivicArraySize("m_uiCivicArraySize", m_syncArchive),
      m_kCivicQueue("m_kCivicQueue", m_syncArchive),
      m_xCulturalOverflow("m_xCulturalOverflow", m_syncArchive),
      m_xCultureRateChange("m_xCultureRateChange", m_syncArchive),
      m_bCivicCompletedThisTurn("m_bCivicCompletedThisTurn", m_syncArchive),
      m_eCivicCompletedThisTurn("m_eCivicCompletedThisTurn", m_syncArchive),
      m_axTourismOn("m_axTourismOn", m_syncArchive),
      m_abDominantOver("m_abDominantOver", m_syncArchive),
      m_aiTurnsUntilDominant("m_aiTurnsUntilDominant", m_syncArchive),
      m_iTourismModifier("m_iTourismModifier", m_syncArchive),
      m_axCachedAllianceTourismBonus("m_axCachedAllianceTourismBonus", m_syncArchive),
      m_axCachedAllianceCultureBonus("m_axCachedAllianceCultureBonus", m_syncArchive),
      m_iReligiousTourismReduction("m_iReligiousTourismReduction", m_syncArchive),
      m_iOverallTourismReduction("m_iOverallTourismReduction", m_syncArchive),
      m_bAlwaysFullReligiousTourism("m_bAlwaysFullReligiousTourism", m_syncArchive),
      m_xLifetimeCulture("m_xLifetimeCulture", m_syncArchive),
      m_iStaycationers("m_iStaycationers", m_syncArchive),
      m_iLastTurnStaycationers("m_iLastTurnStaycationers", m_syncArchive),
      m_iLastTurnTouristsTo("m_iLastTurnTouristsTo", m_syncArchive),
      m_aTouristsFrom("m_aTouristsFrom", m_syncArchive),
      m_iExtraTradeRouteTourismModifier("m_iExtraTradeRouteTourismModifier", m_syncArchive),
      m_eAutoThemedBuilding("m_eAutoThemedBuilding", m_syncArchive),
      m_aTourismLocations("m_aTourismLocations", m_syncArchive),
      m_aCultureBombTriggers("m_aCultureBombTriggers", m_syncArchive),
      m_aTourismIntoFavor("m_aTourismIntoFavor", m_syncArchive),
      m_bCultureBombConvertsCity("m_bCultureBombConvertsCity", m_syncArchive),
      m_aUnlockFeatures("m_aUnlockFeatures", m_syncArchive),
      m_xTourismNationalParksModifier("m_xTourismNationalParksModifier", m_syncArchive),
      m_aGreatWorkObjectTourismModifiers("m_aGreatWorkObjectTourismModifiers", m_syncArchive),
      m_aPolicyFavorList("m_aPolicyFavorList", m_syncArchive),
      m_aBuildingFavorList("m_aBuildingFavorList", m_syncArchive),
      m_iTurnLastPolicyChange("m_iTurnLastPolicyChange", m_syncArchive),
      m_iNumRandomCivicBoostsOnNewEra("m_iNumRandomCivicBoostsOnNewEra", m_syncArchive),
      m_iFreeCivicBoostWonderEra("m_iFreeCivicBoostWonderEra", m_syncArchive),
      m_iOtherGovernmentIntoleranceMultiplier("m_iOtherGovernmentIntoleranceMultiplier", m_syncArchive),
      m_iOtherGovernmentIntoleranceModifier("m_iOtherGovernmentIntoleranceModifier", m_syncArchive),
      m_iNumCivicsRepeated("m_iNumCivicsRepeated", m_syncArchive),
      m_iAutoThemedBuildingsWithXSlots("m_iAutoThemedBuildingsWithXSlots", m_syncArchive),
      m_iAutoThemedWondersWithXSlots("m_iAutoThemedWondersWithXSlots", m_syncArchive),
      m_iAllGreatWorksTourismModifier("m_iAllGreatWorksTourismModifier", m_syncArchive),
      m_iAllGreatWorksYieldModifier("m_iAllGreatWorksYieldModifier", m_syncArchive) {}

} // namespace GameCore::Player

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraReferences.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.parts/ImprovementTourismSource.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ErasAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "CivTech/Libs/Types/Types_ptr64.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/CultureTourism.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.parts/ImprovementTourismPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ObsoletePolicy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_GovernmentExclusive_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.parts/Eras.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_SlotCount.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include <algorithm>
#include <cstring>

#include "EASTL/algorithm.h"
#include "EASTL/sort.h"

// GetTourismAt reads the era in the eligible-player loop at 0x2a7af31.
// The getter and the three c_str() calls see their underlying accessors here.
template const GameCore::EraTypes& FAutoVariable<GameCore::EraTypes, GameCore::Player::Eras>::get() const;

AutoVariableString& operator<<(AutoVariableString& value, const GameCore::PlayerTypes& player);
namespace GameCore::AI { extern AiEvent AI_EVENT_GAIN_CIVIC; }
namespace GameCore { extern YieldTypes YIELD_CULTURE; }

namespace GameCore::Player {

// Linux XP2 RVA 0x2a75ba0
bool Culture::DoesLockExist(GameCore::PolicyTypes) const {
    return true;
}

// Linux XP2 RVA 0x2a75bb0
bool Culture::DoesLockExist(GameCore::GovernmentTypes) const {
    return true;
}

// Linux XP2 RVA 0x2a71e00
void Culture::Uninitialize() {
    m_syncArchive.SetID(0xffffffffu);
}

// Linux XP2 RVA 0x2a79430
void Culture::ChangeTourismModifier(int iDelta) {
    m_iTourismModifier += iDelta;
}

// Linux XP2 RVA 0x2a7c610
GameCore::FixedPoint Culture::GetOtherGovernmentIntoleranceMultiplier() const {
    return m_iOtherGovernmentIntoleranceMultiplier.get();
}

// Linux XP2 RVA 0x2a736c0
void Culture::DoEndTurn() {
    m_bCivicCompletedThisTurn = false;
}

// Linux XP2 RVA 0x2a71e10
void Culture::DoCulture() {
    auto&& r_ = GetPlayer();
    if (r_.IsMajor()) SetLastTurnStaycationers(GetStaycationers());
    m_eCivicCompletedThisTurn = GameCore::CivicTypes(-1);
    m_bGovernmentChangeConsidered = false;

    if (IsInAnarchy()
        && GameCore::Context::Globals::GetGame()->GetCurrentGameTurn() >= m_iAnarchyEndTurn.get()) {
        EndAnarchy();
        GameCore::Reporting::Event::Send(
            0x77838837u,
            static_cast<int>(m_pPlayer->GetID()));
        m_bCivicCompletedThisTurn = true;
        SetCurrentGovernment(m_ePostAnarchyGovernment.get());
    }

    GameCore::FixedPoint cultureThisTurn = GetCultureYield();
    cultureThisTurn = cultureThisTurn + m_xCulturalOverflow.get();
    m_xCulturalOverflow = GameCore::FixedPoint(0);
    const auto progressingCivic = GetProgressingCivic();
    if (progressingCivic == GameCore::CivicTypes(-1)) {
        m_bCivicCompletedThisTurn = true;
        m_xCulturalOverflow = cultureThisTurn;
    } else {
        ChangeCulturalProgress(progressingCivic, cultureThisTurn);
    }

    if (r_.IsMajor()) {
        RecordTourism();
        ApplyTourism();
        DistributeTourists();
        CheckForDominance();
        SetLastTurnTouristsTo(GetTouristsTo());
    }

    if (!m_bCivicCompletedThisTurn.get()) {
        if (m_pPlayer->GetEras().HasDarkAge()
            && GameCore::Game::Eras::Get().GetCurrentEraStartTurn()
                == GameCore::Context::Globals::GetGame()->GetCurrentGameTurn()) {
            m_bCivicCompletedThisTurn = true;
        }
        if (!m_bCivicCompletedThisTurn.get() && m_pPlayer->GetEras().HasGoldenAge()
            && GameCore::Game::Eras::Get().GetCurrentEraStartTurn()
                == GameCore::Context::Globals::GetGame()->GetCurrentGameTurn()) {
            m_bCivicCompletedThisTurn = true;
        }
    }

    ObsoletePolicies();
    CheckGovernmentNotifications();
    GameCore::Reporting::Notification::Send(
        r_.GetID(), 0xe1d3d3acu);
    GameCore::Reporting::Event::Send(
        0x80f1366du,
        static_cast<int>(r_.GetID()));
}

// Linux XP2 RVA 0x2a73c40
int Culture::GetTurnsLeftOnCurrentCivic() const {
    const auto civic = GetProgressingCivic();
    return civic == CivicTypes::NO_CIVIC ? -1 : GetTurnsLeft(civic);
}

// Linux XP2 RVA 0x2a73d00
int Culture::GetCultureCost(GameCore::CivicTypes eCivic) const {
    const auto index = Types::GetIndex(eCivic);
    return Game::Culture::Get().GetCivicCost(index, false);
}

// Linux XP2 RVA 0x2a79410
int Culture::GetTourismModifier() const {
    const int modifier = m_iTourismModifier.get();
    return modifier < -100 ? -100 : modifier;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2a743e0
GameCore::GovernmentTypes GameCore::Player::Culture::GetCurrentGovernment() const { return m_eCurrentGovernment.get(); }

// Linux XP2 RVA 0x2a72100
bool GameCore::Player::Culture::SetCurrentGovernment(GameCore::GovernmentTypes eGovernment) {
    const auto& governments = GameCore::Definitions::GetGovernmentDefinitions();
    const auto* government = governments.At(static_cast<unsigned int>(eGovernment));
    if (!government) return false;

    const auto previousGovernment = m_eCurrentGovernment.get();
    if (m_eCurrentGovernment != GameCore::GovernmentTypes(-1)) {
        GameCore::Context::Globals::GetGame()->GetSignals().OnGovernmentRetracted.Dispatch(
            m_pPlayer.edit(), m_eCurrentGovernment.get());
    }
    StorePreviousGovernmentPolicies();
    ClearPolicies(GameCore::GovernmentSlotTypes(-1));
    SetPolicyChangeMade(false);

    if (government->GetTier()) {
        const auto* tier = GameCore::Definitions::GetGovernmentTierDefinitions().Find(
            GameCore::Utilities::MakeHash(government->GetTier()));
        if (tier) {
            m_aLastGovernmentUsed.edit()[tier->GetCollectionIndex()] = eGovernment;
        }
    }

    int iAnarchyTurns = 0;
    if (m_eCurrentGovernment != eGovernment) {
        if (previousGovernment != GameCore::GovernmentTypes(-1)) {
            iAnarchyTurns = GetAnarchyTurns(eGovernment);
        }
        if (iAnarchyTurns > 0) {
            m_eCurrentGovernment = GameCore::GovernmentTypes(-1);
            m_ePostAnarchyGovernment = eGovernment;
            PlaceInAnarchy(iAnarchyTurns);
            GameCore::Context::Globals::GetGame()->GetSignals().OnAnarchyBegins.Dispatch(
                m_pPlayer.get(), eGovernment, previousGovernment, iAnarchyTurns);
            GameCore::Reporting::Event::Send(
                0x862d3681u,
                static_cast<int>(m_pPlayer->GetID()));
        } else {
            m_eCurrentGovernment = eGovernment;
            m_aiGovernmentUsageCount.edit()[static_cast<size_t>(eGovernment)] = 1;
        }

        m_iTurnAdopted = 0;
        if (const auto* game = GameCore::Context::Globals::GetGame()) {
            m_iTurnAdopted = game->GetCurrentGameTurn();
        }
    }

    if (iAnarchyTurns == 0) {
        BuildSlots(eGovernment);
        GameCore::Context::Globals::GetGame()->GetSignals().OnGovernmentEnacted.Dispatch(
            m_pPlayer.edit(), m_eCurrentGovernment.get());
    }
    GameCore::Reporting::Event::Send(
        0x90fb33e4u,
        static_cast<int>(GetPlayer().GetID()), static_cast<int>(m_eCurrentGovernment.get()));
    CheckGovernmentNotifications();
    return true;
}

// Linux XP2 RVA 0x2a75f10
int GameCore::Player::Culture::GetEnactPolicyCost(GameCore::PolicyTypes) const { return 0; }

namespace GameCore::Player {

// Linux XP2 RVA 0x2a73530
bool Culture::IsPolicyActive(PolicyTypes ePolicy) const {
    const int index = static_cast<int>(ePolicy);
    if (static_cast<uint>(index) < m_abPolicyIsInPlace.get().size()) return m_abPolicyIsInPlace.get()[index];
    return false;
}

// Linux XP2 RVA 0x2a76080
bool Culture::IsPolicyBanned(PolicyTypes ePolicy) const {
    const int index = static_cast<int>(ePolicy);
    if (static_cast<uint>(index) < m_abPolicyBanned.get().size()) return m_abPolicyBanned.get()[index];
    return false;
}

// Linux XP2 RVA 0x2a736e0
GameAttribute Culture::CalculateCultureYield(bool bIncludeSteps) const {
    GameAttribute cultureYield(bIncludeSteps, GameCore::FixedPoint(0), GameCore::FixedPoint(0));
    if (IsInAnarchy()) {
        cultureYield.Base().AddStep("LOC_PLAYER_YIELD_CULTURE_FROM_ANARCHY");
        return cultureYield;
    }

    const GameCore::Player::Cities& kPlayerCities = GetPlayer().GetCities();
    if (kPlayerCities.GetCount() != 0) {
        TrackedValue fromCities(bIncludeSteps, GameCore::FixedPoint(0));
        decltype(kPlayerCities.Begin()) cityIt;
        cityIt = kPlayerCities.Begin();
        for (; cityIt != kPlayerCities.End(); cityIt++) {
            const GameCore::City::Instance& kCity = *cityIt;
            fromCities.AddStep(kCity.GetYield(GameCore::YIELD_CULTURE),
                "LOC_PLAYER_YIELD_CULTURE_FROM_CITY", kCity.GetName());
        }
        cultureYield.Base().AddStep(std::move(fromCities),
            "LOC_PLAYER_YIELD_CULTURE_FROM_CITIES");
    }

    cultureYield.Base().AddStep(GetPlayer().GetReligion().GetYieldFromBeliefs(GameCore::YIELD_CULTURE),
        "LOC_PLAYER_YIELD_CULTURE_FROM_BELIEFS");
    cultureYield.Base().AddStep(GetPlayer().GetInfluence().GetYieldFromGivenTokens(GameCore::YIELD_CULTURE),
        "LOC_PLAYER_YIELD_CULTURE_FROM_TOKENS");
    cultureYield.Base().AddStep(GetPlayer().GetInfluence().GetYieldFromTributaries(GameCore::YIELD_CULTURE),
        "LOC_PLAYER_YIELD_CULTURE_FROM_TRIBUTARIES");
    cultureYield.Base().AddStep(GameCore::FixedPoint(
        GetPlayer().GetDiplomacy().CalculateYieldPerDelegation(GameCore::YIELD_CULTURE)),
        "LOC_PLAYER_YIELD_DELEGATIONS");
    cultureYield.Base().AddStep(GameCore::FixedPoint(
        GetPlayer().GetDiplomacy().CalculateYieldPerEmbassy(GameCore::YIELD_CULTURE)),
        "LOC_PLAYER_YIELD_EMBASSIES");
    cultureYield.Base().AddStep(GetCultureRateChange(),
        "LOC_PLAYER_YIELD_CULTURE_FROM_OTHER");

    cultureYield.Modifier().AddStep(
        GetPlayer().GetInfluence().GetYieldModifierFromTributaries(GameCore::YIELD_CULTURE),
        "LOC_PLAYER_YIELD_CULTURE_MODIFIER_FROM_TRIBUTARIES");
    cultureYield.Modifier().AddStep(
        GetPlayer().GetGreatPeoplePoints().GetYieldModifierFromEarnedGreatPeople(GameCore::YIELD_CULTURE),
        "LOC_PLAYER_YIELD_CULTURE_MODIFIER_FROM_EARNED_GREAT_PEOPLE");
    if (cultureYield.Value() != GameCore::FixedPoint(0)) {
        cultureYield.Modifier().AddStep(
            GameCore::FixedPoint(100) * GetPlayer().GetDiplomacy().GetCultureFromAlliances()
                / cultureYield.Value(),
            "LOC_PLAYER_YIELD_CULTURE_FROM_ALLIANCES");
    }
    return cultureYield;
}

// Linux XP2 RVA 0x2a723d0
FixedPoint Culture::GetCultureYield() const {
    return CalculateCultureYield(false).Value();
}

// Linux XP2 RVA 0x2a72420
CivicTypes Culture::GetProgressingCivic() const {
    const auto& queue = m_kCivicQueue.get();
    return queue.IsEmpty() ? CivicTypes(-1) : *queue.Front();
}

// Linux XP2 RVA 0x2a73680
void Culture::SetPolicyActive(PolicyTypes ePolicy, bool active) {
    const int index = static_cast<int>(ePolicy);
    if (static_cast<uint>(index) < m_abPolicyIsInPlace.get().size()) m_abPolicyIsInPlace.edit()[index] = active;
}

// Linux XP2 RVA 0x2a73c00
bool Culture::IsProgressingCivic(CivicTypes eCivic) const {
    const auto& queue = m_kCivicQueue.get();
    if (queue.IsEmpty()) return false;
    return *queue.Front() == eCivic;
}

// Linux XP2 RVA 0x2a73c60
int Culture::GetTurnsLeft(CivicTypes eCivic, FixedPoint xScrollsPerTurn) const {
    if (eCivic == CivicTypes(-1)) return -1;
    const int cost = GetCultureCost(eCivic);
    FixedPoint progress = GetCulturalProgress(eCivic);
    progress = progress + m_xCulturalOverflow.get();
    return Utilities::ComputeTurnsLeft(cost, progress, xScrollsPerTurn);
}

// Linux XP2 RVA 0x2a743f0
bool Culture::CanChangeGovernment(GovernmentTypes eGovernment) const {
    return Definitions::GetGovernmentDefinitions().At(static_cast<uint>(eGovernment)) &&
           GetCurrentGovernment() != eGovernment && IsGovernmentUnlocked(eGovernment);
}

// Linux XP2 RVA 0x2a74440
bool Culture::IsGovernmentUnlocked(GovernmentTypes eGovernment) const {
    if (HasGovernment(eGovernment)) return true;
    const auto* government = Definitions::GetGovernmentDefinitions().At(static_cast<uint>(eGovernment));
    const auto* civic = government->GetPrereqCivicReference();
    if (civic) return HasCivic(CivicTypes(civic->GetCollectionIndex()));
    return true;
}

// Linux XP2 RVA 0x2a74490
bool Culture::CanChangeGovernmentAtAll() const {
    int any = 0;
    for (const auto* government : Definitions::GetGovernmentDefinitions()) {
        any += CanChangeGovernment(GovernmentTypes(government->GetCollectionIndex()));
    }
    return any == 0 ? false : true;
}

// Linux XP2 RVA 0x2a74880
void Culture::SetPolicyChangeMade(bool bNewValue) {
    auto * game = Context::Globals::GetGame();
    if (bNewValue) m_iTurnLastPolicyChange = game->GetCurrentGameTurn();
    else m_iTurnLastPolicyChange = -1;
}

// Linux XP2 RVA 0x2a748d0
int Culture::GetAnarchyTurns(GovernmentTypes eGovernment) const {
    const uint useCount = GetGovernmentUsageCount(eGovernment);
    if (useCount) return static_cast<int>(Context::Globals::GetParameters()->GOVERNMENT_BASE_ANARCHY_TURNS() + useCount);
    return 0;
}

// Linux XP2 RVA 0x2a74900
void Culture::PlaceInAnarchy(int iDuration) {
    m_iAnarchyEndTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    m_iAnarchyEndTurn += iDuration;
}

// Linux XP2 RVA 0x2a74de0
int Culture::GetNumPolicySlotsOpen() const {
    if (!GetNumPolicySlots()) return 0;
    int count = 0;
    for (const auto& slot : m_aActivePolicies.get()) if (slot.m_ePolicyType == PolicyTypes(-1)) ++count;
    return count;
}

// Linux XP2 RVA 0x2a750f0
void Culture::SetGovernmentChangeConsidered(bool bNewValue) {
    if (m_bGovernmentChangeConsidered == bNewValue) return;
    m_bGovernmentChangeConsidered = bNewValue;
    if (bNewValue) Processor::UpdateEndTurnBlockingState(EditPlayer());
}

// Linux XP2 RVA 0x2a75120
int Culture::GetNumPolicySlots() const {
    return GetCurrentGovernment() == GovernmentTypes(-1) ? 0 : static_cast<int>(m_aActivePolicies.get().size());
}

// Linux XP2 RVA 0x2a75150
int Culture::GetNumPolicySlotsSpecificType(GovernmentSlotTypes eGovernmentSlot) const {
    if (GetCurrentGovernment() == GovernmentTypes(-1)) return 0;
    int count = 0;
    for (const auto& slot : m_aActivePolicies.get()) if (slot.m_eSlotType == eGovernmentSlot) ++count;
    return count;
}

// Linux XP2 RVA 0x2a751b0
void Culture::SetModifiedPolicySlot(GovernmentSlotTypes eGovSlot, bool bAddSlot) {
    GovernmentSlot slot;
    slot.m_eSlotType = eGovSlot;
    slot.m_ePolicyType = PolicyTypes(-1);
    if (bAddSlot) m_aModifiedSlots.edit().push_back(slot);
    else m_aModifiedRemovedSlots.edit().push_back(slot);
    StorePreviousGovernmentPolicies();
    ClearPolicies(GovernmentSlotTypes(-1));
    BuildSlots(m_eCurrentGovernment.get());
    SetPolicyChangeMade(false);
    SetCivicCompletedThisTurn(true);
}

// Linux XP2 RVA 0x2a75290
void Culture::RemoveModifiedPolicySlot(GovernmentSlotTypes eGovSlot, bool bAddSlot) {
    if (eGovSlot == GovernmentSlotTypes(-1)) return;
    if (bAddSlot) {
        for (auto it = m_aModifiedSlots.edit().begin(); it != m_aModifiedSlots.edit().end(); ++it) {
            if (it->m_eSlotType == eGovSlot) {
                m_aModifiedSlots.edit().erase(it);
                break;
            }
        }
    } else {
        for (auto it = m_aModifiedRemovedSlots.edit().begin(); it != m_aModifiedRemovedSlots.edit().end(); ++it) {
            if (it->m_eSlotType == eGovSlot) {
                m_aModifiedRemovedSlots.edit().erase(it);
                break;
            }
        }
    }
    ClearPolicies(eGovSlot);
    SetCurrentGovernment(m_eCurrentGovernment.get());
}

// Linux XP2 RVA 0x2a75370
void Culture::SetReplacedPolicySlot(GovernmentSlotTypes eReplacedSlot, GovernmentSlotTypes eAddedSlot, bool bReplacesAll) {
    GovernmentSlotReplacement replacement;
    replacement.m_eReplacedSlotType = eReplacedSlot;
    replacement.m_eAddedSlotType = eAddedSlot;
    replacement.m_bReplacesAll = bReplacesAll;
    m_aReplacedSlots.edit().push_back(replacement);
    ClearPolicies(GovernmentSlotTypes(-1));
    if (m_eCurrentGovernment != GovernmentTypes(-1)) SetCurrentGovernment(m_eCurrentGovernment.get());
}

// Linux XP2 RVA 0x2a753e0
void Culture::RemoveReplacedPolicySlot(GovernmentSlotTypes eReplacedSlot, GovernmentSlotTypes eAddedSlot) {
    if (eReplacedSlot == GovernmentSlotTypes(-1) || eAddedSlot == GovernmentSlotTypes(-1)) return;
    ClearPolicies(GovernmentSlotTypes(-1));
    for (auto it = m_aReplacedSlots.edit().begin(); it != m_aReplacedSlots.edit().end();) {
        if (it->m_eReplacedSlotType == eReplacedSlot && it->m_eAddedSlotType == eAddedSlot) it = m_aReplacedSlots.edit().erase(it);
        else ++it;
    }
    if (m_eCurrentGovernment != GovernmentTypes(-1)) SetCurrentGovernment(m_eCurrentGovernment.get());
}

// Linux XP2 RVA 0x2a75b20
bool Culture::HasPolicy(PolicyTypes ePolicy) const {
    const int index = static_cast<int>(ePolicy);
    if (index >= 0 && index < static_cast<int>(Definitions::GetPolicyDefinitions().size())) return m_abPolicyUnlocked.get()[index];
    return false;
}

// Linux XP2 RVA 0x2a75bc0
void Culture::UnlockPolicy(PolicyTypes ePolicy) {
    const int index = static_cast<int>(ePolicy);
    if (!HasPolicy(ePolicy) && Definitions::GetPolicyDefinitions().At(static_cast<uint>(index))) m_abPolicyUnlocked.edit()[index] = true;
}

// Linux XP2 RVA 0x2a75c10
void Culture::LockPolicy(PolicyTypes ePolicy) {
    const int index = static_cast<int>(ePolicy);
    if (HasPolicy(ePolicy)) {
        if (Definitions::GetPolicyDefinitions().At(static_cast<uint>(index))) m_abPolicyUnlocked.edit()[index] = false;
    }
}

// Linux XP2 RVA 0x2a75c60
void Culture::UnlockGovernment(GovernmentTypes eGovernment) {
    const int index = static_cast<int>(eGovernment);
    if (!IsGovernmentUnlocked(eGovernment) && Definitions::GetGovernmentDefinitions().At(static_cast<uint>(index))) {
        m_abGovernmentUnlocked.edit()[index] = true;
    }
}

// Linux XP2 RVA 0x2a75dd0
int Culture::GetNumPoliciesUnlocked() const {
    int count = 0;
    for (const auto* policy : Definitions::GetPolicyDefinitions()) {
        if (IsPolicyUnlocked(PolicyTypes(policy->GetCollectionIndex()))) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2a75f20
PolicyTypes Culture::GetSlotPolicy(int iSlotIndex) const {
    const auto& slots = m_aActivePolicies.get();
    if (iSlotIndex >= static_cast<int>(slots.size())) return PolicyTypes(-1);
    return slots[static_cast<size_t>(iSlotIndex)].m_ePolicyType;
}

// Linux XP2 RVA 0x2a75f60
GovernmentSlotTypes Culture::GetSlotType(int iSlotIndex) const {
    const auto& slots = m_aActivePolicies.get();
    if (iSlotIndex >= static_cast<int>(slots.size())) return GovernmentSlotTypes(-1);
    return slots[static_cast<size_t>(iSlotIndex)].m_eSlotType;
}

// Linux XP2 RVA 0x2a774c0
bool Culture::ChangeCurrentCulturalProgress(FixedPoint xChange) {
    return ChangeCulturalProgress(GetProgressingCivic(), xChange);
}

// Linux XP2 RVA 0x2a77500
int Culture::GetPercentCompleteAllCivics() const {
    const auto& culture = Game::Culture::Get();
    const auto total = culture.GetNumCivics();
    if (!total) return 100;
    uint owned = 0;
    for (auto civic : culture) if (HasCivic(civic)) ++owned;
    if (owned > total) return 100;
    return static_cast<int>(owned * 100) / static_cast<int>(total);
}

// Linux XP2 RVA 0x2a77590
int Culture::GetNumCivicsCompleted(bool bIncludeRepeatedCivics) const {
    uint count = 0;
    const auto& civics = Definitions::GetCivicDefinitions();
    for (auto it = civics.begin(); it != civics.end(); ++it) {
        const auto* civic = *it;
        if (HasCivic(CivicTypes(civic->GetCollectionIndex()))) ++count;
    }
    if (bIncludeRepeatedCivics) count += m_iNumCivicsRepeated.get();
    return static_cast<int>(count);
}

// Linux XP2 RVA 0x2a776e0
void Culture::ReverseBoost(CivicTypes eCivic) {
    const auto index = Types::GetIndex(eCivic);
    m_abBoostTriggered.edit()[static_cast<int>(index)] = false;
    SetCulturalProgress(CivicTypes(index), FixedPoint(0));
}

// Linux XP2 RVA 0x2a78350
bool Culture::HasFeaturesModifiedUnlock(FeatureTypes eFeature) const {
    for (const auto& entry : m_aUnlockFeatures.get()) {
        if (entry.m_eFeature == eFeature && GetPlayer().GetCulture().HasCivic(entry.m_eCivic)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a78410
void Culture::SetFeatureModifiedUnlock(FeatureTypes eFeature, CivicTypes eCivic) {
    FeatureUnlock entry;
    entry.m_eFeature = eFeature;
    entry.m_eCivic = eCivic;
    m_aUnlockFeatures.edit().push_back(entry);
}

// Linux XP2 RVA 0x2a78460
bool Culture::CivicUnlocksGovernment(CivicTypes eCivic) const {
    const auto& governments = Definitions::GetGovernmentDefinitions();
    auto it = governments.begin();
    const auto end = governments.end();
    for (; it != end; ++it) {
        if ((*it)->GetPrereqCivicReference() &&
            CivicTypes((*it)->GetPrereqCivicReference()->GetCollectionIndex()) == eCivic) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a784d0
bool Culture::PolicyChangeMade() const {
    return Context::Globals::GetGame()->GetCurrentGameTurn() == m_iTurnLastPolicyChange.get();
}

// Linux XP2 RVA 0x2a784f0
bool Culture::GovernmentChangeMade() const {
    return Context::Globals::GetGame()->GetCurrentGameTurn() == GetTurnAdopted();
}

// Linux XP2 RVA 0x2a790d0
void Culture::ChangeTourismOn(PlayerTypes ePlayer, FixedPoint xValue) {
    const int index = static_cast<int>(ePlayer);
    if (index >= 0 && index < 22) m_axTourismOn.edit()[index] = m_axTourismOn.get()[index] + xValue;
}

// Linux XP2 RVA 0x2a79490
void Culture::OnPlayerEraChanged(Instance * player, EraTypes eraType) {
    if (player->GetID() == GetPlayer().GetID()) {
        const int count = m_iNumRandomCivicBoostsOnNewEra.get();
        if (count > 0) GrantRandomBoostsByEra(count, eraType, eraType);
    }
}

// Linux XP2 RVA 0x2a79a80
FixedPoint Culture::GetTourismNationalParksModifier() const {
    FixedPoint result(1);
    const auto* modifier = &m_xTourismNationalParksModifier.get();
    if (*modifier > FixedPoint(0)) result = result * (FixedPoint(100) + *modifier) / FixedPoint(100);
    return result;
}

// Linux XP2 RVA 0x2a7c070
bool Culture::HasSlotForGreatWork(GreatWorkListIndex iIndex, CityID * pCityId, BuildingTypes * pBuilding) const {
    const auto& cities = GetPlayer().GetCities();
    for (auto it = cities.Begin(); it != cities.End(); ++it) {
        if (it->GetBuildings().CanAddGreatWork(iIndex, pBuilding)) {
            if (pCityId) *pCityId = it->GetComponentID();
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2a7c4f0
bool Culture::ReceiveGreatWork(GreatWorkListIndex iIndex) {
    auto& cities = EditPlayer().EditCities();
    for (auto it = cities.Begin(); it != cities.End(); ++it) {
        auto& buildings = it->EditBuildings();
        if (buildings.CanAddGreatWork(iIndex, nullptr)) {
            buildings.AddGreatWork(iIndex);
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2a7c5c0
void Culture::GetGreatWorksInCity(uint cityID, Culture::GreatWorkList & kList) const {
    const auto* city = GetPlayer().GetCities().Find(cityID);
    if (city) city->GetBuildings().GetGreatWorks(kList, GreatWorkObjectTypes(-1));
}

// Linux XP2 RVA 0x2a7c630
int Culture::GetOtherGovernmentIntoleranceModifier(GovernmentTypes GovA, GovernmentTypes GovB) const {
    if (GovA != GovB) {
        const auto& definitions = Definitions::GetGovernmentDefinitions();
        if (definitions.At(static_cast<uint>(GovA))->GetGovernmentSlotsReference().GetCount() == definitions.At(static_cast<uint>(GovB))->GetGovernmentSlotsReference().GetCount()) return m_iOtherGovernmentIntoleranceModifier.get();
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2a7c6a0
void Culture::AddTourismIntoFavor(int iTourism, int iFavor) {
    TourismIntoFavor entry;
    entry.m_iTourism = iTourism;
    entry.m_iFavor = iFavor;
    m_aTourismIntoFavor.edit().push_back(entry);
}

// Linux XP2 RVA 0x2a7c6f0
void Culture::RemoveTourismIntoFavor(int iTourism, int iFavor) {
    auto entries = m_aTourismIntoFavor.get();
    m_aTourismIntoFavor.edit().clear();
    for (const auto& entry : entries) {
        if (entry.m_iTourism != iTourism || entry.m_iFavor != iFavor) m_aTourismIntoFavor.edit().push_back(entry);
    }
}

// Linux XP2 RVA 0x2a7c9a0
int Culture::CalcFavorPerTurnFromCurrentPolicies() const {
    int total = 0;
    for (int i = 0; i < static_cast<int>(m_aActivePolicies.get().size()); ++i) {
        total += GetFavorPerTurnFromPolicy(m_aActivePolicies.get()[i].m_ePolicyType);
    }
    return total;
}

// Linux XP2 RVA 0x2a73d20
FixedPoint Culture::GetCulturalProgress(CivicTypes eCivic) const {
    const auto& values = m_axCulturalProgress.get();
    if (eCivic == CivicTypes(-1) || static_cast<uint>(eCivic) >= values.size() || !Game::Culture::Get().HasCivic(eCivic)) return FixedPoint(0);
    return values[static_cast<int>(Types::GetIndex(eCivic))];
}

// Linux XP2 RVA 0x2a73e70
bool Culture::HasCivic(CivicTypes eCivic) const {
    const auto& values = m_abHasCivic.get();
    if (eCivic == CivicTypes(-1) || static_cast<uint>(eCivic) >= values.size() || !Game::Culture::Get().HasCivic(eCivic)) return false;
    return values[static_cast<int>(Types::GetIndex(eCivic))];
}

// Linux XP2 RVA 0x2a76710
bool Culture::HasBoostBeenTriggered(CivicTypes eCivic) const {
    const auto& values = m_abBoostTriggered.get();
    if (eCivic == CivicTypes(-1) || static_cast<uint>(eCivic) >= values.size() || !Game::Culture::Get().HasCivic(eCivic)) return false;
    return values[static_cast<int>(Types::GetIndex(eCivic))];
}

// Linux XP2 RVA 0x2a7ca10
void Culture::SetFavorPerTurnFromBuilding(BuildingTypes eBuilding, int iFavor) {
    if (eBuilding == BuildingTypes(-1)) return;
    for (auto& row : m_aBuildingFavorList.edit()) {
        if (row.m_eBuilding == eBuilding) {
            row.m_iFavorPerTurn = iFavor;
            return;
        }
    }
    BuildingFavor row;
    row.m_eBuilding = eBuilding;
    row.m_iFavorPerTurn = iFavor;
    m_aBuildingFavorList.edit().push_back(row);
}

// Linux XP2 RVA 0x2a7cab0
int Culture::GetFavorPerTurnFromBuilding(BuildingTypes eBuilding) const {
    if (eBuilding == BuildingTypes(-1)) return 0;
    for (const auto& row : m_aBuildingFavorList.get()) {
        if (row.m_eBuilding == eBuilding) return row.m_iFavorPerTurn;
    }
    return 0;
}

// Linux XP2 RVA 0x2a7c890
void Culture::SetFavorPerTurnFromPolicy(PolicyTypes ePolicy, int iFavor) {
    if (ePolicy == PolicyTypes(-1)) return;
    for (auto& row : m_aPolicyFavorList.edit()) {
        if (row.m_ePolicy == ePolicy) {
            row.m_iFavorPerTurn = iFavor;
            return;
        }
    }
    PolicyFavor row;
    row.m_ePolicy = ePolicy;
    row.m_iFavorPerTurn = iFavor;
    m_aPolicyFavorList.edit().push_back(row);
}

// Linux XP2 RVA 0x2a7c930
int Culture::GetFavorPerTurnFromPolicy(PolicyTypes ePolicy) const {
    if (ePolicy == PolicyTypes(-1)) return 0;
    for (const auto& row : m_aPolicyFavorList.get()) {
        if (row.m_ePolicy == ePolicy) return row.m_iFavorPerTurn;
    }
    return 0;
}

// Linux XP2 RVA 0x2a7ccc0
void Culture::ChangeGreatWorkObjectTourismModifier(GreatWorkObjectTypes eGreatWorkObjectType, int iModDelta) {
    if (eGreatWorkObjectType == GreatWorkObjectTypes(-1)) return;
    for (auto& row : m_aGreatWorkObjectTourismModifiers.edit()) {
        if (row.m_eGreatWorkObjectType == eGreatWorkObjectType) {
            row.m_iTourismMod = static_cast<int>(static_cast<uint>(row.m_iTourismMod) + iModDelta);
            return;
        }
    }
}

// Linux XP2 RVA 0x2a7cd90
void Culture::SetGreatWorkObjectNoTourism(GreatWorkObjectTypes eGreatWorkObjectType, bool bNoTourism) {
    if (eGreatWorkObjectType == GreatWorkObjectTypes(-1)) return;
    for (auto& row : m_aGreatWorkObjectTourismModifiers.edit()) {
        if (row.m_eGreatWorkObjectType == eGreatWorkObjectType) {
            row.m_bNoTourism = bNoTourism;
            return;
        }
    }
}

// Linux XP2 RVA 0x2a7cd20
int Culture::GetGreatWorkObjectTourismModifier(GreatWorkObjectTypes eGreatWorkObjectType) const {
    if (eGreatWorkObjectType == GreatWorkObjectTypes(-1)) return 0;
    for (const auto& row : m_aGreatWorkObjectTourismModifiers.get()) {
        if (row.m_eGreatWorkObjectType == eGreatWorkObjectType) return row.m_iTourismMod;
    }
    return 0;
}

// Linux XP2 RVA 0x2a7cdf0
bool Culture::GetGreatWorkObjectNoTourism(GreatWorkObjectTypes eGreatWorkObjectType) const {
    if (eGreatWorkObjectType == GreatWorkObjectTypes(-1)) return false;
    for (const auto& row : m_aGreatWorkObjectTourismModifiers.get()) {
        if (row.m_eGreatWorkObjectType == eGreatWorkObjectType) return row.m_bNoTourism;
    }
    return false;
}

namespace Detail {

int TouristsAt(const eastl::vector<TourismLocation>& locations, int iPlotIndex) {
    for (const auto& location : locations) {
        if (location.m_iPlotIndex == iPlotIndex)
            return location.m_aTouristCounts.size() ? location.m_aTouristCounts[0].m_iTouristCount : 0;
    }
    return 0;
}

} // namespace Detail

// Linux XP2 RVA 0x2a79df0
int Culture::GetTouristsAt(int iPlotIndex) const {
    const auto& locations = m_aTourismLocations.get();
    const auto found = eastl::find_if(locations.begin(), locations.end(), [&iPlotIndex](TourismLocation entry) {
        return entry.m_iPlotIndex == iPlotIndex;
    });
    return found != locations.end() && found->m_aTouristCounts.size()
        ? found->m_aTouristCounts[0].m_iTouristCount : 0;
}

// Linux XP2 RVA 0x2a79c70
void Culture::AddTourismAtPlot(int plot, int tourism) {
    const unsigned percent = 100u + GetPlayer().GetCulture().GetTourismModifier();
    const int amount = static_cast<int>(percent * tourism) / 100;
    auto last = m_aTourismLocations.edit().end();
    auto found = eastl::find_if(m_aTourismLocations.edit().begin(), last, [&plot](TourismLocation entry) {
        return entry.m_iPlotIndex == plot;
    });
    if (found != m_aTourismLocations.edit().end()) {
        found->m_iLifetimeTourism = static_cast<int>(static_cast<unsigned>(found->m_iLifetimeTourism) + amount);
    } else {
        TourismLocation entry;
        entry.m_iPlotIndex = plot;
        entry.m_iLifetimeTourism = amount;
        entry.m_aTouristCounts.clear();
        m_aTourismLocations.edit().push_back(entry);
    }
}

// Linux XP2 RVA 0x2a78050
bool Culture::HasCivicsFor(GameCore::BuildingTypes building) const {
    const auto& kCivics = Definitions::GetCivicDefinitions();
    const auto& buildingInfo =
        Definitions::GetBuildingDefinitions().At(static_cast<uint>(building));
    if (buildingInfo && buildingInfo->GetPrereqCivic() != nullptr) {
        uint prereqHash = GameCore::Utilities::MakeHash(buildingInfo->GetPrereqCivic());
        auto it = std::find_if(kCivics.begin(), kCivics.end(),
            [&prereqHash](const Definition::Civic* const& prereq) {
                return prereq->GetTypeHash() == prereqHash;
            });
        if (it != kCivics.end()) {
            return HasCivic(static_cast<GameCore::CivicTypes>((*it)->GetCollectionIndex()));
        }
    }
    return buildingInfo != nullptr;
}

// Linux XP2 RVA 0x2a78250
bool Culture::HasCivicsFor(GameCore::DistrictTypes district) const {
    const auto& kCivics = Definitions::GetCivicDefinitions();
    const auto& districtInfo =
        Definitions::GetDistrictDefinitions().At(static_cast<uint>(district));
    if (districtInfo && districtInfo->GetPrereqCivic() != nullptr) {
        uint prereqHash = GameCore::Utilities::MakeHash(districtInfo->GetPrereqCivic());
        auto it = std::find_if(kCivics.begin(), kCivics.end(),
            [&prereqHash](const Definition::Civic* const& prereq) {
                return prereq->GetTypeHash() == prereqHash;
            });
        if (it != kCivics.end()) {
            return HasCivic(static_cast<GameCore::CivicTypes>((*it)->GetCollectionIndex()));
        }
    }
    return districtInfo != nullptr;
}

// Linux XP2 RVA 0x2a73140
void Culture::ObsoletePolicies() {
    auto* pGame = GameCore::Context::Globals::GetGame();
    const bool hasDarkAge = m_pPlayer->GetEras().HasDarkAge();
    const bool hasGoldenAge = m_pPlayer->GetEras().HasGoldenAge();
    const auto& policyDefinitions = GameCore::Definitions::GetPolicyDefinitions();
    const auto& policyXP1Definitions = GameCore::Definitions::GetPolicy_XP1Definitions();
    const auto& eraDefinitions = GameCore::Definitions::GetEraDefinitions();
    for (int slotIndex = 0; slotIndex < static_cast<int>(m_aActivePolicies.get().size()); ++slotIndex) {
        const auto ePolicy = m_aActivePolicies.get()[static_cast<size_t>(slotIndex)].m_ePolicyType;
        if (ePolicy == GameCore::PolicyTypes(-1)) continue;
        if (IsPolicyActive(ePolicy) && IsPolicyObsolete(ePolicy)) {
            SetPolicyActive(ePolicy, false);
            m_aActivePolicies.edit()[static_cast<size_t>(slotIndex)].m_ePolicyType =
                GameCore::PolicyTypes(-1);
            pGame->GetSignals().OnPolicyObsoleted.Dispatch(
                m_pPlayer.edit(), ePolicy);
            GameCore::Reporting::Event::Send(
                0xd127ff37u,
                static_cast<int>(GetPlayer().GetID()), static_cast<int>(ePolicy));
        }
        const auto* policy = policyDefinitions.At(static_cast<unsigned int>(ePolicy));
        const auto* policyXP1 = policyXP1Definitions.Find(policy->GetPolicyTypeHash());
        if (!policyXP1) continue;
        if ((policyXP1->IsRequiresDarkAge() && !hasDarkAge
                && !static_cast<bool>(m_pPlayer->GetDynamicProperties().GetVariant(0x45c5bd3eu)))
            || (policyXP1->IsRequiresGoldenAge() && !hasGoldenAge)) {
            SetPolicyActive(ePolicy, false);
            m_aActivePolicies.edit()[static_cast<size_t>(slotIndex)].m_ePolicyType =
                GameCore::PolicyTypes(-1);
            pGame->GetSignals().OnPolicyObsoleted.Dispatch(
                m_pPlayer.edit(), ePolicy);
            GameCore::Reporting::Event::Send(
                0xd127ff37u,
                static_cast<int>(GetPlayer().GetID()), static_cast<int>(ePolicy));
        }
        if (policyXP1->GetMaximumGameEraReference()) {
            const auto* currentEra = eraDefinitions.Find(
                static_cast<unsigned int>(GameCore::Game::Eras::Get().GetCurrentEra()));
            if (currentEra && policyXP1->GetMaximumGameEraReference()->GetChronologyIndex()
                    < currentEra->GetChronologyIndex()) {
                SetPolicyActive(ePolicy, false);
                m_aActivePolicies.edit()[static_cast<size_t>(slotIndex)].m_ePolicyType =
                    GameCore::PolicyTypes(-1);
                pGame->GetSignals().OnPolicyObsoleted.Dispatch(
                    m_pPlayer.edit(), ePolicy);
                GameCore::Reporting::Event::Send(
                    0xd127ff37u,
                    static_cast<int>(GetPlayer().GetID()), static_cast<int>(ePolicy));
            }
        }
    }
}

// Linux XP2 RVA 0x2a73ed0
void Culture::SetProgressingCivic(GameCore::CivicTypes eCivic, InsertMode eWhere) {
    eCivic = GameCore::Types::GetIndex(eCivic);
    const auto* civic = GameCore::Definitions::GetCivicDefinitions().At(
        static_cast<unsigned int>(eCivic));
    if (!civic || !GameCore::Game::Culture::Get().HasCivic(eCivic)) return;

    bool bFrontChanged = false;
    bool bQueueChanged = false;
    const bool bCanSetProgressing = !HasCivic(eCivic) || civic->IsRepeatable();
    if (eWhere == EXCLUSIVE) {
        if (m_kCivicQueue.get().IsEmpty()) {
            if (bCanSetProgressing) {
                m_kCivicQueue.edit().PushBack(eCivic);
                bFrontChanged = bQueueChanged = true;
            }
        } else if (*m_kCivicQueue.get().GetAt(0) == eCivic) {
            if (m_kCivicQueue.get().GetSize() != 1) {
                m_kCivicQueue.edit().Clear();
                m_kCivicQueue.edit().PushBack(eCivic);
                bQueueChanged = true;
            }
        } else if (bCanSetProgressing) {
            m_kCivicQueue.edit().Clear();
            m_kCivicQueue.edit().PushBack(eCivic);
            bFrontChanged = bQueueChanged = true;
        }
    } else if (eWhere == APPEND) {
        if (bCanSetProgressing) {
            if (!m_kCivicQueue.get().Contains(eCivic)) {
                m_kCivicQueue.edit().PushBack(eCivic);
                bQueueChanged = true;
                bFrontChanged = m_kCivicQueue.get().GetSize() == 1;
            }
        }
    } else if (eWhere == PREPEND && bCanSetProgressing) {
        if (!m_kCivicQueue.get().IsEmpty()) {
            if (*m_kCivicQueue.get().GetAt(0) != eCivic) {
                m_kCivicQueue.edit().RemoveByValue(eCivic);
                m_kCivicQueue.edit().PushFront(eCivic);
                bFrontChanged = bQueueChanged = true;
            }
        } else {
            m_kCivicQueue.edit().PushFront(eCivic);
            bFrontChanged = bQueueChanged = true;
        }
    }

    if (bFrontChanged) {
        GameCore::Reporting::Event::Send(
            0xc5613042u,
            static_cast<int>(GetPlayer().GetID()), static_cast<int>(eCivic));
    }
    if (!bQueueChanged) return;
    GameCore::Reporting::Event::Send(
        0xac2769a3u, static_cast<int>(GetPlayer().GetID()));

}

// Linux XP2 RVA 0x2a74130
void Culture::SetProgressingCivic(const CivicQueue& kCivics, InsertMode eWhere) {
    bool bFrontChanged = false;
    bool bQueueChanged = false;
    if (eWhere == EXCLUSIVE) {
        if (kCivics != m_kCivicQueue.get()) {
            if (m_kCivicQueue.get().GetSize() != 0) {
                bFrontChanged = kCivics.GetSize() == 0 ||
                    *kCivics.GetAt(0) != *m_kCivicQueue.get().GetAt(0);
            } else {
                bFrontChanged = kCivics.GetSize() != 0;
            }
            m_kCivicQueue.edit().Clear();
            m_kCivicQueue.edit().PushBack(kCivics);
            bQueueChanged = true;
        }
    } else if (eWhere == APPEND) {
        if (kCivics != m_kCivicQueue.get()) {
            // XP2 probes both fronts but always reports a change on append.
            if (m_kCivicQueue.get().GetSize())
                static_cast<void>(m_kCivicQueue.get().GetAt(0));
            CivicQueue civicsList;
            civicsList.PushBack(kCivics);
            civicsList.Remove(m_kCivicQueue.get());
            m_kCivicQueue.edit().PushBack(civicsList);
            const auto eNewFront = m_kCivicQueue.get().GetSize()
                ? *m_kCivicQueue.get().GetAt(0) : GameCore::CivicTypes(-1);
            static_cast<void>(eNewFront);
            bFrontChanged = true;
            bQueueChanged = true;
        }
    } else if (eWhere == PREPEND) {
        if (kCivics != m_kCivicQueue.get()) {
            const GameCore::CivicTypes ePrevFront = m_kCivicQueue.get().GetSize()
                ? *m_kCivicQueue.get().GetAt(0) : GameCore::CivicTypes(-1);
            m_kCivicQueue.edit().Remove(kCivics);
            m_kCivicQueue.edit().PushFront(kCivics);
            const GameCore::CivicTypes eNewFront = m_kCivicQueue.get().GetSize()
                ? *m_kCivicQueue.get().GetAt(0) : GameCore::CivicTypes(-1);
            bFrontChanged = eNewFront != ePrevFront;
            bQueueChanged = true;
        }
    }

    if (bFrontChanged) {
        GameCore::Reporting::Event::Send(
            0xc5613042u,
            static_cast<int>(GetPlayer().GetID()), m_kCivicQueue.get().GetSize()
                ? static_cast<int>(*m_kCivicQueue.get().GetAt(0)) : -1);
    }
    if (bQueueChanged) {
        GameCore::Reporting::Event::Send(
            0xac2769a3u, static_cast<int>(GetPlayer().GetID()));
    }
}

// Linux XP2 RVA 0x2a79f20
int Culture::GetTourismAt(int iPlotIndex, Localization::String * pkDetailsString) const {
    bool bOutputtingString = pkDetailsString != nullptr;
    Localization::String szTitleString("");
    Localization::String szTourismInfoString("");
    int iReturnValue = 0;
    const GameCore::PlotCoord kLocation =
        GameCore::Context::Globals::GetMap()->GetPlot(iPlotIndex)->GetLocation();
    const GameCore::Map::Plot::Instance * pkPlot =
        GameCore::Context::Globals::GetMap()->GetPlot(iPlotIndex);
    if (pkPlot->GetOwner() == GameCore::PlayerTypes(-1)) return 0;

    GameCore::Player::Instance & kPlayer =
        GameCore::Context::Globals::GetPlayer(pkPlot->GetOwner());
    const int iModifier = GetTourismModifier();
    const GameCore::DistrictTypes eDistrict = pkPlot->GetCityAttributes().GetDistrictType();
    const GameCore::ImprovementTypes eImprovement = pkPlot->GetImprovementType();
    const GameCore::FeatureTypes eFeature = pkPlot->GetFeatureType();

    if (eDistrict != GameCore::DistrictTypes(-1)) {
        const GameCore::City::Instance * pkCityInstance = GameCore::City::CManager::GetCity(
            pkPlot->GetCityAttributes().GetOwningCity());
        if (pkCityInstance) {
            const GameCore::District::Instance * pkDistrict =
                pkCityInstance->GetDistricts().GetDistrictAt(kLocation);
            if (pkDistrict) {
                ::Types::Vector<GameCore::BuildingTypes, ::Types::LinearAlloc::Default<1, 0> > aBldgs;
                pkCityInstance->GetBuildings().GetBuildingsAtLocation(iPlotIndex, aBldgs);
                if (GameCore::Definitions::GetDistrictDefinitions().At(
                        static_cast<unsigned int>(eDistrict))->IsInternalOnly()
                    && aBldgs.size() > 0) {
                    szTitleString = Localization::Lookup("LOC_TOURISM_LENS_TITLE");
                    szTitleString << GameCore::Definitions::GetBuildingDefinitions().At(
                        static_cast<unsigned int>(aBldgs[0]))->GetName();
                    szTourismInfoString = Localization::Lookup("LOC_TOURISM_LENS_WONDER_TOOLTIP");
                } else {
                    szTitleString = Localization::Lookup("LOC_TOURISM_LENS_TITLE");
                    szTitleString << pkDistrict->GetName();
                    szTourismInfoString = Localization::Lookup("LOC_TOURISM_LENS_DISTRICT_TOOLTIP");
                }

                if (GameCore::Definitions::GetDistrictDefinitions().At(
                        static_cast<unsigned int>(eDistrict))->IsAllowsHolyCity()
                    && kPlayer.GetReligion().GetHolyCity()
                    && kPlayer.GetReligion().GetHolyCity()->GetID() == pkCityInstance->GetID()) {
                    if (kPlayer.GetReligion().GetReligionCreated()) {
                        int iTourism =
                            GameCore::Context::Globals::GetParameters()->TOURISM_FROM_HOLY_CITY();
                        iTourism = iTourism * (100 + iModifier) / 100;
                        iReturnValue += iTourism;
                        Localization::String szTemp(szTourismInfoString);
                        szTourismInfoString = Localization::Lookup("LOC_TOURISM_LENS_HOLY_CITY_LINE_TOOLTIP");
                        szTourismInfoString << szTemp;
                        szTourismInfoString << kPlayer.GetReligion().GetReligionCreated()->GetName().c_str();
                        szTourismInfoString << iTourism;
                    }
                }

                int iDistrictTourism = pkDistrict->GetTourismChange();
                if (iDistrictTourism > 0) {
                    int iTourism = iDistrictTourism * (100 + iModifier) / 100;
                    iReturnValue += iTourism;
                    Localization::String szTemp(szTourismInfoString);
                    szTourismInfoString = Localization::Lookup("LOC_TOURISM_LENS_GREAT_PEOPLE_LINE_TOOLTIP");
                    szTourismInfoString << szTemp;
                    szTourismInfoString << iTourism;
                }

                int iDistrictYieldTourism =
                    pkDistrict->GetAllCalculatedTourismAdjacencyYieldModifier();
                if (iDistrictYieldTourism > 0) {
                    int iTourism = iDistrictYieldTourism * (100 + iModifier) / 100;
                    iReturnValue += iTourism;
                    Localization::String szTemp(szTourismInfoString);
                    szTourismInfoString = Localization::Lookup("LOC_TOURISM_LENS_DISTRICT_YIELDS_TOOLTIP");
                    szTourismInfoString << szTemp;
                    szTourismInfoString << iTourism;
                }

                if (GameCore::Definitions::GetDistrictDefinitions().At(
                        static_cast<unsigned int>(eDistrict))->IsInternalOnly()
                    && aBldgs.size() > 0) {
                    int iWonderTourism =
                        pkCityInstance->GetBuildings().GetTourismFromOneWonder(aBldgs[0]);
                    if (iWonderTourism > 0) {
                        int iTourism = iWonderTourism * (100 + iModifier) / 100;
                        iReturnValue += iTourism;
                        Localization::String szTemp(szTourismInfoString);
                        szTourismInfoString = Localization::Lookup("LOC_TOURISM_LENS_WONDER_LINE_TOOLTIP");
                        szTourismInfoString << szTemp;
                        szTourismInfoString << iTourism;
                    }
                }

                for (GameCore::BuildingTypes eBuilding : aBldgs) {
                    int iTourism =
                        pkCityInstance->GetBuildings().GetBuildingTourismFromGreatWorks(true, eBuilding)
                        + pkCityInstance->GetBuildings().GetBuildingTourismFromGreatWorks(false, eBuilding);
                    if (iTourism > 0) {
                        iTourism = iTourism * (100 + iModifier) / 100;
                        iReturnValue += iTourism;
                        Localization::String szTemp(szTourismInfoString);
                        szTourismInfoString = Localization::Lookup("LOC_TOURISM_LENS_GREAT_WORK_LINE_TOOLTIP");
                        szTourismInfoString << szTemp;
                        szTourismInfoString << GameCore::Definitions::GetBuildingDefinitions().At(
                            static_cast<unsigned int>(eBuilding))->GetName();
                        szTourismInfoString << iTourism;
                    }
                }
            }
        }
    } else if (eImprovement != GameCore::ImprovementTypes(-1)) {
        const auto & kImprovementInfo = GameCore::Definitions::GetImprovementDefinitions();
        const auto & kTourismInfo = GameCore::Definitions::GetImprovement_TourismDefinitions();
        const auto * pkImprovementTourism = kTourismInfo.Find(
            kImprovementInfo.At(static_cast<unsigned int>(eImprovement))->GetTypeHash());
        if (pkImprovementTourism
            && (!pkImprovementTourism->GetPrereqCivicReference()
                || kPlayer.GetCulture().HasCivic(GameCore::CivicTypes(
                    pkImprovementTourism->GetPrereqCivicReference()->GetCollectionIndex())))) {
            if (!pkImprovementTourism->GetPrereqTechReference()
                || kPlayer.GetTechs().HasTech(GameCore::TechTypes(
                    pkImprovementTourism->GetPrereqTechReference()->GetCollectionIndex()))) {
                const GameCore::TourismSourceTypes eTourismType =
                    GameCore::Definition::Utility::NameToTourismSourceType(
                        pkImprovementTourism->GetTourismSourceHash());
                const GameCore::City::Instance * pkCityInstance = GameCore::City::CManager::GetCity(
                    pkPlot->GetCityAttributes().GetOwningCity());
                if (pkCityInstance) {
                    int iTourism = pkCityInstance->GetCulture().GetTourismFromImprovementOnPlot(
                        eTourismType, pkPlot,
                        pkCityInstance->GetCulture().GetImprovementTourismModifier(eImprovement));
                    iTourism *= (100 + iModifier) / 100;
                    iReturnValue += iTourism;
                    if (bOutputtingString) {
                        szTitleString = Localization::Lookup("LOC_TOURISM_LENS_TITLE");
                        szTitleString << kImprovementInfo.At(
                            static_cast<unsigned int>(eImprovement))->GetName();
                        if (eTourismType == GameCore::TourismSourceTypes::TOURISMSOURCE_APPEAL) {
                            const auto * pkImprovement = kImprovementInfo.Find(
                                static_cast<unsigned int>(eImprovement));
                            if (pkImprovement) {
                                szTourismInfoString = Localization::Lookup("LOC_TOURISM_LENS_IMPROVEMENT_APPEAL_TOOLTIP");
                                szTourismInfoString << pkImprovement->GetName();
                                szTourismInfoString << iTourism;
                            }
                        } else if (eTourismType == GameCore::TourismSourceTypes::TOURISMSOURCE_CULTURE) {
                            szTourismInfoString = Localization::Lookup("LOC_TOURISM_LENS_IMPROVEMENT_CULTURE_TOOLTIP");
                            szTourismInfoString << iTourism;
                        } else {
                            szTourismInfoString = Localization::Lookup("LOC_TOURISM_LENS_IMPROVEMENT_OTHER_TOOLTIP");
                            szTourismInfoString << iTourism;
                        }
                    }
                }
            }
        }
    } else if (eFeature != GameCore::FeatureTypes(-1)) {
        const auto & kFeatureInfo = GameCore::Definitions::GetFeatureDefinitions();
        const GameCore::City::Instance * pkCityInstance = GameCore::City::CManager::GetCity(
            pkPlot->GetCityAttributes().GetOwningCity());
        if (pkCityInstance) {
            int iTourism = pkCityInstance->GetCulture().GetTourismPerFeature();
            iReturnValue += iTourism;
            if (bOutputtingString) {
                szTitleString = Localization::Lookup("LOC_TOURISM_LENS_TITLE");
                szTitleString << kFeatureInfo.At(static_cast<unsigned int>(eFeature))->GetName();
                szTourismInfoString = Localization::Lookup("LOC_TOURISM_LENS_FEATURE_APPEAL_TOOLTIP");
                szTourismInfoString << iTourism;
            }
        }
    }

    const GameCore::Game::ParkData * pkPark =
        GameCore::Game::NationalParks::Get().GetAtLocation(kLocation);
    if (pkPark && pkPark->m_aPlotIndices[0] == iPlotIndex) {
        int iTourism = GameCore::Game::NationalParks::Get().GetTourismFromParkAt(iPlotIndex);
        iTourism = iTourism * (100 + iModifier) / 100;
        iReturnValue += iTourism;
        if (bOutputtingString) {
            szTitleString = Localization::Lookup("LOC_TOURISM_LENS_TITLE");
            szTitleString << pkPark->GetName().c_str();
            szTourismInfoString = Localization::Lookup("LOC_TOURISM_LENS_PARK_TOOLTIP");
            szTourismInfoString << iTourism;
        }
    }

    const GameCore::City::Instance * pkCityInstance = GameCore::City::CManager::GetCity(
        pkPlot->GetCityAttributes().GetOwningCity());
    if (pkCityInstance) {
        const int iPower = pkCityInstance->GetPower().GetFreePowerAtPlot(kLocation).AsInt();
        if (iPower > 0) {
            const int iGreenTourismModifier =
                pkCityInstance->GetCulture().GetTourismFromGreenEnergyModifier();
            if (iGreenTourismModifier > 0) {
                int iTourism = (iPower * 100 + iGreenTourismModifier) / 100;
                iTourism = iTourism * (100 + iModifier) / 100;
                iReturnValue += iTourism;
                if (bOutputtingString) {
                    szTourismInfoString = Localization::Lookup("LOC_TOURISM_LENS_GREEN_ENERGY_TOOLTIP");
                    szTourismInfoString << iTourism;
                }
            }
        }
    }

    if (bOutputtingString && iReturnValue > 0) {
        const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(
            pkPlot->GetCityAttributes().GetOwningCity());
        if (pkCity) {
            if (pkCity->GetCulture().GetMinEraEnhancedTourism() != GameCore::EraTypes(-1)) {
                const auto * const pkMinEraInfo = GameCore::Definitions::GetEraDefinitions().At(
                    static_cast<unsigned int>(pkCity->GetCulture().GetMinEraEnhancedTourism()));
                if (pkMinEraInfo) {
                    Localization::String szTemp(szTourismInfoString);
                    szTourismInfoString = Localization::Lookup("LOC_TOURISM_LENS_ERA_TOOLTIP");
                    szTourismInfoString << szTemp;
                    szTourismInfoString << pkCity->GetCulture().GetEnhancedTourismModifier();
                    szTourismInfoString << pkMinEraInfo->GetName();

                    ::String::Basic szCivList(
                        Localization::Lookup("LOC_TOURISM_LENS_NO_CIVS_ELIGIBLE").toUTF8());
                    bool bFirst = true;
                    for (GameCore::Player::Instance * const & majorCiv :
                            GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
                        if (majorCiv->GetID() == kPlayer.GetID()) continue;
                        const auto * const pkMajorCivEraInfo = GameCore::Definitions::GetEraDefinitions().At(
                            static_cast<unsigned int>(majorCiv->GetEras().GetEra()));
                        if (!pkMajorCivEraInfo
                            || pkMajorCivEraInfo->GetChronologyIndex()
                                < pkMinEraInfo->GetChronologyIndex()) {
                            continue;
                        }
                        if (bFirst) {
                            szCivList = "";
                            bFirst = false;
                        } else {
                            szCivList += ", ";
                        }
                        szCivList += Localization::Lookup(
                            majorCiv->GetConfiguration().GetCivilizationShortDescription()).toUTF8();
                    }
                    szTourismInfoString << szCivList.c_str();
                }
            }
        }

        const auto & locations = m_aTourismLocations.get();
        const auto it = eastl::find_if(locations.begin(), locations.end(),
            [&iPlotIndex](GameCore::Player::TourismLocation location) {
                return location.m_iPlotIndex == iPlotIndex;
            });
        if (it != locations.end()) {
            if (it->m_iLifetimeTourism > 0) {
                Localization::String szTemp(szTourismInfoString);
                szTourismInfoString = Localization::Lookup("LOC_TOURISM_LENS_INFO_TOOLTIP");
                szTourismInfoString << szTemp;
                szTourismInfoString << it->m_iLifetimeTourism;
                if (it->m_aTouristCounts.size() > 0) {
                    szTitleString << it->m_aTouristCounts[0].m_iTouristCount;
                } else {
                    szTitleString << 0;
                }
            }
        } else {
            Localization::String szTemp(szTourismInfoString);
            szTourismInfoString = Localization::Lookup("LOC_TOURISM_LENS_INFO_TOOLTIP");
            szTourismInfoString << szTemp;
            szTourismInfoString << 0;
            szTitleString << 0;
        }

        Localization::String szFinal = Localization::Lookup("LOC_TOURISM_LENS_TOOLTIP");
        szFinal << szTitleString;
        szFinal << szTourismInfoString;
        *pkDetailsString = szFinal;
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2a7c160
bool Culture::HasSlotsForGreatWorks(const GreatWorkList& itemsToAdd,
        const GreatWorkList& itemsToRemove, GameCore::GreatWorkListIndex additionalItem) const {
    GameCore::City::GreatWorkSlotArray greatWorkSlots;
    for (const auto& city : GetPlayer().GetCities()) {
        for (const auto& building : city.GetBuildings().GetGreatWorkBuildings()) {
            for (const auto& slot : building.m_kSlots) {
                if (slot.m_eGreatWorkIndex == GameCore::GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) {
                    greatWorkSlots.push_back(slot);
                } else if (std::find(itemsToRemove.begin(), itemsToRemove.end(), slot.m_eGreatWorkIndex)
                           != itemsToRemove.end()) {
                    greatWorkSlots.push_back(slot);
                }
            }
        }
    }

    auto& gameCulture = GameCore::Game::Culture::Edit();
    for (const auto& item : itemsToAdd) {
        const auto eType = gameCulture.GetGreatWorks()[static_cast<unsigned int>(item)].m_eType;
        if (eType == GameCore::GreatWorkTypes(-1)) continue;
        const auto objectType = static_cast<GameCore::GreatWorkObjectTypes>(GameCore::Definitions::GetGreatWorkDefinitions().At(
            static_cast<unsigned int>(eType))->GetGreatWorkObjectReference()->GetCollectionIndex());
        const auto availableSlot = std::find_if(greatWorkSlots.begin(), greatWorkSlots.end(),
            [&gameCulture, objectType](const GameCore::City::GreatWorkSlot& slot) {
                return gameCulture.IsValidObjectForSlot(slot.m_eSlotType, objectType);
            });
        if (availableSlot == greatWorkSlots.end()) return false;
        greatWorkSlots.erase(availableSlot);
    }

    if (additionalItem != GameCore::GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) {
        const auto eType = gameCulture.GetGreatWorks()[static_cast<unsigned int>(additionalItem)].m_eType;
        if (eType != GameCore::GreatWorkTypes(-1)) {
            const auto objectType = static_cast<GameCore::GreatWorkObjectTypes>(GameCore::Definitions::GetGreatWorkDefinitions().At(
                static_cast<unsigned int>(eType))->GetGreatWorkObjectReference()->GetCollectionIndex());
            const auto availableSlot = std::find_if(greatWorkSlots.begin(), greatWorkSlots.end(),
                [&gameCulture, objectType](const GameCore::City::GreatWorkSlot& slot) {
                    return gameCulture.IsValidObjectForSlot(slot.m_eSlotType, objectType);
                });
            if (availableSlot == greatWorkSlots.end()) return false;
        }
    }
    return true;
}

// Linux XP2 RVA 0x2a78520
int Culture::GetCostToUnlockPolicies() const {
    if (CivicCompletedThisTurn()) return 0;
    if (0 < GetNumPolicySlotsOpen()) return 0;
    int iReturnValue = 100;
    const GameCore::GameSpeedTypes gameSpeed =
        GameCore::Context::Globals::GetConfiguration()->GetGameSpeedType();
    const auto& definitions = GameCore::Definitions::GetGameSpeedDefinitions();
    const GameCore::Definition::GameSpeed*const definition = definitions.Find(
        static_cast<unsigned int>(gameSpeed));
    if (definition) {
        int iPercentResearched;
        if (GetPlayer().GetTechs().GetPercentCompleteAllTechs() > GetPlayer().GetCulture().GetPercentCompleteAllCivics())
            iPercentResearched = GetPlayer().GetTechs().GetPercentCompleteAllTechs();
        else
            iPercentResearched = GetPlayer().GetCulture().GetPercentCompleteAllCivics();
        iReturnValue = GameCore::Rules::Economic::Get().ComputeCostEscalation(
            GameCore::CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS,
            definition->GetCivicUnlockMaxCost(),
            GameCore::Context::Globals::GetParameters()->GAME_COST_ESCALATION(),
            iPercentResearched, m_pPlayer.get());
        const int iMinCost = GameCore::Rules::Economic::Get().ComputeCostEscalation(
            GameCore::CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS,
            definition->GetCivicUnlockMinCost(),
            GameCore::Context::Globals::GetParameters()->GAME_COST_ESCALATION(),
            iPercentResearched, m_pPlayer.get());
        int iPerTurnDrop = GameCore::Rules::Economic::Get().ComputeCostEscalation(
            GameCore::CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS,
            definition->GetCivicUnlockPerTurnDrop(),
            GameCore::Context::Globals::GetParameters()->GAME_COST_ESCALATION(),
            iPercentResearched, m_pPlayer.get());
        const int iTurnsSinceLastChange = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn()
            - 1 - m_iTurnLastPolicyChange.get();
        iReturnValue -= iTurnsSinceLastChange * iPerTurnDrop;
        if (iMinCost >= iReturnValue) iReturnValue = iMinCost;
    }
    if (GameCore::Context::Globals::GetParameters()->GOVERNMENT_UNLOCK_WITH_FAITH()) {
        const int iGoldEquivalent =
            GameCore::Context::Globals::GetParameters()->GOLD_EQUIVALENT_OTHER_YIELDS();
        if (iGoldEquivalent > 0) iReturnValue /= iGoldEquivalent;
    }
    const int iPurchaseDivisor = GameCore::Context::Globals::GetParameters()->PURCHASE_DIVISOR();
    iReturnValue -= iReturnValue % iPurchaseDivisor;
    return iReturnValue;
}

// Linux XP2 RVA 0x2a76c10
void Culture::SetAllCivicsByPreviousEra(GameCore::EraTypes eEraType) {
    GameCore::Game::Instance* pGame = GameCore::Context::Globals::GetGame();
    auto& civicCulturevated = pGame->GetSignals().OnCivicCulturevated;
    const GameCore::Definition::Era* eraRef = GameCore::Definitions::GetEraDefinitions().At(
        static_cast<unsigned int>(eEraType));
    const auto& kEras = GameCore::Definitions::GetEraDefinitions();
    static_cast<void>(kEras);
    if (eraRef->GetChronologyIndex() <= 1) return;
    const auto& gameCulture = GameCore::Game::Culture::Get();
    const auto civicEnd = gameCulture.end();
    auto civic = gameCulture.begin();
    if (civic == civicEnd) return;
    GameCore::CivicTypes lastCivicAdded = GameCore::CivicTypes(-1);
    for (; civic != civicEnd; ++civic) {
        GameCore::CivicTypes eCivic = *civic;
        const auto* pkCivicInfo = GameCore::Definitions::GetCivicDefinitions().Find(
            static_cast<unsigned int>(eCivic));
        if (!pkCivicInfo || !pkCivicInfo->GetEraReference()) continue;
        if (eraRef->GetChronologyIndex()
            <= pkCivicInfo->GetEraReference()->GetChronologyIndex()) continue;
        m_abHasCivic.edit()[static_cast<size_t>(eCivic)] = true;
        civicCulturevated.Dispatch(m_pPlayer.edit(), eCivic);
        lastCivicAdded = eCivic;
    }
    if (lastCivicAdded != GameCore::CivicTypes(-1)) {
        EditPlayer().GetSignals().OnCivicCompleted.Dispatch(lastCivicAdded);
    }
}

// Linux XP2 RVA 0x2a764b0
void Culture::SetCivic(GameCore::CivicTypes eCivic, bool bValue) {
    const auto eCivicIndex = GameCore::Types::GetIndex(eCivic);
    if (static_cast<unsigned int>(eCivicIndex) >= m_abHasCivic.get().size()) return;

    const bool bWasOwned = m_abHasCivic.get()[static_cast<size_t>(eCivicIndex)];
    m_abHasCivic.edit()[static_cast<size_t>(eCivicIndex)] = bValue;
    if (!GameCore::Game::Culture::Get().HasCivic(eCivicIndex) || !bValue) return;

    if (bWasOwned) {
        const auto* civic = GameCore::Definitions::GetCivicDefinitions().At(
            static_cast<unsigned int>(eCivicIndex));
        if (civic && civic->IsRepeatable()) ++m_iNumCivicsRepeated;
    }

    EditPlayer().GetSignals().OnCivicCompleted.Dispatch(eCivicIndex);
    EditPlayer().GetSignals().OnAiUnitEvent.Dispatch(GameCore::AI::AI_EVENT_GAIN_CIVIC, nullptr);
    EditPlayer().EditUnits().RecomputeAllCosts();
    EditPlayer().EditDistricts().RecomputeAllCosts();

    const auto& aliveMajors = GameCore::Context::Globals::GetPlayerManager().EditAliveMajors();
    for (GameCore::Player::Instance* const otherPlayer : aliveMajors) {
        if (otherPlayer->GetID() == m_pPlayer->GetID()
            || otherPlayer->GetTeam() != m_pPlayer->GetTeam()) continue;
        if (!otherPlayer->GetCulture().HasBoostBeenTriggered(eCivicIndex)) {
            otherPlayer->EditCulture().TriggerBoost(eCivicIndex,
                static_cast<GameCore::BoostSource>(6));
        }
    }

    GameCore::Game::Instance* pGame = GameCore::Context::Globals::GetGame();
    auto& civicCulturevated = pGame->GetSignals().OnCivicCulturevated;
    civicCulturevated.Dispatch(m_pPlayer.edit(), eCivicIndex);
}

// Linux XP2 RVA 0x2a77600
bool Culture::CanTriggerBoost(GameCore::CivicTypes eCivic) const {
    const auto civicIndex = GameCore::Types::GetIndex(eCivic);
    if (!GameCore::Game::Culture::Get().HasCivic(civicIndex)) return false;
    const auto& civicDefinitions = GameCore::Definitions::GetCivicDefinitions();
    const auto& boostDefinitions = GameCore::Definitions::GetBoostDefinitions();
    for (const auto& boost : boostDefinitions) {
        if (!boost->GetCivicReference()) continue;
        const auto* civic = civicDefinitions.At(static_cast<unsigned int>(civicIndex));
        if (std::strcmp(boost->GetCivicType(), civic->GetCivicType()) == 0) {
            return GameCore::Boost::Manager::CanTriggerThisBoost(boost, m_pPlayer.get());
        }
    }
    return false;
}

// Linux XP2 RVA 0x2a76770
void Culture::TriggerBoost(GameCore::CivicTypes eCivic, GameCore::BoostSource eSource) {
    const auto eCivicIndex = GameCore::Types::GetIndex(eCivic);
    if (static_cast<unsigned int>(eCivicIndex) >= m_uiCivicArraySize.get()) return;
    const GameCore::Game::Culture& kGameCulture = GameCore::Game::Culture::Get();
    if (!kGameCulture.HasCivic(eCivicIndex)) return;
    if (HasBoostBeenTriggered(eCivicIndex) || HasCivic(eCivicIndex)) return;

    m_abBoostTriggered.edit()[static_cast<size_t>(eCivicIndex)] = true;
    const auto& kCivicDefinitions = GameCore::Definitions::GetCivicDefinitions();
    const auto& kBoostDefinitions = GameCore::Definitions::GetBoostDefinitions();
    GameCore::FixedPoint preBoostProgress = GetCulturalProgress(eCivicIndex);
    auto it = kBoostDefinitions.begin();
    for (; it != kBoostDefinitions.end(); ++it) {
        if (!(*it)->GetCivicReference()) continue;
        if (std::strcmp((*it)->GetCivicType(),
                kCivicDefinitions.At(static_cast<unsigned int>(eCivicIndex))->GetCivicType()) != 0) {
            continue;
        }

        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x3feaad02u, static_cast<unsigned int>(eCivicIndex)),
            static_cast<int>(GetPlayer().GetID()), preBoostProgress.AsInt(), static_cast<int>(eSource));

        {
            Data::TypedVariantVectorMap kVarMap;
            kVarMap.SetVariant(0xe4d94f18u, static_cast<int>(eCivicIndex));
            kVarMap.SetVariant(0xa5e95793u, preBoostProgress.AsInt());
            kVarMap.SetVariant(0xe9879216u, static_cast<int>(eSource));
            Localization::String szSummary;
            Localization::String szMessage;
            szMessage = Localization::Lookup("LOC_NOTIFICATION_CIVIC_BOOST_MESSAGE");
            szSummary = Localization::Lookup("LOC_NOTIFICATION_CIVIC_BOOST_SUMMARY");
            const char* civicName = kCivicDefinitions.At(
                static_cast<unsigned int>(eCivicIndex))->GetName();
            szSummary << civicName;
            szSummary << (*it)->GetBoost();
            GameCore::Reporting::Notification::Send(
                GetPlayer().GetID(), 0xf94c970du,
                szMessage, szSummary, kVarMap);
        }

        if (auto* game = GameCore::Context::Globals::EditGame()) {
            game->GetSignals().OnCivicBoostTriggered.Dispatch(m_pPlayer.edit(), eCivicIndex);
        }

        GameCore::FixedPoint xCost(GetCultureCost(eCivicIndex));
        GameCore::FixedPoint xBoostPercent =
            GameCore::FixedPoint(GameCore::Boost::Manager::GetBoostValue(*it)) / xCost
            * GameCore::FixedPoint(100)
            + GameCore::FixedPoint(GetModifiedBoost());
        const int iMaximumBoost = xCost.ScaleByPercentage(xBoostPercent, nullptr).AsInt();
        GameCore::FixedPoint xCultureLeft = xCost - preBoostProgress;
        GameCore::FixedPoint xBoostAmount = xCultureLeft <= GameCore::FixedPoint(iMaximumBoost)
            ? xCultureLeft : GameCore::FixedPoint(iMaximumBoost);
        ChangeCulturalProgress(eCivicIndex, xBoostAmount);
        return;
    }
}

// Linux XP2 RVA 0x2a77740
void Culture::GrantRandomBoostsByEra(int iNumFreeBoosts, GameCore::EraTypes eStartEra,
        GameCore::EraTypes eEndEra) {
    GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1> civics;
    const auto& eraDefinitions = GameCore::Definitions::GetEraDefinitions();
    const auto& startEra = eraDefinitions.Find(static_cast<unsigned int>(eStartEra));
    const auto& endEra = eraDefinitions.Find(static_cast<unsigned int>(eEndEra));
    const auto& gameCivics = GameCore::Game::Culture::Get();
    if (startEra && endEra) {
        for (auto* const& era : eraDefinitions) {
            if (era->GetChronologyIndex() < startEra->GetChronologyIndex()) continue;
            if (era->GetChronologyIndex() > endEra->GetChronologyIndex()) continue;
            for (const auto* const& civic : era->GetCivicCollectionReference()) {
                if (!civic || !GameCore::Boost::Manager::HasBoost(civic)) continue;
                auto eCivic = static_cast<GameCore::CivicTypes>(
                    civic->GetCollectionIndex());
                if (gameCivics.HasCivic(eCivic) && !HasCivic(eCivic)
                    && !HasBoostBeenTriggered(eCivic)) {
                    const int weight = 1;
                    civics.push_back(eCivic, weight);
                }
            }
        }
    }

    auto random = fastdelegate::MakeDelegate(GameCore::Context::Globals::GetGame(),
        &GameCore::Game::Instance::GetRandNum);
    AutoVariableString rollName("Choosing random civic boost to grant based on era, Player: ");
    rollName << GetPlayer().GetID();
    for (int i = 0; i < iNumFreeBoosts && civics.size() > 0; ++i) {
        auto eCivic = civics.RemoveAtRandom(&random, rollName.c_str());
        TriggerBoost(eCivic, static_cast<GameCore::BoostSource>(2));
    }
}

// Linux XP2 RVA 0x2a779e0
void Culture::GrantRandomBoostGoodyHut(int iNumFreeBoosts, GameCore::BoostSource eSource) {
    GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1> civics;
    const auto& gameCivics = GameCore::Game::Culture::Get();
    const auto& eraDefinitions = GameCore::Definitions::GetEraDefinitions();
    const GameCore::Definition::Era* earliestEra = nullptr;
    for (GameCore::CivicTypes eCivic : gameCivics) {
        const auto* const civic = GameCore::Definitions::GetCivicDefinitions().Find(
            static_cast<unsigned int>(eCivic));
        if (!civic || HasCivic(eCivic) || HasBoostBeenTriggered(eCivic)) continue;
        if (earliestEra && civic->GetEraReference()->GetChronologyIndex()
            >= earliestEra->GetChronologyIndex()) continue;
        if (!civic->GetBoostCollectionRef().GetCount()) continue;
        earliestEra = civic->GetEraReference();
    }

    if (earliestEra) {
        for (auto* const& era : eraDefinitions) {
            if (earliestEra->GetChronologyIndex() != era->GetChronologyIndex()) continue;
            for (const auto* const& civic : era->GetCivicCollectionReference()) {
                if (!civic || !GameCore::Boost::Manager::HasBoost(civic)) continue;
                auto eCivic = static_cast<GameCore::CivicTypes>(
                    civic->GetCollectionIndex());
                if (gameCivics.HasCivic(eCivic) && !HasCivic(eCivic)
                    && !HasBoostBeenTriggered(eCivic)) {
                    const int weight = 1;
                    civics.push_back(eCivic, weight);
                }
            }
        }
    }

    auto random = fastdelegate::MakeDelegate(GameCore::Context::Globals::GetGame(),
        &GameCore::Game::Instance::GetRandNum);
    for (int i = 0; i < iNumFreeBoosts && civics.size() > 0; ++i) {
        const auto eCivic = civics.RemoveAtRandom(
            &random, "Choosing random civic boost to grant based on era");
        if (!HasBoostBeenTriggered(eCivic)) TriggerBoost(eCivic, eSource);
    }
}

// Linux XP2 RVA 0x2a77cc0
void Culture::GrantRandomCivics(int iNumCivics) {
    GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1> civics;
    const auto& gameCivics = GameCore::Game::Culture::Get();
    for (const auto eCivic : gameCivics) {
        const auto* const civic = GameCore::Definitions::GetCivicDefinitions().Find(
            static_cast<unsigned int>(eCivic));
        if (civic && !HasCivic(eCivic) && CanProgress(eCivic)) {
            const int weight = 1;
            civics.push_back(eCivic, weight);
        }
    }

    auto random = fastdelegate::MakeDelegate(GameCore::Context::Globals::GetGame(),
        &GameCore::Game::Instance::GetRandNum);
    for (int i = 0; i < iNumCivics && civics.size() > 0; ++i) {
        const auto eCivic = civics.RemoveAtRandom(
            &random, "Choosing random civic to grant based on era");
        if (!HasCivic(eCivic)) {
            SetCulturalProgress(eCivic, GameCore::FixedPoint(GetCultureCost(eCivic)));
        }
    }
    ObsoletePolicies();
}

// Linux XP2 RVA 0x2a77f50
bool Culture::HasCivicsFor(GameCore::UnitTypes unit) const {
    const auto& kCivics = Definitions::GetCivicDefinitions();
    const auto& unitInfo =
        Definitions::GetUnitDefinitions().At(static_cast<uint>(unit));
    if (unitInfo && unitInfo->GetPrereqCivic() != nullptr) {
        uint prereqHash = GameCore::Utilities::MakeHash(unitInfo->GetPrereqCivic());
        auto it = std::find_if(kCivics.begin(), kCivics.end(),
            [&prereqHash](const Definition::Civic* const& prereq) {
                return prereq->GetTypeHash() == prereqHash;
            });
        if (it != kCivics.end()) {
            return HasCivic(static_cast<GameCore::CivicTypes>((*it)->GetCollectionIndex()));
        }
    }
    return unitInfo != nullptr;
}

// Linux XP2 RVA 0x2a78150
bool Culture::HasCivicsFor(GameCore::ImprovementTypes improvement) const {
    const auto& kCivics = Definitions::GetCivicDefinitions();
    const auto& improvementInfo =
        Definitions::GetImprovementDefinitions().At(static_cast<uint>(improvement));
    if (improvementInfo && improvementInfo->GetPrereqCivic() != nullptr) {
        uint prereqHash = GameCore::Utilities::MakeHash(improvementInfo->GetPrereqCivic());
        auto it = std::find_if(kCivics.begin(), kCivics.end(),
            [&prereqHash](const Definition::Civic* const& prereq) {
                return prereq->GetTypeHash() == prereqHash;
            });
        if (it != kCivics.end()) {
            return HasCivic(static_cast<GameCore::CivicTypes>((*it)->GetCollectionIndex()));
        }
    }
    return improvementInfo != nullptr;
}

// Linux XP2 RVA 0x2a75230
void Culture::SetCivicCompletedThisTurn(bool bNewValue) {
    m_bCivicCompletedThisTurn = bNewValue;
    GameCore::Reporting::Event::Send(
        0xa981150u, static_cast<int>(m_pPlayer->GetID()));
}

// Linux XP2 RVA 0x2a73ba0
void Culture::SetCultureRateChange(GameCore::FixedPoint xNewValue) {
    if (m_xCultureRateChange.get() != xNewValue) {
        m_xCultureRateChange = xNewValue;
        GameCore::Reporting::Event::Send(
            0x8aba2360u, static_cast<int>(GetPlayer().GetID()));
    }
}

// Linux XP2 RVA 0x2a76360
void Culture::SetPolicyBanned(GameCore::PolicyTypes ePolicy, bool bBanned) {
    if (static_cast<unsigned int>(ePolicy) >= m_abPolicyBanned.get().size()) return;
    m_abPolicyBanned.edit()[static_cast<size_t>(ePolicy)] = bBanned;
    if (!bBanned || !IsPolicyActive(ePolicy)) return;
    for (int i = 0; i < static_cast<int>(m_aActivePolicies.get().size()); ++i) {
        if (m_aActivePolicies.get()[static_cast<size_t>(i)].m_ePolicyType == ePolicy) {
            ClearPolicySlot(i);
            SetPolicyChangeMade(false);
            return;
        }
    }
}

// Linux XP2 RVA 0x2a77e50
void Culture::SetNumFreeCivicBoostOnNewEra(int numBoosts, bool applyImmediately) {
    m_iNumRandomCivicBoostsOnNewEra += numBoosts;
    if (applyImmediately) {
        if (m_pPlayer->GetEra() != GameCore::EraTypes(-1)) {
            if (numBoosts > 0) {
                GrantRandomBoostsByEra(numBoosts, m_pPlayer->GetEra(), m_pPlayer->GetEra());
            }
        }
    }
}

// Linux XP2 RVA 0x2a73080
int Culture::GetTouristsTo() const {
    int total = 0;
    for (const auto& player : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
        if (player->GetID() != GetPlayer().GetID()
            && GetPlayer().GetDiplomacy().HasMet(player->GetID())) {
            total += GetTouristsFrom(player->GetID());
        }
    }
    return total;
}

// Linux XP2 RVA 0x2a77240
int Culture::GetTotalTouristsFromMyCiv() const {
    int total = 0;
    for (const auto& player : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
        if (player->GetID() != GetPlayer().GetID()
            && GetPlayer().GetDiplomacy().HasMet(player->GetID())) {
            total += player->GetCulture().ComputeTouristsFrom(&GetPlayer());
        }
    }
    return total;
}

// Linux XP2 RVA 0x2a79b40
bool Culture::IsEverAutoThemable(GameCore::BuildingTypes eBuilding) const {
    if (eBuilding != GameCore::BuildingTypes(-1)) {
        const auto* building = GameCore::Definitions::GetBuildingDefinitions().Find(
            static_cast<unsigned int>(eBuilding));
        const int requiredSlots = building->IsIsWonder()
            ? GetAutoThemedWondersWithXSlots() : GetAutoThemedBuildingsWithXSlots();
        auto it = GetPlayer().GetCities().Begin();
        while (it != GetPlayer().GetCities().End()) {
            if (it->GetBuildings().GetNumGreatWorkSlots(
                    static_cast<GameCore::BuildingTypes>(building->GetCollectionIndex())) >= requiredSlots) {
                return true;
            }
            ++it;
        }
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2a7c7b0
int Culture::GetTourismIntoFavorCalculated() const {
    const auto& tourismIntoFavor = m_aTourismIntoFavor.get();
    if (tourismIntoFavor.size() == 0) return 0;
    GameCore::FixedPoint tourism = GetPlayer().GetStats().GetTourism();
    for (const auto& conversion : tourismIntoFavor) {
        tourism = tourism * GameCore::FixedPoint(conversion.m_iFavor)
            / GameCore::FixedPoint(conversion.m_iTourism);
    }
    return tourism.Floor();
}

// Linux XP2 RVA 0x2a7cb20
int Culture::CalcFavorPerTurnFromCurrentBuildings() const {
    int favor = 0;
    for (const auto* building : GameCore::Definitions::GetBuildingDefinitions()) {
        const auto buildingType = static_cast<GameCore::BuildingTypes>(building->GetCollectionIndex());
        const int buildingFavor = GetFavorPerTurnFromBuilding(buildingType);
        if (buildingFavor <= 0) continue;
        const auto& cities = GetPlayer().GetCities().GetList();
        auto city = cities.begin();
        const auto cityEnd = cities.end();
        while (city != cityEnd) {
            const auto& cityInstance = *city;
            if (cityInstance.GetBuildings().HasBuilding(buildingType)
                && !cityInstance.GetBuildings().IsPillaged(buildingType)) {
                favor += buildingFavor;
            }
            ++city;
        }
    }
    return favor;
}

// Linux XP2 RVA 0x2a77ee0
bool Culture::MoreCivics() const {
    const auto& gameCulture = GameCore::Game::Culture::Get();
    const auto hasMoreCivics = [this](GameCore::CivicTypes eCivic) {
        const auto& civics = GameCore::Definitions::GetCivicDefinitions();
        const auto* civic = civics.Find(static_cast<unsigned int>(eCivic));
        return civic && (civic->IsRepeatable() || !HasCivic(eCivic));
    };
    return std::any_of(gameCulture.begin(), gameCulture.end(), hasMoreCivics);
}

// Linux XP2 RVA 0x2a773d0
bool Culture::IsCivicRevealed(GameCore::CivicTypes eCivic) const {
    const auto* civic = GameCore::Definitions::GetCivicDefinitions().Find(static_cast<unsigned int>(eCivic));
    if (!civic) return false;
    const auto* civicXP2 = GameCore::Definitions::GetCivic_XP2Definitions().Find(civic->GetCivicTypeHash());
    if (!civicXP2 || !civicXP2->IsHiddenUntilPrereqComplete()
        || HasCivic(eCivic) || HasBoostBeenTriggered(eCivic)) {
        return true;
    }
    const auto& gameCulture = GameCore::Game::Culture::Get();
    if (!gameCulture.HasCivic(eCivic)) return false;
    const auto& prerequisites = gameCulture.GetCivicPrerequisites(eCivic);
    if (prerequisites.empty()) return true;
    for (const auto prerequisite : prerequisites) {
        if (HasCivic(prerequisite)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a77300
bool Culture::CanProgress(GameCore::CivicTypes eCivic) const {
    if (eCivic == GameCore::CivicTypes(-1)) return false;
    const auto* civic = GameCore::Definitions::GetCivicDefinitions().At(
        static_cast<unsigned int>(eCivic));
    if (!civic) return false;
    const auto& gameCulture = GameCore::Game::Culture::Get();
    if (!gameCulture.HasCivic(eCivic) || !IsCivicRevealed(eCivic)) return false;
    if (HasCivic(eCivic) && !civic->IsRepeatable()) return false;
    const auto& prerequisites = gameCulture.GetCivicPrerequisites(eCivic);
    auto prerequisite = prerequisites.begin();
    const auto end = prerequisites.end();
    bool canProgress = true;
    for (; prerequisite != end; ++prerequisite) {
        if (!HasCivic(*prerequisite)) {
            canProgress = false;
            break;
        }
    }
    return canProgress;
}

// Linux XP2 RVA 0x2a734c0
void Culture::CheckGovernmentNotifications() {
    GameCore::Reporting::Notification::Send(
        GetPlayer().GetID(), 0xb6bfb191u);
    GameCore::Reporting::Notification::Send(
        GetPlayer().GetID(), 0x6331a2b6u);
}

// Linux XP2 RVA 0x2a73570
bool Culture::IsPolicyObsolete(GameCore::PolicyTypes ePolicy) const {
    const auto& obsoletePolicies = GameCore::Definitions::GetObsoletePolicyDefinitions();
    (void)GameCore::Definitions::GetPolicyDefinitions().At(static_cast<unsigned int>(ePolicy));
    auto obsoletePolicy = obsoletePolicies.begin();
    const auto obsoletePolicyEnd = obsoletePolicies.end();
    for (; obsoletePolicy != obsoletePolicyEnd; ++obsoletePolicy) {
        if ((*obsoletePolicy)->GetPolicyReference()->GetCollectionIndex()
            != static_cast<unsigned int>(ePolicy)) {
            continue;
        }
        if ((*obsoletePolicy)->GetObsoletePolicy()) {
            const auto* obsoletePolicyReference = (*obsoletePolicy)->GetObsoletePolicyReference();
            if (*obsoletePolicy != nullptr
                && IsPolicyUnlocked(static_cast<GameCore::PolicyTypes>(
                    obsoletePolicyReference->GetCollectionIndex()))) {
                return true;
            }
        }
        if ((*obsoletePolicy)->GetRequiresAvailableGreatPersonClass()) {
            const auto classIndex = (*obsoletePolicy)->GetRequiresAvailableGreatPersonClassReference()->GetCollectionIndex();
            GameCore::Context::Globals::EditGame();
            if (GameCore::Game::GreatPeople::Get().CanEverEarnClass(
                    GetPlayer().GetID(), static_cast<GameCore::GreatPersonClassTypes>(classIndex), false, nullptr) == false) {
                return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2a71d60
void Culture::Initialize(GameCore::Player::Instance * pPlayer) {
    m_pPlayer = pPlayer;
    if (pPlayer->IsParticipant()) {
        GameCore::Player::ComponentID id(GetPlayer().GetID(), 0,
            GameCore::Player::ComponentID::PLAYER_CULTURE);
        m_syncArchive.SetID(id.GetBits());
    } else {
        m_syncArchive.SetID(0xffffffffu);
    }
    Reset();
}

// Linux XP2 RVA 0x2a73d90
int Culture::EstimateTurnsTo(GameCore::CivicTypes eCivic) const {
    const auto& kCivicDefs = GameCore::Definitions::GetCivicDefinitions();
    const auto& kGameCulture = GameCore::Game::Culture::Get();
    int totalTurns = 0;
    if (eCivic != GameCore::CivicTypes(-1) && !HasCivic(eCivic)
        && kCivicDefs.At(static_cast<unsigned int>(eCivic)) && kGameCulture.HasCivic(eCivic)) {
        for (const auto ePrereqCivic : kGameCulture.GetCivicPrerequisites(eCivic)) {
            totalTurns += EstimateTurnsTo(ePrereqCivic);
        }
        int turnsLeft = GetTurnsLeft(eCivic);
        if (turnsLeft < 0) turnsLeft = GetCultureCost(eCivic) * 10;
        totalTurns += turnsLeft;
    }
    return totalTurns;
}

// Linux XP2 RVA 0x2a745e0
void Culture::StorePreviousGovernmentPolicies() {
    if (m_aActivePolicies.edit().size() > 0) {
        m_aPreviousGovernmentPolicies.edit().clear();
    }
    const auto& activePolicies = m_aActivePolicies.get();
    auto activePolicy = activePolicies.begin();
    const auto activePolicyEnd = activePolicies.end();
    for (; activePolicy != activePolicyEnd; ++activePolicy) {
        m_aPreviousGovernmentPolicies.edit().push_back(*activePolicy);
    }
    ASL::StdLib::Sort::sort(m_aPreviousGovernmentPolicies.edit().begin(),
        m_aPreviousGovernmentPolicies.edit().end(),
        GameCore::Player::PreviousGovernmentPolicySort());
}

// Linux XP2 RVA 0x2a746a0
void Culture::ClearPolicies(GameCore::GovernmentSlotTypes eSlotType) {
    auto* pGame = GameCore::Context::Globals::GetGame();
    const auto& activePolicies = m_aActivePolicies.get();
    if (eSlotType != GameCore::GovernmentSlotTypes(-1)) {
        for (uint iSlot = 0; iSlot < activePolicies.size(); ++iSlot) {
            if (activePolicies[iSlot].m_eSlotType != eSlotType) continue;
            const auto ePolicy = activePolicies[iSlot].m_ePolicyType;
            SetPolicyActive(ePolicy, false);
            pGame->GetSignals().OnPolicyRetracted.Dispatch(m_pPlayer.edit(), ePolicy);
            GameCore::Reporting::Event::Send(
                0x44855c91u, static_cast<int>(GetPlayer().GetID()),
                static_cast<int>(ePolicy));
            m_aActivePolicies.edit()[iSlot].m_ePolicyType = GameCore::PolicyTypes(-1);
        }
    } else {
        for (const auto& slot : activePolicies) {
            if (slot.m_ePolicyType == GameCore::PolicyTypes(-1)) continue;
            SetPolicyActive(slot.m_ePolicyType, false);
            pGame->GetSignals().OnPolicyRetracted.Dispatch(m_pPlayer.edit(), slot.m_ePolicyType);
            GameCore::Reporting::Event::Send(
                0x44855c91u, static_cast<int>(GetPlayer().GetID()),
                static_cast<int>(slot.m_ePolicyType));
        }
        m_aActivePolicies.edit().clear();
    }
}

// Linux XP2 RVA 0x2a74960
void Culture::BuildSlots(GameCore::GovernmentTypes eGovernment) {
    if (eGovernment == GameCore::GovernmentTypes(-1)) return;
    // Linux XP2 RVA 0x2a74d40
    const auto addActiveSlot = [this](GameCore::GovernmentSlotTypes eSlotType) {
        if (eSlotType == GameCore::GovernmentSlotTypes::NO_SLOT) return;
        GameCore::Player::GovernmentSlot slot;
        slot.m_eSlotType = eSlotType;
        slot.m_ePolicyType = GameCore::PolicyTypes(-1);
        m_aActivePolicies.edit().push_back(slot);
    };
    // Linux XP2 RVA 0x2a74d70
    const auto removeActiveSlot = [this](GameCore::GovernmentSlotTypes eSlotType) {
        if (eSlotType == GameCore::GovernmentSlotTypes::NO_SLOT) return;
        auto slot = m_aActivePolicies.edit().begin();
        for (; slot != m_aActivePolicies.edit().end(); ++slot) {
            if (slot->m_eSlotType != eSlotType) continue;
            m_aActivePolicies.edit().erase(slot);
            break;
        }
    };

    const auto* pGovernment = GameCore::Definitions::GetGovernmentDefinitions().At(
        static_cast<unsigned int>(eGovernment));
    const auto& governmentSlots = pGovernment->GetGovernmentSlotsReference();
    for (const auto* const& pSlotCount : governmentSlots) {
        const int iNum = pSlotCount->GetNumSlots();
        const auto eSlotType = static_cast<GameCore::GovernmentSlotTypes>(
            pSlotCount->GetSlotReference()->GetCollectionIndex());
        for (int iI = 0; iI < iNum; ++iI) {
            addActiveSlot(eSlotType);
        }
    }

    int iSize = static_cast<int>(m_aModifiedSlots.get().size());
    for (int iI = 0; iI < iSize; ++iI) {
        addActiveSlot(m_aModifiedSlots.get()[static_cast<size_t>(iI)].m_eSlotType);
    }
    iSize = static_cast<int>(m_aModifiedRemovedSlots.get().size());
    for (int iI = 0; iI < iSize; ++iI) {
        removeActiveSlot(m_aModifiedRemovedSlots.get()[static_cast<size_t>(iI)].m_eSlotType);
    }
    const GovernmentTypeSlotModifier* itr = m_aGovernmentTypeModifiedSlots.get().begin();
    for (; itr != m_aGovernmentTypeModifiedSlots.get().end(); ++itr) {
        if (GetCurrentGovernment() != itr->m_eGovernmentType) continue;
        for (int i = 0; i < std::abs(itr->m_iDelta); ++i) {
            if (itr->m_iDelta > 0) addActiveSlot(itr->m_eSlotType);
            else if (itr->m_iDelta < 0) removeActiveSlot(itr->m_eSlotType);
        }
    }

    iSize = static_cast<int>(m_aReplacedSlots.get().size());
    for (int iI = 0; iI < iSize; ++iI) {
        const GameCore::GovernmentSlotTypes eReplacedSlot =
            m_aReplacedSlots.get()[static_cast<size_t>(iI)].m_eReplacedSlotType;
        ::Types::Vector<GameCore::Player::GovernmentSlot*,
            ::Types::LinearAlloc::Default<1, 0> > pToRemove;
        static_cast<void>(pToRemove);
        for (uint iSlot = static_cast<uint>(m_aActivePolicies.get().size()); iSlot-- > 0;) {
            if (m_aActivePolicies.edit()[iSlot].m_eSlotType != eReplacedSlot) continue;
            m_aActivePolicies.edit().erase(m_aActivePolicies.edit().get_iterator(iSlot));
            addActiveSlot(m_aReplacedSlots.get()[static_cast<size_t>(iI)].m_eAddedSlotType);
            if (!m_aReplacedSlots.get()[static_cast<size_t>(iI)].m_bReplacesAll) break;
        }
    }

    auto slot = m_aActivePolicies.edit().begin();
    for (; slot != m_aActivePolicies.edit().end(); ++slot) {
        if (GetNumPolicySlotsOpen() < 2) break;
        const auto previous = GetAppropriatePreviousGovernmentPolicy(slot->m_eSlotType);
        if (previous.m_ePolicyType == GameCore::PolicyTypes(-1)
            || CanPolicyBeSlotted(previous.m_ePolicyType, eGovernment)) {
            slot->m_ePolicyType = previous.m_ePolicyType;
        }
    }
    m_pPlayer->GetSignals().OnGovernmentPolicySlotsChanged.Dispatch(GameCore::CivicTypes(-1));
}

// Linux XP2 RVA 0x2a757f0
void Culture::SetGovernmentTypeSlotModifier(GameCore::GovernmentTypes eGovernmentType,
        GameCore::GovernmentSlotTypes eSlotType, bool bAddSlot) {
    bool bNewEntry = true;
    auto modifier = m_aGovernmentTypeModifiedSlots.edit().begin();
    for (; modifier != m_aGovernmentTypeModifiedSlots.edit().end(); ++modifier) {
        if (modifier->m_eGovernmentType != eGovernmentType || modifier->m_eSlotType != eSlotType) continue;
        modifier->m_iDelta += static_cast<int>(bAddSlot) * 2 - 1;
        bNewEntry = false;
        break;
    }
    if (bNewEntry) {
        GovernmentTypeSlotModifier kEntry;
        kEntry.m_eGovernmentType = eGovernmentType;
        kEntry.m_eSlotType = eSlotType;
        kEntry.m_iDelta = static_cast<int>(bAddSlot) * 2 - 1;
        m_aGovernmentTypeModifiedSlots.edit().push_back(kEntry);
    }
    if (GetCurrentGovernment() == eGovernmentType) {
        StorePreviousGovernmentPolicies();
        ClearPolicies(GameCore::GovernmentSlotTypes(-1));
        BuildSlots(m_eCurrentGovernment.get());
        SetPolicyChangeMade(false);
        SetCivicCompletedThisTurn(true);
    }
}

// Linux XP2 RVA 0x2a758f0
void Culture::RemoveGovernmentTypeSlotModifier(GameCore::GovernmentTypes eGovernmentType,
        GameCore::GovernmentSlotTypes eSlotType, bool bAddSlot) {
    auto modifier = m_aGovernmentTypeModifiedSlots.edit().begin();
    for (; modifier != m_aGovernmentTypeModifiedSlots.edit().end(); ++modifier) {
        if (modifier->m_eGovernmentType != eGovernmentType || modifier->m_eSlotType != eSlotType) continue;
        modifier->m_iDelta += static_cast<int>(!bAddSlot) * 2 - 1;
        break;
    }
    if (GetCurrentGovernment() == eGovernmentType) {
        StorePreviousGovernmentPolicies();
        ClearPolicies(GameCore::GovernmentSlotTypes(-1));
        BuildSlots(m_eCurrentGovernment.get());
        SetPolicyChangeMade(false);
        SetCivicCompletedThisTurn(true);
    }
}

// Linux XP2 RVA 0x2a75fa0
bool Culture::CanSlotPolicy(GameCore::PolicyTypes ePolicy, int iSlotIndex) const {
    const auto policyIndex = GameCore::Types::GetIndex(ePolicy);
    const auto* policy = GameCore::Definitions::GetPolicyDefinitions().At(
        static_cast<unsigned int>(policyIndex));
    const auto ePolicyIndex = static_cast<GameCore::PolicyTypes>(policyIndex);
    if (!policy) return false;
    if (IsPolicyBanned(ePolicyIndex)) return false;
    if (!IsPolicyActive(ePolicyIndex) && CanPolicyBeSlotted(ePolicyIndex, GetCurrentGovernment())) {
        const auto* governmentSlot = GameCore::Definitions::GetGovernmentSlotDefinitions().At(static_cast<unsigned int>(
            m_aActivePolicies.get()[static_cast<size_t>(iSlotIndex)].m_eSlotType));
        if (governmentSlot && (static_cast<unsigned int>(
            m_aActivePolicies.get()[static_cast<size_t>(iSlotIndex)].m_eSlotType)
                == policy->GetSlotReference()->GetCollectionIndex()
            || governmentSlot->IsAllowsAnyPolicy())) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a75cb0
int Culture::GetPolicyToUnlock(GameCore::BuildingTypes eBuilding) const {
    const auto& building = GameCore::Definitions::GetBuildingDefinitions().At(
        static_cast<unsigned int>(eBuilding));
    if (building && building->IsUnlocksGovernmentPolicy().IsValid() &&
        building->IsUnlocksGovernmentPolicy().Get()) {
        GovernmentTypes eGovType = GovernmentTypes(-1);
        if (building->GetGovernmentTierRequirement()) {
            const auto* governmentTier = GameCore::Definitions::GetGovernmentTierDefinitions().Find(
                GameCore::Utilities::MakeHash(building->GetGovernmentTierRequirement()));
            if (governmentTier)
                eGovType = m_aLastGovernmentUsed.get()[governmentTier->GetCollectionIndex()];
        }
        if (eGovType == GovernmentTypes(-1)) eGovType = GetCurrentGovernment();
        const auto& government = GameCore::Definitions::GetGovernmentDefinitions().At(
            static_cast<unsigned int>(eGovType));
        if (government && government->GetPolicyToUnlockReference()) {
            const auto policy = static_cast<PolicyTypes>(
                government->GetPolicyToUnlockReference()->GetCollectionIndex());
            if (!HasPolicy(policy)) return static_cast<int>(policy);
        }
    }
    return -1;
}

// Linux XP2 RVA 0x2a74e40
bool Culture::CanPolicyBeSlotted(GameCore::PolicyTypes ePolicy,
        GameCore::GovernmentTypes eGovernment) const {
    const GameCore::Definition::Government* government = nullptr;
    if (!IsPolicyUnlocked(ePolicy)) return false;

    const auto* policy = GameCore::Definitions::GetPolicyDefinitions().Find(
        static_cast<unsigned int>(ePolicy));
    auto&& v_ = GameCore::Definitions::GetPolicy_XP1Definitions();
    const auto* policyXP1 = v_.Find(
        policy->GetTypeHash());
    if (policyXP1) {
        if (policyXP1->GetMinimumGameEra()) {
            GameCore::EraTypes eMinEra = static_cast<GameCore::EraTypes>(
                policyXP1->GetMinimumGameEraReference()->GetCollectionIndex());
            if (GetPlayer().GetEras().GetGameEra()
                < eMinEra) return false;
        }
        if (policyXP1->GetMaximumGameEra()) {
            GameCore::EraTypes eMaxEra = static_cast<GameCore::EraTypes>(
                policyXP1->GetMaximumGameEraReference()->GetCollectionIndex());
            if (GetPlayer().GetEras().GetGameEra()
                > eMaxEra) return false;
        }
        if (policyXP1->IsRequiresDarkAge() && !GetPlayer().GetEras().HasDarkAge()
            && !static_cast<bool>(GetPlayer().GetDynamicProperties().GetVariant(0x45c5bd3eu))) {
            return false;
        }
        if (policyXP1->IsRequiresGoldenAge() && !GetPlayer().GetEras().HasGoldenAge()) return false;
    }

    if (GetCurrentGovernment() != GameCore::GovernmentTypes(-1)) {
        government = GameCore::Definitions::GetGovernmentDefinitions().Find(
            static_cast<unsigned int>(GetCurrentGovernment()));
        if (government && government->GetPolicyToUnlockReference()
            && government->GetPolicyToUnlockReference()->GetCollectionIndex()
                == static_cast<unsigned int>(ePolicy)) {
            return false;
        }
    }

    const auto& exclusives = GameCore::Definitions::GetPolicy_GovernmentExclusive_XP2Definitions();
    bool bExclusivePolicy = false;
    for (auto* const& exclusive : exclusives) {
        const auto policyHash = GameCore::Utilities::MakeHash(exclusive->GetPolicyType());
        if (policy->GetTypeHash() != policyHash) continue;
        bExclusivePolicy = true;
        if (eGovernment != GameCore::GovernmentTypes(-1)) {
            government = GameCore::Definitions::GetGovernmentDefinitions().Find(
                static_cast<unsigned int>(eGovernment));
        } else if (GetCurrentGovernment() != GameCore::GovernmentTypes(-1)) {
            const auto& governmentDefinitions = GameCore::Definitions::GetGovernmentDefinitions();
            government = governmentDefinitions.Find(
                static_cast<unsigned int>(GetCurrentGovernment()));
        }
        const auto governmentHash = GameCore::Utilities::MakeHash(exclusive->GetGovernmentType());
        if (government && government->GetGovernmentTypeHash() == governmentHash) {
            return true;
        }
    }
    return !bExclusivePolicy;
}

// Linux XP2 RVA 0x2a759d0
bool Culture::IsPolicyUnlocked(GameCore::PolicyTypes ePolicy) const {
    if (HasPolicy(ePolicy)) return true;
    auto&& v_ = GameCore::Definitions::GetPolicyDefinitions();
    const auto* policy = v_.Find(
        static_cast<unsigned int>(ePolicy));
    if (policy->IsExplicitUnlock()) return false;
    if (policy->IsRequiresGovernmentUnlock().IsValid()
        && policy->IsRequiresGovernmentUnlock().Get()) {
        return false;
    }
    const auto* prerequisiteCivic = policy->GetPrereqCivicReference();
    if (prerequisiteCivic
        && !HasCivic(static_cast<GameCore::CivicTypes>(prerequisiteCivic->GetCollectionIndex()))) {
        return false;
    }
    const auto* prerequisiteTech = policy->GetPrereqTechReference();
    if (prerequisiteTech) {
        const auto techIndex = prerequisiteTech->GetCollectionIndex();
        if (!GetPlayer().GetTechs().HasTech(static_cast<GameCore::TechTypes>(techIndex))) {
            return false;
        }
    }
    const auto* policyXP1 = GameCore::Definitions::GetPolicy_XP1Definitions().Find(
        policy->GetPolicyTypeHash());
    if (!policyXP1) return true;
    if (policyXP1->IsRequiresDarkAge() || policyXP1->IsRequiresGoldenAge()) {
        const auto currentEra = GameCore::Game::Eras::Get().GetCurrentEra();
        const auto startEra = GameCore::Types::GetIndex(
            GameCore::Context::Globals::GetConfiguration()->GetStartEra());
        if (currentEra == startEra) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2a760c0
bool Culture::SlotPolicy(GameCore::PolicyTypes ePolicy, int iSlotIndex) {
    const auto ePolicyIndex = GameCore::Types::GetIndex(ePolicy);
    if (CanSlotPolicy(ePolicyIndex, iSlotIndex)) {
        SetPolicyEnacted(ePolicyIndex);
        SetPolicyActive(ePolicyIndex, true);
        const auto eOldPolicy = m_aActivePolicies.get()[static_cast<size_t>(iSlotIndex)].m_ePolicyType;
        if (eOldPolicy != GameCore::PolicyTypes(-1)) {
            GameCore::Context::Globals::GetGame()->GetSignals().OnPolicyRetracted.Dispatch(
                m_pPlayer.edit(), eOldPolicy);
            SetPolicyActive(eOldPolicy, false);
        }
        m_aActivePolicies.edit()[static_cast<size_t>(iSlotIndex)].m_ePolicyType =
            ePolicyIndex;
        GameCore::Context::Globals::GetGame()->GetSignals().OnPolicyEnacted.Dispatch(
            m_pPlayer.edit(), ePolicyIndex);
        GameCore::Reporting::Event::Send(
            0x44855c91u, static_cast<int>(GetPlayer().GetID()),
            static_cast<int>(ePolicyIndex));
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a76230
bool Culture::ClearPolicySlot(int iSlotIndex) {
    if (iSlotIndex < static_cast<int>(m_aActivePolicies.get().size())) {
        const auto ePolicy = m_aActivePolicies.get()[static_cast<size_t>(iSlotIndex)].m_ePolicyType;
        if (ePolicy == GameCore::PolicyTypes(-1)) return false;
        SetPolicyActive(ePolicy, false);
        m_aActivePolicies.edit()[static_cast<size_t>(iSlotIndex)].m_ePolicyType =
            GameCore::PolicyTypes(-1);
        auto&& v_ = GameCore::Context::Globals::GetGame();
        v_->GetSignals().OnPolicyRetracted.Dispatch(
            m_pPlayer.edit(), ePolicy);
        GameCore::Reporting::Event::Send(
            0x44855c91u, static_cast<int>(GetPlayer().GetID()),
            static_cast<int>(ePolicy));
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a792e0
int Culture::ComputeTurnsUntilDominant(GameCore::PlayerTypes ePlayer) {
    auto* pOtherPlayer = &GameCore::Context::Globals::GetPlayer(ePlayer);
    const int iLastTurnStaycationers = pOtherPlayer->GetCulture().GetLastTurnStaycationers();
    const int iStaycationers = pOtherPlayer->GetCulture().GetStaycationers();
    const int iLastTurnTouristsTo = GetLastTurnTouristsTo();
    const int iTouristsTo = GetTouristsTo();
    int iTourismRate = iTouristsTo - iLastTurnTouristsTo;
    iTourismRate += iLastTurnStaycationers - iStaycationers;
    if (iLastTurnTouristsTo <= 0 || iTourismRate <= 0) return -1;
    return (iStaycationers + 1 - iTouristsTo) / iTourismRate + 1;
}

// Linux XP2 RVA 0x2a79360
int Culture::GetTurnsUntilVictory() const {
    const auto ePlayer = GetPlayer().GetID();
    const auto eTeam = GetPlayer().GetTeam();
    const auto& aliveMajors = GameCore::Player::Manager::GetInstance().GetAliveMajors();
    auto player = aliveMajors.begin();
    const auto playerEnd = aliveMajors.end();
    int iTurns = -1;
    for (; player != playerEnd; ++player) {
        const auto eOtherPlayer = (*player)->GetID();
        if (eTeam != (*player)->GetTeam()) {
            const int iTurnsUntilDominant = GetTurnsUntilDominant(eOtherPlayer);
            iTurns = std::max(iTurns, iTurnsUntilDominant);
            if (iTurnsUntilDominant == -1) return -1;
        }
    }
    return iTurns;
}

// Linux XP2 RVA 0x2a796c0
void Culture::OnPlayerCreatesBuilding(GameCore::City::Instance * pCity,
        GameCore::BuildingTypes eBuilding, int, bool) {
    const auto eOwner = pCity->GetOwner();
    if (eOwner != m_pPlayer->GetID()) return;
    const int iPolicy = GetPolicyToUnlock(eBuilding);
    if (iPolicy == -1) return;
    const auto ePolicy = static_cast<GameCore::PolicyTypes>(iPolicy);
    GameCore::Reporting::Event::Send(
        0x607bbe26u, static_cast<int>(m_pPlayer->GetID()),
        static_cast<int>(ePolicy));
    UnlockPolicy(ePolicy);
    SetPolicyChangeMade(false);
    SetCivicCompletedThisTurn(true);
}

// Linux XP2 RVA 0x2a79760
void Culture::OnPlayerBuildingDestroyed(GameCore::City::Instance * pCity,
        GameCore::BuildingTypes eBuilding, int, bool) {
    const auto eOwner = pCity->GetOwner();
    if (eOwner != m_pPlayer->GetID()) return;
    const auto* pBuilding = GameCore::Definitions::GetBuildingDefinitions().At(
        static_cast<unsigned int>(eBuilding));
    if (!pBuilding || !pBuilding->IsUnlocksGovernmentPolicy().IsValid()
        || !pBuilding->IsUnlocksGovernmentPolicy().Get()) {
        return;
    }
    const char* tierRequirement = pBuilding->GetGovernmentTierRequirement();
    if (!tierRequirement) return;
    const auto* governmentTier = GameCore::Definitions::GetGovernmentTierDefinitions().Find(GameCore::Utilities::MakeHash(
        pBuilding->GetGovernmentTierRequirement()));
    const auto& governments = governmentTier->GetGovernmentsOfTier();
    auto government = governments.begin();
    const auto governmentEnd = governments.end();
    for (; government != governmentEnd; ++government) {
        const auto* governmentDefinition = *government;
        if (!governmentDefinition) continue;
        if (!governmentDefinition->GetPolicyToUnlockReference()) continue;
        const auto ePolicy = static_cast<GameCore::PolicyTypes>(
            governmentDefinition->GetPolicyToUnlockReference()->GetCollectionIndex());
        if (!HasPolicy(ePolicy)) continue;
        GameCore::Reporting::Event::Send(
            0x20abbc3bu,
            static_cast<int>(m_pPlayer->GetID()), static_cast<int>(ePolicy));
        LockPolicy(ePolicy);
        if (!IsPolicyActive(ePolicy)) continue;
        int iSlot = 0;
        for (; iSlot < static_cast<int>(m_aActivePolicies.get().size()); ++iSlot) {
            if (m_aActivePolicies.get()[static_cast<size_t>(iSlot)].m_ePolicyType != ePolicy) continue;
            ClearPolicySlot(iSlot);
            SetPolicyChangeMade(false);
            break;
        }
    }
}

// Linux XP2 RVA 0x2a794e0
void Culture::OnPlayerCivicCulturevated(GameCore::Player::Instance * pPlayer,
        GameCore::CivicTypes eCivic) {
    if (!pPlayer || !pPlayer->IsMajor() || HasCivic(eCivic)
        || GetPlayer().IsMajor() || GetPlayer().IsBarbarian()) {
        return;
    }
    const int iAliveMajors = GameCore::Player::Manager::GetInstance().GetAliveMajorsCount();
    int iRequiredMajors = (iAliveMajors * 50 + 50) / 100;
    if (iRequiredMajors < 1) iRequiredMajors = 1;
    int iKnownMajors = 0;
    const auto& aliveMajors = GameCore::Player::Manager::GetInstance().GetAliveMajors();
    auto major = aliveMajors.begin();
    const auto majorEnd = aliveMajors.end();
    for (; major != majorEnd; ++major) {
        if ((*major)->GetCulture().HasCivic(eCivic)) ++iKnownMajors;
    }
    if (iKnownMajors >= iRequiredMajors) {
        SetCulturalProgress(eCivic, GameCore::FixedPoint(GetCultureCost(eCivic) - 1));
    }
}

// Linux XP2 RVA 0x2a72a70
void Culture::CheckForDominance() {
    const int iTourists = GetTouristsTo();
    const auto ePlayer = GetPlayer().GetID();
    const auto eTeam = GetPlayer().GetTeam();
    for (auto* const& majorCiv : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
        const auto eOtherPlayer = majorCiv->GetID();
        if (eTeam == majorCiv->GetTeam() || !GetPlayer().GetDiplomacy().HasMet(eOtherPlayer)) {
            SetDominantOver(eOtherPlayer, false);
            SetTurnsUntilDominant(eOtherPlayer, -1);
            continue;
        }

        const int iStaycationers = majorCiv->GetCulture().GetStaycationers();
        if (iTourists > iStaycationers) {
            SetTurnsUntilDominant(eOtherPlayer, 0);
            if (!IsDominantOver(eOtherPlayer)) {
                SetDominantOver(eOtherPlayer, true);

                Localization::String szMessage;
                Localization::String szSummary;
                {
                    const auto lookup = Localization::Lookup(
                        "LOC_NOTIFICATION_MY_DOMINANT_CULTURE_MESSAGE");
                    szMessage = lookup;
                }
                {
                    const auto lookup = Localization::Lookup(
                        "LOC_NOTIFICATION_MY_DOMINANT_CULTURE_SUMMARY");
                    szSummary = lookup;
                }
                szSummary << GameCore::Context::Globals::GetConfiguration()->
                    GetPlayerConfiguration(static_cast<unsigned int>(eOtherPlayer)).
                    GetCivilizationShortDescription();
                GameCore::Reporting::Notification::Send(
                    ePlayer, 0xf813f600u,
                    GameCore::PlotCoord(), szMessage, szSummary);

                {
                    const auto lookup = Localization::Lookup(
                        "LOC_NOTIFICATION_OTHER_DOMINANT_CULTURE_MESSAGE");
                    szMessage = lookup;
                }
                {
                    const auto lookup = Localization::Lookup(
                        "LOC_NOTIFICATION_OTHER_DOMINANT_CULTURE_SUMMARY");
                    szSummary = lookup;
                }
                szSummary << GameCore::Context::Globals::GetConfiguration()->
                    GetPlayerConfiguration(static_cast<unsigned int>(ePlayer)).
                    GetCivilizationShortDescription();
                GameCore::Reporting::Notification::Send(
                    eOtherPlayer, 0x14b5c70du,
                    GameCore::PlotCoord(), szMessage, szSummary);
            }
        } else if (iTourists >= iStaycationers) continue;
        SetDominantOver(eOtherPlayer, false);
        const int iTurnsUntilDominant = ComputeTurnsUntilDominant(eOtherPlayer);
        SetTurnsUntilDominant(eOtherPlayer,
            iTurnsUntilDominant < -1 ? -1 : iTurnsUntilDominant);

    }

    auto* pGame = GameCore::Context::Globals::GetGame();
    if (pGame) {
        auto& victoryManager = pGame->GetVictoryManager();
        const auto eVictory = GameCore::VictoryTypes(
            GameCore::Utilities::MakeHash("VICTORY_CULTURE"));
        if (victoryManager.GetWinningTeam() != GameCore::TeamTypes(-1)
            || !victoryManager.IsVictoryEnabled(eVictory)) {
            return;
        }
        const int iTurnsUntilVictory = GetTurnsUntilVictory();
        if (static_cast<unsigned int>(iTurnsUntilVictory) > 10) return;

        Localization::String szMessage;
        Localization::String szSummary;
        {
            const auto lookup = Localization::Lookup(
                "LOC_NOTIFICATION_MY_CULTURE_VICTORY_SOON_MESSAGE");
            szMessage = lookup;
        }
        {
            szSummary = Localization::Lookup(
                "LOC_NOTIFICATION_MY_CULTURE_VICTORY_SOON_SUMMARY");
        }
        GameCore::Reporting::Notification::Send(
            GetPlayer().GetID(), 0xe5c810cau,
            GameCore::PlotCoord(), szMessage, szSummary);

        for (auto* const& majorCiv : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (!GetPlayer().GetDiplomacy().HasMet(majorCiv->GetID())) continue;
            {
                szMessage = Localization::Lookup(
                    "LOC_NOTIFICATION_OTHER_CULTURE_VICTORY_SOON_MESSAGE");
            }
            {
                szSummary = Localization::Lookup(
                    "LOC_NOTIFICATION_OTHER_CULTURE_VICTORY_SOON_SUMMARY");
            }
            szSummary << GameCore::Context::Globals::GetConfiguration()->
                GetPlayerConfiguration(static_cast<unsigned int>(GetPlayer().GetID())).
                GetCivilizationShortDescription();
            GameCore::Reporting::Notification::Send(
                majorCiv->GetID(), 0x63eaf28cu,
                GameCore::PlotCoord(), szMessage, szSummary);
        }
    }
}

// Linux XP2 RVA 0x2a727f0
void Culture::DistributeTourists() {
    int iTotalLifetimeTourism = 0;
    for (auto& kLocation : m_aTourismLocations.edit()) {
        kLocation.m_aTouristCounts.clear();
        iTotalLifetimeTourism += kLocation.m_iLifetimeTourism;
    }

    eastl::vector<int, eastl::allocator> aTouristsFrom;
    aTouristsFrom.clear();
    aTouristsFrom.resize(64, 0);
    int iTotalTourists = 0;
    const auto& aliveMajors = GameCore::Player::Manager::GetInstance().GetAliveMajors();
    for (auto * const & majorCiv : aliveMajors) {
        if (majorCiv->GetID() != GetPlayer().GetID() && majorCiv->IsAlive()) {
            const int iTourists = GetTouristsFrom(majorCiv->GetID());
            aTouristsFrom[static_cast<unsigned int>(majorCiv->GetID())] = iTourists;
            iTotalTourists += iTourists;
        }
    }
    if (iTotalLifetimeTourism <= 0 || iTotalTourists <= 0) return;

    // Linux XP2 RVA 0x2a7dae0
    const auto compareLocations = [](const GameCore::Player::TourismLocation& first,
            const GameCore::Player::TourismLocation& second) {
        return first.m_iLifetimeTourism > second.m_iLifetimeTourism;
    };
    eastl::sort(m_aTourismLocations.edit().begin(), m_aTourismLocations.edit().end(),
        compareLocations);
    int iLeftToAssign = iTotalTourists;
    for (auto& kLocation : m_aTourismLocations.edit()) {
        const int iAmountForRounding = iTotalLifetimeTourism / 2;
        const int iTouristsHere =
            (kLocation.m_iLifetimeTourism * iTotalTourists + iAmountForRounding)
            / iTotalLifetimeTourism;
        GameCore::Player::TouristCount kCount;
        kCount.m_ePlayerTouristsFrom = GameCore::PlayerTypes(-1);
        if (iTouristsHere > 0)
            kCount.m_iTouristCount = std::min(iTouristsHere, iLeftToAssign);
        else
            kCount.m_iTouristCount = 1;
        kLocation.m_aTouristCounts.push_back(kCount);
        iLeftToAssign -= kCount.m_iTouristCount;
        if (iLeftToAssign <= 0) return;
    }
    if (m_aTourismLocations.get().size() > 0) {
        m_aTourismLocations.edit()[0].m_aTouristCounts[0].m_iTouristCount += iLeftToAssign;
    }
}

// Linux XP2 RVA 0x2a79960
int Culture::GetTheoreticalTouristsFrom(const GameCore::Player::Instance * pkPlayer) const {
    int iTotalTourists = 0;
    const int iWasEverAliveMajors =
        GameCore::Player::Manager::GetInstance().GetWasEverAliveMajorsCount();
    if (iWasEverAliveMajors <= 0) return 0;
    const auto& aliveMajors = GameCore::Player::Manager::GetInstance().GetAliveMajors();
    const auto majorEnd = aliveMajors.end();
    auto major = aliveMajors.begin();
    for (; majorEnd != major; ++major) {
        const int iTourismToMoveCitizen =
            GameCore::Context::Globals::GetParameters()->TOURISM_TOURISM_TO_MOVE_CITIZEN();
        const auto eMajor = (*major)->GetID();
        if (eMajor == pkPlayer->GetID()) continue;
        const bool bHasMet = pkPlayer->GetDiplomacy().HasMet((*major)->GetID());
        if (iTourismToMoveCitizen < 0 || !bHasMet) continue;
        const auto xTourism = (*major)->GetCulture().GetTourismOn(pkPlayer->GetID());
        const int iTourists = xTourism.AsInt() / iTourismToMoveCitizen / iWasEverAliveMajors;
        iTotalTourists += iTourists;
    }
    return iTotalTourists;
}

// Linux XP2 RVA 0x2a791b0
int Culture::ComputeTouristsFrom(const GameCore::Player::Instance * pkPlayer) const {
    const int iCulturePerCitizen =
        GameCore::Context::Globals::GetParameters()->TOURISM_CULTURE_PER_CITIZEN();
    if (iCulturePerCitizen <= 0) return 0;
    const int iTourismToMoveCitizen =
        GameCore::Context::Globals::GetParameters()->TOURISM_TOURISM_TO_MOVE_CITIZEN();
    if (iTourismToMoveCitizen <= 0) return 0;
    const int iWasEverAliveMajors =
        GameCore::Player::Manager::GetInstance().GetWasEverAliveMajorsCount();
    if (iWasEverAliveMajors <= 0) return 0;
    const int iCitizens = pkPlayer->GetCulture().GetLifetimeCulture().AsInt()
        / GameCore::Context::Globals::GetParameters()->TOURISM_CULTURE_PER_CITIZEN();
    const int iTheoreticalTourists = GetTheoreticalTouristsFrom(pkPlayer);
    const int iWasEverAliveMajorsAgain =
        GameCore::Player::Manager::GetInstance().GetWasEverAliveMajorsCount();
    const int iTourists = GetPlayer().GetCulture().GetTourismOn(pkPlayer->GetID()).AsInt()
        / GameCore::Context::Globals::GetParameters()->TOURISM_TOURISM_TO_MOVE_CITIZEN()
        / iWasEverAliveMajorsAgain;
    if (iCitizens < iTheoreticalTourists) {
        return iTourists * iCitizens / std::max(iTheoreticalTourists, 1);
    }
    return iTourists;
}

// Linux XP2 RVA 0x2a78be0
GameCore::FixedPoint Culture::ComputeTourismOn(GameCore::PlayerTypes ePlayer) const {
    const auto& kGovernments = GameCore::Definitions::GetGovernmentDefinitions();
    GameCore::FixedPoint xTourismThisTurn(0);
    const auto eMyReligion = GetPlayer().GetReligion().GetReligionTypeCreated();
    auto& kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
    const auto eTheirReligion = kPlayer.GetReligion().GetReligionInMajorityOfCities();
    for (auto city = GetPlayer().GetCities().Begin(); city != GetPlayer().GetCities().End(); ++city) {
        int iReligiousTourism = city->GetCulture().GetReligiousTourism();
        if (iReligiousTourism > 0) {
            int iReduction = kPlayer.GetCulture().GetReligiousTourismReduction();
            if (iReduction > 0) {
                if (IsAlwaysFullReligiousTourism()) iReduction = 0;
                if (iReduction > 0)
                    iReligiousTourism = iReligiousTourism * (100 - iReduction) / 100;
            }
            if (!(eMyReligion == GameCore::ReligionTypes(-1) || eTheirReligion == GameCore::ReligionTypes(-1) ||
                  eMyReligion == eTheirReligion)) {
                iReduction = GameCore::Context::Globals::GetParameters()->
                    TOURISM_DIFFERENT_RELIGION_REDUCTION();
                iReligiousTourism = iReligiousTourism * (100 - iReduction) / 100;
            }
        }

        int iCityTourism = iReligiousTourism + city->GetCulture().GetNonreligiousTourism();
        if (iCityTourism <= 0) continue;

        const auto eCityMinEra = city->GetCulture().GetMinEraEnhancedTourism();
        if (eCityMinEra != GameCore::EraTypes(-1)) {
            const auto* pOtherEra = GameCore::Definitions::GetEraDefinitions().At(
                static_cast<unsigned int>(kPlayer.GetEras().GetEra()));
            const auto* pCityEra = GameCore::Definitions::GetEraDefinitions().At(static_cast<unsigned int>(
                city->GetCulture().GetMinEraEnhancedTourism()));
            if (pOtherEra && pCityEra
                && pOtherEra->GetChronologyIndex() >= pCityEra->GetChronologyIndex()) {
                iCityTourism = iCityTourism
                    * (100 + city->GetCulture().GetEnhancedTourismModifier()) / 100;
            }
        }
        xTourismThisTurn += GameCore::FixedPoint(iCityTourism);
    }

    if (xTourismThisTurn > GameCore::FixedPoint(0)) {
        int iModifiers = 0;
        if (GameCore::Trade::Manager::Get().HasAnyRoute(GetPlayer().GetID(), kPlayer.GetID())) {
            iModifiers += GameCore::Context::Globals::GetParameters()->
                TOURISM_TRADE_ROUTE_BONUS();
            iModifiers += GetExtraTradeRouteTourismModifier();
        }
        if (GetPlayer().GetDiplomacy().HasOpenBordersFrom(kPlayer.GetID())) {
            iModifiers += GameCore::Context::Globals::GetParameters()->
                TOURISM_OPEN_BORDERS_BONUS();
        }

        const auto eMyGovernment = GetPlayer().GetCulture().GetCurrentGovernment();
        const auto eTheirGovernment = kPlayer.GetCulture().GetCurrentGovernment();
        if (eMyGovernment != eTheirGovernment
            && eMyGovernment != GameCore::GovernmentTypes(-1)
            && eTheirGovernment != GameCore::GovernmentTypes(-1)) {
            const int iIntolerance =
                kGovernments.At(static_cast<unsigned int>(eMyGovernment))->
                    GetOtherGovernmentIntolerance()
                + kGovernments.At(static_cast<unsigned int>(eTheirGovernment))->
                    GetOtherGovernmentIntolerance();
            iModifiers += iIntolerance * GameCore::Context::Globals::GetParameters()->
                TOURISM_CONFLICTING_GOVERNMENT_MULTIPLIER();
        }

        const auto& kEconomicManager = GameCore::Game::Economic::Manager::Get();
        if (kEconomicManager.IsAllowedToUse(GetPlayer().GetID())) {
            const int iMonopolyTourism = kEconomicManager.GetTourismFromMonopolies(GetPlayer().GetID());
            if (iMonopolyTourism > 0) iModifiers += iMonopolyTourism;
        }

        iModifiers -= kPlayer.GetCulture().GetOverallTourismReduction();
        if (iModifiers < -100) iModifiers = -100;
        xTourismThisTurn = xTourismThisTurn * GameCore::FixedPoint(100 + iModifiers)
            / GameCore::FixedPoint(100);
    }
    xTourismThisTurn += m_axCachedAllianceTourismBonus.get();
    return xTourismThisTurn;
}

// Linux XP2 RVA 0x2a79140
void Culture::RecomputeTourismOn(GameCore::PlayerTypes ePlayer) {
    auto& otherPlayer = GameCore::Context::Globals::EditPlayer(ePlayer);
    const int iNewTourists = ComputeTouristsFrom(&otherPlayer);
    const int iPreviousTourists = GetTouristsFrom(ePlayer);
    m_aTouristsFrom.edit()[static_cast<unsigned int>(ePlayer)] = iNewTourists;
    otherPlayer.EditCulture().ChangeStaycationers(iPreviousTourists - iNewTourists);
}

// Linux XP2 RVA 0x2a72450
bool Culture::ChangeCulturalProgress(GameCore::CivicTypes eCivic, GameCore::FixedPoint xChange) {
    bool bCompleted = false;
    const auto civicIndex = GameCore::Types::GetIndex(eCivic);
    const auto* civic = GameCore::Definitions::GetCivicDefinitions().At(
        static_cast<unsigned int>(civicIndex));
    const auto& gameCulture = GameCore::Game::Culture::Get();
    bool bConvertToOverflow = false;
    if (civicIndex == GameCore::CivicTypes(-1) || !civic) {
        bConvertToOverflow = true;
    } else if (!gameCulture.HasCivic(civicIndex)) {
        bConvertToOverflow = true;
    } else if (HasCivic(civicIndex) && !civic->IsRepeatable()) {
        bConvertToOverflow = true;
    }

    if (bConvertToOverflow) {
        m_xCulturalOverflow += xChange;
        GameCore::Reporting::Event::Send(
            0x8aba2360u, static_cast<int>(GetPlayer().GetID()));
    } else {
        const GameCore::FixedPoint xProgress =
            m_axCulturalProgress.get()[static_cast<size_t>(civicIndex)] + xChange;
        const GameCore::FixedPoint xCultureCost(GetCultureCost(civicIndex));
        if (xProgress > xCultureCost) m_xCulturalOverflow = xProgress - xCultureCost;
        bCompleted = SetCulturalProgress(civicIndex, xProgress);
    }
    return bCompleted;
}

// Linux XP2 RVA 0x2a76d90
bool Culture::SetCulturalProgress(GameCore::CivicTypes eCivic, GameCore::FixedPoint xNewValue) {
    const auto eCivicIndex = GameCore::Types::GetIndex(eCivic);
    if (!GameCore::Game::Culture::Get().HasCivic(eCivicIndex)) return false;
    xNewValue = xNewValue
        < GameCore::FixedPoint(GetCultureCost(eCivicIndex))
        ? xNewValue : GameCore::FixedPoint(GetCultureCost(eCivicIndex));
    GameCore::FixedPoint xDelta = xNewValue
        - m_axCulturalProgress.edit()[static_cast<size_t>(eCivicIndex)];
    m_axCulturalProgress.edit()[static_cast<size_t>(eCivicIndex)] = xNewValue;
    if (GameCore::FixedPoint(0) < xDelta) {
        m_xLifetimeCulture += xDelta;
        const int iTourismGlobal =
            GameCore::Context::Globals::GetParameters()->TOURISM_CULTURE_PER_CITIZEN();
        if (iTourismGlobal > 0) {
            int iExpectedStaycationers = m_xLifetimeCulture.get().AsInt() / iTourismGlobal;
            m_iStaycationers = iExpectedStaycationers - GetTotalTouristsFromMyCiv();
        } else {
            m_iStaycationers = 0;
        }
    }

    bool bCompleted = false;
    if (m_axCulturalProgress.get()[static_cast<size_t>(eCivicIndex)]
        >= GameCore::FixedPoint(GetCultureCost(eCivicIndex))) {
        SetCivic(eCivicIndex, true);
        m_axCulturalProgress.edit()[static_cast<size_t>(eCivicIndex)] = 0;
        GameCore::Reporting::Event::Send(
            0x87667464u,
            static_cast<int>(GetPlayer().GetID()), static_cast<int>(eCivicIndex));

        {
            Data::TypedVariantVectorMap kVarMap;
            kVarMap.SetVariant(0xe4d94f18u, static_cast<int>(eCivicIndex));
            const GameCore::Definition::CivicCollection& kCivicDefinitions =
                GameCore::Definitions::GetCivicDefinitions();
            Localization::String szSummary;
            Localization::String szMessage;
            szMessage = Localization::Lookup("LOC_NOTIFICATION_CIVIC_DISCOVERED_MESSAGE");
            szSummary = Localization::Lookup("LOC_NOTIFICATION_CIVIC_DISCOVERED_SUMMARY");
            szMessage << kCivicDefinitions.At(static_cast<unsigned int>(eCivicIndex))->GetName();
            szSummary << kCivicDefinitions.At(static_cast<unsigned int>(eCivicIndex))->GetName();
            GameCore::Reporting::Notification::Send(
                GetPlayer().GetID(), 0xb73826b0u,
                szMessage, szSummary, kVarMap);

            m_bCivicCompletedThisTurn = true;
            m_eCivicCompletedThisTurn = eCivicIndex;
        }
        bCompleted = true;
        if (eCivicIndex == GetProgressingCivic()) {
            auto& civicQueue = m_kCivicQueue.edit();
            do {
                civicQueue.PopFront();
            } while (civicQueue.GetSize() && HasCivic(*civicQueue.Front()));
        }
    } else {
        GameCore::Reporting::Event::Send(
            0xc5613042u,
            static_cast<int>(GetPlayer().GetID()), static_cast<int>(eCivicIndex));
    }
    CheckGovernmentNotifications();
    return bCompleted;
}

// Linux XP2 RVA 0x2a725c0
void Culture::RecordTourism() {
    auto& cities = EditPlayer().EditCities();
    auto city = cities.Begin();
    while (city != cities.End()) {
        city->EditCulture().RecordTourism();
        ++city;
    }
    GameCore::Game::NationalParks::Edit().RecordTourismFromParks(m_pPlayer->GetID());
}

// Linux XP2 RVA 0x2a726a0
void Culture::ApplyTourism() {
    GetPlayer().GetReligion().GetReligionTypeCreated();
    const auto& aliveMajors = GameCore::Player::Manager::GetInstance().GetAliveMajors();
    const auto majorEnd = aliveMajors.end();
    auto major = aliveMajors.begin();
    for (; majorEnd != major; ++major) {
        if (!GetPlayer().GetDiplomacy().HasMet((*major)->GetID())) continue;
        m_axCachedAllianceTourismBonus.edit() = GetPlayer().GetDiplomacy().GetTourismFromAlliances();
        const GameCore::FixedPoint xTourismThisTurn = ComputeTourismOn((*major)->GetID());
        ChangeTourismOn((*major)->GetID(), xTourismThisTurn);
        RecomputeTourismOn((*major)->GetID());
    }
}

// Linux XP2 RVA 0x2a6f5e0
void Culture::Reset() {
    m_eCurrentGovernment = GameCore::GovernmentTypes(-1);
    m_ePostAnarchyGovernment = GameCore::GovernmentTypes(-1);
    m_iTurnAdopted = 0;
    m_iAnarchyEndTurn = -1;
    m_bGovernmentChangeConsidered = false;

    const auto governmentCount = GameCore::Definitions::GetGovernmentDefinitions().GetCount();
    m_abGovernmentUnlocked.edit().clear();
    m_abGovernmentUnlocked.edit().resize(governmentCount, false);
    m_aiGovernmentUsageCount.edit().clear();
    m_aiGovernmentUsageCount.edit().resize(governmentCount, 0);
    m_aLastGovernmentUsed.edit().clear();
    m_aLastGovernmentUsed.edit().resize(
        GameCore::Definitions::GetGovernmentTierDefinitions().GetCount(), GameCore::GovernmentTypes(-1));

    const auto policyCount = GameCore::Definitions::GetPolicyDefinitions().GetCount();

    m_aActivePolicies.edit().clear();
    m_aPreviousGovernmentPolicies.edit().clear();
    m_aModifiedSlots.edit().clear();
    m_aModifiedRemovedSlots.edit().clear();
    m_aReplacedSlots.edit().clear();
    m_aGovernmentTypeModifiedSlots.edit().clear();

    m_abPolicyUnlocked.edit().clear();
    m_abPolicyUnlocked.edit().resize(policyCount, false);
    m_abPolicyPurchased.edit().clear();
    m_abPolicyPurchased.edit().resize(policyCount, false);
    m_abPolicyHasBeenEnacted.edit().clear();
    m_abPolicyIsInPlace.edit().clear();
    m_abPolicyHasBeenEnacted.edit().resize(policyCount, false);
    m_abPolicyIsInPlace.edit().resize(policyCount, false);
    m_abPolicyBanned.edit().resize(policyCount, false);

    m_uiCivicArraySize = GameCore::Game::Culture::Get().GetNumCivics();
    m_abHasCivic.edit().clear();
    m_abHasCivic.edit().resize(m_uiCivicArraySize.get(), false);
    m_abBoostTriggered.edit().clear();
    m_abBoostTriggered.edit().resize(m_uiCivicArraySize.get(), false);
    m_axCulturalProgress.edit().clear();
    m_axCulturalProgress.edit().resize(m_uiCivicArraySize.get(), GameCore::FixedPoint(0));
    m_kCivicQueue.edit().Clear();

    m_xCulturalOverflow = GameCore::FixedPoint(0);
    m_xCultureRateChange = GameCore::FixedPoint(0);
    m_bCivicCompletedThisTurn = false;
    m_eCivicCompletedThisTurn = GameCore::CivicTypes(-1);
    m_iTurnLastPolicyChange = -1;
    m_iModifiedBoost = 0;
    m_iNumRandomCivicBoostsOnNewEra = 0;
    m_iFreeCivicBoostWonderEra = 0;

    m_axTourismOn.edit().clear();
    m_axTourismOn.edit().resize(64, GameCore::FixedPoint(0));
    m_abDominantOver.edit().clear();
    m_abDominantOver.edit().resize(64, false);
    m_aiTurnsUntilDominant.edit().clear();
    m_aiTurnsUntilDominant.edit().resize(64, -1);
    m_iTourismModifier = 0;
    m_axCachedAllianceTourismBonus = GameCore::FixedPoint(0);
    m_axCachedAllianceCultureBonus = GameCore::FixedPoint(0);
    m_iReligiousTourismReduction = 0;
    m_iOverallTourismReduction = 0;
    m_bAlwaysFullReligiousTourism = 0;
    m_xLifetimeCulture = GameCore::FixedPoint(0);
    m_iStaycationers = 0;
    m_iLastTurnStaycationers = 0;
    m_iLastTurnTouristsTo = 0;
    m_aTouristsFrom.edit().clear();
    m_aTouristsFrom.edit().resize(64, 0);
    m_iExtraTradeRouteTourismModifier = 0;
    m_eAutoThemedBuilding = GameCore::BuildingTypes(-1);
    m_aTourismLocations.edit().clear();
    m_aCultureBombTriggers.edit().clear();
    m_aTourismIntoFavor.edit().clear();
    m_bCultureBombConvertsCity = false;
    m_aUnlockFeatures.edit().clear();
    m_xTourismNationalParksModifier = GameCore::FixedPoint(0);

    const auto& greatWorkObjectTypes = GameCore::Definitions::GetGreatWorkObjectTypeDefinitions();
    m_aGreatWorkObjectTourismModifiers.edit().clear();
    auto greatWorkObjectType = greatWorkObjectTypes.begin();
    const auto greatWorkObjectTypeEnd = greatWorkObjectTypes.end();
    for (; greatWorkObjectType != greatWorkObjectTypeEnd; ++greatWorkObjectType) {
        GreatWorkObjectTourismModifier modifier;
        modifier.m_eGreatWorkObjectType = static_cast<GameCore::GreatWorkObjectTypes>(
            (*greatWorkObjectType)->GetCollectionIndex());
        m_aGreatWorkObjectTourismModifiers.edit().push_back(modifier);
    }
    m_aPolicyFavorList.edit().clear();
    m_aBuildingFavorList.edit().clear();
    m_iOtherGovernmentIntoleranceMultiplier = GameCore::FixedPoint(1);
    m_iOtherGovernmentIntoleranceModifier = 0;
    m_iNumCivicsRepeated = 0;
    m_iAutoThemedBuildingsWithXSlots = 0x7fffffff;
    m_iAutoThemedWondersWithXSlots = 0x7fffffff;
    m_iAllGreatWorksTourismModifier = 0;
    m_iAllGreatWorksYieldModifier = 0;
}

} // namespace GameCore::Player

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Player {
Culture::~Culture() = default;
}

namespace GameCore::Player {

void Culture::AddCultureBombTrigger(BuildingTypes eBuilding, bool bCapturesOwnedTiles) {
    CultureBombTrigger row;
    row.m_eBuilding = eBuilding;
    row.m_bCapturesOwnedTerritory = bCapturesOwnedTiles;
    m_aCultureBombTriggers.edit().push_back(row);
}

bool Culture::IsCultureBombTrigger(BuildingTypes eBuilding, bool * bCapturesOwnedTiles) const {
    bool bOutput = false;
    for (const auto& row : m_aCultureBombTriggers.get()) {
        if (row.m_eBuilding == eBuilding) {
            if (row.m_bCapturesOwnedTerritory && bCapturesOwnedTiles) {
                *bCapturesOwnedTiles = row.m_bCapturesOwnedTerritory;
                return true;
            } else if (bCapturesOwnedTiles) {
                bOutput = true;
            } else {
                return true;
            }
        }
    }
    if (bOutput) {
        *bCapturesOwnedTiles = false;
        return true;
    }
    return false;
}

void Culture::AddCultureBombTrigger(DistrictTypes eDistrict, bool bCapturesOwnedTiles) {
    CultureBombTrigger row;
    row.m_eDistrict = eDistrict;
    row.m_bCapturesOwnedTerritory = bCapturesOwnedTiles;
    m_aCultureBombTriggers.edit().push_back(row);
}

bool Culture::IsCultureBombTrigger(DistrictTypes eDistrict, bool * bCapturesOwnedTiles) const {
    bool bOutput = false;
    for (const auto& row : m_aCultureBombTriggers.get()) {
        if (m_pPlayer->GetDistricts().GetBuildDistrict(row.m_eDistrict) == eDistrict) {
            if (row.m_bCapturesOwnedTerritory && bCapturesOwnedTiles) {
                *bCapturesOwnedTiles = row.m_bCapturesOwnedTerritory;
                return true;
            } else if (bCapturesOwnedTiles) {
                bOutput = true;
            } else {
                return true;
            }
        }
    }
    if (bOutput) {
        *bCapturesOwnedTiles = false;
        return true;
    }
    return false;
}

void Culture::AddCultureBombTrigger(ImprovementTypes eImprovement, bool bCapturesOwnedTiles) {
    CultureBombTrigger row;
    row.m_eImprovement = eImprovement;
    row.m_bCapturesOwnedTerritory = bCapturesOwnedTiles;
    m_aCultureBombTriggers.edit().push_back(row);
}

bool Culture::IsCultureBombTrigger(ImprovementTypes eImprovement, bool * bCapturesOwnedTiles) const {
    bool bOutput = false;
    for (const auto& row : m_aCultureBombTriggers.get()) {
        if (row.m_eImprovement == eImprovement) {
            if (row.m_bCapturesOwnedTerritory && bCapturesOwnedTiles) {
                *bCapturesOwnedTiles = row.m_bCapturesOwnedTerritory;
                return true;
            } else if (bCapturesOwnedTiles) {
                bOutput = true;
            } else {
                return true;
            }
        }
    }
    if (bOutput) {
        *bCapturesOwnedTiles = false;
        return true;
    }
    return false;
}

int Culture::GetNumPoliciesEnactedSpecificType(GovernmentSlotTypes eGovernmentSlot) const {
    int count = 0;
    for (const auto& slot : m_aActivePolicies.get()) {
        if (slot.m_ePolicyType == PolicyTypes(-1)) continue;
        const auto* policy = Definitions::GetPolicyDefinitions().Find(static_cast<uint>(slot.m_ePolicyType));
        if (policy && GovernmentSlotTypes(policy->GetSlotReference()->GetCollectionIndex()) == eGovernmentSlot) ++count;
    }
    return count;
}

void Culture::RemoveCultureBombTrigger(DistrictTypes eDistrict, bool bCapturesOwnedTiles) {
    for (auto it = m_aCultureBombTriggers.edit().begin(); it != m_aCultureBombTriggers.edit().end(); ++it) {
        if (it->m_eDistrict == eDistrict && it->m_bCapturesOwnedTerritory == bCapturesOwnedTiles) {
            m_aCultureBombTriggers.edit().erase(it);
            return;
        }
    }
}

} // namespace GameCore::Player

#ifdef _MSC_VER

namespace GameCore::Player {

Localization::String Culture::GetTourismTooltipAt(int plot) const {
    Localization::String text("");
    GetTourismAt(plot, &text);
    return text;
}

} // namespace GameCore::Player
#endif

// Linux XP2 RVA 0x2a7ce90
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::GovernmentSlotReplacement & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GovernmentTypeSlotModifier.auto.inl"

// Linux XP2 RVA 0x2a7cee0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::GovernmentTypeSlotModifier & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2a7cf80
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::TourismLocation & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2a7cfd0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::CultureBombTrigger & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2a7d020
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::FeatureUnlock & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2a7d070
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::TourismIntoFavor & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2a7d0c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::GreatWorkObjectTourismModifier & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2a7d110
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::PolicyFavor & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2a7d160
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::BuildingFavor & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2a7ce40
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::GovernmentSlot & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "Reconstruction/inc/Serialization/Functions.hpp"

namespace Serialization {

// Linux XP2 RVA 0x2a6dd30
OStream& operator<<(OStream& stream, const GameCore::Player::GovernmentSlot& value) {
    stream << value.m_ePolicyType;
    stream << value.m_eSlotType;
    return stream;
}

// Linux XP2 RVA 0x2a6dd60
IStream& operator>>(IStream& stream, GameCore::Player::GovernmentSlot& value) {
    stream >> value.m_ePolicyType;
    stream >> value.m_eSlotType;
    return stream;
}

// Linux XP2 RVA 0x2a6def0
OStream& operator<<(OStream& stream, const GameCore::Player::TouristCount& value) {
    stream << value.m_ePlayerTouristsFrom;
    stream << value.m_iTouristCount;
    return stream;
}

// Linux XP2 RVA 0x2a6df20
IStream& operator>>(IStream& stream, GameCore::Player::TouristCount& value) {
    stream >> value.m_ePlayerTouristsFrom;
    stream >> value.m_iTouristCount;
    return stream;
}

} // namespace Serialization

namespace GameCore::Player {

// Linux XP2 RVA 0x2a74500
GameCore::Player::GovernmentSlot Culture::GetAppropriatePreviousGovernmentPolicy(
        GameCore::GovernmentSlotTypes eDesiredGovSlotType) {
    GameCore::Player::GovernmentSlot kSlot;
    kSlot.m_eSlotType = eDesiredGovSlotType;
    kSlot.m_ePolicyType = GameCore::PolicyTypes(-1);
    for (int iSlot = 0; iSlot < static_cast<int>(m_aPreviousGovernmentPolicies.get().size()); ++iSlot) {
        GameCore::Player::GovernmentSlot& govSlot = m_aPreviousGovernmentPolicies.edit()[iSlot];
        if (govSlot.m_eSlotType != eDesiredGovSlotType || govSlot.m_ePolicyType == GameCore::PolicyTypes(-1)) continue;
        const auto* policy = GameCore::Definitions::GetPolicyDefinitions().At(
            static_cast<unsigned int>(govSlot.m_ePolicyType));
        if (!policy) continue;
        const auto ePolicy = govSlot.m_ePolicyType;
        kSlot.m_ePolicyType = ePolicy;
        m_abPolicyIsInPlace.edit()[static_cast<int>(ePolicy)] = true;
        govSlot.m_eSlotType = GameCore::GovernmentSlotTypes(-1);
        govSlot.m_ePolicyType = GameCore::PolicyTypes(-1);
        break;
    }
    return kSlot;
}

// Linux XP2 RVA 0x2a754b0
bool Culture::CanFillAllPolicySlots() const {
    struct PolicySlotFillInfo {
        GameCore::GovernmentSlotTypes eSlotType;
        bool bAllowsAnyPolicy;
        int iNumSlots;
        int iNumUnlocked;
    };

    eastl::fixed_vector<PolicySlotFillInfo, 6, true, eastl::allocator> fillInfos;
    const auto& governmentSlots = GameCore::Definitions::GetGovernmentSlotDefinitions();
    for (const auto* slotInfo : governmentSlots) {
        if (!slotInfo) continue;
        PolicySlotFillInfo fillInfo;
        fillInfo.eSlotType = static_cast<GameCore::GovernmentSlotTypes>(
            slotInfo->GetCollectionIndex());
        fillInfo.bAllowsAnyPolicy = slotInfo->IsAllowsAnyPolicy();
        fillInfo.iNumSlots = GetNumPolicySlotsSpecificType(fillInfo.eSlotType);
        fillInfo.iNumUnlocked = GetNumPoliciesUnlockedOfType(fillInfo.eSlotType);
        fillInfos.push_back(fillInfo);
    }

    auto fillInfo = fillInfos.begin();
    const auto fillInfoEnd = fillInfos.end();
    for (; fillInfo != fillInfoEnd; ++fillInfo) {
        auto& currentInfo = *fillInfo;
        if (currentInfo.bAllowsAnyPolicy || currentInfo.iNumSlots <= 0) continue;
        int iNumToAssign = currentInfo.iNumSlots;
        if (currentInfo.iNumUnlocked < iNumToAssign)
            iNumToAssign = currentInfo.iNumUnlocked;
        currentInfo.iNumUnlocked -= iNumToAssign;
        currentInfo.iNumSlots -= iNumToAssign;
    }
    for (auto& fillInfo : fillInfos) {
        if (!fillInfo.bAllowsAnyPolicy || fillInfo.iNumSlots <= 0) continue;
        for (auto& availableInfo : fillInfos) {
            const int iNumToAssign = std::min(fillInfo.iNumSlots, availableInfo.iNumUnlocked);
            availableInfo.iNumUnlocked -= iNumToAssign;
            fillInfo.iNumSlots -= iNumToAssign;
            if (fillInfo.iNumSlots == 0) break;
        }
    }
    for (const auto& fillInfo : fillInfos)
        if (fillInfo.iNumSlots > 0) return false;
    return true;
}

// Linux XP2 RVA 0x2a756f0
int Culture::GetNumPoliciesUnlockedOfType(GovernmentSlotTypes eGovernmentSlot) const {
    int count = 0;
    const auto& policies = Definitions::GetPolicyDefinitions();
    auto it = policies.begin();
    const auto end = policies.end();
    for (; it != end; ++it) {
        if (!IsPolicyUnlocked(PolicyTypes((*it)->GetCollectionIndex()))) continue;
        if ((*it)->GetSlotReference() &&
            GovernmentSlotTypes((*it)->GetSlotReference()->GetCollectionIndex()) == eGovernmentSlot) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2a75b60
bool Culture::HasGovernment(GovernmentTypes eGovernment) const {
    const int index = static_cast<int>(eGovernment);
    return index >= 0 && index < static_cast<int>(Definitions::GetGovernmentDefinitions().size()) && m_abGovernmentUnlocked.get()[index];
}

// Linux XP2 RVA 0x2a75e30
int Culture::GetNumPoliciesEnacted() const {
    int count = 0;
    const auto& enacted = m_abPolicyHasBeenEnacted.get();
    for (auto it = enacted.begin(); it != enacted.end(); ++it) count += *it;
    return count;
}

// Linux XP2 RVA 0x2a761f0
void Culture::SetPolicyEnacted(PolicyTypes ePolicy) {
    const int index = static_cast<int>(ePolicy);
    if (static_cast<uint>(index) < m_abPolicyHasBeenEnacted.get().size()) m_abPolicyHasBeenEnacted.edit()[index] = true;
}

// Linux XP2 RVA 0x2a76320
bool Culture::HasPolicyBeenEnacted(PolicyTypes ePolicy) const {
    const int index = static_cast<int>(ePolicy);
    return static_cast<uint>(index) < m_abPolicyHasBeenEnacted.get().size() ? m_abPolicyHasBeenEnacted.get()[index] : false;
}

// Linux XP2 RVA 0x2a783c0
CivicTypes Culture::FindFeatureModifiedUnlock(FeatureTypes eFeature) const {
    for (const auto& entry : m_aUnlockFeatures.get()) {
        if (entry.m_eFeature == eFeature) return entry.m_eCivic;
    }
    return CivicTypes(-1);
}

// Linux XP2 RVA 0x2a79450
FixedPoint Culture::GetTourismOn(PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (static_cast<uint>(index) >= 64) return FixedPoint(0);
    if (index >= 22) return FixedPoint(0);
    return m_axTourismOn.get()[index];
}

// Linux XP2 RVA 0x2a79610
void Culture::OnBuildingConstructed(GameCore::City::Instance * pCity,
        GameCore::BuildingTypes eBuilding, int, bool bOriginalConstruction) {
    const auto eOwner = pCity->GetOwner();
    if (eOwner != GetPlayer().GetID() || bOriginalConstruction != true) return;
    if (GetFreeCivicBoostWonderEra() <= 0) return;
    const auto* pBuilding = GameCore::Definitions::GetBuildingDefinitions().Find(
        static_cast<unsigned int>(eBuilding));
    if (!pBuilding || !pBuilding->IsIsWonder()) return;
    const auto eEra = GameCore::Rules::Era::Get().GetEraOfPrereqs(eBuilding);
    if (eEra == GameCore::EraTypes(-1)) return;
    GrantRandomBoostsByEra(GetFreeCivicBoostWonderEra(), eEra, eEra);
}

// Linux XP2 RVA 0x2a7bee0
bool Culture::HasGreatWork(GameCore::GreatWorkListIndex iIndex,
        GameCore::Player::CityID* pCityId, GameCore::BuildingTypes* pBuilding, int* pSlot) const {
    const auto& cities = GetPlayer().GetCities();
    for (auto city = cities.Begin(); city != cities.End(); ++city) {
        if (city->GetBuildings().IsInCity(iIndex)) {
            if (pCityId) {
                *pCityId = city->GetComponentID();
                if (pBuilding) {
                    for (const auto& building : city->GetBuildings().GetGreatWorkBuildings()) {
                        for (uint i = 0; i < building.m_kSlots.size(); ++i) {
                            if (building.m_kSlots[i].m_eGreatWorkIndex == iIndex) {
                                *pBuilding = building.m_eBuilding;
                                if (pSlot) *pSlot = static_cast<int>(i);
                                return true;
                            }
                        }
                    }
                }
            }
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2a7cc60
void Culture::SetGreatWorkObjectTourismModifier(GreatWorkObjectTypes eGreatWorkObjectType, int iMod) {
    if (eGreatWorkObjectType == GreatWorkObjectTypes(-1)) return;
    for (auto& row : m_aGreatWorkObjectTourismModifiers.edit()) {
        if (row.m_eGreatWorkObjectType == eGreatWorkObjectType) {
            row.m_iTourismMod = iMod;
            return;
        }
    }
}

} // namespace GameCore::Player
