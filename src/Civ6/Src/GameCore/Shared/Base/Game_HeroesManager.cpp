#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClassProgression.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClassUnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_MODE.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/InitializationParameters.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Member.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/MemberDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/ResultsFinalDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/AttackType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/ResultsDamage.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.parts/GreatWorkObjectType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectSpaceRace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectTypeHash.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClass.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/OffMapSpy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourceSource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourceSourceSummary.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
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
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Member.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Results.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.parts/GreatWorkObjectType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClassProgression.parts/HeroClassProgression.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClassUnitCommand.parts/HeroClassUnitCommand.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.parts/ScoringLineItem.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.parts/TurnPhase.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_MODE.parts/Unit_MODE.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/Localization/String.hpp"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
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
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/Archaeology.auto.inl"

namespace Serialization {

static const int CurrentVersion = 3;

// Linux XP2 RVA 0x2654a30
OStream& operator<<(OStream& stream, const GameCore::Game::HeroesManager& value) {
    stream << CurrentVersion;
    WriteIndexHashArray(stream, value.m_abHeroClaimPlayers.get().data(),
                        GameCore::Definitions::GetHeroClassDefinitions());
    WriteIndexHashArray(stream, value.m_abValidHeroClasses.get().data(),
                        GameCore::Definitions::GetHeroClassDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2654aa0
IStream& operator>>(IStream& stream, GameCore::Game::HeroesManager& value) {
    int version;
    stream >> version;
    ReadIndexHashArrayVersioned(stream, value.m_abHeroClaimPlayers.edit().data(),
                                 GameCore::Definitions::GetHeroClassDefinitions(), version, 2, -1);
    ReadIndexHashArrayVersioned(stream, value.m_abValidHeroClasses.edit().data(),
                                 GameCore::Definitions::GetHeroClassDefinitions(), version, 3, true);
    return stream;
}

} // namespace Serialization

// XP2 looks up HeroClass definitions without an exception cleanup.
template GameCore::Definition::HeroClass* const& std::vector<GameCore::Definition::HeroClass*>::operator[](size_t) const;

namespace GameCore { extern YieldTypes YIELD_GOLD; }
namespace GameCore { extern YieldTypes YIELD_FAITH; }
namespace GameCore { extern GreatWorkObjectTypes GREATWORKOBJECT_HERO; }
namespace GameCore { extern GreatWorkSlotTypes GREATWORKSLOT_HERO; }

namespace GameCore::Game {

// Linux XP2 RVA 0x2656140
void HeroesManager::DoTurn() {
    eastl::vector<HeroTrackingData, eastl::allocator> vHeroData;
    eastl::vector<PlayerHeroesTrackingData, eastl::allocator> vPlayerData;
    const Player::Manager& kPlayerManager = Player::Manager::GetInstance();
    const auto& kHeroInfos = Definitions::GetHeroClassDefinitions();
    const auto& kMajorIDs = kPlayerManager.GetAliveMajorIDs();
    const int iGameTurn = GetParent()->GetCurrentGameTurn();

    for (const PlayerTypes ePlayer : kMajorIDs) {
        PlayerHeroesTrackingData kNewPlayerData;
        kNewPlayerData.ePlayer = ePlayer;
        vPlayerData.push_back(kNewPlayerData);
    }

    for (const auto* pkHeroInfo : kHeroInfos) {
        HeroClassTypes eHeroType = static_cast<HeroClassTypes>(
            pkHeroInfo->GetCollectionIndex());
        HeroTrackingData kNewHeroData;
        kNewHeroData.eClass = eHeroType;
        for (const PlayerTypes ePlayer : kMajorIDs) {
            const Player::Instance* pkPlayer = kPlayerManager.GetValidPlayer(ePlayer);
            if (!pkPlayer) continue;
            int iPlayerDiscoveries = 0;
            int iPlayerClaims = 0;
            int iPlayerRecalls = 0;
            if (pkPlayer->GetHeroes().IsHeroDiscovered(eHeroType)) {
                ++iPlayerDiscoveries;
                ++kNewHeroData.iNumDiscoveries;
                if (GetHeroClaimPlayer(eHeroType) == ePlayer) {
                    ++iPlayerClaims;
                    int iNumAppearances = pkPlayer->GetStats().GetNumUnitsConstructed(
                        UnitTypes(pkHeroInfo->GetUnitReference()->GetCollectionIndex()));
                    iPlayerRecalls = iNumAppearances - 1;
                    kNewHeroData.eClaimPlayer = ePlayer;
                    kNewHeroData.iNumAppearances = iNumAppearances;
                }
            }

            for (PlayerHeroesTrackingData& kPlayerTrackingData : vPlayerData) {
                if (kPlayerTrackingData.ePlayer != ePlayer)
                    continue;
                kPlayerTrackingData.iNumDiscovered += iPlayerDiscoveries;
                kPlayerTrackingData.iNumClaimed += iPlayerClaims;
                kPlayerTrackingData.iNumRecalled += iPlayerRecalls;
                break;
            }
        }
        vHeroData.push_back(kNewHeroData);
    }

    // XP2 uses each completed log line as the format. Localized hero names and
    // discovery strings must contain no unescaped format directives.
    Interfaces::ILogFile1* pPlayerLog = Context::Globals::GetLogging()->GetLogFile(0x5ed607b8u);
    if (pPlayerLog) {
        for (const PlayerHeroesTrackingData kPlayerData : vPlayerData) {
            const Player::Instance* pkPlayer = kPlayerManager.GetValidPlayer(kPlayerData.ePlayer);
            String::Basic sControlString(pkPlayer->IsAI() ? "AI" : "Human");
            String::Basic sDiscoveryOrderString = pkPlayer->GetHeroes().DiscoveryOrderToString();
            String::Basic sLogString("");
            sLogString.Format("%i, %i, %s, %i, %i, %i, %s", iGameTurn,
                static_cast<int>(kPlayerData.ePlayer), sControlString.c_str(),
                kPlayerData.iNumDiscovered, kPlayerData.iNumClaimed,
                kPlayerData.iNumRecalled, sDiscoveryOrderString.c_str());
            pPlayerLog->MessageV(sLogString.c_str());
        }
    }

    Interfaces::ILogFile1* pHeroLog = Context::Globals::GetLogging()->GetLogFile(0x3eb5a126u);
    if (pHeroLog) {
        for (const HeroTrackingData kHeroData : vHeroData) {
            const auto* pkHeroInfo = kHeroInfos.At(static_cast<uint>(kHeroData.eClass));
            const char* strName = pkHeroInfo ? pkHeroInfo->GetName() : "None";
            String::Basic sLogString("");
            sLogString.Format("%i, %s, %i, %i", iGameTurn, Localization::Lookup(strName).toUTF8(),
                kHeroData.iNumDiscoveries, kHeroData.iNumAppearances);
            pHeroLog->MessageV(sLogString.c_str());
        }
    }
}

// Linux XP2 RVA 0x26567c0
void HeroesManager::OnUnitInitialized(Unit::Instance* pkUnit, const City::Instance* pkCity) {
    if (!pkUnit)
        return;
    const auto& kHero = pkUnit->GetHero();
    if (!kHero.IsHero())
        return;
    const auto* pkHeroInfo = pkUnit->GetHero().GetClassDefinition();
    if (!pkHeroInfo)
        return;

    HeroClassTypes eHeroClass = static_cast<HeroClassTypes>(
        pkHeroInfo->GetCollectionIndex());

    Player::Instance& kPlayer = Context::Globals::EditPlayer(pkUnit->GetOwner());
    if (!kPlayer.IsMajor() || !pkCity)
        return;
    const UnitTypes eUnitType = pkUnit->GetType();
    if (eUnitType == UnitTypes(-1))
        return;

    pkUnit->EditHero().SetOriginCityID(pkCity->GetComponentID());
    if (pkCity->GetGold().IsUnitFaithPurchaseEnabled(eUnitType)) {
        auto* pkEditCity = City::CManager::EditCity(pkCity->GetComponentID());
        pkEditCity->EditGold().SetUnitFaithPurchaseEnabled(eUnitType, false);
    }

    EraTypes eCurrentEra = kPlayer.GetHeroes().GetCurrentEra();
    const auto& kEras = Definitions::GetEraDefinitions();
    const auto* pkCurrentEra = kEras.At(static_cast<uint>(eCurrentEra));
    if (pkCurrentEra) {
        for (const auto* pkProgression : Definitions::GetHeroClassProgressionDefinitions()) {
            if (!pkProgression) continue;
            if (pkProgression->GetHeroClassTypeHash() != pkHeroInfo->GetTypeHash())
                continue;
            const auto* pkProgressionEra = kEras.Find(pkProgression->GetEraTypeHash());
            if (pkProgressionEra &&
                pkProgressionEra->GetChronologyIndex() == pkCurrentEra->GetChronologyIndex()) {
                ApplyHeroClassProgression(pkUnit, *pkProgression);
                break;
            }
        }
    }

    int iCurrentLifespan = static_cast<int>(pkUnit->GetDynamicProperties().GetVariant(0xb16c65f9u));
    if (iCurrentLifespan > 0) {
        const int iLifespanModifier = kPlayer.GetHeroes().GetHeroTotalLifespanMod(eHeroClass);
        if (iLifespanModifier > 0) {
            const FixedPoint xNewLifespan = FixedPoint(iCurrentLifespan).ScaleByPercentage(
                FixedPoint(100 + iLifespanModifier), nullptr);
            iCurrentLifespan = xNewLifespan.Round();
            pkUnit->EditDynamicProperties().SetVariant(0xb16c65f9u, iCurrentLifespan);
        }
    }

    int iNumAppearances = kPlayer.GetStats().GetNumUnitsConstructed(eUnitType);
    if (iNumAppearances > 0)
        kPlayer.EditHeroes().SetHeroLastAppearanceEra(eHeroClass, eCurrentEra);
    SendHeroClaimedByPlayerNotifications(kPlayer, *pkHeroInfo, pkUnit->GetLocation());

    String::Basic strLogString("");
    strLogString.Format("Created, appearance %i", iNumAppearances);
    LogEvent(eHeroClass, kPlayer.GetID(), String::Basic(strLogString.c_str()));
    auto& kGameSignals = Context::Globals::GetGame()->GetSignals();
    kGameSignals.OnHeroCreated.Dispatch(pkUnit, eHeroClass);
    Reporting::Event::Send(0x9b294d70u, pkUnit->GetComponentID(),
                           static_cast<int>(eHeroClass));
}

// Linux XP2 RVA 0x2658ed0
bool HeroesManager::CreateHero(const PlayerTypes eRecipient, const HeroClassTypes eHeroClass,
                               const PlotCoord& kLocation,
                               const BuildingTypes eAtBuildingType) {
    if (!IsAllowedToUse(eRecipient))
        return false;
    if (eRecipient == PlayerTypes(-1))
        return false;
    const auto* pGame = GetParent();
    if (!pGame)
        return false;
    Player::Instance& kRecipient = Context::Globals::GetPlayer(eRecipient);
    const auto* const pkHeroInfo = Definitions::GetHeroClassDefinitions().At(
        static_cast<uint>(eHeroClass));
    if (!pkHeroInfo)
        return false;
    const auto* const pkUnitInfo = pkHeroInfo->GetUnitReference();
    if (!pkUnitInfo)
        return false;
    const Map::Instance* pkMap = Context::Globals::GetMap();
    if (!pkMap)
        return false;
    const Map::Plot::Instance* pkStartPlot = pkMap->GetPlot(kLocation);
    if (!pkStartPlot)
        return false;
    Player::CityID kPlotCityID = pkStartPlot->GetCityAttributes().GetOwningCity();
    if (!kPlotCityID.IsValid())
        return false;
    City::Instance* pkCreatingCity = City::CManager::EditCity(kPlotCityID);
    SetHeroClaimPlayer(eHeroClass, eRecipient);
    if (pkCreatingCity) {
        pkCreatingCity->EditDynamicProperties().SetVariant(0x64a77ab9u,
            static_cast<int>(eHeroClass));
        const BuildingTypes eBuildingType = kRecipient.GetCities().GetBuildBuilding(
            eAtBuildingType);
        if (eBuildingType != BuildingTypes(-1)) {
            pkCreatingCity->EditBuildings().ChangeExtraGreatWorkSlots(
                eBuildingType, GREATWORKSLOT_HERO, 2);
            const auto* const pkBuildingInfo = Definitions::GetBuildingDefinitions().At(
                static_cast<uint>(eBuildingType));
            if (pkBuildingInfo) {
                Localization::String szBuildingName = Localization::Lookup(
                    "LOC_BUILDING_NAME_FOR_HERO");
                szBuildingName << pkBuildingInfo->GetName();
                szBuildingName << pkHeroInfo->GetName();
                pkCreatingCity->EditBuildings().SetBuildingNameOverride(
                    eBuildingType, Localization::String(szBuildingName));
            }
        }
    }
    UnitTypes eUnitType = static_cast<UnitTypes>(pkUnitInfo->GetCollectionIndex());
    Unit::Instance* pkHeroUnit = City::Manager::CreateUnit(pkCreatingCity, eUnitType,
        kLocation, MilitaryFormationTypes(0), false);
    if (!pkHeroUnit)
        return false;

    ProjectTypes eHeroCreationProject = ProjectTypes(-1);
    const auto* const pkCreationProjectInfo = Definitions::GetProjectDefinitions().Find(
        pkHeroInfo->GetCreationProjectTypeHash());
    if (pkCreationProjectInfo)
        eHeroCreationProject = ProjectTypes(pkCreationProjectInfo->GetCollectionIndex());
    Player::Manager& kPlayerManager = Player::Manager::EditInstance();
    for (const PlayerTypes ePlayer : kPlayerManager.GetAliveMajorIDs()) {
        Player::Instance* pkPlayer = kPlayerManager.EditValidPlayer(ePlayer);
        if (!pkPlayer)
            continue;
        pkPlayer->EditHeroes().RebuildHeroDiscoveryOrder();
        if (eHeroCreationProject != ProjectTypes(-1)) {
            for (const City::Instance& kCity : pkPlayer->GetCities()) {
                if (kCity.GetBuildQueue().HasProductionProgress(eHeroCreationProject)) {
                    City::Instance* pkEditCity = City::CManager::EditCity(kCity.GetComponentID());
                    FixedPoint xSalvagePercent(
                        Context::Globals::GetParameters()->HERO_LOST_CLAIM_SALVAGE_PERCENT());
                    FixedPoint xProjectProgress(
                        pkEditCity->GetBuildQueue().GetProgress(eHeroCreationProject));
                    FixedPoint xProductionSalvage =
                        xProjectProgress * xSalvagePercent / FixedPoint(100);
                    pkEditCity->EditBuildQueue().RemoveProject(eHeroCreationProject);
                    if (ePlayer != eRecipient && xProductionSalvage > FixedPoint(0)) {
                        pkEditCity->EditBuildQueue().AddSalvageProgress(xProductionSalvage);
                        Localization::String szMessage;
                        Localization::String szSummary;
                        szMessage = Localization::Lookup(
                            "LOC_NOTIFICATION_HERO_CLAIM_FAILED_MESSAGE");
                        szSummary = Localization::Lookup(
                            "LOC_NOTIFICATION_HERO_CLAIM_FAILED_SUMMARY");
                        szSummary << pkHeroInfo->GetName();
                        szSummary << xProductionSalvage.AsInt();
                        szSummary << pkEditCity->GetName();
                        Reporting::Notification::Send(pkPlayer->GetID(),
                            0x78f4c1d1u, pkEditCity->GetLocation(),
                            szMessage, szSummary);
                    }
                }
            }
            pkPlayer->RemoveSpecialAllowedProject(eHeroCreationProject);
        }
    }
    return true;
}

// Linux XP2 RVA 0x2657370
void HeroesManager::OnArtifactExtracted(Unit::Instance* pkUnit, Map::Plot::Instance*,
                                        const GreatWorkTypes eGreatWork) {
    const auto* const pkGreatWorkInfo = Definitions::GetGreatWorkDefinitions().At(
        static_cast<uint>(eGreatWork));
    if (!pkGreatWorkInfo)
        return;
    GreatWorkObjectTypes eObjectType = static_cast<GreatWorkObjectTypes>(
        pkGreatWorkInfo->GetGreatWorkObjectReference()->GetCollectionIndex());
    if (eObjectType != static_cast<GreatWorkObjectTypes>(GREATWORKOBJECT_HERO))
        return;

    HeroClassTypes eHeroClass = static_cast<HeroClassTypes>(-1);
    for (auto* const pkHeroInfo : Definitions::GetHeroClassDefinitions()) {
        if (pkHeroInfo->GetArtifactGreatWorkTypeHash() == pkGreatWorkInfo->GetTypeHash()) {
            eHeroClass = static_cast<HeroClassTypes>(pkHeroInfo->GetCollectionIndex());
            break;
        }
    }

    String::Basic strLogString("");
    if (eHeroClass != HeroClassTypes(-1)) {
        strLogString.Format("Artifact extracted: %s", Localization::Lookup(pkGreatWorkInfo->GetName()).toUTF8());
    } else {
        strLogString.Format("Unknown Hero artifact extracted: %s", Localization::Lookup(pkGreatWorkInfo->GetName()).toUTF8());
    }
    LogEvent(eHeroClass, pkUnit->GetOwner(), String::Basic(strLogString.c_str()));
}

// Linux XP2 RVA 0x26594f0
bool HeroesManager::TryPlaceHeroEpic(const Unit::Hero& kHero,
                                     const GreatWorkListIndex iGreatWorkIndex) {
    const Unit::Instance* const pkUnit = kHero.GetUnit();
    if (!pkUnit)
        return false;
    PlayerTypes eOwner = pkUnit->GetOwner();
    Player::CityID kOriginCityID = kHero.GetOriginCityID();
    const Map::Instance& kMap = Map::Get();
    City::Instance* pkIdealCity = nullptr;
    int iNearestDistance = 0x7fffffff;
    BuildingTypes eBuildingType = static_cast<BuildingTypes>(-1);
    int iFreeSlot = 0;
    Player::Instance& kPlayer = Context::Globals::EditPlayer(eOwner);
    for (City::Instance& kCity : kPlayer.EditCities()) {
        if (kCity.GetBuildings().CanAddGreatWork(iGreatWorkIndex, &eBuildingType)) {
            const int iCandidateSlot =
                kCity.GetBuildings().GetFreeSlotOfType(eBuildingType, GREATWORKSLOT_HERO);
            if (iCandidateSlot >= 0) {
                if (kCity.GetID() == kOriginCityID.GetID()) {
                    pkIdealCity = &kCity;
                    iFreeSlot = iCandidateSlot;
                    break;
                }
                int iDistance = kMap.GetPlotDistance(kCity.GetLocation(), pkUnit->GetLocation());
                if (!pkIdealCity || iDistance < iNearestDistance) {
                    pkIdealCity = &kCity;
                    iFreeSlot = iCandidateSlot;
                    iNearestDistance = iDistance;
                }
            }
        }
    }
    if (pkIdealCity) {
        pkIdealCity->EditBuildings().AddGreatWorkToSlot(iGreatWorkIndex, eBuildingType, iFreeSlot);
        Player::UnitID kNoID(eOwner, 0xffffffffu);
        Reporting::Event::Send(0x1a71e9f0u,
            kNoID, pkIdealCity->GetLocation(),
            static_cast<int>(eBuildingType), static_cast<int>(iGreatWorkIndex));
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2659750
bool HeroesManager::TryAddHeroArtifactToBuilding(Unit::Instance* pkUnit) {
    Player::Instance& kPlayer = Context::Globals::EditPlayer(pkUnit->GetOwner());
    GreatWorkListIndex iGreatWorkIndex = pkUnit->GetArchaeology().GetGreatWorkIndex();
    const IDType kHomeCityID = pkUnit->GetArchaeology().GetHomeCityID();
    const Map::Instance& kMap = Map::Get();
    City::Instance* pkIdealCity = nullptr;
    int iNearestDistance = 0x7fffffff;
    BuildingTypes eBuildingType = static_cast<BuildingTypes>(-1);
    int iFreeSlot = 0;
    for (City::Instance& kCity : kPlayer.EditCities()) {
        if (kCity.GetBuildings().CanAddGreatWork(iGreatWorkIndex, &eBuildingType)) {
            int iSlot = kCity.GetBuildings().GetFreeSlotOfType(eBuildingType, GREATWORKSLOT_HERO);
            if (iSlot >= 0) {
                if (kCity.GetID() == kHomeCityID) {
                    pkIdealCity = &kCity;
                    iFreeSlot = iSlot;
                    break;
                } else {
                    int iDistance = kMap.GetPlotDistance(kCity.GetLocation(), pkUnit->GetLocation());
                    if (!pkIdealCity || iDistance < iNearestDistance) {
                        pkIdealCity = &kCity;
                        iNearestDistance = iDistance;
                        iFreeSlot = iSlot;
                    }
                }
            }
        }
    }
    if (!pkIdealCity)
        return false;
    pkIdealCity->EditBuildings().AddGreatWorkToSlot(iGreatWorkIndex, eBuildingType, iFreeSlot);
    Reporting::Event::Send(0x1a71e9f0u, pkUnit->GetComponentID(),
        pkIdealCity->GetLocation(), static_cast<int>(eBuildingType),
        static_cast<int>(iGreatWorkIndex));
    return true;
}

// Linux XP2 RVA 0x2657840
void HeroesManager::OnCheckNewFaithPurchases(const PlayerTypes ePlayer,
                                              const FixedPoint xNewFaithTotal,
                                              const FixedPoint xOldFaithTotal) {
    if (ePlayer == PlayerTypes(-1) || !IsAllowedToUse(ePlayer))
        return;
    Player::Instance& kPlayer = Context::Globals::GetPlayer(ePlayer);
    const auto& kHeroInfos = Definitions::GetHeroClassDefinitions();
    for (const City::Instance& kCity : kPlayer.GetCities()) {
        const auto* pkHeroClaimedProperty =
            kCity.GetDynamicProperties().FindVariant(0x64a77ab9u);
        if (!pkHeroClaimedProperty)
            continue;
        const int iHeroClass = static_cast<int>(*pkHeroClaimedProperty);
        if (iHeroClass == -1)
            continue;
        const auto* pkHeroInfo = kHeroInfos.At(static_cast<uint>(iHeroClass));
        if (!pkHeroInfo)
            continue;
        const auto* pkHeroUnitInfo = pkHeroInfo->GetUnitReference();
        if (!pkHeroUnitInfo)
            continue;
        const UnitTypes eHeroUnitType = static_cast<UnitTypes>(
            pkHeroUnitInfo->GetCollectionIndex());
        if (!kCity.GetBuildQueue().CanTrain(eHeroUnitType, false, nullptr,
                MilitaryFormationTypes(0), false, false))
            continue;
        const FixedPoint xFaithCost(kCity.GetGold().GetUnitPurchaseCost(
            YIELD_FAITH, eHeroUnitType, MilitaryFormationTypes(0)));
        if (xFaithCost > xOldFaithTotal && xFaithCost <= xNewFaithTotal)
            SendCanFaithPurchaseHeroNotification(kCity, *pkHeroInfo);
    }
}

// Linux XP2 RVA 0x2657c60
void HeroesManager::SendHeroClaimedByPlayerNotifications(
    const Player::Instance& kClaimingPlayer, const Definition::HeroClass& kHeroInfo,
    const PlotCoord& kLocation) const {
    Localization::String szMessage;
    Localization::String szSummary;
    szMessage = Localization::Lookup("LOC_NOTIFICATION_HERO_CLAIMED_OTHER_MESSAGE");
    for (Player::Instance* pkOtherPlayer : Player::Manager::GetInstance().GetAlive()) {
        if (!pkOtherPlayer->IsHuman() || pkOtherPlayer->GetID() == kClaimingPlayer.GetID())
            continue;
        const HeroClassTypes eHeroClass = HeroClassTypes(kHeroInfo.GetCollectionIndex());
        if (!pkOtherPlayer->GetHeroes().IsHeroDiscovered(eHeroClass))
            continue;

        if (pkOtherPlayer->GetDiplomacy().HasMet(kClaimingPlayer.GetID())) {
            szSummary = Localization::Lookup("LOC_NOTIFICATION_HERO_CLAIMED_OTHER_SUMMARY");
            szSummary << Context::Globals::GetConfiguration()
                ->GetPlayerConfiguration(static_cast<uint>(kClaimingPlayer.GetID())).GetPlayerName();
            szSummary << kHeroInfo.GetName();
        } else {
            szSummary = Localization::Lookup(
                "LOC_NOTIFICATION_HERO_CLAIMED_OTHER_UNMET_SUMMARY");
            szSummary << kHeroInfo.GetName();
        }

        if (pkOtherPlayer->GetVisibility().IsVisible(kLocation)) {
            Reporting::Notification::Send(pkOtherPlayer->GetID(),
                0x7ac5d0d8u, kLocation, szMessage, szSummary);
        } else {
            Data::TypedVariantVectorMap kDummyValues;
            Reporting::Notification::Send(pkOtherPlayer->GetID(),
                0x7ac5d0d8u, szMessage, szSummary, kDummyValues);
        }
    }
}

// Linux XP2 RVA 0x2658210
void HeroesManager::SendHeroExpiredNotifications(const Unit::Instance& kHeroUnit,
                                                 const PlotCoord& kLocation,
                                                 const bool bKilled) const {
    Localization::String szMessage;
    Localization::String szSummary;
    uint uiNotificationType;
    if (bKilled) {
        szMessage = Localization::Lookup("LOC_NOTIFICATION_HERO_KILLED_OTHER_MESSAGE");
        szSummary = Localization::Lookup("LOC_NOTIFICATION_HERO_KILLED_OTHER_SUMMARY");
        uiNotificationType = 0xccbd79eeu;
    } else {
        szMessage = Localization::Lookup("LOC_NOTIFICATION_HERO_EXPIRED_OTHER_MESSAGE");
        szSummary = Localization::Lookup("LOC_NOTIFICATION_HERO_EXPIRED_OTHER_SUMMARY");
        uiNotificationType = 0x8f25ce4du;
    }

    const auto* const pkHeroInfo = kHeroUnit.GetHero().GetClassDefinition();
    if (!pkHeroInfo)
        return;
    szSummary << pkHeroInfo->GetName();
    for (Player::Instance* pkOtherPlayer : Player::Manager::GetInstance().GetAlive()) {
        if (!pkOtherPlayer->IsHuman() || pkOtherPlayer->GetID() == kHeroUnit.GetOwner())
            continue;
        const HeroClassTypes eHeroClass = HeroClassTypes(pkHeroInfo->GetCollectionIndex());
        if (!pkOtherPlayer->GetHeroes().IsHeroDiscovered(eHeroClass))
            continue;
        if (pkOtherPlayer->GetVisibility().IsVisible(kLocation)) {
            Reporting::Notification::Send(pkOtherPlayer->GetID(),
                Reporting::Notification::Type(uiNotificationType), kLocation, szMessage, szSummary);
        } else {
            Data::TypedVariantVectorMap kDummyValues;
            Reporting::Notification::Send(pkOtherPlayer->GetID(),
                Reporting::Notification::Type(uiNotificationType), szMessage, szSummary, kDummyValues);
        }
    }
}

// Linux XP2 RVA 0x2658840
void HeroesManager::SendCanFaithPurchaseHeroNotification(const City::Instance& kCity,
                                                        const Definition::HeroClass& kHeroInfo) const {
    Localization::String szMessage =
        Localization::Lookup("LOC_NOTIFICATION_HERO_CAN_PURCHASE_WITH_FAITH_MESSAGE");
    Localization::String szSummary =
        Localization::Lookup("LOC_NOTIFICATION_HERO_CAN_PURCHASE_WITH_FAITH_SUMMARY");
    szSummary << kHeroInfo.GetName();
    szSummary << kCity.GetName();
    Reporting::Notification::Send(kCity.GetOwner(), 0xd705417au,
                                  kCity.GetLocation(), szMessage, szSummary);
}

// Linux XP2 RVA 0x2657600
void HeroesManager::OnUnitFindWonder(const Unit::Instance* pkViewingUnit, FeatureTypes, PlotCoord) {
    if (!pkViewingUnit || !pkViewingUnit->IsHero())
        return;
    const int iGoldOnFindWonder = static_cast<int>(
        pkViewingUnit->GetDynamicProperties().GetVariant(0x78610348u));
    if (iGoldOnFindWonder <= 0)
        return;
    Player::Instance& kPlayer = Context::Globals::EditPlayer(pkViewingUnit->GetOwner());
    kPlayer.GrantYield(YIELD_GOLD, FixedPointT<8>(iGoldOnFindWonder));
    Localization::String szString = Localization::Lookup("LOC_WORLD_GOLD_INCREASE_FLOATER");
    szString << iGoldOnFindWonder;
    GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x45b517d6u, 0),
                                     pkViewingUnit->GetComponentID(), pkViewingUnit->GetLocation(),
                                     szString);
}

// Linux XP2 RVA 0x2657720
void HeroesManager::OnUnitFindNewContinent(const Unit::Instance* pkViewingUnit, ContinentTypes) {
    if (!pkViewingUnit || !pkViewingUnit->IsHero())
        return;
    const int iGoldOnFindNewContinent = static_cast<int>(
        pkViewingUnit->GetDynamicProperties().GetVariant(0x3f3a5b90u));
    if (iGoldOnFindNewContinent <= 0)
        return;
    Player::Instance& kPlayer = Context::Globals::EditPlayer(pkViewingUnit->GetOwner());
    kPlayer.GrantYield(YIELD_GOLD, FixedPointT<8>(iGoldOnFindNewContinent));
    Localization::String szString = Localization::Lookup("LOC_WORLD_GOLD_INCREASE_FLOATER");
    szString << iGoldOnFindNewContinent;
    GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x45b517d6u, 0),
                                     pkViewingUnit->GetComponentID(), pkViewingUnit->GetLocation(),
                                     szString);
}

// Linux XP2 RVA 0x2654c90
HeroesManager::HeroesManager()
    : GameCore::Game::Component::IInstance(),
      m_syncArchive(*this, AutoVariableString("Game::HeroesManager"), AutoVariable::GetSyncManager()),
      m_abHeroClaimPlayers(AutoVariableString("m_abHeroClaimPlayers"), m_syncArchive),
      m_abValidHeroClasses(AutoVariableString("m_abValidHeroClasses"), m_syncArchive),
      m_iLowLifespanThreshold(10),
      m_uiGoodyHutImprovementHash(Utilities::MakeHash("IMPROVEMENT_GOODY_HUT")) {}

uint HeroesManager::ms_uiComponentIndex = ~0u;
uint HeroesManager::ms_uiComponentID = 0;

// Linux XP2 RVA 0x2655360
void HeroesManager::SubscribeToSignals() {
    if (!GetParent() || !IsActive())
        return;
    auto& kSignals = EditParent()->GetSignals();
    m_kOnGameStarted = kSignals.OnGameStarted.Subscribe(
        Message::Slot(this, &HeroesManager::OnGameStarted));
    m_kOnUnitInitialized = kSignals.OnUnitInitialized.Subscribe(
        Message::Slot(this, &HeroesManager::OnUnitInitialized));
    m_kOnUnitDestroyed = kSignals.OnUnitDestroyed.Subscribe(
        Message::Slot(this, &HeroesManager::OnUnitDestroyed));
    m_kOnUnitTriggerGoodyHutHandle = kSignals.OnUnitTriggerGoodyHut.Subscribe(
        Message::Slot(this, &HeroesManager::OnUnitTriggerGoodyHut));
    m_kOnUnitPropertyChanged = kSignals.OnUnitPropertyChanged.Subscribe(
        Message::Slot(this, &HeroesManager::OnUnitPropertyChanged));
    m_kOnEncounterUnit = kSignals.OnEncounterUnit.Subscribe(
        Message::Slot(this, &HeroesManager::OnEncounterUnit));
    m_kOnPlayerGaveInfluenceTokenHandle = kSignals.OnPlayerGaveInfluenceToken.Subscribe(
        [this](Player::Instance* pkPlayer, Player::Instance* pkRecipient, int iTokensGiven,
               PlayerTypes, bool) {
            OnPlayerGaveInfluenceToken(pkPlayer, pkRecipient, iTokensGiven);
        });
    m_kOnCityConquered = kSignals.OnCityConquered.Subscribe(
        Message::Slot(this, &HeroesManager::OnCityConquered));
    m_kOnCombatOcurred = kSignals.OnCombatOccurred.Subscribe(
        Message::Slot(this, &HeroesManager::OnCombatOcurred));
    m_kOnPlayerChangedEra = kSignals.OnPlayerChangeEra.Subscribe(
        Message::Slot(this, &HeroesManager::OnPlayerChangedEra));
    m_kOnTechnologyResearched = kSignals.OnTechnologyResearched.Subscribe(
        Message::Slot(this, &HeroesManager::OnTechnologyResearched));
    m_kOnDistrictConstructed = kSignals.OnDistrictConstructed.Subscribe(
        Message::Slot(this, &HeroesManager::OnDistrictConstructed));
    m_kOnArtifactExtracted = kSignals.OnArtifactExtracted.Subscribe(
        Message::Slot(this, &HeroesManager::OnArtifactExtracted));
    m_kOnFindWonder = kSignals.OnFindWonder.Subscribe(
        Message::Slot(this, &HeroesManager::OnFindWonder));
    m_kOnFindNewContinent = kSignals.OnFindNewContinent.Subscribe(
        Message::Slot(this, &HeroesManager::OnFindNewContinent));
    m_kOnUnitFindWonder = kSignals.OnUnitFindWonder.Subscribe(
        Message::Slot(this, &HeroesManager::OnUnitFindWonder));
    m_kOnUnitFindNewContinent = kSignals.OnUnitFindNewContinent.Subscribe(
        Message::Slot(this, &HeroesManager::OnUnitFindNewContinent));
    m_kOnCheckNewFaithPurchases = kSignals.OnCheckNewFaithPurchases.Subscribe(
        Message::Slot(this, &HeroesManager::OnCheckNewFaithPurchases));
}

} // namespace GameCore::Game

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Game {

void HeroesManager::InitializePostLoad() {
    RebuildValidHeroClasses();
    ValidatePlayerHeroDiscoveryOrders(false);
}

void HeroesManager::ValidatePlayerHeroDiscoveryOrders(const bool bForceRebuild) {
    Player::Manager& kPlayerManager = Player::Manager::EditInstance();
    for (const PlayerTypes ePlayer : kPlayerManager.GetAliveMajorIDs()) {
        Player::Instance* pkPlayer = kPlayerManager.EditValidPlayer(ePlayer);
        if (!pkPlayer)
            continue;
        if (!bForceRebuild && pkPlayer->GetHeroes().GetDiscoveryOrder().size() != 0)
            continue;
        pkPlayer->EditHeroes().RebuildHeroDiscoveryOrder();
    }
}

void HeroesManager::UnsubscribeFromSignals() {
    m_kOnGameStarted.Unsubscribe();
    m_kOnUnitInitialized.Unsubscribe();
    m_kOnUnitDestroyed.Unsubscribe();
    m_kOnUnitTriggerGoodyHutHandle.Unsubscribe();
    m_kOnUnitPropertyChanged.Unsubscribe();
    m_kOnEncounterUnit.Unsubscribe();
    m_kOnPlayerGaveInfluenceTokenHandle.Unsubscribe();
    m_kOnCityConquered.Unsubscribe();
    m_kOnCombatOcurred.Unsubscribe();
    m_kOnPlayerChangedEra.Unsubscribe();
    m_kOnTechnologyResearched.Unsubscribe();
    m_kOnDistrictConstructed.Unsubscribe();
    m_kOnArtifactExtracted.Unsubscribe();
    m_kOnFindWonder.Unsubscribe();
    m_kOnFindNewContinent.Unsubscribe();
    m_kOnUnitFindWonder.Unsubscribe();
    m_kOnUnitFindNewContinent.Unsubscribe();
    m_kOnCheckNewFaithPurchases.Unsubscribe();
}

bool HeroesManager::IsAllowedToUse(const PlayerTypes ePlayer) const {
    if (!IsActive())
        return false;
    if (Context::Globals::GetConfiguration()->IsAnyMultiplayer()) {
        if (!Player::Manager::Get().IsHuman(ePlayer))
            return true;
        const int allowance = static_cast<int>(Capabilities::Manager::Get().GetAllowance(
            ePlayer, 0x82ef2304u));
        return allowance == 1 || allowance == 2;
    }
    if (Game::GetInstance().GetLocalPlayer() == PlayerTypes(-1))
        return true;
    return static_cast<int>(Capabilities::Manager::Get().GetAllowance(ePlayer, 0x82ef2304u)) == 1;
}

HeroClassTypes HeroesManager::GetProjectHeroClass(const ProjectTypes eProject) const {
    const auto* project = Definitions::GetProjectDefinitions().At(static_cast<uint>(eProject));
    if (!project)
        return HeroClassTypes(-1);
    for (const auto* heroClass : Definitions::GetHeroClassDefinitions()) {
        if (heroClass && heroClass->GetCreationProjectTypeHash() == project->GetTypeHash())
            return HeroClassTypes(heroClass->GetCollectionIndex());
    }
    return HeroClassTypes(-1);
}

int HeroesManager::GetHeroClassBaseCharges(const HeroClassTypes eHeroClassType) {
    if (eHeroClassType == HeroClassTypes(-1))
        return 0;
    const auto* heroClass = Definitions::GetHeroClassDefinitions().At(static_cast<uint>(eHeroClassType));
    if (!heroClass)
        return 0;
    const auto* unit = heroClass->GetUnitReference();
    if (!unit)
        return 0;
    const auto* unitMode = Definitions::GetUnit_MODEDefinitions().Find(unit->GetTypeHash());
    return unitMode ? unitMode->GetActionCharges() : 0;
}

void HeroesManager::CreateHeroEpicGreatWork(const PlayerTypes eActingPlayer,
                                             const Unit::Hero& kHero,
                                             const PlotCoord& kLocation) {
    if (!kHero.IsHero())
        return;
    const auto* pkHeroInfo = kHero.GetClassDefinition();
    if (!pkHeroInfo || !pkHeroInfo->GetEpicGreatWorkType())
        return;
    const auto* pkGreatWorkInfo = Definitions::GetGreatWorkDefinitions().Find(
        pkHeroInfo->GetEpicGreatWorkTypeHash());
    if (!pkGreatWorkInfo)
        return;
    const GreatWorkTypes eGreatWorkType = static_cast<GreatWorkTypes>(
        pkGreatWorkInfo->GetCollectionIndex());
    Game::Culture& kCulture = Game::Culture::Edit();
    const int iGreatWork = kCulture.FindOrAddGreatWork(eGreatWorkType);
    kCulture.SetGreatWorkPlayer(iGreatWork, eActingPlayer);
    TryPlaceHeroEpic(kHero, GreatWorkListIndex(iGreatWork));
}

void HeroesManager::OnEncounterUnit(const PlayerTypes ePlayer, const UnitTypes eEncounteredUnitType) {
    if (eEncounteredUnitType == UnitTypes(-1))
        return;
    const HeroClassTypes eHeroClassType = GetUnitHeroClassType(eEncounteredUnitType);
    if (eHeroClassType == HeroClassTypes(-1))
        return;
    if (!Context::Globals::GetPlayer(ePlayer).IsMajor())
        return;
    Player::Instance* player = Player::Manager::EditInstance().EditValidPlayer(ePlayer);
    if (!player || player->GetHeroes().IsHeroDiscovered(eHeroClassType))
        return;
    player->EditHeroes().DiscoverHeroOnEncounter(eHeroClassType);
}

void HeroesManager::OnUnitTriggerGoodyHut(const Unit::Instance* pkUnit, const GoodyHutTypes eGoodyHut) {
    if (!pkUnit || eGoodyHut == GoodyHutTypes(-1))
        return;
    Player::Instance& player = Context::Globals::GetPlayer(pkUnit->GetOwner());
    if (!player.IsMajor())
        return;
    const auto* plot = pkUnit->GetPlot();
    const ImprovementTypes eImprovement = plot->GetImprovementType();
    if (eImprovement == ImprovementTypes(-1))
        return;
    const auto* improvement = Definitions::GetImprovementDefinitions().At(static_cast<uint>(eImprovement));
    if (improvement && improvement->GetTypeHash() == m_uiGoodyHutImprovementHash)
        player.EditHeroes().GoodyHutAttemptDiscoverHero(false);
}

bool HeroesManager::IsHeroProject(const ProjectTypes eProject) const {
    return GetProjectHeroClass(eProject) != HeroClassTypes(-1);
}

HeroesManager* HeroesManager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE("Game_HeroesManager.cpp"),
        0x65, 0x33, 0) HeroesManager();
}

