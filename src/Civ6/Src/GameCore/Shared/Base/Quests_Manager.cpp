#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_BaseQuest.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Quest.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_ClearBarbarianCamp.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_ConvertCapitalToReligion.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_RecruitGreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_SendTradeRoute.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_TrainUnitType.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_TriggerCivicBoost.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_TriggerTechBoost.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_ZoneDistrictType.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Platform/AllocationSites.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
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
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/String/Common/String_Palette.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_List.h"
#include "CivTech/Libs/Types/Types_BitField.h"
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
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/ItemCreator.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PendingDeal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerDeals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerWorkingDeals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/WorkingDeal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.parts/PendingAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/CircumCircleFuncPtr.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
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

static const int CurrentVersion = 2;

// Linux XP2 RVA 0x26a6c00
OStream& operator<<(OStream& saveTo, const GameCore::Quests::Manager& readFrom) {
    saveTo << CurrentVersion;
    saveTo << readFrom.m_iNumQuestsEverAssigned;
    saveTo << readFrom.m_vCurrentQuestData;
    saveTo << readFrom.m_vCompletedQuestData;

    for (const auto& currentData : readFrom.m_vCurrentQuestData.get()) {
        if (currentData.m_eType != GameCore::QuestTypes(-1)) {
            readFrom.m_vpQuestLogic[static_cast<int>(currentData.m_eType)]->WriteParameterData(
                saveTo, currentData);
        }
    }
    for (const auto& completedData : readFrom.m_vCompletedQuestData.get()) {
        if (completedData.m_eType != GameCore::QuestTypes(-1)) {
            readFrom.m_vpQuestLogic[static_cast<int>(completedData.m_eType)]->WriteParameterData(
                saveTo, completedData);
        }
    }
    return saveTo;
}

// Linux XP2 RVA 0x26a6d20
IStream& operator>>(IStream& loadFrom, GameCore::Quests::Manager& writeTo) {
    int iVersion;
    loadFrom >> iVersion;
    loadFrom >> writeTo.m_iNumQuestsEverAssigned;
    loadFrom >> writeTo.m_vCurrentQuestData;
    loadFrom >> writeTo.m_vCompletedQuestData;

    if (iVersion >= CurrentVersion) {
        for (auto& currentData : writeTo.m_vCurrentQuestData.edit()) {
            if (currentData.m_eType != GameCore::QuestTypes(-1)) {
                writeTo.m_vpQuestLogic[static_cast<int>(currentData.m_eType)]->ReadParameterData(
                    loadFrom, currentData);
            }
        }
        for (auto& completedData : writeTo.m_vCompletedQuestData.edit()) {
            if (completedData.m_eType != GameCore::QuestTypes(-1)) {
                writeTo.m_vpQuestLogic[static_cast<int>(completedData.m_eType)]->ReadParameterData(
                    loadFrom, completedData);
            }
        }
    }
    return loadFrom;
}

} // namespace Serialization

namespace GameCore::Quests {

uint Manager::ms_uiComponentIndex = ~0u;
uint Manager::ms_uiComponentID;

// Linux XP2 RVA 0x26a6e50
const Manager & Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x26a6e70
Manager & Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x26a6e90
void Manager::RegisterComponent(const char * pszComponentID, Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

} // namespace GameCore::Quests

namespace GameCore {
QuestTypes QUEST_CONVERT_CAPITAL_TO_RELIGION;
QuestTypes QUEST_SEND_TRADE_ROUTE;
QuestTypes QUEST_CLEAR_BARBARIAN_CAMP;
QuestTypes QUEST_TRAIN_UNIT_TYPE;
QuestTypes QUEST_ZONE_DISTRICT_TYPE;
QuestTypes QUEST_TRIGGER_TECH_BOOST;
QuestTypes QUEST_TRIGGER_CIVIC_BOOST;
QuestTypes QUEST_RECRUIT_GREAT_PERSON_CLASS;
}

namespace GameCore::Quests {

// Linux XP2 RVA 0x26a6f10
Manager* Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE("Quests_Manager.cpp"),
        107, 51, 0) Manager();
}

