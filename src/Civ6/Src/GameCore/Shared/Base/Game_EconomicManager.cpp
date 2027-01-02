#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"

#include <EASTL/vector.h>

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_ImprovementType.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_MODE.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"

#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ILogging.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"

#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"

#include "Civ6/Src/GameCore/Core/Common/Improvement_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"

#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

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

#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"

#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"

#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"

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

#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"

#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"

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

#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"

#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"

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

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"

#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"

#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"

#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"

#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"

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

#include <algorithm>

#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"

#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"

namespace Serialization {

static const int CurrentVersion = 2;

} // namespace Serialization

namespace GameCore {

extern GreatWorkObjectTypes GREATWORKOBJECT_PRODUCT;

extern GreatWorkSlotTypes GREATWORKSLOT_PRODUCT;

} // namespace GameCore

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"

#include "Civ6/Src/GameCore/Shared/Serialization_STL.h"

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesArray.h"

#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"

namespace Serialization {

// Linux XP2 RVA 0x2646140
OStream& operator<<(OStream& stream, const GameCore::Game::Economic::ResourceMonopolySummary& value) {
    stream << CurrentVersion;
    stream << value.m_ePlayer;
    stream << value.m_iResourceAmount;
    return stream;
}

// Linux XP2 RVA 0x2646180
IStream& operator>>(IStream& stream, GameCore::Game::Economic::ResourceMonopolySummary& value) {
    int version;
    stream >> version;
    stream >> value.m_ePlayer;
    stream >> value.m_iResourceAmount;
    return stream;
}

// Linux XP2 RVA 0x26461c0
OStream& operator<<(OStream& stream, const GameCore::Game::Economic::PlayerIndustry& value) {
    stream << CurrentVersion;
    stream << value.m_ePlayer;
    stream << value.m_eResource;
    stream << value.m_bDisabled;
    return stream;
}

// Linux XP2 RVA 0x2646210
IStream& operator>>(IStream& stream, GameCore::Game::Economic::PlayerIndustry& value) {
    int version;
    stream >> version;
    stream >> value.m_ePlayer;
    stream >> value.m_eResource;
    ReadVersioned(stream, value.m_bDisabled, version, 2, false);
    return stream;
}

// Linux XP2 RVA 0x2646280
OStream& operator<<(OStream& stream, const GameCore::Game::Economic::PlayerCorporation& value) {
    stream << CurrentVersion;
    stream << value.m_ePlayer;
    stream << value.m_eResource;
    stream << value.m_bDisabled;
    stream << value.m_kLocation;
    stream << value.m_sName;
    return stream;
}

// Linux XP2 RVA 0x26462e0
IStream& operator>>(IStream& stream, GameCore::Game::Economic::PlayerCorporation& value) {
    int version;
    stream >> version;
    stream >> value.m_ePlayer;
    stream >> value.m_eResource;
    ReadVersioned(stream, value.m_bDisabled, version, 2, false);
    ReadVersioned(stream, value.m_kLocation, version, 2, GameCore::PlotCoord());
    ReadVersioned(stream, value.m_sName, version, 2, String::Base<String::UTF8>::EmptyString);
    return stream;
}

// Linux XP2 RVA 0x26463a0
OStream& operator<<(OStream& stream, const GameCore::Game::Economic::Manager& value) {
    stream << CurrentVersion;
    stream << value.m_aPlayerControlledResources;
    stream << value.m_aResourceMonopolies;
    stream << value.m_aPlayerIndustries;
    stream << value.m_aPlayerCorporations;
    return stream;
}

} // namespace Serialization

namespace GameCore::Game::Economic {

// Linux XP2 RVA 0x2646480
GameCore::Game::Economic::Manager & Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x26464a0
void Manager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x2646520
Manager * Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_GAME_FILE(R"(Shared\Base\Game_EconomicManager.cpp)", "Shared/Base/Game_EconomicManager.cpp"),
        156, 51, 0) Manager();
}

// Linux XP2 RVA 0x2646590
Manager::Manager()
    : m_syncArchive(*this, "Game::Economic::Manager",
                    AutoVariable::GetSyncManager()),
      m_aResourceMonopolies("m_aResourceMonopolies", m_syncArchive),
      m_aPlayerControlledResources("m_aPlayerControlledResources", m_syncArchive),
      m_aPlayerIndustries("m_aPlayerIndustries", m_syncArchive),
      m_aPlayerCorporations("m_aPlayerCorporations", m_syncArchive) {
    m_syncArchive.SetID(GameCore::Player::ComponentID(
        GameCore::PlayerTypes(-1), 0, GameCore::Player::ComponentID::GAME_ECONOMIC).GetBits());
}

// Linux XP2 RVA 0x26469b0
void Manager::Initialize(GameCore::Game::IInstance * parent) {
    m_pkParent = parent;
    ::String::Basic logHeader("Turn, EventType, Resource, Amount, Player");
    Context::Globals::GetLogging()->SetLogFileName(
        GAME_ECONOMIC_LOGGING, L"Game_Economic.csv", 0, logHeader.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(GAME_ECONOMIC_LOGGING, true);
    SubscribeToSignals();
    Reset();
}

// Linux XP2 RVA 0x2646e50
void Manager::Uninitialize() {
    m_aResourceMonopolies.edit().clear();
    m_aMapResources.edit().clear();
    m_aPlayerControlledResources.edit().clear();
    m_aPlayerIndustries.edit().clear();
    m_aPlayerCorporations.edit().clear();
    UnsubscribeFromSignals();
}

// Linux XP2 RVA 0x2646f40
void Manager::Reset() {
    m_iNumResources = static_cast<int>(Definitions::GetResourceDefinitions().GetCount());
    m_aResourceMonopolies.edit().clear();
    m_aResourceMonopolies.edit().resize(static_cast<std::uint64_t>(m_iNumResources));
    m_aMapResources.edit().clear();
    m_aMapResources.edit().resize(static_cast<unsigned int>(m_iNumResources));
    m_aPlayerControlledResources.edit().clear();
    m_aPlayerControlledResources.edit().resize(64);
    for (int i = 0; i < m_aPlayerControlledResources.get().size(); ++i)
        m_aPlayerControlledResources.edit()[i].resize(static_cast<unsigned int>(m_iNumResources));
    m_aPlayerIndustries.edit().clear();
    m_aPlayerCorporations.edit().clear();
}

// Linux XP2 RVA 0x2647070
bool Manager::InitializeVisualState(GameCore::Game::Component::VisualStateSequence sequence) {
    return RestoreVisualState(sequence);
}

// Linux XP2 RVA 0x2647080
bool Manager::RestoreVisualState(GameCore::Game::Component::VisualStateSequence sequence) {
    if (IsActive()) {
        if (sequence == GameCore::Game::Component::VisualStateSequence::PostPlayer) {
            const GameCore::Map::Instance & kMap = Map::GetInstance();
            const GameCore::Definition::ResourceCollection & kResources = Definitions::GetResourceDefinitions();
            int iResourceCount;
            unsigned int iResourceHash = Utilities::MakeHash("RESOURCECLASS_LUXURY");
            int i;
            for (i = 0; i < m_iNumResources; ++i) {
                iResourceCount = kMap.GetResourceCount(static_cast<GameCore::ResourceTypes>(i));
                m_aMapResources.edit()[static_cast<unsigned int>(i)] = iResourceCount;
                if (iResourceCount <= 0) continue;
                const GameCore::Definition::Resource * resource =
                    kResources.At(static_cast<unsigned int>(i));
                if (resource->GetResourceClassTypeHash() != iResourceHash) continue;
                HandleLogging(::String::Basic("Initial Resources"),
                              static_cast<GameCore::ResourceTypes>(i), iResourceCount,
                              GameCore::PlayerTypes(-1));
            }
        }
        return true;
    }
    return false;
}

uint Manager::ms_uiComponentIndex = ~0u;

uint Manager::ms_uiComponentID = 0;

// Linux XP2 RVA 0x26472b0
void Manager::DoTurn() { RecalculateValues(); }

// Linux XP2 RVA 0x26472c0
void Manager::RecalculateValues() {
    if (!IsActive()) return;
    CalculatePlayerControlledResources();
    CalculateResourceMonopolies();
}

// Linux XP2 RVA 0x2646a50
void Manager::SubscribeToSignals() {
    if (!IsActive()) return;
    GameCore::Game::Signals & signals = Context::Globals::GetGame()->GetSignals();
    m_kOnImprovementConstructedHandle = signals.OnImprovementConstructed.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnImprovementConstructed));
    m_kOnImprovementPillagedHandle = signals.OnImprovementPillaged.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnImprovementPillaged));
    m_kOnImprovementRepairedHandle = signals.OnImprovementRepaired.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnImprovementRepaired));
    m_kOnImprovementDestroyedHandle = signals.OnImprovementDestroyed.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnImprovementDestroyed));
    m_kOnImprovementDestroyedByUnitHandle = signals.OnImprovementDestroyedByUnit.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnImprovementDestroyedByUnit));
    m_kOnTechResearchedHandle = signals.OnTechnologyResearched.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnTechResearched));
    m_kOnCityTransferredHandle = signals.OnCityTransferred.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnCityTransferred));
    m_kOnResourceVisibilityChanged = signals.OnTileResourceVisibilityChanged.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnResourceVisibilityChanged));
}

