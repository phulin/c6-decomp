#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassName.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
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
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/GreatPeoplePoints.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/YieldChangePerEarnedGreatPersonClassOnResourceType.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_GreatPersonPoint.parts/District_GreatPersonPointValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectSpaceRace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.parts/PseudoYield.inl"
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
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatPersonPoint.parts/Building_GreatPersonPoint.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.parts/CivilizationLevel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_CitizenGreatPersonPoint.parts/District_CitizenGreatPersonPoint.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_GreatPersonPoint.parts/District_GreatPersonPoint.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_GreatPersonPoint.parts/Project_GreatPersonPoint.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.parts/PseudoYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.parts/ScoringLineItem.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.parts/TurnPhase.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.parts/HeroClaimData.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.parts/Heroes.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/MessageData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/MissionHistoryRecord.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/NotificationID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.inl"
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
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_CitizenGreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Bonuses.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include <algorithm>
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/GreatPersonEarnedBoost.auto.inl"

namespace Serialization {

static const int CurrentVersion = 13;

// Linux XP2 RVA 0x2b10b30
OStream& operator<<(OStream& stream, const GameCore::Player::YieldChangePerEarnedGreatPersonClassOnResourceType& value) {
    stream << CurrentVersion;
    stream << value.m_eYield;
    stream << value.m_eGreatPersonClass;
    stream << value.m_eResource;
    stream << value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2b10b90
IStream& operator>>(IStream& stream, GameCore::Player::YieldChangePerEarnedGreatPersonClassOnResourceType& value) {
    int version;
    stream >> version;
    stream >> value.m_eYield;
    stream >> value.m_eGreatPersonClass;
    stream >> value.m_eResource;
    stream >> value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2b10bf0
OStream& operator<<(OStream& stream, const GameCore::Player::GreatPersonEarnedBoost& value) {
    stream << CurrentVersion;
    stream << value.m_eGreatPersonClass;
    stream << value.m_bTechBoost;
    stream << value.m_bOtherPlayers;
    return stream;
}

// Linux XP2 RVA 0x2b10cb0
OStream& operator<<(OStream& stream, const GameCore::Player::GreatPeoplePoints& value) {
    stream << CurrentVersion;

    const GameCore::PlayerTypes player = value.m_pPlayer != nullptr
        ? value.GetPlayer().GetID() : GameCore::PlayerTypes::NO_PLAYER;
    EnumToStream<GameCore::PlayerTypes>(stream, player);

    WriteIndexHashArray(stream, value.m_axPointsTotal.get().begin(),
                        GameCore::Definitions::GetGreatPersonClassDefinitions());
    WriteIndexHashArray(stream, value.m_axPointsEarnedThisTurn.get().begin(),
                        GameCore::Definitions::GetGreatPersonClassDefinitions());
    WriteIndexHashArray(stream, value.m_axBonusPointsPerTurn.get().begin(),
                        GameCore::Definitions::GetGreatPersonClassDefinitions());
    stream << value.m_iFreeGreatPersonPoints;
    stream << value.m_iPointsRefundPercent;
    stream << value.m_bNoPatronageFaith;
    stream << value.m_bNoPatronageGold;
    WriteIndexHashArray(stream, value.m_aiPatronageDiscountPercent.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_aiBonusPointsPerTurnPercent.get().begin(),
                        GameCore::Definitions::GetGreatPersonClassDefinitions());
    WriteIndexHashArray(stream, value.m_axYieldModifierPerEarnedGreatPerson.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    stream << value.m_aYieldChangePerEarnedGreatPersonClass;
    stream << value.m_aGreatPersonBoostList;
    stream << value.m_aGreatPersonClassNoPoints;
    return stream;
}

// Linux XP2 RVA 0x2b10e80
IStream& operator>>(IStream& stream, GameCore::Player::GreatPeoplePoints& value) {
    int version;
    stream >> version;

    GameCore::PlayerTypes player = GameCore::PlayerTypes::NO_PLAYER;
    EnumFromStream<GameCore::PlayerTypes>(stream, player);
    value.Initialize(&GameCore::Context::Globals::GetPlayer(player));

    if (version <= 2) {
        eastl::vector<int> oldPoints;
        oldPoints.resize(GameCore::Definitions::GetGreatPersonClassDefinitions().GetCount(), 0);
        ReadIndexHashArray(stream, oldPoints.begin(),
                           GameCore::Definitions::GetGreatPersonClassDefinitions());
        if (oldPoints.size() == value.m_axPointsTotal.get().size()) {
            for (int i = 0; i < static_cast<int>(oldPoints.size()); ++i) {
                value.m_axPointsTotal.edit()[i] = oldPoints[i];
            }
        }
    } else {
        ReadIndexHashArray(stream, value.m_axPointsTotal.edit().begin(),
                           GameCore::Definitions::GetGreatPersonClassDefinitions());
    }

    ReadIndexHashArrayVersioned(stream, value.m_axPointsEarnedThisTurn.edit().begin(),
                                GameCore::Definitions::GetGreatPersonClassDefinitions(),
                                version, 8, FixedPointT<8>(0));
    ReadIndexHashArray(stream, value.m_axBonusPointsPerTurn.edit().begin(),
                       GameCore::Definitions::GetGreatPersonClassDefinitions());
    ReadVersioned(stream, value.m_iFreeGreatPersonPoints.edit(), version, 2, 0);
    ReadVersioned(stream, value.m_iPointsRefundPercent.edit(), version, 4, 0);
    ReadVersioned(stream, value.m_bNoPatronageFaith, version, 9, false);
    ReadVersioned(stream, value.m_bNoPatronageGold, version, 9, false);
    ReadIndexHashArrayVersioned(stream, value.m_aiPatronageDiscountPercent.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 5, 0);
    ReadIndexHashArrayVersioned(stream, value.m_aiBonusPointsPerTurnPercent.edit().begin(),
                                GameCore::Definitions::GetGreatPersonClassDefinitions(),
                                version, 6, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldModifierPerEarnedGreatPerson.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 7, 0);
    ReadVersioned(stream, value.m_aYieldChangePerEarnedGreatPersonClass.edit(), version, 13,
                  value.m_aYieldChangePerEarnedGreatPersonClass.edit());
    if (version >= 10) stream >> value.m_aGreatPersonBoostList;
    ReadVersioned(stream, value.m_aGreatPersonClassNoPoints.edit(), version, 12,
                  value.m_aGreatPersonClassNoPoints);
    return stream;
}

// Linux XP2 RVA 0x2b10c40
IStream& operator>>(IStream& stream, GameCore::Player::GreatPersonEarnedBoost& value) {
    int version;
    stream >> version;
    stream >> value.m_eGreatPersonClass;
    stream >> value.m_bTechBoost;
    ReadVersioned(stream, value.m_bOtherPlayers, version, 11, true);
    return stream;
}

} // namespace Serialization

namespace GameCore {
extern YieldTypes YIELD_FAITH;
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b11300
GreatPeoplePoints::GreatPeoplePoints()
    : m_syncArchive(*this, AutoVariableString("PlayerGreatPeoplePoints"), AutoVariable::GetSyncManager()),
      m_axPointsTotal(AutoVariableString("m_axPointsTotal"), m_syncArchive),
      m_axPointsEarnedThisTurn(AutoVariableString("m_axPointsEarnedThisTurn"), m_syncArchive),
      m_axBonusPointsPerTurn(AutoVariableString("m_axBonusPointsPerTurn"), m_syncArchive),
      m_aiBonusPointsPerTurnPercent(AutoVariableString("m_aiBonusPointsPerTurnPercent"), m_syncArchive),
      m_iFreeGreatPersonPoints(AutoVariableString("m_iFreeGreatPersonPoints"), m_syncArchive),
      m_iPointsRefundPercent(AutoVariableString("m_iPointsRefundPercent"), m_syncArchive),
      m_aiPatronageDiscountPercent(AutoVariableString("m_aiPatronageDiscountPercent"), m_syncArchive),
      m_axYieldModifierPerEarnedGreatPerson(AutoVariableString("m_axYieldModifierPerEarnedGreatPerson"), m_syncArchive),
      m_aYieldChangePerEarnedGreatPersonClass(AutoVariableString("m_aYieldChangePerEarnedGreatPersonClass"), m_syncArchive),
      m_bNoPatronageFaith(AutoVariableString("m_bNoPatronageFaith"), m_syncArchive),
      m_bNoPatronageGold(AutoVariableString("m_bNoPatronageGold"), m_syncArchive),
      m_aGreatPersonBoostList(AutoVariableString("m_aGreatPersonBoostList"), m_syncArchive),
      m_aGreatPersonClassNoPoints(AutoVariableString("m_aGreatPersonClassNoPoints"), m_syncArchive),
      m_pPlayer(nullptr) {
    m_syncArchive.SetDebugFullPayloadDeltaUnion(true);
}

// Linux XP2 RVA 0x2b11290
void GreatPeoplePoints::Initialize(GameCore::Player::Instance * pPlayer) {
    m_pPlayer = pPlayer;
    ComponentID componentID(GetPlayer().GetID(), 0, ComponentID::PLAYER_GPPOINTS);
    m_syncArchive.SetID(componentID.GetBits());
    Reset();
}

// Linux XP2 RVA 0x2b12350
void GreatPeoplePoints::ChangePointsTotal(GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint xChange) {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(m_axPointsTotal.get().size())) return;
    if (!CanEarnPoints() && xChange > GameCore::FixedPoint(0)) return;
    SetPointsTotal(eClass, m_axPointsTotal.edit()[static_cast<uint>(index)] + xChange);
}

// Linux XP2 RVA 0x2b123f0
GameCore::FixedPoint GreatPeoplePoints::GetPointsTotal(GameCore::GreatPersonClassTypes eClass) const {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(m_axPointsTotal.get().size())) return GameCore::FixedPoint(0);
    return m_axPointsTotal.get()[static_cast<uint>(index)] + GameCore::FixedPoint(m_iFreeGreatPersonPoints.get());
}

// Linux XP2 RVA 0x2b12460
void GreatPeoplePoints::SetPointsTotal(GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint xValue) {
    if (static_cast<int>(eClass) < 0 ||
        static_cast<int>(eClass) >= static_cast<int>(m_axPointsTotal.get().size())) return;
    if (!(xValue >= GameCore::FixedPoint(0))) xValue = 0;
    if (!CanEarnPoints() && xValue > m_axPointsTotal.get()[static_cast<uint>(eClass)]) return;
    FixedPoint xOldValue = m_axPointsTotal.get()[static_cast<uint>(eClass)];
    if (xValue != xOldValue) {
        m_axPointsTotal.edit()[static_cast<uint>(eClass)] = xValue;
        Context::Globals::GetGame()->GetSignals().OnGreatPersonPointsChanged.Dispatch(
            m_pPlayer.edit(), eClass, xValue, xValue - xOldValue);
        Reporting::Event::Send(0x884c48ceu, static_cast<int>(GetPlayer().GetID()));
    }
}

// Linux XP2 RVA 0x2b12620
void GreatPeoplePoints::SetBonusPointsPerTurn(GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint xValue) {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(m_axBonusPointsPerTurn.get().size())) return;
    if (xValue.AsInt() < 0) xValue = 0;
    m_axBonusPointsPerTurn.edit()[static_cast<uint>(index)] = xValue;
}

// Linux XP2 RVA 0x2b12680
void GreatPeoplePoints::ChangeBonusPointsPerTurn(GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint xChange) {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(m_axBonusPointsPerTurn.get().size())) return;
    SetBonusPointsPerTurn(eClass, xChange + m_axBonusPointsPerTurn.edit()[static_cast<uint>(index)]);
}

