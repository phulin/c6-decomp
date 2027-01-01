#include <EASTL/vector.h>

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClassProgression.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClassUnitCommand.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_MODE.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"

#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"

#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ILogging.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"

#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"

#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"

#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"

#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"

#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"

#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP2.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.h"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"

#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"

#include "CivTech/Libs/Math/Common/Math_Hex.h"

#include "WIP/ASL.Shared/Public/Emu/MSVC/ASL.MSVCXhash2012.h"

#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_map"

#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_set"

#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_BlockAllocator.h"

#include "CivTech/Libs/Types/Types_HashTable.h"

#include "CivTech/Libs/Types/Types_BitField.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.h"

#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"

#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"

#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"

#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"

#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"

#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

namespace Serialization {

static const int CurrentVersion = 3;

} // namespace Serialization

namespace GameCore {

 extern YieldTypes YIELD_GOLD;

 extern YieldTypes YIELD_FAITH;

 extern GreatWorkObjectTypes GREATWORKOBJECT_HERO;

 extern GreatWorkSlotTypes GREATWORKSLOT_HERO;

} // namespace GameCore

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"

#include "Civ6/Src/GameCore/Shared/Serialization_STL.h"

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesArray.h"

#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"

#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"

namespace Serialization {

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

namespace GameCore::Game {

void HeroesManager::InitializePostLoad() {
    RebuildValidHeroClasses();
    ValidatePlayerHeroDiscoveryOrders(false);
}

void HeroesManager::ValidatePlayerHeroDiscoveryOrders(const bool bForceRebuild) {
    Player::Manager& kPlayerManager = Player::Manager::EditInstance();
    for (const PlayerTypes ePlayer : kPlayerManager.GetAliveMajorIDs()) {
        Player::Instance* pkPlayer = kPlayerManager.EditValidPlayer(ePlayer);
        if (pkPlayer) {
            if (bForceRebuild || pkPlayer->GetHeroes().GetDiscoveryOrder().size() == 0) {
                pkPlayer->EditHeroes().RebuildHeroDiscoveryOrder();
            }
        }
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

// Linux XP2 RVA 0x2659bf0
int HeroesManager::GetHeroClassBaseCharges(const HeroClassTypes eHeroClassType) {
    if (eHeroClassType == HeroClassTypes::NO_HERO_CLASS) {
        return 0;
    }

    int iCharges = 0;
    const Definition::HeroClass* const pkHeroInfo =
        Definitions::GetHeroClassDefinitions().At(static_cast<uint>(eHeroClassType));
    if (!pkHeroInfo) return 0;

    const Definition::Unit* const pkHeroUnitInfo = pkHeroInfo->GetUnitReference();
    if (!pkHeroUnitInfo) return 0;

    const Definition::Unit_MODE* const pkUnitModeInfo =
        Definitions::GetUnit_MODEDefinitions().Find(pkHeroUnitInfo->GetTypeHash());
    if (pkUnitModeInfo != nullptr) {
        iCharges = pkUnitModeInfo->GetActionCharges();
    }

    return iCharges;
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

// Linux XP2 RVA 0x2656f70
void HeroesManager::OnEncounterUnit(const PlayerTypes ePlayer, const UnitTypes eEncounteredUnitType) {
    if (eEncounteredUnitType == UnitTypes::NO_UNIT) {
        return;
    }

    HeroClassTypes eUnitHeroClass = GetUnitHeroClassType(eEncounteredUnitType);
    if (eUnitHeroClass == HeroClassTypes::NO_HERO_CLASS) {
        return;
    }

#ifndef _MSC_VER
    Player::Instance& kPlayer = Context::Globals::GetPlayer(ePlayer);
    if (!kPlayer.IsMajor()) {
        return;
    }

#endif
    Player::Instance* pkPlayer = Player::Manager::EditInstance().EditValidPlayer(ePlayer);
    if (!pkPlayer) return;
#ifdef _MSC_VER
    if (!pkPlayer->IsMajor()) {
        return;
    }
#endif

    if (!pkPlayer->GetHeroes().IsHeroDiscovered(eUnitHeroClass)) {
        pkPlayer->EditHeroes().DiscoverHeroOnEncounter(eUnitHeroClass);
    }
}

void HeroesManager::OnUnitTriggerGoodyHut(const Unit::Instance* pkUnit, const GoodyHutTypes eGoodyHut) {
    if (eGoodyHut == GoodyHutTypes(-1) || !pkUnit)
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
        C6_GAME_FILE(R"(Shared\Base\Game_HeroesManager.cpp)", "Shared/Base/Game_HeroesManager.cpp"),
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
    const float fMinorsCount = static_cast<float>(Player::Manager::Get().GetAliveMinorsCount());
    const float fMajorsCount = static_cast<float>(Player::Manager::Get().GetAliveMajorsCount());
    const float fCityStateRatio = fMinorsCount / fMajorsCount;
    for (auto* const pkHeroClassInfo : Definitions::GetHeroClassDefinitions()) {
        bool bValid = true;
        const Data::TypedVariant* pkCityStateRatioProp = pkHeroClassInfo->FindProperty(0xab9cc543u);
        if (pkCityStateRatioProp != nullptr) {
            const float fRequiredCityStateRatio = *pkCityStateRatioProp;
            if (fRequiredCityStateRatio > fCityStateRatio) bValid = false;
        }
        m_abValidHeroClasses.edit()[pkHeroClassInfo->GetCollectionIndex()] = bValid;
    }
}

// Linux XP2 RVA 0x26586f0
void HeroesManager::ResurrectKill(const Unit::Instance* pkHeroUnit,
                                  const Unit::Instance* pkVictimUnit,
                                  const PlotCoord& kLocation,
                                  const int iPreCombatDamage) {
    if (!pkHeroUnit) return;
    if (!pkHeroUnit->IsHero()) return;
    if (!pkVictimUnit) return;

    bool bResurrectKill = pkHeroUnit->GetDynamicProperties().GetVariant(0xf989c41bu);
    if (!bResurrectKill) {
        return;
    }

    Player::Instance& kPlayer = Context::Globals::GetPlayer(pkHeroUnit->GetOwner());

    Unit::InitializationParameters kUnitParams;
    UnitTypes eUnitType = pkVictimUnit->GetType();
    Unit::Instance* pkNewUnit = Unit::Manager::Edit().InitUnit(&kPlayer, eUnitType, PlotCoord());

    bool bRestoreDamage = false;
    const Definition::Unit* const pZombieInfo = Definitions::GetUnitDefinitions().Find("UNIT_MODE_ZOMBIE");
    if (pZombieInfo != nullptr) {
        if (static_cast<UnitTypes>(pZombieInfo->GetCollectionIndex()) == eUnitType) {
            bRestoreDamage = true;
        }
    }

    if (pkNewUnit) {
        Unit::Placement::Set(pkNewUnit, kLocation, 0, 0);
        if (bRestoreDamage && iPreCombatDamage >= 0) {
            pkNewUnit->SetDamage(iPreCombatDamage);
        }

        Unit::Manager::Edit().RestoreMovement(pkNewUnit);
        kPlayer.EditStats().UnitConstructed(pkNewUnit);
    }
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

// Linux XP2 RVA 0x2658020
void HeroesManager::CreateHeroAntiquitySite(const PlayerTypes eActingPlayer,
                                             const Unit::Hero& kHero,
                                             const PlotCoord& kLocation) {
    if (!kHero.IsHero()) return;
    const Definition::HeroClass* const pkHeroInfo = kHero.GetClassDefinition();
    if (!pkHeroInfo) return;

    if (pkHeroInfo->GetArtifactGreatWorkType() == nullptr) {
        return;
    }

    const Map::Instance* const pMap = Context::Globals::GetMap();
    const int iRange = 10;
    PlotCoord kAntiquitySiteLocation = kLocation;

    Utilities::WeightedVector<int, 1> aWeightedValidLocations;
    auto fResourceCheck = [&](const Map::Plot::Instance* pkPlot) {
        if (pkPlot->IsImpassable() || pkPlot->IsMountain() || pkPlot->IsWater() ||
            pkPlot->IsCity() || pkPlot->GetResourceType() != ResourceTypes(-1))
            return;
        const int iDistance = pMap->GetPlotDistance(kLocation, pkPlot->GetLocation());
        aWeightedValidLocations.push_back(pkPlot->GetIndex(), std::max(0, iRange - iDistance));
    };

    pMap->IterateNeighbors(kLocation, iRange, fResourceCheck);
    if (aWeightedValidLocations.size() > 0) {
        auto fcn = fastdelegate::MakeDelegate(Context::Globals::GetGame(), &Game::Instance::GetRandNum);
        int iPlotIndex = aWeightedValidLocations.ChooseByWeight(
            &fcn, "[HeroesManager::CreateHeroAntiquitySite] Choosing Weighted Hero Antiquity Plot");
        const Map::Plot::Instance* pPlot = pMap->GetPlot(iPlotIndex);
        if (pPlot) {
            kAntiquitySiteLocation = pPlot->GetLocation();
        }
    }

    Archaeology& kArchaeology = Archaeology::Edit();
    if (!kArchaeology.CreateCustomAntiquitySite(ArtifactType::HERO_DIED, eActingPlayer, kAntiquitySiteLocation)) {
        return;
    }

    Map::Plot::Instance* pkPlot = Context::Globals::EditMap()->EditPlot(kAntiquitySiteLocation);
    if (!pkPlot) return;

    pkPlot->EditDynamicProperties().SetVariant(0x311d2410u, pkHeroInfo->GetArtifactGreatWorkTypeHash());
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

// Linux XP2 RVA 0x2658dd0
Player::CityID HeroesManager::GetHeroOriginCityID(const HeroClassTypes eHeroClassType) const {
    if (eHeroClassType == HeroClassTypes::NO_HERO_CLASS) {
        return Player::CityID();
    }

    const PlayerTypes eClaimPlayer = GetHeroClaimPlayer(eHeroClassType);
    if (eClaimPlayer != PlayerTypes::NO_PLAYER) {
        const Player::Instance* const pkPlayer = Player::Manager::GetInstance().GetValidPlayer(eClaimPlayer);
        if (pkPlayer) {
            for (const City::Instance& kCity : pkPlayer->GetCities()) {
                const Data::TypedVariant* pkHeroClaimedProp = kCity.GetDynamicProperties().FindVariant(0x64a77ab9u);
                if (pkHeroClaimedProp != nullptr) {
                    HeroClassTypes eCityClaimedHeroClass = static_cast<HeroClassTypes>(static_cast<int>(*pkHeroClaimedProp));
                    if (eCityClaimedHeroClass == eHeroClassType) {
                        return kCity.GetComponentID();
                    }
                }
            }
        }
    }

    return Player::CityID();
}

// Linux XP2 RVA 0x2659b00
FixedPoint HeroesManager::CalculateLoyaltyChangePerTurn(
    const City::Instance& kCity, const Unit::Instance* pUnit) const {
    if (!pUnit) return 0;
    const Map::Instance* const pkMap = Context::Globals::GetMap();
    if (!pkMap) return 0;

    if (!IsAllowedToUse(pUnit->GetOwner())) {
        return 0;
    }
    if (!pUnit->IsHero()) {
        return 0;
    }

    const Definition::HeroClass* const pkHeroClassInfo = pUnit->GetHero().GetClassDefinition();
    if (!pkHeroClassInfo) {
        return 0;
    }

    int iLoyaltyRange = pkHeroClassInfo->GetProperty(0x11953d5cu);
    int iLoyaltyChange = pkHeroClassInfo->GetProperty(0x86fe4a9du);
    if (iLoyaltyRange > 0 && iLoyaltyChange != 0) {
        int iDist = pkMap->GetPlotDistance(pUnit->GetLocation(), kCity.GetLocation());
        if (iDist <= iLoyaltyRange) {
            return iLoyaltyChange;
        }
    }

    return 0;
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

// Linux XP2 RVA 0x2654c90
HeroesManager::HeroesManager()
    : GameCore::Game::Component::IInstance(),
      m_syncArchive(*this, AutoVariableString("Game::HeroesManager"), AutoVariable::GetSyncManager()),
      m_abHeroClaimPlayers(AutoVariableString("m_abHeroClaimPlayers"), m_syncArchive),
      m_abValidHeroClasses(AutoVariableString("m_abValidHeroClasses"), m_syncArchive),
      m_iLowLifespanThreshold(10),
      m_uiGoodyHutImprovementHash(Utilities::MakeHash("IMPROVEMENT_GOODY_HUT")) {}

// Linux XP2 RVA 0x2656090
const GameCore::Game::Instance * HeroesManager::GetParent() const {
    return static_cast<Game::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x26560a0
GameCore::Game::Instance * HeroesManager::EditParent() {
    return static_cast<Game::Instance*>(m_pkParent);
}

} // namespace GameCore::Game

// XP2 looks up HeroClass definitions without an exception cleanup.
template GameCore::Definition::HeroClass* const& std::vector<GameCore::Definition::HeroClass*>::operator[](size_t) const;

namespace GameCore::Game {

HeroClassTypes HeroesManager::GetUnitHeroClassType(const UnitTypes eUnitType) {
    if (eUnitType == UnitTypes(-1))
        return HeroClassTypes(-1);
    const auto& heroClasses = Definitions::GetHeroClassDefinitions();
    for (const auto* heroClass : heroClasses) {
        const auto* unit = heroClass->GetUnitReference();
        if (unit && unit->GetCollectionIndex() == static_cast<uint>(eUnitType))
            return HeroClassTypes(heroClass->GetCollectionIndex());
    }
    return HeroClassTypes(-1);
}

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

// Linux XP2 RVA 0x2657a00
void HeroesManager::LogEvent(HeroClassTypes eHeroClass, PlayerTypes ePlayer, ::String::Basic sEvent) const {
    Interfaces::ILogFile1* pLog = Context::Globals::GetLogging()->GetLogFile(0x6f716dadu);
    if (pLog && pLog->IsEnabled() && GetParent()) {
        const Definition::HeroClass* const pkHeroInfo = Definitions::GetHeroClassDefinitions().At(static_cast<uint>(eHeroClass));
        const char* strName = pkHeroInfo ? pkHeroInfo->GetName() : "None";
        int iGameTurn = GetParent()->GetCurrentGameTurn();
        ::String::Basic sLogString("");
        sLogString.Format("%d, %i, %s, %s", iGameTurn, ePlayer, Localization::Lookup(strName).toUTF8(), sEvent.c_str());
        pLog->MessageV(sLogString.c_str());
    }
}

// Linux XP2 RVA 0x26567b0
void HeroesManager::OnGameStarted() {
    RebuildValidHeroClasses();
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

// Linux XP2 RVA 0x26585d0
void HeroesManager::OnPlayerGaveInfluenceToken(Player::Instance* pkFromPlayer,
                                               Player::Instance* pkToPlayer,
                                               int iTokensReceived) {
    if (pkFromPlayer && pkToPlayer && iTokensReceived > 0 && pkFromPlayer->IsMajor())
        pkFromPlayer->EditHeroes().InfluenceCityStateAttemptDiscoverHero(pkToPlayer, false);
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
    if (auto* player = Player::Manager::EditInstance().EditValidPlayer(pkDistrict->GetOwner()))
        player->EditHeroes().RebuildHeroDiscoveryOrder();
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

// Linux XP2 RVA 0x2657560
void HeroesManager::OnFindWonder(const PlayerTypes ePlayer, const FeatureTypes eNaturalWonderFeature, PlotCoord) {
    if (ePlayer == PlayerTypes(-1) || eNaturalWonderFeature == FeatureTypes(-1))
        return;
    Player::Instance& player = Context::Globals::GetPlayer(ePlayer);
    if (player.IsMajor())
        player.EditHeroes().NaturalWonderAttemptDiscoverHero(eNaturalWonderFeature, false);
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

// Linux XP2 RVA 0x26575b0
void HeroesManager::OnFindNewContinent(const PlayerTypes ePlayer, const ContinentTypes eContinent) {
    if (ePlayer == PlayerTypes(-1) || eContinent == ContinentTypes(-1))
        return;
    Player::Instance& player = Context::Globals::GetPlayer(ePlayer);
    if (player.IsMajor())
        player.EditHeroes().NewContinentAttemptDiscoverHero(eContinent, false);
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

// Linux XP2 RVA 0x2658c00
bool HeroesManager::IsHeroUnitSpawnAtHolySite(GameCore::UnitTypes) const {
    return false;
}

// Linux XP2 RVA 0x2658620
UnitTypes HeroesManager::GetHeroClassUnitType(const HeroClassTypes eHeroClass) {
    if (eHeroClass == HeroClassTypes(-1))
        return UnitTypes(-1);
    const auto* heroClass = Definitions::GetHeroClassDefinitions().At(static_cast<uint>(eHeroClass));
    return heroClass ? UnitTypes(heroClass->GetUnitReference()->GetCollectionIndex()) : UnitTypes(-1);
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
    if (!claimedHero) return false;

    const auto eCityHeroClaimed = static_cast<HeroClassTypes>(static_cast<int>(*claimedHero));
    if (eCityHeroClaimed != eHeroClassType) return false;
    if (kCity.GetOwner() != eClaimPlayer || !kCity.GetGold().IsUnitFaithPurchaseEnabled(eUnit))
        return false;
    const Player::Instance& player = Context::Globals::GetPlayer(eClaimPlayer);
    const EraTypes eCurrentEra = player.GetHeroes().GetCurrentEra();
    const EraTypes eLastAppearanceEra = player.GetHeroes().GetHeroLastAppearanceEra(eHeroClassType);
    if (eCurrentEra != EraTypes(-1) && eLastAppearanceEra != EraTypes(-1) &&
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

// Linux XP2 RVA 0x2656770
PlayerTypes HeroesManager::GetHeroClaimPlayer(const HeroClassTypes eHeroClassType) const {
    if (eHeroClassType == HeroClassTypes(-1)) return PlayerTypes(-1);

    const int iIndex = static_cast<int>(eHeroClassType);
    if (iIndex >= 0 && iIndex < static_cast<int>(m_abHeroClaimPlayers.get().size())) {
        return PlayerTypes(m_abHeroClaimPlayers.get()[iIndex]);
    }
    return PlayerTypes(-1);
}

// Linux XP2 RVA 0x2658d70
void HeroesManager::SetHeroClaimPlayer(const HeroClassTypes eHeroClassType, const PlayerTypes ePlayerType) {
    if (static_cast<int>(eHeroClassType) < 0)
        return;
    const auto& oldClaimPlayers = m_abHeroClaimPlayers.get();
    if (static_cast<int>(eHeroClassType) >= static_cast<int>(oldClaimPlayers.size()))
        return;
    auto& claimPlayers = m_abHeroClaimPlayers.edit();
    claimPlayers[static_cast<uint>(eHeroClassType)] = static_cast<int>(ePlayerType);
    Player::Instance& player = Context::Globals::EditPlayer(ePlayerType);
    player.EditHeroes().RegisterClaimData(eHeroClassType);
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
                        iFreeSlot = iSlot;
                        iNearestDistance = iDistance;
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

// Linux XP2 RVA 0x2658660
bool HeroesManager::CanResurrectKill(const Unit::Instance* pkHeroUnit, const Unit::Instance* pkVictimUnit) {
    if (!pkVictimUnit || !pkHeroUnit)
        return false;
    if (pkHeroUnit->GetDomain() != pkVictimUnit->GetDomain() ||
        pkVictimUnit->IsHero() || pkVictimUnit->IsGreatPerson())
        return false;
    const auto* pkUnitInfo = pkVictimUnit->GetDefinition();
    if (pkUnitInfo) {
        const auto* pkPromotionClass = pkUnitInfo->GetPromotionClassReference();
        if (pkPromotionClass) {
            const uint uiPromotionClassHash = pkPromotionClass->GetTypeHash();
            if (uiPromotionClassHash == 0x0d3ca786u || uiPromotionClassHash == 0xf3d8b4e2u)
                return false;
        }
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
        if (command->GetUnitCommandTypeHash() != uiCommandHash || command->GetHeroClassReference() != heroClass) continue;
        if (command->IsPassive().IsValid()) return !command->IsPassive().Get();
        return true;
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

bool HeroesManager::IsActive() {
    const auto& capabilities = Capabilities::Manager::Get();
    return capabilities.HasCapability(0x82ef2304u) != false;
}

const GameCore::Game::HeroesManager & HeroesManager::Get() {
    return *static_cast<const HeroesManager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

HeroesManager::~HeroesManager() = default;

} // namespace GameCore::Game