// Linux XP2 RVA 0x26a6f80
Manager::Manager()
    : m_syncArchive(*this, AutoVariableString("Quests::Manager"), AutoVariable::GetSyncManager()),
      m_iNumQuestsEverAssigned(AutoVariableString("m_iNumQuestsEverAssigned"), m_syncArchive, 0, false),
      m_vCurrentQuestData(AutoVariableString("m_vCurrentQuestData"), m_syncArchive),
      m_vCompletedQuestData(AutoVariableString("m_vCompletedQuestData"), m_syncArchive) {
    GameCore::Player::ComponentID kComponentID(
        GameCore::PlayerTypes(-1), 0,
        GameCore::Player::ComponentID::GAME_QUESTMANAGER);
    m_syncArchive.SetID(kComponentID.GetBits());
}

// Linux XP2 RVA 0x26a7280
void Manager::Initialize(GameCore::Game::IInstance* pkParent) {
    m_pkParent = pkParent;
    Manager::Reset();

    GameCore::QUEST_CONVERT_CAPITAL_TO_RELIGION = GameCore::Types::GetIndex(
        GameCore::QuestTypes(GameCore::Utilities::MakeHash("QUEST_CONVERT_CAPITAL_TO_RELIGION")));
    GameCore::QUEST_SEND_TRADE_ROUTE = GameCore::Types::GetIndex(
        GameCore::QuestTypes(GameCore::Utilities::MakeHash("QUEST_SEND_TRADE_ROUTE")));
    GameCore::QUEST_CLEAR_BARBARIAN_CAMP = GameCore::Types::GetIndex(
        GameCore::QuestTypes(GameCore::Utilities::MakeHash("QUEST_CLEAR_BARBARIAN_CAMP")));
    GameCore::QUEST_TRAIN_UNIT_TYPE = GameCore::Types::GetIndex(
        GameCore::QuestTypes(GameCore::Utilities::MakeHash("QUEST_TRAIN_UNIT_TYPE")));
    GameCore::QUEST_ZONE_DISTRICT_TYPE = GameCore::Types::GetIndex(
        GameCore::QuestTypes(GameCore::Utilities::MakeHash("QUEST_ZONE_DISTRICT_TYPE")));
    GameCore::QUEST_TRIGGER_TECH_BOOST = GameCore::Types::GetIndex(
        GameCore::QuestTypes(GameCore::Utilities::MakeHash("QUEST_TRIGGER_TECH_BOOST")));
    GameCore::QUEST_TRIGGER_CIVIC_BOOST = GameCore::Types::GetIndex(
        GameCore::QuestTypes(GameCore::Utilities::MakeHash("QUEST_TRIGGER_CIVIC_BOOST")));
    GameCore::QUEST_RECRUIT_GREAT_PERSON_CLASS = GameCore::Types::GetIndex(
        GameCore::QuestTypes(GameCore::Utilities::MakeHash("QUEST_RECRUIT_GREAT_PERSON_CLASS")));

    AllocateAndRegisterQuest<Logic::ConvertCapitalToReligion>(GameCore::QUEST_CONVERT_CAPITAL_TO_RELIGION);
    AllocateAndRegisterQuest<Logic::SendTradeRoute>(GameCore::QUEST_SEND_TRADE_ROUTE);
    AllocateAndRegisterQuest<Logic::ClearBarbarianCamp>(GameCore::QUEST_CLEAR_BARBARIAN_CAMP);
    AllocateAndRegisterQuest<Logic::TrainUnitType>(GameCore::QUEST_TRAIN_UNIT_TYPE);
    AllocateAndRegisterQuest<Logic::ZoneDistrictType>(GameCore::QUEST_ZONE_DISTRICT_TYPE);
    AllocateAndRegisterQuest<Logic::TriggerTechBoost>(GameCore::QUEST_TRIGGER_TECH_BOOST);
    AllocateAndRegisterQuest<Logic::TriggerCivicBoost>(GameCore::QUEST_TRIGGER_CIVIC_BOOST);
    AllocateAndRegisterQuest<Logic::RecruitGreatPersonClass>(GameCore::QUEST_RECRUIT_GREAT_PERSON_CLASS);
    SubscribeToSignals();
}