void HeroesManager::Reset() {
    const int heroClassCount = static_cast<int>(Definitions::GetHeroClassDefinitions().GetCount());

    m_abHeroClaimPlayers.edit().clear();
    m_abHeroClaimPlayers.edit().resize(static_cast<uint>(heroClassCount), -1);

    m_abValidHeroClasses.edit().clear();
    m_abValidHeroClasses.edit().resize(static_cast<uint>(heroClassCount), true);

    int lowLifespanThreshold =
        Context::Globals::GetParameters()->HERO_NOTIFICATION_LOW_LIFESPAN_THRESHOLD();
    if (lowLifespanThreshold < 0)
        lowLifespanThreshold = 0;
    else
        lowLifespanThreshold =
            Context::Globals::GetParameters()->HERO_NOTIFICATION_LOW_LIFESPAN_THRESHOLD();
    m_iLowLifespanThreshold = lowLifespanThreshold;
    m_iLowLifespanThreshold = Rules::Economic::Get().AdjustForGameSpeed(
        m_iLowLifespanThreshold, GameSpeed_ScalingTypes(0x50b150fa));
}

void HeroesManager::RebuildValidHeroClasses() {
    const float cityStateCount = static_cast<float>(Player::Manager::Get().GetAliveMinorsCount());
    const float majorCount = static_cast<float>(Player::Manager::Get().GetAliveMajorsCount());
    const float cityStateRatio = cityStateCount / majorCount;
    const auto& heroClasses = Definitions::GetHeroClassDefinitions();
    for (const auto* heroClass : heroClasses) {
        const Data::TypedVariant* cityStateRatioProperty = heroClass->FindProperty(0xab9cc543u);
        const bool isValid = cityStateRatioProperty
            ? !(static_cast<float>(*cityStateRatioProperty) > cityStateRatio)
            : true;
        m_abValidHeroClasses.edit()[heroClass->GetCollectionIndex()] = isValid;
    }
}

