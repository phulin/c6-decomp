#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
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
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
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
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.parts/StartPositioner.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Reconstruction/src/GameCore/Player/GrantRemoval.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/BarbarianKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.parts/Blackboard.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Manager.parts/Manager.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Discussion.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/Resolution.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include "Reconstruction/src/GameCore/Definition/AgendaAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.parts/Continent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderCivilizations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectSpaceRace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectTypeHash.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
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
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/Repository.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Volcano.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/VisibilityUpdates.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/InstanceDistrictValue.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_CulturalIdentity.parts/CulturalIdentity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/IncursionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/ManagerAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.parts/PlayerNotifications.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.parts/Value.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_Repository.parts/GameSummaryRepository.inl"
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
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.parts/DynamicModifierArchive.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/AiTarget.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/ArmyKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/BarbarianKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.parts/DataEntry.auto.inl"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/BeliefAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/BeliefAnalysisJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityBuild.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityEvaluationJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CityPlanner.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotReservationInfo.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/EspionageCityAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/ExplorationInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.parts/GovernorAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.parts/GovernorAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.parts/GovernorPromotionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/GreatWorkCollectionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorSize.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandAiRecruiter.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AllowedMove.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/src/GameCore/InvalidID.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_PlunderTradeRoute.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Promote.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_ActivateGreatPerson.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Formation.h"
#include "Civ6/Src/GameCore/Shared/XP1/UnitCommands/Unit_Commands_SpreadDissent.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_DesignatePark.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_EvangelizeBelief.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundReligion.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_BuildImprovement.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundCity.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MoveTo.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ReligiousHeal.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RemoveHeresy.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RestRepair.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpreadReligion.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_TourismBomb.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Tourism.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SkipTurn.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/MilitaryDefense.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.parts/Move.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.parts/MoveList.auto.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.parts/Agenda.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.parts/Continent.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/Leader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MinorCivBonus.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.parts/ScoringLineItem.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.parts/TurnPhase.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/PlayerAllowances.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/CivicNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Storm.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelations.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/PlayerIndustry.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/ResourceMonopolySummary.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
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
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/InternedString.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Eruption.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Ice.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/CircumCircleFuncPtr.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/ContinentMarking.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/RegionCell.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/IRiverDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_CulturalIdentity.parts/CulturalIdentity.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.parts/Eras.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Formations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/GreatPeoplePoints.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.parts/HeroClaimData.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.parts/Heroes.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InitializationParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/MessageData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/MissionHistoryRecord.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/NotificationID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PlayerDiploInitParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Quests.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_TurnManager.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/YieldChangePerEarnedGreatPersonClassOnResourceType.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_ConfigurationEvent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.inl"
#include "Civ6/Src/GameCore/Shared/Scripting_Manager.h"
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
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.parts/ArgumentDefinition.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentFunction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.parts/IRequirementFactory.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.parts/DynamicModifierComparator.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.parts/TypeInfoArgument.auto.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Scoring.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/AdditionalPillaging.auto.inl"

// Linux XP2 RVA 0x2b2c810
void GameCore::Player::StartingValues::SetLocation(GameCore::Player::Instance & kParent,
                                                    const GameCore::PlotCoord & kLocation) {
    const auto startingPosition = GameCore::Context::Globals::GetConfiguration()
                                      ->GetPlayerConfiguration(static_cast<uint>(kParent.GetID()))
                                      .GetStartingPosition();
    if (startingPosition != kLocation) {
        auto & map = GameCore::Map::EditInstance();
        if (kLocation.IsValid()) {
            map.GetStartPositioner().SetStartPosition(map.GetPlotIndex(kLocation), kParent.GetID());
        } else if (startingPosition.IsValid()) {
            map.GetStartPositioner().ClearStartPosition(map.GetPlotIndex(startingPosition));
        }
    }
    m_kLocation = kLocation;
}

// The shared GameEffects unit instantiates this signal destructor (0x241b350).

namespace GameCore { extern YieldTypes YIELD_CULTURE, YIELD_GOLD, YIELD_SCIENCE, YIELD_FAITH; }
namespace GameCore::Configuration::Player { extern Data::VariantKey Key_IsAlive; }

namespace GameCore::Player {

// Linux XP2 RVA 0x2b31ef0
const GameCore::Map::Player::Visibility::Instance & Instance::GetVisibility() const {
    return Context::Globals::GetPlayerVisibility(GetID());
}

// Linux XP2 RVA 0x2b31f00
GameCore::Map::Player::Visibility::Instance & Instance::EditVisibility() {
    return Context::Globals::EditPlayerVisibility().EditVisibility(GetID());
}

// Linux XP2 RVA 0x2b32ae0
GameCore::AI::Espionage & Instance::GetEspionageAI() {
    return Context::Globals::GetGame()->GetGlobalAi().GetEspionageManager().GetEspionageAi(GetID());
}

// Linux XP2 RVA 0x2b32b20
const GameCore::AI::Espionage & Instance::GetEspionageAI() const {
    return Context::Globals::GetGame()->GetGlobalAi().GetEspionageManager().GetEspionageAi(GetID());
}

} // namespace GameCore::Player

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Validation.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityAIManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.h"
#include "Civ6/Src/GameCore/XP2/Common/Lua/Lua_GameSignals.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Map_Generator.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.parts/Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Formations.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Goody_Hut.h"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Quests.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Scoring.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_TurnManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Reconstruction/inc/GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_ConfigurationEvent.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantKey.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Serializer.h"

#include "Civ6/Src/GameCore/Core/Common/Game_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include <algorithm>

#include "Civ6/Src/GameCore/XP2/Common/Player_Bonuses.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b30cd0
void Instance::InitializeAiSystems() {
    if (!GameCore::AI::GlobalAi::IsInstanced()) return;
    if (!GameCore::AI::GlobalAi::Get().IsInitialized()) return;

    m_pkAiControlManager->Initialize(this);
    m_pkUnitPlanningManager->Initialize(this);
    m_pkInfluenceMap->Initialize(this);
    m_pkCityAIManager->Initialize(this);
    m_pkCultureAi->Initialize(this);
    m_pkDiplomaticAi->Initialize(this);
    m_pkEconomicAI->Initialize(this);
    GameCore::AI::Governors::Edit(this).Initialize(this);
    m_pkGrandStrategicAI->Initialize(this);
    m_pkHomelandAI->Initialize(this);
    m_pkMilitaryAI->Initialize(this);
    m_pkResearchAI->Initialize(this);
    m_pkTacticalAI->Initialize(this);
    m_pkTargetingAI->Initialize(this);
    m_pkBehaviorMonitor->Initialize(this);
}

