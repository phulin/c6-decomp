#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"

#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

namespace Serialization {

static const int CurrentVersion = 6;

} // namespace Serialization

#include <algorithm>

#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"

#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"

#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"

#include "Civ6/Src/GameCore/Core/Common/Player_IInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Governor.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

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

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"

#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"

#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP2.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"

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

#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.h"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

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

#include "Civ6/Src/GameCore/Shared/Random.h"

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

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"

#include "CivTech/Libs/Math/Common/Math_Hex.h"

#include "WIP/ASL.Shared/Public/Emu/MSVC/ASL.MSVCXhash2012.h"

#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_map"

#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_set"

#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"

#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"

#include "CivTech/Libs/Platform/Common/Platform_Atomics.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/String/Common/String_Palette.h"

#include "CivTech/Libs/Types/Types_BlockAllocator.h"

#include "CivTech/Libs/Types/Types_HashTable.h"

#include "CivTech/Libs/Types/Types_List.h"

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

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorCannotAssign.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorReplace.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor_XP2.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ILogging.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"

#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"

#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"

#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"

#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"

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

#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"

#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.h"

#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Repository.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"

#include "Civ6/Src/GameCore/Shared/Base/Rules_Era_Shared.h"

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"

#include "Civ6/Src/GameCore/Shared/Serialization_STL.h"

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesArray.h"

#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"

#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"

namespace Serialization {

// Linux XP2 RVA 0x2b09260
OStream& operator<<(OStream& stream, const GameCore::Player::Governors& value) {
    stream << CurrentVersion;
    stream << value.m_iGovernorPoints;
    stream << value.m_aPlayerGovernors;
    stream << value.m_iNeutralizedIndefinitely;
    stream << value.m_bTitleConsidered;
    stream << value.m_eFavoredGovernor;
    stream << value.m_iDiplomaticFavor;
    return stream;
}

// Linux XP2 RVA 0x2b0cef0
template<class T>
void SkipEASTLArrayOf(IStream& stream) {
    uint size;
    stream >> size;
    if (size) {
        uint index = 0;
        T value;
        do {
            stream >> value;
            ++index;
        } while (index < size);
    }
}

// Linux XP2 RVA 0x2b092e0
IStream& operator>>(IStream& stream, GameCore::Player::Governors& value) {
    int version;
    stream >> version;
    if (version == 1) {
        int oldGovernorCount;
        stream >> oldGovernorCount;
        SkipEASTLArrayOf<GameCore::GovernorTypes>(stream);
        stream >> value.m_aPlayerGovernors;
        SkipEASTLArrayOf<GameCore::GovernorTypes>(stream);
    } else {
        stream >> value.m_iGovernorPoints;
        stream >> value.m_aPlayerGovernors;
    }
    ReadVersioned(stream, value.m_iNeutralizedIndefinitely, version, 6, 0);
    ReadVersioned(stream, value.m_bTitleConsidered, version, 4, false);
    ReadVersioned(stream, value.m_eFavoredGovernor, version, 5,
                  static_cast<GameCore::GovernorTypes>(-1));
    ReadVersioned(stream, value.m_iDiplomaticFavor, version, 5, 0);
    return stream;
}

} // namespace Serialization