// Linux XP2 RVA 0x2b12750
void GreatPeoplePoints::ChangeBonusPointsPerTurnPercent(GameCore::GreatPersonClassTypes eClass, int iChange) {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(m_axBonusPointsPerTurn.get().size())) return;
    m_aiBonusPointsPerTurnPercent.edit()[static_cast<uint>(index)] += iChange;
    if (m_aiBonusPointsPerTurnPercent.get()[static_cast<uint>(index)] < 0)
        m_aiBonusPointsPerTurnPercent.edit()[static_cast<uint>(index)] = 0;
}

// Linux XP2 RVA 0x2b128b0
int GreatPeoplePoints::GetPatronageDiscountPercent(GameCore::YieldTypes eYield) const {
    const int index = static_cast<int>(eYield);
    if (index < 0 || index >= static_cast<int>(m_aiPatronageDiscountPercent.get().size())) return 0;
    return m_aiPatronageDiscountPercent.get()[static_cast<uint>(index)];
}

// Linux XP2 RVA 0x2b128f0
void GreatPeoplePoints::ChangePatronageDiscountPercent(GameCore::YieldTypes eYield, int iChange) {
    const int index = static_cast<int>(eYield);
    if (index < 0 || index >= static_cast<int>(m_aiPatronageDiscountPercent.get().size())) return;
    m_aiPatronageDiscountPercent.edit()[static_cast<uint>(index)] += iChange;
    if (m_aiPatronageDiscountPercent.get()[static_cast<uint>(index)] > 100)
        m_aiPatronageDiscountPercent.edit()[static_cast<uint>(index)] = 100;
    if (m_aiPatronageDiscountPercent.get()[static_cast<uint>(index)] < 0)
        m_aiPatronageDiscountPercent.edit()[static_cast<uint>(index)] = 0;
}