void HeroesManager::ResurrectKill(const Unit::Instance* pkHeroUnit,
                                  const Unit::Instance* pkVictimUnit,
                                  const PlotCoord& kLocation,
                                  const int iPreCombatDamage) {
    if (!pkHeroUnit || !pkHeroUnit->IsHero() || !pkVictimUnit)
        return;
    if (!static_cast<bool>(pkHeroUnit->GetDynamicProperties().GetVariant(0xf989c41bu)))
        return;

    Player::Instance& kPlayer = Context::Globals::GetPlayer(pkHeroUnit->GetOwner());
    Unit::InitializationParameters kUnitParameters;
    UnitTypes eUnitType = pkVictimUnit->GetType();
    Unit::Instance* pkNewUnit = Unit::Manager::Edit().InitUnit(&kPlayer, eUnitType, PlotCoord());
    const auto* pkZombieInfo = Definitions::GetUnitDefinitions().Find("UNIT_MODE_ZOMBIE");
    const bool bRestoreDamage = pkZombieInfo && pkZombieInfo->GetCollectionIndex() == static_cast<uint>(eUnitType);
    if (!pkNewUnit)
        return;
    Unit::Placement::Set(pkNewUnit, kLocation, 0, 0);
    if (bRestoreDamage && iPreCombatDamage >= 0)
        pkNewUnit->SetDamage(iPreCombatDamage);
    Unit::Manager::Edit().RestoreMovement(pkNewUnit);
    kPlayer.EditStats().UnitConstructed(pkNewUnit);
}