// Linux XP2 RVA 0x2647b60
void Manager::OnImprovementConstructed(
    GameCore::Map::Plot::Instance * plot,
    const GameCore::ImprovementInitializationParameters & parameters) {
    RecalculateValues();
    const auto eImprovement = parameters.m_eType;
    const GameCore::Definition::ImprovementReference& improvement = Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(eImprovement));
    if (improvement) {
        const auto& improvementModes = Definitions::GetImprovement_MODEDefinitions();
        const GameCore::Definition::Improvement_MODEReference& mode = improvementModes.Find(improvement->GetTypeHash());
        if (mode) {
            if (mode->IsIndustry()) {
                EstablishIndustry(parameters.m_eBuilder, plot->GetLocation());
                return;
            } else if (mode->IsCorporation()) {
                FoundCorporation(parameters.m_eBuilder, plot->GetLocation());
                return;
            }
        }
        const GameCore::ResourceTypes resource = plot->GetResourceType();
        if (resource != GameCore::ResourceTypes::NO_RESOURCE) {
            const GameCore::Definition::Resource * resourceInfo =
                Definitions::GetResourceDefinitions().At(static_cast<unsigned int>(resource));
            if (CanHaveIndustry(parameters.m_eBuilder, resource, nullptr)) {
                Localization::String message;
                message = Localization::Lookup("LOC_NOTIFICATION_INDUSTRY_OPPORTUNITY_MESSAGE");
                Localization::String summary;
                summary = Localization::Lookup("LOC_NOTIFICATION_INDUSTRY_OPPORTUNITY_SUMMARY");
                summary << Context::Globals::GetParameters()->INDUSTRY_NUM_REQUIRED_RESOURCES();
                ::String::Basic icon("[ICON_");
                icon.Append(resourceInfo->GetTypeName());
                icon.AppendLiteral<2>("]");
                summary << icon.c_str();
                summary << resourceInfo->GetName();
                Reporting::Notification::Send(plot->GetOwner(),
                    0xa31cad92u, plot->GetLocation(), message, summary);
            }
            if (CanHaveCorporation(parameters.m_eBuilder, resource, nullptr)) {
                const GameCore::PlayerTypes current = GetCorporationPlayer(resource);
                if (current != GameCore::PlayerTypes::NO_PLAYER) {
                    const int iCurrentOwnerControlled = GetNumControlledResources(current, resource);
                    const int iPotentialOwnerControlled = GetNumControlledResources(parameters.m_eBuilder, resource);
                    if (iCurrentOwnerControlled < iPotentialOwnerControlled) {
                        const auto* const takeoverResource = Definitions::GetResourceDefinitions().At(static_cast<unsigned int>(resource));
                        Localization::String message;
                        message = Localization::Lookup("LOC_NOTIFICATION_CORPORATION_OPPORTUNITY_TAKEOVER_MESSAGE");
                        Localization::String summary;
                        summary = Localization::Lookup("LOC_NOTIFICATION_CORPORATION_OPPORTUNITY_TAKEOVER_SUMMARY");
                        ::String::Basic icon("[ICON_");
                        icon.Append(takeoverResource->GetTypeName());
                        icon.AppendLiteral<2>("]");
                        summary << icon.c_str();
                        summary << takeoverResource->GetName();
                        Reporting::Notification::Send(parameters.m_eBuilder,
                            0x013eb5b8u, message, summary, Data::TypedVariantVectorMap(nullptr));
                    }
                } else {
                    Localization::String message;
                    message = Localization::Lookup("LOC_NOTIFICATION_CORPORATION_OPPORTUNITY_MESSAGE");
                    Localization::String summary;
                    summary = Localization::Lookup("LOC_NOTIFICATION_CORPORATION_OPPORTUNITY_SUMMARY");
                    const int iCorpControlAmount = Context::Globals::GetParameters()->CORPORATION_NUM_REQUIRED_RESOURCES();
                    summary << iCorpControlAmount;
                    ::String::Basic icon("[ICON_");
                    icon.Append(resourceInfo->GetTypeName());
                    icon.AppendLiteral<2>("]");
                    summary << icon.c_str();
                    summary << resourceInfo->GetName();
                    Reporting::Notification::Send(plot->GetOwner(),
                        0x9f2162f6u, plot->GetLocation(), message, summary);
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2648580
void Manager::OnTechResearched(GameCore::Player::Instance * player, GameCore::TechTypes tech) {
    if (!player) return;
    const unsigned int requiredIndustryTechHash = Utilities::MakeHash("TECH_CURRENCY");
    const unsigned int requiredCorporationTechHash = Utilities::MakeHash("TECH_CURRENCY");
    const GameCore::Definition::Technology * technology =
        Definitions::GetTechnologyDefinitions().At(static_cast<unsigned int>(tech));
    const GameCore::Definition::ResourceCollection & resources = Definitions::GetResourceDefinitions();
    const unsigned int luxuryHash = Utilities::MakeHash("RESOURCECLASS_LUXURY");
    if (!technology) return;
    if (technology->GetTypeHash() == requiredIndustryTechHash) {
        for (const GameCore::Definition::Resource * resource : resources) {
            if (resource->GetResourceClassTypeHash() == luxuryHash) {
                if (CanHaveIndustry(player->GetID(), static_cast<GameCore::ResourceTypes>(resource->GetCollectionIndex()), nullptr)) {
                    Localization::String message;
                    message = Localization::Lookup("LOC_NOTIFICATION_INDUSTRY_OPPORTUNITY_MESSAGE");
                    Localization::String summary;
                    summary = Localization::Lookup("LOC_NOTIFICATION_INDUSTRY_OPPORTUNITY_SUMMARY");
                    summary << Context::Globals::GetParameters()->INDUSTRY_NUM_REQUIRED_RESOURCES();
                    ::String::Basic icon("[ICON_");
                    icon.Append(resource->GetTypeName());
                    icon.AppendLiteral<2>("]");
                    summary << icon.c_str();
                    summary << resource->GetName();
                    Reporting::Notification::Send(
                        player->GetID(), 0xa31cad92u,
                        message, summary, Data::TypedVariantVectorMap(nullptr));
                }
            }
        }
    }
    if (technology->GetTypeHash() == requiredCorporationTechHash) {
        for (const GameCore::Definition::Resource * resource : resources) {
            if (resource->GetResourceClassTypeHash() == luxuryHash) {
                if (CanHaveCorporation(player->GetID(), static_cast<GameCore::ResourceTypes>(resource->GetCollectionIndex()), nullptr)) {
                    Localization::String message;
                    message = Localization::Lookup("LOC_NOTIFICATION_CORPORATION_OPPORTUNITY_MESSAGE");
                    Localization::String summary;
                    summary = Localization::Lookup("LOC_NOTIFICATION_CORPORATION_OPPORTUNITY_SUMMARY");
                    summary << Context::Globals::GetParameters()->CORPORATION_NUM_REQUIRED_RESOURCES();
                    ::String::Basic icon("[ICON_");
                    icon.Append(resource->GetTypeName());
                    icon.AppendLiteral<2>("]");
                    summary << icon.c_str();
                    summary << resource->GetName();
                    Reporting::Notification::Send(
                        player->GetID(), 0x9f2162f6u,
                        message, summary, Data::TypedVariantVectorMap(nullptr));
                }
            }
        }
    }
}

// Linux XP2 RVA 0x26481c0
void Manager::OnImprovementPillaged(GameCore::Map::Plot::Instance * plot,
                                    GameCore::ImprovementTypes improvementType) {
    RecalculateValues();
    const auto * kImprovementInfo = Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(improvementType));
    if (kImprovementInfo != nullptr && plot != nullptr) {
        const GameCore::PlayerTypes ePlayer = plot->GetOwner();
        const auto & improvementModeCollection = Definitions::GetImprovement_MODEDefinitions();
        const auto * improvementModeDef = improvementModeCollection.Find(kImprovementInfo->GetTypeHash());
        if (improvementModeDef != nullptr) {
            if (improvementModeDef->IsIndustry()) {
                DeactivateIndustry(ePlayer, plot->GetLocation());
            } else if (improvementModeDef->IsCorporation()) {
                DeactivateCorporation(ePlayer, plot->GetLocation());
            }
        }
    }
}

// Linux XP2 RVA 0x2648290
void Manager::OnImprovementRepaired(GameCore::Map::Plot::Instance * plot,
                                    GameCore::ImprovementTypes improvementType) {
    RecalculateValues();
    const auto * kImprovementInfo = Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(improvementType));
    if (kImprovementInfo != nullptr && plot != nullptr) {
        const GameCore::PlayerTypes ePlayer = plot->GetOwner();
        const auto & improvementModeCollection = Definitions::GetImprovement_MODEDefinitions();
        const auto * improvementModeDef = improvementModeCollection.Find(kImprovementInfo->GetTypeHash());
        if (improvementModeDef != nullptr) {
            if (improvementModeDef->IsIndustry()) {
                ReactivateIndustry(ePlayer, plot->GetLocation());
            } else if (improvementModeDef->IsCorporation()) {
                ReactivateCorporation(ePlayer, plot->GetLocation());
            }
        }
    }
}

// Linux XP2 RVA 0x2648360
void Manager::OnImprovementDestroyed(GameCore::Map::Plot::Instance * plot,
                                     GameCore::PlayerTypes,
                                     GameCore::ImprovementTypes improvementType, bool) {
    RecalculateValues();
    const auto * kImprovementInfo = Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(improvementType));
    if (kImprovementInfo != nullptr && plot != nullptr) {
        const GameCore::PlayerTypes ePlayer = plot->GetOwner();
        const GameCore::ResourceTypes eResource = plot->GetResourceType();
        (void)eResource;
        const auto & improvementModeCollection = Definitions::GetImprovement_MODEDefinitions();
        const auto * improvementModeDef = improvementModeCollection.Find(kImprovementInfo->GetTypeHash());
        if (improvementModeDef != nullptr) {
            if (improvementModeDef->IsIndustry()) {
                RemoveIndustry(ePlayer, plot->GetLocation());
            } else if (improvementModeDef->IsCorporation()) {
                RemoveCorporation(ePlayer, plot->GetLocation());
            }
        }
    }
}

// Linux XP2 RVA 0x2648440
void Manager::OnImprovementDestroyedByUnit(GameCore::ImprovementTypes improvementType,
                                           const GameCore::Unit::Instance * unit) {
    RecalculateValues();
    const GameCore::Definition::Improvement * improvement =
        Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(improvementType));
    if (!improvement || !unit) return;
    const GameCore::PlayerTypes player = unit->GetOwner();
    const GameCore::Map::Instance * map = Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * plot = map->GetPlot(unit->GetLocation());
    const GameCore::ResourceTypes resource = plot->GetResourceType();
    const auto & modes = Definitions::GetImprovement_MODEDefinitions();
    const GameCore::Definition::Improvement_MODE * mode = modes.Find(improvement->GetTypeHash());
    if (!mode) return;
    if (mode->IsIndustry()) {
        if (!CanHaveIndustry(player, resource, nullptr))
            RemoveIndustry(player, plot->GetLocation());
    } else if (mode->IsCorporation()) {
        if (!CanHaveCorporation(player, resource, nullptr))
            RemoveCorporation(player, plot->GetLocation());
    }
}