// Linux XP2 RVA 0x2b12990
bool GreatPeoplePoints::IsNoPatronageWith(GameCore::YieldTypes eYield) const {
    if (eYield == GameCore::YIELD_GOLD) return m_bNoPatronageGold.get();
    if (eYield == GameCore::YIELD_FAITH) return m_bNoPatronageFaith.get();
    return false;
}

// Linux XP2 RVA 0x2b129c0
void GreatPeoplePoints::SetNoPatronageWith(GameCore::YieldTypes eYield, bool bNewValue) {
    if (eYield == GameCore::YIELD_GOLD) m_bNoPatronageGold = bNewValue;
    else if (eYield == GameCore::YIELD_FAITH) m_bNoPatronageFaith = bNewValue;
}

// Linux XP2 RVA 0x2b12a00
bool GreatPeoplePoints::IsGreatPersonClassNoPoints(GameCore::GreatPersonClassTypes eGPClass) const {
    for (const auto eClass : m_aGreatPersonClassNoPoints.get())
        if (eClass == eGPClass) return true;
    return false;
}

// Linux XP2 RVA 0x2b12a50
GameCore::FixedPoint GreatPeoplePoints::GetCachedPointsPerTurn(GameCore::GreatPersonClassTypes eClass) const {
    GameCore::FixedPoint xPoints(0);
    if (!CanEarnPoints()) return xPoints;
    for (const auto & city : GetPlayer().GetCities()) {
        if (city.HasCityBuildAI()) {
            const auto & classInfo = Definitions::GetGreatPersonClassDefinitions().At(static_cast<uint>(eClass));
            const auto pseudoYield = classInfo->GetPseudoYieldReference()->GetCollectionIndex();
            xPoints += city.GetCityBuildAI().GetCityPseudoYield(static_cast<GameCore::PseudoYieldTypes>(pseudoYield));
        }
        const auto eHappiness = city.GetGrowth().GetHappiness();
        xPoints += city.GetCityHappinessGreatPersonModifier(eHappiness, eClass);
    }
    xPoints += GameCore::FixedPoint(GetBonusPointsPerTurn(eClass).AsInt());
    const int iPercent = GetBonusPointsPerTurnPercent(eClass);
    if (0 < iPercent) {
        xPoints += xPoints * (GameCore::FixedPoint(iPercent) / GameCore::FixedPoint(100));
    }
    return xPoints;
}