void HeroesManager::OnCombatOcurred(const Combat::Results& kResults) {
    Unit::Instance* pkAttacker = kResults.GetUnit(Combat::MEMBER_ATTACKER);
    Unit::Instance* pkDefender = kResults.GetUnit(Combat::MEMBER_DEFENDER);
    if (!pkAttacker || !pkDefender)
        return;

    Unit::Instance* pkHeroUnit = nullptr;
    Unit::Instance* pkVictimUnit = nullptr;
    int iPreCombatDamage = 0;
    if (pkAttacker->IsHero()) {
        pkHeroUnit = pkAttacker;
        pkVictimUnit = pkDefender;
        iPreCombatDamage = kResults.GetFinalDamageTo(Combat::MEMBER_DEFENDER) -
                           kResults.GetDamageTo(Combat::MEMBER_DEFENDER);
    } else if (pkDefender->IsHero()) {
        pkHeroUnit = pkDefender;
        pkVictimUnit = pkAttacker;
        iPreCombatDamage = kResults.GetFinalDamageTo(Combat::MEMBER_ATTACKER) -
                           kResults.GetDamageTo(Combat::MEMBER_ATTACKER);
    }

    if (!pkHeroUnit || !pkVictimUnit)
        return;
    if (!pkHeroUnit->IsDead() && pkVictimUnit->IsDead()) {
        const bool bResurrectKill = static_cast<bool>(
            pkHeroUnit->GetDynamicProperties().GetVariant(0xf989c41bu));
        if (bResurrectKill && CanResurrectKill(pkHeroUnit, pkVictimUnit))
            ResurrectKill(pkHeroUnit, pkVictimUnit, kResults.GetLocation(), iPreCombatDamage);
        return;
    }

    if (!pkHeroUnit->IsDead())
        return;
    HeroClassTypes eHeroClass = pkHeroUnit->GetHero().GetClass();
    Context::Globals::GetGame()->GetSignals().OnHeroExpired.Dispatch(pkHeroUnit, eHeroClass);
    SendHeroExpiredNotifications(*pkHeroUnit, kResults.GetLocation(), true);
    LogEvent(eHeroClass, pkHeroUnit->GetOwner(), "Killed in combat");
}

