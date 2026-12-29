#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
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
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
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
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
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
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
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
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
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
#include "Reconstruction/src/AutoVariable/ToString.inl"

namespace Serialization {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2dcbba0
OStream& operator<<(OStream& stream, const GameCore::Game::SecretSociety& value) {
    stream << CurrentVersion;
    stream << value.m_eType;
    stream << value.m_iLevel;
    stream << value.m_iTurnFounded;
    stream << value.m_kLocationFounded;
    stream << value.m_vMemberPlayers;
    stream << value.m_vAwarePlayers;
    return stream;
}

// Linux XP2 RVA 0x2dcbc10
IStream& operator>>(IStream& stream, GameCore::Game::SecretSociety& value) {
    int version;
    stream >> version;
    stream >> value.m_eType;
    stream >> value.m_iLevel;
    stream >> value.m_iTurnFounded;
    stream >> value.m_kLocationFounded;
    stream >> value.m_vMemberPlayers;
    stream >> value.m_vAwarePlayers;
    return stream;
}

// Linux XP2 RVA 0x2dcbc80
OStream& operator<<(OStream& stream, const GameCore::Game::SecretSocietyManager& value) {
    stream << CurrentVersion;
    stream << value.m_vSecretSocieties.get();
    return stream;
}

} // namespace Serialization