// Linux XP2 RVA 0x2b12c20
GameCore::FixedPoint GreatPeoplePoints::GetFaithFromUnusedGreatPeoplePoints() const {
    GameCore::FixedPoint xUnusedPoints(0);
    for (const auto * pClassInfo : Definitions::GetGreatPersonClassDefinitions()) {
        if (!pClassInfo) continue;
        const auto eClass = static_cast<GameCore::GreatPersonClassTypes>(pClassInfo->GetCollectionIndex());
        if (!Game::GreatPeople::Get().CanEverEarnClass(GetPlayer().GetID(), eClass, false, nullptr))
            xUnusedPoints += GetPointsEarnedThisTurn(eClass);
    }
    GameCore::FixedPoint xFaith(0);
    if (xUnusedPoints > GameCore::FixedPoint(0)) {
        GameCore::FixedPoint xRate(Context::Globals::GetParameters()->FAITH_PER_UNUSED_GREAT_PERSON_POINT());
        xFaith = xRate * xUnusedPoints;
    }
    return xFaith;
}

// Linux XP2 RVA 0x2b12d50
GameCore::FixedPoint GreatPeoplePoints::GetYieldModifierFromEarnedGreatPeople(GameCore::YieldTypes eYield) const {
    GameCore::FixedPoint xModifier(0);
    GameCore::Game::Instance * const pkGame = Context::Globals::GetGame();
    if (pkGame) {
        const FixedPoint xModifierPerPerson = GetYieldModifierPerEarnedGreatPerson(eYield);
        if (xModifierPerPerson > GameCore::FixedPoint(0)) {
            const int iGreatPeopleEarned = Game::GreatPeople::Get().CountPeopleReceivedByPlayer(
                static_cast<GameCore::GreatPersonClassTypes>(-1), GetPlayer().GetID());
            xModifier += xModifierPerPerson * GameCore::FixedPoint(iGreatPeopleEarned);
        }
    }
    const int iMaxModifier = Context::Globals::GetParameters()->YIELD_MODIFIER_PER_EARNED_GREAT_PERSON_MAXIMUM();
    if (xModifier > GameCore::FixedPoint(iMaxModifier)) xModifier = iMaxModifier;
    return xModifier;
}

// Linux XP2 RVA 0x2b12e50
GameCore::FixedPoint GreatPeoplePoints::GetYieldModifierPerEarnedGreatPerson(GameCore::YieldTypes eYield) const {
    const uint index = static_cast<uint>(eYield);
    if (index < m_axYieldModifierPerEarnedGreatPerson.get().size()) return m_axYieldModifierPerEarnedGreatPerson.get()[index];
    return GameCore::FixedPoint(0);
}

// Linux XP2 RVA 0x2b12ea0
void GreatPeoplePoints::SetYieldModifierPerEarnedGreatPerson(GameCore::YieldTypes eYield, GameCore::FixedPoint xValue) {
    const uint index = static_cast<uint>(eYield);
    if (index >= m_axYieldModifierPerEarnedGreatPerson.get().size()) return;
    m_axYieldModifierPerEarnedGreatPerson.edit()[index] = xValue;
}