template<class MethodT0>
void Manager::AllocateAndRegisterQuest(GameCore::QuestTypes q) {
    if (static_cast<int>(q) < 0) return;
    if (static_cast<int>(q) > static_cast<int>(m_vpQuestLogic.get().size())) return;

    m_vpQuestLogic[static_cast<int>(q)].reset(new (Platform::GetMemBlockType(),
        Platform::AllocationSites::QuestsManager,
        119, 51, 0) MethodT0);
    m_vpQuestLogic[static_cast<int>(q)]->SubscribeToSignals();
}

// Linux XP2 RVA 0x26a8510
template void Manager::AllocateAndRegisterQuest<Logic::ConvertCapitalToReligion>(GameCore::QuestTypes);

// Linux XP2 RVA 0x26a85e0
template void Manager::AllocateAndRegisterQuest<Logic::SendTradeRoute>(GameCore::QuestTypes);

// Linux XP2 RVA 0x26a86b0
template void Manager::AllocateAndRegisterQuest<Logic::ClearBarbarianCamp>(GameCore::QuestTypes);

// Linux XP2 RVA 0x26a8780
template void Manager::AllocateAndRegisterQuest<Logic::TrainUnitType>(GameCore::QuestTypes);

// Linux XP2 RVA 0x26a8850
template void Manager::AllocateAndRegisterQuest<Logic::ZoneDistrictType>(GameCore::QuestTypes);

// Linux XP2 RVA 0x26a8920
template void Manager::AllocateAndRegisterQuest<Logic::TriggerTechBoost>(GameCore::QuestTypes);

// Linux XP2 RVA 0x26a89f0
template void Manager::AllocateAndRegisterQuest<Logic::TriggerCivicBoost>(GameCore::QuestTypes);

// Linux XP2 RVA 0x26a8ac0
template void Manager::AllocateAndRegisterQuest<Logic::RecruitGreatPersonClass>(GameCore::QuestTypes);

// Linux XP2 RVA 0x26a7460
void Manager::SubscribeToSignals() {
    if (Context::Globals::GetContext()->GetWorldBuilder().IsActive()) return;
    auto* pGame = Context::Globals::EditGame();
    if (!pGame) return;

    m_onPlayersMet = pGame->GetSignals().OnPlayersMet.Subscribe(
        Message::Slot(this, &Manager::OnPlayersMet));
    if (pGame->GetComponentByName("GameEras")) {
        m_onGameEraChanged = pGame->GetSignals().OnGameEraChanged.Subscribe(
            Message::Slot(this, &Manager::OnGameEraChanged));
    } else {
        m_onPlayerChangeEra = pGame->GetSignals().OnPlayerChangeEra.Subscribe(
            Message::Slot(this, &Manager::OnPlayerChangeEra));
    }
}

// Linux XP2 RVA 0x26a78c0
void Manager::GetActiveQuestName(PlayerTypes eActor, PlayerTypes eFromPlayer,
                                 QuestTypes eQuest, String::Basic& sText) const {
    sText = "";
    auto itData = m_vCurrentQuestData.get().begin();
    auto endData = m_vCurrentQuestData.get().end();
    while (itData != endData) {
        if (itData->m_eState == QuestStates::ACTIVE && itData->m_eActor == eActor &&
            itData->m_eClient == eFromPlayer && itData->m_eType == eQuest) break;
        ++itData;
    }
    if (itData == endData) return;

    auto itQuest = eastl::find_if(m_vpQuestLogic.get().begin(), m_vpQuestLogic.get().end(),
        [eQuest](const std::unique_ptr<Logic::BaseQuest>& quest) {
            return quest && quest->GetType() == eQuest;
        });
    if (itQuest == m_vpQuestLogic.get().end() || !*itQuest) return;
    (*itQuest)->GetName(*itData, sText);
}

