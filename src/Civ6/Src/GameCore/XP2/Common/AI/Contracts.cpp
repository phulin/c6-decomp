#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include <algorithm>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Contracts.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Reconstruction/src/GameCore/InvalidID.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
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
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Types/Types_BitField.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/ItemCreator.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PendingDeal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerDeals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerWorkingDeals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/WorkingDeal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.parts/PendingAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/CircumCircleFuncPtr.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x2009890
UnitRequestContract::UnitRequestContract()
    : m_desiredUnit("m_desiredUnit", m_syncArchive, static_cast<GameCore::UnitTypes>(-1), false),
      m_desiredBuilding("m_desiredBuilding", m_syncArchive, static_cast<GameCore::BuildingTypes>(-1), false),
      m_desiredDistrict("m_desiredDistrict", m_syncArchive, static_cast<GameCore::DistrictTypes>(-1), false),
      m_desiredLocation("m_desiredLocation", m_syncArchive, GameCore::PlotCoord{}, false),
      m_requiredCity("m_requiredCity", m_syncArchive, GameCore::INVALID_ID, false),
      m_keepControl("m_keepControl", m_syncArchive, false, false) {}

// Linux XP2 RVA 0x2009b70
UnitRequestContract::~UnitRequestContract() {
    if (GetPlayer() != GameCore::PlayerTypes::NO_PLAYER) {
        auto& player = Context::Globals::GetPlayer(GetPlayer());
        player.GetSignals().OnBuildingCreatedInCity.Unsubscribe(m_buildingCreatedHandle);
        player.GetSignals().OnDistrictCreatedInCity.Unsubscribe(m_districtCreatedHandle);
        player.GetSignals().OnUnitCreatedInCity.Unsubscribe(m_unitCreatedHandle);
    }
}

// Linux XP2 RVA 0x2009d10
void UnitRequestContract::InitializePostLoad() {
    if (m_requiredCity != GameCore::INVALID_ID &&
        GetProgress() == ContractProgress::CP_IN_PROGRESS) {
        auto& player = Context::Globals::GetPlayer(GetPlayer());
        if (m_desiredBuilding != static_cast<GameCore::BuildingTypes>(-1) && !m_buildingCreatedHandle.get()) {
            m_buildingCreatedHandle = player.GetSignals().OnBuildingCreatedInCity.Subscribe(
                GameCore::Message::Slot(this, &UnitRequestContract::BuildingCreated));
        }
        if (m_desiredUnit != static_cast<GameCore::UnitTypes>(-1) && !m_unitCreatedHandle.get()) {
            m_unitCreatedHandle = player.GetSignals().OnUnitCreatedInCity.Subscribe(
                GameCore::Message::Slot(this, &UnitRequestContract::UnitCreated));
        }
        if (m_desiredDistrict != static_cast<GameCore::DistrictTypes>(-1) && !m_districtCreatedHandle.get()) {
            m_districtCreatedHandle = player.GetSignals().OnDistrictCreatedInCity.Subscribe(
                GameCore::Message::Slot(this, &UnitRequestContract::DistrictCreated));
        }
    }
    Contract::InitializePostLoad();
}

// Linux XP2 RVA 0x2009f70
void UnitRequestContract::BuildingCreated(GameCore::BuildingTypes building, unsigned cityId) {
    if (building == m_desiredBuilding.get() && m_requiredCity == cityId) CompleteContract();
}

// Linux XP2 RVA 0x200a0a0
void UnitRequestContract::DistrictCreated(GameCore::DistrictTypes district, unsigned cityId) {
    if (district == m_desiredDistrict.get() && m_requiredCity == cityId) CompleteContract();
}

// Linux XP2 RVA 0x200a210
GameCore::AI::Control::Handle UnitRequestContract::Initialize(
    GameCore::BuildingTypes building, GameCore::PlotCoord location, GameCore::PlayerTypes player,
    unsigned owner, GameCore::AI::Control::ControlPriority priority, int presentValue,
    unsigned requiredCity) {
    m_desiredUnit = static_cast<GameCore::UnitTypes>(-1);
    m_desiredBuilding = building;
    m_desiredDistrict = static_cast<GameCore::DistrictTypes>(-1);
    m_desiredLocation = location;
    m_requiredCity = requiredCity;
    SetPresentValue(FixedPointT<8>(presentValue));
    return InitializeBase(player, owner, static_cast<int>(priority));
}

// Linux XP2 RVA 0x200a2e0
GameCore::AI::Control::Handle UnitRequestContract::Initialize(
    GameCore::DistrictTypes district, GameCore::PlotCoord location, GameCore::PlayerTypes player,
    unsigned owner, GameCore::AI::Control::ControlPriority priority, int presentValue,
    unsigned requiredCity) {
    m_desiredUnit = static_cast<GameCore::UnitTypes>(-1);
    m_desiredBuilding = static_cast<GameCore::BuildingTypes>(-1);
    m_desiredDistrict = district;
    m_desiredLocation = location;
    m_requiredCity = requiredCity;
    SetPresentValue(FixedPointT<8>(presentValue));
    return InitializeBase(player, owner, static_cast<int>(priority));
}

// Linux XP2 RVA 0x2009fb0
void UnitRequestContract::UnitCreated(GameCore::Unit::Instance* unit, unsigned cityId) {
    if (unit->GetType() != m_desiredUnit.get()) return;
    if (!(m_requiredCity == GameCore::INVALID_ID || m_requiredCity == cityId)) return;
    if (GetProgress() != ContractProgress::CP_IN_PROGRESS &&
        GetProgress() != ContractProgress::CP_ACCEPTED) return;
    CompleteContract();
    auto& player = Context::Globals::GetPlayer(GetPlayer());
    auto& manager = player.GetAiControlManager();
    auto* control = manager.Find(GetOwner());
    if (control && m_keepControl.get() && GetOwner() == control->GetID())
        unit->SetAiController(GetOwner());
}