void HeroesManager::ApplyHeroClassProgression(
    Unit::Instance* pkUnit, const Definition::HeroClassProgression& kProgression) const {
    if (!pkUnit)
        return;

    if (kProgression.GetCombatStrength().IsValid()) {
        const int iDelta = kProgression.GetCombatStrength().Get() - pkUnit->GetCombat(false);
        pkUnit->EditCombatModifiers().ChangeCombatStrengthModifier(iDelta);
    }

    if (kProgression.GetRangedCombatStrength().IsValid()) {
        const int iDelta = kProgression.GetRangedCombatStrength().Get() - pkUnit->GetRangedCombat();
        pkUnit->EditCombatModifiers().ChangeRangedStrengthModifier(iDelta);
    }

    if (kProgression.GetAbilityCharges().IsValid())
        pkUnit->SetActionCharges(kProgression.GetAbilityCharges().Get());
}

void HeroesManager::OnUnitPropertyChanged(Unit::Instance* pkUnit, const uint uiKey) {
    if (!pkUnit || !pkUnit->IsHero())
        return;
    const auto& kHero = pkUnit->GetHero();
    if (uiKey != 0xb16c65f9u)
        return;
    const auto* pkLifespanProperty = pkUnit->GetDynamicProperties().FindVariant(0xb16c65f9u);
    if (!pkLifespanProperty)
        return;
    const int iLifespan = static_cast<int>(*pkLifespanProperty);
    if (iLifespan != 0) {
        if (iLifespan != m_iLowLifespanThreshold - 1)
            return;
        Localization::String szMessage = Localization::Lookup(
            "LOC_NOTIFICATION_HERO_LOW_LIFESPAN_MESSAGE");
        Localization::String szSummary = Localization::Lookup(
            "LOC_NOTIFICATION_HERO_LOW_LIFESPAN_SUMMARY");
        szSummary << kHero.GetClassDefinition()->GetName();
        szSummary << m_iLowLifespanThreshold;
        Reporting::Notification::Send(pkUnit->GetOwner(),
            0xf5ed3caau, pkUnit->GetLocation(), szMessage, szSummary);
        return;
    }
    HeroClassTypes eHeroClass = kHero.GetClass();
    Context::Globals::GetGame()->GetSignals().OnHeroExpired.Dispatch(pkUnit, eHeroClass);
    SendHeroExpiredNotifications(*pkUnit, pkUnit->GetLocation(), false);
    LogEvent(eHeroClass, pkUnit->GetOwner(), String::Basic("Lifespan expired"));
}