// Linux XP2 RVA 0x2b11cb0
GameCore::FixedPoint GreatPeoplePoints::CalculatePointsPerTurn(GameCore::GreatPersonClassTypes eClass) {
    GameCore::FixedPoint xPoints(0);
    if (CanEarnPoints()) {
        if (IsGreatPersonClassNoPoints(eClass)) return GameCore::FixedPoint(0);
        const auto & districtPoints = Definitions::GetDistrict_GreatPersonPointDefinitions();
        const auto & districtPointsPerCitizen = Definitions::GetDistrict_CitizenGreatPersonPointDefinitions();
        for (GameCore::City::Instance & city : EditPlayer().EditCities()) {
            GameCore::FixedPoint xCityPoints(0);
            for (const unsigned int & districtID : city.GetDistricts().GetList()) {
                const GameCore::District::Instance * pkDistrict = city.GetDistricts().GetDistrictByID(districtID);
                if (!pkDistrict->IsComplete()) continue;
                if (pkDistrict->IsPillaged()) continue;
                for (auto * const & it : districtPoints) {
                    const GameCore::Definition::District * const pDistrictReference = it->GetDistrictReference();
                    if (!pDistrictReference) continue;
                    if (static_cast<uint>(pkDistrict->GetType()) != pDistrictReference->GetCollectionIndex()) continue;
                    const GameCore::Definition::GreatPersonClass * const pClassReference = it->GetGreatPersonClassReference();
                    if (!pClassReference) continue;
                    if (pClassReference->GetCollectionIndex() != static_cast<uint>(eClass)) continue;
                    xCityPoints += GameCore::FixedPoint(pkDistrict->GetGreatPersonPointAdjuster());
                    xCityPoints += GameCore::FixedPoint(
                        it->GetPointsPerTurn() * (pkDistrict->GetGreatPersonPointMultiplier() + 100) / 100);
                }
                xCityPoints += pkDistrict->GetGreatPersonPointChange(eClass);
                for (auto * const & it : districtPointsPerCitizen) {
                    const GameCore::Definition::District * const pDistrictReference = it->GetDistrictReference();
                    if (!pDistrictReference) continue;
                    if (static_cast<uint>(pkDistrict->GetType()) != pDistrictReference->GetCollectionIndex()) continue;
                    const GameCore::Definition::GreatPersonClass * const pClassReference = it->GetGreatPersonClassReference();
                    if (!pClassReference) continue;
                    if (pClassReference->GetCollectionIndex() != static_cast<uint>(eClass)) continue;
                    const GameCore::Map::Plot::Instance * districtPlot = pkDistrict->GetPlot();
                    if (!districtPlot) break;
                    const int citizensWorkingDistrict = city.GetCitizens().GetPlotWorkers(districtPlot) +
                        city.GetCitizens().GetPlotForcedWorkers(districtPlot);
                    if (citizensWorkingDistrict <= 0) continue;
                    xCityPoints += GameCore::FixedPoint(it->GetPointsPerTurn() * citizensWorkingDistrict);
                }
            }
            const auto & buildingPoints = Definitions::GetBuilding_GreatPersonPointDefinitions();
            for (auto * const & it : buildingPoints) {
                const GameCore::Definition::GreatPersonClass * const pClassReference = it->GetGreatPersonClassReference();
                if (!pClassReference) continue;
                if (pClassReference->GetCollectionIndex() != static_cast<uint>(eClass)) continue;
                const GameCore::Definition::Building * const pBuildingReference = it->GetBuildingReference();
                if (!pBuildingReference) continue;
                const GameCore::BuildingTypes eBuilding = static_cast<GameCore::BuildingTypes>(pBuildingReference->GetCollectionIndex());
                const int iNumBuildings = city.GetBuildings().HasBuilding(eBuilding);
                if (iNumBuildings == 0) continue;
                if (city.GetBuildings().IsPillaged(eBuilding)) continue;
                xCityPoints += GameCore::FixedPoint(it->GetPointsPerTurn());
            }
            const int iCityBonusPercent = city.GetGreatPersonPointBonusPercent();
            if (xCityPoints != GameCore::FixedPoint(0)) {
                if (iCityBonusPercent != 0) {
                    xCityPoints = (xCityPoints * GameCore::FixedPoint(iCityBonusPercent + 100)) /
                        GameCore::FixedPoint(100);
                }
            }
            xPoints += xCityPoints;
            if (city.HasCityBuildAI()) {
                city.EditCityBuildAI().CacheCityPseudoYield(
                    xCityPoints,
                    static_cast<GameCore::PseudoYieldTypes>(Definitions::GetGreatPersonClassDefinitions()
                        .At(static_cast<uint>(eClass))->GetPseudoYieldReference()->GetCollectionIndex()));
            }
        }
        for (const GameCore::City::Instance & kCity : GetPlayer().GetCities()) {
            const GameCore::HappinessTypes eHappiness = kCity.GetGrowth().GetHappiness();
            xPoints += kCity.GetCityHappinessGreatPersonModifier(eHappiness, eClass);
        }
        xPoints += GameCore::FixedPoint(GetBonusPointsPerTurn(eClass).AsInt());
        const int iModifier = GetBonusPointsPerTurnPercent(eClass);
        if (iModifier > 0) {
            xPoints += xPoints * (GameCore::FixedPoint(iModifier) / GameCore::FixedPoint(100));
        }
    }
    return xPoints;
}