// Linux XP2 RVA 0x200a0e0
GameCore::AI::Control::Handle UnitRequestContract::Initialize(
    GameCore::UnitTypes unit, GameCore::PlayerTypes player, unsigned owner,
    GameCore::AI::Control::ControlPriority priority, int presentValue, unsigned requiredCity,
    bool keepControl) {
    m_desiredUnit = unit;
    m_desiredBuilding = static_cast<GameCore::BuildingTypes>(-1);
    m_desiredDistrict = static_cast<GameCore::DistrictTypes>(-1);
    m_requiredCity = requiredCity;
    m_keepControl = keepControl;
    SetPresentValue(FixedPointT<8>(presentValue));
    const auto& playerInstance = Context::Globals::GetPlayer(player);
    int revisedPriority = static_cast<int>(static_cast<unsigned>(priority) +
        playerInstance.GetGrandStrategicAI().GetUnitPriorityBoost(unit));
    if (!playerInstance.GetMilitaryAI().CanConstructUnits())
        m_desiredUnit = static_cast<GameCore::UnitTypes>(-1);
    return InitializeBase(player, owner, revisedPriority);
}

// Linux XP2 RVA 0x200b7f0
bool UnitRequestContract::Update(const GameCore::AI::Economic &) { return true; }

// Linux XP2 RVA 0x200bd40
bool UnitRequestContract::Update(const GameCore::AI::Religious &) { return true; }

// Linux XP2 RVA 0x200b800
bool UnitRequestContract::Validate(const GameCore::AI::Economic & controller) const {
    if (m_desiredDistrict != static_cast<DistrictTypes>(-1)) return false;
    if (m_desiredUnit != static_cast<UnitTypes>(-1)) {
        const auto* unit = Definitions::GetUnitDefinitions().At(unsigned(m_desiredUnit.get()));
        return unit->GetPurchaseYieldHash() == 0xb761634a;
    }
    if (m_desiredBuilding != static_cast<BuildingTypes>(-1)) {
        if (Definitions::GetBuildingDefinitions().At(unsigned(m_desiredBuilding.get()))->IsRequiresPlacement()) return false;
        return Definitions::GetBuildingDefinitions().At(unsigned(m_desiredBuilding.get()))->GetPurchaseYieldHash() ==
               0xb761634a;
    }
    return false;
}