void HeroesManager::CreateHeroAntiquitySite(const PlayerTypes eActingPlayer,
                                             const Unit::Hero& kHero,
                                             const PlotCoord& kLocation) {
    if (!kHero.IsHero())
        return;
    const auto* pkHeroInfo = kHero.GetClassDefinition();
    if (!pkHeroInfo || !pkHeroInfo->GetArtifactGreatWorkType())
        return;
    const Map::Instance* const pMap = Context::Globals::GetMap();
    PlotCoord kAntiquitySiteLocation(kLocation);
    Utilities::WeightedVector<int, 1> aWeightedValidLocations;
    pMap->IterateNeighbors(kLocation, 10,
        [&pMap, &kLocation, &aWeightedValidLocations](const Map::Plot::Instance* pkPlot) {
            if (pkPlot->IsImpassable() || pkPlot->IsMountain() || pkPlot->IsWater() ||
                pkPlot->IsCity() || pkPlot->GetResourceType() != ResourceTypes(-1))
                return;
            const int iDistance = pMap->GetPlotDistance(kLocation, pkPlot->GetLocation());
            aWeightedValidLocations.push_back(pkPlot->GetIndex(), std::max(0, 10 - iDistance));
        });

    if (aWeightedValidLocations.size() > 0) {
        auto kRandomNumber = fastdelegate::MakeDelegate(
            Context::Globals::GetGame(), &Game::Instance::GetRandNum);
        int iPlotIndex = aWeightedValidLocations.ChooseByWeight(
            &kRandomNumber,
            "[HeroesManager::CreateHeroAntiquitySite] Choosing Weighted Hero Antiquity Plot");
        const auto* pkPlot = pMap->GetPlot(iPlotIndex);
        if (pkPlot)
            kAntiquitySiteLocation = pkPlot->GetLocation();
    }

    auto& kArchaeology = Game::Archaeology::Edit();
    if (!kArchaeology.CreateCustomAntiquitySite(
            Game::ArtifactType::HERO_DIED, eActingPlayer, kAntiquitySiteLocation))
        return;
    Map::Plot::Instance* pkPlot = Context::Globals::EditMap()->EditPlot(kAntiquitySiteLocation);
    if (pkPlot)
        pkPlot->EditDynamicProperties().SetVariant(0x311d2410u,
            pkHeroInfo->GetArtifactGreatWorkTypeHash());
}