namespace GameCore::Game {

uint SecretSocietyManager::ms_uiComponentIndex = ~0u;
uint SecretSocietyManager::ms_uiComponentID = 0;

// Linux XP2 RVA 0x2dcc2a0
void SecretSocietyManager::SubscribeToSignals() {
    if (!GetParent() || !IsActive()) return;
    GameCore::Game::Signals & kSignals = EditParent()->GetSignals();
    m_kOnGovernorAppointedHandle = kSignals.OnGovernorAppointed.Subscribe(
        Message::Slot(this, &SecretSocietyManager::OnGovernorAppointed));
    m_kOnGameEraChangedHandle = kSignals.OnGameEraChanged.Subscribe(
        Message::Slot(this, &SecretSocietyManager::OnGameEraChanged));
    m_kOnFindWonderHandle = kSignals.OnFindWonder.Subscribe(
        Message::Slot(this, &SecretSocietyManager::OnFindWonder));
    m_kOnImprovementDestroyedByUnitHandle = kSignals.OnImprovementDestroyedByUnit.Subscribe(
        Message::Slot(this, &SecretSocietyManager::OnImprovementDestroyedByUnit));
    m_kOnPlayerGaveInfluenceTokenHandle = kSignals.OnPlayerGaveInfluenceToken.Subscribe(
        Message::Slot(this, &SecretSocietyManager::OnPlayerGaveInfluenceToken));
    m_kOnUnitTriggerGoodyHutHandle = kSignals.OnUnitTriggerGoodyHut.Subscribe(
        Message::Slot(this, &SecretSocietyManager::OnUnitTriggerGoodyHut));
    m_kOnDiplomaticVisibilityChangedHandle = kSignals.OnDiplomaticVisibilityChanged.Subscribe(
        Message::Slot(this, &SecretSocietyManager::OnDiplomaticVisibilityChanged));
}

// Linux XP2 RVA 0x2dcc8c0
const GameCore::Game::SecretSociety * SecretSocietyManager::GetSociety(
    GameCore::SecretSocietyTypes eSociety) const {
    if (eSociety == GameCore::SecretSocietyTypes(-1)) return nullptr;
    const auto & vSocieties = m_vSecretSocieties.get();
    if (!vSocieties.empty()) {
        for (const GameCore::Game::SecretSociety & kSociety : vSocieties) {
            if (kSociety.m_eType == eSociety) return &kSociety;
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2dccb90
void SecretSocietyManager::AttemptDiscoverSociety(
    GameCore::PlayerTypes ePlayer, GameCore::SecretSocietyTypes eSociety,
    GameCore::PlotCoord kDiscoveryLocation, int iFinalPercentChanceMultiplier) {
    if (!Player::Manager::Get().IsMajor(ePlayer) ||
        eSociety == GameCore::SecretSocietyTypes(-1) || !IsAllowedToUse(ePlayer)) return;

    const int iDiscoverChanceProximityMax = 50;
    const int iDiscoverChanceProximityMin = 10;
    const int iDiscoverChanceProximityChangePerPreviousDiscovery = 20;
    int iDiscoverChanceProximity = iDiscoverChanceProximityMax;
    if (kDiscoveryLocation.IsValid()) {
        const Map::Instance * const pkMap = Context::Globals::GetMap();
        if (pkMap) {
            const Map::Plot::Instance * const pkDiscoveryLocation = pkMap->GetPlot(kDiscoveryLocation);
            if (pkDiscoveryLocation &&
                pkDiscoveryLocation->GetContinentType() != GameCore::ContinentTypes(-1)) {
                for (const GameCore::Game::SecretSociety & kSociety : m_vSecretSocieties.get()) {
                    if (!kSociety.m_kLocationFounded.IsValid() || kSociety.m_eType == eSociety) continue;
                    const Map::Plot::Instance * const pkLocationFounded =
                        pkMap->GetPlot(kSociety.m_kLocationFounded);
                    if (pkLocationFounded &&
                        pkLocationFounded->GetContinentType() == pkDiscoveryLocation->GetContinentType()) {
                        iDiscoverChanceProximity -= iDiscoverChanceProximityChangePerPreviousDiscovery;
                    }
                }
            }
        }
    }
    const int proximity = iDiscoverChanceProximity > iDiscoverChanceProximityMin
        ? iDiscoverChanceProximity : iDiscoverChanceProximityMin;
    iDiscoverChanceProximity = proximity < iDiscoverChanceProximityMax ? proximity : iDiscoverChanceProximityMax;

    const int iDiscoverChanceAwarenessMax = 50;
    const int iDiscoverChanceAwarenessMin = 10;
    int iDiscoverChanceAwareness = iDiscoverChanceAwarenessMax;
    const GameCore::Game::SecretSociety * pkSociety = GetSociety(eSociety);
    if (pkSociety) {
        int iNumAware = pkSociety->m_vAwarePlayers.size();
        int iNumMajors = Player::Manager::GetInstance().GetWasEverAliveMajorsCount();
        if (iNumMajors > 0 && iNumMajors >= iNumAware) {
            FixedPoint xAwareRatio = FixedPoint(iNumAware) / FixedPoint(iNumMajors);
            FixedPoint xUnawareRatio = FixedPoint(1) - xAwareRatio;
            iDiscoverChanceAwareness =
                (xUnawareRatio * FixedPoint(iDiscoverChanceAwarenessMax)).AsInt();
        }
    }
    const int awareness = iDiscoverChanceAwareness > iDiscoverChanceAwarenessMin
        ? iDiscoverChanceAwareness : iDiscoverChanceAwarenessMin;
    iDiscoverChanceAwareness = awareness < iDiscoverChanceAwarenessMax ? awareness : iDiscoverChanceAwarenessMax;

    const int iDiscoverChanceMax = 100;
    FixedPoint xDiscoverChance(iDiscoverChanceProximity + iDiscoverChanceAwareness);
    xDiscoverChance = xDiscoverChance.ScaleByPercentage(
        FixedPoint(iFinalPercentChanceMultiplier), nullptr);
    // The original clamp evaluates its lower bound again on the uncapped path.
    const int iDiscoverChance =
        (xDiscoverChance.AsInt() > 0 ? xDiscoverChance.AsInt() : 0) < iDiscoverChanceMax
            ? (xDiscoverChance.AsInt() > 0 ? xDiscoverChance.AsInt() : 0) : iDiscoverChanceMax;

    String::Basic sEvent;
    sEvent.Format("Attempted Discovery by Player %d (chance = %d out of %d)",
        ePlayer, iDiscoverChance, iDiscoverChanceMax);
    LogEvent(eSociety, sEvent);
    int iRoll = EditParent()->GetRandNum(
        100, "Rolling for chance to discover a Secret Society");
    if (iDiscoverChance > iRoll) DiscoverSociety(ePlayer, eSociety, kDiscoveryLocation);
}

// Linux XP2 RVA 0x2dcd310
void SecretSocietyManager::JoinSociety(GameCore::PlayerTypes ePlayer,
                                      GameCore::SecretSocietyTypes eSociety) {
    if (!Player::Manager::Get().IsMajor(ePlayer) || !IsAllowedToUse(ePlayer)) return;
    GameCore::Game::SecretSociety * pkSociety = EditSociety(eSociety);
    if (!pkSociety) return;
    const GameCore::Definition::SecretSociety * const pkSocietyInfo =
        Definitions::GetSecretSocietyDefinitions().Find(static_cast<uint32>(eSociety));
    if (!pkSocietyInfo || !IsAware(ePlayer, eSociety) ||
        IsMember(ePlayer, eSociety) || IsMemberOfAnySociety(ePlayer)) return;
    pkSociety->m_vMemberPlayers.push_back(ePlayer);

    Reporting::Event::Send(0x83d6ba74u, static_cast<int>(ePlayer),
        static_cast<int>(eSociety));
    Reporting::Notification::Send(ePlayer,
        0x5edb214eu,
        Reporting::Value(0xd6fcf3e4u, static_cast<int>(ePlayer)),
        Reporting::Value(0xa1fbc372u, static_cast<int>(eSociety)));
    EditParent()->GetSignals().OnPlayerJoinedSecretSociety.Dispatch(ePlayer, eSociety);

    for (GameCore::PlayerTypes eMember : pkSociety->m_vMemberPlayers) {
        if (eMember == ePlayer) continue;
        const GameCore::Player::Instance & kPlayer = Player::Manager::Get().GetPlayer(ePlayer);
        const GameCore::Player::Instance & kMember = Player::Manager::Get().GetPlayer(eMember);
        if (!kPlayer.IsAlive() || !kMember.IsAlive()) continue;
        if (!kPlayer.GetDiplomacy().HasMet(eMember) ||
            !kMember.GetDiplomacy().HasMet(ePlayer)) continue;
        Localization::String szMessage = Localization::Lookup(
            "LOC_NOTIFICATION_SECRETSOCIETY_LEADER_JOINED_MESSAGE");
        szMessage << kPlayer.GetConfiguration().GetPlayerName();
        szMessage << pkSocietyInfo->GetName();
        Localization::String szSummary = Localization::Lookup(
            "LOC_NOTIFICATION_SECRETSOCIETY_LEADER_JOINED_SUMMARY");
        szSummary << kPlayer.GetConfiguration().GetPlayerName();
        szSummary << pkSocietyInfo->GetName();
        Reporting::Notification::Send(eMember,
            0x918e668au, GameCore::PlotCoord(),
            szMessage, szSummary);
    }

    String::Basic sEvent;
    sEvent.Format("Player %d Joins", ePlayer);
    LogEvent(eSociety, sEvent);
    for (GameCore::Player::Instance * pkOtherPlayer :
         Player::Manager::Get().GetWasEverAliveMajors()) {
        if (!pkOtherPlayer || pkOtherPlayer->GetID() == ePlayer) continue;
        if (!pkOtherPlayer->GetDiplomacy().HasMet(ePlayer) ||
            static_cast<int>(pkOtherPlayer->GetDiplomacy().GetVisibilityOn(ePlayer)) < 3) continue;
        if (IsAware(pkOtherPlayer->GetID(), eSociety)) continue;
        DiscoverSociety(pkOtherPlayer->GetID(), eSociety, GameCore::PlotCoord());
    }
}

} // namespace GameCore::Game

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Game {

void SecretSocietyManager::InitializeLogging() {
    ::String::Basic header("Turn, SecretSociety, Event");
    Context::Globals::GetLogging()->SetLogFileName(
        0x92bed9bcu, L"Game_SecretSocietyManager.csv", 0, header.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(0x92bed9bcu, true);
}

void SecretSocietyManager::OnGovernorAppointed(const Governor::Instance* governor) {
    if (!governor) return;
    for (const auto* society : Definitions::GetSecretSocietyDefinitions()) {
        if (!society || !society->GetGovernorReference()) continue;
        const auto type = static_cast<SecretSocietyTypes>(society->GetCollectionIndex());
        const auto required = static_cast<GovernorTypes>(society->GetGovernorReference()->GetCollectionIndex());
        if (required == governor->GetType()) JoinSociety(governor->GetOwner(), type);
    }
}

SecretSocietyManager * SecretSocietyManager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_XP1("Game_SecretSocietyManager.cpp"),
        99, 51, 0) SecretSocietyManager();
}

bool SecretSocietyManager::IsAllowedToUse(GameCore::PlayerTypes ePlayer) const {
    if (!IsActive()) return false;
    if (Context::Globals::GetConfiguration()->IsAnyMultiplayer()) {
        if (!Player::Manager::Get().IsHuman(ePlayer)) return true;
        const auto eAllowance = Capabilities::Manager::Get().GetAllowance(ePlayer, 0x3d643d2eu);
        return eAllowance == AllowanceTypes::Full || eAllowance == AllowanceTypes::View;
    }
    return Game::GetInstance().GetLocalPlayer() == GameCore::PlayerTypes(-1) ||
        Capabilities::Manager::Get().GetAllowance(ePlayer, 0x3d643d2eu) == AllowanceTypes::Full;
}

bool SecretSocietyManager::IsMember(GameCore::PlayerTypes ePlayer,
                                    GameCore::SecretSocietyTypes eSociety) const {
    if (eSociety == GameCore::SecretSocietyTypes(-1) || !IsAllowedToUse(ePlayer)) return false;
    const GameCore::Game::SecretSociety * const pkSociety = GetSociety(eSociety);
    if (!pkSociety) return false;
    for (GameCore::PlayerTypes eMember : pkSociety->m_vMemberPlayers) {
        if (eMember == ePlayer) return true;
    }
    return false;
}

GameCore::SecretSocietyTypes SecretSocietyManager::GetSocietyMembership(
    GameCore::PlayerTypes ePlayer) const {
    const auto & vSocieties = m_vSecretSocieties.get();
    GameCore::SecretSocietyTypes eMembership = static_cast<GameCore::SecretSocietyTypes>(-1);
    if (!vSocieties.empty()) {
        for (auto it = vSocieties.begin(), itEnd = vSocieties.end(); it != itEnd; ++it) {
            if (IsMember(ePlayer, it->m_eType)) {
                eMembership = it->m_eType;
                break;
            }
        }
    }
    return eMembership;
}

bool SecretSocietyManager::IsAwareOfAnySociety(GameCore::PlayerTypes ePlayer) const {
    const auto & vSocieties = m_vSecretSocieties.get();
    if (!vSocieties.empty()) {
        for (auto it = vSocieties.begin(), itEnd = vSocieties.end(); it != itEnd; ++it) {
            if (IsAware(ePlayer, it->m_eType)) return true;
        }
    }
    return false;
}

GameCore::Game::SecretSociety * SecretSocietyManager::EditSociety(
    GameCore::SecretSocietyTypes eSociety) {
    if (eSociety == GameCore::SecretSocietyTypes(-1) || m_vSecretSocieties.get().empty()) return nullptr;
    auto & vSocieties = m_vSecretSocieties.edit();
    for (GameCore::Game::SecretSociety & kSociety : vSocieties) {
        if (kSociety.m_eType == eSociety) return &kSociety;
    }
    return nullptr;
}

void SecretSocietyManager::Initialize(Game::IInstance* parent) {
    m_pkParent = parent;
    SecretSocietyManager::Reset();
    SubscribeToSignals();
    InitializeLogging();
}

void SecretSocietyManager::OnGameEraChanged(GameCore::EraTypes eOldEra,
                                             GameCore::EraTypes eNewEra) {
    for (const GameCore::Game::SecretSociety & kSociety : m_vSecretSocieties.get()) {
        const GameCore::Definition::SecretSociety * const pkSocietyInfo =
            Definitions::GetSecretSocietyDefinitions().Find(static_cast<uint32>(kSociety.m_eType));
        if (!pkSocietyInfo || !pkSocietyInfo->GetGovernorReference()) continue;
        const GameCore::GovernorTypes eGovernor = static_cast<GameCore::GovernorTypes>(
            pkSocietyInfo->GetGovernorReference()->GetCollectionIndex());
        const GameCore::Definition::Governor * const pkGovernorInfo =
            Definitions::GetGovernorDefinitions().Find(static_cast<uint32>(eGovernor));
        if (!pkGovernorInfo) continue;
        for (const GameCore::Definition::GovernorPromotion * const pkPromotionInfo :
             pkGovernorInfo->GetPromotionCollection()) {
            const GameCore::Definition::GovernorPromotionCondition * const pkPromotionConditionInfo =
                Definitions::GetGovernorPromotionConditionDefinitions().Find(
                    pkPromotionInfo->GetGovernorPromotionTypeHash());
            if (!pkPromotionConditionInfo) continue;
            if (!pkPromotionConditionInfo->GetEarliestGameEraReference()) continue;
            const GameCore::EraTypes ePromotionEra = static_cast<GameCore::EraTypes>(
                pkPromotionConditionInfo->GetEarliestGameEraReference()->GetCollectionIndex());
            if (ePromotionEra != eNewEra) continue;
            for (GameCore::PlayerTypes eMember : kSociety.m_vMemberPlayers) {
                Localization::String szMessage = Localization::Lookup(
                    "LOC_NOTIFICATION_SECRETSOCIETY_LEVEL_UP_MESSAGE");
                Localization::String szSummary = Localization::Lookup(
                    "LOC_NOTIFICATION_SECRETSOCIETY_LEVEL_UP_SUMMARY");
                szSummary << pkSocietyInfo->GetName();
                GameCore::Reporting::Notification::Send(
                    eMember, 0x04000066u,
                    GameCore::PlotCoord(), szMessage, szSummary);
            }
        }
    }
}

void SecretSocietyManager::OnFindWonder(GameCore::PlayerTypes ePlayer,
                                         GameCore::FeatureTypes eNaturalWonderFeature,
                                         GameCore::PlotCoord kLocation) {
    if (!Player::Manager::Get().IsMajor(ePlayer) ||
        eNaturalWonderFeature == GameCore::FeatureTypes(-1)) return;
    for (const GameCore::Definition::SecretSociety * const pkSocietyInfo :
         Definitions::GetSecretSocietyDefinitions()) {
        if (!pkSocietyInfo || pkSocietyInfo->GetDiscoverAtNaturalWonderBaseChance() <= 0) continue;
        const GameCore::SecretSocietyTypes eSociety =
            static_cast<GameCore::SecretSocietyTypes>(pkSocietyInfo->GetCollectionIndex());
        if (IsAware(ePlayer, eSociety)) continue;
        AttemptDiscoverSociety(ePlayer, eSociety, kLocation,
            pkSocietyInfo->GetDiscoverAtNaturalWonderBaseChance());
    }
}

void SecretSocietyManager::OnImprovementDestroyedByUnit(
    GameCore::ImprovementTypes eImprovement, const GameCore::Unit::Instance * pkUnit) {
    if (!pkUnit || !Player::Manager::Get().IsMajor(pkUnit->GetOwner())) return;
    if (Context::Globals::GetMap()->GetImprovementBuilder().GetBarbarianCampImprovement() != eImprovement)
        return;
    for (const GameCore::Definition::SecretSociety * const pkSocietyInfo :
         Definitions::GetSecretSocietyDefinitions()) {
        if (!pkSocietyInfo || pkSocietyInfo->GetDiscoverAtBarbarianCampBaseChance() <= 0) continue;
        const GameCore::SecretSocietyTypes eSociety =
            static_cast<GameCore::SecretSocietyTypes>(pkSocietyInfo->GetCollectionIndex());
        if (IsAware(pkUnit->GetOwner(), eSociety)) continue;
        const GameCore::PlayerTypes ePlayer = pkUnit->GetOwner();
        AttemptDiscoverSociety(ePlayer, eSociety, pkUnit->GetLocation(),
            pkSocietyInfo->GetDiscoverAtBarbarianCampBaseChance());
    }
}

void SecretSocietyManager::OnPlayerGaveInfluenceToken(
    const GameCore::Player::Instance * pkPlayer,
    const GameCore::Player::Instance * pkRecipient, int iTokensGiven,
    GameCore::PlayerTypes eSuzerainBeforeChange, bool bLevyActiveBeforeGift) {
    if (!pkPlayer || !pkPlayer->IsMajor() || !pkRecipient ||
        !pkRecipient->IsMinor() || iTokensGiven <= 0) return;
    if (pkRecipient->GetInfluence().GetTokensReceived(pkPlayer->GetID()) != iTokensGiven) return;
    for (const GameCore::Definition::SecretSociety * const pkSocietyInfo :
         Definitions::GetSecretSocietyDefinitions()) {
        if (!pkSocietyInfo || pkSocietyInfo->GetDiscoverAtCityStateBaseChance() <= 0) continue;
        const GameCore::SecretSocietyTypes eSociety =
            static_cast<GameCore::SecretSocietyTypes>(pkSocietyInfo->GetCollectionIndex());
        if (IsAware(pkPlayer->GetID(), eSociety)) continue;
        GameCore::PlotCoord kRecipientLocation;
        kRecipientLocation.SetInvalid();
        const GameCore::City::IInstance * pkCapital = pkRecipient->GetCities().GetCapitalCity();
        if (pkCapital) kRecipientLocation = pkCapital->GetLocation();
        AttemptDiscoverSociety(pkPlayer->GetID(), eSociety, kRecipientLocation,
            pkSocietyInfo->GetDiscoverAtCityStateBaseChance());
    }
}

void SecretSocietyManager::OnUnitTriggerGoodyHut(
    const GameCore::Unit::Instance * pkUnit, GameCore::GoodyHutTypes eGoodyHut) {
    if (!pkUnit || !Player::Manager::Get().IsMajor(pkUnit->GetOwner()) ||
        eGoodyHut == GameCore::GoodyHutTypes(-1)) return;
    for (const GameCore::Definition::SecretSociety * const pkSocietyInfo :
         Definitions::GetSecretSocietyDefinitions()) {
        if (!pkSocietyInfo || pkSocietyInfo->GetDiscoverAtGoodyHutBaseChance() <= 0) continue;
        const GameCore::SecretSocietyTypes eSociety =
            static_cast<GameCore::SecretSocietyTypes>(pkSocietyInfo->GetCollectionIndex());
        if (IsAware(pkUnit->GetOwner(), eSociety)) continue;
        const GameCore::PlayerTypes ePlayer = pkUnit->GetOwner();
        AttemptDiscoverSociety(ePlayer, eSociety, pkUnit->GetLocation(),
            pkSocietyInfo->GetDiscoverAtGoodyHutBaseChance());
    }
}

void SecretSocietyManager::OnDiplomaticVisibilityChanged(
    const GameCore::Player::Instance * pkViewingPlayer,
    const GameCore::Player::Instance * pkViewedPlayer) {
    if (!pkViewingPlayer || !pkViewedPlayer) return;
    const GameCore::PlayerTypes eViewingPlayer = pkViewingPlayer->GetID();
    const GameCore::PlayerTypes eViewedPlayer = pkViewedPlayer->GetID();
    if (!pkViewingPlayer->GetDiplomacy().HasMet(eViewedPlayer) ||
        static_cast<int>(pkViewingPlayer->GetDiplomacy().GetVisibilityOn(eViewedPlayer)) < 3) return;
    for (const GameCore::Definition::SecretSociety * const pkSocietyInfo :
         Definitions::GetSecretSocietyDefinitions()) {
        if (!pkSocietyInfo) continue;
        const GameCore::SecretSocietyTypes eSociety =
            static_cast<GameCore::SecretSocietyTypes>(pkSocietyInfo->GetCollectionIndex());
        if (IsAware(eViewingPlayer, eSociety) || !IsMember(eViewedPlayer, eSociety)) continue;
        DiscoverSociety(eViewingPlayer, eSociety, GameCore::PlotCoord());
    }
}

SecretSocietyManager::SecretSocietyManager()
    : m_syncArchive(*this, AutoVariableString("Game::SecretSocietyManager"),
          AutoVariable::GetSyncManager()),
      m_vSecretSocieties(AutoVariableString("m_vSecretSocieties"), m_syncArchive) {
    GameCore::Player::ComponentID kComponentID(
        GameCore::PlayerTypes(-1), 0,
        GameCore::Player::ComponentID::GAME_SECRETSOCIETIESMANAGER);
    m_syncArchive.SetID(kComponentID.GetBits());
}

void SecretSocietyManager::Reset() {
    m_vSecretSocieties.edit().clear();
}

bool SecretSocietyManager::IsMemberOfAnySociety(GameCore::PlayerTypes ePlayer) const {
    return GetSocietyMembership(ePlayer) != static_cast<GameCore::SecretSocietyTypes>(-1);
}

void SecretSocietyManager::CreateSociety(GameCore::SecretSocietyTypes eSociety,
                                         GameCore::PlotCoord kDiscoveryLocation) {
    if (GetSociety(eSociety) || !GetParent()) return;
    GameCore::Game::SecretSociety kSociety(eSociety);
    kSociety.m_iTurnFounded = GetParent()->GetCurrentGameTurn();
    kSociety.m_kLocationFounded = kDiscoveryLocation;
    m_vSecretSocieties.edit().push_back(kSociety);
}

void SecretSocietyManager::DiscoverSociety(GameCore::PlayerTypes ePlayer,
                                          GameCore::SecretSocietyTypes eSociety,
                                          GameCore::PlotCoord kDiscoveryLocation) {
    if (!Player::Manager::Get().IsMajor(ePlayer) ||
        eSociety == GameCore::SecretSocietyTypes(-1) || !IsAllowedToUse(ePlayer)) return;
    bool bFirstDiscoveryForPlayer = !IsAwareOfAnySociety(ePlayer);
    if (!GetSociety(eSociety)) CreateSociety(eSociety, kDiscoveryLocation);
    GameCore::Game::SecretSociety * pkSociety = EditSociety(eSociety);
    if (!pkSociety || IsAware(ePlayer, eSociety)) return;
    pkSociety->m_vAwarePlayers.push_back(ePlayer);
    if (bFirstDiscoveryForPlayer)
        Player::Governors::Edit(ePlayer).ChangeGovernorPoints(1);

    Reporting::Event::Send(0xeace7288u, static_cast<int>(ePlayer),
        static_cast<int>(eSociety));
    Reporting::Notification::Send(ePlayer,
        0xc9d2ed78u,
        Reporting::Value(0xd6fcf3e4u, static_cast<int>(ePlayer)),
        Reporting::Value(0xa1fbc372u, static_cast<int>(eSociety)),
        Reporting::Value(0x38f292c8u, bFirstDiscoveryForPlayer));
    EditParent()->GetSignals().OnPlayerDiscoveredSecretSociety.Dispatch(ePlayer, eSociety);
    String::Basic sEvent;
    sEvent.Format("Discovered by Player %d", ePlayer);
    LogEvent(eSociety, sEvent);
}

GameCore::SecretSocietyTypes SecretSocietyManager::AreMembersOfSameSociety(
    GameCore::PlayerTypes ePlayer1, GameCore::PlayerTypes ePlayer2) const {
    const auto & vSocieties = m_vSecretSocieties.get();
    GameCore::SecretSocietyTypes eSociety = static_cast<GameCore::SecretSocietyTypes>(-1);
    if (!vSocieties.empty()) {
        for (auto it = vSocieties.begin(), itEnd = vSocieties.end(); it != itEnd; ++it) {
            const bool bPlayer1Member = IsMember(ePlayer1, it->m_eType);
            const bool bPlayer2Member = IsMember(ePlayer2, it->m_eType);
            if (bPlayer1Member && bPlayer2Member) {
                eSociety = it->m_eType;
                break;
            }
        }
    }
    return eSociety;
}

bool SecretSocietyManager::IsKnownMemberOfDifferentSociety(
    GameCore::PlayerTypes eViewingPlayer, GameCore::PlayerTypes eOtherPlayer) const {
    if (!m_vSecretSocieties.get().empty()) {
        if (IsMemberOfAnySociety(eViewingPlayer) && IsMemberOfAnySociety(eOtherPlayer)) {
            for (const GameCore::Game::SecretSociety & kSociety : m_vSecretSocieties.get()) {
                if (IsMember(eViewingPlayer, kSociety.m_eType)) continue;
                if (!IsAware(eViewingPlayer, kSociety.m_eType)) continue;
                if (IsMember(eOtherPlayer, kSociety.m_eType)) return true;
            }
        }
    }
    return false;
}

void SecretSocietyManager::Uninitialize() {
    SecretSocietyManager::Reset();
    UnsubscribeFromSignals();
}

} // namespace GameCore::Game

// Linux XP2 RVA 0x2dce460
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::SecretSociety & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Game {

AutoVariableString SecretSociety::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_eType = %i, m_iLevel = %i, m_iTurnFounded = %d, m_kLocationFounded = (%d,%d)",
        m_eType, m_iLevel, m_iTurnFounded, m_kLocationFounded.x, m_kLocationFounded.y);
    text += ", m_vMemberPlayers = ";
    AutoVariable::toStringVec(text, m_vMemberPlayers);
    text += ", m_vAwarePlayers = ";
    AutoVariable::toStringVec(text, m_vAwarePlayers);
    return text;
}

// Linux XP2 RVA 0x2dcbd00
const GameCore::Game::SecretSocietyManager & SecretSocietyManager::Get() {
    return *static_cast<const SecretSocietyManager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2dcbd20
GameCore::Game::SecretSocietyManager & SecretSocietyManager::Edit() {
    return *static_cast<SecretSocietyManager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2dcbd40
void SecretSocietyManager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x2dcc740
void SecretSocietyManager::UnsubscribeFromSignals() {
    m_kOnGovernorAppointedHandle.Unsubscribe();
    m_kOnGameEraChangedHandle.Unsubscribe();
    m_kOnFindWonderHandle.Unsubscribe();
    m_kOnImprovementDestroyedByUnitHandle.Unsubscribe();
    m_kOnPlayerGaveInfluenceTokenHandle.Unsubscribe();
    m_kOnUnitTriggerGoodyHutHandle.Unsubscribe();
    m_kOnDiplomaticVisibilityChangedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2dcc7a0
const GameCore::Game::Instance * SecretSocietyManager::GetParent() const {
    return static_cast<Game::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x2dcc7b0
GameCore::Game::Instance * SecretSocietyManager::EditParent() {
    return static_cast<Game::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x2dcc9b0
bool SecretSocietyManager::IsAware(GameCore::PlayerTypes ePlayer,
                                   GameCore::SecretSocietyTypes eSociety) const {
    if (eSociety == GameCore::SecretSocietyTypes(-1)) return false;
    const GameCore::Game::SecretSociety * pkSociety = GetSociety(eSociety);
    if (!pkSociety) return false;
    const auto & vAwarePlayers = pkSociety->m_vAwarePlayers;
    auto it = vAwarePlayers.begin();
    const auto itEnd = vAwarePlayers.end();
    for (; it != itEnd; ++it) {
        if (*it == ePlayer) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2dccf70
void SecretSocietyManager::LogEvent(SecretSocietyTypes eSociety, ::String::Basic sEvent) {
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0x92bed9bcu);
    if (!log || !log->IsEnabled() || !GetParent()) return;
    const auto* definition = Definitions::GetSecretSocietyDefinitions().Find(static_cast<uint32>(eSociety));
    const char* name = definition ? definition->GetName() : "None";
    const int gameTurn = GetParent()->GetCurrentGameTurn();
    ::String::Basic text("");
    text.Format("%d, %s, %s", gameTurn, name, sEvent.c_str());
    log->Message(text.c_str());
}

// Linux XP2 RVA 0x2dcd7f0
void SecretSocietyManager::LeaveSociety(GameCore::PlayerTypes ePlayer,
                                        GameCore::SecretSocietyTypes eSociety) {
    if (!Player::Manager::Get().IsMajor(ePlayer)) return;
    GameCore::Game::SecretSociety * pkSociety = EditSociety(eSociety);
    if (!pkSociety || !IsAware(ePlayer, eSociety) || !IsMember(ePlayer, eSociety)) return;
    eastl::remove(pkSociety->m_vMemberPlayers.begin(), pkSociety->m_vMemberPlayers.end(), ePlayer);
    Reporting::Event::Send(0x6de27f3du, static_cast<int>(ePlayer),
        static_cast<int>(eSociety));
    EditParent()->GetSignals().OnPlayerLeftSecretSociety.Dispatch(ePlayer, eSociety);
    String::Basic sEvent;
    sEvent.Format("Player %d Leaves", ePlayer);
    LogEvent(eSociety, sEvent);
}

// Linux XP2 RVA 0x2dcd950
bool SecretSocietyManager::IsActive() const {
    return Capabilities::Manager::Get().HasCapability(0x3d643d2eu);
}

// Linux XP2 RVA 0x2dce430
int SecretSocietyManager::GetNumPlayersInSociety(GameCore::SecretSocietyTypes society) const {
    if (society == GameCore::SecretSocietyTypes(-1)) return 0;
    const GameCore::Game::SecretSociety * pkSociety = GetSociety(society);
    return pkSociety ? pkSociety->m_vMemberPlayers.size() : 0;
}

} // namespace GameCore::Game