// Linux XP2 RVA 0x2b2c900
Instance::Instance(GameCore::PlayerTypes eID)
    : m_syncArchive(*this, AutoVariableString("Player"), AutoVariable::GetSyncManager()),
      m_id(AutoVariableString("m_id"), m_syncArchive, eID, false),
      m_iModifiedTiles(AutoVariableString("m_iModifiedTiles"), m_syncArchive),
      m_iScore(AutoVariableString("m_iScore"), m_syncArchive),
      m_iModifiedPillageDistrict(AutoVariableString("m_iModifiedPillageDistrict"), m_syncArchive, 0, false),
      m_iModifiedPillageImprovement(AutoVariableString("m_iModifiedPillageImprovement"), m_syncArchive, 0, false),
      m_iUnitModifiedDistrictPercent(AutoVariableString("m_iUnitModifiedDistrictPercent"), m_syncArchive, 0, false),
      m_iUnitModifiedProjectPercent(AutoVariableString("m_iUnitModifiedProjectPercent"), m_syncArchive, 0, false),
      m_iUnitModifiedWonderPercent(AutoVariableString("m_iUnitModifiedWonderPercent"), m_syncArchive, 0, false),
      m_iModifiedScoringScenario1(AutoVariableString("m_iModifiedScoringScenario1"), m_syncArchive, 0, false),
      m_iModifiedScoringScenario2(AutoVariableString("m_iModifiedScoringScenario2"), m_syncArchive, 0, false),
      m_iModifiedScoringScenario3(AutoVariableString("m_iModifiedScoringScenario3"), m_syncArchive, 0, false),
      m_iModifiedLevyTokens(AutoVariableString("m_iModifiedLevyTokens"), m_syncArchive, 0, false),
      m_iGoldenAgeAddTradeRoute(AutoVariableString("m_iGoldenAgeAddTradeRoute"), m_syncArchive, 0, false),
      m_iFoundForeignContinentCityAddTradeRoute(
          AutoVariableString("m_iFoundForeignContinentCityAddTradeRoute"), m_syncArchive, 0, false),
      m_iIgnoreStrategicResourceLevied(AutoVariableString("m_iIgnoreStrategicResourceLevied"), m_syncArchive, 0, false),
      m_iHealingFromDispersal(AutoVariableString("m_iHealingFromDispersal"), m_syncArchive, 0, false),
      m_bIsAlive(AutoVariableString("m_bIsAlive"), m_syncArchive),
      m_bWasEverAlive(AutoVariableString("m_bWasEverAlive"), m_syncArchive),
      m_bIsTurnActive(AutoVariableString("m_bIsTurnActive"), m_syncArchive),
      m_bDynamicTurnsSimultaneousMode(AutoVariableString("m_bDynamicTurnsSimultaneousMode"), m_syncArchive, true, false),
      m_bCircumnavigatedWorld(AutoVariableString("m_bCircumnavigatedWorld"), m_syncArchive, false, false),
      m_eHandicap(AutoVariableString("m_eHandicap"), m_syncArchive, GameCore::HandicapTypes(-1), false),
      m_eMoveCapitalDistrict(AutoVariableString("m_eMoveCapitalDistrict"), m_syncArchive, GameCore::DistrictTypes(-1), false),
      m_eMoveCapitalProject(AutoVariableString("m_eMoveCapitalProject"), m_syncArchive, GameCore::ProjectTypes(-1), false),
      m_abUnitsEncountered(AutoVariableString("m_abUnitsEncountered"), m_syncArchive),
      m_abRevealedFeatures(AutoVariableString("m_abRevealedFeatures"), m_syncArchive),
      m_abRevealedContinents(AutoVariableString("m_abRevealedContinents"), m_syncArchive),
      m_aAllowedImprovements(AutoVariableString("m_aAllowedImprovements"), m_syncArchive),
      m_goodyHutReplacements(AutoVariableString("m_goodyHutReplacements"), m_syncArchive),
      m_aRandomEventsAvoided(AutoVariableString("m_aRandomEventsAvoided"), m_syncArchive),
      m_aTerrainWorkImpassable(AutoVariableString("m_aTerrainWorkImpassable"), m_syncArchive),
      m_aRandomEventNoUnitDamage(AutoVariableString("m_aRandomEventNoUnitDamage"), m_syncArchive),
      m_aRandomEventModifiedDamageOpposingPlayer(
          AutoVariableString("m_aRandomEventModifiedDamageOpposingPlayer"), m_syncArchive),
      m_aPlayerAgendas(AutoVariableString("m_aPlayerAgendas"), m_syncArchive),
      m_aAgendaVisibilities(AutoVariableString("m_aAgendaVisibilities"), m_syncArchive),
      m_aFoundForeignContinentCityAddUnitClass(
          AutoVariableString("m_aFoundForeignContinentCityAddUnitClass"), m_syncArchive),
      m_aDistrictAddNavalUnit(AutoVariableString("m_aDistrictAddNavalUnit"), m_syncArchive),
      m_kProperties(AutoVariableString("m_kProperties"), m_syncArchive),
      m_viSpecialAllowedProjects(AutoVariableString("m_viSpecialAllowedProjects"), m_syncArchive),
      m_aChopBehaviors(AutoVariableString("m_aChopBehaviors"), m_syncArchive),
      m_aPillageAdditionals(AutoVariableString("m_aPillageAdditionals"), m_syncArchive),
      m_aCO2GenerationReductions(AutoVariableString("m_aCO2GenerationReductions"), m_syncArchive),
      m_bMilitaryCombatAdjacency(AutoVariableString("m_bMilitaryCombatAdjacency"), m_syncArchive, false, false),
      m_pkPlayerSignals(), m_eEndTurnBlockingType(), m_bIsScratch(false), m_bIsObserver(false),
      m_Initialized(false), m_bInUse(false), m_ModifierObject() {
    m_pkTrade = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 202, 51, 0) GameCore::Player::Trade();
    m_pkUnits = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 203, 51, 0) GameCore::Player::Units();
    m_pkCities = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 204, 51, 0) GameCore::Player::Cities(this);
    m_pkNameManager = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 205, 51, 0) GameCore::Player::NameManager(this);
    m_pkDiplomacy = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 206, 51, 0) GameCore::Player::Diplomacy();
    m_pkDistricts = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 207, 51, 0) GameCore::Player::Districts(this);
    m_pkCulture = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 208, 51, 0) GameCore::Player::Culture(this);
    m_pkEspionage = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 209, 51, 0) GameCore::Player::Espionage();
    m_pkResources = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 210, 51, 0) GameCore::Player::Resources(this);
    m_pkScoring = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 211, 51, 0) GameCore::Player::Scoring(this);
    m_pkStats = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 212, 51, 0) GameCore::Player::Stats(this);
    m_pkTechs = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 213, 51, 0) GameCore::Player::Techs(this);
    m_pkReligion = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 214, 51, 0) GameCore::Player::Religion(this);
    m_pkFormations = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 215, 51, 0) GameCore::Player::Formations(this);
    m_pkGoodyHut = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 216, 51, 0) GameCore::Player::Goody_Hut(this);
    m_pkEras = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 217, 51, 0) GameCore::Player::Eras(this);
    m_pkGreatPeoplePoints = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 218, 51, 0) GameCore::Player::GreatPeoplePoints();
    m_pkInfluence = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 219, 51, 0) GameCore::Player::Influence();
    m_pkQuests = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 220, 51, 0) GameCore::Player::Quests();
    m_pkWMDs = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 221, 51, 0) GameCore::Player::WMDs(this);
    m_pkImprovements = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 222, 51, 0) GameCore::Player::Improvements(this);
    m_pkHeroes = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 223, 51, 0) GameCore::Player::Heroes(this);
    m_pkCulturalIdentity = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 224, 51, 0) GameCore::Player::CulturalIdentity();
    m_pkTreasury = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 225, 51, 0) GameCore::Player::Treasury(this);
    m_pkTurnManager = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 226, 51, 0) GameCore::Player::TurnManager(this);
    m_pkEventManager = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 227, 51, 0) GameCore::Player::EventManager(this);
    m_pkCityAIManager = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 229, 51, 0) GameCore::AI::CityManager(this);
    m_pkCultureAi = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 230, 51, 0) GameCore::AI::CultureAi();
    m_pkDiplomaticAi = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 231, 51, 0) GameCore::AI::Diplomatic();
    m_pkEconomicAI = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 232, 51, 0) GameCore::AI::Economic();
    m_pkGrandStrategicAI = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 233, 51, 0) GameCore::AI::GrandStrategic();
    m_pkHomelandAI = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 234, 51, 0) GameCore::AI::Homeland();
    m_pkMilitaryAI = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 235, 51, 0) GameCore::AI::Military();
    m_pkResearchAI = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 236, 51, 0) GameCore::AI::Research();
    m_pkTacticalAI = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 237, 51, 0) GameCore::AI::Tactical();
    m_pkTargetingAI = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 238, 51, 0) GameCore::AI::Targets();
    m_pkUnitPlanningManager = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 239, 51, 0) GameCore::AI::Planning::Manager();
    m_pkBehaviorMonitor = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 240, 51, 0) GameCore::AI::BehaviorTree::Manager();
    m_pkAiControlManager = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 241, 51, 0) GameCore::AI::Control::Manager();
    m_pkInfluenceMap = new (Platform::GetMemBlockType(), C6_SRC_XP2_COMMON("Player_Instance.cpp"), 242, 51, 0) GameCore::AI::InfluenceMap();
}

// Linux XP2 RVA 0x2b2f450
void Instance::SetModifierObject(GameEffects::ModifierObjectReference object) const {
    const_cast<Instance*>(this)->m_ModifierObject = std::move(object);
}