void HeroesManager::OnUnitDestroyed(Unit::Instance* pkUnit) {
    if (!pkUnit || !pkUnit->IsHero())
        return;
    const UnitTypes eUnitType = pkUnit->GetType();
    if (eUnitType == UnitTypes(-1))
        return;
    const PlotCoord& kLocation = pkUnit->GetLocation();
    const PlayerTypes eOwner = pkUnit->GetOwner();
    Player::Instance& kPlayer = Context::Globals::GetPlayer(eOwner);
    const Unit::Hero kHero = pkUnit->GetHero();
    const int iNumAppearances = kPlayer.GetStats().GetNumUnitsConstructed(eUnitType);
    if (iNumAppearances == 1) {
        CreateHeroEpicGreatWork(eOwner, kHero, kLocation);
        CreateHeroAntiquitySite(eOwner, kHero, kLocation);
    }
    const Player::CityID& kOriginCityID = kHero.GetOriginCityID();
    if (!kOriginCityID.IsValid())
        return;
    City::Instance* pkEditCity = City::CManager::EditCity(kOriginCityID);
    if (pkEditCity && !pkEditCity->GetGold().IsUnitFaithPurchaseEnabled(eUnitType))
        pkEditCity->EditGold().SetUnitFaithPurchaseEnabled(eUnitType, true);
}

Player::CityID HeroesManager::GetHeroOriginCityID(const HeroClassTypes eHeroClassType) const {
    if (eHeroClassType == HeroClassTypes(-1))
        return Player::CityID();
    const PlayerTypes eClaimPlayer = GetHeroClaimPlayer(eHeroClassType);
    if (eClaimPlayer == PlayerTypes(-1))
        return Player::CityID();
    Player::Manager& players = Player::Manager::GetInstance();
    const Player::Instance* player = players.GetValidPlayer(eClaimPlayer);
    if (!player)
        return Player::CityID();
    for (const City::Instance& city : player->GetCities()) {
        const auto* claimedHero = city.GetDynamicProperties().FindVariant(0x64a77ab9u);
        if (claimedHero && static_cast<int>(*claimedHero) == static_cast<int>(eHeroClassType))
            return city.GetComponentID();
    }
    return Player::CityID();
}

FixedPoint HeroesManager::CalculateLoyaltyChangePerTurn(
    const City::Instance& kCity, const Unit::Instance* pUnit) const {
    if (!pUnit)
        return FixedPoint(0);
    const auto* map = Context::Globals::GetMap();
    if (!map || !IsAllowedToUse(pUnit->GetOwner()) || !pUnit->IsHero())
        return FixedPoint(0);
    const auto* heroClass = pUnit->GetHero().GetClassDefinition();
    if (!heroClass)
        return FixedPoint(0);
    const int loyaltyRange = heroClass->GetProperty(0x11953d5cu);
    const int loyaltyChange = heroClass->GetProperty(0x86fe4a9du);
    if (loyaltyRange <= 0 || loyaltyChange == 0)
        return FixedPoint(0);
    if (map->GetPlotDistance(pUnit->GetLocation(), kCity.GetLocation()) > loyaltyRange)
        return FixedPoint(0);
    return FixedPoint(loyaltyChange);
}

void HeroesManager::Initialize(Game::IInstance* parent) {
    m_pkParent = parent;
    m_syncArchive.SetID(Player::ComponentID(PlayerTypes::NO_PLAYER, 0,
        Player::ComponentID::GAME_HEROESMANAGER).GetBits());
    HeroesManager::Reset();
    SubscribeToSignals();
    InitializeLogging();
}