// Linux XP2 RVA 0x26a7b60
void Manager::GetActiveQuestReward(PlayerTypes eActor, PlayerTypes eFromPlayer,
                                   QuestTypes eQuest, String::Basic& sText) const {
    sText = "";
    auto itData = m_vCurrentQuestData.get().begin();
    auto endData = m_vCurrentQuestData.get().end();
    while (itData != endData) {
        if (itData->m_eState == QuestStates::ACTIVE && itData->m_eActor == eActor &&
            itData->m_eClient == eFromPlayer && itData->m_eType == eQuest) break;
        ++itData;
    }
    if (itData == endData) return;

    auto itQuest = eastl::find_if(m_vpQuestLogic.get().begin(), m_vpQuestLogic.get().end(),
        [eQuest](const std::unique_ptr<Logic::BaseQuest>& quest) {
            return quest && quest->GetType() == eQuest;
        });
    if (itQuest == m_vpQuestLogic.get().end() || !*itQuest) return;
    (*itQuest)->GetReward(*itData, sText);
}

// Linux XP2 RVA 0x26a7cb0
void Manager::AttemptNewQuests(PlayerTypes eClient, PlayerTypes eActor) {
    int iActiveQuests = CountActiveQuestsFromPlayer(eActor, eClient);
    const int iAllowedQuests = 1;
    int iMissingQuests = iAllowedQuests - iActiveQuests;
    if (iMissingQuests > 0) {
        QuestTypes eMostRecentCompleted = QuestTypes::NO_QUEST;
        int iMostRecentCompletedTurn = static_cast<int>(0x80000000u);
        for (const QuestData& kCompletedQuestData : m_vCompletedQuestData.get()) {
            if (kCompletedQuestData.m_eClient == eClient && kCompletedQuestData.m_eActor == eActor &&
                kCompletedQuestData.m_iTurnCompleted > iMostRecentCompletedTurn) {
                iMostRecentCompletedTurn = kCompletedQuestData.m_iTurnCompleted;
                eMostRecentCompleted = kCompletedQuestData.m_eType;
            }
        }

        GameCore::Utilities::WeightedVector<QuestTypes, 1> vCandidates;
        for (const auto& pQuestLogic : m_vpQuestLogic.get()) {
            if (pQuestLogic->GetType() != eMostRecentCompleted &&
                pQuestLogic->IsValidToStartQuest(eClient, eActor))
                vCandidates.push_back(pQuestLogic->GetType(), 1);
        }

        if (vCandidates.size() <= 0) return;
        GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
            &EditParent(), &GameCore::Game::Instance::GetRandNum);
        for (int i = 0; i < iMissingQuests && vCandidates.size() > 0; ++i) {
            const QuestTypes eNewQuest = vCandidates.RemoveAtRandom(
                &fcn, "Selecting a random new quest");
            auto pQuestLogic = eastl::find_if(m_vpQuestLogic.get().begin(), m_vpQuestLogic.get().end(),
                [eNewQuest](const std::unique_ptr<Logic::BaseQuest>& quest) {
                    return quest && quest->GetType() == eNewQuest;
                });
            if (pQuestLogic == m_vpQuestLogic.get().end() || !*pQuestLogic) break;
            QuestData kData;
            (*pQuestLogic)->StartQuest(kData, eClient, eActor, m_iNumQuestsEverAssigned++);
            m_vCurrentQuestData.edit().push_back(kData);
        }
    }
}

// Linux XP2 RVA 0x26a7710
void Manager::DoTurn() {
    CleanupFinishedQuests();
}

// Linux XP2 RVA 0x26a7400
void Manager::Reset() {
    m_iNumQuestsEverAssigned = 0;
    m_vCurrentQuestData.edit().clear();
    m_vCompletedQuestData.edit().clear();
    m_vpQuestLogic.Reset();
}

// Linux XP2 RVA 0x26a7640
void Manager::Uninitialize() {
    m_syncArchive.SetID(0xffffffffu);
    UnsubscribeFromSignals();
    m_iNumQuestsEverAssigned = 0;
    m_vCurrentQuestData.edit().clear();
    m_vCompletedQuestData.edit().clear();
    m_vpQuestLogic.edit().clear();
}