// Linux XP2 RVA 0x2b2f4a0
// Linux XP2 RVA 0x2b2e9f0
Instance::~Instance() {
    SetModifierObject(nullptr);
    GameEffects::Instance* gameEffects = GameCore::Context::Globals::GetGame()->GetGameEffects();
    if (gameEffects) {
        GameEffects::Validation validation(*gameEffects);
        validation.Check_NoPlayerReferences(this);
    }

    delete m_pkTrade;
    delete m_pkUnits;
    delete m_pkCities;
    delete m_pkNameManager;
    delete m_pkDiplomacy;
    delete m_pkDistricts;
    delete m_pkCulture;
    delete m_pkEspionage;
    delete m_pkResources;
    delete m_pkScoring;
    delete m_pkStats;
    delete m_pkTechs;
    delete m_pkReligion;
    delete m_pkFormations;
    delete m_pkGoodyHut;
    delete m_pkEras;
    delete m_pkGreatPeoplePoints;
    delete m_pkInfluence;
    delete m_pkQuests;
    delete m_pkWMDs;
    delete m_pkImprovements;
    delete m_pkHeroes;
    delete m_pkCulturalIdentity;
    delete m_pkTreasury;
    delete m_pkTurnManager;
    delete m_pkEventManager;
    delete m_pkCityAIManager;
    delete m_pkCultureAi;
    delete m_pkDiplomaticAi;
    delete m_pkEconomicAI;
    delete m_pkGrandStrategicAI;
    delete m_pkHomelandAI;
    delete m_pkMilitaryAI;
    delete m_pkResearchAI;
    delete m_pkTacticalAI;
    delete m_pkTargetingAI;
    delete m_pkUnitPlanningManager;
    delete m_pkBehaviorMonitor;
    delete m_pkAiControlManager;
    delete m_pkInfluenceMap;
}

// Linux XP2 RVA 0x2b2f4c0
bool Instance::Initialize(const GameCore::Player::InitializationParameters& kParams) {
    if (m_Initialized) return true;
    m_bInUse = true;
    CopyAssignment(m_id, kParams.m_ePlayer);
    const auto& handicap = kParams.m_eHandicap;
    CopyAssignment(m_eHandicap, handicap);
    m_bIsScratch = kParams.m_bIsScratch;
    m_bIsObserver = kParams.m_bIsObserver;
    if (!m_bIsScratch && !m_bIsObserver) {
        if (!kParams.m_bSerialization && !kParams.m_bIsCandidate) {
            InitializeAliveState(kParams.m_bAlive);
        }
        m_bWasEverAlive = true;
    }

    m_syncArchive.SetID(IsParticipant() && !IsScratch()
        ? GameCore::Player::ComponentID(m_id.get(), 0, GameCore::Player::ComponentID::PLAYER).GetBits()
        : 0xffffffffu);

    const auto unitCount = GameCore::Definitions::GetUnitDefinitions().GetCount();
    m_abUnitsEncountered.edit().clear();
    m_abUnitsEncountered.edit().resize(unitCount, false);
    const auto featureCount = GameCore::Definitions::GetFeatureDefinitions().GetCount();
    m_abRevealedFeatures.edit().clear();
    m_abRevealedFeatures.edit().resize(featureCount, false);
    const auto continentCount = GameCore::Definitions::GetContinentDefinitions().GetCount();
    m_abRevealedContinents.edit().clear();
    m_abRevealedContinents.edit().resize(continentCount, false);

    m_pkPlayerSignals.reset(new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Player_Instance.cpp"), 347, 51, 0)
        GameCore::Player::Signals);
    EditResources().Initialize(this);
    EditStats().Initialize(this);
    EditTechs().Initialize(this);
    EditTreasury().Initialize(this);
    EditEras().Initialize(this);
    EditTurnManager().Initialize(this);
    EditEvents().Initialize(this);
    GameCore::Player::Bonuses::Edit(this).Initialize(this);
    EditEspionage().Initialize(this);
    EditCulture().Initialize(this);
    GameCore::Player::PlayerDiploInitParameters diploParams;
    diploParams.m_bIsScratch = kParams.m_bIsScratch;
    diploParams.m_bSerialization = kParams.m_bSerialization;
    EditDiplomacy().Initialize(this, diploParams);
    EditReligion().Initialize(this, &GameCore::Game::Religion::Edit());
    EditDistricts().Initialize(this);
    EditCities().Initialize(this);
    EditNameManager().Initialize();
    EditUnits().Initialize(this);
    EditFormations().Initialize(this);
    EditGoodyHut().Initialize(this);
    EditTrade().Initialize(this);
    EditGreatPeoplePoints().Initialize(this);
    EditInfluence().Initialize(this);
    EditQuests().Initialize(this);
    EditWMDs().Initialize(this);
    EditHeroes().Initialize(this);
    if (!kParams.m_bIsScratch) {
        EditImprovements().Initialize(this);
        GameCore::Player::Governors::Edit(this).Initialize(this);
        EditCulturalIdentity().Initialize(this);
        GameCore::Player::Congress::Edit(this).Initialize(this);
    }

    const auto terrainCount = GameCore::Definitions::GetTerrainDefinitions().GetCount();
    m_aTerrainWorkImpassable.edit().clear();
    m_aTerrainWorkImpassable.edit().resize(terrainCount, 0);
    const auto randomEventCount = GameCore::Definitions::GetRandomEventDefinitions().GetCount();
    m_aRandomEventNoUnitDamage.edit().clear();
    m_aRandomEventNoUnitDamage.edit().resize(randomEventCount, 0);
    m_aRandomEventModifiedDamageOpposingPlayer.edit().clear();
    m_aRandomEventModifiedDamageOpposingPlayer.edit().resize(randomEventCount, 0);
    m_aPlayerAgendas.edit().assign(
        GameCore::Context::Globals::GetParameters()->AGENDAS_MAJOR_CIV_RANDOM_AGENDAS() +
            GameCore::Context::Globals::GetParameters()->AGENDAS_MAJOR_CIV_HISTORICAL_AGENDAS(),
        GameCore::AgendaTypes(-1));
    m_aAgendaVisibilities.edit().assign(
        GameCore::Context::Globals::GetParameters()->AGENDAS_MAJOR_CIV_RANDOM_AGENDAS() +
            GameCore::Context::Globals::GetParameters()->AGENDAS_MAJOR_CIV_HISTORICAL_AGENDAS(),
        GameCore::DiplomaticVisibilityTypes(-1));
    m_viSpecialAllowedProjects.edit().Reset(0);
    m_aChopBehaviors.edit().clear();
    m_aPillageAdditionals.edit().clear();
    m_aCO2GenerationReductions.edit().clear();
    m_aCO2GenerationReductions.edit().resize(4, 0);
    m_goodyHutReplacements.edit().Initialize(GameCore::ImprovementTypes(-1));

    m_kCityDestroyedHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnCityDestroyed.Subscribe(
        GameCore::Message::Slot(this, &Instance::OnCityDestroyed));
    m_kCityLiberatedHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnCityLiberated.Subscribe(
        GameCore::Message::Slot(this, &Instance::OnCityLiberated));
    m_kCityLoyaltyChangedHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnCityLoyaltyChanged.Subscribe(
        GameCore::Message::Slot(this, &Instance::OnCityLiberated));
    m_kPlayerDefeatedHandle = GameCore::Context::Globals::GetGame()->GetSignals().PlayerDefeated.Subscribe(
        GameCore::Message::Slot(this, &Instance::OnPlayerDefeated));
    m_kPlayerLevyMilitaryHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerLevyMilitary.Subscribe(
        GameCore::Message::Slot(this, &Instance::OnPlayerLevyMilitary));
    m_kPlayerGoldenAgeChangedHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerGoldenAgeChanged.Subscribe(
        GameCore::Message::Slot(this, &Instance::OnPlayerGoldenAgeChanged));
    m_kCityFoundedNewContinentHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnCityFoundedNewContinent.Subscribe(
        GameCore::Message::Slot(this, &Instance::OnCityFoundedNewContinent));
    m_kDistrictConstructedHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnDistrictConstructed.Subscribe(
        GameCore::Message::Slot(this, &Instance::OnDistrictConstructed));
    m_kGreatPersonCreatedHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnGreatPersonCreated.Subscribe(
        GameCore::Message::Slot(this, &Instance::OnGreatPersonCreated));
    m_kStartingValues.Initialize();
    m_Initialized = true;
    return true;
}

// Linux XP2 RVA 0x2b30080
void Instance::InitializeAliveState(bool bIsAlive) {
    CopyAssignment(m_bIsAlive, bIsAlive);
    GameCore::Context::Globals::EditConfiguration()->EditPlayerConfiguration(static_cast<uint>(m_id.get())).SetAlive(bIsAlive);
    const uint aliveKey = GameCore::Configuration::Player::Key_IsAlive;
    GameCore::Reporting::ConfigurationEvent::Send(
        GameCore::Reporting::ConfigurationEvent::Type(0x6d134254u, aliveKey), m_id.get(),
        GameCore::Context::Globals::EditContext()->EditConfiguration().EditRootValues());
}

// Linux XP2 RVA 0x2b30110
void Instance::OnCityDestroyed(const GameCore::City::Instance* city) {
    GameCore::Rules::Players::Get().CityDestroyed(this, city);
}