// Linux XP2 RVA 0x2b134e0
void GreatPeoplePoints::OnGreatPersonCreated(GameCore::Unit::Instance * greatPerson,
                                              GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int) {
    GreatPersonEarnedBoostList aList = GetGreatPersonEarnedBoosts(greatPerson->GetGreatPerson().GetClass());
    for (auto & kBoost : aList) {
        if (kBoost.m_bOtherPlayers && greatPerson->GetOwner() == m_pPlayer->GetID()) continue;
        if (!kBoost.m_bOtherPlayers && greatPerson->GetOwner() != m_pPlayer->GetID()) continue;
        if (kBoost.m_bTechBoost)
            m_pPlayer->EditTechs().GrantRandomBoostGoodyHut(1, GameCore::BOOST_SOURCE_WONDER);
        else
            m_pPlayer->EditCulture().GrantRandomBoostGoodyHut(1, GameCore::BOOST_SOURCE_WONDER);
    }
}

// Linux XP2 RVA 0x2b136c0
void GreatPeoplePoints::RemoveGreatPersonEarnedBoost(GameCore::GreatPersonClassTypes eGPClass,
                                                      bool bTechBoost, bool bOtherPlayers) {
    const auto newEnd = std::remove_if(m_aGreatPersonBoostList.edit().begin(), m_aGreatPersonBoostList.edit().end(),
        [eGPClass, bTechBoost, bOtherPlayers](const GreatPersonEarnedBoost & boost) {
            return boost.m_eGreatPersonClass == eGPClass && boost.m_bTechBoost == bTechBoost &&
                   boost.m_bOtherPlayers == bOtherPlayers;
        });
    m_aGreatPersonBoostList.edit().erase(newEnd, m_aGreatPersonBoostList.edit().end());
}

// Linux XP2 RVA 0x2b137e0
void GreatPeoplePoints::SetGreatPersonClassNoPoints(GameCore::GreatPersonClassTypes eGPClass, bool bNoPoints) {
    if (eGPClass == static_cast<GameCore::GreatPersonClassTypes>(-1)) return;
    if (bNoPoints) {
        m_aGreatPersonClassNoPoints.edit().push_back(eGPClass);
        return;
    }
    for (auto it = m_aGreatPersonClassNoPoints.edit().begin(); it != m_aGreatPersonClassNoPoints.edit().end(); ++it) {
        if (*it == eGPClass) {
            m_aGreatPersonClassNoPoints.edit().erase(it);
            return;
        }
    }
}

// Linux XP2 RVA 0x2b12830
int GreatPeoplePoints::GetPointsRefundPercent() const {
    return m_iPointsRefundPercent.get();
}

// Linux XP2 RVA 0x2b13690
void GreatPeoplePoints::AddGreatPersonEarnedBoost(GameCore::GreatPersonClassTypes eGPClass, bool bTechBoost, bool bOtherPlayers) {
    const GreatPersonEarnedBoost entry{eGPClass, bTechBoost, bOtherPlayers};
    m_aGreatPersonBoostList.edit().push_back(entry);
}

// Linux XP2 RVA 0x2b11c10
bool GreatPeoplePoints::CanEarnPoints() const {
    if (!(m_pPlayer != nullptr)) return false;
    if (!GetPlayer().IsAlive()) return false;
    const auto* level = Definitions::GetCivilizationLevelDefinitions().Find(
        static_cast<uint>(GetPlayer().GetLevel()));
    if (level) return level->IsCanEarnGreatPeople();
    return false;
}

// Linux XP2 RVA 0x2b127d0
void GreatPeoplePoints::ChangeFreeGreatPersonPoints(int iChange) {
    m_iFreeGreatPersonPoints += iChange;
    const int playerId = static_cast<int>(GetPlayer().GetID());
    Reporting::Event::Send(0x884c48ceu, playerId);
}

// Linux XP2 RVA 0x2b12840
void GreatPeoplePoints::ChangePointsRefundPercent(int iChange) {
    m_iPointsRefundPercent += iChange;
    if (m_iPointsRefundPercent.get() > 100) m_iPointsRefundPercent = 100;
    if (m_iPointsRefundPercent.get() < 0) m_iPointsRefundPercent = 0;
}

// Linux XP2 RVA 0x2b11a80
void GreatPeoplePoints::Uninitialize() {
    m_axPointsTotal.edit().clear();
    m_axPointsEarnedThisTurn.edit().clear();
    m_axBonusPointsPerTurn.edit().clear();
    m_aiBonusPointsPerTurnPercent.edit().clear();
    m_aiPatronageDiscountPercent.edit().clear();
    m_axYieldModifierPerEarnedGreatPerson.edit().clear();
    m_aYieldChangePerEarnedGreatPersonClass.edit().clear();
    m_syncArchive.SetID(UINT32_MAX);
}