// Linux XP2 RVA 0x26a7720
void Manager::CleanupFinishedQuests() {
    auto it = m_vCurrentQuestData.edit().begin();
    while (it != m_vCurrentQuestData.edit().end()) {
        if (it->m_eState != QuestStates::COMPLETED) {
            if (it->m_eState != QuestStates::CANCELLED) {
                ++it;
                continue;
            }
        } else {
            m_vCompletedQuestData.edit().push_back(*it);
        }
        it = m_vCurrentQuestData.edit().erase(it);
    }
}

// Linux XP2 RVA 0x26a77d0
bool Manager::HasActiveQuestFromPlayer(PlayerTypes eActor, PlayerTypes eFromPlayer, QuestTypes eQuest) const {
    for (const auto& q : m_vCurrentQuestData.get())
        if (q.m_eState == QuestStates::ACTIVE && q.m_eActor == eActor &&
            q.m_eClient == eFromPlayer && q.m_eType == eQuest) return true;
    return false;
}

// Linux XP2 RVA 0x26a7fc0
void Manager::OnPlayersMet(Player::Instance * pFirstPlayer, Player::Instance * pSecondPlayer) {
    if (!pFirstPlayer || !pSecondPlayer) return;
    AttemptNewQuests(pFirstPlayer->GetID(), pSecondPlayer->GetID());
    AttemptNewQuests(pSecondPlayer->GetID(), pFirstPlayer->GetID());
}

// Linux XP2 RVA 0x26a80e0
void Manager::OnPlayerChangeEra(PlayerTypes ePlayer, EraTypes eOldEra, EraTypes eNewEra) {
    for (auto client : Player::Manager::Get().GetWasEverAliveIDs())
        AttemptNewQuests(client, ePlayer);
}

// Linux XP2 RVA 0x26a8030
void Manager::OnGameEraChanged(EraTypes eOldEra, EraTypes eNewEra) {
    const auto& players = Player::Manager::Get();
    for (auto client : players.GetWasEverAliveIDs())
        for (auto actor : players.GetWasEverAliveIDs())
            AttemptNewQuests(client, actor);
}

} // namespace GameCore::Quests

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Quests {
Manager::~Manager() = default;
}

#ifdef _MSC_VER

namespace GameCore::Quests {

// Linux XP2 RVA 0x26a7a10
void Manager::GetActiveQuestDescription(PlayerTypes eActor, PlayerTypes eFromPlayer,
                                 QuestTypes eQuest, String::Basic& sText) const {
    sText = "";
    auto itData = m_vCurrentQuestData.get().begin();
    auto endData = m_vCurrentQuestData.get().end();
    while (itData != endData) {
        if (itData->m_eState == QuestStates::ACTIVE && itData->m_eActor == eActor &&
            itData->m_eClient == eFromPlayer && itData->m_eType == eQuest) break;
        ++itData;
    }
    if (itData == endData) return;

    auto itQuest = eastl::find_if(m_vpQuestLogic.get().begin(), m_vpQuestLogic.get().end(),
        [eQuest](const std::unique_ptr<Logic::BaseQuest>& quest) {
            return quest && quest->GetType() == eQuest;
        });
    if (itQuest == m_vpQuestLogic.get().end() || !*itQuest) return;
    (*itQuest)->GetDescription(*itData, sText);
}

} // namespace GameCore::Quests
#endif

namespace GameCore::Quests {

// Linux XP2 RVA 0x26a76c0
void Manager::UnsubscribeFromSignals() {
    if (Context::Globals::GetContext()->GetWorldBuilder().IsActive()) return;
    EditParent();
    m_onPlayersMet.Unsubscribe();
    m_onPlayerChangeEra.Unsubscribe();
    m_onGameEraChanged.Unsubscribe();
}

// Linux XP2 RVA 0x26a7850
int Manager::CountActiveQuestsFromPlayer(PlayerTypes eActor, PlayerTypes eFromPlayer) const {
    int count = 0;
    for (const auto& q : m_vCurrentQuestData.get())
        if (q.m_eState == QuestStates::ACTIVE && q.m_eActor == eActor && q.m_eClient == eFromPlayer)
            ++count;
    return count;
}

} // namespace GameCore::Quests