// Linux XP2 RVA 0x2b30140
void Instance::OnCityLiberated(GameCore::PlayerTypes liberator, const GameCore::City::Instance* city) {
    (void)liberator;
    GameCore::Rules::Players::Get().CityLiberated(this, city, 0xd2022433);
}

// Linux XP2 RVA 0x2b30170
void Instance::OnPlayerDefeated(GameCore::PlayerTypes player, GameCore::DefeatTypes defeatType) {
    GameCore::Rules::Players::Get().PlayerDefeated(this, player, defeatType);
}

// Linux XP2 RVA 0x2b301a0
void Instance::OnPlayerLevyMilitary(GameCore::PlayerTypes player1, GameCore::PlayerTypes player2) {
    if (m_iModifiedLevyTokens.get() > 0 && player1 == m_id.get()) {
        for (int i = 0; i < m_iModifiedLevyTokens.get(); ++i) {
            m_pkInfluence->GiveFreeTokenToPlayer(player2);
        }
    }
}

// Linux XP2 RVA 0x2b301f0
void Instance::OnPlayerGoldenAgeChanged(GameCore::PlayerTypes player, bool bStarted) {
    if (m_iGoldenAgeAddTradeRoute.get() > 0 && bStarted && player == m_id.get()) {
        m_pkTrade->ChangeOutgoingRouteCapacity(m_iGoldenAgeAddTradeRoute.get());
    }
}

// Linux XP2 RVA 0x2b30220
void Instance::OnCityFoundedNewContinent(GameCore::City::Instance* city,
                                         GameCore::ContinentTypes eContinentType) {
    if (!city || GetCapitalContinent() == eContinentType || city->GetOwner() != m_id.get()) return;
    if (m_iFoundForeignContinentCityAddTradeRoute.get() > 0) {
        m_pkTrade->ChangeOutgoingRouteCapacity(m_iFoundForeignContinentCityAddTradeRoute.get());
    }
    const int size = static_cast<int>(GetFoundForeignContinentCityAddUnitClasses().size());
    if (size > 0) {
        auto aClasses = GetFoundForeignContinentCityAddUnitClasses();
        for (int i = 0; i < size; ++i) {
            const auto& stats = GetStats();
            const auto unitClass = aClasses[static_cast<unsigned>(i)];
            GameCore::UnitTypes eBestUnit = stats.GetBestUnitOfPromotionClass(unitClass);
            GameCore::Unit::Instance* pUnit = GameCore::City::Manager::CreateUnit(
                city, eBestUnit, city->GetLocation(), GameCore::MilitaryFormationTypes(0), false);
            static_cast<void>(pUnit);
        }
    }
}

// Linux XP2 RVA 0x2b30340
void Instance::OnDistrictConstructed(GameCore::District::Instance* district, bool bFirst) {
    if (!district || district->GetOwner() != m_id.get() || !bFirst) return;
    if (GetDistrictAddNavalUnitsArray().size() != 0) {
        if (!GetDistrictAddNavalUnits(district->GetType())) return;
        const auto unit = GetStats().GetBestUnitOfDomain(GameCore::DomainTypes(0));
        GameCore::City::Manager::CreateUnit(district->EditCity(), unit, district->GetLocation(),
                                            GameCore::MilitaryFormationTypes(0), false);
    }
}

// Linux XP2 RVA 0x2b30400
void Instance::OnGreatPersonCreated(GameCore::Unit::Instance* pUnit,
                                    GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int) {
    if (!pUnit || pUnit->GetOwner() != m_id.get()) return;
    auto& congress = GameCore::Player::Congress::Edit(GetID());
    if (congress.GetGreatPersonFavorModifier() <= 0) return;
    const int adjusted = GameCore::Rules::Economic::Get().AdjustForGameSpeed(
        congress.GetGreatPersonFavorModifier());
    congress.ChangeDiplomaticFavor(adjusted, static_cast<GameCore::FavorChangeReason>(8));
}

// Linux XP2 RVA 0x2b304e0
void Instance::SetAlive(bool bIsAlive) {
    const bool changed = m_bIsAlive != bIsAlive;
    InitializeAliveState(bIsAlive);
    GameCore::Player::Manager::GetInstance().InitializeLists();
    if (bIsAlive && changed) {
        GameCore::Player::Processor::SetPlayerRevived(*this);
        GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerRevived.Dispatch(this);
    }
    if (changed) {
        GameCore::Reporting::Event::Type eventType(0xa0a8f479u);
        GameCore::Reporting::Value player(0xf06a2af2u, static_cast<int>(GetID()));
        GameCore::Reporting::Value alive(0x15808e44u, m_bIsAlive.get());
        GameCore::Reporting::Event::Send(eventType, player, alive);
    }
}

// Linux XP2 RVA 0x2b305f0
void Instance::Uninitialize() {
    if (!m_Initialized) return;
    m_Initialized = false;
    m_kCityDestroyedHandle.Unsubscribe();
    m_kCityLiberatedHandle.Unsubscribe();
    m_kCityLoyaltyChangedHandle.Unsubscribe();
    m_kPlayerDefeatedHandle.Unsubscribe();
    m_kPlayerLevyMilitaryHandle.Unsubscribe();
    m_kPlayerGoldenAgeChangedHandle.Unsubscribe();
    m_kCityFoundedNewContinentHandle.Unsubscribe();
    m_kDistrictConstructedHandle.Unsubscribe();
    m_kGreatPersonCreatedHandle.Unsubscribe();
    m_syncArchive.SetID(0xffffffffu);
    SharedClears();
    m_pkBehaviorMonitor->Uninitialize();
    m_pkCultureAi->Uninitialize();
    m_pkDiplomaticAi->Uninitialize();
    m_pkEconomicAI->Uninitialize();
    GameCore::AI::Governors::Edit(this).Uninitialize();
    m_pkGrandStrategicAI->Uninitialize();
    m_pkHomelandAI->Uninitialize();
    m_pkMilitaryAI->Uninitialize();
    m_pkResearchAI->Uninitialize();
    m_pkHomelandAI->Uninitialize();
    m_pkTacticalAI->Uninitialize();
    m_pkTargetingAI->Uninitialize();
    m_pkUnitPlanningManager->Uninitialize();
    m_pkInfluenceMap->Uninitialize();
    m_pkAiControlManager->Uninitialize();
    m_pkCityAIManager->Uninitialize();
    m_abUnitsEncountered.edit().clear();
    m_abRevealedFeatures.edit().clear();
    m_abRevealedContinents.edit().clear();
    EditFormations().Uninitialize();
    EditCities().Uninitialize();
    EditNameManager().Uninitialize();
    EditDistricts().Uninitialize();
    EditUnits().Uninitialize();
    EditDiplomacy().Uninitialize();
    EditCulture().Uninitialize();
    EditReligion().Uninitialize();
    EditResources().Uninitialize();
    EditStats().Uninitialize();
    EditTechs().Uninitialize();
    EditTreasury().Uninitialize();
    EditEras().Uninitialize();
    EditTurnManager().Uninitialize();
    EditEvents().Uninitialize();
    EditGoodyHut().Uninitialize();
    EditTrade().Uninitialize();
    EditGreatPeoplePoints().Uninitialize();
    EditInfluence().Uninitialize();
    EditQuests().Uninitialize();
    EditWMDs().Uninitialize();
    EditHeroes().Uninitialize();
    EditImprovements().Uninitialize();
    GameCore::Player::Governors::Edit(this).Uninitialize();
    EditCulturalIdentity().Uninitialize();
    GameCore::Player::Bonuses::Edit(this).Uninitialize();
    EditEspionage().Uninitialize();
    EditEvents().Uninitialize();
    m_aAllowedImprovements.edit().clear();
    m_goodyHutReplacements.edit().Reset(GameCore::ImprovementTypes(-1));
    m_aRandomEventsAvoided.edit().clear();
    m_aFoundForeignContinentCityAddUnitClass.edit().clear();
    m_aDistrictAddNavalUnit.edit().clear();
    m_viSpecialAllowedProjects.edit().Reset(0);
    m_aChopBehaviors.edit().clear();
    m_aPillageAdditionals.edit().clear();
    m_aPlayerAgendas.edit().clear();
    m_aAgendaVisibilities.edit().clear();
    m_pkPlayerSignals.reset();
    m_kStartingValues.Uninitialize();
}

