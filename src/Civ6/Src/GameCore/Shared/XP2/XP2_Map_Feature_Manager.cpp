#include <EASTL/vector.h>

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_BlockAllocator.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_XP2.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RealismSetting.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Damage.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcanoCivilization.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Yield.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"

#include "Civ6/Src/GameCore/XP2/Target/Target_Map_Instance.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ILogging.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"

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

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"

#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.h"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"

#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"

#include "WIP/ASL.Shared/Public/Emu/MSVC/ASL.MSVCXhash2012.h"

#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_map"

#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_set"

#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"

#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"

#include "CivTech/Libs/Platform/Common/Platform_Atomics.h"

#include "CivTech/Libs/String/Common/String_Palette.h"

#include "CivTech/Libs/Types/Types_List.h"

#include "CivTech/Libs/Types/Types_BitField.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"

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

#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"

#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"

#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"

#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"

#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"

#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"

#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"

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

#include "CivTech/Libs/Math/Common/Math_Hex.h"

#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

#include <algorithm>

namespace GameCore {

extern int NUM_YIELD_TYPES;

} // namespace GameCore

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"

#include "Civ6/Src/GameCore/Shared/Serialization_STL.h"

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesArray.h"

#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"

#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"

namespace Serialization {

// Linux XP2 RVA 0x2dd1b00
IStream& operator>>(IStream& stream, GameCore::Map::Feature::ExtraYield& value) {
    int version;
    stream >> version;
    stream >> value.m_eYield;
    stream >> value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2dd1b80
IStream& operator>>(IStream& stream, GameCore::Map::Feature::FeatureYields& value) {
    int version;
    stream >> version;
    stream >> value.m_iPlotIndex;
    stream >> value.m_aExtraYields;
    return stream;
}

static const int Ice_CurrentVersion = 2;

// Linux XP2 RVA 0x2dd1bc0
OStream& operator<<(OStream& stream, const GameCore::Map::Feature::Ice& value) {
    stream << Ice_CurrentVersion;
    stream << value.m_iPlotIndex;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eIceLossEvent), GameCore::Definitions::GetRandomEventDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2dd1c00
IStream& operator>>(IStream& stream, GameCore::Map::Feature::Ice& value) {
    int version;
    stream >> version;
    stream >> value.m_iPlotIndex;
    if (version == 1) {
        stream >> value.m_eIceLossEvent;
    } else {
        value.m_eIceLossEvent = static_cast<GameCore::RandomEventTypes>(
            ReadHashToIndex(stream, GameCore::Definitions::GetRandomEventDefinitions()));
    }
    return stream;
}

static const int Eruption_CurrentVersion = 7;

// Linux XP2 RVA 0x2dd1c60
OStream& operator<<(OStream& stream, const GameCore::Map::Feature::Eruption& value) {
    stream << Eruption_CurrentVersion;
    stream << value.m_iTurn;
    stream << value.m_iDuration;
    EnumToStream(stream, value.m_eSeverity);
    return stream;
}

// Linux XP2 RVA 0x2dd1cb0
IStream& operator>>(IStream& stream, GameCore::Map::Feature::Eruption& value) {
    int version;
    stream >> version;
    stream >> value.m_iTurn;
    ReadVersioned(stream, value.m_iDuration, version, 7, 0);
    EnumFromStream(stream, value.m_eSeverity);
    return stream;
}

static const int Volcano_CurrentVersion = 5;

// Linux XP2 RVA 0x2dd1d20
OStream& operator<<(OStream& stream, const GameCore::Map::Feature::Volcano& value) {
    stream << Volcano_CurrentVersion;
    stream << value.m_eVolcano;
    stream << value.m_iPlotIndex;
    stream << value.m_uiDiscoveringCivHash;
    stream << value.m_iTurnActive;
    stream << value.m_szCustomName;
    stream << value.m_aEruptions;
    stream << value.m_affectedPlots;
    stream << value.m_eruptionChanceBySeverity;
    stream << value.m_eruptionPeriodsBySeverity;
    return stream;
}

// Linux XP2 RVA 0x2dd1dc0
IStream& operator>>(IStream& stream, GameCore::Map::Feature::Volcano& value) {
    int version;
    stream >> version;
    stream >> value.m_eVolcano;
    stream >> value.m_iPlotIndex;
    stream >> value.m_uiDiscoveringCivHash;
    stream >> value.m_iTurnActive;
    stream >> value.m_szCustomName;
    stream >> value.m_aEruptions;
    ReadVersioned(stream, value.m_affectedPlots, version, 3, value.m_affectedPlots);
    ReadVersioned(stream, value.m_eruptionChanceBySeverity, version, 3, value.m_eruptionChanceBySeverity);
    ReadVersioned(stream, value.m_eruptionPeriodsBySeverity, version, 3, value.m_eruptionPeriodsBySeverity);
    if (version < 3) value.StoreVolcanoData();
    return stream;
}

static const int NaturalWonderVolcano_CurrentVersion = 5;

// Linux XP2 RVA 0x2dd20b0
OStream& operator<<(OStream& stream, const GameCore::Map::Feature::NaturalWonderVolcano& value) {
    stream << NaturalWonderVolcano_CurrentVersion;
    stream << value.m_eNaturalWonderVolcano;
    stream << value.m_aPlotIndices;
    stream << value.m_aEruptions;
    return stream;
}

// Linux XP2 RVA 0x2dd2100
IStream& operator>>(IStream& stream, GameCore::Map::Feature::NaturalWonderVolcano& value) {
    int version;
    stream >> version;
    stream >> value.m_eNaturalWonderVolcano;
    stream >> value.m_aPlotIndices;
    stream >> value.m_aEruptions;
    return stream;
}

} // namespace Serialization

namespace GameCore::Map::Feature {

// Linux XP2 RVA 0x2dd2150
int Volcano::GetEruptions(RandomEventSeverityTypes eSeverity) const {
    int count = 0;
    for (const auto& event : m_aEruptions)
        if (static_cast<int>(eSeverity) < 0 || event.m_eSeverity == eSeverity) ++count;
    return count;
}

// Linux XP2 RVA 0x2dd21a0
void Volcano::SetErupting(const Eruption& kEruption) {
    m_aEruptions.push_back(kEruption);
    if (Context::Globals::IsGenerating()) return;

    const Map::Instance& map = Map::GetInstance();
    Reporting::Event::Send(Reporting::Event::Type(0xfc5eac6eu, 0x280f6a6fu),
        Reporting::Value(0x8c468e3cu, map.GetPlotXY(m_iPlotIndex)),
        Reporting::Value(0x15808e44u, true),
        Reporting::Value(0xf36f4928u, static_cast<int>(Context::Globals::GetMap()
            ->GetPlayerVisibility().GetVisibility(Context::Globals::GetLocalObserver())
            .GetRevealedState(m_iPlotIndex))));

    for (int iPlotIndex : m_affectedPlots) {
        Reporting::Event::Send(Reporting::Event::Type(0xfc5eac6eu, 0x280f6a6fu),
            Reporting::Value(0x8c468e3cu, map.GetPlotXY(iPlotIndex)),
            Reporting::Value(0x15808e44u, true),
            Reporting::Value(0xf36f4928u, static_cast<int>(Context::Globals::GetMap()
                ->GetPlayerVisibility().GetVisibility(Context::Globals::GetLocalObserver())
                .GetRevealedState(iPlotIndex))));
    }
}

// Linux XP2 RVA 0x2dd1e90
void Volcano::StoreVolcanoData() {
    if (m_iPlotIndex == -1) return;

    const auto& map = Context::Globals::GetMap();
    const auto* plot = map->GetPlot(m_iPlotIndex);
    map->IterateNeighbors(plot, 1, [&affectedPlots = m_affectedPlots](const Map::Plot::Instance* neighbor) {
        affectedPlots.push_back(neighbor->GetIndex());
    });

    const auto& randomEvents = Game::RandomEvents::Get();
    const FixedPointT<8> expectedTurns(randomEvents.GetExpectedGameTurns());
    const auto realism = Context::Globals::GetConfiguration()->GetRealism();
    const auto& definitions = Definitions::GetRandomEventDefinitions();
    for (const auto& definition : definitions) {
        if (!definition || definition->GetEffectOperatorTypeHash() != 0x31fbdf53u) continue;
        const int severity = definition->GetSeverity();
        while (severity >= static_cast<int>(m_eruptionPeriodsBySeverity.size())) {
            m_eruptionPeriodsBySeverity.push_back(FixedPointT<8>(-1));
            m_eruptionChanceBySeverity.push_back(FixedPointT<8>(0));
        }
        const float frequency = randomEvents.GetFrequency(realism,
            static_cast<RandomEventTypes>(definition->GetCollectionIndex()));
        if (!(frequency > 0.0f)) continue;
        m_eruptionPeriodsBySeverity[severity] = expectedTurns / FixedPointT<8>(frequency);
        m_eruptionChanceBySeverity[severity] = FixedPointT<8>(100) / m_eruptionPeriodsBySeverity[severity];
    }
}

// Linux XP2 RVA 0x2dd2410
void Volcano::DoTurn(int iCurrentTurn) {
    if (m_aEruptions.empty()) return;
    const auto& eruption = m_aEruptions.back();
    if (eruption.m_iTurn + eruption.m_iDuration != iCurrentTurn) return;

    const Map::Instance& map = Map::GetInstance();
    Reporting::Event::Send(Reporting::Event::Type(0xfc5eac6eu, 0x280f6a6fu),
        Reporting::Value(0x8c468e3cu, map.GetPlotXY(m_iPlotIndex)),
        Reporting::Value(0x15808e44u, false),
        Reporting::Value(0xf36f4928u, static_cast<int>(Context::Globals::GetMap()
            ->GetPlayerVisibility().GetVisibility(Context::Globals::GetLocalObserver())
            .GetRevealedState(m_iPlotIndex))));

    for (int iPlotIndex : m_affectedPlots) {
        Reporting::Event::Send(Reporting::Event::Type(0xfc5eac6eu, 0x280f6a6fu),
            Reporting::Value(0x8c468e3cu, map.GetPlotXY(iPlotIndex)),
            Reporting::Value(0x15808e44u, false),
            Reporting::Value(0xf36f4928u, static_cast<int>(Context::Globals::GetMap()
                ->GetPlayerVisibility().GetVisibility(Context::Globals::GetLocalObserver())
                .GetRevealedState(iPlotIndex))));
    }
}

// Linux XP2 RVA 0x2dd2670
bool Volcano::IsErupting(RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const {
    if (!m_aEruptions.empty()) {
        const int turn = Game::GetInstance().GetCurrentGameTurn();
        const auto& event = m_aEruptions.back();
        const int end = event.m_iTurn + event.m_iDuration;
        if (end <= turn) return false;
        if (pSeverityOut) *pSeverityOut = event.m_eSeverity;
        if (piRemainingTurns) *piRemainingTurns = event.m_iTurn - turn + event.m_iDuration;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2dd26e0
int NaturalWonderVolcano::GetEruptions(RandomEventSeverityTypes eSeverity) const {
    int count = 0;
    for (const auto& event : m_aEruptions)
        if (static_cast<int>(eSeverity) < 0 || event.m_eSeverity == eSeverity) ++count;
    return count;
}

// Linux XP2 RVA 0x2dd2730
void NaturalWonderVolcano::SetErupting(const Eruption& kEruption) {
    m_aEruptions.push_back(kEruption);
    if (Context::Globals::IsGenerating()) return;
    const auto& map = Map::GetInstance();
    if (m_aPlotIndices.empty()) return;

    Reporting::Event::Send(Reporting::Event::Type(0xfc5eac6eu, 0x280f6a6fu),
        Reporting::Value(0x8c468e3cu, map.GetPlotXY(m_aPlotIndices.front())),
        Reporting::Value(0x15808e44u, true),
        Reporting::Value(0xf36f4928u, static_cast<int>(Context::Globals::GetMap()
            ->GetPlayerVisibility().GetVisibility(Context::Globals::GetLocalObserver())
            .GetRevealedState(m_aPlotIndices.front()))));
}

// Linux XP2 RVA 0x2dd2880
void NaturalWonderVolcano::DoTurn(int iCurrentTurn) {
    if (m_aEruptions.empty()) return;
    const auto& eruption = m_aEruptions.back();
    if (eruption.m_iTurn + eruption.m_iDuration != iCurrentTurn) return;
    const auto& map = Map::GetInstance();
    if (m_aPlotIndices.empty()) return;

    Reporting::Event::Send(Reporting::Event::Type(0xfc5eac6eu, 0x280f6a6fu),
        Reporting::Value(0x8c468e3cu, map.GetPlotXY(m_aPlotIndices.front())),
        Reporting::Value(0x15808e44u, false),
        Reporting::Value(0xf36f4928u, static_cast<int>(Context::Globals::GetMap()
            ->GetPlayerVisibility().GetVisibility(Context::Globals::GetLocalObserver())
            .GetRevealedState(m_aPlotIndices.front()))));
}

// Linux XP2 RVA 0x2dd29e0
bool NaturalWonderVolcano::IsErupting(RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const {
    if (!m_aEruptions.empty()) {
        const int turn = Game::GetInstance().GetCurrentGameTurn();
        const auto& event = m_aEruptions.back();
        const int end = event.m_iTurn + event.m_iDuration;
        if (end <= turn) return false;
        if (pSeverityOut) *pSeverityOut = event.m_eSeverity;
        if (piRemainingTurns) *piRemainingTurns = event.m_iTurn - turn + event.m_iDuration;
        return true;
    }
    return false;
}

} // namespace GameCore::Map::Feature

namespace GameCore::Map {

// Linux XP2 RVA 0x2dd2a50
const GameCore::Map::Feature::Manager & Feature::Manager::Get() {
    return *static_cast<const Feature::Manager*>(Map::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2dd2ab0
GameCore::Map::Feature::Manager & Feature::Manager::Edit() {
    return *static_cast<Feature::Manager*>(Map::EditInstance().EditComponentByIndex(ms_uiComponentIndex));
}

} // namespace GameCore::Map

namespace GameCore::Map::Feature {

// Linux XP2 RVA 0x2dd2b10
void Manager::RegisterComponent(const char * pszComponentID,
                                GameCore::Map::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = GameCore::Map::EditInstance().RegisterComponent(pszComponentID, kFunc);
}

// Linux XP2 RVA 0x2dd2b80
GameCore::Map::Feature::Manager * Manager::CreateComponent(GameCore::Map::IInstance * owner) {
    return new (Platform::GetMemBlockType(),
        C6_GAME_FILE(R"(Shared\XP2\XP2_Map_Feature_Manager.cpp)", "Shared/XP2/XP2_Map_Feature_Manager.cpp"),
        457, 0x33, 0) Manager(owner);
}

// Linux XP2 RVA 0x2dd2c00
Manager::Manager(GameCore::Map::IInstance * pkParent)
    : GameCore::Map::Component::IInstance(pkParent),
      m_syncArchive(*this, AutoVariableString("Feature::Manager"),
                    AutoVariable::GetSyncManager()),
      m_aPlotExtraYields(AutoVariableString("m_aPlotExtraYields"), m_syncArchive),
      m_aVolcanoes(AutoVariableString("m_aVolcanoes"), m_syncArchive),
      m_aNaturalWonderVolcanoes(AutoVariableString("m_aNaturalWonderVolcanoes"), m_syncArchive),
      m_aVolcanoPlots(AutoVariableString("m_aVolcanoPlots"), m_syncArchive),
      m_aIcePlots(AutoVariableString("m_aIcePlots"), m_syncArchive),
      NW_VOLCANO_FLAG(0x80000000u),
      m_mVolcanoes(eastl::allocator("EASTL map")) {}

} // namespace GameCore::Map::Feature

namespace GameCore::Map {

// Linux XP2 RVA 0x2dd2ea0
void Feature::Manager::Initialize(GameCore::Map::IInstance * pkParent) {
    m_pkParent = pkParent;
    Reset();
}

} // namespace GameCore::Map

// Linux XP2 RVA 0x2dd2eb0
void GameCore::Map::Feature::Manager::Uninitialize() {
}

namespace GameCore::Map::Feature {

// Linux XP2 RVA 0x2dd2ec0
void Manager::Reset() {
    const int iPlotCount = GameCore::Map::GetInstance().GetPlotCount();
    GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<
        GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> zeroYields;
    zeroYields.Initialize(0);
    m_aPlotExtraYields.edit().Initialize(iPlotCount, zeroYields);

    eastl::vector<int, eastl::allocator> emptyList;
    m_aVolcanoPlots.edit().Initialize(iPlotCount, emptyList);
    m_aVolcanoes.edit().clear();
    m_aNaturalWonderVolcanoes.edit().clear();
    m_aIcePlots.edit().clear();
    m_mVolcanoes.clear();
}

// Linux XP2 RVA 0x2dd2fd0
bool Manager::Read(Serialization::IStream & loadFrom, uint) {
    int iVersion;
    loadFrom >> iVersion;
    if (iVersion < 4) {
        const int iPlotCount = GameCore::Map::GetInstance().GetPlotCount();
        GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<
            GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> zeroYields;
        zeroYields.Initialize(0);
        m_aPlotExtraYields.edit().Initialize(iPlotCount, zeroYields);
        eastl::vector<int, eastl::allocator> emptyList;
        m_aVolcanoPlots.edit().Initialize(iPlotCount, emptyList);

        eastl::vector<GameCore::Map::Feature::FeatureYields, eastl::allocator> tempList;
        loadFrom >> tempList;
        for (const auto & featureYield : tempList) {
            auto & plotYieldList = m_aPlotExtraYields.edit()[featureYield.m_iPlotIndex];
            for (const auto & extraYield : featureYield.m_aExtraYields)
                plotYieldList[static_cast<int>(extraYield.m_eYield)] += extraYield.m_iAmount;
        }
    }
    Serialization::ReadVersioned(loadFrom, m_aPlotExtraYields, iVersion, 4, m_aPlotExtraYields);
    loadFrom >> m_aVolcanoes;
    Serialization::ReadVersioned(loadFrom, m_aNaturalWonderVolcanoes, iVersion, 2,
                                 m_aNaturalWonderVolcanoes);
    Serialization::ReadVersioned(loadFrom, m_aVolcanoPlots, iVersion, 5, m_aVolcanoPlots);
    Serialization::ReadVersioned(loadFrom, m_aIcePlots, iVersion, 6, m_aIcePlots);
    RebuildVolcanoMap();
    if (iVersion <= 6) {
        for (const auto & kPlot : m_aIcePlots.get()) {
            if (kPlot.m_eIceLossEvent == static_cast<RandomEventTypes>(-1)) continue;
            if (auto * pkPlot = GameCore::Map::EditInstance().EditPlot(kPlot.m_iPlotIndex))
                pkPlot->SetFeatureAsVolatile(true);
        }
    }
    CalculateSusceptibleTiles();
    return true;
}

const int Manager_CurrentVersion = 7;

// Linux XP2 RVA 0x2dd35a0
bool Manager::Write(Serialization::OStream& out) const {
    out << Manager_CurrentVersion;
    out << m_aPlotExtraYields;
    out << m_aVolcanoes;
    out << m_aNaturalWonderVolcanoes;
    out << m_aVolcanoPlots;
    out << m_aIcePlots;
    return true;
}

} // namespace GameCore::Map::Feature

namespace GameCore::Map {

// Linux XP2 RVA 0x2dd3610
void Feature::Manager::DoTurn() {
    UpdateVolcanoes();
    CalculateSusceptibleTiles();
}

} // namespace GameCore::Map

namespace GameCore::Map::Feature {

// Linux XP2 RVA 0x2dd3630
void Manager::UpdateVolcanoes() {
    const int turn = GetParent().GetGame()->GetCurrentGameTurn();
    for (auto& site : m_aVolcanoes.edit()) site.DoTurn(turn);
    for (auto& site : m_aNaturalWonderVolcanoes.edit()) site.DoTurn(turn);
}

// Linux XP2 RVA 0x2dd36f0
void Manager::AddPlotYield(int iPlotIndex, GameCore::YieldTypes eYield, int iAmount) {
    const GameCore::Map::Plot::Instance * pkPlot =
        GameCore::Context::Globals::GetMap()->GetPlot(iPlotIndex);
    if (pkPlot != nullptr && iAmount > 0) {
        if (GameCore::Context::Globals::GetLocalObserverVisibility().IsVisible(pkPlot->GetLocation())) {
            const GameCore::Player::CityID kPlotCity = pkPlot->GetCityAttributes().GetOwningCity();
            const GameCore::City::Instance * const pkCity =
                GameCore::City::CManager::GetCity(kPlotCity);
            Localization::String szString;
            switch (eYield) {
            case GameCore::YieldTypes::OLD_YIELD_FOOD:
                szString = static_cast<const Localization::String &>(
                    Localization::Lookup("LOC_WORLD_FOOD_INCREASE_FLOATER"));
                break;
            case GameCore::YieldTypes::OLD_YIELD_PRODUCTION:
                szString = static_cast<const Localization::String &>(
                    Localization::Lookup("LOC_WORLD_PRODUCTION_INCREASE_FLOATER"));
                break;
            case GameCore::YieldTypes::OLD_YIELD_GOLD:
                szString = static_cast<const Localization::String &>(
                    Localization::Lookup("LOC_WORLD_GOLD_INCREASE_FLOATER"));
                break;
            case GameCore::YieldTypes::OLD_YIELD_SCIENCE:
                szString = static_cast<const Localization::String &>(
                    Localization::Lookup("LOC_WORLD_SCIENCE_INCREASE_FLOATER"));
                break;
            case GameCore::YieldTypes::OLD_YIELD_CULTURE:
                szString = static_cast<const Localization::String &>(
                    Localization::Lookup("LOC_WORLD_CULTURE_INCREASE_FLOATER"));
                break;
            case GameCore::YieldTypes::OLD_YIELD_FAITH:
                szString = static_cast<const Localization::String &>(
                    Localization::Lookup("LOC_WORLD_FAITH_INCREASE_FLOATER"));
                break;
            default:
                break;
            }
            szString << iAmount;
            GameCore::Player::CityID kID;
            if (pkCity) kID = pkCity->GetComponentID();
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0x45b517d6u, static_cast<uint>(eYield)), kID,
                pkPlot->GetLocation(), szString);
        }
    }
    m_aPlotExtraYields.edit()[iPlotIndex][static_cast<int>(eYield)] += iAmount;
}

// Linux XP2 RVA 0x2dd39b0
int Manager::GetPlotYield(int iPlotIndex, GameCore::YieldTypes eYield) const {
    return m_aPlotExtraYields.get()[iPlotIndex][static_cast<int>(eYield)];
}

// Linux XP2 RVA 0x2dd39d0
void Manager::RemovePlotYield(int iPlotIndex, GameCore::YieldTypes eYield,
                              int iReductionAmount) {
    const GameCore::Map::Plot::Instance * pkPlot =
        GameCore::Context::Globals::GetMap()->GetPlot(iPlotIndex);
    if (pkPlot != nullptr && iReductionAmount > 0 &&
        GameCore::Context::Globals::GetLocalObserverVisibility().IsVisible(pkPlot->GetLocation())) {
        const GameCore::Player::CityID kPlotCity = pkPlot->GetCityAttributes().GetOwningCity();
        const GameCore::City::Instance * const pkCity = GameCore::City::CManager::GetCity(kPlotCity);
        Localization::String szString;
        switch (eYield) {
        case GameCore::YieldTypes::OLD_YIELD_FOOD:
            szString = static_cast<const Localization::String &>(
                Localization::Lookup("LOC_WORLD_FOOD_DECREASE_FLOATER"));
            break;
        case GameCore::YieldTypes::OLD_YIELD_PRODUCTION:
            szString = static_cast<const Localization::String &>(
                Localization::Lookup("LOC_WORLD_PRODUCTION_DECREASE_FLOATER"));
            break;
        case GameCore::YieldTypes::OLD_YIELD_GOLD:
            szString = static_cast<const Localization::String &>(
                Localization::Lookup("LOC_WORLD_GOLD_DECREASE_FLOATER"));
            break;
        case GameCore::YieldTypes::OLD_YIELD_SCIENCE:
            szString = static_cast<const Localization::String &>(
                Localization::Lookup("LOC_WORLD_SCIENCE_DECREASE_FLOATER"));
            break;
        case GameCore::YieldTypes::OLD_YIELD_CULTURE:
            szString = static_cast<const Localization::String &>(
                Localization::Lookup("LOC_WORLD_CULTURE_DECREASE_FLOATER"));
            break;
        case GameCore::YieldTypes::OLD_YIELD_FAITH:
            szString = static_cast<const Localization::String &>(
                Localization::Lookup("LOC_WORLD_FAITH_DECREASE_FLOATER"));
            break;
        default:
            break;
        }
        szString << iReductionAmount;
        GameCore::Player::CityID kID;
        if (pkCity) kID = pkCity->GetComponentID();
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x45b517d6u, static_cast<uint>(eYield)), kID,
            pkPlot->GetLocation(), szString);
    }
    m_aPlotExtraYields.edit()[iPlotIndex][static_cast<int>(eYield)] -= iReductionAmount;
}

// Linux XP2 RVA 0x2dd3c90
int Manager::ComputePlotYieldDrop(int iPlotIndex, GameCore::YieldTypes eYield,
                                  int iPercentChance) {
    int iReturnValue = 0;
    const GameCore::Map::Plot::Instance * pkPlot = GameCore::Context::Globals::GetMap()->GetPlot(iPlotIndex);
    if (pkPlot && iPercentChance > 0) {
        if (iPercentChance > 100) iPercentChance = 100;
        int iExistingYield = m_aPlotExtraYields.get()[iPlotIndex][static_cast<int>(eYield)];
        if (iExistingYield > 0) {
            int iTotalChanceHundredths = iExistingYield * iPercentChance;
            iReturnValue = iTotalChanceHundredths / 100;
            int iPossibleRemovalChance = iTotalChanceHundredths - iReturnValue * 100;
            int iDiceRoll = GameCore::Game::GetInstance().GetRandNum(100, "Remove Fertility Chance");
            if (iDiceRoll < iPossibleRemovalChance) {
                ++iReturnValue;
            }
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2dd3d50
int Manager::DropAllYields(int iPlotIndex, int iPercentChance) {
    int iReturnValue = 0;
    for (int iI = 0; iI < GameCore::NUM_YIELD_TYPES; ++iI) {
        const int iDrop = ComputePlotYieldDrop(iPlotIndex,
            static_cast<GameCore::YieldTypes>(iI), iPercentChance);
        if (iDrop > 0) {
            RemovePlotYield(iPlotIndex, static_cast<GameCore::YieldTypes>(iI), iDrop);
            iReturnValue += iDrop;
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2dd3dd0
void Manager::AddVolcano(int iPlotIndex) {
    Volcano newItem;
    newItem.m_iPlotIndex = iPlotIndex;
    newItem.m_uiDiscoveringCivHash = 0;
    newItem.m_eVolcano = static_cast<NamedVolcanoTypes>(-1);
    newItem.m_iTurnActive = -1;
    newItem.m_szCustomName = "";
    m_aVolcanoes.edit().push_back(newItem);
    m_mVolcanoes[iPlotIndex] = static_cast<uint>(m_aVolcanoes.get().size() - 1);
    m_aVolcanoes.edit().back().StoreVolcanoData();
}

// Linux XP2 RVA 0x2dd3eb0
void Manager::DiscoverVolcano(int iPlotIndex, CivilizationTypes eDiscoveringCiv) {
    for (auto it = m_aVolcanoes.edit().begin(); it != m_aVolcanoes.edit().end(); ++it) {
        if (it->m_iPlotIndex != iPlotIndex) continue;
        if (it->m_uiDiscoveringCivHash) break;
        it->m_uiDiscoveringCivHash = static_cast<uint>(eDiscoveringCiv);
        it->m_eVolcano = ChooseVolcanoName(eDiscoveringCiv);
    }
}

// Linux XP2 RVA 0x2dd4200
void Manager::SetVolcanoActive(bool bMustBeNamed) {
    const int iGameTurn = GameCore::Game::GetInstance().GetCurrentGameTurn();
    const int iTotalVolcanoes = GetNumNormalVolcanoes(bMustBeNamed);
    const int iActiveVolcanoes = GetNumActiveVolcanoes();
    const int iInactiveVolcanoes = iTotalVolcanoes - iActiveVolcanoes;
    if (iInactiveVolcanoes <= 0) return;
    const int iDieRoll = GameCore::Game::GetInstance().GetRandNum(
        static_cast<unsigned short>(iInactiveVolcanoes), "Choose Active Volcano Roll");
    int iCount = 0;
    for (auto it = m_aVolcanoes.edit().begin();
         it != m_aVolcanoes.edit().end(); ++it) {
        if (!it->IsActive() && (!bMustBeNamed || it->m_eVolcano != static_cast<NamedVolcanoTypes>(-1))) {
            if (iCount >= iDieRoll) {
                it->m_iTurnActive = iGameTurn;
                const GameCore::PlotCoord kLocation =
                    GameCore::Map::GetInstance().GetPlotXY(it->m_iPlotIndex);
                GameCore::Reporting::Event::Send(
                    GameCore::Reporting::Event::Type(0xfc5eac6eu, 0x43086f87u),
                    GameCore::Reporting::Value(0x8c468e3cu, kLocation),
                    GameCore::Reporting::Value(0x15808e44u, true),
                    GameCore::Reporting::Value(0xf36f4928u, static_cast<int>(
                        GameCore::Context::Globals::GetMap()->GetPlayerVisibility()
                            .GetVisibility(GameCore::Context::Globals::GetLocalObserver())
                            .GetRevealedState(static_cast<uint>(it->m_iPlotIndex)))));

                Localization::String szMessage;
                Localization::String szSummary;
                szMessage = static_cast<const Localization::String &>(
                    Localization::Lookup("LOC_NOTIFICATION_VOLCANO_ACTIVE_MESSAGE"));
                szSummary = static_cast<const Localization::String &>(
                    Localization::Lookup("LOC_NOTIFICATION_VOLCANO_ACTIVE_SUMMARY"));
                szSummary << GetVolcanoName(it->m_iPlotIndex);
                for (GameCore::Player::Instance * const & kPlayer :
                     GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
                    if (!kPlayer->GetVisibility().IsRevealed(kLocation)) continue;
                    GameCore::Reporting::Notification::Send(
                        kPlayer->GetID(), 0x83a55269u,
                        kLocation, szMessage, szSummary);
                }
                break;
            }
            ++iCount;
        }
    }
}

// Linux XP2 RVA 0x2dd45d0
void Manager::SetVolcanoInactive(bool bMustBeNamed) {
    const int iGameTurn = GameCore::Game::GetInstance().GetCurrentGameTurn();
    const int iTotalVolcanoes = GetNumNormalVolcanoes(bMustBeNamed);
    const int iActiveVolcanoes = GetNumActiveVolcanoes();
    if (iActiveVolcanoes <= 0) return;
    const int iDieRoll = GameCore::Game::GetInstance().GetRandNum(
        static_cast<unsigned short>(iActiveVolcanoes), "Choose Inactive Volcano Roll");
    int iCount = 0;
    for (auto it = m_aVolcanoes.edit().begin();
         it != m_aVolcanoes.edit().end(); ++it) {
        if (bMustBeNamed && it->m_eVolcano == static_cast<NamedVolcanoTypes>(-1)) continue;
        if (!it->IsActive()) continue;
         
        if (iCount < iDieRoll) {
            ++iCount;
            continue;
        }
        it->m_iTurnActive = -1;
        const GameCore::PlotCoord kLocation =
            GameCore::Map::GetInstance().GetPlotXY(it->m_iPlotIndex);
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xfc5eac6eu, 0x43086f87u),
            GameCore::Reporting::Value(0x8c468e3cu, kLocation),
            GameCore::Reporting::Value(0x15808e44u, true),
            GameCore::Reporting::Value(0xf36f4928u, static_cast<int>(
                GameCore::Context::Globals::GetMap()->GetPlayerVisibility()
                    .GetVisibility(GameCore::Context::Globals::GetLocalObserver())
                    .GetRevealedState(static_cast<uint>(it->m_iPlotIndex)))));

        Localization::String szMessage;
        Localization::String szSummary;
        szMessage = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_VOLCANO_INACTIVE_MESSAGE"));
        szSummary = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_VOLCANO_INACTIVE_SUMMARY"));
        szSummary << GetVolcanoName(it->m_iPlotIndex);
        for (GameCore::Player::Instance * const & kPlayer :
             GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (!kPlayer->GetVisibility().IsRevealed(kLocation)) continue;
            GameCore::Reporting::Notification::Send(
                kPlayer->GetID(), 0xd387ec4du,
                kLocation, szMessage, szSummary);
        }
        break;
    }
    (void)iGameTurn;
    (void)iTotalVolcanoes;
}

// Linux XP2 RVA 0x2dd4990
int Manager::PopulatePossibleEvents(
    GameCore::RealismSettingTypes, GameCore::RandomEventTypes eEvent, float fOccurrences,
    GameCore::Game::PossibleEventList * pkEventList,
    GameCore::Utilities::WeightedVector<int, 1> * pkWeightedList,
    int & iClimateIncreasedWeight) {
    int iWeightAllocated = 0;
    const auto & pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const auto * pkEvent = pRandomEvents.Find(static_cast<uint>(eEvent));
    if (pkEvent && pkEvent->GetEffectOperatorTypeHash() == 0x31fbdf53u && fOccurrences > 0.0f) {
        const int iSeverity = pkEvent->GetSeverity();
        for (auto it = m_aVolcanoes.get().begin(); it != m_aVolcanoes.get().end(); ++it) {
            if (it->IsActive() && it->m_eVolcano != static_cast<NamedVolcanoTypes>(-1)) {
                const int iPreviousOccurrences = it->GetEruptions(
                    static_cast<GameCore::RandomEventSeverityTypes>(iSeverity));
                int iFirstTimeOccurrenceBoost =
                    GameCore::Context::Globals::GetParameters()->RANDOM_EVENT_FIRST_TIME_OCCURRENCE_BOOST();
                if (iPreviousOccurrences > 0) iFirstTimeOccurrenceBoost = 0;
                GameCore::Game::PossibleEvent kNewEvent;
                kNewEvent.m_eRandomEvent = eEvent;
                kNewEvent.m_eRiver = static_cast<GameCore::NamedRiverTypes>(-1);
                kNewEvent.m_eVolcano = it->m_eVolcano;
                kNewEvent.m_eNaturalWonderVolcano = static_cast<GameCore::FeatureTypes>(-1);
                kNewEvent.m_eSeverity = static_cast<GameCore::RandomEventSeverityTypes>(iSeverity);
                pkEventList->push_back(kNewEvent);
                int iWeight = (100 + iFirstTimeOccurrenceBoost) *
                    static_cast<int>(fOccurrences * 10.0f) / 100;
                const int iThisClimateBoost = static_cast<int>(
                    static_cast<float>(iWeight) * static_cast<float>(pkEvent->GetChanceIncreasePerDegree()) *
                    GameCore::Game::Climate::Manager::Get().GetTemperatureChange()) / 100;
                iWeight += iThisClimateBoost;
                GameCore::Game::PossibleEvent * pkMostRecentEvent = &pkEventList->back();
                (void)pkMostRecentEvent;
                const int iEventIndex = static_cast<int>(pkEventList->size()) - 1;
                pkWeightedList->push_back(iEventIndex, iWeight);
                iWeightAllocated += iWeight;
                iClimateIncreasedWeight += iThisClimateBoost;
            }
        }
    }
    return iWeightAllocated;
}

// Linux XP2 RVA 0x2dd4bd0
void Manager::TriggerEvent(GameCore::Game::PossibleEvent & kEvent,
                           GameCore::Game::HistoricalEvent & kThisTurnEvent) {
    int iTilesDamaged = 0;
    int iPopLost = 0;
    int iFertilityAdded = 0;
    int iUnitsLost = 0;
    EruptVolcano(kEvent.m_eVolcano, kEvent.m_eRandomEvent, iTilesDamaged, iPopLost, iUnitsLost);
    SpreadYields(kEvent.m_eVolcano, kEvent.m_eRandomEvent, iFertilityAdded);
    SendNotification(kEvent.m_eVolcano, kEvent.m_eRandomEvent, iTilesDamaged, iPopLost,
                     iUnitsLost, iFertilityAdded);
    const GameCore::PlotCoord kLocation = GetVolcanoLocation(kEvent.m_eVolcano);
    #ifdef _MSC_VER
    kThisTurnEvent.m_iStartPlot = kLocation.IsValid() ? GameCore::Context::Globals::GetMap()->GetPlotIndex(kLocation) : -1;
#else
    kThisTurnEvent.m_iStartPlot = GameCore::Context::Globals::GetMap()->GetPlot(kLocation)->GetIndex();
#endif
    kThisTurnEvent.m_iCurrentPlot = kThisTurnEvent.m_iStartPlot;
    kThisTurnEvent.m_eCurrentDirection = static_cast<GameCore::DirectionTypes>(-1);
    kThisTurnEvent.m_iTilesDamaged += iTilesDamaged;
    kThisTurnEvent.m_iPopLost += iPopLost;
    kThisTurnEvent.m_iUnitsLost += iUnitsLost;
    kThisTurnEvent.m_iFertilityAdded += iFertilityAdded;
    kThisTurnEvent.m_szName = GetVolcanoName(kEvent.m_eVolcano).toUTF8();
}

// Linux XP2 RVA 0x2dd4d20
void Manager::EruptVolcano(GameCore::NamedVolcanoTypes eVolcano,
                           GameCore::RandomEventTypes eEvent,
                           int & iTilesDamaged, int & iPopLost, int & iUnitsLost) {
    const GameCore::PlotCoord kLocation = GetVolcanoLocation(eVolcano);
    auto & kRandEvts = GameCore::Game::RandomEvents::Edit();
    const auto & pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const auto * pEvent = pRandomEvents.Find(static_cast<uint>(eEvent));
    const int gameTurn = GameCore::Game::GetInstance().GetCurrentGameTurn();
    if (pEvent) {
        MarkErupted(eVolcano, pEvent->GetSeverity(), gameTurn);
        const auto & pEventDamages = pEvent->GetDamageCollection();
        GameCore::Game::PlayerRandomDamageArray allDamageDealt;
        const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
        for (const auto * kDamage : pEventDamages) {
            const int iPercentChance = kDamage->GetPercentage();
            for (int iI = 0; iI < 6; ++iI) {
                const GameCore::Map::Plot::Instance * pAdjacentPlot = pkMap->GetAdjacentPlot(
                    kLocation, static_cast<GameCore::DirectionTypes>(iI));
                if (pAdjacentPlot && !pAdjacentPlot->IsImpassable()) {
                    const GameCore::FeatureTypes eFeature = pAdjacentPlot->GetFeatureType();
                    if (eFeature != static_cast<GameCore::FeatureTypes>(-1)) {
                        const auto & pkFeatures = GameCore::Definitions::GetFeatureDefinitions();
                        const auto & pkFeaturesXP2 = GameCore::Definitions::GetFeature_XP2Definitions();
                        const auto * pFeature = pkFeatures.Find(static_cast<uint>(eFeature));
                        if (pFeature) {
                            const auto * pFeature2 = pkFeaturesXP2.Find(pFeature->GetFeatureTypeHash());
                            if (pFeature2) {
                                if (!pFeature->IsRemovable() && !pFeature2->IsEruptable()) continue;
                            } else if (!pFeature->IsRemovable()) {
                                continue;
                            }
                        }
                    }
                    const int iPlotIndex = pAdjacentPlot->GetIndex();
                    RemoveBonusResource(iPlotIndex);
                    const int iDiceRoll = GameCore::Game::GetInstance().GetRandNum(
                        100, "Pillage Improvement Chance");
                    if (iDiceRoll < iPercentChance) {
                        kRandEvts.DealEventDamage(kDamage->GetCollectionIndex(), iPlotIndex, allDamageDealt);
                    }
                }
            }
        }

        const auto & kGameConfig = *GameCore::Context::Globals::GetConfiguration();
        const GameCore::RealismSettingTypes eRealism = kGameConfig.GetRealism();
        const auto * const pRealismSetting =
            GameCore::Definitions::GetRealismSettingDefinitions().At(static_cast<uint>(eRealism));
        if (pRealismSetting && pRealismSetting->IsExtraRange()) {
            const int iRange = 2;
            for (int iDX = -iRange; iDX <= iRange; ++iDX) {
                for (int iDY = -iRange; iDY <= iRange; ++iDY) {
                    const GameCore::Map::Plot::Instance * pkLoopPlot =
                        pkMap->GetPlotFromDeltaWithRangeCheck(kLocation, iDX, iDY, iRange);
                    if (pkLoopPlot && !pkLoopPlot->IsImpassable() &&
                        pkMap->GetPlotDistance(kLocation, pkLoopPlot->GetLocation()) == iRange) {
                        const int iPlotIndex = pkLoopPlot->GetIndex();
                        for (const auto * kDamage : pEventDamages) {
                            const int iPercentChance = kDamage->GetPercentage() * kDamage->GetExtraRangePercentage() / 100;
                            const int iDiceRoll = GameCore::Game::GetInstance().GetRandNum(100, "Extra Range Chance");
                            if (iDiceRoll < iPercentChance) {
                                kRandEvts.DealEventDamage(kDamage->GetCollectionIndex(), iPlotIndex, allDamageDealt);
                            }
                        }
                    }
                }
            }
        }

        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xe869c8ffu, static_cast<uint>(eEvent)),
            GameCore::Reporting::Value(0x8c468e3cu, kLocation),
            GameCore::Reporting::Value(0x5a38d38cu, pEvent->GetSeverity()));
        allDamageDealt.SendSignal(eEvent);
        for (GameCore::PlayerTypes iPlayerID : GameCore::Player::Manager::GetInstance().GetAliveIDs()) {
            iTilesDamaged += allDamageDealt.GetAffectedTilesCount(iPlayerID);
            iPopLost += allDamageDealt.GetKilledPopCount(iPlayerID);
            iUnitsLost += allDamageDealt.GetKilledUnitsCount(iPlayerID);
        }
    }
}

// Linux XP2 RVA 0x2dd5260
void Manager::SpreadYields(GameCore::NamedVolcanoTypes eVolcano,
                           GameCore::RandomEventTypes eEvent, int & iFertilityAdded) {
    const GameCore::PlotCoord kLocation = GetVolcanoLocation(eVolcano);
    GameCore::Game::RandomEvents::Get();
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    const auto & pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const auto * pEvent = pRandomEvents.Find(static_cast<uint>(eEvent));
    if (!pEvent) return;
    const auto & pEventYields = pEvent->GetYieldCollection();
    for (const auto * kYield : pEventYields) {
        const int iPercentChance = kYield->GetPercentage();
        const auto * pYieldRef = GameCore::Definitions::GetYieldDefinitions().Find(
            kYield->GetYieldTypeHash());
        if (pYieldRef) {
            const GameCore::YieldTypes eYield = static_cast<GameCore::YieldTypes>(pYieldRef->GetCollectionIndex());
            const auto * pFeatureRef = GameCore::Definitions::GetFeatureDefinitions().Find(kYield->GetFeatureTypeHash());
            if (pFeatureRef) {
                const GameCore::FeatureTypes eResultingFeature =
                    static_cast<GameCore::FeatureTypes>(pFeatureRef->GetCollectionIndex());
                for (int iI = 0; iI < 6; ++iI) {
                    const GameCore::Map::Plot::Instance * pkPlot = pkMap->GetAdjacentPlot(
                        kLocation, static_cast<GameCore::DirectionTypes>(iI));
                    if (pkPlot && !pkPlot->IsImpassable() && !pkPlot->IsWater()) {
                        const GameCore::FeatureTypes eFeatureOnPlot = pkPlot->GetFeatureType();
                        if (eFeatureOnPlot == static_cast<GameCore::FeatureTypes>(-1) ||
                            GameCore::Definitions::GetFeatureDefinitions().Find(static_cast<uint>(eFeatureOnPlot))->IsRemovable() == true ||
                            eFeatureOnPlot == eResultingFeature) {
                            const int iDiceRoll = GameCore::Game::GetInstance().GetRandNum(100, "Fertility Gain Chance");
                            if (iDiceRoll < iPercentChance) {
                                if (kYield->IsReplaceFeature()) {
                                    const GameCore::FeatureTypes eExistingFeature = pkPlot->GetFeatureType();
                                    if (eResultingFeature != eExistingFeature) {
                                        auto & kBuilder = GameCore::Context::Globals::EditMap()->GetTerrainBuilder();
                                        kBuilder.SetFeatureType(GameCore::Context::Globals::EditMap()->EditPlot(pkPlot->GetLocation()), eResultingFeature,
                                            static_cast<GameCore::DirectionTypes>(-1));
                                    }
                                }
                                AddPlotYield(pkPlot->GetIndex(), eYield, 1);
                                ++iFertilityAdded;
                            }
                        }
                    }
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2dd54e0
void Manager::SendNotification(GameCore::NamedVolcanoTypes eVolcano,
                               GameCore::RandomEventTypes eEvent, int iTilesDamaged,
                               int iPopLost, int iUnitsLost, int iFertilityAdded) {
    GameCore::Game::RandomEvents::Get();
    const auto & pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const auto * pEvent = pRandomEvents.Find(static_cast<uint>(eEvent));
    const GameCore::Map::Feature::Volcano * pVolcano = GetVolcano(eVolcano);
    const GameCore::PlotCoord kLocation = GetVolcanoLocation(eVolcano);
    const int gameTurn = GameCore::Game::GetInstance().GetCurrentGameTurn();
    if (!pEvent || !pVolcano) return;

    Localization::String szMessage;
    Localization::String szSummary;
    if (pEvent->GetSeverity() == 0) {
        szMessage = static_cast<const Localization::String &>(Localization::Lookup(
            "LOC_NOTIFICATION_VOLCANO_ERUPTS_SEV0_MESSAGE"));
        szSummary = static_cast<const Localization::String &>(Localization::Lookup(
            "LOC_NOTIFICATION_VOLCANO_ERUPTS_SEV0_SUMMARY"));
        szSummary << GetVolcanoName(eVolcano);
        szSummary << iTilesDamaged;
        szSummary << iPopLost;
        szSummary << iUnitsLost;
        szSummary << iFertilityAdded;
        for (GameCore::Player::Instance * const & kPlayer :
             GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (!kPlayer->GetVisibility().IsRevealed(kLocation)) continue;
            GameCore::Reporting::Notification::Send(
                kPlayer->GetID(), 0xab83acadu,
                kLocation, szMessage, szSummary);
        }
    } else if (pEvent->GetSeverity() == 1) {
        szMessage = static_cast<const Localization::String &>(Localization::Lookup(
            "LOC_NOTIFICATION_VOLCANO_ERUPTS_SEV1_MESSAGE"));
        szSummary = static_cast<const Localization::String &>(Localization::Lookup(
            "LOC_NOTIFICATION_VOLCANO_ERUPTS_SEV1_SUMMARY"));
        szSummary << GetVolcanoName(eVolcano);
        szSummary << iTilesDamaged;
        szSummary << iPopLost;
        szSummary << iUnitsLost;
        szSummary << iFertilityAdded;
        for (GameCore::Player::Instance * const & kPlayer :
             GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (!kPlayer->GetVisibility().IsRevealed(kLocation)) continue;
            GameCore::Reporting::Notification::Send(
                kPlayer->GetID(), 0xdc849c3bu,
                kLocation, szMessage, szSummary);
        }
    } else if (pEvent->GetSeverity() == 2) {
        szMessage = static_cast<const Localization::String &>(Localization::Lookup(
            "LOC_NOTIFICATION_VOLCANO_ERUPTS_SEV2_MESSAGE"));
        szSummary = static_cast<const Localization::String &>(Localization::Lookup(
            "LOC_NOTIFICATION_VOLCANO_ERUPTS_SEV2_SUMMARY"));
        szSummary << GetVolcanoName(eVolcano);
        szSummary << iTilesDamaged;
        szSummary << iPopLost;
        szSummary << iUnitsLost;
        szSummary << iFertilityAdded;
        for (GameCore::Player::Instance * const & kPlayer :
             GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (!kPlayer->GetVisibility().IsRevealed(kLocation)) continue;
            GameCore::Reporting::Notification::Send(
                kPlayer->GetID(), 0x458dcd81u,
                kLocation, szMessage, szSummary);
        }
    }

    GameCore::Interfaces::ILogFile1 * log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(0x139cb572u);
    if (log) {
        ::String::Basic logMessage;
        logMessage.Reserve(128);
        logMessage.Format(
            "%d, ERUPTION, Severity=%d, %s, Volcano at: (%d - %d), Tiles Damaged = %d, Pop Lost = %d, Units Killed = %d, Fertility Added = %d",
            gameTurn, pEvent->GetSeverity(), GetVolcanoName(eVolcano).toUTF8(),
            kLocation.x, kLocation.y,
            iTilesDamaged, iPopLost, iUnitsLost, iFertilityAdded);
        log->Message(logMessage.c_str());
    }
}

} // namespace GameCore::Map::Feature

namespace GameCore::Map {

// Linux XP2 RVA 0x2dd5dd0
bool Feature::Manager::IsVolcano(int iPlotIndex) const {
    return GetVolcanoAt(iPlotIndex) != nullptr;
}

} // namespace GameCore::Map

namespace GameCore::Map::Feature {

// Linux XP2 RVA 0x2dd5e00
NamedVolcanoTypes Manager::GetVolcanoTypeAtIndex(uint uiIndex) const {
    return uiIndex < m_aVolcanoes.get().size() ? m_aVolcanoes.get()[uiIndex].m_eVolcano : static_cast<NamedVolcanoTypes>(-1);
}

// Linux XP2 RVA 0x2dd5d50
const Volcano * Manager::GetVolcano(NamedVolcanoTypes volcano) const {
    const auto& sites = m_aVolcanoes.get();
    auto it = std::find_if(sites.begin(), sites.end(), [volcano](const Volcano& site) {
        return site.m_eVolcano == volcano;
    });
    if (it != sites.end()) return &*it;
    return nullptr;
}

// Linux XP2 RVA 0x2dd5e50
NamedVolcanoTypes Manager::GetVolcanoType(int iPlotIndex) const {
    auto* site = GetVolcanoAt(iPlotIndex);
    if (!site || site->IsNaturalWonder()) return static_cast<NamedVolcanoTypes>(-1);
    return static_cast<const Volcano*>(site)->m_eVolcano;
}

// Linux XP2 RVA 0x2dd5ea0
const IVolcano * Manager::GetVolcanoAt(int iPlotIndex) const {
    auto it = m_mVolcanoes.find(iPlotIndex);
    if (it != m_mVolcanoes.end()) {
        const auto index = (*it).second & ~NW_VOLCANO_FLAG;
        if (!((*it).second & NW_VOLCANO_FLAG)) return &m_aVolcanoes.get()[index];
        return &m_aNaturalWonderVolcanoes.get()[index];
    }
    return nullptr;
}

// Linux XP2 RVA 0x2dd5f60
GameCore::Map::Feature::NamedVolcanoTypesVector Manager::GetVolcanosEffecting(
    int iPlotIndex) const {
    GameCore::Map::Feature::NamedVolcanoTypesVector volcanos;
    for (const auto & volcano : m_aVolcanoes.get()) {
        if (eastl::find(volcano.GetAffectedPlots().begin(), volcano.GetAffectedPlots().end(),
                        iPlotIndex) != volcano.GetAffectedPlots().end())
            volcanos.push_back(volcano.m_eVolcano);
    }
    return volcanos;
}

// Linux XP2 RVA 0x2dd6060
Localization::String Manager::GetVolcanoName(int iPlotIndex) const {
    Localization::String name;
    const auto* site = GetVolcanoAt(iPlotIndex);
    if (site) {
        if (!site->IsNaturalWonder()) {
            const auto* volcano = static_cast<const Volcano*>(site);
            if (volcano->m_eVolcano != static_cast<NamedVolcanoTypes>(-1)) {
                if (volcano->m_szCustomName.GetLength() > 0) {
                    name = volcano->m_szCustomName.c_str();
                } else {
                    const auto& definitions = Definitions::GetNamedVolcanoDefinitions();
                    const auto* definition = definitions.Find(static_cast<uint>(volcano->m_eVolcano));
                    if (definition) name = Localization::Lookup(definition->GetName());
                }
            }
        } else {
            const auto* wonder = static_cast<const NaturalWonderVolcano*>(site);
            const auto* feature = Definitions::GetFeatureDefinitions().Find(
                static_cast<uint>(wonder->m_eNaturalWonderVolcano));
            if (feature) name = Localization::Lookup(feature->GetName());
        }
    }
    return name;
}

// Linux XP2 RVA 0x2dd61b0
Localization::String Manager::GetVolcanoName(GameCore::NamedVolcanoTypes eVolcano) const {
    Localization::String name;
    if (eVolcano == static_cast<NamedVolcanoTypes>(-1)) return name;
    const auto& volcanoes = m_aVolcanoes.get();
    for (auto it = volcanoes.begin(); it != volcanoes.end(); ++it) {
        if (it->m_eVolcano != eVolcano) continue;
        if (it->m_szCustomName.GetLength() > 0) {
            name = it->m_szCustomName.c_str();
        } else {
            const auto& definitions = Definitions::GetNamedVolcanoDefinitions();
            name = Localization::Lookup(definitions.Find(static_cast<uint>(it->m_eVolcano))->GetName());
        }
    }
    return name;
}

// Linux XP2 RVA 0x2dd6300
GameCore::PlotCoord Manager::GetVolcanoLocation(GameCore::NamedVolcanoTypes eVolcano) const {
    GameCore::PlotCoord kReturnValue;
    const auto & volcanoes = m_aVolcanoes.get();
    for (auto it = volcanoes.begin(); it != volcanoes.end(); ++it) {
        if (it->m_eVolcano != eVolcano) continue;
        kReturnValue = GameCore::Map::GetInstance().GetPlotXY(it->m_iPlotIndex);
        break;
    }
    return kReturnValue;
}

// Linux XP2 RVA 0x2dd63a0
int Manager::GetPercentVolcanoesActive() const {
    int iTotalCount = 0;
    int iCountActive = 0;
    int iGameTurn = Game::GetInstance().GetCurrentGameTurn();
    for (auto it = m_aVolcanoes.get().begin(); it != m_aVolcanoes.get().end(); ++it) {
        if (it->IsActive()) ++iCountActive;
        ++iTotalCount;
    }
    for (auto it = m_aNaturalWonderVolcanoes.get().begin(); it != m_aNaturalWonderVolcanoes.get().end(); ++it) {
        if (it->IsActive()) ++iCountActive;
        ++iTotalCount;
    }
    if (iTotalCount < 1) return 100;
    return iCountActive * 100 / iTotalCount;
}

// Linux XP2 RVA 0x2dd6490
int Manager::GetNumActiveVolcanoes() const {
    int count = 0;
    Game::GetInstance().GetCurrentGameTurn();
    const auto& volcanoes = m_aVolcanoes.get();
    for (auto it = volcanoes.begin(); it != volcanoes.end(); ++it) if (it->IsActive()) ++count;
    return count;
}

// Linux XP2 RVA 0x2dd6510
int Manager::GetTotalVolcanoes() const {
    const int normal = GetNumNormalVolcanoes(false);
    return normal + GetNumNaturalWonderVolcanoes();
}

// Linux XP2 RVA 0x2dd6550
int Manager::GetNumNormalVolcanoes(bool bMustBeNamed) const {
    int count = 0;
    const auto& volcanoes = m_aVolcanoes.get();
    for (auto it = volcanoes.begin(); it != volcanoes.end(); ++it)
        if (!bMustBeNamed || it->m_eVolcano != static_cast<NamedVolcanoTypes>(-1)) ++count;
    return count;
}

// Linux XP2 RVA 0x2dd65d0
int Manager::GetNumEruptions() const {
    uint count = 0;
    for (auto it = m_aVolcanoes.get().begin(); it != m_aVolcanoes.get().end(); ++it) count += it->m_aEruptions.size();
    const auto& naturalWonderVolcanoes = m_aNaturalWonderVolcanoes.get();
    for (auto it = naturalWonderVolcanoes.begin(); it != naturalWonderVolcanoes.end(); ++it)
        count += it->m_aEruptions.size();
    return static_cast<int>(count);
}

// Linux XP2 RVA 0x2dd6680
bool Manager::CanSufferEruption(int iPlotIndex) const {
    bool bCanSufferEruption = false;
    const GameCore::Map::Instance & kMap = GameCore::Map::GetInstance();
    const GameCore::Map::Plot::Instance * pkPlot = kMap.GetPlot(iPlotIndex);
    if (pkPlot) {
        if (pkPlot->IsImpassable() || GameCore::Map::River::Manager::Get().CanBeFlooded(pkPlot->GetIndex())) return false;
        const GameCore::PlotCoord kLocation = pkPlot->GetLocation();
        for (int iI = 0; iI < 6; ++iI) {
            const GameCore::Map::Plot::Instance * pkAdjPlot =
                kMap.GetAdjacentPlot(kLocation, static_cast<GameCore::DirectionTypes>(iI));
            if (pkAdjPlot && IsVolcano(pkAdjPlot->GetIndex())) {
                bCanSufferEruption = true;
                break;
            }
        }
    }
    return bCanSufferEruption;
}

// Linux XP2 RVA 0x2dd6760
bool Manager::IsActive(int iPlotIndex) const {
    const auto* site = GetVolcanoAt(iPlotIndex);
    if (site) return site->IsActive();
    return false;
}

// Linux XP2 RVA 0x2dd6790
bool Manager::IsErupting(int iPlotIndex, RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const {
    const auto* site = GetVolcanoAt(iPlotIndex);
    if (site) return site->IsErupting(pSeverityOut, piRemainingTurns);
    return false;
}

// Linux XP2 RVA 0x2dd67e0
bool Manager::IsAffectedByEruption(int iPlotIndex,
                                   GameCore::RandomEventSeverityTypes * pSeverityOut,
                                   int * piRemainingTurns) const {
    const GameCore::Map::Feature::IVolcano * pkVolcano = GetVolcanoAt(iPlotIndex);
    if (pkVolcano) return pkVolcano->IsErupting(pSeverityOut, piRemainingTurns);

    const GameCore::Map::Instance & kMap = GameCore::Map::GetInstance();
    const GameCore::Map::Plot::Instance * pkPlot = kMap.GetPlot(iPlotIndex);
    if (pkPlot && !pkPlot->IsImpassable() && !GameCore::Map::River::Manager::Get().CanBeFlooded(iPlotIndex)) {
        const GameCore::PlotCoord kLocation = pkPlot->GetLocation();
        for (int iI = 0; iI < 6; ++iI) {
            const GameCore::Map::Plot::Instance * pkAdjPlot =
                kMap.GetAdjacentPlot(kLocation, static_cast<GameCore::DirectionTypes>(iI));
            if (pkAdjPlot) {
                const int iCheckPlotIndex = pkAdjPlot->GetIndex();
                if (!IsVolcano(iCheckPlotIndex)) continue;
                if (IsErupting(iCheckPlotIndex, pSeverityOut, piRemainingTurns)) return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2dd68f0
void Manager::GetEruptionSusceptibleTiles(
    GameCore::PlayerTypes player,
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & possibleLocations) const {
    const GameCore::Map::Instance & map = GameCore::Map::GetInstance();
    const GameCore::Map::Player::Visibility::Instance & vis = map.GetPlayerVisibility(player);
    possibleLocations.clear();
    for (const int iPlot : m_VolcanoAdjacentTiles) {
        if (!vis.IsRevealed(static_cast<uint>(iPlot))) continue;
        if (map.GetPlot(iPlot)->IsImpassable()) continue;
        possibleLocations.push_back(iPlot);
    }
}

// Linux XP2 RVA 0x2dd69a0
bool Manager::IsTileEruptionSusceptible(int iPlotIndex) const {
    bool bCanSufferEruption = false;
    const GameCore::Map::Instance & kMap = GameCore::Map::GetInstance();
    const GameCore::Map::Plot::Instance * pkPlot = kMap.GetPlot(iPlotIndex);
    if (pkPlot) {
        if (pkPlot->IsImpassable()) return false;
        const GameCore::PlotCoord kLocation = pkPlot->GetLocation();
        for (int iI = 0; iI < 6; ++iI) {
            const GameCore::Map::Plot::Instance * pkAdjPlot =
                kMap.GetAdjacentPlot(kLocation, static_cast<GameCore::DirectionTypes>(iI));
            if (!pkAdjPlot) continue;
            if (IsVolcano(pkAdjPlot->GetIndex()) &&
                GetVolcanoAt(pkAdjPlot->GetIndex())->IsActive()) {
                bCanSufferEruption = true;
                break;
            }
        }
    }
    return bCanSufferEruption;
}

// Linux XP2 RVA 0x2dd6a70
GameCore::FixedPoint Manager::GetVolcanicPeriod(int plotIndex, int minSeverity) const {
    GameCore::FixedPoint inversePeriod(0);
    for (const auto & volcanoName : GetVolcanosEffecting(plotIndex)) {
        const Volcano * const volcano = GetVolcano(volcanoName);
        const auto & volcanoPeriods = volcano->GetEruptionPeriods();
        // XP2 expects a nonnegative minimum severity. The end iterator is valid.
        if (static_cast<int>(volcanoPeriods.size()) >= minSeverity) {
            for (auto period = volcanoPeriods.begin() + minSeverity; period < volcanoPeriods.end(); ++period)
                inversePeriod += GameCore::FixedPoint(100) / *period;
        }
    }
    return inversePeriod > GameCore::FixedPoint(0)
        ? GameCore::FixedPoint(100) / inversePeriod : GameCore::FixedPoint(-1);
}

// Linux XP2 RVA 0x2dd3f30
GameCore::NamedVolcanoTypes Manager::ChooseVolcanoName(
    GameCore::CivilizationTypes eDiscoveringCiv) {
    GameCore::NamedVolcanoTypes eReturnValue = static_cast<GameCore::NamedVolcanoTypes>(-1);
    GameCore::Utilities::WeightedVector<GameCore::NamedVolcanoTypes, 1> aVolcanoCandidates;
    const auto & kVolcanoes = GameCore::Definitions::GetNamedVolcanoDefinitions();
    const auto & kVolcanoCivs = GameCore::Definitions::GetNamedVolcanoCivilizationDefinitions();
    for (const auto& kRecord : kVolcanoCivs) {
        const auto * civilization = GameCore::Definitions::GetCivilizationDefinitions().Find(
            kRecord->GetCivilizationType());
        if (!civilization || civilization->GetCivilizationTypeHash() !=
                static_cast<uint>(eDiscoveringCiv)) continue;
        if (!kRecord->GetNamedVolcanoReference()) continue;
        const GameCore::NamedVolcanoTypes eCandidate = static_cast<GameCore::NamedVolcanoTypes>(static_cast<int>(kRecord->GetNamedVolcanoReference()->GetCollectionIndex()));
        if (IsVolcanoInGame(eCandidate)) continue;
        aVolcanoCandidates.push_back(eCandidate, 1);
    }
    if (aVolcanoCandidates.size() == 0) {
        auto & playerManager = GameCore::Game::GetInstance().GetPlayerManager();
        const auto & wasEverAliveCivilizations = playerManager.GetWasEverAliveMajors();
        for (const auto& kRecord : kVolcanoes) {
            const GameCore::NamedVolcanoTypes eCandidate = static_cast<GameCore::NamedVolcanoTypes>(static_cast<int>(kRecord->GetCollectionIndex()));
            if (IsVolcanoInGame(eCandidate)) continue;
            bool bUsable = true;
            const auto & kCivs = kRecord->GetVolcanoCivilizations();
            for (const auto* kCiv : kCivs) {
                const auto * civDefinition = GameCore::Definitions::GetCivilizationDefinitions().Find(
                    kCiv->GetCivilizationType());
                if (civDefinition && civDefinition->GetCivilizationTypeHash() !=
                        static_cast<uint>(eDiscoveringCiv)) {
                    for (const auto& aliveCiv : wasEverAliveCivilizations) {
                        if (static_cast<uint>(aliveCiv->GetCivilizationType()) ==
                            civDefinition->GetCivilizationTypeHash()) {
                            bUsable = false;
                            break;
                        }
                    }
                }
                if (!bUsable) break;
            }
            if (bUsable) aVolcanoCandidates.push_back(eCandidate, 1);
        }
    }
    if (aVolcanoCandidates.size() > 0) {
        GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
            GameCore::Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
        eReturnValue = aVolcanoCandidates.ChooseAtRandom(&fcn, "Random Volcano");
    }
    return eReturnValue;
}

// Linux XP2 RVA 0x2dd6c30
bool Manager::IsVolcanoInGame(NamedVolcanoTypes eVolcano) const {
    const auto& volcanoes = m_aVolcanoes.get();
    for (auto it = volcanoes.begin(); it != volcanoes.end(); ++it)
        if (it->m_eVolcano == eVolcano) return true;
    return false;
}

// Linux XP2 RVA 0x2dd5c30
void Manager::MarkErupted(GameCore::NamedVolcanoTypes eVolcano, int iSeverity, int iTurn) {
    decltype(m_aVolcanoes.edit().begin()) it;
    for (it = m_aVolcanoes.edit().begin(); it != m_aVolcanoes.edit().end(); ++it) {
        if (it->m_eVolcano == eVolcano) {
            GameCore::Map::Feature::Eruption kEruption;
            kEruption.m_eSeverity = static_cast<GameCore::RandomEventSeverityTypes>(iSeverity);
            kEruption.m_iTurn = iTurn;
            kEruption.m_iDuration = GetDefaultEruptionDuration(kEruption.m_eSeverity);
            it->SetErupting(kEruption);
        }
    }
}

} // namespace GameCore::Map::Feature

namespace GameCore::Map {

// Linux XP2 RVA 0x2dd6c90
int Feature::Manager::GetDefaultEruptionDuration(GameCore::RandomEventSeverityTypes eSeverity) {
    if (eSeverity == static_cast<RandomEventSeverityTypes>(0)) return 1;
    else if (eSeverity == static_cast<RandomEventSeverityTypes>(1)) return 2;
    else if (eSeverity == static_cast<RandomEventSeverityTypes>(2)) return 3;
    return 1;
}

} // namespace GameCore::Map

namespace GameCore::Map::Feature {

// Linux XP2 RVA 0x2dd33f0
void Manager::CalculateSusceptibleTiles() {
    m_VolcanoAdjacentTiles.clear();
    for (auto it = m_aVolcanoes.edit().begin(); it != m_aVolcanoes.edit().end(); ++it) {
        if (!it->IsActive()) continue;
        const auto & plots = it->GetAffectedPlots();
        for (int iPlot : plots) m_VolcanoAdjacentTiles.push_back(iPlot);
    }
    for (auto it = m_aNaturalWonderVolcanoes.get().begin();
         it != m_aNaturalWonderVolcanoes.get().end(); ++it) {
        if (!it->IsActive()) continue;
        for (int iPlot : GetAffectedNaturalWonderPlots(it->m_eNaturalWonderVolcano))
            m_VolcanoAdjacentTiles.push_back(iPlot);
    }
}

// Linux XP2 RVA 0x2dd6dc0
void Manager::AddNaturalWonderVolcano(
    const GameCore::Map::Feature::PlotIndexVector & aPlotIndices,
    GameCore::FeatureTypes eFeature) {
    NaturalWonderVolcano newItem;
    newItem.m_aPlotIndices = aPlotIndices;
    newItem.m_eNaturalWonderVolcano = eFeature;
    m_aNaturalWonderVolcanoes.edit().push_back(newItem);
    const uint uiVolcanoIndex = static_cast<uint>(m_aNaturalWonderVolcanoes.get().size() - 1) | NW_VOLCANO_FLAG;
    for (int iPlotIndex : aPlotIndices) {
        m_mVolcanoes[iPlotIndex] = uiVolcanoIndex;
    }
}

// Linux XP2 RVA 0x2dd6ea0
int Manager::PopulatePossibleEventsNaturalWonders(
    GameCore::RealismSettingTypes, GameCore::RandomEventTypes eEvent, float fOccurrences,
    GameCore::Game::PossibleEventList * pkEventList,
    GameCore::Utilities::WeightedVector<int, 1> * pkWeightedList,
    GameCore::FeatureTypes eFeature, int & iClimateIncreasedWeight) {
    int iWeightAllocated = 0;
    const int iGameTurn = GameCore::Game::GetInstance().GetCurrentGameTurn();
    const auto & pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const auto * pkEvent = pRandomEvents.Find(static_cast<uint>(eEvent));
    const int iSeverity = pkEvent->GetSeverity();
    for (auto it = m_aNaturalWonderVolcanoes.get().begin(); it != m_aNaturalWonderVolcanoes.get().end(); ++it) {
        if (it->m_eNaturalWonderVolcano == eFeature) {
            const int iPreviousOccurrences = it->GetEruptions(
                static_cast<GameCore::RandomEventSeverityTypes>(iSeverity));
            int iFirstTimeOccurrenceBoost = GameCore::Context::Globals::GetParameters()->RANDOM_EVENT_FIRST_TIME_OCCURRENCE_BOOST();
            if (iPreviousOccurrences > 0) iFirstTimeOccurrenceBoost = 0;
            GameCore::Game::PossibleEvent kNewEvent;
            kNewEvent.m_eRandomEvent = eEvent;
            kNewEvent.m_eRiver = static_cast<GameCore::NamedRiverTypes>(-1);
            kNewEvent.m_eVolcano = static_cast<GameCore::NamedVolcanoTypes>(-1);
            kNewEvent.m_eNaturalWonderVolcano = it->m_eNaturalWonderVolcano;
            kNewEvent.m_eSeverity = static_cast<GameCore::RandomEventSeverityTypes>(iSeverity);
            pkEventList->push_back(kNewEvent);
            int iWeight = (iFirstTimeOccurrenceBoost + 100) *
                static_cast<int>(fOccurrences * 10.0f) / 100;
            const int iThisClimateBoost = static_cast<int>(
                static_cast<float>(iWeight) * static_cast<float>(pkEvent->GetChanceIncreasePerDegree()) *
                GameCore::Game::Climate::Manager::Get().GetTemperatureChange()) / 100;
            iWeight += iThisClimateBoost;
            GameCore::Game::PossibleEvent * pkMostRecentEvent = &pkEventList->back();
            (void)pkMostRecentEvent;
            const int iEventIndex = static_cast<int>(pkEventList->size()) - 1;
            pkWeightedList->push_back(iEventIndex, iWeight);
            iWeightAllocated += iWeight;
            iClimateIncreasedWeight += iThisClimateBoost;
        }
    }
    (void)iGameTurn;
    return iWeightAllocated;
}

// Linux XP2 RVA 0x2dd70a0
void Manager::TriggerNaturalWonderEvent(GameCore::Game::PossibleEvent & kEvent,
                                        GameCore::Game::HistoricalEvent & kThisTurnEvent) {
    int iTilesDamaged = 0;
    int iPopLost = 0;
    int iFertilityAdded = 0;
    int iUnitsLost = 0;
    EruptVolcanoNaturalWonders(kEvent.m_eNaturalWonderVolcano, kEvent.m_eRandomEvent,
                               iTilesDamaged, iPopLost, iUnitsLost);
    SpreadNaturalWondersYields(kEvent.m_eNaturalWonderVolcano, kEvent.m_eRandomEvent,
                               iFertilityAdded);
    SendNaturalWonderNotification(kEvent.m_eNaturalWonderVolcano, kEvent.m_eRandomEvent,
                                  iTilesDamaged, iPopLost, iUnitsLost, iFertilityAdded);
    const auto & plots = GetNaturalWonderVolcanoLocation(kEvent.m_eNaturalWonderVolcano);
    const int iPlotIndex = plots[0];
    kThisTurnEvent.m_iStartPlot = iPlotIndex;
    kThisTurnEvent.m_iCurrentPlot = iPlotIndex;
    kThisTurnEvent.m_eCurrentDirection = static_cast<GameCore::DirectionTypes>(-1);
    kThisTurnEvent.m_iTilesDamaged += iTilesDamaged;
    kThisTurnEvent.m_iPopLost += iPopLost;
    kThisTurnEvent.m_iUnitsLost += iUnitsLost;
    kThisTurnEvent.m_iFertilityAdded += iFertilityAdded;
    const auto * pFeatureRef = GameCore::Definitions::GetFeatureDefinitions().Find(
        static_cast<uint>(kEvent.m_eNaturalWonderVolcano));
    kThisTurnEvent.m_szName = pFeatureRef->GetName();
}

// Linux XP2 RVA 0x2dd71a0
void Manager::EruptVolcanoNaturalWonders(GameCore::FeatureTypes eFeature,
                                         GameCore::RandomEventTypes eEvent,
                                         int & iTilesDamaged, int & iPopLost,
                                         int & iUnitsLost) {
    const auto & iPlots = GetNaturalWonderVolcanoLocation(eFeature);
    const int gameTurn = GameCore::Game::GetInstance().GetCurrentGameTurn();
    const int iSize = static_cast<int>(iPlots.size());
    const auto & kMap = GameCore::Map::GetInstance();
    GameCore::Game::PlayerRandomDamageArray allDamageDealt;
    auto & kRandEvts = GameCore::Game::RandomEvents::Edit();
    const auto & pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const auto * pEvent = pRandomEvents.Find(static_cast<uint>(eEvent));
    if (pEvent) {
        MarkEruptedNaturalWonder(eFeature, pEvent->GetSeverity(), gameTurn);
        for (int iI = 0; iI < iSize; ++iI) {
            const GameCore::PlotCoord kLocation = kMap.GetPlotXY(iPlots[iI]);
            if (kLocation.IsValid()) {
                const auto & pEventDamages = pEvent->GetDamageCollection();
                for (const auto * kDamage : pEventDamages) {
                    const int iPercentChance = kDamage->GetPercentage();
                    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
                    for (int iI = 0; iI < 6; ++iI) {
                        const auto * pAdjacentPlot = pkMap->GetAdjacentPlot(
                            kLocation, static_cast<GameCore::DirectionTypes>(iI));
                        if (!pAdjacentPlot || pAdjacentPlot->IsImpassable()) continue;
                        const GameCore::FeatureTypes eFeature = pAdjacentPlot->GetFeatureType();
                        if (eFeature != static_cast<GameCore::FeatureTypes>(-1)) {
                            const auto & pkFeatures = GameCore::Definitions::GetFeatureDefinitions();
                            const auto & pkFeaturesXP2 = GameCore::Definitions::GetFeature_XP2Definitions();
                            const auto * pFeature = pkFeatures.Find(static_cast<uint>(eFeature));
                            if (pFeature) {
                                const auto * pFeature2 = pkFeaturesXP2.Find(pFeature->GetFeatureTypeHash());
                                if (pFeature2) {
                                    if (!pFeature->IsRemovable() && !pFeature2->IsEruptable()) continue;
                                } else if (!pFeature->IsRemovable()) continue;
                            }
                        }
                        const int iPlotIndex = pAdjacentPlot->GetIndex();
                        RemoveBonusResource(iPlotIndex);
                        const int iDiceRoll = GameCore::Context::Globals::GetGame()->GetRandNum(
                            100, "Pillage Improvement Chance");
                        if (iDiceRoll < iPercentChance)
                            kRandEvts.DealEventDamage(kDamage->GetCollectionIndex(), iPlotIndex,
                                                      allDamageDealt);
                    }
                }
            }
        }
    }
    if (iPlots.size() > 0) {
        const auto & pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
        const auto * pEvent = pRandomEvents.Find(static_cast<uint>(eEvent));
        const GameCore::PlotCoord kLocation = kMap.GetPlotXY(iPlots[0]);
        // A natural wonder with plots requires a registered eruption event.
        if (kLocation.IsValid())
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0xe869c8ffu, static_cast<uint>(eEvent)),
                GameCore::Reporting::Value(0x8c468e3cu, kLocation),
                GameCore::Reporting::Value(0x5a38d38cu, pEvent->GetSeverity()));
    }
    allDamageDealt.SendSignal(eEvent);
    const auto & alivePlayers = GameCore::Player::Manager::GetInstance().GetAliveIDs();
    for (GameCore::PlayerTypes ePlayerID : alivePlayers) {
        iTilesDamaged += allDamageDealt.GetAffectedTilesCount(ePlayerID);
        iPopLost += allDamageDealt.GetKilledPopCount(ePlayerID);
        iUnitsLost += allDamageDealt.GetKilledUnitsCount(ePlayerID);
    }
}

// Linux XP2 RVA 0x2dd7620
void Manager::SpreadNaturalWondersYields(GameCore::FeatureTypes eFeature,
                                         GameCore::RandomEventTypes eEvent,
                                         int & iFertilityAdded) {
    const auto & iPlots = GetNaturalWonderVolcanoLocation(eFeature);
    const GameCore::Map::Instance & kMap = GameCore::Map::GetInstance();
    const int iSize = static_cast<int>(iPlots.size());
    for (int iI = 0; iI < iSize; ++iI) {
        const GameCore::PlotCoord kLocation = kMap.GetPlotXY(iPlots[iI]);
        const auto & pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
        const auto * pEvent = pRandomEvents.Find(static_cast<uint>(eEvent));
        if (!pEvent) continue;
        const auto & pEventYields = pEvent->GetYieldCollection();
        for (const auto * kYield : pEventYields) {
            const int iPercentChance = kYield->GetPercentage();
            const auto * pYieldRef = GameCore::Definitions::GetYieldDefinitions().Find(
                kYield->GetYieldTypeHash());
            if (pYieldRef) {
                const GameCore::YieldTypes eYield = static_cast<GameCore::YieldTypes>(pYieldRef->GetCollectionIndex());
                const auto * pFeatureRef = GameCore::Definitions::GetFeatureDefinitions().Find(kYield->GetFeatureTypeHash());
                if (pFeatureRef) {
                    const GameCore::FeatureTypes eResultingFeature =
                        static_cast<GameCore::FeatureTypes>(pFeatureRef->GetCollectionIndex());
                    for (int iJ = 0; iJ < 6; ++iJ) {
                        const GameCore::Map::Plot::Instance * pkPlot = kMap.GetAdjacentPlot(
                            kLocation, static_cast<GameCore::DirectionTypes>(iJ));
                        if (pkPlot && !pkPlot->IsImpassable() && !pkPlot->IsWater()) {
                            const GameCore::FeatureTypes eFeatureOnPlot = pkPlot->GetFeatureType();
                            if (eFeatureOnPlot == static_cast<GameCore::FeatureTypes>(-1) ||
                                GameCore::Definitions::GetFeatureDefinitions().Find(static_cast<uint>(eFeatureOnPlot))->IsRemovable() == true ||
                                eFeatureOnPlot == eResultingFeature) {
                                const int iDiceRoll = GameCore::Context::Globals::GetGame()->GetRandNum(100, "Pillage Improvement Chance");
                                if (iDiceRoll < iPercentChance) {
                                    if (kYield->IsReplaceFeature()) {
                                        const GameCore::FeatureTypes eExistingFeature = pkPlot->GetFeatureType();
                                        if (eResultingFeature != eExistingFeature) {
                                            auto & kBuilder = GameCore::Map::EditInstance().GetTerrainBuilder();
                                            kBuilder.SetFeatureType(GameCore::Map::EditInstance().EditPlot(pkPlot->GetLocation()), eResultingFeature,
                                                static_cast<GameCore::DirectionTypes>(-1));
                                        }
                                    }
                                    AddPlotYield(pkPlot->GetIndex(), eYield, 1);
                                    ++iFertilityAdded;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2dd78e0
void Manager::SendNaturalWonderNotification(GameCore::FeatureTypes eFeature,
                                            GameCore::RandomEventTypes eEvent,
                                            int iTilesDamaged, int iPopLost, int iUnitsLost,
                                            int iFertilityAdded) {
    bool bNotification = false;
    const auto & pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const auto * pEvent = pRandomEvents.Find(static_cast<uint>(eEvent));
    const GameCore::Map::Instance & kMap = GameCore::Map::GetInstance();
    const int gameTurn = GameCore::Game::GetInstance().GetCurrentGameTurn();
    if (!pEvent) return;

    const auto & iPlots = GetNaturalWonderVolcanoLocation(eFeature);
    const int iSize = static_cast<int>(iPlots.size());
    for (int iI = 0; iI < iSize; ++iI) {
        if (!bNotification) {
            const GameCore::PlotCoord kLocation = kMap.GetPlotXY(iPlots[iI]);
            Localization::String szMessage;
            Localization::String szSummary;
            if (pEvent->GetSeverity() == 0) {
                szMessage = Localization::Lookup(
                    "LOC_NOTIFICATION_VOLCANO_ERUPTS_SEV0_MESSAGE");
                szSummary = Localization::Lookup(
                    "LOC_NOTIFICATION_VOLCANO_ERUPTS_SEV0_SUMMARY");
                const auto * pFeatureRef =
                    GameCore::Definitions::GetFeatureDefinitions().Find(static_cast<uint>(eFeature));
                szSummary << pFeatureRef->GetName();
                szSummary << iTilesDamaged;
                szSummary << iPopLost;
                szSummary << iUnitsLost;
                szSummary << iFertilityAdded;
                for (GameCore::Player::Instance * const & kPlayer :
                     GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
                    if (!kPlayer->GetVisibility().IsRevealed(kLocation)) continue;
                    GameCore::Reporting::Notification::Send(
                        kPlayer->GetID(), 0xab83acadu,
                        kLocation, szMessage, szSummary);
                    bNotification = true;
                }
            } else if (pEvent->GetSeverity() == 1) {
                szMessage = Localization::Lookup(
                    "LOC_NOTIFICATION_VOLCANO_ERUPTS_SEV1_MESSAGE");
                szSummary = Localization::Lookup(
                    "LOC_NOTIFICATION_VOLCANO_ERUPTS_SEV1_SUMMARY");
                const auto * pFeatureRef =
                    GameCore::Definitions::GetFeatureDefinitions().Find(static_cast<uint>(eFeature));
                szSummary << pFeatureRef->GetName();
                szSummary << iTilesDamaged;
                szSummary << iPopLost;
                szSummary << iUnitsLost;
                szSummary << iFertilityAdded;
                for (GameCore::Player::Instance * const & kPlayer :
                     GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
                    if (!kPlayer->GetVisibility().IsRevealed(kLocation)) continue;
                    GameCore::Reporting::Notification::Send(
                        kPlayer->GetID(), 0xdc849c3bu,
                        kLocation, szMessage, szSummary);
                    bNotification = true;
                }
            } else if (pEvent->GetSeverity() == 2) {
                szMessage = Localization::Lookup(
                    "LOC_NOTIFICATION_VOLCANO_ERUPTS_SEV2_MESSAGE");
                szSummary = Localization::Lookup(
                    "LOC_NOTIFICATION_VOLCANO_ERUPTS_SEV2_SUMMARY");
                const auto * pFeatureRef =
                    GameCore::Definitions::GetFeatureDefinitions().Find(static_cast<uint>(eFeature));
                szSummary << pFeatureRef->GetName();
                szSummary << iTilesDamaged;
                szSummary << iPopLost;
                szSummary << iUnitsLost;
                szSummary << iFertilityAdded;
                for (GameCore::Player::Instance * const & kPlayer :
                     GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
                    if (!kPlayer->GetVisibility().IsRevealed(kLocation)) continue;
                    GameCore::Reporting::Notification::Send(
                        kPlayer->GetID(), 0x458dcd81u,
                        kLocation, szMessage, szSummary);
                    bNotification = true;
                }
            }
            const auto * pFeatureRef =
                GameCore::Definitions::GetFeatureDefinitions().Find(static_cast<uint>(eFeature));
            GameCore::Interfaces::ILogFile1 * log =
                GameCore::Context::Globals::GetLogging()->GetLogFile(0x139cb572u);
            if (log) {
                ::String::Basic logMessage;
                logMessage.Reserve(128);
                logMessage.Format(
                    "%d, ERUPTION, Severity=%d, %s, Natural Wonder at: (%d - %d), Tiles Damaged = %d, Pop Lost = %d, Units Killed = %d, Fertility Added = %d",
                    gameTurn, pEvent->GetSeverity(), pFeatureRef->GetName(), kLocation.x,
                    kLocation.y, iTilesDamaged, iPopLost, iUnitsLost, iFertilityAdded);
                log->Message(logMessage.c_str());
            }
        }
    }
}

// Linux XP2 RVA 0x2dd6cb0
GameCore::Map::Feature::PlotIndexVector Manager::GetAffectedNaturalWonderPlots(
    GameCore::FeatureTypes eFeature) {
    GameCore::Map::Feature::PlotIndexVector aReturnValue;
    const GameCore::Map::Feature::PlotIndexVector & iPlots = GetNaturalWonderVolcanoLocation(eFeature);
    const GameCore::Map::Instance & kMap = GameCore::Map::GetInstance();
    int iSize = static_cast<int>(iPlots.size());
    for (int iI = 0; iI < iSize; ++iI) {
        GameCore::PlotCoord kLocation = kMap.GetPlotXY(iPlots[iI]);
        for (int iJ = 0; iJ < 6; ++iJ) {
            const GameCore::Map::Plot::Instance * pAdjacentPlot =
                kMap.GetAdjacentPlot(kLocation, static_cast<GameCore::DirectionTypes>(iI));
            if (pAdjacentPlot && !pAdjacentPlot->IsImpassable()) {
                GameCore::FeatureTypes eFeature = pAdjacentPlot->GetFeatureType();
                if (eFeature != static_cast<GameCore::FeatureTypes>(-1))
                    aReturnValue.push_back(pAdjacentPlot->GetIndex());
            }
        }
    }
    return aReturnValue;
}

// Linux XP2 RVA 0x2dd7f90
const GameCore::Map::Feature::PlotIndexVector & Manager::GetNaturalWonderVolcanoLocation(
    GameCore::FeatureTypes eFeature) const {
    const auto & volcanoes = m_aNaturalWonderVolcanoes.get();
    for (auto it = volcanoes.begin(); it != volcanoes.end(); ++it) {
        if (it->m_eNaturalWonderVolcano != eFeature || it->m_aPlotIndices.size() == 0) continue;
        return it->m_aPlotIndices;
    }
    static const GameCore::Map::Feature::PlotIndexVector kEmptyReturnValue;
    return kEmptyReturnValue;
}

// Linux XP2 RVA 0x2dd8060
void Manager::MarkEruptedNaturalWonder(GameCore::FeatureTypes eFeature, int iSeverity, int iTurn) {
    decltype(m_aNaturalWonderVolcanoes.edit().begin()) it;
    for (it = m_aNaturalWonderVolcanoes.edit().begin(); it != m_aNaturalWonderVolcanoes.edit().end(); ++it) {
        if (it->m_eNaturalWonderVolcano == eFeature) {
            GameCore::Map::Feature::Eruption kEruption;
            kEruption.m_eSeverity = static_cast<GameCore::RandomEventSeverityTypes>(iSeverity);
            kEruption.m_iTurn = iTurn;
            kEruption.m_iDuration = GetDefaultEruptionDuration(kEruption.m_eSeverity);
            it->SetErupting(kEruption);
        }
    }
}

// Linux XP2 RVA 0x2dd8110
int Manager::GetNumNaturalWondersEruptions() const {
    uint count = 0;
    const auto& naturalWonderVolcanoes = m_aNaturalWonderVolcanoes.get();
    for (auto it = naturalWonderVolcanoes.begin(); it != naturalWonderVolcanoes.end(); ++it)
        count += it->m_aEruptions.size();
    return static_cast<int>(count);
}

// Linux XP2 RVA 0x2dd8170
void Manager::AddIce(int iPlotIndex, RandomEventTypes eIceLossEvent) {
    Ice ice;
    ice.m_iPlotIndex = iPlotIndex;
    ice.m_eIceLossEvent = eIceLossEvent;
    m_aIcePlots.edit().push_back(ice);
    if (ice.m_eIceLossEvent != static_cast<RandomEventTypes>(-1))
        if (auto* plot = Map::EditInstance().EditPlot(iPlotIndex)) plot->SetFeatureAsVolatile(true);
}

// Linux XP2 RVA 0x2dd81f0
void Manager::MeltIce(GameCore::RandomEventTypes eIceLossEvent) {
    GameCore::Map::Instance & kMap = GameCore::Map::EditInstance();
    GameCore::Map::Terrain::Builder & kBuilder =
        GameCore::Context::Globals::EditMap()->GetTerrainBuilder();
    const auto & icePlots = m_aIcePlots.get();
    for (const auto & kIcePlot : icePlots) {
        if (kIcePlot.m_eIceLossEvent != eIceLossEvent) continue;
        GameCore::Map::Plot::Instance * pkPlot = kMap.EditPlot(kIcePlot.m_iPlotIndex);
        kBuilder.SetFeatureType(pkPlot, static_cast<GameCore::FeatureTypes>(-1),
                                static_cast<GameCore::DirectionTypes>(-1));
        GameCore::Reporting::Event::Send(0xda20b653u, pkPlot->GetLocation(), -1);
    }
}

// Linux XP2 RVA 0x2dd82c0
RandomEventTypes Manager::GetIceLossEvent(int iPlotIndex) const {
    for (const auto& ice : m_aIcePlots.get())
        if (ice.m_iPlotIndex == iPlotIndex) return ice.m_eIceLossEvent;
    return static_cast<RandomEventTypes>(-1);
}

// Linux XP2 RVA 0x2dd5ce0
void Manager::RemoveBonusResource(int iPlotIndex) {
    GameCore::Map::Instance & kMap = GameCore::Map::EditInstance();
    GameCore::Map::Plot::Instance * pkPlot = kMap.EditPlot(iPlotIndex);
    const GameCore::ResourceTypes eResource = pkPlot->GetResourceType();
    if (eResource != static_cast<GameCore::ResourceTypes>(-1)) {
        const auto & kResources = GameCore::Definitions::GetResourceDefinitions();
        const auto * resource = kResources.At(static_cast<uint>(eResource));
        if (resource->GetResourceClassTypeHash() == 0xa3fcd07bu) {
            auto & kBuilder = kMap.GetResourceBuilder();
            kBuilder.SetResourceType(pkPlot, static_cast<GameCore::ResourceTypes>(-1), 0);
        }
    }
}

// Linux XP2 RVA 0x2dd32b0
void Manager::RebuildVolcanoMap() {
    m_mVolcanoes.clear();
    const auto & volcanoes = m_aVolcanoes.get();
    uint uiIndex = 0;
    for (auto it = volcanoes.begin(); it != volcanoes.end(); ++uiIndex, ++it)
        m_mVolcanoes[(*it).m_iPlotIndex] = uiIndex;

    uint uiNaturalWonderIndex = 0;
    const auto & naturalWonderVolcanoes = m_aNaturalWonderVolcanoes.get();
    for (auto it = naturalWonderVolcanoes.begin(); it != naturalWonderVolcanoes.end();
         ++uiNaturalWonderIndex, ++it) {
        for (int iPlotIndex : (*it).m_aPlotIndices)
            m_mVolcanoes[iPlotIndex] = NW_VOLCANO_FLAG | uiNaturalWonderIndex;
    }
}

// Linux XP2 RVA 0x2dd8310
void Manager::OnFeatureChanged(int iPlotIndex, GameCore::FeatureTypes eNewFeature,
                               GameCore::FeatureTypes) {
    if (eNewFeature == static_cast<GameCore::FeatureTypes>(-1)) return;
    const auto * pkFeatureDef = GameCore::Definitions::GetFeatureDefinitions().Find(static_cast<uint>(eNewFeature));
    if (!pkFeatureDef) return;
    const auto * pDefinitionXP2 = GameCore::Definitions::GetFeature_XP2Definitions().Find(pkFeatureDef->GetTypeHash());
    if (!pDefinitionXP2 || pkFeatureDef->GetTiles() != 1 || !pDefinitionXP2->IsVolcano()) return;
    if (pkFeatureDef->IsNaturalWonder()) {
        eastl::vector<int, eastl::allocator> aPlotIndices;
        aPlotIndices.push_back(iPlotIndex);
        AddNaturalWonderVolcano(aPlotIndices, eNewFeature);
    } else {
        AddVolcano(iPlotIndex);
    }
}

// Linux XP2 RVA 0x2dd8400
void Manager::OnFeatureChanged(const eastl::vector<int, eastl::allocator> & aPlots,
                               GameCore::FeatureTypes eNewFeature,
                               GameCore::FeatureTypes) {
    if (eNewFeature == static_cast<GameCore::FeatureTypes>(-1)) return;
    const auto * pkFeatureDef = GameCore::Definitions::GetFeatureDefinitions().Find(static_cast<uint>(eNewFeature));
    if (!pkFeatureDef) return;
    const auto * pDefinitionXP2 = GameCore::Definitions::GetFeature_XP2Definitions().Find(pkFeatureDef->GetTypeHash());
    if (!pDefinitionXP2 || !pDefinitionXP2->IsVolcano()) return;
    if (pkFeatureDef->IsNaturalWonder()) AddNaturalWonderVolcano(aPlots, eNewFeature);
}

uint Manager::ms_uiComponentIndex = ~0u;

} // namespace GameCore::Map::Feature

// Linux XP2 RVA 0x2dd84e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Feature::Ice & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2dd8530
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Feature::Volcano & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2dd8580
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Feature::NaturalWonderVolcano & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Map {

const GameCore::Map::Feature::Manager & Feature::Manager::Get(const GameCore::Map::IInstance * pkParent) {
    return *static_cast<const Feature::Manager*>(pkParent->GetComponentByIndex(ms_uiComponentIndex));
}

const GameCore::Map::Feature::Manager & Feature::Manager::Get(const GameCore::Map::IInstance & kParent) {
    return *static_cast<const Feature::Manager*>(kParent.GetComponentByIndex(ms_uiComponentIndex));
}

GameCore::Map::Feature::Manager & Feature::Manager::Edit(GameCore::Map::IInstance * pkParent) {
    return *static_cast<Feature::Manager*>(pkParent->EditComponentByIndex(ms_uiComponentIndex));
}

GameCore::Map::Feature::Manager & Feature::Manager::Edit(GameCore::Map::IInstance & kParent) {
    return *static_cast<Feature::Manager*>(kParent.EditComponentByIndex(ms_uiComponentIndex));
}

} // namespace GameCore::Map
