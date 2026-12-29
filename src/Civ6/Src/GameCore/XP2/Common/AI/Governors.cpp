#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/src/GameCore/InvalidID.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include <algorithm>
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Reconstruction/inc/GameCore/GENERALIZEDASSIGNMENT_ALGORITHM/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/Core/Common/Player_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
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
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_BitField.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.h"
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
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/ItemCreator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PendingDeal.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerDeals.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerWorkingDeals.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/WorkingDeal.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.parts/PendingAction.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/CircumCircleFuncPtr.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"
#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Repository.h"

namespace Serialization {

// Linux XP2 RVA 0x2115780
OStream& operator<<(OStream& stream, const GameCore::AI::GovernorAnalysis& value) {
    const int version = 4;
    stream << version;
    stream << (value.m_player ? value.m_player->GetID() : static_cast<GameCore::PlayerTypes>(-1));
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_governor),
                     GameCore::Definitions::GetGovernorDefinitions());
    stream << value.m_cityIds;
    stream << value.m_values;
    return stream;
}

// Linux XP2 RVA 0x2115810
IStream& operator>>(IStream& stream, GameCore::AI::GovernorAnalysis& value) {
    int version;
    stream >> version;
    GameCore::PlayerTypes player;
    ReadVersioned(stream, player, version, 2, GameCore::PlayerTypes(-1));
    if (player != GameCore::PlayerTypes(-1)) {
        value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(player);
    }
    if (version <= 2) {
        unsigned int cityId;
        ReadVersioned(stream, cityId, version, 2, GameCore::INVALID_ID);
    }
    value.m_governor = static_cast<GameCore::GovernorTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetGovernorDefinitions(), version, 2, -1));
    if (version <= 2) {
        GameCore::FixedPoint score;
        ReadVersioned(stream, score, version, 2, GameCore::FixedPoint(0));
    }
    if (version <= 3) {
        Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0>> cityIds;
        ReadVersioned(stream, cityIds, version, 3, cityIds);
    }
    ReadVersioned(stream, value.m_cityIds, version, 4, value.m_cityIds);
    ReadVersioned(stream, value.m_values, version, 3, value.m_values);
    return stream;
}

// Linux XP2 RVA 0x21159c0
OStream& operator<<(OStream& stream, const GameCore::AI::GovernorPromotionAnalysis& value) {
    const int version = 2;
    stream << version;
    stream << (value.m_player ? value.m_player->GetID() : static_cast<GameCore::PlayerTypes>(-1));
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_promotion),
                     GameCore::Definitions::GetGovernorPromotionDefinitions());
    stream << value.m_forGovernors;
    stream << value.m_value;
    return stream;
}

// Linux XP2 RVA 0x2115a50
IStream& operator>>(IStream& stream, GameCore::AI::GovernorPromotionAnalysis& value) {
    int version;
    stream >> version;
    GameCore::PlayerTypes player;
    stream >> player;
    if (player != GameCore::PlayerTypes(-1)) {
        value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(player);
    }
    const auto promotion = static_cast<GameCore::GovernorPromotionTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetGovernorPromotionDefinitions()));
    value.m_promotion = promotion;
    ReadVersioned(stream, value.m_forGovernors, version, 2, value.m_forGovernors);
    if (version <= 1) {
        GameCore::GovernorTypes governor;
        stream >> governor;
        const auto& definitions = GameCore::Definitions::GetGovernorDefinitions();
        const auto& governors = GameCore::Player::Governors::Get(player);
        for (const auto* definition : definitions) {
            if (governors.CanEverEarnPromotion(
                    static_cast<GameCore::GovernorTypes>(definition->GetCollectionIndex()), promotion)) {
                value.m_forGovernors.push_back(
                    static_cast<GameCore::GovernorTypes>(definition->GetCollectionIndex()));
            }
        }
    }
    stream >> value.m_value;
    return stream;
}

// Linux XP2 RVA 0x2115ba0
OStream& operator<<(OStream& stream, const GameCore::AI::Governors& value) {
    const int version = 3;
    stream << version;
    stream << (value.m_player.IsNULL() ? GameCore::PlayerTypes(-1) : value.m_player->GetID());
    stream << value.m_doneOffTurn;
    stream << value.m_governorAnalyzers;
    stream << value.m_governorPromotionAnalyzers;
    return stream;
}