void HeroesManager::InitializeLogging() {
    ::String::Basic statsHeader(
        "Turn, PlayerIndex, Control, HeroesDiscovered, HeroesClaimed, HeroesRecalled, DiscoveryOrder");
    Context::Globals::GetLogging()->SetLogFileName(
        0x5ed607b8u, L"Game_HeroesManager_PlayerStats.csv", 0, statsHeader.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(0x5ed607b8u, true);

    statsHeader = "Turn, Hero, Discoveries, Appearances";
    Context::Globals::GetLogging()->SetLogFileName(
        0x3eb5a126u, L"Game_HeroesManager_HeroStats.csv", 0, statsHeader.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(0x3eb5a126u, true);

    ::String::Basic eventsHeader("Turn, Player, Hero, Event");
    Context::Globals::GetLogging()->SetLogFileName(
        0x6f716dadu, L"Game_HeroesManager_Events.csv", 0, eventsHeader.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(0x6f716dadu, true);
}

void HeroesManager::Uninitialize() {
    m_syncArchive.SetID(0xffffffffu);
    m_abHeroClaimPlayers.edit().clear();
    m_abValidHeroClasses.edit().clear();
    UnsubscribeFromSignals();
}

// Linux XP2 RVA 0x2654b80
GameCore::Game::HeroesManager & HeroesManager::Edit() {
    return *static_cast<HeroesManager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2654ba0
void HeroesManager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x2656090
const GameCore::Game::Instance * HeroesManager::GetParent() const {
    return static_cast<Game::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x26560a0
GameCore::Game::Instance * HeroesManager::EditParent() {
    return static_cast<Game::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x2656770
PlayerTypes HeroesManager::GetHeroClaimPlayer(const HeroClassTypes eHeroClassType) const {
    if (static_cast<int>(eHeroClassType) < 0)
        return PlayerTypes(-1);
    const auto& claimPlayers = m_abHeroClaimPlayers.get();
    if (static_cast<int>(claimPlayers.size()) <= static_cast<int>(eHeroClassType))
        return PlayerTypes(-1);
    return PlayerTypes(claimPlayers[static_cast<uint>(eHeroClassType)]);
}

// Linux XP2 RVA 0x26567b0
void HeroesManager::OnGameStarted() {
    RebuildValidHeroClasses();
}

// Linux XP2 RVA 0x2657010
void HeroesManager::OnCityConquered(const PlayerTypes, const City::Instance* pkCity) {
    if (!pkCity)
        return;
    RebuildValidHeroClasses();
    const auto* pkCityHeroClaimedProp = pkCity->GetDynamicProperties().FindVariant(0x64a77ab9u);
    if (!pkCityHeroClaimedProp)
        return;
    const HeroClassTypes eHeroClass = static_cast<HeroClassTypes>(static_cast<int>(*pkCityHeroClaimedProp));
    if (eHeroClass == HeroClassTypes(-1))
        return;
    const PlayerTypes eHeroClaimPlayer = GetHeroClaimPlayer(eHeroClass);
    if (pkCity->GetOwner() != eHeroClaimPlayer)
        return;
    const Player::Instance* pkPlayer = Player::Manager::GetInstance().GetValidPlayer(eHeroClaimPlayer);
    if (pkPlayer->GetHeroes().IsHeroUnitAlive(eHeroClass))
        return;
    const UnitTypes eUnitType = GetHeroClassUnitType(eHeroClass);
    if (pkCity->GetGold().IsUnitFaithPurchaseEnabled(eUnitType))
        return;
    City::Instance* pkEditCity = City::CManager::EditCity(pkCity->GetComponentID());
    pkEditCity->EditGold().SetUnitFaithPurchaseEnabled(eUnitType, true);
}

// Linux XP2 RVA 0x26572d0
void HeroesManager::OnPlayerChangedEra(const PlayerTypes ePlayer, const EraTypes, const EraTypes) {
    auto& players = Player::Manager::EditInstance();
    if (auto* player = players.EditValidPlayer(ePlayer))
        player->EditHeroes().RebuildHeroDiscoveryOrder();
}

// Linux XP2 RVA 0x2657300
void HeroesManager::OnTechnologyResearched(Player::Instance* pkPlayer, const TechTypes) {
    if (pkPlayer)
        pkPlayer->EditHeroes().RebuildHeroDiscoveryOrder();
}

// Linux XP2 RVA 0x2657320
void HeroesManager::OnDistrictConstructed(District::Instance* pkDistrict, bool) {
    auto& players = Player::Manager::EditInstance();
    if (auto* player = players.EditValidPlayer(pkDistrict->GetOwner()))
        player->EditHeroes().RebuildHeroDiscoveryOrder();
}

// Linux XP2 RVA 0x2657560
void HeroesManager::OnFindWonder(const PlayerTypes ePlayer, const FeatureTypes eNaturalWonderFeature, PlotCoord) {
    if (ePlayer == PlayerTypes(-1) || eNaturalWonderFeature == FeatureTypes(-1))
        return;
    Player::Instance& player = Context::Globals::GetPlayer(ePlayer);
    if (player.IsMajor())
        player.EditHeroes().NaturalWonderAttemptDiscoverHero(eNaturalWonderFeature, false);
}

// Linux XP2 RVA 0x26575b0
void HeroesManager::OnFindNewContinent(const PlayerTypes ePlayer, const ContinentTypes eContinent) {
    if (ePlayer == PlayerTypes(-1) || eContinent == ContinentTypes(-1))
        return;
    Player::Instance& player = Context::Globals::GetPlayer(ePlayer);
    if (player.IsMajor())
        player.EditHeroes().NewContinentAttemptDiscoverHero(eContinent, false);
}

// Linux XP2 RVA 0x2657a00
void HeroesManager::LogEvent(HeroClassTypes eHeroClass, PlayerTypes ePlayer, ::String::Basic sEvent) const {
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0x6f716dadu);
    if (!log || !log->IsEnabled() || !GetParent()) return;
    const auto* definition = Definitions::GetHeroClassDefinitions().At(static_cast<uint>(eHeroClass));
    const char* name = definition ? definition->GetName() : "None";
    const int gameTurn = GetParent()->GetCurrentGameTurn();
    ::String::Basic text("");
    text.Format("%d, %i, %s, %s", gameTurn, ePlayer, Localization::Lookup(name).toUTF8(), sEvent.c_str());
    log->MessageV(text.c_str());
}

// Linux XP2 RVA 0x26585d0
void HeroesManager::OnPlayerGaveInfluenceToken(Player::Instance* pkFromPlayer,
                                               Player::Instance* pkToPlayer,
                                               int iTokensReceived) {
    if (pkFromPlayer && pkToPlayer && iTokensReceived > 0 && pkFromPlayer->IsMajor())
        pkFromPlayer->EditHeroes().InfluenceCityStateAttemptDiscoverHero(pkToPlayer, false);
}

// Linux XP2 RVA 0x2658620
UnitTypes HeroesManager::GetHeroClassUnitType(const HeroClassTypes eHeroClass) {
    if (eHeroClass == HeroClassTypes(-1))
        return UnitTypes(-1);
    const auto* heroClass = Definitions::GetHeroClassDefinitions().At(static_cast<uint>(eHeroClass));
    return heroClass ? UnitTypes(heroClass->GetUnitReference()->GetCollectionIndex()) : UnitTypes(-1);
}

// Linux XP2 RVA 0x2658660
bool HeroesManager::CanResurrectKill(const Unit::Instance* pkHeroUnit, const Unit::Instance* pkVictimUnit) {
    if (!pkHeroUnit || !pkVictimUnit)
        return false;
    if (pkHeroUnit->GetDomain() != pkVictimUnit->GetDomain() ||
        pkVictimUnit->IsHero() || pkVictimUnit->IsGreatPerson())
        return false;
    const auto* pkUnitInfo = pkVictimUnit->GetDefinition();
    if (pkUnitInfo) {
        const auto* pkPromotionClass = pkUnitInfo->GetPromotionClassReference();
        if (pkPromotionClass) {
            const uint uiPromotionClassHash = pkPromotionClass->GetTypeHash();
            if (uiPromotionClassHash == 0xf3d8b4e2u || uiPromotionClassHash == 0x0d3ca786u)
                return false;
        }
    }
    return true;
}

// Linux XP2 RVA 0x2658c00
bool HeroesManager::IsHeroUnitSpawnAtHolySite(GameCore::UnitTypes) const {
    return false;
}

// Linux XP2 RVA 0x2658c10
bool HeroesManager::CanTrain(const City::Instance& kCity, const UnitTypes eUnit,
                             const bool bIsExclusionTest,
                             City::Operations::ResultsType* pkResults) const {
    const HeroClassTypes eHeroClassType = GetUnitHeroClassType(eUnit);
    if (eHeroClassType == HeroClassTypes(-1))
        return true;
    const PlayerTypes eClaimPlayer = GetHeroClaimPlayer(eHeroClassType);
    if (eClaimPlayer == PlayerTypes(-1))
        return false;
    const auto* claimedHero = kCity.GetDynamicProperties().FindVariant(0x64a77ab9u);
    if (!claimedHero || static_cast<int>(*claimedHero) != static_cast<int>(eHeroClassType))
        return false;
    if (kCity.GetOwner() != eClaimPlayer || !kCity.GetGold().IsUnitFaithPurchaseEnabled(eUnit))
        return false;
    const Player::Instance& player = Context::Globals::GetPlayer(eClaimPlayer);
    const EraTypes eCurrentEra = player.GetHeroes().GetCurrentEra();
    const EraTypes eLastAppearanceEra = player.GetHeroes().GetHeroLastAppearanceEra(eHeroClassType);
    if (eLastAppearanceEra != EraTypes(-1) && eCurrentEra != EraTypes(-1) &&
        eCurrentEra == eLastAppearanceEra) {
        const bool bCanTrainNow = bIsExclusionTest;
        if (!bCanTrainNow && pkResults) {
            const Localization::String message =
                Localization::Lookup("LOC_CAN_TRAIN_FAILURE_SAME_ERA");
            Reporting::AddString(*pkResults, 0x87150719u, message);
        }
        return bCanTrainNow;
    }
    return true;
}

// Linux XP2 RVA 0x2658d70
void HeroesManager::SetHeroClaimPlayer(const HeroClassTypes eHeroClassType, const PlayerTypes ePlayerType) {
    if (static_cast<int>(eHeroClassType) < 0)
        return;
    const auto& oldClaimPlayers = m_abHeroClaimPlayers.get();
    if (static_cast<int>(oldClaimPlayers.size()) <= static_cast<int>(eHeroClassType))
        return;
    auto& claimPlayers = m_abHeroClaimPlayers.edit();
    claimPlayers[static_cast<uint>(eHeroClassType)] = static_cast<int>(ePlayerType);
    Player::Instance& player = Context::Globals::EditPlayer(ePlayerType);
    player.EditHeroes().RegisterClaimData(eHeroClassType);
}

// Linux XP2 RVA 0x2659a30
bool HeroesManager::CanAdvanceProject(const City::Instance& kCity, const ProjectTypes eProject,
                                      bool, City::Operations::ResultsType*) const {
    const HeroClassTypes eHeroClassType = GetProjectHeroClass(eProject);
    if (eHeroClassType == HeroClassTypes(-1))
        return true;
    if (!IsAllowedToUse(kCity.GetOwner()) ||
        kCity.GetDynamicProperties().FindVariant(0x64a77ab9u))
        return false;
    const auto* heroClass = Definitions::GetHeroClassDefinitions().At(static_cast<uint>(eHeroClassType));
    if (!heroClass)
        return false;
    const auto* unit = heroClass->GetUnitReference();
    if (!unit)
        return false;
    const DomainTypes eDomain = Definition::Utility::NameToDomainType(unit->GetDomainHash());
    if (!kCity.CanBuildUnitsOfDomain(eDomain))
        return false;
    const Player::Instance& player = Context::Globals::GetPlayer(kCity.GetOwner());
    if (player.IsAI()) {
        if (!player.GetHeroes().CanAIClaimHeroNow(eHeroClassType)) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2659c60
bool HeroesManager::CanStartCommand(const uint32 uiCommandHash, const Unit::Instance* pkUnit,
                                    const Unit::Commands::Command&, bool,
                                    Unit::Commands::ResultsType*) {
    if (!pkUnit || pkUnit->IsDelayedDeath())
        return false;
    if (pkUnit->IsHuman() && pkUnit->GetActivityType() != UnitActivityTypes::ACTIVITY_AWAKE)
        return false;
    const Unit::Hero& hero = pkUnit->GetHero();
    if (!hero.IsHero())
        return false;
    const auto* heroClass = hero.GetClassDefinition();
    for (const auto* command : Definitions::GetHeroClassUnitCommandDefinitions()) {
        if (command->GetUnitCommandTypeHash() != uiCommandHash ||
            command->GetHeroClassReference() != heroClass)
            continue;
        if (!command->IsPassive().IsValid())
            return true;
        return !command->IsPassive().Get();
    }
    return false;
}

// Linux XP2 RVA 0x2659d70
void HeroesManager::OnCityBuildingOverrideAdded(City::Instance& kCity, const BuildingTypes eOldBuilding,
                                                const BuildingTypes eNewBuilding) const {
    Localization::String szOldBuildingName;
    if (!kCity.EditBuildings().GetBuildingNameOverride(eOldBuilding, szOldBuildingName))
        return;
    const auto* pkCityHeroClaimedProp = kCity.GetDynamicProperties().FindVariant(0x64a77ab9u);
    if (!pkCityHeroClaimedProp)
        return;
    const HeroClassTypes eCityHeroClaimed = static_cast<HeroClassTypes>(static_cast<int>(*pkCityHeroClaimedProp));
    if (eCityHeroClaimed == HeroClassTypes(-1))
        return;
    const auto* pkHeroInfo = Definitions::GetHeroClassDefinitions().At(static_cast<uint>(eCityHeroClaimed));
    const auto* pkNewBuildingInfo = Definitions::GetBuildingDefinitions().At(static_cast<uint>(eNewBuilding));
    Localization::String szBuildingName = Localization::Lookup("LOC_BUILDING_NAME_FOR_HERO");
    szBuildingName << pkNewBuildingInfo->GetName();
    szBuildingName << pkHeroInfo->GetName();
    kCity.EditBuildings().SetBuildingNameOverride(eNewBuilding, szBuildingName);
}

} // namespace GameCore::Game