// Linux XP2 RVA 0x2b11850
void GreatPeoplePoints::Reset() {
    m_iFreeGreatPersonPoints = 0;
    m_iPointsRefundPercent = 0;
    m_bNoPatronageFaith = false;
    m_bNoPatronageGold = false;
    m_axPointsTotal.edit().clear();
    m_axBonusPointsPerTurn.edit().clear();
    m_aiBonusPointsPerTurnPercent.edit().clear();
    auto&& r_ = m_aiPatronageDiscountPercent.edit();
    r_.clear();
    m_axYieldModifierPerEarnedGreatPerson.edit().clear();

    const auto classes = Definitions::GetGreatPersonClassDefinitions().GetCount();
    m_axPointsTotal.edit().resize(classes, FixedPoint(0));
    m_axPointsEarnedThisTurn.edit().assign(classes, FixedPoint(0));
    m_axBonusPointsPerTurn.edit().resize(classes, FixedPoint(0));
    m_aiBonusPointsPerTurnPercent.edit().resize(classes, 0);
    const auto yields = Definitions::GetYieldDefinitions().GetCount();
    r_.resize(yields, 0);
    m_axYieldModifierPerEarnedGreatPerson.edit().resize(yields, FixedPoint(0));
    m_aYieldChangePerEarnedGreatPersonClass.edit().clear();
    m_aGreatPersonBoostList.edit().clear();
    m_aGreatPersonClassNoPoints.edit().clear();
}

// Linux XP2 RVA 0x2b11b20
void GreatPeoplePoints::DoTurn() {
    if (!CanEarnPoints()) return;
    for (const auto* row : Definitions::GetGreatPersonClassDefinitions()) {
        const auto type = GreatPersonClassTypes(row->GetCollectionIndex());
        const auto points = CalculatePointsPerTurn(type);
        m_axPointsEarnedThisTurn.edit()[static_cast<size_t>(type)] = points;
        if (FixedPoint(0) != points) ChangePointsTotal(type, points);
    }
}

} // namespace GameCore::Player

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Player {

int GreatPeoplePoints::CalculateYieldChangePerEarnedGreatPersonClassOnResource(
    GameCore::YieldTypes eYield, GameCore::ResourceTypes eResource) const {
    int iReturn = 0;
    if (Context::Globals::GetGame()) {
        const GameCore::Definition::GreatPersonClassCollection & greatPersonClasses = Definitions::GetGreatPersonClassDefinitions();
        for (const auto * it : greatPersonClasses) {
            const auto eGreatPersonClass = static_cast<GameCore::GreatPersonClassTypes>(it->GetCollectionIndex());
            const int iValuePerGreatPerson =
                GetYieldChangePerEarnedGreatPersonClassOnResource(eYield, eGreatPersonClass, eResource);
            if (iValuePerGreatPerson > 0) {
                iReturn += iValuePerGreatPerson * Game::GreatPeople::Get().CountPeopleReceivedByPlayer(
                    eGreatPersonClass, GetPlayer().GetID());
            }
        }
    }
    return iReturn;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2b13880
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::YieldChangePerEarnedGreatPersonClassOnResourceType & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2b138d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::GreatPersonEarnedBoost & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b125d0
GameCore::FixedPoint GreatPeoplePoints::GetBonusPointsPerTurn(GameCore::GreatPersonClassTypes eClass) const {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(m_axBonusPointsPerTurn.get().size())) return GameCore::FixedPoint(0);
    return m_axBonusPointsPerTurn.get()[static_cast<uint>(index)];
}

// Linux XP2 RVA 0x2b126f0
int GreatPeoplePoints::GetBonusPointsPerTurnPercent(GameCore::GreatPersonClassTypes eClass) const {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(m_axBonusPointsPerTurn.get().size())) return 0;
    return m_aiBonusPointsPerTurnPercent.get()[static_cast<uint>(index)] +
           Bonuses::Get(GetPlayer()).GetTotalBonus(GameCore::GovernmentBonusTypes::GOVERNMENTBONUS_GREAT_PEOPLE);
}

// Linux XP2 RVA 0x2b12ef0
void GreatPeoplePoints::ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(
    GameCore::YieldTypes eYield, GameCore::GreatPersonClassTypes eClass, GameCore::ResourceTypes eResource, int iChange) {
    if (iChange < 0) {
        YieldChangePerEarnedGreatPersonClassOnResourceTypeArray kYields;
        bool bRemoved = false;
        for (const auto & kYieldChangePerEarned : m_aYieldChangePerEarnedGreatPersonClass.get()) {
            // XP2 keeps only the prefix before the first matching adjustment.
            if (bRemoved) continue;
            if (kYieldChangePerEarned.m_eYield == eYield &&
                kYieldChangePerEarned.m_eGreatPersonClass == eClass &&
                kYieldChangePerEarned.m_eResource == eResource &&
                static_cast<unsigned>(kYieldChangePerEarned.m_iAmount) == 0u - static_cast<unsigned>(iChange)) {
                bRemoved = true;
            } else {
                kYields.push_back(kYieldChangePerEarned);
            }
        }
        m_aYieldChangePerEarnedGreatPersonClass.edit() = kYields;
    } else if (eYield != static_cast<GameCore::YieldTypes>(-1) &&
               eClass != static_cast<GameCore::GreatPersonClassTypes>(-1) &&
               eResource != static_cast<GameCore::ResourceTypes>(-1)) {
        YieldChangePerEarnedGreatPersonClassOnResourceType kModifier;
        kModifier.m_eYield = eYield;
        kModifier.m_eGreatPersonClass = eClass;
        kModifier.m_eResource = eResource;
        kModifier.m_iAmount = iChange;
        m_aYieldChangePerEarnedGreatPersonClass.edit().push_back(kModifier);
    }
}