// Linux XP2 RVA 0x2b30a70
void Instance::SharedClears() {
    m_bIsAlive = false;
    m_bWasEverAlive = false;
    m_bIsScratch = false;
    m_bIsObserver = false;
    m_iScore = 0;
    m_bIsTurnActive = false;
    m_bDynamicTurnsSimultaneousMode = true;
    m_bCircumnavigatedWorld = false;
    m_bMilitaryCombatAdjacency = false;
    m_eEndTurnBlockingType = GameCore::EndTurnBlockingTypes(0);
    m_eHandicap = GameCore::HandicapTypes(-1);
    m_eMoveCapitalDistrict = GameCore::DistrictTypes(-1);
    m_iModifiedTiles = 0;
    m_iModifiedPillageDistrict = 0;
    m_iModifiedPillageImprovement = 0;
    m_iUnitModifiedDistrictPercent = 0;
    m_iUnitModifiedProjectPercent = 0;
    m_iUnitModifiedWonderPercent = 0;
    m_iModifiedScoringScenario1 = 0;
    m_iModifiedScoringScenario2 = 0;
    m_iModifiedScoringScenario3 = 0;
    m_iModifiedLevyTokens = 0;
    m_iGoldenAgeAddTradeRoute = 0;
    m_iFoundForeignContinentCityAddTradeRoute = 0;
    m_iIgnoreStrategicResourceLevied = 0;
    m_iHealingFromDispersal = 0;
}

// Linux XP2 RVA 0x2b31610
GameCore::MinorCivBonusTypes Instance::GetMinorCivBonus() const {
    const GameCore::LeaderTypes leaderID = GetConfiguration().GetLeaderTypeID();
    if (leaderID == GameCore::LeaderTypes(-1)) return GameCore::MinorCivBonusTypes(-1);
    const auto* leader = GameCore::Definitions::GetLeaderDefinitions().Find(static_cast<unsigned>(leaderID));
    if (!leader) return GameCore::MinorCivBonusTypes(-1);
    const auto* xp2Leader = GameCore::Definitions::GetLeader_XP2Definitions().Find(leader->GetLeaderTypeHash());
    if (!xp2Leader) return GameCore::MinorCivBonusTypes(-1);
    const auto* bonus = GameCore::Definitions::GetMinorCivBonusDefinitions().Find(xp2Leader->GetMinorCivBonusType());
    return bonus ? static_cast<GameCore::MinorCivBonusTypes>(bonus->GetCollectionIndex())
                 : GameCore::MinorCivBonusTypes(-1);
}

// Linux XP2 RVA 0x2b31b00
void Instance::GrantYield(GameCore::YieldTypes eYield, GameCore::FixedPoint xAmount) {
    if (eYield == YIELD_CULTURE) EditCulture().ChangeCurrentCulturalProgress(xAmount);
    else if (eYield == YIELD_GOLD) EditTreasury().ChangeGoldBalance(xAmount);
    else if (eYield == YIELD_SCIENCE) EditTechs().ChangeCurrentResearchProgress(xAmount);
    else if (eYield == YIELD_FAITH) EditReligion().ChangeFaithBalance(xAmount);
}

// Linux XP2 RVA 0x2b31be0
GameCore::FixedPoint Instance::GetYieldRate(GameCore::YieldTypes eYield) const {
    const int index = GameCore::Definitions::GetYieldDefinitions().FindIndex(static_cast<unsigned>(eYield));
    if (index == static_cast<int>(YIELD_CULTURE)) return GetCulture().GetCultureYield();
    if (index == static_cast<int>(YIELD_GOLD)) return GetTreasury().GetGoldYield();
    if (index == static_cast<int>(YIELD_SCIENCE)) return GetTechs().GetScienceYield();
    if (index == static_cast<int>(YIELD_FAITH)) return GetReligion().GetFaithYield();
    return GameCore::FixedPoint(0);
}

// Linux XP2 RVA 0x2b32220
void Instance::AddChopFeatureBehavior(GameCore::FeatureTypes eFeature, bool bBan,
                                      GameCore::YieldTypes eYield, int iAmount) {
    GameCore::Player::ChopFeatureBehavior behavior;
    behavior.m_eFeatureType = eFeature;
    behavior.m_bBan = bBan;
    if (!bBan) {
        behavior.m_eYield = eYield;
        behavior.m_iAmount = iAmount;
    }
    m_aChopBehaviors.edit().push_back(behavior);
}

// Linux XP2 RVA 0x2b32e30
int Instance::GetCO2GenerationReduction(GameCore::ResourceUsageType eUsageType) const {
    int reduction = 0;
    if (static_cast<unsigned>(eUsageType) <= 3) {
        reduction = m_aCO2GenerationReductions.get()[static_cast<int>(eUsageType)];
    }
    return reduction;
}

} // namespace GameCore::Player

namespace GameCore { extern YieldTypes YIELD_CULTURE, YIELD_GOLD, YIELD_SCIENCE, YIELD_FAITH; }