// Linux XP2 RVA 0x2648a80
void Manager::OnCityTransferred(const GameCore::City::Instance * city,
                                GameCore::PlayerTypes player,
                                GameCore::CityTransferTypes) {
    if (!city || player == GameCore::PlayerTypes::NO_PLAYER) return;
    const int numPlots = static_cast<int>(GameCore::City::CityHexspace::GetNumPlots());
    for (int i = 0; i < numPlots; ++i) {
        const GameCore::Map::Plot::Instance * plot =
            GameCore::City::CityHexspace::GetPlotFromCityIndex(city, i);
        if (!plot) continue;
        const GameCore::Player::CityID owningCity = plot->GetCityAttributes().GetOwningCity();
        if (owningCity.GetPlayer() == player) continue;
        const GameCore::ImprovementTypes improvementType = plot->GetImprovementType();
        if (improvementType == GameCore::ImprovementTypes::NO_IMPROVEMENT) continue;
        const GameCore::Definition::Improvement * improvement =
            Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(improvementType));
        const GameCore::Definition::Improvement_MODE * mode =
            Definitions::GetImprovement_MODEDefinitions().Find(improvement->GetTypeHash());
        if (mode && mode->IsIndustry() && HasIndustryOf(player, plot->GetResourceType())) {
            auto & builder = Context::Globals::EditMap()->GetImprovementBuilder();
            builder.SetImprovementType(
                plot->GetLocation().x, plot->GetLocation().y,
                GameCore::ImprovementTypes::NO_IMPROVEMENT, player,
                GameCore::DirectionTypes::NO_DIRECTION, false);
        }
    }
}

Manager::~Manager() {}

void Manager::UnsubscribeFromSignals() {
    m_kOnImprovementConstructedHandle.Unsubscribe();
    m_kOnImprovementPillagedHandle.Unsubscribe();
    m_kOnImprovementRepairedHandle.Unsubscribe();
    m_kOnImprovementDestroyedHandle.Unsubscribe();
    m_kOnImprovementDestroyedByUnitHandle.Unsubscribe();
    m_kOnTechResearchedHandle.Unsubscribe();
    m_kOnCityTransferredHandle.Unsubscribe();
    m_kOnResourceVisibilityChanged.Unsubscribe();
}

int Manager::GetNumControlledResources(GameCore::PlayerTypes player,
                                       GameCore::ResourceTypes resource) const {
    return m_aPlayerControlledResources.get()[static_cast<unsigned int>(player)]
        [static_cast<unsigned int>(resource)];
}

void Manager::GetMapResources(eastl::vector<int, eastl::allocator> & buffer) const {
    for (int i = 0; i < m_iNumResources; ++i) {
        int resource = m_aMapResources.get()[static_cast<unsigned int>(i)];
        buffer.push_back(std::move(resource));
    }
}

void Manager::GetResourceMonopolies(
    eastl::vector<ResourceMonopolySummary, eastl::allocator> & buffer) const {
    for (unsigned int i = 0; i < m_aResourceMonopolies.get().size(); ++i)
        buffer.push_back(m_aResourceMonopolies.get()[i]);
}

GameCore::PlayerTypes Manager::GetCorporationPlayer(GameCore::ResourceTypes resource) {
    GameCore::PlayerTypes player = GameCore::PlayerTypes::NO_PLAYER;
    for (PlayerCorporation corporation : m_aPlayerCorporations.get())
        if (corporation.m_eResource == resource) player = corporation.m_ePlayer;
    return player;
}

bool Manager::HasIndustryOf(GameCore::PlayerTypes player, GameCore::ResourceTypes resource) const {
    if (player == GameCore::PlayerTypes::NO_PLAYER) return false;
    for (const PlayerIndustry & industry : m_aPlayerIndustries.get())
        if (industry.m_ePlayer == player && industry.m_eResource == resource) return true;
    return false;
}

void Manager::EstablishIndustry(GameCore::PlayerTypes player, GameCore::PlotCoord location) {
    const GameCore::Map::Instance * map = Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * plot = map->GetPlot(location);
    if (player == GameCore::PlayerTypes::NO_PLAYER || !location.IsValid()) return;
    const GameCore::ResourceTypes resource = plot->GetResourceType();
    if (resource != GameCore::ResourceTypes::NO_RESOURCE) {
        PlayerIndustry industry;
        industry.m_ePlayer = player;
        industry.m_eResource = resource;
        industry.m_bDisabled = false;
        m_aPlayerIndustries.edit().push_back(industry);
    }
    HandleLogging(::String::Basic("Industry Established"), resource, 2, player);
}

void Manager::DeactivateCorporation(GameCore::PlayerTypes player, GameCore::PlotCoord location) {
    const GameCore::Map::Instance * map = Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * plot = map->GetPlot(location);
    if (player == GameCore::PlayerTypes::NO_PLAYER || !location.IsValid()) return;
    const GameCore::ResourceTypes resource = plot->GetResourceType();
    const GameCore::ImprovementTypes improvement = plot->GetImprovementType();
    if (resource == GameCore::ResourceTypes::NO_RESOURCE ||
        improvement == GameCore::ImprovementTypes::NO_IMPROVEMENT) return;
    for (PlayerCorporation corporation : m_aPlayerCorporations.edit()) {
        if (corporation.m_ePlayer == player && corporation.m_eResource == resource) {
            corporation.m_bDisabled = true;
            return;
        }
    }
}

void Manager::ReactivateCorporation(GameCore::PlayerTypes player, GameCore::PlotCoord location) {
    const GameCore::Map::Instance * map = Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * plot = map->GetPlot(location);
    if (player == GameCore::PlayerTypes::NO_PLAYER || !location.IsValid()) return;
    const GameCore::ResourceTypes resource = plot->GetResourceType();
    const GameCore::ImprovementTypes improvement = plot->GetImprovementType();
    if (resource == GameCore::ResourceTypes::NO_RESOURCE ||
        improvement == GameCore::ImprovementTypes::NO_IMPROVEMENT) return;
    for (PlayerCorporation corporation : m_aPlayerCorporations.edit()) {
        if (corporation.m_ePlayer == player && corporation.m_eResource == resource) {
            corporation.m_bDisabled = false;
            return;
        }
    }
}

void Manager::RemoveIndustry(GameCore::PlayerTypes player, GameCore::PlotCoord location) {
    const GameCore::Map::Instance * map = Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * plot = map->GetPlot(location);
    if (player == GameCore::PlayerTypes::NO_PLAYER || !location.IsValid()) return;
    const GameCore::ResourceTypes resource = plot->GetResourceType();
    if (resource == GameCore::ResourceTypes::NO_RESOURCE) return;
    for (auto iterator = m_aPlayerIndustries.edit().begin();
         iterator != m_aPlayerIndustries.edit().end(); ++iterator) {
        if (iterator->m_ePlayer == player && iterator->m_eResource == resource) {
            m_aPlayerIndustries.edit().erase(iterator);
            return;
        }
    }
}

void Manager::RemoveCorporation(GameCore::PlayerTypes player, GameCore::PlotCoord location) {
    const GameCore::Map::Instance * map = Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * plot = map->GetPlot(location);
    if (player == GameCore::PlayerTypes::NO_PLAYER || !location.IsValid()) return;
    const GameCore::ResourceTypes resource = plot->GetResourceType();
    if (resource == GameCore::ResourceTypes::NO_RESOURCE) return;
    for (auto iterator = m_aPlayerCorporations.edit().begin();
         iterator != m_aPlayerCorporations.edit().end(); ++iterator) {
        if (iterator->m_ePlayer == player && iterator->m_eResource == resource) {
            m_aPlayerCorporations.edit().erase(iterator);
            return;
        }
    }
}

// Linux XP2 RVA 0x2649e50
void Manager::OnPlotAnnexed(GameCore::PlayerTypes player, GameCore::City::Instance *,
                            GameCore::Map::Plot::Instance * plot, GameCore::Player::CityID) {
    if (player == GameCore::PlayerTypes::NO_PLAYER || !plot) return;
    const GameCore::Player::CityID owningCity = plot->GetCityAttributes().GetOwningCity();
    if (owningCity.GetPlayer() == player) return;
    const GameCore::ImprovementTypes improvementType = plot->GetImprovementType();
    if (improvementType == GameCore::ImprovementTypes::NO_IMPROVEMENT) return;
    const GameCore::Definition::Improvement * improvement =
        Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(improvementType));
    const GameCore::Definition::Improvement_MODE * mode =
        Definitions::GetImprovement_MODEDefinitions().Find(improvement->GetTypeHash());
    if (!mode || !mode->IsIndustry() || !HasIndustryOf(player, plot->GetResourceType())) return;
    return Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementType(
        plot->GetLocation().x, plot->GetLocation().y,
        GameCore::ImprovementTypes::NO_IMPROVEMENT, player,
        GameCore::DirectionTypes::NO_DIRECTION, false);
}

// Linux XP2 RVA 0x2648c00
void Manager::OnResourceVisibilityChanged(GameCore::Player::Instance * player,
                                          GameCore::ResourceTypes resource) {
    if (player && resource != GameCore::ResourceTypes::NO_RESOURCE) RecalculateValues();
}

// Linux XP2 RVA 0x264a0c0
void Manager::GetPlayerCorporations(PlayerCorporationArray & buffer) const {
    buffer.clear();
    for (PlayerCorporation itr : m_aPlayerCorporations.get()) {
        PlayerCorporation corp;
        corp.m_ePlayer = itr.m_ePlayer;
        corp.m_eResource = itr.m_eResource;
        corp.m_bDisabled = itr.m_bDisabled;
        corp.m_kLocation = itr.m_kLocation;
        corp.m_sName = itr.m_sName;
        buffer.push_back(corp);
    }
}