// Linux XP2 RVA 0x200bd50
bool UnitRequestContract::Validate(const GameCore::AI::Religious& controller) const {
    if (m_desiredUnit != static_cast<GameCore::UnitTypes>(-1)) {
        const auto* unit = Definitions::GetUnitDefinitions().At(unsigned(m_desiredUnit.get()));
        if (unit->GetPurchaseYieldHash() == 0x7f0f8e76) return true;
        if (unit->GetBuildCharges() > 0) return false;
        if (unit->IsMakeTradeRoute()) return false;
        const auto& owner = Player::Manager::GetInstance().GetPlayer(controller.GetOwner());
        for (const auto& city : owner.GetCities()) {
            if (city.GetGold().IsUnitFaithPurchaseEnabled(m_desiredUnit.get())) return true;
        }
        return false;
    }
    if (m_desiredBuilding != static_cast<GameCore::BuildingTypes>(-1)) {
        const auto* building =
            Definitions::GetBuildingDefinitions().At(unsigned(m_desiredBuilding.get()));
        if (building->GetPurchaseYieldHash() == 0x7f0f8e76) return true;
        const auto& owner = Player::Manager::GetInstance().GetPlayer(controller.GetOwner());
        for (const auto& city : owner.GetCities()) {
            if (city.GetGold().IsBuildingFaithPurchaseEnabled(m_desiredBuilding.get())) return true;
        }
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x200aa00
bool UnitRequestContract::Update(const GameCore::AI::CityBuild& controller) {
    if (m_desiredBuilding != static_cast<GameCore::BuildingTypes>(-1)) {
        SetPresentValue(std::max(GetPresentValue(), controller.PresentValueOf(
            m_desiredBuilding.get(),
            Context::Globals::GetMap()->GetPlot(m_desiredLocation.get()))));
        SetEstimate(controller.GetCity()->GetBuildQueue().GetTurnsLeft(
            m_desiredBuilding.get(), FixedPointT<8>(0), static_cast<GameCore::FeatureTypes>(-1),
            static_cast<GameCore::ResourceTypes>(-1)));
    } else if (m_desiredUnit != static_cast<GameCore::UnitTypes>(-1)) {
        SetPresentValue(std::max(GetPresentValue(), controller.PresentValueOf(
            m_desiredUnit.get())));
        SetEstimate(controller.GetCity()->GetBuildQueue().GetTurnsLeft(
            m_desiredUnit.get(), static_cast<GameCore::MilitaryFormationTypes>(0), FixedPointT<8>(0)));
    } else if (m_desiredDistrict != static_cast<GameCore::DistrictTypes>(-1)) {
        SetPresentValue(std::max(GetPresentValue(), controller.PresentValueOf(
            m_desiredDistrict.get(),
            Context::Globals::GetMap()->GetPlot(m_desiredLocation.get()))));
        SetEstimate(controller.GetCity()->GetBuildQueue().GetTurnsLeft(
            m_desiredDistrict.get(), static_cast<GameCore::FeatureTypes>(-1), static_cast<GameCore::ResourceTypes>(-1),
            FixedPointT<8>(0), nullptr));
    }
    if ((m_desiredBuilding != static_cast<GameCore::BuildingTypes>(-1) &&
         m_desiredBuilding != controller.GetCity()->GetBuildQueue().GetCurrentProductionBuilding()) ||
        (m_desiredUnit != static_cast<GameCore::UnitTypes>(-1) &&
         m_desiredUnit != controller.GetCity()->GetBuildQueue().GetCurrentProductionUnit()))
        return false;
    return true;
}

// Linux XP2 RVA 0x200a3b0
bool UnitRequestContract::Execute(GameCore::AI::CityBuild& controller) {
    SetStatus(ContractProgress::CP_IN_PROGRESS);
    const auto reserved = controller.GetReservedPlot(GetOwner(), 0);
    const bool started =
        (m_desiredUnit != static_cast<GameCore::UnitTypes>(-1) &&
         controller.BuildUnit(m_desiredUnit.get(), GetPresentValue())) ||
        (m_desiredBuilding != static_cast<GameCore::BuildingTypes>(-1) &&
         controller.BuildBuilding(m_desiredBuilding.get(), GetPresentValue(), m_desiredLocation.get())) ||
        (m_desiredDistrict != static_cast<GameCore::DistrictTypes>(-1) &&
         controller.BuildDistrict(m_desiredDistrict.get(), GetPresentValue(), reserved));
    if (!started) {
        SetStatus(ContractProgress::CP_FAILED);
        return false;
    }
    m_requiredCity = controller.GetCity()->GetID();
    auto* log = Context::Globals::GetLogging()->GetLogFile(0xcbf885ac);
    if (log) {
        auto& cityOwner = Context::Globals::GetPlayer(controller.GetCity()->GetOwner());
        auto* control = cityOwner.GetAiControlManager().Find(GetOwner());
        if (m_desiredUnit != static_cast<GameCore::UnitTypes>(-1)) {
            auto& signals = cityOwner.GetSignals();
            m_unitCreatedHandle = signals.OnUnitCreatedInCity.Subscribe(
                GameCore::Message::Slot(this, &UnitRequestContract::UnitCreated));
            log->Message("%d, %d, %s, , , %s, %s, CONTRACT %d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), controller.GetCity()->GetOwner(),
                         controller.GetCity()->GetName(),
                         Definitions::GetUnitDefinitions().At(unsigned(m_desiredUnit.get()))->GetUnitType(),
                         control ? control->GetCallbacks().GetName().c_str() : "Unknown", GetId());
        } else if (m_desiredBuilding != static_cast<GameCore::BuildingTypes>(-1)) {
            auto& signals = cityOwner.GetSignals();
            m_buildingCreatedHandle = signals.OnBuildingCreatedInCity.Subscribe(
                GameCore::Message::Slot(this, &UnitRequestContract::BuildingCreated));
            log->Message("%d, %d, %s, , , %s, %s, CONTRACT %d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), controller.GetCity()->GetOwner(),
                         controller.GetCity()->GetName(),
                         Definitions::GetBuildingDefinitions().At(unsigned(m_desiredBuilding.get()))->GetBuildingType(),
                         control ? control->GetCallbacks().GetName().c_str() : "Unknown", GetId());
        } else if (m_desiredDistrict != static_cast<GameCore::DistrictTypes>(-1)) {
            auto& signals = cityOwner.GetSignals();
            m_districtCreatedHandle = signals.OnDistrictCreatedInCity.Subscribe(
                GameCore::Message::Slot(this, &UnitRequestContract::DistrictCreated));
            log->Message("%d, %d, %s, , , %s, %s, CONTRACT %d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), controller.GetCity()->GetOwner(),
                         controller.GetCity()->GetName(),
                         Definitions::GetDistrictDefinitions().At(unsigned(m_desiredDistrict.get()))->GetDistrictType(),
                         control ? control->GetCallbacks().GetName().c_str() : "Unknown", GetId());
        }
        return true;
    }
    return true;
}

// Linux XP2 RVA 0x200b480
bool UnitRequestContract::Execute(GameCore::AI::Economic& controller) {
    if (m_desiredUnit != static_cast<GameCore::UnitTypes>(-1)) {
        GameCore::City::Instance* city = nullptr;
        if (m_requiredCity != GameCore::INVALID_ID) {
            auto& player = Context::Globals::GetPlayer(controller.GetOwner());
            city = player.GetCities().Find(m_requiredCity.get());
        }
        if (!controller.TryPurchaseUnit(city, m_desiredUnit.get(), static_cast<GameCore::MilitaryFormationTypes>(0)))
            return false;
        SetStatus(ContractProgress::CP_COMPLETED);
        auto* log = Context::Globals::GetLogging()->GetLogFile(0xcbf885ac);
        if (!log) return true;
        const auto& contractOwner = Context::Globals::GetPlayer(controller.GetOwner());
        const auto* controlInstance = contractOwner.GetAiControlManager().Find(GetOwner());
        if (m_desiredUnit != static_cast<GameCore::UnitTypes>(-1)) {
            log->Message("%d, %d, PURCHASE, , , %s, %s, CONTRACT %d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), controller.GetOwner(),
                         Definitions::GetUnitDefinitions().At(unsigned(m_desiredUnit.get()))->GetUnitType(),
                         controlInstance ? controlInstance->GetCallbacks().GetName().c_str() : "Unknown",
                         GetId());
        }
        return true;
    }
    if (m_desiredBuilding != static_cast<GameCore::BuildingTypes>(-1)) {
        GameCore::City::Instance* city = nullptr;
        if (m_requiredCity != GameCore::INVALID_ID) {
            auto& player = Context::Globals::GetPlayer(controller.GetOwner());
            city = player.GetCities().Find(m_requiredCity.get());
        }
        if (!controller.TryPurchaseBuilding(city, m_desiredBuilding.get())) return false;
        SetStatus(ContractProgress::CP_COMPLETED);
        auto* log = Context::Globals::GetLogging()->GetLogFile(0xcbf885ac);
        if (!log) return true;
        const auto& contractOwner = Context::Globals::GetPlayer(controller.GetOwner());
        const auto* controlInstance = contractOwner.GetAiControlManager().Find(GetOwner());
        if (m_desiredBuilding != static_cast<GameCore::BuildingTypes>(-1)) {
            log->Message("%d, %d, PURCHASE, , , %s, %s, CONTRACT %d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), controller.GetOwner(),
                         Definitions::GetBuildingDefinitions().At(unsigned(m_desiredBuilding.get()))->GetBuildingType(),
                         controlInstance ? controlInstance->GetCallbacks().GetName().c_str() : "Unknown",
                         GetId());
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x200b8d0
bool UnitRequestContract::Execute(GameCore::AI::Religious& controller) {
    if (m_desiredUnit != static_cast<GameCore::UnitTypes>(-1)) {
        GameCore::City::Instance* city = nullptr;
        auto& player = Context::Globals::GetPlayer(controller.GetOwner());
        if (m_requiredCity != GameCore::INVALID_ID)
            city = player.GetCities().Find(m_requiredCity.get());

        GameCore::Message::Handle unitCreatedHandle;
        unitCreatedHandle = player.GetSignals().OnUnitCreated.Subscribe(
            [this](GameCore::Unit::Instance* unit) { UnitCreated(unit, GameCore::INVALID_ID); });
        if (controller.TryPurchaseUnit(city, m_desiredUnit.get(), static_cast<GameCore::MilitaryFormationTypes>(0))) {
            SetStatus(ContractProgress::CP_COMPLETED);
            player.GetSignals().OnUnitCreated.Unsubscribe(unitCreatedHandle);
            auto* log = Context::Globals::GetLogging()->GetLogFile(0xcbf885ac);
            if (log) {
                const auto& contractOwner = Context::Globals::GetPlayer(controller.GetOwner());
                const auto* controlInstance = contractOwner.GetAiControlManager().Find(GetOwner());
                if (m_desiredUnit != static_cast<GameCore::UnitTypes>(-1)) {
                    log->Message("%d, %d, FAITH PURCHASE, , , %s, %s, CONTRACT %d",
                                 Context::Globals::GetGame()->GetCurrentGameTurn(), controller.GetOwner(),
                                 Definitions::GetUnitDefinitions().At(unsigned(m_desiredUnit.get()))->GetUnitType(),
                                 controlInstance ? controlInstance->GetCallbacks().GetName().c_str() : "Unknown",
                                 GetId());
                }
            }
            return true;
        }
        player.GetSignals().OnUnitCreated.Unsubscribe(unitCreatedHandle);
    } else if (m_desiredBuilding != static_cast<GameCore::BuildingTypes>(-1)) {
        GameCore::City::Instance* city = nullptr;
        if (m_requiredCity != GameCore::INVALID_ID)
            city = Context::Globals::GetPlayer(controller.GetOwner()).GetCities().Find(m_requiredCity.get());
        if (controller.TryPurchaseBuilding(city, m_desiredBuilding.get())) {
            SetStatus(ContractProgress::CP_COMPLETED);
            auto* log = Context::Globals::GetLogging()->GetLogFile(0xcbf885ac);
            if (log) {
                const auto& contractOwner = Context::Globals::GetPlayer(controller.GetOwner());
                const auto* controlInstance = contractOwner.GetAiControlManager().Find(GetOwner());
                if (m_desiredUnit != static_cast<GameCore::UnitTypes>(-1)) {
                    log->Message("%d, %d, FAITH PURCHASE, , , %s, %s, CONTRACT %d",
                                 Context::Globals::GetGame()->GetCurrentGameTurn(), controller.GetOwner(),
                                 Definitions::GetBuildingDefinitions().At(unsigned(m_desiredBuilding.get()))->GetBuildingType(),
                                 controlInstance ? controlInstance->GetCallbacks().GetName().c_str() : "Unknown",
                                 GetId());
                }
            }
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x200ad20
bool UnitRequestContract::Validate(const GameCore::AI::CityBuild& controller) const {
    if (m_requiredCity != GameCore::INVALID_ID) {
        const auto cityId = controller.GetCity()->GetID();
        if (cityId != m_requiredCity.get()) return false;
    }
    if (m_desiredBuilding != static_cast<GameCore::BuildingTypes>(-1)) {
        if (controller.DefensiveBuildsOnly()) {
            if (!Definitions::GetBuildingDefinitions().At(unsigned(m_desiredBuilding.get()))->GetDefenseModifier() &&
                !Definitions::GetBuildingDefinitions().At(unsigned(m_desiredBuilding.get()))->GetOuterDefenseStrength())
                return false;
        }
        if (GetProgress() == ContractProgress::CP_IN_PROGRESS) {
            if (controller.GetCity()->GetBuildQueue().GetCurrentProductionBuilding() != m_desiredBuilding.get())
                return false;
        }
        if (GetTimeLimit() > 0) {
            if (controller.GetCity()->GetBuildQueue().GetTurnsLeft(
                    m_desiredBuilding.get(), FixedPointT<8>(0), static_cast<GameCore::FeatureTypes>(-1),
                    static_cast<GameCore::ResourceTypes>(-1)) > GetTimeLimit()) return false;
        }
        GameCore::Requirements::Results results;
        controller.GetCity()->GetBuildQueue().CanConstruct(
            m_desiredBuilding.get(), results, false, false, false, false, false);
        if (GetProgress() == ContractProgress::CP_COMPLETED) return true;
        if (results.FullFailure) return false;
        return !Definitions::GetBuildingDefinitions().At(unsigned(m_desiredBuilding.get()))->IsMustPurchase();
    }
    if (m_desiredDistrict != static_cast<GameCore::DistrictTypes>(-1)) {
        if (controller.DefensiveBuildsOnly()) {
            if (!Definitions::GetDistrictDefinitions().At(unsigned(m_desiredDistrict.get()))->GetHitPoints().IsValid() ||
                Definitions::GetDistrictDefinitions().At(unsigned(m_desiredDistrict.get()))->GetHitPoints().Get() == 0)
                return false;
        }
        if (GetProgress() == ContractProgress::CP_IN_PROGRESS) {
            if (controller.GetCity()->GetBuildQueue().GetCurrentProductionDistrict() != m_desiredDistrict.get())
                return false;
        }
        if (GetTimeLimit() > 0) {
            if (controller.GetCity()->GetBuildQueue().GetTurnsLeft(
                    m_desiredDistrict.get(), static_cast<GameCore::FeatureTypes>(-1), static_cast<GameCore::ResourceTypes>(-1),
                    FixedPointT<8>(0), nullptr) > GetTimeLimit()) return false;
        }
        GameCore::Requirements::Results results;
        controller.GetCity()->GetBuildQueue().CanZone(
            m_desiredDistrict.get(), m_desiredLocation.get(), results, false, false, false);
        if (GetProgress() == ContractProgress::CP_COMPLETED) return true;
        return !results.FullFailure && results.NeededPopulation == 0;
    }
    if (m_desiredUnit != static_cast<GameCore::UnitTypes>(-1)) {
        if (GetProgress() == ContractProgress::CP_SUBMITTED) {
            if (Definitions::GetUnitDefinitions().At(unsigned(m_desiredUnit.get()))->GetCombat() == 0 &&
                controller.GetCity()->GetBuildQueue().GetCurrentProductionUnit() == m_desiredUnit.get()) return false;
        }
        if (controller.DefensiveBuildsOnly()) {
            if (Definitions::GetUnitDefinitions().At(unsigned(m_desiredUnit.get()))->GetCombat() == 0) return false;
            if (Definitions::GetUnitDefinitions().At(unsigned(m_desiredUnit.get()))->GetBombard() > 0) return false;
            if (Context::Globals::GetTags()->HasTag(
                    Definitions::GetUnitDefinitions().At(unsigned(m_desiredUnit.get()))->GetTypeHash(),
                    "CLASS_RECON")) return false;
        }
        if (Definition::Utility::NameToDomainType(
                Definitions::GetUnitDefinitions().At(unsigned(m_desiredUnit.get()))->GetDomainHash()) ==
            static_cast<GameCore::DomainTypes>(0)) {
            const GameCore::PlotCoord location = controller.GetCity()->GetLocation();
            bool hasWaterAccess = false;
            auto checkWater = [&hasWaterAccess](const GameCore::Map::Plot::Instance* plot) {
                if (plot->IsWater() && !plot->IsLake()) hasWaterAccess = true;
            };
            Context::Globals::GetMap()->IterateNeighbors(location, 1, checkWater);
            if (!hasWaterAccess) {
                const auto& districtDefinitions = Definitions::GetDistrictDefinitions();
                auto& owner = Player::Manager::GetInstance().GetPlayer(controller.GetCity()->GetOwner());
                const auto& ownerDistricts = owner.GetDistricts();
                for (const auto& districtId : controller.GetCity()->GetDistricts()) {
                    auto* district = ownerDistricts.Find(districtId);
                    if (!district || !district->IsComplete()) continue;
                    if (Definition::Utility::NameToDomainType(
                            districtDefinitions.At(unsigned(district->GetType()))->GetMilitaryDomainHash()) !=
                        static_cast<GameCore::DomainTypes>(0)) continue;
                    const auto* plot = Context::Globals::GetMap()->GetPlot(district->GetLocation());
                    if (plot->IsWater() && !plot->IsLake()) hasWaterAccess = true;
                }
            }
            if (!hasWaterAccess) return false;
        }
        if (GetProgress() == ContractProgress::CP_IN_PROGRESS &&
            controller.GetCity()->GetBuildQueue().GetCurrentProductionUnit() != m_desiredUnit.get()) return false;
        if (GetTimeLimit() > 0 &&
            controller.GetCity()->GetBuildQueue().GetTurnsLeft(
                m_desiredUnit.get(), static_cast<GameCore::MilitaryFormationTypes>(0), FixedPointT<8>(0)) > GetTimeLimit()) return false;
        if (GetProgress() == ContractProgress::CP_COMPLETED) return true;
        if (Definitions::GetUnitDefinitions().At(unsigned(m_desiredUnit.get()))->IsMustPurchase()) return false;
        return controller.GetCity()->GetBuildQueue().CanTrain(
            m_desiredUnit.get(), false, nullptr, static_cast<GameCore::MilitaryFormationTypes>(0), false, false);
    }
    return false;
}

// Linux XP2 RVA 0x200c1a0
void UnitRequestContract::Read(Serialization::IStream& stream) {
    Contract::Read(stream);
    unsigned version;
    stream >> version;
    m_desiredUnit = UnitTypes(Serialization::ReadHashToIndex(stream, Definitions::GetUnitDefinitions()));
    m_desiredBuilding = BuildingTypes(Serialization::ReadHashToIndex(stream, Definitions::GetBuildingDefinitions()));
    m_desiredDistrict = DistrictTypes(Serialization::ReadHashToIndex(stream, Definitions::GetDistrictDefinitions()));
    stream >> m_desiredLocation;
    stream >> m_requiredCity;
    stream >> m_keepControl;
}

// Linux XP2 RVA 0x200c260
void UnitRequestContract::Write(Serialization::OStream& stream) const {
    Contract::Write(stream);
    stream << 1u;
    Serialization::WriteIndexToHash(stream, static_cast<unsigned>(m_desiredUnit.get()), Definitions::GetUnitDefinitions());
    Serialization::WriteIndexToHash(stream, static_cast<unsigned>(m_desiredBuilding.get()), Definitions::GetBuildingDefinitions());
    Serialization::WriteIndexToHash(stream, static_cast<unsigned>(m_desiredDistrict.get()), Definitions::GetDistrictDefinitions());
    stream << m_desiredLocation;
    stream << m_requiredCity;
    stream << m_keepControl;
}

// Linux XP2 RVA 0x200bf70
void UnitRequestContract::LogContract(Interfaces::ILogFile1* log, const CityBuild& controller) const {
    if (!log) return;
    const auto* city = controller.GetCity();
    if (!city) return;
    const auto* player = Player::Manager::GetInstance().GetValidPlayer(city->GetOwner());
    if (!player) return;
    const auto* owner = player->GetAiControlManager().Find(GetOwner());
    if (!owner) return;
    log->Message("%d, %d, %s, , CONTRACT %d, %s, %s, %s, %s, VALUE %3.1f, %s",
                 Context::Globals::GetGame()->GetCurrentGameTurn(), city->GetOwner(), city->GetName(), GetId(),
                 GetStatusString(GetProgress()),
                 m_desiredUnit != UnitTypes::NO_UNIT ? Definitions::GetUnitDefinitions().At(uint(m_desiredUnit.get()))->GetUnitType() : "NO_UNIT",
                 m_desiredBuilding != BuildingTypes::NO_BUILDING ? Definitions::GetBuildingDefinitions().At(uint(m_desiredBuilding.get()))->GetBuildingType() : "NO_BUILDING",
                 m_desiredDistrict != DistrictTypes::NO_DISTRICT ? Definitions::GetDistrictDefinitions().At(uint(m_desiredDistrict.get()))->GetDistrictType() : "NO_DISTRICT",
                 GetPresentValue().AsFloat(), owner->GetCallbacks().GetName().c_str());
}

} // namespace GameCore::AI::Control

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x200c310
TechResearchContract::TechResearchContract()
    : m_goalTech("m_goalTech", m_syncArchive, static_cast<TechTypes>(-1), false),
      m_nextTech("m_nextTech", m_syncArchive, static_cast<TechTypes>(-1), false),
      m_bestController("m_bestController", m_syncArchive, GameCore::INVALID_ID, false) {}

// Linux XP2 RVA 0x200c460
GameCore::AI::Control::Handle TechResearchContract::Initialize(GameCore::TechTypes goalTech, int priority, int presentValue, GameCore::PlayerTypes owner) {
    m_goalTech = goalTech;
    SetPresentValue(FixedPoint{presentValue});
    return InitializeBase(owner, UINT32_MAX, priority);
}

// Linux XP2 RVA 0x200c4e0
bool TechResearchContract::Execute(Research& controller) {
    const TechTypes goalTech = m_goalTech.get();
    controller.IncreasePriority(goalTech, GetPresentValue());
    return true;
}

// Linux XP2 RVA 0x200c520
bool TechResearchContract::Update(const Research& controller) {
    const auto& player = Context::Globals::GetPlayer(GetPlayer());
    const auto& playerTechs = player.GetTechs();
    const auto& gameTechs = Game::Techs::Get();
    (void)Definitions::GetTechnologyDefinitions();

    if (m_goalTech == static_cast<TechTypes>(-1)) {
        CancelContract();
        return false;
    }

    if (GetProgress() == ContractProgress::CP_IN_PROGRESS &&
        controller.GetCurrentResearch() != m_nextTech.get()) {
        CancelContract();
        return false;
    }

    if (playerTechs.HasTech(m_goalTech.get())) {
        SetStatus(ContractProgress::CP_COMPLETED);
    } else if (playerTechs.GetResearchingTech() == m_goalTech.get()) {
        m_nextTech = m_goalTech.get();
        SetStatus(ContractProgress::CP_IN_PROGRESS);
    } else if (playerTechs.CanResearch(m_goalTech.get())) {
        m_nextTech = m_goalTech.get();
    } else if (m_nextTech == static_cast<TechTypes>(-1) || !playerTechs.CanResearch(m_nextTech.get())) {
        ::Types::Vector<TechTypes, ::Types::LinearAlloc::Default<1, 0>> neededTechs;
        neededTechs.push_back(m_goalTech.get());

        while (neededTechs.size() != 0) {
            TechTypes tech = neededTechs.back();
            neededTechs.pop_back();

            const auto& prerequisites = gameTechs.GetTechPrerequisites(tech);
            bool canResearchTech = true;
            for (const auto prereq : prerequisites) {
                if (!playerTechs.HasTech(prereq)) {
                    neededTechs.push_back(prereq);
                    canResearchTech = false;
                }
            }

            if (canResearchTech) {
                m_nextTech = tech;
                break;
            }
        }
    } else {
        return true;
    }

    return true;
}

// Linux XP2 RVA 0x200c740
bool TechResearchContract::Validate(const Research& controller) const {
    return m_goalTech != static_cast<TechTypes>(-1) && !controller.HasTech(m_goalTech.get()) &&
           GetProgress() != decltype(GetProgress())::CP_COMPLETED;
}

// Linux XP2 RVA 0x200c860
void TechResearchContract::Read(Serialization::IStream& stream) {
    Contract::Read(stream);
    unsigned version;
    stream >> version;
    m_goalTech = TechTypes(Serialization::ReadHashToIndexVersioned(
        stream, Definitions::GetTechnologyDefinitions(), version, 2, -1));
    m_nextTech = TechTypes(Serialization::ReadHashToIndexVersioned(
        stream, Definitions::GetTechnologyDefinitions(), version, 2, -1));
    if (version == 1) {
        stream >> m_goalTech;
        stream >> m_nextTech;
    }
    stream >> m_bestController;
}

// Linux XP2 RVA 0x200c950
void TechResearchContract::Write(Serialization::OStream& stream) const {
    Contract::Write(stream);
    stream << 2u;
    Serialization::WriteIndexToHash(stream, static_cast<unsigned>(m_goalTech.get()), Definitions::GetTechnologyDefinitions());
    Serialization::WriteIndexToHash(stream, static_cast<unsigned>(m_nextTech.get()), Definitions::GetTechnologyDefinitions());
    stream << m_bestController;
}

// Linux XP2 RVA 0x200c7a0
void TechResearchContract::LogContract(Interfaces::ILogFile1* log, const Research& controller) const {
    if (log)
        log->Message("%d, %d, Tech Contract %d, %s, %3.1f", Game::GetInstance().GetCurrentGameTurn(),
                     controller.GetOwner(), GetId(),
                     Definitions::GetTechnologyDefinitions().At(uint(m_goalTech.get()))->GetTechnologyType(),
                     GetPresentValue().AsFloat());
}

// Linux XP2 RVA 0x200c9d0
CivicResearchContract::CivicResearchContract()
    : m_goalCivic("m_goalCivic", m_syncArchive, static_cast<CivicTypes>(-1), false),
      m_nextCivic("m_nextCivic", m_syncArchive, static_cast<CivicTypes>(-1), false) {}

// Linux XP2 RVA 0x200cac0
Handle CivicResearchContract::Initialize(CivicTypes goalCivic, int priority, int presentValue, PlayerTypes owner) {
    if (goalCivic == static_cast<CivicTypes>(-1)) SetStatus(decltype(GetProgress())::CP_INVALID);
    m_goalCivic = goalCivic;
    SetPresentValue(FixedPoint{presentValue});
    return InitializeBase(owner, UINT32_MAX, priority);
}

// Linux XP2 RVA 0x200cb50
bool CivicResearchContract::Execute(CultureAi& controller) {
    controller.IncreasePriority(m_goalCivic.get(), GetPresentValue());
    return true;
}

// Linux XP2 RVA 0x200cb90
bool CivicResearchContract::Update(const CultureAi& controller) {
    const auto& culture = controller.GetCulture();
    if (m_goalCivic == static_cast<CivicTypes>(-1)) return false;
    if (culture.HasCivic(m_goalCivic.get())) {
        SetStatus(decltype(GetProgress())::CP_COMPLETED);
    } else if (culture.IsProgressingCivic(m_goalCivic.get())) {
        m_nextCivic = m_goalCivic.get();
        SetStatus(decltype(GetProgress())::CP_IN_PROGRESS);
    }
    return true;
}

// Linux XP2 RVA 0x200cc30
bool CivicResearchContract::Validate(const CultureAi& controller) const {
    return m_goalCivic != static_cast<CivicTypes>(-1) && !controller.GetCulture().HasCivic(m_goalCivic.get()) &&
           GetProgress() != decltype(GetProgress())::CP_COMPLETED;
}

// Linux XP2 RVA 0x200cc90
void CivicResearchContract::Read(Serialization::IStream& stream) {
    Contract::Read(stream);
    unsigned version;
    stream >> version;
    m_goalCivic = CivicTypes(Serialization::ReadHashToIndex(stream, Definitions::GetCivicDefinitions()));
    m_nextCivic = CivicTypes(Serialization::ReadHashToIndex(stream, Definitions::GetCivicDefinitions()));
}

// Linux XP2 RVA 0x200cd10
void CivicResearchContract::Write(Serialization::OStream& stream) const {
    Contract::Write(stream);
    stream << 1u;
    Serialization::WriteIndexToHash(stream, static_cast<unsigned>(m_goalCivic.get()), Definitions::GetCivicDefinitions());
    Serialization::WriteIndexToHash(stream, static_cast<unsigned>(m_nextCivic.get()), Definitions::GetCivicDefinitions());
}

// Linux XP2 RVA 0x200cd80
PurchasePlotContract::PurchasePlotContract()
    : m_purchasePlot("m_purchasePlot", m_syncArchive) {}

// Linux XP2 RVA 0x200ce00
GameCore::AI::Control::Handle PurchasePlotContract::Initialize(const GameCore::PlotCoord & location, GameCore::PlayerTypes player, GameCore::IDType owner, int priority) {
    m_purchasePlot = location;
    return InitializeBase(player, owner, priority);
}

// Linux XP2 RVA 0x200ce50
bool PurchasePlotContract::Execute(GameCore::AI::Economic & controller) {
    return controller.TryPurchasePlot(m_purchasePlot.get());
}

// Linux XP2 RVA 0x200ce70
bool PurchasePlotContract::Update(const GameCore::AI::Economic & controller) {
    const GameCore::Map::Plot::Instance *const & plot =
        GameCore::Context::Globals::GetMap()->GetPlot(m_purchasePlot.get());
    return plot->GetOwner() == GameCore::PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x200cea0
bool PurchasePlotContract::Validate(const GameCore::AI::Economic & controller) const {
    return controller.CanPurchasePlot(m_purchasePlot.get());
}

// Linux XP2 RVA 0x200cec0
void PurchasePlotContract::Read(Serialization::IStream& stream) {
    Contract::Read(stream);
    unsigned version;
    stream >> version;
    stream >> m_purchasePlot;
}

// Linux XP2 RVA 0x200cf00
void PurchasePlotContract::Write(Serialization::OStream& stream) const {
    Contract::Write(stream);
    stream << 1u;
    stream << m_purchasePlot;
}

} // namespace GameCore::AI::Control

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_DeclareWar.h"

namespace GameCore::AI {
extern DiplomaticActions INDEX_DIPLOACTION_DENOUNCE;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR;
}

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x200cf40
DiplomaticActionContract::DiplomaticActionContract()
    : m_enemy("m_enemy", m_syncArchive, static_cast<PlayerTypes>(-1), false),
      m_action("m_action", m_syncArchive, static_cast<DiplomaticActions>(-1), false) {}

// Linux XP2 RVA 0x200d030
GameCore::AI::Control::Handle DiplomaticActionContract::Initialize(GameCore::PlayerTypes player, GameCore::PlayerTypes enemy, GameCore::AI::DiplomaticActions action, GameCore::IDType owner, int priority) {
    m_enemy = enemy;
    m_action = action;
    return InitializeBase(player, owner, priority);
}

// Linux XP2 RVA 0x200d0a0
bool DiplomaticActionContract::Execute(GameCore::AI::Diplomatic& controller) {
    controller.ChangeDealValue(m_action.get(), m_enemy.get(), GetPresentValue());
    return true;
}

// Linux XP2 RVA 0x200d0f0
bool DiplomaticActionContract::Update(const GameCore::AI::Diplomatic& controller) {
    if (m_enemy == static_cast<GameCore::PlayerTypes>(-1)) return false;

    const auto& player = GameCore::Context::Globals::GetPlayer(controller.GetPlayerId());
    if (m_action == GameCore::AI::INDEX_DIPLOACTION_DENOUNCE) {
        if (player.GetDiplomacy().HasDenounced(m_enemy.get()) ||
            player.GetDiplomacy().IsAtWarWith(m_enemy.get())) {
            CompleteContract();
            return true;
        }
        if (controller.WantsToBefriend(m_enemy.get())) FailContract();
        return true;
    }

    if (m_action == GameCore::AI::INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR) {
        if (player.GetDiplomacy().IsAtWarWith(m_enemy.get())) {
            CompleteContract();
            return true;
        }
        if (!player.GetDiplomacy().CanDeclareWarOn(
                m_enemy.get(), GameCore::WarTypes::SURPRISE_WAR, false, false, -1, nullptr) ||
            controller.WantsToBefriend(m_enemy.get())) {
            FailContract();
        }
    }
    return true;
}

// Linux XP2 RVA 0x200d250
bool DiplomaticActionContract::Validate(const GameCore::AI::Diplomatic&) const {
    if (m_enemy == GetPlayer() || m_enemy == static_cast<GameCore::PlayerTypes>(-1)) return false;
    return true;
}

// Linux XP2 RVA 0x200d2a0
void DiplomaticActionContract::Read(Serialization::IStream& stream) {
    Contract::Read(stream);
    unsigned version;
    stream >> version;
    stream >> m_enemy;
    m_action = DiplomaticActions(Serialization::ReadHashToIndexVersioned(
        stream, Definitions::GetDiplomaticActionDefinitions(), version, 2, -1));
    if (version < 2) stream >> m_action;
}

// Linux XP2 RVA 0x200d330
void DiplomaticActionContract::Write(Serialization::OStream& stream) const {
    Contract::Write(stream);
    stream << 2u;
    stream << m_enemy;
    Serialization::WriteIndexToHash(stream, static_cast<unsigned>(m_action.get()), Definitions::GetDiplomaticActionDefinitions());
}

} // namespace GameCore::AI::Control

// Linux XP2 RVA 0x20192e0
template Serialization::OStream& operator<< <FixedPointT<8u>, GameCore::AI::Control::Contract>(Serialization::OStream&, FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract> const&);
// Linux XP2 RVA 0x200e570
template Serialization::OStream& operator<< <GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>(Serialization::OStream&, FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract> const&);
// Linux XP2 RVA 0x2019280
template Serialization::OStream& operator<< <GameCore::PlayerTypes, GameCore::AI::Control::Contract>(Serialization::OStream&, FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::Contract> const&);
// Linux XP2 RVA 0x2019260
template Serialization::OStream& operator<< <GameCore::AI::Control::Contract::ContractProgress, GameCore::AI::Control::Contract>(Serialization::OStream&, FAutoVariable<GameCore::AI::Control::Contract::ContractProgress, GameCore::AI::Control::Contract> const&);
// Linux XP2 RVA 0x200ded0
template Serialization::OStream& operator<< <GameCore::PlotCoord, GameCore::AI::Control::UnitRequestContract>(Serialization::OStream&, FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::UnitRequestContract> const&);
// Linux XP2 RVA 0x200e3e0
template Serialization::OStream& operator<< <GameCore::PlotCoord, GameCore::AI::Control::PurchasePlotContract>(Serialization::OStream&, FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::PurchasePlotContract> const&);
// Linux XP2 RVA 0x200df10
template Serialization::OStream& operator<< <bool, GameCore::AI::Control::UnitRequestContract>(Serialization::OStream&, FAutoVariable<bool, GameCore::AI::Control::UnitRequestContract> const&);
// Linux XP2 RVA 0x20192a0
template Serialization::OStream& operator<< <int, GameCore::AI::Control::Contract>(Serialization::OStream&, FAutoVariable<int, GameCore::AI::Control::Contract> const&);
// Linux XP2 RVA 0x200def0
template Serialization::OStream& operator<< <unsigned int, GameCore::AI::Control::UnitRequestContract>(Serialization::OStream&, FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract> const&);
// Linux XP2 RVA 0x200e230
template Serialization::OStream& operator<< <unsigned int, GameCore::AI::Control::TechResearchContract>(Serialization::OStream&, FAutoVariable<unsigned int, GameCore::AI::Control::TechResearchContract> const&);
// Linux XP2 RVA 0x20192c0
template Serialization::OStream& operator<< <unsigned int, GameCore::AI::Control::Contract>(Serialization::OStream&, FAutoVariable<unsigned int, GameCore::AI::Control::Contract> const&);
// Linux XP2 RVA 0x2019240
template Serialization::IStream& operator>><FixedPointT<8u>, GameCore::AI::Control::Contract>(Serialization::IStream&, FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract>&);
// Linux XP2 RVA 0x200e4f0
template Serialization::IStream& operator>><GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>(Serialization::IStream&, FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>&);
// Linux XP2 RVA 0x20191b0
template Serialization::IStream& operator>><GameCore::PlayerTypes, GameCore::AI::Control::Contract>(Serialization::IStream&, FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::Contract>&);
// Linux XP2 RVA 0x200e550
template Serialization::IStream& operator>><GameCore::AI::DiplomaticActions, GameCore::AI::Control::DiplomaticActionContract>(Serialization::IStream&, FAutoVariable<GameCore::AI::DiplomaticActions, GameCore::AI::Control::DiplomaticActionContract>&);
// Linux XP2 RVA 0x2019190
template Serialization::IStream& operator>><GameCore::AI::Control::Contract::ContractProgress, GameCore::AI::Control::Contract>(Serialization::IStream&, FAutoVariable<GameCore::AI::Control::Contract::ContractProgress, GameCore::AI::Control::Contract>&);
// Linux XP2 RVA 0x200de40
template Serialization::IStream& operator>><GameCore::PlotCoord, GameCore::AI::Control::UnitRequestContract>(Serialization::IStream&, FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::UnitRequestContract>&);
// Linux XP2 RVA 0x200e3c0
template Serialization::IStream& operator>><GameCore::PlotCoord, GameCore::AI::Control::PurchasePlotContract>(Serialization::IStream&, FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::PurchasePlotContract>&);
// Linux XP2 RVA 0x200e1c0
template Serialization::IStream& operator>><GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>(Serialization::IStream&, FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>&);
// Linux XP2 RVA 0x200de80
template Serialization::IStream& operator>><bool, GameCore::AI::Control::UnitRequestContract>(Serialization::IStream&, FAutoVariable<bool, GameCore::AI::Control::UnitRequestContract>&);
// Linux XP2 RVA 0x20191d0
template Serialization::IStream& operator>><int, GameCore::AI::Control::Contract>(Serialization::IStream&, FAutoVariable<int, GameCore::AI::Control::Contract>&);
// Linux XP2 RVA 0x200de60
template Serialization::IStream& operator>><unsigned int, GameCore::AI::Control::UnitRequestContract>(Serialization::IStream&, FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract>&);
// Linux XP2 RVA 0x200e1e0
template Serialization::IStream& operator>><unsigned int, GameCore::AI::Control::TechResearchContract>(Serialization::IStream&, FAutoVariable<unsigned int, GameCore::AI::Control::TechResearchContract>&);
// Linux XP2 RVA 0x2019220
template Serialization::IStream& operator>><unsigned int, GameCore::AI::Control::Contract>(Serialization::IStream&, FAutoVariable<unsigned int, GameCore::AI::Control::Contract>&);