namespace GameCore::Player {

// Linux XP2 RVA 0x2b09410
const GameCore::Player::Governors & Governors::Get(GameCore::PlayerTypes ePlayer) {
    return *static_cast<const Governors *>(Manager::GetInstance().GetPlayer(ePlayer).GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2b09440
const GameCore::Player::Governors & Governors::Get(const GameCore::Player::IInstance * pkPlayer) {
    return *static_cast<const Governors *>(pkPlayer->GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2b09460
const GameCore::Player::Governors & Governors::Get(const GameCore::Player::IInstance & kPlayer) {
    return *static_cast<const Governors *>(kPlayer.GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2b09480
GameCore::Player::Governors & Governors::Edit(GameCore::PlayerTypes ePlayer) {
    return *static_cast<Governors *>(Manager::GetInstance().GetPlayer(ePlayer).EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2b094b0
GameCore::Player::Governors & Governors::Edit(GameCore::Player::IInstance * pkPlayer) {
    return *static_cast<Governors *>(pkPlayer->EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2b094d0
GameCore::Player::Governors & Governors::Edit(GameCore::Player::IInstance & kPlayer) {
    return *static_cast<Governors *>(kPlayer.EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2b094f0
void Governors::Register(const char * pszComponentID, GameCore::Player::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Manager::GetInstance().RegisterComponent(pszComponentID, kFunc);
}

// Linux XP2 RVA 0x2b09560
GameCore::Player::Governors * Governors::Create() {
    return new (Platform::GetMemBlockType(),
        C6_GAME_FILE(R"(XP2\Common\Player_Governors.cpp)", "XP2/Common/Player_Governors.cpp"),
        127, 51, 0) Governors;
}

// Linux XP2 RVA 0x2b095d0
Governors::Governors()
    : GameCore::Player::Component::IInstance(),
      iStartingGovernorCount(0),
      m_aPlayerGovernors(),
      m_pPlayer(),
      m_syncArchive(*this, AutoVariableString("Player::Governors"), AutoVariable::GetSyncManager()),
      m_iGovernorPoints(AutoVariableString("m_iGovernorPoints"), m_syncArchive, 0, false),
      m_iNeutralizedIndefinitely(AutoVariableString("m_iNeutralizedIndefinitely"), m_syncArchive, 0, false),
      m_bTitleConsidered(AutoVariableString("m_bTitleConsidered"), m_syncArchive, false, false),
      m_eFavoredGovernor(AutoVariableString("m_eFavoredGovernor"), m_syncArchive, GovernorTypes::NO_GOVERNOR, false),
      m_iDiplomaticFavor(AutoVariableString("m_iDiplomaticFavor"), m_syncArchive, 0, false) {
}

uint Governors::ms_uiComponentIndex = ~0u;

// Linux XP2 RVA 0x2b09880 destroys the members in reverse declaration order.
Governors::~Governors() = default;

// Linux XP2 RVA 0x2b09920
void Governors::Initialize(GameCore::Player::IInstance * pPlayer) {
    m_pPlayer = static_cast<GameCore::Player::Instance *>(pPlayer);
    Reset();
    ::String::Basic sLogHeader("Turn, EventType, GovernorName, Owner, City");
    Context::Globals::GetLogging()->SetLogFileName(GOVERNORS_LOGGING, L"Governors.csv", 0, sLogHeader.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(GOVERNORS_LOGGING, true);
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2b099e0
void GameCore::Player::Governors::Uninitialize() {
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b099f0
void Governors::Reset() {
    m_iGovernorPoints = 0;
    m_aPlayerGovernors.Clear();
    m_iNeutralizedIndefinitely = 0;
    m_bTitleConsidered = false;
    m_eFavoredGovernor = GovernorTypes::NO_GOVERNOR;
    m_iDiplomaticFavor = 0;
    Definitions::GetGovernorDefinitions();
    m_iMaxGovernorTitles = Definitions::GetGovernorPromotionDefinitions().size();
}

// Linux XP2 RVA 0x2b09aa0
void Governors::DoTurn() {
    for (auto itr = m_aPlayerGovernors.Begin(); itr != m_aPlayerGovernors.End(); ++itr) {
        GameCore::Player::CityID cityID = itr->GetAssignedCityID();
        itr->EditTurnsOnSite(cityID, 1);
        if (itr->GetNeutralizedTurns() > 0) {
            itr->ChangeNeutralizedTurns(-1);
            if (itr->GetNeutralizedTurns() == 0) {
                Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_GOVERNOR_RETURNING_TO_SERVICE_MESSAGE");
                szMessage << Localization::Lookup(itr->GetName().c_str());
                Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_GOVERNOR_RETURNING_TO_SERVICE_SUMMARY");
                szSummary << Localization::Lookup(itr->GetName().c_str());
                szSummary << Localization::Lookup(itr->GetDefinition()->GetTitle());
                Reporting::Notification::Send(m_pPlayer->GetID(), 0xfd35b59bu,
                    szMessage, szSummary, Data::TypedVariantVectorMap(nullptr));
            }
        }
        Reporting::Event::Send(0xcb6c9e05u,
            static_cast<int>(m_pPlayer->GetID()), static_cast<int>(itr->GetType()));
    }
}

// Linux XP2 RVA 0x2b09e20
const bool Governors::HasGovernor(GameCore::GovernorTypes eGovernor) const {
    for (auto itr = m_aPlayerGovernors.Begin(); itr != m_aPlayerGovernors.End(); ++itr)
        if (itr->GetType() == eGovernor) return true;
    return false;
}

// Linux XP2 RVA 0x2b09ec0
const GameCore::Governor::Instance * Governors::GetGovernor(GameCore::GovernorTypes eGovernor) const {
    for (auto itr = m_aPlayerGovernors.Begin(); itr != m_aPlayerGovernors.End(); ++itr)
        if (itr->GetType() == eGovernor) return &*itr;
    return nullptr;
}

// Linux XP2 RVA 0x2b09f70
const GameCore::Governor::Instance * Governors::GetGovernor(int id) const {
    for (auto itr = m_aPlayerGovernors.Begin(); itr != m_aPlayerGovernors.End(); ++itr)
        if (itr->GetID() == id) return &*itr;
    return nullptr;
}

// Linux XP2 RVA 0x2b0a020
GameCore::Governor::Instance * Governors::EditGovernor(GameCore::GovernorTypes eGovernor) {
    for (auto itr = m_aPlayerGovernors.Begin(); itr != m_aPlayerGovernors.End(); ++itr)
        if (itr->GetType() == eGovernor) return &*itr;
    return nullptr;
}

// Linux XP2 RVA 0x2b0a0d0
GameCore::Governor::Instance * Governors::EditGovernor(int id) {
    for (auto itr = m_aPlayerGovernors.Begin(); itr != m_aPlayerGovernors.End(); ++itr)
        if (itr->GetID() == id) return &*itr;
    return nullptr;
}

// Linux XP2 RVA 0x2b0a180
const bool Governors::CanAppoint() const {
    if (GetGovernorPointsSpent() < m_iGovernorPoints.get()) {
        bool bUnappointedGovernor = false;
        int iNumAppointedGovernors = 0;
        const int iMaxGovernorAppointments = Context::Globals::GetParameters()->MAX_GOVERNOR_APPOINTMENTS();
        const GameCore::Definition::GovernorCollection & kGovernors = Definitions::GetGovernorDefinitions();
        for (auto it = kGovernors.begin(); it != kGovernors.end(); ++it) {
            const GovernorTypes eGovernor = static_cast<GovernorTypes>((*it)->GetCollectionIndex());
            if (HasGovernor(eGovernor)) {
                ++iNumAppointedGovernors;
            } else {
                bUnappointedGovernor = true;
            }
        }
        if (bUnappointedGovernor && iNumAppointedGovernors <= iMaxGovernorAppointments) {
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2b0a300
const bool Governors::CanPromote() const {
    if (GetGovernorPointsSpent() < m_iGovernorPoints.get() &&
        GetGovernorPointsSpent() < m_iMaxGovernorTitles) {
        const GameCore::Definition::GovernorPromotionCollection & kGovernorPromotions =
            Definitions::GetGovernorPromotionDefinitions();
        (void)kGovernorPromotions;
        for (auto governor = m_aPlayerGovernors.Begin(); governor != m_aPlayerGovernors.End(); ++governor) {
            const auto & promotions = governor->GetDefinition()->GetPromotionCollection();
            for (const auto & promotion : promotions)
                if (!governor->HasPromotion(static_cast<GameCore::GovernorPromotionTypes>(promotion->GetCollectionIndex()))) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2b0a430
const bool Governors::CanAppointGovernor(GameCore::GovernorTypes eGovernor) const {
    if (!CanAppoint() || HasGovernor(eGovernor)) return false;
    return CanEverAppointGovernor(eGovernor);
}

// Linux XP2 RVA 0x2b0a470
const bool Governors::CanEverAppointGovernor(GameCore::GovernorTypes eGovernor) const {
    const GameCore::Configuration::Game::Instance & kGameConfig = Context::Globals::GetContext()->GetConfiguration();
    const GameCore::CivilizationTypes eCivilization =
        kGameConfig.GetPlayerConfiguration(static_cast<uint>(m_pPlayer->GetID())).GetCivilizationTypeID();
    const GameCore::Definition::CivilizationCollection & kCivs = Definitions::GetCivilizationDefinitions();
    const GameCore::Definition::Civilization * const pCiv = kCivs.Find(static_cast<uint>(eCivilization));
    const GameCore::LeaderTypes eLeader =
        kGameConfig.GetPlayerConfiguration(static_cast<uint>(m_pPlayer->GetID())).GetLeaderTypeID();
    const GameCore::Definition::LeaderCollection & kLeaders = Definitions::GetLeaderDefinitions();
    const GameCore::Definition::Leader * const pLeader = kLeaders.Find(static_cast<uint>(eLeader));
    const GameCore::Definition::Governor * governorInfo =
        Definitions::GetGovernorDefinitions().At(static_cast<uint>(eGovernor));
    if (governorInfo != nullptr) {
        for (const auto * const secretSocietyInfo : governorInfo->GetSecretSocietyCollection()) {
            if (secretSocietyInfo) {
                const GameCore::SecretSocietyTypes eSecretSociety =
                    static_cast<GameCore::SecretSocietyTypes>(secretSocietyInfo->GetCollectionIndex());
                if (!IsAwareOfSecretSociety(eSecretSociety)) return false;
                const GameCore::SecretSocietyTypes ePlayerMembership = GetSecretSociety();
                if (ePlayerMembership != eSecretSociety && ePlayerMembership != GameCore::SecretSocietyTypes(-1))
                    return false;
            }
        }

        GameCore::GovernorTypes eReplacementGovernor = GameCore::GovernorTypes(-1);
        const GameCore::Definition::DefinitionCollection<GameCore::Definition::GovernorReplace> & replacementGovernors =
            Definitions::GetGovernorReplaceDefinitions();
        if (replacementGovernors.GetCount() > 0) {
            for (auto * const & sharedReplaceIt : replacementGovernors)
                if (sharedReplaceIt && sharedReplaceIt->GetBaseGovernorReference()->GetCollectionIndex() == static_cast<uint>(eGovernor))
                    eReplacementGovernor = static_cast<GameCore::GovernorTypes>(sharedReplaceIt->GetCollectionIndex());
        }

        if (eReplacementGovernor != GameCore::GovernorTypes(-1)) {
            const GameCore::Definition::Governor * replacementGovernorInfo =
                Definitions::GetGovernorDefinitions().At(static_cast<uint>(eReplacementGovernor));
            if (replacementGovernorInfo->GetTraitType() != nullptr) {
                if (pCiv) {
                    const auto & civTraitCollection = pCiv->GetTraitCollection();
                    for (const auto & trait : civTraitCollection)
                        if (trait->GetTraitTypeHash() == replacementGovernorInfo->GetTraitTypeHash()) return false;
                }
                if (pLeader) {
                    const auto & leaderTraitCollection = pLeader->GetTraitCollection();
                    for (const auto & ldrTrait : leaderTraitCollection)
                        if (ldrTrait->GetTraitTypeHash() == replacementGovernorInfo->GetTraitTypeHash()) return false;
                }
            }
        } else {
            if (governorInfo->GetTraitType() != nullptr) {
                if (pCiv) {
                    const auto & civTraitCollection = pCiv->GetTraitCollection();
                    for (const auto & trait : civTraitCollection)
                        if (trait->GetTraitTypeHash() == governorInfo->GetTraitTypeHash()) return true;
                }
                if (pLeader) {
                    const auto & leaderTraitCollection = pLeader->GetTraitCollection();
                    for (const auto & ldrTrait : leaderTraitCollection)
                        if (ldrTrait->GetTraitTypeHash() == governorInfo->GetTraitTypeHash()) return true;
                }
                return false;
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x2b0a840
bool Governors::AppointGovernor(GameCore::GovernorTypes eGovernor) {
    if (CanAppointGovernor(eGovernor)) {
        const auto & kGovernors = Definitions::GetGovernorDefinitions();
        const GameCore::Definition::GovernorReference pDefinition = kGovernors.Find(static_cast<uint>(eGovernor));
        if (pDefinition) {
            GameCore::Governor::Instance * pkGovernor = nullptr;
            GameCore::IDType id = m_aPlayerGovernors.Add(&pkGovernor);
            pkGovernor->SetID(id);
            pkGovernor->SetOwner(m_pPlayer->GetID());
            pkGovernor->SetType(eGovernor);
            pkGovernor->SetName(::String::Basic(pDefinition->GetName()));
            pkGovernor->EditIdentityPressure(pDefinition->GetIdentityPressure());
            pkGovernor->SetGovernCityState(pDefinition->IsAssignCityState());

            const auto & kXP2Governors = Definitions::GetGovernor_XP2Definitions();
            const auto * pGovernorXP2 = kXP2Governors.Find(pDefinition->GetTypeHash());
            if (pGovernorXP2) pkGovernor->SetAssignToMajorCiv(pGovernorXP2->IsAssignToMajor());

            const GameCore::Definition::GovernorPromotionCollection & kGovernorPromotions =
                Definitions::GetGovernorPromotionDefinitions();
            (void)kGovernorPromotions;
            for (const auto & promotion : pDefinition->GetPromotionCollection()) {
                if (promotion->IsBaseAbility()) {
                    const GovernorPromotionTypes ePromotion = static_cast<GameCore::GovernorPromotionTypes>(promotion->GetCollectionIndex());
                    PromoteGovernor(eGovernor, ePromotion);
                }
            }

            if (pkGovernor->GetType() == GetTargetGovernor() && GetDiplomaticFavor() != 0)
                Congress::Edit(m_pPlayer->GetID()).ChangeDiplomaticFavor(GetDiplomaticFavor(), GameCore::FavorChangeReason::RESOLUTION);

            Reporting::Event::Send(0x69356374u,
                static_cast<int>(m_pPlayer->GetID()), static_cast<int>(eGovernor));
            GameCore::Game::Instance * pGame = GameCore::Context::Globals::GetGame();
            auto & governorAppointedEvent = pGame->GetSignals().OnGovernorAppointed;
            governorAppointedEvent.Dispatch(pkGovernor);
            HandleLogging(::String::Basic("Governor Appointed"), pkGovernor, nullptr);

            Data::TypedVariantVectorMap kVarMap;
            Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_GOVERNOR_IDLE_MESSAGE");
            Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_GOVERNOR_IDLE_SUMMARY");
            szSummary << Localization::Lookup(pkGovernor->GetName().c_str());
            Reporting::Notification::Send(m_pPlayer->GetID(), 0x22508f03u,
                szMessage, szSummary, kVarMap);
            SetTitleConsidered(false);
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2b0af80
const bool Governors::CanPromoteGovernor(GameCore::GovernorTypes eGovernor) const {
    if (CanPromote()) {
        const auto* governor = Definitions::GetGovernorDefinitions().Find(static_cast<uint>(eGovernor));
        if (governor) {
            for (const auto& promotion : governor->GetPromotionCollection()) {
                if (promotion && CanEarnPromotion(eGovernor,
                    static_cast<GameCore::GovernorPromotionTypes>(promotion->GetCollectionIndex()))) return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2b0b100
const bool Governors::CanEverEarnPromotion(GameCore::GovernorTypes eGovernor, GameCore::GovernorPromotionTypes ePromotion) const {
    if (eGovernor == GameCore::GovernorTypes(-1) || ePromotion == GameCore::GovernorPromotionTypes(-1))
        return false;
    const GameCore::Definition::GovernorPromotion * const promotionDefinition =
        Definitions::GetGovernorPromotionDefinitions().At(static_cast<uint>(ePromotion));
    for (const auto & governor : promotionDefinition->GetGovernorCollection())
        if (governor->GetCollectionIndex() == static_cast<uint>(eGovernor)) return true;
    return false;
}

// Linux XP2 RVA 0x2b0b020
const bool Governors::CanEarnPromotion(GameCore::GovernorTypes eGovernor, GameCore::GovernorPromotionTypes ePromotion) const {
    if (eGovernor == GameCore::GovernorTypes(-1) || ePromotion == GameCore::GovernorPromotionTypes(-1))
        return false;
    for (auto itr = m_aPlayerGovernors.Begin(); itr != m_aPlayerGovernors.End(); ++itr)
        if (itr->GetType() == eGovernor) return CanEarnPromotion(&*itr, ePromotion);
    return false;
}

// Linux XP2 RVA 0x2b0b180
const bool Governors::CanEarnPromotion(const GameCore::Governor::Instance * pkGovernor,
                                        GameCore::GovernorPromotionTypes ePromotion) const {
    if (!pkGovernor || ePromotion == GameCore::GovernorPromotionTypes(-1)) return false;
    if (GetGovernorPointsSpent() >= m_iGovernorPoints.get()) return false;

    const GameCore::Definition::GovernorPromotionReference pPromotionInfo =
        Definitions::GetGovernorPromotionDefinitions().At(static_cast<uint>(ePromotion));
    if (!pPromotionInfo) return false;
    if (!pkGovernor->HasPromotion(ePromotion)) {
        const GameCore::Definition::GovernorReference governorDefinition =
            Definitions::GetGovernorDefinitions().At(static_cast<uint>(pkGovernor->GetType()));
        const GameCore::Definition::GovernorPromotionReference promotionDefinition =
            Definitions::GetGovernorPromotionDefinitions().At(static_cast<uint>(ePromotion));
        if (!promotionDefinition ||
            std::find(promotionDefinition->GetGovernorCollection().begin(),
                      promotionDefinition->GetGovernorCollection().end(), governorDefinition) ==
                promotionDefinition->GetGovernorCollection().end())
            return false;

        const GameCore::Definition::GovernorPromotionReferenceCollection & prereqPromotionCollection =
            promotionDefinition->GetPrereqGovernorPromotions();
        bool hasPrereq = false;
        for (const auto * it : prereqPromotionCollection) {
            const unsigned int index = it->GetCollectionIndex();
            if (pkGovernor->HasPromotion(static_cast<GameCore::GovernorPromotionTypes>(index))) {
                hasPrereq = true;
                break;
            }
        }

        const auto & conditions = Definitions::GetGovernorPromotionConditionDefinitions();
        for (const auto * const promotionCondition : conditions) {
            if (!promotionCondition || promotionCondition->GetGovernorPromotionTypeHash() != promotionDefinition->GetTypeHash())
                continue;
            if (!promotionCondition->GetEarliestGameEraReference()) continue;
            const GameCore::EraTypes eGameEra = GameCore::Game::Eras::Get().GetCurrentEra();
            const GameCore::EraTypes eRequiredEra = static_cast<GameCore::EraTypes>(
                promotionCondition->GetEarliestGameEraReference()->GetCollectionIndex());
            if (eGameEra != eRequiredEra &&
                GameCore::Rules::Era::Get().GetMaxEra(eRequiredEra, eGameEra) == eRequiredEra)
                hasPrereq = false;
        }
        if (!hasPrereq) return false;
    } else {
        return false;
    }
    return true;
}

// Linux XP2 RVA 0x2b0ac10
bool Governors::PromoteGovernor(GameCore::GovernorTypes eGovernor, GameCore::GovernorPromotionTypes ePromotion) {
    if (eGovernor != GameCore::GovernorTypes(-1) && ePromotion != GameCore::GovernorPromotionTypes(-1)) {
        for (auto itr = m_aPlayerGovernors.Begin(); itr != m_aPlayerGovernors.End(); ++itr) {
            if (itr->GetType() == eGovernor && !itr->HasPromotion(ePromotion)) {
                itr->SetPromotion(ePromotion);
                if (itr->GetType() == GetTargetGovernor() && GetDiplomaticFavor() != 0)
                    Congress::Edit(m_pPlayer->GetID()).ChangeDiplomaticFavor(GetDiplomaticFavor(), GameCore::FavorChangeReason::RESOLUTION);
                GameCore::Game::Instance * pGame = GameCore::Context::Globals::GetGame();
                auto & promotionEarnedEvent = pGame->GetSignals().OnGovernorPromoted;
                promotionEarnedEvent.Dispatch(&*itr, ePromotion);
                Reporting::Event::Send(0x8c6b2399u,
                    static_cast<int>(m_pPlayer->GetID()), static_cast<int>(itr->GetType()), static_cast<int>(ePromotion));
                HandleLogging(::String::Basic("Governor Promoted"), &*itr, nullptr);
                return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2b0b3b0
const bool Governors::CanAssignGovernor(GameCore::GovernorTypes eGovernor, GameCore::Player::CityID cityID,
                                         GameCore::Player::Operations::ResultsType * pkResults) const {
    if (eGovernor == GameCore::GovernorTypes(-1) || !cityID.IsValid()) return false;
    const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(cityID);
    if (pkCity) {
        for (auto itr = m_aPlayerGovernors.Begin(); itr != m_aPlayerGovernors.End(); ++itr)
            if (itr->GetType() == eGovernor) return CanAssignGovernor(&*itr, pkCity, pkResults);
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2b0b4a0
const bool Governors::CanAssignGovernor(const GameCore::Governor::Instance * pkGovernor,
                                         const GameCore::City::Instance * pkCity,
                                         GameCore::Player::Operations::ResultsType * pkResults) const {
    bool bResult = false;
    if (pkGovernor) {
        const GameCore::Definition::Governor * const pkGovernorInfo =
            Definitions::GetGovernorDefinitions().Find(static_cast<uint>(pkGovernor->GetType()));
        if (!pkGovernorInfo) return false;

        bool bCanAssign = true;
        for (const auto * pkGovernorCannotAssignInfo : Definitions::GetGovernorCannotAssignDefinitions()) {
            if (pkGovernorCannotAssignInfo &&
                pkGovernorInfo->GetGovernorTypeHash() == pkGovernorCannotAssignInfo->GetGovernorTypeHash() &&
                pkGovernorCannotAssignInfo->IsCannotAssign())
                bCanAssign = false;
        }
        if (bCanAssign) {
            if (pkGovernor->GetNeutralizedTurns() > 0) return false;
            const auto & kVis = m_pPlayer->GetVisibility();
            if (!kVis.IsRevealed(pkCity->GetLocation())) {
                if (pkResults) {
                    const Localization::String text = Localization::Lookup("LOC_GOVERNOR_CANNOT_ASSIGN_TO_UNREVEALED_CITY");
                    Reporting::AddString(*pkResults, 0x87150719u, text);
                }
                return false;
            }
            if (pkGovernor->GetAssignedCityID() != pkCity->GetComponentID()) {
                if (pkGovernor->IsGovernCityState() && pkCity->IsCityState() &&
                    m_pPlayer->GetDiplomacy().HasMet(pkCity->GetOwner()) &&
                    m_pPlayer->GetInfluence().CanGiveTokensToPlayer(pkCity->GetOwner())) {
                    if (m_pPlayer->GetDiplomacy().IsAtWarWith(pkCity->GetOwner())) {
                        if (pkResults) {
                            const Localization::String text = Localization::Lookup("LOC_DIPLOMACY_AT_WAR_WITH_CS");
                            Reporting::AddString(*pkResults, 0x87150719u, text);
                        }
                    } else {
                        bResult = true;
                    }
                }
                if (!bResult) {
                    if (pkGovernor->CanAssignToMajorCiv() && !pkCity->IsCityState() && pkCity->GetOwner() != m_pPlayer->GetID() &&
                        pkCity->GetOwner() != GameCore::PlayerTypes(-1)) {
                        if (m_pPlayer->GetDiplomacy().IsAtWarWith(pkCity->GetOwner())) {
                            if (pkResults) {
                                const Localization::String text = Localization::Lookup("LOC_DIPLOMACY_AT_WAR_WITH_CIVILIZATION");
                                Reporting::AddString(*pkResults, 0x87150719u, text);
                            }
                        } else {
                            bResult = true;
                        }
                    }
                    if (!bResult) {
                        if (pkCity->GetOwner() == m_pPlayer->GetID()) bResult = true;
                    }
                }
            }
        }
    }
    return bResult;
}

// Linux XP2 RVA 0x2b0b810
void Governors::AssignGovernor(GameCore::GovernorTypes eGovernor, GameCore::Player::CityID cityID) {
    if (GameCore::GovernorTypes(-1) == eGovernor || !cityID.IsValid()) return;
    GameCore::City::Instance * pkCity = GameCore::City::CManager::EditCity(cityID);
    if (!pkCity) return;
    for (auto itr = m_aPlayerGovernors.Begin(); itr != m_aPlayerGovernors.End(); ++itr) {
        if (itr->GetType() == eGovernor) {
            AssignGovernor(&*itr, pkCity);
            return;
        }
    }
}

// Linux XP2 RVA 0x2b0b900
void Governors::AssignGovernor(GameCore::Governor::Instance * pkGovernor, GameCore::City::Instance * pkCity) {
    if (!pkGovernor || !pkCity || !CanAssignGovernor(pkGovernor, pkCity, nullptr)) return;

    for (auto itr = m_aPlayerGovernors.Begin(); itr != m_aPlayerGovernors.End(); ++itr) {
        if (itr->GetAssignedCityID() == pkCity->GetComponentID()) {
            UnassignGovernor(&*itr, true, false);
            HandleLogging(::String::Basic("Governor Unassigned"), &*itr, pkCity);
        }
    }

    if (pkGovernor->GetAssignedCityID().IsValid() &&
        pkGovernor->GetAssignedCityID() != pkCity->GetComponentID()) {
        const GameCore::City::Instance * pkCurrentCity = pkGovernor->GetAssignedCity();
        if (pkCurrentCity) {
            Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_GOVERNOR_CHANGED_CITIES_MESSAGE");
            szMessage << pkGovernor->GetName().c_str();
            szMessage << pkCity->GetName();
            Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_GOVERNOR_CHANGED_CITIES_SUMMARY");
            szSummary << pkGovernor->GetName().c_str();
            szSummary << pkCurrentCity->GetName();
            szSummary << pkCity->GetName();
            Reporting::Notification::Send(m_pPlayer->GetID(), 0xa29292b2u,
                pkCity->GetLocation(), szMessage, szSummary);
        }
        UnassignGovernor(pkGovernor, true, false);
    }

    GameCore::Player::CityID pCityID = pkCity->GetComponentID();
    pkGovernor->SetAssignedCityID(pCityID);
    pkGovernor->SetEstablished(false);
    if (pkGovernor->GetTurnsOnSite(pCityID) >=
        GetTurnsToEstablish(GameCore::HashID(static_cast<int>(pkGovernor->GetType()))))
        pkGovernor->SetEstablished(true);
    pkCity->EditCulturalIdentity().DoGovernorChanged();
    GameCore::Game::Instance * pGame = GameCore::Context::Globals::GetGame();
    auto & governorAssignedEvent = pGame->GetSignals().OnGovernorAssignedToCity;
    governorAssignedEvent.Dispatch(pkGovernor, pkCity);
    Reporting::Event::Send(0xcf9c73f1u, pkCity->GetComponentID(),
        static_cast<int>(pkGovernor->GetOwner()), static_cast<int>(pkGovernor->GetType()));
    HandleLogging(::String::Basic("Governor Assigned"), pkGovernor, pkCity);
}

// Linux XP2 RVA 0x2b0c290
const GameCore::Governor::Instance * Governors::GetAssignedGovernor(const GameCore::City::Instance * pkCity) const {
    for (auto itr = m_aPlayerGovernors.Begin(); itr != m_aPlayerGovernors.End(); ++itr) {
        if (itr->GetAssignedCityID() == pkCity->GetComponentID()) return &*itr;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2b0c360
const GameCore::Governor::Instance * Governors::GetAssignedGovernor(GameCore::Player::CityID cityId) const {
    for (auto itr = m_aPlayerGovernors.Begin(); itr != m_aPlayerGovernors.End(); ++itr)
        if (itr->GetAssignedCityID() == cityId) return &*itr;
    return nullptr;
}

// Linux XP2 RVA 0x2b0c430
GameCore::Governor::Instance * Governors::EditAssignedGovernor(const GameCore::City::Instance * pkCity) {
    GameCore::Governor::Instance * pkGovernor = nullptr;
    for (auto itr = m_aPlayerGovernors.Begin(); itr != m_aPlayerGovernors.End(); ++itr) {
        if (itr->GetAssignedCityID() == pkCity->GetComponentID()) {
            pkGovernor = &*itr;
            break;
        }
    }
    return pkGovernor;
}

// Linux XP2 RVA 0x2b0bdc0
void Governors::UnassignGovernor(GameCore::Governor::Instance * pkGovernor, bool bIsMove, bool bIsForced) {
    pkGovernor->SetEstablished(false);
    if (pkGovernor->GetAssignedCity()) {
        GameCore::Game::Instance * pGame = Context::Globals::GetGame();
        auto & governorRemovedEvent = pGame->GetSignals().OnGovernorRemovedFromCity;
        GameCore::City::Instance * pFormerCity = pkGovernor->EditAssignedCity();
        if (pFormerCity == nullptr) return;
        governorRemovedEvent.Dispatch(pkGovernor, pFormerCity);
        pkGovernor->ClearAssignedCityID();
        pFormerCity->EditCulturalIdentity().DoGovernorChanged();
        if (!bIsMove) {
            Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_GOVERNOR_REMOVED_FROM_CITY_MESSAGE");
            szMessage << Localization::Lookup(pFormerCity->GetName());
            Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_GOVERNOR_REMOVED_FROM_CITY_SUMMARY");
            szSummary << Localization::Lookup(pkGovernor->GetName().c_str());
            szSummary << Localization::Lookup(pFormerCity->GetName());
            if (bIsForced) {
                Reporting::Event::Send(0xfcfe6900u, pFormerCity->GetComponentID(),
                    static_cast<int>(m_pPlayer->GetID()), static_cast<int>(pkGovernor->GetType()));
                Reporting::Notification::Send(m_pPlayer->GetID(), 0x8713648fu,
                    pFormerCity->GetLocation(), szMessage, szSummary);
            } else {
                Reporting::Notification::Send(m_pPlayer->GetID(), 0xef16ea65u,
                    pFormerCity->GetLocation(), szMessage, szSummary);
            }
        }
    }

    Data::TypedVariantVectorMap kVarMap;
    Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_GOVERNOR_IDLE_MESSAGE");
    Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_GOVERNOR_IDLE_SUMMARY");
    szSummary << Localization::Lookup(pkGovernor->GetName().c_str());
    Reporting::Notification::Send(m_pPlayer->GetID(), 0x22508f03u,
        szMessage, szSummary, kVarMap);
    SetTitleConsidered(false);
    Reporting::Event::Send(0xcb6c9e05u,
        static_cast<int>(m_pPlayer->GetID()), static_cast<int>(pkGovernor->GetType()));
}

// Linux XP2 RVA 0x2b0c510
void Governors::RemoveGovernorFromCity(const GameCore::City::Instance * pkCity) {
    for (auto itr = m_aPlayerGovernors.Begin(); itr != m_aPlayerGovernors.End(); ++itr)
        if (itr->GetAssignedCityID() == pkCity->GetComponentID()) UnassignGovernor(&*itr, false, true);
}

// Linux XP2 RVA 0x2b0c5e0
void Governors::NeutralizeGovernor(Governor::Instance* governor, int duration) {
    if (governor) {
        if (!HasGovernor(governor->GetType())) return;
        if (governor->GetAssignedCity()) UnassignGovernor(governor, false, true);
        governor->ChangeNeutralizedTurns(duration);
    } else if (duration < 0) {
        for (auto it = m_aPlayerGovernors.Begin(); it != m_aPlayerGovernors.End(); ++it)
            UnassignGovernor(&*it, false, true);
    }
}

// Linux XP2 RVA 0x2b0c6e0
void Governors::ChangeGovernorPoints(int iDelta) {
    if (!m_pPlayer->IsMajor()) return;
    if (iDelta > 0) {
        m_iGovernorPoints += iDelta;
        if (m_iGovernorPoints.get() > m_iMaxGovernorTitles)
            m_iGovernorPoints = m_iMaxGovernorTitles;
        HandleGovernorTitleMessaging();
    }
    Reporting::Event::Send(0xda3ef23du,
        static_cast<int>(m_pPlayer->GetID()), iDelta);
}

// Linux XP2 RVA 0x2b0c790
void Governors::HandleGovernorTitleMessaging() {
    SetTitleConsidered(false);
    const PlayerTypes ePlayer = m_pPlayer->GetID();
    if (CanAppoint()) {
        if (CanPromote()) {
            Reporting::Notification::Send(m_pPlayer->GetID(), 0x66b458a0u);
            Processor::UpdateEndTurnBlockingState(*m_pPlayer);
        } else {
            const int iNumPlayerCities = static_cast<int>(m_pPlayer->GetCities().GetCount());
            if (GetNumGovernors() < iNumPlayerCities) {
                Reporting::Notification::Send(m_pPlayer->GetID(), 0x77af5297u);
                Processor::UpdateEndTurnBlockingState(*m_pPlayer);
            }
        }
    } else if (CanPromote()) {
        Reporting::Notification::Send(m_pPlayer->GetID(), 0xe713cfb6u);
    }

}

// Linux XP2 RVA 0x2b0af40
void Governors::SetTitleConsidered(bool bConsidered) {
    m_bTitleConsidered = bConsidered;
    Processor::UpdateEndTurnBlockingState(*m_pPlayer);
}

// Linux XP2 RVA 0x2b0a240
const int Governors::GetGovernorPointsSpent() const {
    int iPointsSpent = 0;
    for (GameCore::Governor::Instance governor : m_aPlayerGovernors)
        iPointsSpent += governor.GetNumTitles();
    return iPointsSpent;
}

// Linux XP2 RVA 0x2b0c8b0
const GameCore::City::Instance * Governors::GetAssignedCity(const GameCore::Governor::Instance * pkGovernor) const {
    if (pkGovernor) {
        GameCore::Player::CityID cityID = pkGovernor->GetAssignedCityID();
        const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(cityID);
        if (pkCity) return pkCity;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2b0c8e0
GameCore::City::Instance * Governors::EditAssignedCity(GameCore::Governor::Instance * pkGovernor) {
    if (pkGovernor) {
        GameCore::Player::CityID cityID = pkGovernor->GetAssignedCityID();
        GameCore::City::Instance * pkCity = GameCore::City::CManager::EditCity(cityID);
        if (pkCity) return pkCity;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2b0c910
bool Governors::IsGovernorEstablished(GameCore::Governor::Instance * governor) {
    return governor && governor->IsEstablished();
}

// Linux XP2 RVA 0x2b0c920
bool Governors::HaveIdleGovernors() const {
    const int cities = static_cast<int>(m_pPlayer->GetCities().GetCount());
    int assigned = 0;
    bool idle = false;
    auto envoy = GovernorTypes::NO_GOVERNOR;
    for (auto it = m_aPlayerGovernors.Begin(); it != m_aPlayerGovernors.End(); ++it) {
        if (const auto* city = it->GetAssignedCity()) {
            const auto owner = city->GetOwner();
            if (owner == m_pPlayer->GetID()) ++assigned;
        } else if (it->GetNeutralizedTurns() <= 0) {
            idle = true;
            if (it->IsGovernCityState()) envoy = it->GetType();
        }
    }
    if (idle && cities > assigned) return true;
    if (envoy != GovernorTypes::NO_GOVERNOR) {
        for (auto* const& minor : Manager::GetInstance().GetAliveMinors()) {
            if (minor->GetInfluence().CanReceiveInfluence() && m_pPlayer->GetDiplomacy().HasMet(minor->GetID())) {
                for (const auto& city : minor->GetCities()) {
                    if (CanAssignGovernor(envoy, city.GetComponentID(), nullptr)) return true;
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2b0cbd0
const int Governors::GetBaseTurnsUntilEstablished() const {
    return Context::Globals::GetParameters()->GOVERNOR_BASE_TURNS_TO_ESTABLISH();
}

// Linux XP2 RVA 0x2b0c240
const int Governors::GetTurnsToEstablish(GameCore::HashID eGovernorHash) const {
    const int iTransitionTime = GetBaseTurnsUntilEstablished() * 100;
    int iTransitionStrength;
    int iTurnsToEstablish = -1;
    const auto & kGovernors = Definitions::GetGovernorDefinitions();
    const auto * const pDefinition = kGovernors.Find(static_cast<uint>(eGovernorHash));
    if (pDefinition) {
        iTransitionStrength = pDefinition->GetTransitionStrength();
        iTurnsToEstablish = iTransitionTime / iTransitionStrength;
    }
    return iTurnsToEstablish;
}

// Linux XP2 RVA 0x2b0a800
GameCore::SecretSocietyTypes Governors::GetSecretSociety() const {
    auto& manager = GameCore::Game::SecretSocietyManager::Get();
    return manager.GetSocietyMembership(m_pPlayer->GetID());
}

// Linux XP2 RVA 0x2b0a7c0
bool Governors::IsAwareOfSecretSociety(GameCore::SecretSocietyTypes eSecretSociety) const {
    auto& manager = GameCore::Game::SecretSocietyManager::Get();
    return manager.IsAware(m_pPlayer->GetID(), eSecretSociety);
}

// Linux XP2 RVA 0x2b0ae20
void Governors::HandleLogging(::String::Basic sEventType, GameCore::Governor::Instance * pkGovernor,
                              GameCore::City::Instance * pkCity) {
    auto * log = Context::Globals::GetLogging()->GetLogFile(GOVERNORS_LOGGING);
    if (log && log->IsEnabled()) {
        const char * sCityName = "NO CITY";
        if (pkCity) {
            sCityName = pkCity->GetName();
        }
        log->Message("%d, %s, %s, %s, %s", Context::Globals::GetGame()->GetCurrentGameTurn(),
            sEventType.c_str(), pkGovernor->GetName().c_str(),
            Manager::GetInstance().GetCivilizationName(pkGovernor->GetOwner()), sCityName);
    }
}

void Governors::ChangeNeutralizedIndefinitely(int delta) {
    auto& count = m_iNeutralizedIndefinitely.edit();
    count += delta;
    for (auto itr = m_aPlayerGovernors.Begin(); itr != m_aPlayerGovernors.End(); ++itr) {
        Reporting::Event::Send(0xcb6c9e05u,
            static_cast<int>(m_pPlayer->GetID()), static_cast<int>(itr->GetType()));
    }
}

} // namespace GameCore::Player