// Linux XP2 RVA 0x264a1b0
bool Manager::CityHasResourceCorporation(
    const GameCore::City::Instance * city, GameCore::ResourceTypes resource, bool finalCheck,
    GameCore::City::Operations::ResultsType * results) const {
    if (city) {
        const GameCore::Map::Instance & map = Map::GetInstance();
        const GameCore::Map::CityPlots & cityPlots = map.GetCityPlots();
        GameCore::Map::CityPlotArray plots;
        GameCore::Player::CityID cityID(city->GetOwner(), city->GetID());
        cityPlots.GetPurchasedPlots(cityID, plots);
        const uint corporationHash = Utilities::MakeHash("IMPROVEMENT_CORPORATION");
        const GameCore::ImprovementTypes corporationImprovement =
            GameCore::Types::GetIndexT<GameCore::ImprovementTypes>(GameCore::HashID(corporationHash));
        for (int plotIndex : plots) {
            const GameCore::Map::Plot::Instance * plot = map.GetPlot(plotIndex);
            if (plot) {
                const GameCore::Map::Improvement::Instance improvement = plot->GetImprovement();
                if (improvement.GetType() == corporationImprovement) {
                    const GameCore::ResourceTypes plotResource = plot->GetResourceType();
                    if (resource != GameCore::ResourceTypes::NO_RESOURCE && resource == plotResource) {
                        if (finalCheck && improvement.IsPillaged()) {
                            if (results) {
                                Localization::String message = Localization::Lookup(
                                    "LOC_PROJECT_FAILED_PRODUCT_CORPORATION_PILLAGED");
                                Reporting::AddString(*results, 0x87150719u, message);
                            }
                            return false;
                        }
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x26472e0
void Manager::CalculatePlayerControlledResources() {
    GameCore::Player::Manager & playerManager = Context::Globals::GetPlayerManager();
    const GameCore::Map::Instance & map = Map::GetInstance();
    for (GameCore::Player::Instance * player : playerManager.GetAliveMajors()) {
        if (!player || !IsAllowedToUse(player->GetID())) continue;
        const unsigned int playerIndex = static_cast<unsigned int>(player->GetID());
        if (playerIndex < m_aPlayerControlledResources.get().size()) {
            eastl::vector<int, eastl::allocator> & controlled =
                m_aPlayerControlledResources.edit()[playerIndex];
            eastl::fill<int*, int>(controlled.begin(), controlled.end(), 0);
            const GameCore::Player::Resources & resources = player->GetResources();
            for (const GameCore::City::Instance & city : player->GetCities()) {
                const auto& cityPlots = map.GetCityPlots();
                GameCore::Map::CityPlotArray plots;
                GameCore::Player::CityID cityID(player->GetID(), city.GetID());
                cityPlots.GetPurchasedPlots(cityID, plots);
                for (int plotIndex : plots) {
                    const GameCore::Map::Plot::Instance * plot = map.GetPlot(plotIndex);
                    if (plot) {
                        const GameCore::ResourceTypes resource = plot->GetResourceType();
                        if (resource != GameCore::ResourceTypes::NO_RESOURCE && resources.IsResourceExtractableAt(plot)) {
                            const unsigned int resourceIndex = static_cast<unsigned int>(resource);
                            if (resourceIndex < controlled.size()) ++controlled[resourceIndex];
                        }
                    }
                }
            }
            for (GameCore::Player::Instance * cityState : playerManager.GetAliveMinors()) {
                if (!cityState) continue;
                const GameCore::PlayerTypes suzerain = cityState->GetInfluence().GetSuzerain();
                if (suzerain == GameCore::PlayerTypes::NO_PLAYER || suzerain != player->GetID()) continue;
                const GameCore::Player::Resources & cityStateResources = cityState->GetResources();
                for (const GameCore::City::Instance & city : cityState->GetCities()) {
                    const auto& cityPlots = map.GetCityPlots();
                    GameCore::Map::CityPlotArray plots;
                    GameCore::Player::CityID cityID(cityState->GetID(), city.GetID());
                    cityPlots.GetPurchasedPlots(cityID, plots);
                    for (int plotIndex : plots) {
                        const GameCore::Map::Plot::Instance * plot = map.GetPlot(plotIndex);
                        if (!plot) continue;
                        const GameCore::ResourceTypes resource =
                            cityStateResources.GetVisibleResource(plot->GetResourceType());
                        const unsigned int resourceIndex = static_cast<unsigned int>(resource);
                        if (resource != GameCore::ResourceTypes::NO_RESOURCE &&
                            resourceIndex < controlled.size() && controlled[resourceIndex] > 0)
                            ++controlled[resourceIndex];
                    }
                }
            }
        }
    }
}

// Linux XP2 RVA 0x264a470
bool Manager::HasResourceMonopoly(GameCore::PlayerTypes player) const {
    if (player == GameCore::PlayerTypes::NO_PLAYER) return false;
    const eastl::vector<eastl::vector<int, eastl::allocator>, eastl::allocator> & controlled =
        m_aPlayerControlledResources.get();
    const unsigned int playerIndex = static_cast<unsigned int>(player);
    if (playerIndex >= controlled.size()) return false;
    const eastl::vector<int, eastl::allocator> & resources = controlled[playerIndex];
    for (unsigned int i = 0; i < resources.size(); ++i) {
        if (i >= m_aMapResources.get().size()) continue;
        const FixedPointT<8> worldAmount(m_aMapResources.get()[i]);
        if (!(worldAmount > FixedPointT<8>(0))) continue;
        int requiredAmount = 1;
        if (worldAmount > FixedPointT<8>(1)) {
            const float requiredPercent = static_cast<float>(
                Context::Globals::GetParameters()->MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE()) * 0.01f;
            requiredAmount = (worldAmount * FixedPointT<8>(requiredPercent)).AsInt();
        }
        if (resources[i] >= requiredAmount) return true;
    }
    return false;
}

// Linux XP2 RVA 0x264a5c0
bool Manager::HasResourceMonopolyOf(GameCore::PlayerTypes player,
                                    GameCore::ResourceTypes resource) const {
    if (player != GameCore::PlayerTypes::NO_PLAYER && resource != GameCore::ResourceTypes::NO_RESOURCE) {
        if (static_cast<int>(resource) < m_iNumResources) {
            const GameCore::Definition::Resource * definition =
                Definitions::GetResourceDefinitions().At(static_cast<unsigned int>(resource));
            const unsigned int luxuryClassHash = Utilities::MakeHash("RESOURCECLASS_LUXURY");
            if (!definition || definition->GetResourceClassTypeHash() == luxuryClassHash) {
                const FixedPointT<8> worldAmount(m_aMapResources.get()[static_cast<unsigned int>(resource)]);
                if (worldAmount > FixedPointT<8>(0)) {
                    int minimumControlledAmount = 1;
                    if (worldAmount > FixedPointT<8>(1)) {
                        const float requiredPercent = static_cast<float>(
                            Context::Globals::GetParameters()->MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE()) * 0.01f;
                        minimumControlledAmount = (worldAmount * FixedPointT<8>(requiredPercent)).Ceil();
                    }
                    if (static_cast<unsigned int>(player) < m_aPlayerControlledResources.get().size()) {
                        const auto& resources = m_aPlayerControlledResources.get()[static_cast<unsigned int>(player)];
                        if (static_cast<unsigned int>(resource) < resources.size()) {
                            if (resources[static_cast<unsigned int>(resource)] >= minimumControlledAmount)
                                return true;
                        }
                    }
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2649140
bool Manager::CanHaveIndustry(GameCore::PlayerTypes player, GameCore::ResourceTypes resource,
                              GameCore::Unit::Operations::ResultsType * results) const {
    if (player != GameCore::PlayerTypes::NO_PLAYER && IsAllowedToUse(player)) {
        for (const PlayerIndustry industry : m_aPlayerIndustries.get()) {
            if (industry.m_ePlayer == player && industry.m_eResource == resource) {
                if (results) {
                    Localization::String message = Localization::Lookup(
                        "LOC_HUD_UNIT_ACTION_INDUSTRY_INVALID_ALREADY_HAVE_RESOURCE_INDUSTRY");
                    Reporting::AddString(*results, 0x87150719u, message);
                }
                return false;
            }
        }
        for (const PlayerCorporation corporation : m_aPlayerCorporations.get()) {
            if (corporation.m_ePlayer == player && corporation.m_eResource == resource) {
                if (results) {
                    Localization::String message = Localization::Lookup(
                        "LOC_HUD_UNIT_ACTION_INDUSTRY_INVALID_ALREADY_HAVE_RESOURCE_CORPORATION");
                    Reporting::AddString(*results, 0x87150719u, message);
                }
                return false;
            }
        }
        const auto& resourceInfo =
            Definitions::GetResourceDefinitions().At(static_cast<unsigned int>(resource));
        const GameCore::Player::Instance & kPlayer = Context::Globals::GetPlayer(player);
        const GameCore::Player::Techs & kPlayerTechs = kPlayer.GetTechs();
        const GameCore::Definition::TechnologyCollection & technologies =
            Definitions::GetTechnologyDefinitions();
        const unsigned int requiredIndustryTechHash = Utilities::MakeHash("TECH_CURRENCY");
        auto requiredTech = std::find_if(technologies.begin(), technologies.end(),
            [&requiredIndustryTechHash](const GameCore::Definition::Technology * const & technology) {
                return technology->GetTypeHash() == requiredIndustryTechHash;
            });
        bool bHasTech = false;
        if (requiredTech != technologies.end())
            bHasTech = kPlayerTechs.HasTech(
                static_cast<GameCore::TechTypes>((*requiredTech)->GetCollectionIndex()));
        if (!bHasTech) return false;
        if (resource != GameCore::ResourceTypes::NO_RESOURCE &&
            static_cast<int>(resource) < m_iNumResources) {
            // Reset sizes the player rows from the dense definition collection.
            const unsigned int playerIndex = static_cast<unsigned int>(player);
            if (playerIndex < m_aPlayerControlledResources.get().size()) {
                const auto& controlledResources = m_aPlayerControlledResources.get()[playerIndex];
                const unsigned int resourceIndex = static_cast<unsigned int>(resource);
                if (resourceIndex < controlledResources.size()) {
                    const unsigned int luxuryHash = Utilities::MakeHash("RESOURCECLASS_LUXURY");
                    const unsigned int classHash = Utilities::MakeHash(resourceInfo->GetResourceClassType());
                    const int required = Context::Globals::GetParameters()->INDUSTRY_NUM_REQUIRED_RESOURCES();
                    if (controlledResources[resourceIndex] >= required && luxuryHash == classHash) return true;
                    if (results) {
                        if (luxuryHash == classHash) {
                            Localization::String message = Localization::Lookup(
                                "LOC_HUD_UNIT_ACTION_INDUSTRY_INVALID_RESOURCE_AMOUNT");
                            message << required;
                            message << controlledResources[resourceIndex];
                            Reporting::AddString(*results, 0x87150719u, message);
                        } else {
                            Localization::String message = Localization::Lookup(
                                "LOC_HUD_UNIT_ACTION_INDUSTRY_INVALID_RESOURCE_CLASS");
                            Reporting::AddString(*results, 0x87150719u, message);
                        }
                    }
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x264a730
bool Manager::CanCreateIndustryAt(
    GameCore::PlayerTypes player, GameCore::ImprovementTypes improvementType,
    const GameCore::Map::Plot::Instance * plot,
    GameCore::Unit::Operations::ResultsType * results) const {
    if (IsAllowedToUse(player)) {
    if (player != GameCore::PlayerTypes::NO_PLAYER && plot) {
        if (plot->GetOwner() != player) return false;
        const GameCore::ResourceTypes resource = plot->GetResourceType();
        if (CanHaveIndustry(player, resource, results)) {
            const GameCore::Player::CityID owningCity = plot->GetCityAttributes().GetOwningCity();
            const GameCore::City::Instance * city = GameCore::City::CManager::GetCity(owningCity);
            if (improvementType != GameCore::ImprovementTypes::NO_IMPROVEMENT && city != nullptr) {
                const GameCore::Map::Instance & map = Map::GetInstance();
                const GameCore::Map::CityPlots & cityPlots = map.GetCityPlots();
                GameCore::Map::CityPlotArray plots;
                cityPlots.GetPurchasedPlots(owningCity, plots);
                for (int plotIndex : plots) {
                    const GameCore::Map::Plot::Instance * cityPlot = map.GetPlot(plotIndex);
                    if (cityPlot) {
                        GameCore::Player::CityID cityID = cityPlot->GetCityAttributes().GetOwningCity();
                        if (cityID.GetPlayer() != player || cityID.GetID() != city->GetID()) {
                            continue;
                        }
                        GameCore::ImprovementTypes cityImprovement = cityPlot->GetImprovementType();
                        if (cityImprovement == GameCore::ImprovementTypes::NO_IMPROVEMENT) {
                            continue;
                        }
                        const auto& cityDefinition =
                            Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(cityImprovement));
                        const auto& cityMode =
                            Definitions::GetImprovement_MODEDefinitions().Find(cityDefinition->GetTypeHash());
                        if (cityMode) {
                            if (cityMode->IsIndustry() || cityMode->IsCorporation()) {
                                if (results) {
                                    Localization::String message = Localization::Lookup(
                                        "LOC_HUD_UNIT_ACTION_INDUSTRY_INVALID_ALREADY_HAVE_CITY_INDUSTRY");
                                    Reporting::AddString(*results, 0x87150719u, message);
                                }
                                return false;
                            }
                        }
                    }
                }
                const auto& improvement =
                    Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(improvementType));
                const auto& mode =
                    Definitions::GetImprovement_MODEDefinitions().Find(improvement->GetTypeHash());
                if (mode && mode->IsIndustry()) {
                    const auto& validResources = improvement->GetValidResources();
                    for (const auto* validResource : validResources) {
                        const auto type = static_cast<GameCore::ResourceTypes>(
                            validResource->GetResourceReference()->GetCollectionIndex());
                        if (type == resource) return true;
                    }
                }
            }
        }
    }
    }
    return false;
}

// Linux XP2 RVA 0x26494f0
bool Manager::CanHaveCorporation(GameCore::PlayerTypes player, GameCore::ResourceTypes resource,
                                 GameCore::Unit::Operations::ResultsType * results) const {
    if (resource == GameCore::ResourceTypes::NO_RESOURCE) return false;
    if (player != GameCore::PlayerTypes::NO_PLAYER && IsAllowedToUse(player)) {
        for (const PlayerCorporation & corporation : m_aPlayerCorporations.get()) {
            if (corporation.m_eResource == resource) {
                if (corporation.m_ePlayer == player) {
                    if (results) {
                        Localization::String message = Localization::Lookup(
                            "LOC_HUD_UNIT_ACTION_CORPORATION_INVALID_ALREADY_HAVE_RESOURCE_CORPORATION");
                        Reporting::AddString(*results, 0x87150719u, message);
                    }
                    return false;
                } else {
                    const int iCurrentOwnerControlled = GetNumControlledResources(corporation.m_ePlayer, resource);
                    const int iPotentialOwnerControlled = GetNumControlledResources(player, resource);
                    if (iCurrentOwnerControlled >= iPotentialOwnerControlled) {
                        if (results) {
                            Localization::String message = Localization::Lookup(
                                "LOC_HUD_UNIT_ACTION_CORPORATION_INVALID_RESOURCE_AMOUNT_TO_STEAL");
                            message << iCurrentOwnerControlled;
                            message << iPotentialOwnerControlled;
                            Reporting::AddString(*results, 0x87150719u, message);
                        }
                        return false;
                    }
                }
            }
        }
        bool bHasIndustry = false;
        for (const PlayerIndustry & industry : m_aPlayerIndustries.get()) {
            if (industry.m_ePlayer == player && industry.m_eResource == resource) {
                bHasIndustry = true;
                break;
            }
        }
        if (!bHasIndustry) {
            if (results) {
                Localization::String message = Localization::Lookup(
                    "LOC_HUD_UNIT_ACTION_CORPORATION_INVALID_NEED_RESOURCE_INDUSTRY");
                Reporting::AddString(*results, 0x87150719u, message);
            }
            return false;
        }
        const auto& resourceInfo =
            Definitions::GetResourceDefinitions().At(static_cast<unsigned int>(resource));
        const GameCore::Player::Instance & kPlayer = Context::Globals::GetPlayer(player);
        const GameCore::Player::Techs & kPlayerTechs = kPlayer.GetTechs();
        if (!resourceInfo) return false;
        const GameCore::Definition::TechnologyCollection & technologies =
            Definitions::GetTechnologyDefinitions();
        const unsigned int requiredCorporationTechHash = Utilities::MakeHash("TECH_ECONOMICS");
        auto requiredTech = std::find_if(technologies.begin(), technologies.end(),
            [&requiredCorporationTechHash](const GameCore::Definition::Technology * const & technology) {
                return technology->GetTypeHash() == requiredCorporationTechHash;
            });
        bool bHasTech = false;
        if (requiredTech != technologies.end())
            bHasTech = kPlayerTechs.HasTech(
                static_cast<GameCore::TechTypes>((*requiredTech)->GetCollectionIndex()));
        if (bHasTech) {
            const auto & controlledResources = m_aPlayerControlledResources.get()[static_cast<unsigned int>(player)];
            if (static_cast<unsigned int>(resource) < controlledResources.size()) {
                const unsigned int luxuryHash = Utilities::MakeHash("RESOURCECLASS_LUXURY");
                const unsigned int classHash = Utilities::MakeHash(resourceInfo->GetResourceClassType());
                if (luxuryHash == classHash) {
                    int iNumResourcesRequired = Context::Globals::GetParameters()->CORPORATION_NUM_REQUIRED_RESOURCES();
                    if (GetNumResourceType(resource) < iNumResourcesRequired)
                        iNumResourcesRequired = GetNumResourceType(resource);
                    if (controlledResources[static_cast<unsigned int>(resource)] >= iNumResourcesRequired) {
                        return true;
                    } else {
                        if (results) {
                            Localization::String message = Localization::Lookup(
                                "LOC_HUD_UNIT_ACTION_CORPORATION_INVALID_RESOURCE_AMOUNT");
                            message << iNumResourcesRequired;
                            message << controlledResources[static_cast<unsigned int>(resource)];
                            Reporting::AddString(*results, 0x87150719u, message);
                        }
                    }
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x264aa30
bool Manager::CanFoundCorporationAt(
    GameCore::PlayerTypes player, GameCore::ImprovementTypes improvementType,
    const GameCore::Map::Plot::Instance * plot,
    GameCore::Unit::Operations::ResultsType * results) const {
    if (IsAllowedToUse(player)) {
        if (player != GameCore::PlayerTypes::NO_PLAYER && plot) {
            const GameCore::ResourceTypes ePlotResource = plot->GetResourceType();
            if (CanHaveCorporation(player, ePlotResource, results)) {
                bool bHasIndustry = false;
                const GameCore::ImprovementTypes ePlotImprovement = plot->GetImprovementType();
                if (ePlotImprovement != GameCore::ImprovementTypes::NO_IMPROVEMENT && !plot->IsImprovementPillaged()) {
                    const auto * const plotImprovementInfo = Definitions::GetImprovementDefinitions().Find(static_cast<unsigned int>(ePlotImprovement));
                    if (plotImprovementInfo) {
                        const auto * const plotImprovementModeInfo = Definitions::GetImprovement_MODEDefinitions().Find(plotImprovementInfo->GetTypeHash());
                        if (plotImprovementModeInfo) {
                            bHasIndustry = plotImprovementModeInfo->IsIndustry();
                        }
                    }
                }

                if (bHasIndustry && improvementType != GameCore::ImprovementTypes::NO_IMPROVEMENT) {
                    const auto * improvementInfo = Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(improvementType));
                    const auto * kImprovementMODEinfo = Definitions::GetImprovement_MODEDefinitions().Find(improvementInfo->GetTypeHash());
                    if (kImprovementMODEinfo) {
                        if (kImprovementMODEinfo->IsCorporation()) {
                            for (const auto * validResource : improvementInfo->GetValidResources()) {
                                const auto eResourceType = static_cast<GameCore::ResourceTypes>(validResource->GetResourceReference()->GetCollectionIndex());
                                if (eResourceType == ePlotResource) return true;
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x264abb0
bool Manager::HasIndustry(GameCore::PlayerTypes player) const {
    if (player == GameCore::PlayerTypes::NO_PLAYER) return false;
    for (const PlayerIndustry & industry : m_aPlayerIndustries.get())
        if (industry.m_ePlayer == player) return true;
    return false;
}

// Linux XP2 RVA 0x264ac00
bool Manager::HasCorporation(GameCore::PlayerTypes player) const {
    if (player == GameCore::PlayerTypes::NO_PLAYER) return false;
    for (const PlayerCorporation & corporation : m_aPlayerCorporations.get())
        if (corporation.m_ePlayer == player) return true;
    return false;
}

// Linux XP2 RVA 0x264ac50
bool Manager::HasCorporationOf(GameCore::PlayerTypes player, GameCore::ResourceTypes resource) const {
    if (player == GameCore::PlayerTypes::NO_PLAYER) return false;
    for (const PlayerCorporation & corporation : m_aPlayerCorporations.get())
        if (corporation.m_ePlayer == player && corporation.m_eResource == resource) return true;
    return false;
}

// Linux XP2 RVA 0x264acc0
bool Manager::CityHasImprovementType(const GameCore::City::Instance * city,
                                     GameCore::ImprovementTypes improvement) const {
    const int count = static_cast<int>(GameCore::City::CityHexspace::GetNumPlots());
    for (int i = 0; i < count; ++i) {
        const GameCore::Map::Plot::Instance * plot =
            GameCore::City::CityHexspace::GetPlotFromCityIndex(city, i);
        if (!plot) continue;
        const GameCore::ImprovementTypes plotImprovement = plot->GetImprovementType();
        if (plotImprovement == improvement)
            if (plotImprovement != GameCore::ImprovementTypes::NO_IMPROVEMENT) return true;
    }
    return false;
}

// Linux XP2 RVA 0x264ad20
bool Manager::CanCreateNewProduct(
    GameCore::PlayerTypes, GameCore::ResourceTypes resourceType) const {
    const GameCore::Definition::Resource * resource =
        Definitions::GetResourceDefinitions().At(static_cast<unsigned int>(resourceType));
    const int resourceTypeHash = resource->GetTypeHash();
    const GameCore::Definition::GreatWorkCollection & greatWorks = Definitions::GetGreatWorkDefinitions();
    const GameCore::Definition::GreatWork_ImprovementTypeCollection & mappings =
        Definitions::GetGreatWork_ImprovementTypeDefinitions();
    int matchingProducts = 0;
    for (auto* const& greatWork : greatWorks) {
        if (GameCore::Definition::Utility::NameToGreatWorkObjectType(
                greatWork->GetGreatWorkObjectTypeHash()) !=
            GameCore::GREATWORKOBJECT_PRODUCT) continue;
        if (GameCore::Game::Culture::Get().HasGreatWorkBeenCreated(
                static_cast<GameCore::GreatWorkTypes>(greatWork->GetCollectionIndex()))) continue;
        const GameCore::Definition::GreatWork_ImprovementType * mapping =
            mappings.Find(greatWork->GetTypeHash());
        if (!mapping) continue;
        mapping->GetResourceTypeHash();
        if (mapping->GetResourceTypeHash() == resourceTypeHash) ++matchingProducts;
    }
    return matchingProducts > 0;
}

// Linux XP2 RVA 0x264ae20
bool Manager::GrantRandomProduct(
    GameCore::PlayerTypes actingPlayer, GameCore::City::Instance * origin,
    GameCore::ResourceTypes resourceType) {
    auto random = fastdelegate::MakeDelegate(
        Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
    GameCore::Utilities::WeightedVector<int, 1> candidates;
    const uint32_t resourceTypeHash =
        Definitions::GetResourceDefinitions().At(static_cast<unsigned int>(resourceType))->GetTypeHash();
    [[maybe_unused]] const auto& improvementDefinitions = Definitions::GetImprovementDefinitions();
    [[maybe_unused]] const auto& improvementModeDefinitions = Definitions::GetImprovement_MODEDefinitions();
    const GameCore::Definition::GreatWorkCollection & greatWorks = Definitions::GetGreatWorkDefinitions();
    const GameCore::Definition::GreatWork_ImprovementTypeCollection & mappings =
        Definitions::GetGreatWork_ImprovementTypeDefinitions();
    if (origin) {
        for (auto* const& greatWork : greatWorks) {
            if (GameCore::Definition::Utility::NameToGreatWorkObjectType(
                    greatWork->GetGreatWorkObjectTypeHash()) !=
                GameCore::GREATWORKOBJECT_PRODUCT) continue;
            if (GameCore::Game::Culture::Get().HasGreatWorkBeenCreated(
                    static_cast<GameCore::GreatWorkTypes>(greatWork->GetCollectionIndex()))) continue;
            const GameCore::Definition::GreatWork_ImprovementType * mapping =
                mappings.Find(greatWork->GetTypeHash());
            if (mapping) {
                [[maybe_unused]] const uint32_t greatWorkResourceHash = mapping->GetResourceTypeHash();
                if (static_cast<uint32_t>(mapping->GetResourceTypeHash()) != resourceTypeHash) continue;
                candidates.push_back(static_cast<int>(greatWork->GetCollectionIndex()), 1);
            }
        }
        if (candidates.size() > 0) {
            const int selected = candidates.ChooseAtRandom(&random, "Choosing a Corporation Product");
            ::String::Basic corporation("Corporation");
            const int greatWorkIndex = GameCore::Game::Culture::Edit().FindOrAddGreatWork(
                static_cast<GameCore::GreatWorkTypes>(selected));
            GameCore::BuildingTypes building = static_cast<GameCore::BuildingTypes>(-1);
            const GameCore::GreatWorkListIndex listIndex =
                static_cast<GameCore::GreatWorkListIndex>(greatWorkIndex);
            if (origin->GetBuildings().CanAddGreatWork(listIndex, &building)) {
                const int slot = origin->GetBuildings().GetFreeSlot(building);
                if (slot >= 0) {
                    GameCore::Game::Culture & culture = GameCore::Game::Culture::Edit();
                    const int index = culture.FindOrAddGreatWork(
                        static_cast<GameCore::GreatWorkTypes>(selected));
                    culture.SetGreatWorkPlayer(index, actingPlayer);
                    origin->EditBuildings().AddGreatWorkToSlot(
                        static_cast<GameCore::GreatWorkListIndex>(index), building, slot);
                    if (building != static_cast<GameCore::BuildingTypes>(-1)) {
                        auto& gameSignals = Context::Globals::GetGame()->GetSignals();
                        gameSignals.OnGreatWorkAdded.Dispatch(
                            origin, static_cast<GameCore::GreatWorkTypes>(selected));
                        const GameCore::Player::CityID cityID(actingPlayer, origin->GetID());
                        Reporting::Event::Send(
                            0x1a71e9f0u, cityID,
                            origin->GetLocation(), static_cast<int>(building), index);
                        const auto& works = Definitions::GetGreatWorkDefinitions();
                        const auto& buildings = Definitions::GetBuildingDefinitions();
                        Localization::String summary;
                        summary = Localization::Lookup("LOC_NOTIFICATION_PRODUCT_CREATED_SUMMARY");
                        summary << works.At(static_cast<uint>(selected))->GetName();
                        summary << buildings.At(static_cast<uint>(building))->GetName();
                        summary << origin->GetName();
                        Localization::String message;
                        message = Localization::Lookup("LOC_NOTIFICATION_PRODUCT_CREATED_MESSAGE");
                        Reporting::Notification::Send(
                            origin->GetOwner(), 0x3fa86954u,
                            message, summary, Data::TypedVariantVectorMap(nullptr));
                        return true;
                    }
                }
            }
            GameCore::Player::Instance & player = Context::Globals::EditPlayer(origin->GetOwner());
            for (GameCore::City::Instance & cityInstance : player.EditCities()) {
                if (cityInstance.GetID() == origin->GetID()) continue;
                if (cityInstance.GetBuildings().CanAddGreatWork(listIndex, &building)) {
                    const int slot = cityInstance.GetBuildings().GetFreeSlot(building);
                    if (slot >= 0) {
                        cityInstance.EditBuildings().AddGreatWorkToSlot(listIndex, building, slot);
                        if (building != static_cast<GameCore::BuildingTypes>(-1)) {
                            auto& gameSignals = Context::Globals::GetGame()->GetSignals();
                            gameSignals.OnGreatWorkAdded.Dispatch(
                                &cityInstance, static_cast<GameCore::GreatWorkTypes>(selected));
                            const GameCore::Player::CityID cityID(actingPlayer, cityInstance.GetID());
                            Reporting::Event::Send(
                                0x1a71e9f0u, cityID,
                                cityInstance.GetLocation(), static_cast<int>(building), greatWorkIndex);
                            const auto& works = Definitions::GetGreatWorkDefinitions();
                            const auto& buildings = Definitions::GetBuildingDefinitions();
                            Localization::String summary;
                            summary = Localization::Lookup("LOC_NOTIFICATION_PRODUCT_CREATED_SUMMARY");
                            summary << works.At(static_cast<uint>(selected))->GetName();
                            summary << buildings.At(static_cast<uint>(building))->GetName();
                            // The notification still names the originating city.
                            summary << origin->GetName();
                            Localization::String message;
                            message = Localization::Lookup("LOC_NOTIFICATION_PRODUCT_CREATED_MESSAGE");
                            Reporting::Notification::Send(
                                origin->GetOwner(), 0x3fa86954u,
                                message, summary, Data::TypedVariantVectorMap(nullptr));
                            return true;
                        }
                    }
                    break;
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x264b5d0
bool Manager::HasAvailableBuildingForProduct(GameCore::PlayerTypes player) const {
    if (player == GameCore::PlayerTypes::NO_PLAYER) return false;
    const GameCore::Player::Instance & playerInstance = Context::Globals::GetPlayer(player);
    const GameCore::Player::Cities & cities = playerInstance.GetCities();
    RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator city = cities.begin();
    const RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator end = cities.end();
    for (; city != end; ++city) {
        const GameCore::City::Instance & cityInstance = *city;
        if (cityInstance.GetBuildings().GetNumFreeSlots(
                GameCore::GREATWORKSLOT_PRODUCT) > 0) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2647770
void Manager::CalculateResourceMonopolies() {
    GameCore::Player::Manager & playerManager = Context::Globals::GetPlayerManager();
    GameCore::Map::GetInstance();
    for (int i = 0; i < m_iNumResources; ++i) {
        for (GameCore::Player::Instance * player : playerManager.GetAliveMajors()) {
            if (!player) continue;
            const GameCore::PlayerTypes playerID = player->GetID();
            const int controlled = m_aPlayerControlledResources.get()[static_cast<unsigned int>(playerID)]
                [static_cast<unsigned int>(i)];
            if (HasResourceMonopolyOf(playerID, static_cast<GameCore::ResourceTypes>(i))) {
                const ::Types::Vector<ResourceMonopolySummary,
                    ::Types::LinearAlloc::Default<1, 0> > & summaries = m_aResourceMonopolies.get();
                if (static_cast<unsigned int>(i) >= summaries.size()) continue;
                if (static_cast<unsigned int>(playerID) >= m_aPlayerControlledResources.get().size()) continue;
                if (summaries[static_cast<std::uint64_t>(i)].m_ePlayer ==
                    GameCore::PlayerTypes::NO_PLAYER) {
                    m_aResourceMonopolies.edit()[static_cast<std::uint64_t>(i)].m_ePlayer = playerID;
                    m_aResourceMonopolies.edit()[static_cast<std::uint64_t>(i)].m_iResourceAmount = controlled;
                    Context::Globals::GetGame()->GetSignals().OnResourceMonopolyGained.Dispatch(playerID,
                        static_cast<GameCore::ResourceTypes>(i));
                    HandleLogging(::String::Basic("Monopoly Gained"),
                        static_cast<GameCore::ResourceTypes>(i), controlled, playerID);
                } else {
                    const bool bOwnerChanged = summaries[static_cast<std::uint64_t>(i)].m_ePlayer != playerID;
                    if (bOwnerChanged) {
                        const GameCore::PlayerTypes previous =
                            summaries[static_cast<std::uint64_t>(i)].m_ePlayer;
                        GameCore::Game::Signals & gameSignals =
                            Context::Globals::GetGame()->GetSignals();
                        gameSignals.OnResourceMonopolyLost.Dispatch(previous,
                            static_cast<GameCore::ResourceTypes>(i));
                        HandleLogging(::String::Basic("Monopoly Lost"),
                            static_cast<GameCore::ResourceTypes>(i), controlled, previous);
                        m_aResourceMonopolies.edit()[static_cast<std::uint64_t>(i)].m_ePlayer = playerID;
                        m_aResourceMonopolies.edit()[static_cast<std::uint64_t>(i)].m_iResourceAmount = controlled;
                        gameSignals.OnResourceMonopolyGained.Dispatch(playerID,
                            static_cast<GameCore::ResourceTypes>(i));
                        HandleLogging(::String::Basic("Monopoly Gained"),
                            static_cast<GameCore::ResourceTypes>(i), controlled, playerID);
                    } else {
                        m_aResourceMonopolies.edit()[static_cast<std::uint64_t>(i)].m_ePlayer = playerID;
                        m_aResourceMonopolies.edit()[static_cast<std::uint64_t>(i)].m_iResourceAmount = controlled;
                    }
                }
            } else {
                const bool bWasOwner = m_aResourceMonopolies.get()[static_cast<std::uint64_t>(i)].m_ePlayer == playerID;
                if (bWasOwner) {
                    m_aResourceMonopolies.edit()[static_cast<std::uint64_t>(i)].m_ePlayer =
                        GameCore::PlayerTypes::NO_PLAYER;
                    m_aResourceMonopolies.edit()[static_cast<std::uint64_t>(i)].m_iResourceAmount = 0;
                    // XP2 dispatches the gained signal here even though the log records a loss.
                    Context::Globals::GetGame()->GetSignals().OnResourceMonopolyGained.Dispatch(playerID,
                        static_cast<GameCore::ResourceTypes>(i));
                    HandleLogging(::String::Basic("Monopoly Lost"),
                        static_cast<GameCore::ResourceTypes>(i), controlled, playerID);
                }
            }
        }
    }
}

// Linux XP2 RVA 0x264b680
void Manager::GetPlayerControlledResources(PlayerResourceArray & buffer) const {
    buffer.clear();
    buffer.resize(m_aPlayerControlledResources.get().size());
    for (uint i = 0; i < m_aPlayerControlledResources.get().size(); ++i) {
        buffer[i].resize(m_aPlayerControlledResources.get()[i].size());
        for (uint j = 0; j < m_aPlayerControlledResources.get()[i].size(); ++j) {
            buffer[i][j] = m_aPlayerControlledResources.get()[i][j];
        }
    }
}

// Linux XP2 RVA 0x264b790
int Manager::GetNumIndustries(GameCore::PlayerTypes player, bool activeOnly) const {
    int iNumIndustries = 0;
    for (PlayerIndustry industry : m_aPlayerIndustries.get()) {
        if (industry.m_ePlayer == player) {
            if (!activeOnly || !industry.m_bDisabled) {
                ++iNumIndustries;
            } else {
                ++iNumIndustries;
            }
        }
    }
    return iNumIndustries;
}

// Linux XP2 RVA 0x264b7e0
int Manager::GetNumCorporations(GameCore::PlayerTypes player, bool activeOnly) const {
    int iCorporations = 0;
    for (PlayerCorporation corporation : m_aPlayerCorporations.get()) {
        if (corporation.m_ePlayer == player) {
            if (!activeOnly || !corporation.m_bDisabled) {
                ++iCorporations;
            } else {
                ++iCorporations;
            }
        }
    }
    return iCorporations;
}

// Linux XP2 RVA 0x264b860
bool Manager::IsResourceMonopoly(GameCore::ResourceTypes resource) {
    const int index = static_cast<int>(resource);
    return index < m_aResourceMonopolies.get().size() &&
        m_aResourceMonopolies.get()[index].m_ePlayer != GameCore::PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x264b8a0
GameCore::PlayerTypes Manager::GetResourceMonopolyPlayer(GameCore::ResourceTypes resource) {
    const int index = static_cast<int>(resource);
    return index < m_aResourceMonopolies.get().size()
        ? m_aResourceMonopolies.get()[index].m_ePlayer : GameCore::PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x264b8e0
int Manager::GetGoldFromMonopolies(GameCore::PlayerTypes player) const {
    int goldAmount = 0;
    if (player != GameCore::PlayerTypes::NO_PLAYER) {
        for (uint i = 0; i < m_aResourceMonopolies.get().size(); ++i) {
            const ResourceMonopolySummary & summary =
                m_aResourceMonopolies.get()[i];
            if (summary.m_ePlayer == player) {
                int baseAmount = Context::Globals::GetParameters()->MONOPOLY_GOLD_BASE_AMOUNT();
                const int resourceAmount = m_aResourceMonopolies.get()[i].m_iResourceAmount;
                const int worldAmount = GetNumResourceType(static_cast<GameCore::ResourceTypes>(i));
                if (worldAmount > 0) {
                    const int percent = resourceAmount * 100 / worldAmount;
                    if (percent >= Context::Globals::GetParameters()->MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE_MED())
                        baseAmount = Context::Globals::GetParameters()->MONOPOLY_GOLD_MED_AMOUNT();
                    if (percent >= Context::Globals::GetParameters()->MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE_MAX())
                        baseAmount = Context::Globals::GetParameters()->MONOPOLY_GOLD_MAX_AMOUNT();
                    goldAmount += baseAmount;
                }
            }
        }
        int partners = 0;
        const GameCore::Player::Manager & players = GameCore::Player::Manager::GetInstance();
        for (GameCore::PlayerTypes major : players.GetAliveMajorIDs())
            if (major != player && GameCore::Trade::Manager::Get().HasRouteTo(player, major)) ++partners;
        if (goldAmount > 0)
            goldAmount += partners * Context::Globals::GetParameters()->MONOPOLY_GOLD_FROM_FOREIGN_TRADE();
    }
    return goldAmount;
}

// Linux XP2 RVA 0x264ba80
int Manager::GetTourismFromMonopolies(GameCore::PlayerTypes player) const {
    int tourismAmount = 0;
    const int baseTourism = 1;
    const int industryTourism = 2;
    const int corporationTourism = 2;
    if (player != GameCore::PlayerTypes::NO_PLAYER) {
        for (uint i = 0; i < m_aResourceMonopolies.get().size(); ++i) {
            const ResourceMonopolySummary & summary =
                m_aResourceMonopolies.get()[i];
            if (summary.m_ePlayer != player) continue;
            const int resourceAmount = m_aResourceMonopolies.get()[i].m_iResourceAmount;
            int multiplier = baseTourism;
            if (HasIndustryOf(player, static_cast<GameCore::ResourceTypes>(i))) multiplier += industryTourism;
            if (HasCorporationOf(player, static_cast<GameCore::ResourceTypes>(i))) multiplier += corporationTourism;
            const int amount = multiplier * resourceAmount;
            int foreignCivs = 0;
            const GameCore::Player::Manager & players = GameCore::Player::Manager::GetInstance();
            for (GameCore::PlayerTypes major : players.GetAliveMajorIDs())
                if (major != player &&
                    GetNumControlledResources(major, static_cast<GameCore::ResourceTypes>(i)) == 0)
                    ++foreignCivs;
            tourismAmount += amount * foreignCivs;
        }
    }
    return tourismAmount;
}

// Linux XP2 RVA 0x2649940
void Manager::DeactivateIndustry(GameCore::PlayerTypes player, GameCore::PlotCoord location) {
    const GameCore::Map::Instance * map = Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * plot = map->GetPlot(location);
    if (player == GameCore::PlayerTypes::NO_PLAYER || !location.IsValid()) return;
    const GameCore::ResourceTypes resource = plot->GetResourceType();
    const GameCore::ImprovementTypes improvement = plot->GetImprovementType();
    if (resource == GameCore::ResourceTypes::NO_RESOURCE ||
        improvement == GameCore::ImprovementTypes::NO_IMPROVEMENT) return;
    for (PlayerIndustry & industry : m_aPlayerIndustries.edit())
        if (industry.m_ePlayer == player && industry.m_eResource == resource)
            return;
}

// Linux XP2 RVA 0x2649ad0
void Manager::ReactivateIndustry(GameCore::PlayerTypes player, GameCore::PlotCoord location) {
    const GameCore::Map::Instance * map = Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * plot = map->GetPlot(location);
    if (player == GameCore::PlayerTypes::NO_PLAYER || !location.IsValid()) return;
    const GameCore::ResourceTypes resource = plot->GetResourceType();
    const GameCore::ImprovementTypes improvement = plot->GetImprovementType();
    if (resource == GameCore::ResourceTypes::NO_RESOURCE ||
        improvement == GameCore::ImprovementTypes::NO_IMPROVEMENT) return;
    for (PlayerIndustry industry : m_aPlayerIndustries.edit())
        if (industry.m_ePlayer == player && industry.m_eResource == resource)
            return;
}

// Linux XP2 RVA 0x2648ce0
void Manager::FoundCorporation(GameCore::PlayerTypes player, GameCore::PlotCoord location) {
    if (player != GameCore::PlayerTypes::NO_PLAYER && location.IsValid()) {
        const GameCore::Map::Instance * map = Context::Globals::GetMap();
        const GameCore::Map::Plot::Instance * plot = map->GetPlot(location);
        const GameCore::ResourceTypes resource = plot->GetResourceType();
        if (resource != GameCore::ResourceTypes::NO_RESOURCE) {
            for (auto* it = m_aPlayerCorporations.edit().begin(); it != m_aPlayerCorporations.edit().end();) {
                bool mustIncrementIterator = true;
                if (it->m_eResource == resource) {
                    const GameCore::PlayerTypes previousOwner = it->m_ePlayer;
                    GameCore::PlotCoord previousLocation = it->m_kLocation;
                    ::String::BasicU8 corporationName = it->m_sName;
                    const GameCore::ImprovementTypes improvement =
                        map->GetPlot(previousLocation)->GetImprovementType();
                    if (improvement != GameCore::ImprovementTypes::NO_IMPROVEMENT) {
                        GameCore::Map::Improvement::Builder & builder =
                            Context::Globals::EditMap()->GetImprovementBuilder();
                        builder.SetImprovementType(previousLocation.x, previousLocation.y,
                                                   GameCore::ImprovementTypes::NO_IMPROVEMENT, previousOwner,
                                                   GameCore::DirectionTypes::NO_DIRECTION, false);
                        // The callback removes the current corporation.
                        mustIncrementIterator = false;
                        const int controlled = GetNumControlledResources(previousOwner, resource);
                        Reporting::Event::Send(0x92fe2b1fu,
                                               previousLocation, static_cast<int>(previousOwner),
                                               static_cast<int>(resource), controlled);
                        const GameCore::Definition::Resource * resourceInfo =
                            Definitions::GetResourceDefinitions().At(static_cast<unsigned int>(resource));
                        if (resourceInfo) {
                            Localization::String message;
                            message = Localization::Lookup("LOC_NOTIFICATION_CORPORATION_LOST_MESSAGE");
                            Localization::String summary;
                            summary = Localization::Lookup("LOC_NOTIFICATION_CORPORATION_LOST_SUMMARY");
                            const GameCore::CivilizationTypes civilizationType =
                                Context::Globals::GetPlayer(player).GetCivilizationType();
                            const GameCore::Definition::Civilization * civilization =
                                Definitions::GetCivilizationDefinitions().Find(static_cast<unsigned int>(civilizationType));
                            if (civilization) summary << civilization->GetName();
                            ::String::Basic resourceIcon("[ICON_");
                            resourceIcon.Append(resourceInfo->GetTypeName());
                            resourceIcon.AppendLiteral<2>("]");
                            summary << resourceIcon.c_str();
                            summary << resourceInfo->GetName();
                            summary << corporationName.c_str();
                            Reporting::Notification::Send(
                                previousOwner, 0x4e8a93d6u,
                                previousLocation, message, summary);
                        }
                    }
                }
                if (mustIncrementIterator) ++it;
            }
            PlayerCorporation corporation;
            corporation.m_ePlayer = player;
            corporation.m_eResource = resource;
            corporation.m_bDisabled = false;
            corporation.m_kLocation = location;
            m_aPlayerCorporations.edit().push_back(corporation);
            const int controlled = GetNumControlledResources(player, resource);
            Reporting::Event::Send(0xe5612b81u, location,
                                   static_cast<int>(player), static_cast<int>(resource), controlled);
        }
    }
}

// Linux XP2 RVA 0x264bbe0
const ::String::BasicU8 Manager::GetCorporationName(GameCore::PlayerTypes player,
                                                    GameCore::ResourceTypes resource) const {
    for (PlayerCorporation corporation : m_aPlayerCorporations.get())
        if (corporation.m_ePlayer == player && corporation.m_eResource == resource &&
            corporation.m_sName != String::Base<String::UTF8>::EmptyString)
            return corporation.m_sName;
    return ::String::BasicU8(String::Base<String::UTF8>::EmptyString);
}

// Linux XP2 RVA 0x264bcd0
void Manager::SetCorporationName(GameCore::PlayerTypes player,
                                 GameCore::ResourceTypes resource,
                                 ::String::BasicU8 name) {
    for (PlayerCorporation & corporation : m_aPlayerCorporations.edit()) {
        if (corporation.m_ePlayer != player || corporation.m_eResource != resource) continue;
        corporation.m_sName = name;
        Reporting::Event::Send(0xd924d25eu, corporation.m_kLocation,
                               static_cast<int>(player), static_cast<int>(resource));
        return;
    }
}

// Linux XP2 RVA 0x264a3e0
bool Manager::IsAllowedToUse(GameCore::PlayerTypes player) const {
    if (IsActive()) {
    if (Context::Globals::GetConfiguration()->IsAnyMultiplayer()) {
        if (Player::Manager::Get().IsHuman(player)) {
            const GameCore::AllowanceTypes allowance =
                Capabilities::Manager::Get().GetAllowance(player, 0x10c40410u);
            return allowance == GameCore::AllowanceTypes::Full ||
                   allowance == GameCore::AllowanceTypes::View;
        }
        return true;
    }
    const GameCore::PlayerTypes local = Game::GetInstance().GetLocalPlayer();
    if (local == GameCore::PlayerTypes::NO_PLAYER) return true;
    return Capabilities::Manager::Get().GetAllowance(local, 0x10c40410u) ==
        GameCore::AllowanceTypes::Full;
    }
    return false;
}

// Linux XP2 RVA 0x26471e0
void Manager::HandleLogging(::String::Basic eventType, GameCore::ResourceTypes resource, int amount,
                            GameCore::PlayerTypes player) {
    auto* log = Context::Globals::GetLogging()->GetLogFile(0x3a65e180u);
    if (log && log->IsEnabled() && resource != GameCore::ResourceTypes::NO_RESOURCE) {
        const auto* resourceInfo = Definitions::GetResourceDefinitions().At(static_cast<uint>(resource));
        log->Message("%d, %s, %s, %d, %s", Context::Globals::GetGame()->GetCurrentGameTurn(),
                     eventType.c_str(), resourceInfo->GetName(), amount,
                     GameCore::Player::Manager::GetInstance().GetCivilizationName(player));
    }
}

} // namespace GameCore::Game::Economic

// Linux XP2 RVA 0x264bd80
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Economic::ResourceMonopolySummary & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x264bdd0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Economic::PlayerIndustry & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x264be20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Economic::PlayerCorporation & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace Serialization {

IStream& operator>>(IStream& stream, GameCore::Game::Economic::Manager& value) {
    int version;
    stream >> version;
    stream >> value.m_aPlayerControlledResources;
    stream >> value.m_aResourceMonopolies;
    stream >> value.m_aPlayerIndustries;
    stream >> value.m_aPlayerCorporations;
    return stream;
}

} // namespace Serialization

namespace GameCore::Game::Economic {

const GameCore::Game::Economic::Manager & Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

bool Manager::IsActive() const {
    const auto& capabilities = Capabilities::Manager::Get();
    return capabilities.HasCapability(0x10c40410u) != false;
}

void Manager::GetPlayerIndustries(PlayerIndustryArray & buffer) const {
    buffer.clear();
#ifdef _MSC_VER
    for (PlayerIndustry source : m_aPlayerIndustries.get()) {
        PlayerIndustry industry;
        industry.m_ePlayer = source.m_ePlayer;
        industry.m_eResource = source.m_eResource;
        industry.m_bDisabled = source.m_bDisabled;
        buffer.push_back(industry);
    }
#else
    for (const PlayerIndustry & source : m_aPlayerIndustries.get()) {
        const GameCore::PlayerTypes player = source.m_ePlayer;
        const GameCore::ResourceTypes resource = source.m_eResource;
        unsigned char disabled = *reinterpret_cast<const unsigned char *>(&source.m_bDisabled);
        PlayerIndustry industry;
        industry.m_ePlayer = player;
        industry.m_eResource = resource;
        disabled &= 1;
        *reinterpret_cast<unsigned char *>(&industry.m_bDisabled) = disabled;
        buffer.push_back(industry);
    }
#endif
}

} // namespace GameCore::Game::Economic