// Linux XP2 RVA 0x2b13060
int GreatPeoplePoints::GetYieldChangePerEarnedGreatPersonClassOnResource(
    GameCore::YieldTypes eYield, GameCore::GreatPersonClassTypes eClass, GameCore::ResourceTypes eResource) const {
    int iReturnValue = 0;
    for (const auto & kYieldChangePerEarned : m_aYieldChangePerEarnedGreatPersonClass.get())
        if (kYieldChangePerEarned.m_eYield == eYield && kYieldChangePerEarned.m_eGreatPersonClass == eClass &&
            kYieldChangePerEarned.m_eResource == eResource)
            iReturnValue += kYieldChangePerEarned.m_iAmount;
    return iReturnValue;
}

// Linux XP2 RVA 0x2b131b0
void GreatPeoplePoints::OnProjectAdvanced(GameCore::ProjectTypes eProject, GameCore::IDType cityID) {
    const GameCore::Definition::Project * const pProjectInfo = Definitions::GetProjectDefinitions().At(static_cast<uint>(eProject));
    if (!pProjectInfo) return;
    const GameCore::Definition::Project_GreatPersonPointReferenceCollection & kPointInfos =
        pProjectInfo->GetGreatPersonPointsReference();
    const GameCore::City::Instance * pCity = GetPlayer().GetCities().Find(cityID);
    const GameCore::Definition::District * pDistrictRef = pProjectInfo->GetPrereqDistrictReference();
    int pointsMultiplierFromBuildings = 100;
    if (pCity && pDistrictRef) {
        const GameCore::District::Instance * pDistrict = pCity->GetDistricts().GetDistrict(
            static_cast<GameCore::DistrictTypes>(pDistrictRef->GetCollectionIndex()), true);
        if (pDistrict && pDistrict->GetPlot() && !pDistrict->IsPillaged() && pDistrict->IsComplete()) {
            const int iNumBuildings = pCity->GetBuildings().GetNumBuildingsAtLocation(pDistrict->GetPlot()->GetIndex());
            pointsMultiplierFromBuildings += iNumBuildings * static_cast<int>(GetPlayer().GetDynamicProperties().GetVariant(0x27be6039));
        }
    }
    for (const GameCore::Definition::Project_GreatPersonPoint * const & pPointInfo : kPointInfos) {
        if (!pPointInfo) continue;
        const GameCore::Definition::GreatPersonClass * const pClassReference = pPointInfo->GetGreatPersonClassReference();
        if (!pClassReference) continue;
        const auto eClass = static_cast<GameCore::GreatPersonClassTypes>(pClassReference->GetCollectionIndex());
        int iPoints = IsGreatPersonClassNoPoints(eClass) ? 0 : pPointInfo->GetPoints();
        iPoints = iPoints * pointsMultiplierFromBuildings / 100;
        const GameCore::CostProgressionModels eModel = GameCore::Definition::Utility::NameToCostProgressionModel(
            static_cast<int>(pPointInfo->GetPointProgressionModelHash()));
        if (eModel == GameCore::CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS) {
            const int iParam1 = pPointInfo->GetPointProgressionParam1();
            const int iTechProgress = GetPlayer().GetTechs().GetPercentCompleteAllTechs();
            const int iCivicProgress = GetPlayer().GetCulture().GetPercentCompleteAllCivics();
            const int iData1 = iTechProgress > iCivicProgress ? GetPlayer().GetTechs().GetPercentCompleteAllTechs()
                                                               : GetPlayer().GetCulture().GetPercentCompleteAllCivics();
            iPoints = Rules::Economic::Get().ComputeCostEscalation(eModel, iPoints, iParam1, iData1, m_pPlayer.edit());
        }
        const GameCore::FixedPoint xPoints(iPoints);
        m_axPointsEarnedThisTurn.edit()[static_cast<size_t>(eClass)] += xPoints;
        ChangePointsTotal(eClass, GameCore::FixedPoint(iPoints));
    }
}

// Linux XP2 RVA 0x2b13610
GreatPersonEarnedBoostList GreatPeoplePoints::GetGreatPersonEarnedBoosts(GameCore::GreatPersonClassTypes eGPClass) const {
    GreatPersonEarnedBoostList aReturnList;
    const auto & boosts = m_aGreatPersonBoostList.get();
    GreatPersonEarnedBoostList::const_iterator it = boosts.begin();
    for (; it != boosts.end(); ++it)
        if (it->m_eGreatPersonClass == eGPClass) aReturnList.push_back(*it);
    return aReturnList;
}

} // namespace GameCore::Player