namespace GameCore::Player {

// Linux XP2 RVA 0x2b30480
bool Instance::IsInitialized() const {
    return m_Initialized;
}

// Linux XP2 RVA 0x2b31f30
bool Instance::HasEncountered(GameCore::UnitTypes eUnit) const {
    return m_abUnitsEncountered.get()[static_cast<size_t>(eUnit)];
}

// Linux XP2 RVA 0x2b31f50
void Instance::SetHasEncountered(GameCore::UnitTypes eUnit, bool bNewValue) {
    m_abUnitsEncountered.edit()[static_cast<size_t>(eUnit)] = bNewValue;
}

// Linux XP2 RVA 0x2b31f80
void Instance::AddSpecialAllowedImprovement(GameCore::ImprovementTypes eImprovement) {
    m_aAllowedImprovements.edit().push_back(eImprovement);
}

// Linux XP2 RVA 0x2b30490
bool Instance::IsValid() const {
    return IsInitialized() && GetCivilizationType() != CivilizationTypes::NO_CIVILIZATION;
}

// Linux XP2 RVA 0x2b304c0
GameCore::CivilizationTypes Instance::GetCivilizationType() const {
    return Context::Globals::GetConfiguration()->GetPlayerConfiguration(static_cast<uint>(m_id.get())).GetCivilizationTypeID();
}

// Linux XP2 RVA 0x2b30ec0
void Instance::InitializeListeners() {
    auto *game = Context::Globals::EditGame();
    EditEvents().InitializeListeners(game);
}

// Linux XP2 RVA 0x2b31550
bool Instance::IsAI() const {
    return !Context::Globals::GetConfiguration()->GetPlayerConfiguration(static_cast<uint>(m_id.get())).IsHuman();
}

// Linux XP2 RVA 0x2b31590
bool Instance::IsBarbarian() const {
    return GetLevel() == CivilizationLevelTypes::CIVILIZATION_LEVEL_TRIBE;
}

// Linux XP2 RVA 0x2b315a0
GameCore::CivilizationLevelTypes Instance::GetLevel() const {
    return GetConfiguration().GetCivilizationLevelTypeID();
}

// Linux XP2 RVA 0x2b315b0
bool Instance::IsFreeCities() const {
    return GetLevel() == CivilizationLevelTypes::CIVILIZATION_LEVEL_FREE_CITIES;
}

// Linux XP2 RVA 0x2b315c0
bool Instance::IsMajor() const {
    return GetLevel() == CivilizationLevelTypes::CIVILIZATION_LEVEL_FULL_CIV;
}

// Linux XP2 RVA 0x2b31770
GameCore::EraTypes Instance::GetEra() const {
    return GetEras().GetEra();
}

// Linux XP2 RVA 0x2b31a00
GameCore::DiplomaticVisibilityTypes Instance::GetVisibilityForAgenda(GameCore::AgendaTypes agenda) const {
    const auto &agendas = m_aPlayerAgendas.get();
    for (uint i = 0; i < agendas.size(); ++i) {
        if (agendas.at(i) == agenda) return m_aAgendaVisibilities.get().at(i);
    }
    return DiplomaticVisibilityTypes::NO_VISIBILITY;
}

// Linux XP2 RVA 0x2b31a80
void Instance::UpdateInfluenceMap() {
    m_pkInfluenceMap->UpdateInfluenceMap();
}

// Linux XP2 RVA 0x2b31a90
const char * Instance::GetName() const {
    return Context::Globals::GetConfiguration()->GetPlayerConfiguration(static_cast<uint>(m_id.get())).GetPlayerName();
}

// Linux XP2 RVA 0x2b31ad0
const char * Instance::GetCivilizationAdjective() const {
    return Context::Globals::GetConfiguration()->GetPlayerConfiguration(static_cast<uint>(m_id.get())).GetCivilizationAdjective();
}

// Linux XP2 RVA 0x2b31d70
bool Instance::HasFoundAnyNewContinent() const {
    const auto &revealed = m_abRevealedContinents.get();
    unsigned count = 0;
    for (size_t i = 0; i < revealed.size(); ++i) count += revealed[i];
    return count > 1;
}

// Linux XP2 RVA 0x2b31dd0
bool Instance::HasFoundContinent(GameCore::ContinentTypes eContinentType) const {
    const int index = static_cast<int>(eContinentType);
    if (eContinentType != ContinentTypes::NO_CONTINENT &&
           static_cast<unsigned>(index) < m_abRevealedContinents.get().size()) return m_abRevealedContinents.get()[index];
    return false;
}

// Linux XP2 RVA 0x2b31e10
void Instance::SetHasFoundContinent(GameCore::ContinentTypes eContinentType, bool bRevealed) {
    const auto index = static_cast<unsigned>(eContinentType);
    if (eContinentType != ContinentTypes::NO_CONTINENT && index < m_abRevealedContinents.get().size())
        m_abRevealedContinents.edit()[index] = bRevealed;
}

// Linux XP2 RVA 0x2b31e60
bool Instance::GetRevealedFeature(GameCore::FeatureTypes eFeatureType) const {
    const int index = static_cast<int>(eFeatureType);
    if (eFeatureType != FeatureTypes::NO_FEATURE &&
           static_cast<unsigned>(index) < m_abRevealedFeatures.get().size()) return m_abRevealedFeatures.get()[index];
    return false;
}

// Linux XP2 RVA 0x2b31ea0
void Instance::SetRevealedFeature(GameCore::FeatureTypes eFeatureType, bool bRevealed) {
    const auto index = static_cast<unsigned>(eFeatureType);
    if (eFeatureType != FeatureTypes::NO_FEATURE && index < m_abRevealedFeatures.get().size())
        m_abRevealedFeatures.edit()[index] = bRevealed;
}

// Linux XP2 RVA 0x2b32080
bool Instance::GetSpecialAllowedImprovement(GameCore::ImprovementTypes eImprovement) const {
    for (auto it = m_aAllowedImprovements.get().begin(); it != m_aAllowedImprovements.get().end(); ++it) {
        if (*it == eImprovement) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b320e0
void Instance::AddSpecialAllowedProject(GameCore::ProjectTypes eImprovement) {
    ++m_viSpecialAllowedProjects.edit()[static_cast<int>(Types::GetIndex(eImprovement))];
}

// Linux XP2 RVA 0x2b321f0
bool Instance::GetSpecialAllowedProject(GameCore::ProjectTypes eImprovement) const {
    return m_viSpecialAllowedProjects.get()[static_cast<int>(Types::GetIndex(eImprovement))] > 0;
}

// Linux XP2 RVA 0x2b32350
bool Instance::IsChopBanned(GameCore::FeatureTypes eFeature) const {
    for (const auto &entry : m_aChopBehaviors.get()) {
        if (entry.m_eFeatureType == eFeature && entry.m_bBan) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b323a0
int Instance::GetChopExtraYield(GameCore::FeatureTypes eFeature, GameCore::YieldTypes eYield) const {
    for (const auto &entry : m_aChopBehaviors.get()) {
        if (entry.m_eFeatureType == eFeature && entry.m_eYield == eYield) return entry.m_iAmount;
    }
    return 0;
}

// Linux XP2 RVA 0x2b32410
bool Instance::GetAvoidedRandomEvents(GameCore::RandomEventTypes eEvent) const {
    const auto &values = m_aRandomEventsAvoided.get();
    const int count = static_cast<int>(values.size());
    for (int i = 0; i < count; ++i) {
        if (values[i] != eEvent) continue;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b32470
void Instance::RemoveAvoidedRandomEvents(GameCore::RandomEventTypes eEventRemove) {
    const auto &values = m_aRandomEventsAvoided.get();
    const int count = static_cast<int>(values.size());
    for (int i = 0; i < count; ++i) {
        if (values[i] != eEventRemove) continue;
        // XP2 removes the last element after finding a match.
        m_aRandomEventsAvoided.edit().pop_back();
        return;
    }
}

// Linux XP2 RVA 0x2b324e0
void Instance::SetAvoidedRandomEvents(GameCore::RandomEventTypes eEvent) {
    if (eEvent != RandomEventTypes::NO_RANDOM_EVENT) m_aRandomEventsAvoided.edit().push_back(eEvent);
}

// Linux XP2 RVA 0x2b32510
void Instance::ChangeRandomEventNoUnitDamage(int iDelta, GameCore::RandomEventTypes eRandomEvent) {
    if (eRandomEvent == RandomEventTypes::NO_RANDOM_EVENT) return;
    const int index = static_cast<int>(Types::GetIndex(eRandomEvent));
    if (static_cast<unsigned>(index) < m_aRandomEventNoUnitDamage.get().size())
        m_aRandomEventNoUnitDamage.edit()[index] += iDelta;
}

// Linux XP2 RVA 0x2b32560
bool Instance::GetRandomEventNoUnitDamage(GameCore::RandomEventTypes eRandomEvent) const {
    if (eRandomEvent == RandomEventTypes::NO_RANDOM_EVENT) return false;
    const int index = static_cast<int>(Types::GetIndex(eRandomEvent));
    return static_cast<unsigned>(index) < m_aRandomEventNoUnitDamage.get().size() &&
           m_aRandomEventNoUnitDamage.get()[index] > 0;
}

// Linux XP2 RVA 0x2b325b0
void Instance::ChangeRandomEventModifiedDamageOpposingPlayer(int iDelta, GameCore::RandomEventTypes eRandomEvent) {
    if (eRandomEvent == RandomEventTypes::NO_RANDOM_EVENT) return;
    const int index = static_cast<int>(Types::GetIndex(eRandomEvent));
    if (static_cast<unsigned>(index) < m_aRandomEventModifiedDamageOpposingPlayer.get().size())
        m_aRandomEventModifiedDamageOpposingPlayer.edit()[index] += iDelta;
}

// Linux XP2 RVA 0x2b32600
int Instance::GetRandomEventModifiedDamageOpposingPlayer(GameCore::RandomEventTypes eRandomEvent) const {
    if (eRandomEvent == RandomEventTypes::NO_RANDOM_EVENT) return 0;
    const int index = static_cast<int>(Types::GetIndex(eRandomEvent));
    if (static_cast<unsigned>(index) >= m_aRandomEventModifiedDamageOpposingPlayer.get().size()) return 0;
    return m_aRandomEventModifiedDamageOpposingPlayer.get()[index];
}

// Linux XP2 RVA 0x2b32640
void Instance::RemoveFoundForeignContinentCityAddUnitClasses(GameCore::UnitPromotionClassTypes eUnitClass) {
    const auto &values = m_aFoundForeignContinentCityAddUnitClass.get();
    const int count = static_cast<int>(values.size());
    for (int i = 0; i < count; ++i) {
        if (values[i] != eUnitClass) continue;
        // XP2 removes the last element after finding a match.
        m_aFoundForeignContinentCityAddUnitClass.edit().pop_back();
        return;
    }
}

// Linux XP2 RVA 0x2b326b0
void Instance::RemoveDistrictAddNavalUnits(GameCore::DistrictTypes eDistrict) {
    const auto &values = m_aDistrictAddNavalUnit.get();
    const int count = static_cast<int>(values.size());
    for (int i = 0; i < count; ++i) {
        if (eDistrict != values[i]) continue;
        // XP2 removes the last element after finding a match.
        m_aDistrictAddNavalUnit.edit().pop_back();
        return;
    }
}

// Linux XP2 RVA 0x2b32720
void Instance::AddAdditionalPillaging(GameCore::PlunderTypes ePlunder, GameCore::ImprovementTypes eImprovement, GameCore::DistrictTypes eDistrict, int iAmount) {
    if (ePlunder == PlunderTypes::NO_PLUNDER) return;
    if (eImprovement == ImprovementTypes::NO_IMPROVEMENT && eDistrict == DistrictTypes::NO_DISTRICT) return;
    if (iAmount <= 0) return;
    const AdditionalPillaging extra{ePlunder, eImprovement, eDistrict, iAmount};
    m_aPillageAdditionals.edit().push_back(extra);
}

// Linux XP2 RVA 0x2b32b60
GameCore::AI::Religious & Instance::GetReligiousAI() {
    return Context::Globals::GetGame()->GetGlobalAi().GetReligiousManager().GetReligiousAi(GetID());
}

// Linux XP2 RVA 0x2b32ba0
const GameCore::AI::Religious & Instance::GetReligiousAI() const {
    return Context::Globals::GetGame()->GetGlobalAi().GetReligiousManager().GetReligiousAi(GetID());
}

// Linux XP2 RVA 0x2b32de0
GameEffects::ModifierObjectReference Instance::GetModifierObject() const {
    return m_ModifierObject;
}

// Linux XP2 RVA 0x2b32e10
int Instance::GetFavor() const {
    return Congress::Get(GetID()).GetDiplomaticFavor();
}

// Linux XP2 RVA 0x2b32e50
void Instance::ChangeCO2GenerationReduction(GameCore::ResourceUsageType eUsageType, int iDiscount) {
    const int index = static_cast<int>(eUsageType);
    if (index >= 0 && index < static_cast<int>(static_cast<unsigned>(ResourceUsageType::NUM_RESOURCE_USAGE_TYPES)))
        m_aCO2GenerationReductions.edit()[index] += iDiscount;
}

// Linux XP2 RVA 0x2b31280
ContinentTypes Instance::GetCapitalContinent() const {
    return GetCities().GetHomeContinent();
}

// Linux XP2 RVA 0x2b31530
bool Instance::IsHuman() const {
    return Context::Globals::GetConfiguration()->GetPlayerConfiguration(static_cast<uint>(m_id.get())).IsHuman();
}

// Linux XP2 RVA 0x2b31580
PlayerControlTypes Instance::GetControlType() const {
    return IsHuman() ? PlayerControlTypes::HUMAN_CONTROL : PlayerControlTypes::AI_CONTROL;
}

// Linux XP2 RVA 0x2b315d0
bool Instance::IsMinor() const {
    return GetLevel() == CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE;
}

// Linux XP2 RVA 0x2b315e0
const Configuration::Player::Instance & Instance::GetConfiguration() const {
    return Context::Globals::GetConfiguration()->GetPlayerConfiguration(static_cast<uint>(GetID()));
}

// Linux XP2 RVA 0x2b316e0
bool Instance::IsTurnActiveComplete() const {
    if (IsTurnActive()) return !Processor::NeedsTurnActivateUpdate(*this);
    return false;
}

// Linux XP2 RVA 0x2b31760
int Instance::GetScore() const {
    return GetScoring().GetScore();
}

// Linux XP2 RVA 0x2b31af0
TeamTypes Instance::GetTeam() const {
    return GetConfiguration().GetTeam();
}

// Linux XP2 RVA 0x2b31fa0
void Instance::RemoveSpecialAllowedImprovement(ImprovementTypes eImprovement) {
    ::Types::Vector<ImprovementTypes, ::Types::LinearAlloc::Default<1, 0>> kept;
    bool removed = false;
    for (auto it = m_aAllowedImprovements.get().begin(); it != m_aAllowedImprovements.get().end(); ++it) {
        const auto entry = *it;
        if (entry == eImprovement && !removed) removed = true;
        else kept.push_back(entry);
    }
    m_aAllowedImprovements.edit() = kept;
}

// Linux XP2 RVA 0x2b32980
::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > Instance::GetAdditionalPillagingAmountImprovement(ImprovementTypes eImprovement, PlunderTypes ePlunderType) const {
    const int count = static_cast<int>(m_aPillageAdditionals.get().size());
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> result;
    for (int i = 0; i < count; ++i) {
        if (m_aPillageAdditionals.get().at(i).m_eImprovementType == eImprovement && ePlunderType == m_aPillageAdditionals.get().at(i).m_ePlunderType) {
            result.push_back(m_aPillageAdditionals.get().at(i).m_iAmount);
        }
    }
    return result;
}

// Linux XP2 RVA 0x2b32a30
::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > Instance::GetAdditionalPillagingAmountDistrict(DistrictTypes eDistrict, PlunderTypes ePlunderType) const {
    const int count = static_cast<int>(m_aPillageAdditionals.get().size());
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> result;
    for (int i = 0; i < count; ++i) {
        if (m_aPillageAdditionals.get().at(i).m_eDistrictType == eDistrict && ePlunderType == m_aPillageAdditionals.get().at(i).m_ePlunderType) {
            result.push_back(m_aPillageAdditionals.get().at(i).m_iAmount);
        }
    }
    return result;
}

// Linux XP2 RVA 0x2b316a0
bool Instance::IsSimultaneousTurns() const {
    if (!IsHuman()) return false;
    const auto mode = Phase::Processor::GetPhaseTurnMode();
    return mode == TurnModeTypes::TURNMODE_DYNAMIC ? m_bDynamicTurnsSimultaneousMode.get()
                                                : mode == TurnModeTypes::TURNMODE_SIMULTANEOUS;
}

// Linux XP2 RVA 0x2b31700
bool Instance::CanUnreadyTurn() const {
    return !IsTurnActive() && IsSimultaneousTurns() && !Processor::NeedsTurnActivate(*this) &&
           !Game::Processor::IsTurnProcessing();
}

// Linux XP2 RVA 0x2b31740
bool Instance::IsAtWarWith(PlayerTypes ePlayer) const {
    return GetDiplomacy().IsAtWarWith(ePlayer);
}

// Linux XP2 RVA 0x2b30ef0
bool Instance::Reset() {
    SharedClears();
    const auto units = Definitions::GetUnitDefinitions().GetCount();
    m_abUnitsEncountered.edit().clear();
    m_abUnitsEncountered.edit().resize(units, false);
    const auto features = Definitions::GetFeatureDefinitions().GetCount();
    m_abRevealedFeatures.edit().clear();
    m_abRevealedFeatures.edit().resize(features, false);
    const auto continents = Definitions::GetContinentDefinitions().GetCount();
    m_abRevealedContinents.edit().clear();
    m_abRevealedContinents.edit().resize(continents, false);

    EditFormations().Reset();
    EditCities().Reset();
    EditDistricts().Reset();
    EditUnits().Reset();
    PlayerDiploInitParameters params;
    params.m_bIsScratch = IsScratch();
    EditDiplomacy().Reset(params);
    EditCulture().Reset();
    EditReligion().Reset();
    Bonuses::Edit(this).Reset();
    EditEspionage().Reset();
    EditResources().Reset();
    EditStats().Reset();
    EditTechs().Reset();
    EditTreasury().Reset();
    EditEras().Reset();
    EditTurnManager().Reset();
    EditEvents().Reset();
    EditGoodyHut().Reset();
    EditTrade().Reset();
    EditGreatPeoplePoints().Reset();
    EditInfluence().Reset();
    EditQuests().Reset();
    EditWMDs().Reset();
    EditHeroes().Reset();
    EditImprovements().Reset();
    Governors::Edit(this).Reset();
    EditCulturalIdentity().Reset();
    m_pkBehaviorMonitor->Reset();

    m_aAllowedImprovements.edit().clear();
    m_goodyHutReplacements.edit().Reset(ImprovementTypes::NO_IMPROVEMENT);
    m_aRandomEventsAvoided.edit().clear();
    m_aFoundForeignContinentCityAddUnitClass.edit().clear();
    m_aDistrictAddNavalUnit.edit().clear();
    m_viSpecialAllowedProjects.edit().Reset();
    m_aChopBehaviors.edit().clear();
    const auto terrains = Definitions::GetTerrainDefinitions().GetCount();
    m_aTerrainWorkImpassable.edit().clear();
    m_aTerrainWorkImpassable.edit().resize(terrains, 0);
    return true;
}

// Linux XP2 RVA 0x2b31c90
void Instance::ChangeYieldRate(YieldTypes yield, int amount) {
    if (yield == YIELD_CULTURE) EditCulture().ChangeCultureRateChange(FixedPoint(amount));
    else if (yield == YIELD_GOLD) EditTreasury().ChangeGoldRateChange(FixedPoint(amount));
    else if (yield == YIELD_SCIENCE) EditTechs().ChangeScienceRateChange(FixedPoint(amount));
    else if (yield == YIELD_FAITH) EditReligion().ChangeFaithRateChange(FixedPoint(amount));
}

// Linux XP2 RVA 0x2b32110
void Instance::RemoveSpecialAllowedProject(ProjectTypes project) {
    auto& count = m_viSpecialAllowedProjects.edit()[static_cast<int>(Types::GetIndex(project))];
    count = static_cast<int>(static_cast<unsigned>(count) - 1u);
    if (m_viSpecialAllowedProjects.edit()[static_cast<int>(Types::GetIndex(project))]) return;
    for (auto& city : EditCities()) city.EditBuildQueue().RemoveProject(project);
}

// Linux XP2 RVA 0x2b32260
void Instance::RemoveChopFeatureBehavior(FeatureTypes feature, bool ban, YieldTypes yield) {
    Detail::RemoveChopFeatureBehavior(m_aChopBehaviors, feature, ban, yield);
}

// Linux XP2 RVA 0x2b32770
void Instance::RemoveAdditionalPillaging(PlunderTypes plunder, ImprovementTypes improvement,
                                         DistrictTypes district, int amount) {
    Detail::RemoveAdditionalPillaging(m_aPillageAdditionals, plunder, improvement, district, amount);
}

// Linux XP2 RVA 0x2b32be0
void Instance::InitializePostLoad() {
    EditTargets().InitializePostLoad();
    GetBehaviorTreeManager().InitializePostLoad();
    GetCultureAI().InitializePostLoad();
    GetDiplomaticAI().InitializePostLoad();
    GetEconomicAI().InitializePostLoad();
    GetGrandStrategicAI().InitializePostLoad();
    GetReligiousAI().InitializePostLoad();
    GetResearchAI().InitializePostLoad();
    GetAiControlManager().InitializePostLoad();

    for (auto& unit : EditUnits()) {
        if (!unit.IsDead() && unit.GetLocation().IsValid() && unit.GetSightPlots().size() == 0)
            Unit::Sight::Manager::PolulateSight(&unit, unit.GetLocation());
    }
    for (auto& city : EditCities()) {
        city.EditBuildings().InitializePostLoad();
        city.EditCitizens().InitializePostLoad();
    }
}

// Linux XP2 RVA 0x2b30de0
void Instance::InitializeAgenda(GameCore::AgendaTypes agenda) {
    if (!GameCore::AI::GlobalAi::IsInstanced()) return;
    if (!GameCore::AI::GlobalAi::Get().IsInitialized()) return;

    m_pkCityAIManager->AddPlayerAgenda(agenda);
    m_pkCultureAi->AddPlayerAgenda(agenda);
    m_pkDiplomaticAi->AddPlayerAgenda(agenda);
    m_pkEconomicAI->AddPlayerAgenda(agenda);
    m_pkGrandStrategicAI->AddPlayerAgenda(agenda);
    m_pkHomelandAI->AddPlayerAgenda(agenda);
    m_pkMilitaryAI->AddPlayerAgenda(agenda);
    m_pkResearchAI->AddPlayerAgenda(agenda);
    m_pkTacticalAI->AddPlayerAgenda(agenda);
    m_pkBehaviorMonitor->AddPlayerAgenda(agenda);
}

// Linux XP2 RVA 0x2b31780
bool Instance::IsAgendaAllowed(GameCore::AgendaTypes agenda) const {
    for (const GameCore::AgendaTypes& currentAgenda : m_aPlayerAgendas.get()) {
        if (currentAgenda == GameCore::AgendaTypes::NO_AGENDUM) continue;
        const GameCore::Definition::Agenda* const& curAgendaDef =
            GameCore::Definitions::GetAgendaDefinitions().At(static_cast<unsigned>(currentAgenda));
        for (const GameCore::Definition::Agenda* const& excludedAgenda : curAgendaDef->GetFirstExclusions()) {
            if (excludedAgenda && excludedAgenda->GetCollectionIndex() == static_cast<unsigned>(agenda)) return false;
        }
        for (const GameCore::Definition::Agenda* const& excludedAgenda : curAgendaDef->GetSecondExclusions()) {
            if (excludedAgenda && excludedAgenda->GetCollectionIndex() == static_cast<unsigned>(agenda)) return false;
        }
    }
    return true;
}

// Linux XP2 RVA 0x2b318a0
bool Instance::AddAgenda(GameCore::AgendaTypes agenda, GameCore::DiplomaticVisibilityTypes visibility) {
    if (!IsAgendaAllowed(agenda)) return false;

    auto currentVisibility = m_aAgendaVisibilities.edit().begin();
    for (GameCore::AgendaTypes& currentAgenda : m_aPlayerAgendas.edit()) {
        if (currentAgenda == agenda) return false;
        if (currentAgenda == GameCore::AgendaTypes::NO_AGENDUM) {
            currentAgenda = agenda;
            *currentVisibility = visibility;
            InitializeAgenda(agenda);
            GameCore::Reporting::Event::Send(0x7124e66b,
                                             static_cast<int>(GetID()), static_cast<int>(agenda));
            auto& agendaAdded = GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerAgendaAdded;
            agendaAdded.Dispatch(this, agenda, visibility);
            return true;
        }
        ++currentVisibility;
    }

    m_aPlayerAgendas.edit().push_back(agenda);
    m_aAgendaVisibilities.edit().push_back(visibility);
    InitializeAgenda(agenda);
    GameCore::Reporting::Event::Send(0x7124e66b,
                                     static_cast<int>(GetID()), static_cast<int>(agenda));
    auto& agendaAdded = GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerAgendaAdded;
    agendaAdded.Dispatch(this, agenda, visibility);
    return true;
}

// Linux XP2 RVA 0x2b312f0
bool Instance::RestoreVisualState() {
    bool bResult = true;
    GameCore::Player::Cities & kCities = EditCities();
    for (auto it = kCities.Begin(); it != kCities.End(); ++it) bResult &= (*it).RestoreVisualState();
    GameCore::Player::Units & kUnits = EditUnits();
    for (auto it = kUnits.Begin(); it != kUnits.End(); ++it) bResult &= (*it).RestoreVisualState();
    return bResult;
}

// Linux XP2 RVA 0x2b31410
bool Instance::RestoreVisibility() {
    bool bResult = true;
    GameCore::Player::Cities & kCities = EditCities();
    for (auto it = kCities.Begin(); it != kCities.End(); ++it) bResult &= (*it).RestoreVisibility();
    GameCore::Player::Units & kUnits = EditUnits();
    for (auto it = kUnits.Begin(); it != kUnits.End(); ++it) bResult &= (*it).RestoreVisibility();
    return bResult;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2b31ab0
const char* GameCore::Player::Instance::GetCivilizationDescription() const {
    return Context::Globals::GetConfiguration()->GetPlayerConfiguration(static_cast<uint>(m_id.get()))
        .GetCivilizationDescription();
}

#include "Reconstruction/inc/AutoVariableBodies.hpp"

void GameCore::Player::Instance::InitializeCivilization() {
}

// Linux XP2 RVA 0x2b32ed0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::AdditionalPillaging & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ChopFeatureBehavior.auto.inl"

// Linux XP2 RVA 0x2b32e80
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::ChopFeatureBehavior & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2b2c8e0
void GameCore::Player::StartingValues::Initialize() { Uninitialize(); }

// Linux XP2 RVA 0x2b2c8f0
void GameCore::Player::StartingValues::Uninitialize() { m_kLocation.SetInvalid(); }

namespace GameCore::Player {

// Linux XP2 RVA 0x2b31290
bool Instance::GetDistrictAddNavalUnits(GameCore::DistrictTypes eDistrict) const {
    const auto &values = m_aDistrictAddNavalUnit.get();
    const int count = static_cast<int>(values.size());
    for (int i = 0; i < count; ++i) {
        if (values[i] != eDistrict) continue;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b32860
::Types::Vector<PlunderTypes, ::Types::LinearAlloc::Default<1, 0> > Instance::GetAdditionalPillagingPlunderTypesImprovement(ImprovementTypes eImprovement) const {
    const auto& entries = m_aPillageAdditionals.get();
    const int count = static_cast<int>(entries.size());
    ::Types::Vector<PlunderTypes, ::Types::LinearAlloc::Default<1, 0>> result;
    for (int i = 0; i < count; ++i) {
        if (entries.at(i).m_eImprovementType == eImprovement) {
            result.push_back(entries.at(i).m_ePlunderType);
        }
    }
    return result;
}

// Linux XP2 RVA 0x2b328f0
::Types::Vector<PlunderTypes, ::Types::LinearAlloc::Default<1, 0> > Instance::GetAdditionalPillagingPlunderTypesDistrict(DistrictTypes eDistrict) const {
    const auto& entries = m_aPillageAdditionals.get();
    const int count = static_cast<int>(entries.size());
    ::Types::Vector<PlunderTypes, ::Types::LinearAlloc::Default<1, 0>> result;
    for (int i = 0; i < count; ++i) {
        if (entries.at(i).m_eDistrictType == eDistrict) {
            result.push_back(entries.at(i).m_ePlunderType);
        }
    }
    return result;
}

} // namespace GameCore::Player