// Linux XP2 RVA 0x2115c40
IStream& operator>>(IStream& stream, GameCore::AI::Governors& value) {
    int version;
    stream >> version;
    GameCore::PlayerTypes player = GameCore::PlayerTypes(-1);
    stream >> player;
    if (player != GameCore::PlayerTypes(-1)) {
        value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(player);
    }
    value.InitArchive();
    value.InitializeLists();
    ReadVersioned(stream, value.m_doneOffTurn, version, 3, false);
    stream >> value.m_governorAnalyzers;
    value.m_governorPromotionAnalyzers.edit().Reset();
    ReadVersioned(stream, value.m_governorPromotionAnalyzers, version, 2,
                  value.m_governorPromotionAnalyzers);
    return stream;
}

} // namespace Serialization

// The final FixedPoint copy in the generated analysis records can unwind in XP2.

namespace GameCore::AI {

// Linux XP2 RVA 0x2116c00
const GameCore::AI::Governors & Governors::Get(const GameCore::Player::IInstance & player) {
    return static_cast<const Governors &>(*player.GetAIComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2116c70
GameCore::AI::Governors & Governors::Edit(GameCore::Player::IInstance & player) {
    return static_cast<Governors &>(*player.EditAIComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2116d00
GameCore::AI::Governors * Governors::Create() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/Governors.cpp",
                0x186, 0x33, 0) Governors();
}

// Linux XP2 RVA 0x2116c50
GameCore::AI::Governors & Governors::Edit(GameCore::Player::IInstance * player) {
    return static_cast<Governors &>(*player->EditAIComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2116bb0
const GameCore::AI::Governors & Governors::Get(GameCore::PlayerTypes player) {
    const auto & instance = GameCore::Player::Manager::GetInstance().GetPlayer(player);
    return static_cast<const Governors &>(*instance.GetAIComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2117060
void Governors::Initialize(GameCore::Player::IInstance * player) {
    m_player = static_cast<GameCore::Player::Instance *>(player);
    InitArchive();
    InitializeLists();
}

// Linux XP2 RVA 0x2116c90
void Governors::Register(const char * componentID, GameCore::Player::CreateAIComponentFunc create) {
    ms_uiComponentIndex = GameCore::Player::Manager::GetInstance().RegisterAIComponent(componentID, create);
}

// Linux XP2 RVA 0x21170b0
void Governors::Uninitialize() {
    m_syncArchive.SetID(UINT32_MAX);
    m_offTurnSignal.Unsubscribe();
    m_receivedContractSignal.Unsubscribe();
    m_startTurnSignal.Unsubscribe();
    m_player = nullptr;
}

// Linux XP2 RVA 0x2118170
bool Governors::ReceiveContract(GameCore::AI::Control::Handle & contract) {
    return false;
}

// Linux XP2 RVA 0x2115d40
void Governors::InitArchive() {
    m_syncArchive.SetID(m_player->IsParticipant()
        ? GameCore::Player::ComponentID{m_player->GetID(), 0,
                                        GameCore::Player::ComponentID::AI_GOVERNORS}.GetBits()
        : UINT32_MAX);
    GameCore::Context::Globals::GetLogging()->SetLogFileName(
        AI_GOVERNOR_LOGGING, L"AI_Governors.csv", 0,
        "Game Turn, Player, Governor, Assignment, Promotions");
    GameCore::Context::Globals::GetLogging()->SetTypeEnabled(
        AI_GOVERNOR_LOGGING,
        GameCore::Context::Globals::GetLogging()->IsEnabled(0x10b39140));
}

// Linux XP2 RVA 0x2117660
void Governors::LogGovernorAnalysis() const {
    GameCore::Interfaces::ILogFile1 * log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(0xc048889e);
    if (!log || !log->IsEnabled()) return;
    if (!m_player->IsMajor()) return;

    const int turn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    const auto & governorDefs = GameCore::Definitions::GetGovernorDefinitions();
    for (const auto & governorDef : governorDefs) {
        String::Basic scores("");
        String::Basic addition("");
        scores.Format("%d, %d, %s, %d", turn, m_player->GetID(),
                      governorDef->GetGovernorType(),
                      m_governorAnalyzers.get()[governorDef->GetCollectionIndex()]
                          .Value().AsInt());
        for (const auto * const & promotion : governorDef->GetPromotionCollection()) {
            if (!promotion) continue;
            const auto & analysis = m_governorPromotionAnalyzers.get()[promotion->GetCollectionIndex()];
            addition.Format(", %d:%s", analysis.Value().AsInt(), promotion->GetGovernorPromotionType());
            scores += addition;
        }
        log->Message(scores.c_str());
    }
}
// Linux XP2 RVA 0x2118080
GameCore::AI::OffTurnProcessingStatus Governors::DoOffTurn(
    GameCore::AI::ShouldContinueFunction shouldContinue) {
    GameCore::AI::OffTurnProcessingStatus status =
        GameCore::AI::OffTurnProcessingStatus::NOT_PROCESSED;
    if (!m_doneOffTurn.get() && m_player->GetGrandStrategicAI().GetUnitProduction().IsReady() &&
        m_player->GetCultureAI().HasAnalyzedPolicyTree() &&
        m_player->GetDiplomaticAI().HasAnalyzedDiplomaticRelations()) {
        GameCore::AI::GlobalAi & globalAi = GameCore::Context::Globals::GetGame()->GetGlobalAi();
        globalAi.SubmitJob(m_governorAnalyzer, "Governor Analyzer");
        globalAi.RunJobs();
        m_doneOffTurn = true;
        status = shouldContinue();
    }
    return status;
}

// Linux XP2 RVA 0x2117eb0
GameCore::FixedPoint Governors::BestGovernorValue() const {
    const GameCore::Player::Governors & playerGovernors =
        GameCore::Player::Governors::Get(m_player->GetID());
    GameCore::FixedPoint bestValue(0);
    for (uint governor = 0;
         governor < GameCore::Definitions::GetGovernorDefinitions().GetCount(); ++governor) {
        if (playerGovernors.HasGovernor(static_cast<GameCore::GovernorTypes>(governor))) {
            for (const auto & promotionAnalysis : m_governorPromotionAnalyzers.get()) {
                if (promotionAnalysis.HasGovernor(static_cast<GameCore::GovernorTypes>(governor)) &&
                    promotionAnalysis.Value() > bestValue) {
                    bestValue = promotionAnalysis.Value();
                }
            }
        } else {
            bestValue = std::max(bestValue, m_governorAnalyzers.get()[governor].Value());
        }
    }
    return bestValue;
}

// Linux XP2 RVA 0x2116d70
Governors::Governors()
    : m_syncArchive(*this, "AI::Governors", AutoVariable::GetSyncManager()),
      m_doneOffTurn("m_doneOffTurn", m_syncArchive, false, false),
      m_governorAnalyzers("m_governorAnalyzers", m_syncArchive),
      m_governorPromotionAnalyzers("m_governorPromotionAnalyzers", m_syncArchive) {}

// Linux XP2 RVA 0x2115e10
void Governors::InitializeLists() {
    m_offTurnSignal = m_player->GetSignals().OnOffTurnProcessing.Subscribe(
        GameCore::Message::Slot(this, &Governors::DoOffTurn));
    m_receivedContractSignal = m_player->GetSignals().OnReceivedNewContract.Subscribe(
        GameCore::Message::Slot(this, &Governors::ReceiveContract));
    m_startTurnSignal = m_player->GetSignals().OnStartNewTurn.Subscribe(
        [this](GameCore::AI::Control::ControlPriority) {
            m_doneOffTurn.edit() = false;
            m_governorAnalyzer.ResetTurn();
            return true;
        });

    m_governorAnalyzers.edit().Reset();
    m_governorPromotionAnalyzers.edit().Reset();
    for (uint i = 0; i < GameCore::Definitions::GetGovernorDefinitions().GetCount(); ++i) {
        m_governorAnalyzers.edit()[static_cast<int>(i)].Initialize(
            static_cast<GameCore::GovernorTypes>(i), m_player.get());
    }
    for (uint i = 0; i < GameCore::Definitions::GetGovernorPromotionDefinitions().GetCount(); ++i) {
        m_governorPromotionAnalyzers.edit()[static_cast<int>(i)].Initialize(
            static_cast<GameCore::GovernorPromotionTypes>(i), m_player.get());
    }
    m_governorAnalyzer.Initialize(m_governorAnalyzers.edit(), m_governorPromotionAnalyzers.edit(),
                                  m_player->IsMajor());
}

// Linux XP2 RVA 0x2117120
void Governors::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool) {
    if (priority != static_cast<GameCore::AI::Control::ControlPriority>(2)) return;
    LogGovernorAnalysis();
    if (m_player->IsHuman()) return;

    const GameCore::Player::Governors & playerGovernors =
        GameCore::Player::Governors::Get(m_player.get());
    GameCore::FixedPoint bestScore(0);
    if (playerGovernors.CanAppoint() || playerGovernors.CanPromote()) {
        const auto & kGovernors = GameCore::Definitions::GetGovernorDefinitions();
        const auto & governorPromotions = GameCore::Definitions::GetGovernorPromotionDefinitions();
        (void)governorPromotions;
        GameCore::GovernorTypes bestGovernor = static_cast<GameCore::GovernorTypes>(-1);
        GameCore::GovernorPromotionTypes bestPromotion = static_cast<GameCore::GovernorPromotionTypes>(-1);
        for (auto it = kGovernors.begin(); it != kGovernors.end(); ++it) {
            const auto & governorDefinition = *it;
            const GameCore::GovernorTypes governor =
                static_cast<GameCore::GovernorTypes>(governorDefinition->GetCollectionIndex());
            if (!playerGovernors.HasGovernor(governor)) {
                if (m_governorAnalyzers.get()[static_cast<int>(governor)].Value() > bestScore) {
                    bestScore = m_governorAnalyzers.get()[static_cast<int>(governor)].Value();
                    bestPromotion = static_cast<GameCore::GovernorPromotionTypes>(-1);
                    bestGovernor = governor;
                }
            } else {
                for (const auto * const & promotion : governorDefinition->GetPromotionCollection()) {
                    if (!promotion) continue;
                    if (m_governorPromotionAnalyzers.get()[
                            static_cast<int>(promotion->GetCollectionIndex())].Value() > bestScore) {
                        if (playerGovernors.GetGovernor(governor)) {
                            if (!playerGovernors.GetGovernor(governor)->HasPromotion(
                                    static_cast<GameCore::GovernorPromotionTypes>(
                                        promotion->GetCollectionIndex()))) {
                                if (playerGovernors.CanEarnPromotion(
                                        playerGovernors.GetGovernor(governor),
                                        static_cast<GameCore::GovernorPromotionTypes>(
                                            promotion->GetCollectionIndex()))) {
                                    if (m_governorPromotionAnalyzers.get()[
                                            static_cast<int>(promotion->GetCollectionIndex())].Value() >
                                        bestScore) {
                                        bestScore = m_governorPromotionAnalyzers.get()[
                                            static_cast<int>(promotion->GetCollectionIndex())].Value();
                                        bestPromotion = static_cast<GameCore::GovernorPromotionTypes>(
                                            promotion->GetCollectionIndex());
                                        bestGovernor = governor;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        if (bestGovernor != static_cast<GameCore::GovernorTypes>(-1)) {
            if (bestPromotion != static_cast<GameCore::GovernorPromotionTypes>(-1)) {
                GameCore::Player::Operations::Request promoteGovernorRequest;
                GameCore::Player::Operations::ParameterMap promoteGovernorData;
                promoteGovernorData.SetVariant(0xaf5e1625u, static_cast<int>(bestGovernor));
                promoteGovernorData.SetVariant(0x6d4bd4eau, static_cast<int>(bestPromotion));
                GameCore::Player::Operations::Manager::MakeRequest(
                    m_player->GetID(), GameCore::Player::Operations::Types::PROMOTE_GOVERNOR,
                    promoteGovernorData, &promoteGovernorRequest);
                if (GameCore::Player::Operations::Manager::CanStart(
                        m_player->GetID(), promoteGovernorRequest, false, nullptr)) {
                    GameCore::Messages::PlayerOperation promoteGovernor(
                        m_player->GetID(), promoteGovernorRequest);
                    promoteGovernor.Execute();
                }
            } else {
                GameCore::Player::Operations::Request appointGovernorRequest;
                GameCore::Player::Operations::ParameterMap appointGovernorData;
                appointGovernorData.SetVariant(0xaf5e1625u, static_cast<int>(bestGovernor));
                GameCore::Player::Operations::Manager::MakeRequest(
                    m_player->GetID(), GameCore::Player::Operations::Types::APPOINT_GOVERNOR,
                    appointGovernorData, &appointGovernorRequest);
                if (GameCore::Player::Operations::Manager::CanStart(
                        m_player->GetID(), appointGovernorRequest, false, nullptr)) {
                    GameCore::Messages::PlayerOperation appointGovernor(
                        m_player->GetID(), appointGovernorRequest);
                    appointGovernor.Execute();
                }
            }
        }
    }
    DoKnapsackAssignments();
}

// Linux XP2 RVA 0x21178e0
void Governors::DoKnapsackAssignments() {
    ::Types::Vector<GameCore::Player::CityID, ::Types::LinearAlloc::Default<1, 0>> cityIds;
    const auto & playerCities = m_player->GetCities();
    const uint numPlayerCities = playerCities.GetCount();
    const int numMinors = GameCore::Player::Manager::GetInstance().GetAliveMinorsCount();
    const uint numTotal = numPlayerCities + static_cast<uint>(numMinors) + 1;
    cityIds.assign(numTotal,
                   GameCore::Player::CityID(static_cast<GameCore::PlayerTypes>(-1), UINT32_MAX));

    int cityCount = 1;
    for (const auto & playerCity : playerCities) {
        cityIds[cityCount] = playerCity.GetComponentID();
        ++cityCount;
    }
    for (const auto & minorCiv : GameCore::Player::Manager::GetInstance().GetAliveMinors()) {
        auto * const capital = minorCiv->GetCities().GetCapitalCity();
        if (capital) cityIds[cityCount] = capital->GetComponentID();
        ++cityCount;
    }

    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> govsAssigned;
    govsAssigned.assign(cityIds.size(), -1);
    const auto & playerGovernors = GameCore::Player::Governors::Get(m_player->GetID());
    const auto setup = [&playerGovernors, &cityIds, &govsAssigned](
                           GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector & assignments) {
        for (const auto & governor : playerGovernors) {
            if (!governor.GetAssignedCity()) continue;
            const auto cityBegin = cityIds.begin();
            const auto found = std::find(
                cityIds.begin(), cityIds.end(), governor.GetAssignedCity()->GetComponentID());
            const int cityIndex = static_cast<int>(found - cityBegin);
            if (static_cast<int>(assignments.size()) > cityIndex) {
                assignments[static_cast<uint>(governor.GetType())] = cityIndex;
                govsAssigned[cityIndex] = static_cast<int>(governor.GetType());
            }
        }
    };
    const auto profit = [this, &playerGovernors, &cityIds](uint govIndex, uint cityIndex, uint) -> uint {
        if (!playerGovernors.HasGovernor(static_cast<GameCore::GovernorTypes>(govIndex)))
            return UINT32_MAX;
        return static_cast<uint>(m_governorAnalyzers.get()[static_cast<int>(govIndex)]
                                     .Value(cityIds[cityIndex]).AsInt());
    };
    const auto weight = [](uint, uint) -> uint { return 1; };
    const auto capacity = [](uint) -> uint { return 1; };
    const auto assign = [&govsAssigned](uint governorIndex, uint cityIndex, uint, int) -> int {
        const int displaced = govsAssigned[static_cast<uint>(cityIndex)];
        govsAssigned[static_cast<uint>(cityIndex)] = static_cast<int>(governorIndex);
        return displaced;
    };
    const auto singleKnapsack = [](
        GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector weights,
        GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector profits,
        uint cap) -> GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector {
        GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector selected;
        selected.assign(weights.size(), 0);
        if (cap == 0) return selected;
        const auto best = std::max_element(profits.begin(), profits.end());
        if (best != profits.end() && *best > 0)
            selected[static_cast<uint>(best - profits.begin())] = 1;
        return selected;
    };
    auto assignments = GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::generalized_assignment(
        GameCore::Definitions::GetGovernorDefinitions().GetCount(), cityIds.size(),
        setup, profit, weight, capacity, assign, singleKnapsack, 1);

    for (uint i = 0; i < assignments.size(); ++i) {
        GameCore::GovernorTypes gov = static_cast<GameCore::GovernorTypes>(i);
        if (assignments[i] >= 0) {
            GameCore::Player::CityID cityId = cityIds[assignments[i]];
            GameCore::Player::Operations::Request request;
            GameCore::Player::Operations::ParameterMap parameters;
            parameters.SetVariant(
                GameCore::Player::Operations::Parameters::PARAM_PLAYER_ONE,
                static_cast<int>(cityId.GetOwner()));
            parameters.SetVariant(
                GameCore::Player::Operations::Parameters::PARAM_GOVERNOR_TYPE,
                static_cast<int>(gov));
            parameters.SetVariant(
                GameCore::Player::Operations::Parameters::PARAM_CITY_DEST, cityId.GetID());
            GameCore::Player::Operations::Manager::MakeRequest(
                m_player->GetID(), GameCore::Player::Operations::Types::ASSIGN_GOVERNOR,
                parameters, &request);
            if (GameCore::Player::Operations::Manager::CanStart(
                    m_player->GetID(), request, false, nullptr)) {
                GameCore::Messages::PlayerOperation appointGovernor(m_player->GetID(), request);
                appointGovernor.Execute();
            }
        }
    }
}

// Linux XP2 RVA 0x3bffc5c
uint Governors::ms_uiComponentIndex = ~0u;

} // namespace GameCore::AI

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::AI {
Governors::~Governors() = default;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x21162e0
void GovernorAnalysis::Evaluate() {
    if (m_governor == GovernorTypes(-1)) return;
    const FixedPoint discount = m_player->GetGrandStrategicAI().GetPlayerDiscount();
    const auto& modifiers = Context::Globals::GetGame()->GetGlobalAi().GetGovernorModifierAnalyzers();
    const int numTargets = m_player->GetCities().GetCount() + Player::Manager::GetInstance().GetAliveMinorsCount() + 1;
    m_cityIds.assign(numTargets, Player::CityID(PlayerTypes(-1), static_cast<uint>(-1)));
    m_values.assign(numTargets, FixedPoint(0));

    const Player::Governors& governors = Player::Governors::Get(m_player->GetID());
    if (!governors.HasGovernor(m_governor) && !governors.CanEverAppointGovernor(m_governor)) return;

    const auto* definition = Definitions::GetGovernorDefinitions().At(static_cast<uint>(m_governor));
    int numMembers = 1;
    for (const auto& society : definition->GetSecretSocietyCollection()) {
        if (!society) continue;
        const int numPlayers = Game::SecretSocietyManager::Get().GetNumPlayersInSociety(
            static_cast<SecretSocietyTypes>(society->GetCollectionIndex()));
        if (numPlayers > Player::Manager::GetInstance().GetWasEverAliveMajorsCount()
                             / static_cast<int>(Definitions::GetSecretSocietyDefinitions().GetCount()) + 1)
            return;
        numMembers = numPlayers + 1;
    }

    m_cityIds[0] = Player::CityID();
    m_values[0] = ValueManager::Value(m_governor, discount, 0, 100, *m_player, nullptr,
                                      &modifiers[static_cast<int>(m_governor)]) / FixedPoint(numMembers);
    int index = 1;
    for (const City::Instance& city : m_player->GetCities()) {
        m_cityIds[index] = city.GetComponentID();
        m_values[index] = ValueManager::Value(m_governor, discount, 0, 100, *m_player, &city,
                                              &modifiers[static_cast<int>(m_governor)]);
        ++index;
    }

    if (definition->IsAssignCityState()) {
        for (const auto& minor : Player::Manager::GetInstance().GetAliveMinors()) {
            const City::Instance* capital = minor->GetCities().GetCapitalCity();
            if (capital && m_player->GetDiplomacy().HasMet(minor->GetID())) {
                m_cityIds[index] = capital->GetComponentID();
                m_values[index] = ValueManager::Value(m_governor, discount, 0, 100, *m_player, capital,
                                                      &modifiers[static_cast<int>(m_governor)]);
            }
            ++index;
        }
    }
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x21160e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::GovernorAnalysis & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2116940
void GovernorPromotionAnalysis::Initialize(
    GameCore::GovernorPromotionTypes promotion,
    const GameCore::Player::Instance* player) {
    m_player = player;
    m_promotion = promotion;
    m_forGovernors.clear();

    const auto& governorDefinitions = GameCore::Definitions::GetGovernorDefinitions();
    const auto& kPlayerGovernors = GameCore::Player::Governors::Get(player);
    for (auto* governor : governorDefinitions) {
        if (kPlayerGovernors.CanEverEarnPromotion(
                static_cast<GameCore::GovernorTypes>(governor->GetCollectionIndex()), promotion)) {
            m_forGovernors.push_back(
                static_cast<GameCore::GovernorTypes>(governor->GetCollectionIndex()));
        }
    }
}

// Linux XP2 RVA 0x21169f0
void GovernorPromotionAnalysis::Evaluate() {
    if (m_promotion == GovernorPromotionTypes(-1)) return;
    const FixedPoint discount = m_player->GetGrandStrategicAI().GetPlayerDiscount();
    const auto& modifiers = Context::Globals::GetGame()->GetGlobalAi().GetGovernorPromotionModifierAnalyzers();
    m_value = std::max(ValueManager::Value(m_promotion, discount, 0, 100, *m_player,
                                           &modifiers[static_cast<int>(m_promotion)]), FixedPoint(10));
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x21161c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::GovernorPromotionAnalysis & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2116b10
void GovernorAnalyzer::Execute(const uint32 nThreadID) {
    if (m_analyses && m_canUseGovernors) {
        for (auto& analysis : m_analyses->edit()) analysis.Evaluate();
        for (auto& promotion : m_promotionAnalyses->edit()) promotion.Evaluate();
    }
    m_isUpdated = true;
}

// Linux XP2 RVA 0x2116130
AutoVariableString GovernorAnalysis::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("Gov Analysis governorType=%d,", m_governor);
    text += " m_cityIDs=";
    text << m_cityIds;
    text += ", m_values=";
    text << m_values;
    return text;
}

// Linux XP2 RVA 0x2116210
AutoVariableString GovernorPromotionAnalysis::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("Gov Promotion Analysis %d value %d", m_promotion, m_value.AsInt());
    return text;
}

// Linux XP2 RVA 0x21162c0
void GovernorAnalysis::Initialize(GameCore::GovernorTypes governor, const GameCore::Player::Instance * player) {
    m_player = player;
    m_governor = governor;
    m_cityIds.clear();
    m_values.clear();
}

// Linux XP2 RVA 0x2116ad0
GovernorAnalyzer::GovernorAnalyzer()
    : m_analyses(nullptr), m_canUseGovernors(true), m_isUpdated(false) {}

// Linux XP2 RVA 0x2116b00
void GovernorAnalyzer::Initialize(
    GameCore::IndexList<GameCore::AI::GovernorAnalysis,
        GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>,
        &GameCore::Definitions::GetGovernorDefinitions, void>& analyzers,
    GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis,
        GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>,
        &GameCore::Definitions::GetGovernorPromotionDefinitions, void>& promotionAnalyzers,
    bool canUseGovs) {
    m_analyses = &analyzers;
    m_promotionAnalyses = &promotionAnalyzers;
    m_canUseGovernors = canUseGovs;
}

// Linux XP2 RVA 0x2118030
bool GovernorPromotionAnalysis::HasGovernor(GameCore::GovernorTypes eGovernor) const {
    auto begin = m_forGovernors.begin();
    const auto end = m_forGovernors.end();
    if (begin == end) return false;
    do {
        if (*begin == eGovernor) return true;
        ++begin;
    } while (begin != end);
    return false;
}

} // namespace GameCore::AI

namespace GameCore::AI {

GameCore::FixedPoint GovernorAnalysis::Value() const {
    const auto bestValue = std::max_element(m_values.begin(), m_values.end());
    return bestValue ? *bestValue : FixedPoint{-1};
}

GameCore::FixedPoint GovernorAnalysis::Value(GameCore::Player::CityID cityId) const {
    if (m_cityIds.size() != m_values.size()) return FixedPoint{-1};
    for (std::size_t i = 0; i < m_cityIds.size(); ++i) {
        if (m_cityIds[i] == cityId) return m_values[i];
    }
    return FixedPoint{-1};
}

const GameCore::AI::Governors & Governors::Get(const GameCore::Player::IInstance * player) {
    return static_cast<const Governors &>(*player->GetAIComponentByIndex(ms_uiComponentIndex));
}

GameCore::AI::Governors & Governors::Edit(GameCore::PlayerTypes player) {
    auto & instance = GameCore::Player::Manager::GetInstance().GetPlayer(player);
    return static_cast<Governors &>(*instance.EditAIComponentByIndex(ms_uiComponentIndex));
}

} // namespace GameCore::AI
