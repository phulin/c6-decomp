#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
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
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Factory.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Contracts.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/MathAlgorithm_BoundedKnapsack.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_Purchase.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BeliefClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Reconstruction/inc/GameCore/GENERALIZEDASSIGNMENT_ALGORITHM/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerOperations.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Delete.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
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
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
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
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_BitField.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.h"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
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
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.parts/ProposedCombat.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Repository.h"
#include <cmath>

namespace Serialization {

// Linux XP2 RVA 0x2171680
OStream& operator<<(OStream& stream, const GameCore::AI::BeliefAnalysis& value) {
    const int version = 1;
    stream << version;
    EnumToStream(stream, value.m_player->GetID());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_belief),
                     GameCore::Definitions::GetBeliefDefinitions());
    EnumToStream(stream, value.m_beliefClass);
    stream << value.m_isTaken;
    stream << value.m_expectedBonusValue;
    return stream;
}

// Linux XP2 RVA 0x2171710
IStream& operator>>(IStream& stream, GameCore::AI::BeliefAnalysis& value) {
    int version;
    stream >> version;
    GameCore::PlayerTypes player;
    EnumFromStream(stream, player);
    value.m_player = &GameCore::Context::Globals::GetPlayer(player);
    value.m_belief = static_cast<GameCore::BeliefTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetBeliefDefinitions()));
    EnumFromStream(stream, value.m_beliefClass);
    stream >> value.m_isTaken;
    stream >> value.m_expectedBonusValue;
    if (value.m_belief != GameCore::BeliefTypes(-1))
        value.Initialize(value.m_belief, value.m_player);
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x2171790
void BeliefAnalysis::Initialize(GameCore::BeliefTypes belief, const GameCore::Player::Instance * player) {
    m_belief = belief;
    m_player = player;

    const GameCore::Definition::Belief * const & beliefDef =
        Definitions::GetBeliefDefinitions().At(static_cast<uint>(m_belief));
    if (!beliefDef) return;

    m_beliefClass = static_cast<GameCore::BeliefClassTypes>(
        beliefDef->GetBeliefClassTypeReference()->GetCollectionIndex());

    if (m_modAnalyzers.size() != 0) return;

    GameEffects::DatabaseUtility & databaseUtility =
        GameCore::Context::Globals::GetGame()->GetGameEffects()->GetDatabaseUtility();
    const char * modQuery = GameEffects::DatabaseUtility::GetBeliefModifiersSql();
    auto modifiers = databaseUtility.GetModifierDefinitions(modQuery, beliefDef->GetBeliefType());
    m_modAnalyzers.reserve(static_cast<uint>(modifiers.size()));
    for (auto & mod : modifiers) {
        m_modAnalyzers.push_back();
        GameCore::Context::Globals::GetGame()->GetGlobalAi().GetEffectAnalyzer()
            .InitializeModifierAnalysis(mod, m_modAnalyzers.back());
    }
}

// Linux XP2 RVA 0x2172170
BeliefAnalysis::BeliefAnalysis(GameCore::AI::BeliefAnalysis && rhs)
    : m_player(nullptr), m_belief(static_cast<decltype(m_belief)>(-1)), m_beliefClass(static_cast<decltype(m_beliefClass)>(-1)), m_isTaken(false), m_expectedBonusValue(static_cast<decltype(m_expectedBonusValue)>(-1)) {
    std::swap(m_player, rhs.m_player);
    std::swap(m_belief, rhs.m_belief);
    std::swap(m_beliefClass, rhs.m_beliefClass);
    std::swap(m_isTaken, rhs.m_isTaken);
    std::swap(m_expectedBonusValue, rhs.m_expectedBonusValue);
    std::swap(m_modAnalyzers, rhs.m_modAnalyzers);
}

// Linux XP2 RVA 0x2172270
void BeliefAnalysis::Execute(const uint32 threadId) {
    if (!m_player || m_belief == BeliefTypes::NO_BELIEF) return;

    const auto& religion = Game::Religion::Get();
    m_isTaken = false;
    if (religion.IsInSomePantheon(m_belief) || religion.IsInSomeReligion(m_belief)) {
        m_isTaken = true;
        m_expectedBonusValue = -1;
        return;
    }

    const auto* myReligion = religion.GetReligionCreatedByPlayer(m_player->GetID());
    if (myReligion) {
        for (const auto& belief : myReligion->m_Beliefs) {
            const auto* beliefDef = Definitions::GetBeliefDefinitions().At(uint(belief));
            if (beliefDef && BeliefClassTypes(beliefDef->GetBeliefClassTypeReference()->GetCollectionIndex()) == m_beliefClass) {
                m_isTaken = true;
                m_expectedBonusValue = -1;
                return;
            }
        }
    }

    m_expectedBonusValue = 0;
    const FixedPoint discount = m_player->GetGrandStrategicAI().GetPlayerDiscount();
    m_expectedBonusValue = ValueManager::Value(m_belief, discount, 0,
        Context::Globals::GetGame()->GetGlobalAi().GetHorizon(ValueHorizon::LONG), *m_player, &m_modAnalyzers);
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x2171f20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::BeliefAnalysis & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2172420
void BeliefAnalysisJob::Execute(const uint32 threadId) {
    if (m_evaluations) {
        for (auto& evaluation : *m_evaluations) evaluation.Execute(threadId);
    }
    m_isUpdated = true;
}

} // namespace GameCore::AI

namespace Serialization {

// Linux XP2 RVA 0x21718c0
OStream& operator<<(OStream& stream, const GameCore::AI::CityReligionAnalysis& value) {
    const int version = 4;
    stream << version;
    stream << value.CityId;
    stream << value.Location;
    stream << value.ReachableLocation;
    stream << value.ConversionScore;
    stream << value.CommittedConversionScore;
    stream << value.StrengthNeededForMajority;
    stream << value.AlreadyConverted;
    stream << value.AssignedUnits;
    return stream;
}

// Linux XP2 RVA 0x2171950
IStream& operator>>(IStream& stream, GameCore::AI::CityReligionAnalysis& value) {
    int version;
    stream >> version;
    stream >> value.CityId;
    stream >> value.Location;
    ReadVersioned(stream, value.ReachableLocation, version, 3, value.ReachableLocation);
    stream >> value.ConversionScore;
    ReadVersioned(stream, value.CommittedConversionScore, version, 4, GameCore::FixedPoint(0));
    stream >> value.StrengthNeededForMajority;
    ReadVersioned(stream, value.AlreadyConverted, version, 2, false);
    ReadVersioned(stream, value.AssignedUnits, version, 4, value.AssignedUnits);
    return stream;
}

// Linux XP2 RVA 0x2171a40
OStream& operator<<(OStream& stream, const GameCore::AI::Religious& value) {
    const int version = 6;
    stream << version;
    stream << value.m_isInitialized;
    if (value.m_isInitialized.get()) {
        stream << value.m_player->GetID();
        WriteIndexToHash(stream, static_cast<unsigned int>(value.m_favoredReligion.get()),
                         GameCore::Definitions::GetReligionDefinitions());
        stream << value.m_isReligionComplete;
        WriteIndexHashArray(stream, value.m_beliefAnalyzers.get().data(),
                            GameCore::Definitions::GetBeliefDefinitions());
        stream << value.m_managedContracts;
        stream << value.m_religiousUnitContract;
        stream << value.m_onlyConvertOwnCities;
        stream << value.m_conversionInfo;
        WriteIndexHashArray(stream, value.m_yieldPriorityBoost.get().data(),
                            GameCore::Definitions::GetYieldDefinitions());
    }
    return stream;
}

// Linux XP2 RVA 0x2171b50
IStream& operator>>(IStream& stream, GameCore::AI::Religious& value) {
    int version;
    stream >> version;
    stream >> value.m_isInitialized;
    if (value.m_isInitialized.get()) {
        unsigned int playerId;
        stream >> playerId;
        value.m_player = &GameCore::Context::Globals::GetPlayer(static_cast<GameCore::PlayerTypes>(playerId));
        value.Initialize(value.m_player);
        value.m_favoredReligion = static_cast<GameCore::ReligionTypes>(
            ReadHashToIndex(stream, GameCore::Definitions::GetReligionDefinitions()));
        stream >> value.m_isReligionComplete;
        ReadIndexHashArrayVersioned(stream, value.m_beliefAnalyzers.edit().data(),
                                    GameCore::Definitions::GetBeliefDefinitions(), version, 3,
                                    GameCore::AI::BeliefAnalysis());
        if (version <= 2) {
            stream >> value.m_beliefAnalyzers;
        }
        value.InitializeBeliefAnalyzers();
        stream >> value.m_managedContracts;
        ReadVersioned(stream, value.m_religiousUnitContract, version, 4, value.m_religiousUnitContract);
        ReadVersioned(stream, value.m_onlyConvertOwnCities, version, 2, false);
        ReadVersioned(stream, value.m_conversionInfo, version, 5, value.m_conversionInfo);
        ReadIndexHashArrayVersioned(stream, value.m_yieldPriorityBoost.edit().data(),
                                    GameCore::Definitions::GetYieldDefinitions(), version, 6, GameCore::FixedPoint(0));
    }
    return stream;
}

} // namespace Serialization

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_RELIGIOUS_CONVERT_EMPIRE;

extern YieldTypes YIELD_FAITH;
extern PseudoYieldTypes PSEUDOYIELD_UNIT_RELIGIOUS;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2172470
Religious::Religious()
    : m_syncArchive(*this, AutoVariableString("AI::Religious"), AutoVariable::GetSyncManager()),
      m_player(nullptr),
      m_isInitialized("m_isInitialized", m_syncArchive, false, false),
      m_priority("m_priority", m_syncArchive, static_cast<Control::ControlPriority>(2), false),
      m_favoredReligion("m_favoredReligion", m_syncArchive, static_cast<GameCore::ReligionTypes>(-1), false),
      m_mustFoundPantheon("m_mustFoundPantheon", m_syncArchive, false, false),
      m_isReligionComplete("m_isReligionComplete", m_syncArchive, false, false),
      m_onlyConvertOwnCities("m_onlyConvertOwnCities", m_syncArchive, false, false),
      m_yieldPriorityBoost("m_yieldPriorityBoost", m_syncArchive),
      m_beliefAnalyzers("m_beliefAnalyzers", m_syncArchive),
      m_managedContracts("m_managedContracts", m_syncArchive),
      m_religiousUnitContract("m_religiousUnitContract", m_syncArchive),
      m_conversionInfo("m_conversionInfo", m_syncArchive),
      m_jobAnalyzer(),
      m_startTurnSignal(),
      m_turnActivatedSignal(),
      m_doTurnSignal(),
      m_offTurnSignal(),
      m_religionCreatedSignal(),
      m_religiousBeliefAddedSignal(),
      m_religionFoundedSignal(),
      m_receivedContractSignal(),
      m_getEfficiencySignal(),
      m_doneOffTurn(false) {
    m_syncArchive.SetDebugFullPayloadDeltaUnion(true);
}

// Linux XP2 RVA 0x2171d60
bool Religious::Initialize(GameCore::Player::Instance* player) {
    Context::Globals::GetLogging()->SetLogFileName(
        AI_RELIGIOUS_LOGGING, L"AI_Religious.csv", 0,
        "Game Turn, Player, Belief, Score");
    GameCore::Interfaces::ILoggingManager1* logging = Context::Globals::GetLogging();
    logging->SetTypeEnabled(AI_RELIGIOUS_LOGGING,
                            Context::Globals::GetLogging()->IsEnabled(0x10b39140u));
    m_player = player;
    InitializeArchive();
    InitializeSignals();
    InitializeBeliefAnalyzers();
    m_favoredReligion = static_cast<GameCore::ReligionTypes>(-1);
    m_mustFoundPantheon = false;
    m_isReligionComplete = false;
    m_onlyConvertOwnCities = false;
    m_yieldPriorityBoost.edit().assign(
        Definitions::GetYieldDefinitions().GetCount(), GameCore::FixedPoint{0});
    m_isInitialized = true;
    return m_isInitialized.get();
}

// Linux XP2 RVA 0x2171ea0
void Religious::InitializeBeliefAnalyzers() {
    const unsigned int numBeliefs = Definitions::GetBeliefDefinitions().GetCount();
    m_beliefAnalyzers.edit().resize(numBeliefs);
    for (uint i = 0; i < numBeliefs; ++i)
        m_beliefAnalyzers.edit()[i].Initialize(static_cast<BeliefTypes>(i), m_player);
}

// Linux XP2 RVA 0x2172cb0
void Religious::InitializeSignals() {
    m_startTurnSignal = m_player->GetSignals().OnStartNewTurn.Subscribe(
        // Linux XP2 RVA 0x21762b0
        [this](const Control::ControlPriority&) {
            m_doneOffTurn = false;
            m_jobAnalyzer.ResetTurn();
            return true;
        });
    m_turnActivatedSignal = m_player->GetSignals().OnTurnActivate.Subscribe(
        Message::Slot(this, &Religious::DoTurnActivate));
    m_doTurnSignal = m_player->GetSignals().OnDoTurn.Subscribe(
        Message::Slot(this, &Religious::DoTurn));
    m_religionCreatedSignal = m_player->GetSignals().OnReligionCreated.Subscribe(
        Message::Slot(this, &Religious::OnReligionCreated));
    m_religiousBeliefAddedSignal = m_player->GetSignals().OnReligiousBeliefAdded.Subscribe(
        Message::Slot(this, &Religious::OnReligiousBeliefAdded));
    m_receivedContractSignal = m_player->GetSignals().OnReceivedNewContract.Subscribe(
        Message::Slot(this, &Religious::ReceiveContract));
    m_getEfficiencySignal = m_player->GetSignals().NeedsUnitEfficiency.Subscribe(
        Message::Slot(this, &Religious::ClaimedHeroes));
    m_religionFoundedSignal = Context::Globals::GetGame()->GetSignals().OnReligionFounded.Subscribe(
        Message::Slot(this, &Religious::OnReligionFounded));
    if (m_player->IsMajor()) {
        m_offTurnSignal = m_player->GetSignals().OnOffTurnProcessing.Subscribe(
            Message::Slot(this, &Religious::DoOffTurn));
    }
    m_jobAnalyzer.Initialize(m_beliefAnalyzers.edit());
}

// Linux XP2 RVA 0x2173190
void Religious::InitializePostLoad() {
    for (auto& handle : m_managedContracts.edit()) handle.InitializePostLoad();
}

// Linux XP2 RVA 0x21731e0
void Religious::Uninitialize() {
    m_beliefAnalyzers.edit().clear();
    m_managedContracts.edit().clear();
    m_religiousUnitContract.edit().Release();
    m_yieldPriorityBoost.edit().clear();
    if (m_isInitialized.get() && m_player) {
        m_player->GetSignals().OnStartNewTurn.Unsubscribe(m_startTurnSignal);
        m_player->GetSignals().OnOffTurnProcessing.Unsubscribe(m_offTurnSignal);
        m_player->GetSignals().OnTurnActivate.Unsubscribe(m_turnActivatedSignal);
        m_player->GetSignals().OnDoTurn.Unsubscribe(m_doTurnSignal);
        m_player->GetSignals().OnReceivedNewContract.Unsubscribe(m_receivedContractSignal);
        m_player->GetSignals().OnReligionCreated.Unsubscribe(m_religionCreatedSignal);
        m_player->GetSignals().OnReligiousBeliefAdded.Unsubscribe(m_religiousBeliefAddedSignal);
        m_player->GetSignals().NeedsUnitEfficiency.Unsubscribe(m_getEfficiencySignal);
    }
    Context::Globals::GetGame()->GetSignals().OnReligionFounded.Unsubscribe(m_religionFoundedSignal);
    m_conversionInfo.edit().clear();
    m_player = nullptr;
    m_isInitialized = false;
}

// Linux XP2 RVA 0x21733a0
GameCore::BeliefTypes Religious::ChoosePantheonBelief() const {
    GameCore::BeliefTypes bestBelief = static_cast<GameCore::BeliefTypes>(-1);
    GameCore::FixedPoint bestValue{0};
    const auto& definitions = Definitions::GetBeliefDefinitions();
    for (const auto& analysis : m_beliefAnalyzers.get()) {
        const auto* belief = definitions.At(static_cast<unsigned>(analysis.GetBelief()));
        const auto* beliefClass = belief->GetBeliefClassTypeReference();
        if (beliefClass->GetCollectionIndex() != 0 || analysis.IsTaken()) continue;
        const GameCore::FixedPoint bonus = analysis.GetBonus();
        if (bonus > bestValue || bestBelief == static_cast<GameCore::BeliefTypes>(-1)) {
            bestBelief = analysis.GetBelief();
            bestValue = analysis.GetBonus();
        }
    }
    return bestBelief;
}

// Linux XP2 RVA 0x21734a0
bool Religious::TryPurchaseUnit(GameCore::City::Instance* city, GameCore::UnitTypes unit,
                                GameCore::MilitaryFormationTypes /*formation*/) {
    bool purchasedUnit = false;
    auto& playerCities = m_player->EditCities();
    for (auto it = playerCities.Begin(); it != playerCities.End(); ++it) {
        if (city && &*it != city) continue;
        if (it->GetCityBuildAI().IsUnderThreat() &&
            Definitions::GetUnitDefinitions().At(static_cast<unsigned>(unit))->GetCombat() == 0) {
            continue;
        }
        if (Definitions::GetUnitDefinitions().At(static_cast<unsigned>(unit))->GetReligiousStrength() != 0 &&
            !it->GetGold().IsUnitFaithPurchaseEnabled(unit) &&
            (m_favoredReligion == static_cast<GameCore::ReligionTypes>(-1) ||
             it->GetReligion().GetMajorityReligion() != m_favoredReligion.get())) {
            continue;
        }
        GameCore::City::Commands::Request purchaseRequest;
        if (GameCore::City::Commands::Purchase::MakeRequest(
                unit, static_cast<GameCore::MilitaryFormationTypes>(0), it->GetLocation(),
                GameCore::YIELD_FAITH, &purchaseRequest) &&
            GameCore::City::Commands::Manager::Edit().CanStart(
                    &*it, nullptr, purchaseRequest, false, nullptr)) {
            GameCore::City::Commands::Manager::Edit().Start(&*it, nullptr, purchaseRequest);
            purchasedUnit = true;
            break;
        }
    }
    return purchasedUnit;
}

// Linux XP2 RVA 0x2173700
bool Religious::TryPurchaseBuilding(GameCore::City::Instance* city,
                                    GameCore::BuildingTypes building) {
    auto& playerCities = m_player->EditCities();
    for (auto it = playerCities.Begin(); it != playerCities.End(); ++it) {
        if (city && &*it != city) continue;
        if (it->GetReligion().GetMajorityReligion() == static_cast<GameCore::ReligionTypes>(-1)) continue;
        GameCore::City::Commands::Request purchaseRequest;
        if (GameCore::City::Commands::Purchase::MakeRequest(
                building, it->GetLocation(), GameCore::YIELD_FAITH, &purchaseRequest)) {
            if (GameCore::City::Commands::Manager::Edit().CanStart(
                    &*it, nullptr, purchaseRequest, false, nullptr)) {
                GameCore::City::Commands::Manager::Edit().Start(&*it, nullptr, purchaseRequest);
                return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2173990
void Religious::DoTurnActivate(Control::ControlPriority priority, bool firstActivation) {
    if (priority != m_priority.get() || !firstActivation) return;
    Game::Religion& gameReligion = Game::Religion::Edit();
    if (m_mustFoundPantheon.get()) {
        gameReligion.FoundPantheon(m_player->GetID(), ChoosePantheonBelief());
        m_mustFoundPantheon = false;
    }

    if (!m_isReligionComplete.get()) {
        m_isReligionComplete = true;
        for (const auto& belief : m_beliefAnalyzers.get()) {
            if (!belief.IsTaken()) {
                m_isReligionComplete = false;
                break;
            }
        }
    }

    auto& contracts = m_managedContracts.edit();
    auto removed = std::remove_if(m_managedContracts.edit().begin(),
        m_managedContracts.edit().end(),
        [this](const Control::Handle& handle) {
            return !handle.get() ||
                handle->GetProgress() != Control::Contract::ContractProgress::CP_ACCEPTED ||
                !handle->Validate(*this);
        });
    contracts.erase(removed, m_managedContracts.edit().end());
    std::for_each(m_managedContracts.edit().begin(), m_managedContracts.edit().end(),
        [this](Control::Handle& handle) {
            if (handle.get()) handle->Update(*this);
        });
    std::stable_sort(m_managedContracts.edit().begin(), m_managedContracts.edit().end(),
        [](const Control::Handle& first, const Control::Handle& second) {
            return first->GetPresentValue() > second->GetPresentValue();
        });

    const bool isHuman = m_player->IsHuman();
    if (!isHuman) {
        for (auto& handle : m_managedContracts.edit()) {
            handle->Execute(*this);
        }
    }

    Game::ReligionData* founded = gameReligion.GetReligionCreatedByPlayer(m_player->GetID());
    if (founded) {
        m_favoredReligion = gameReligion.GetReligionCreatedByPlayer(m_player->GetID())->m_eReligion;
    } else if (m_player->GetReligion().GainsFounderBeliefOfMajorityReligion()) {
        m_onlyConvertOwnCities = true;
        const GameCore::ReligionTypes majority = m_player->GetReligion().GetReligionInMajorityOfCities();
        if (majority != static_cast<GameCore::ReligionTypes>(-1)) {
            m_favoredReligion = majority;
        } else {
            const Game::Religion& religionManager = Game::Religion::Get();
            GameCore::ReligionTypes bestReligion = static_cast<GameCore::ReligionTypes>(-1);
            const int threshold = static_cast<int>(std::ceil(
                static_cast<float>(Player::Manager::GetInstance().GetWasEverAliveMajorsCount()) *
                2.0f / 3.0f));
            int bestCities = 0;
            for (const auto& religion : religionManager.GetReligions()) {
                const int citiesFollowing = Context::Globals::GetPlayer(religion.m_eFounder)
                    .GetStats().GetNumCitiesFollowingReligion(true);
                if (citiesFollowing >= threshold && citiesFollowing > bestCities) {
                    bestCities = citiesFollowing;
                    bestReligion = religion.m_eReligion;
                }
            }
            if (bestReligion != static_cast<GameCore::ReligionTypes>(-1)) m_favoredReligion = bestReligion;
        }
    }

    if (!m_player->IsBarbarian() && !m_player->IsHuman()) {
        auto& units = m_player->EditUnits();
        auto it = units.begin();
        const auto end = units.end();
        for (; it != end; ++it) {
            Unit::Instance* unit = &*it;
            if (unit->GetReligion().GetReligiousStrength() > 0 &&
                unit->GetReligion().GetReligionType() != m_favoredReligion.get()) {
                Unit::Commands::Request request;
                request.eCommand = Unit::Commands::Delete::GetCommandType();
                if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr)) {
                    Unit::Commands::Manager::Edit().Start(unit, request);
                }
            }
        }
    }
    CalculateMissionaryMoves();
    PurchaseGreatPeople();
    LogBeliefAnalyzers();
}

// Linux XP2 RVA 0x2173ee0
bool Religious::DoTurn(Control::ControlPriority priority) {
    if (priority != m_priority.get()) return true;
    m_yieldPriorityBoost.edit()[5] = 0;
    if (m_player->IsHuman() || !m_player->IsMajor()) return true;

    if (m_religiousUnitContract.edit().get()) {
        m_religiousUnitContract.edit()->CancelContract();
        m_religiousUnitContract.edit().Release();
    }

    GameCore::UnitTypes bestReligiousUnit = static_cast<GameCore::UnitTypes>(-1);
    GameCore::FixedPoint bestPresentValue{0};
    bool bestUnitIsHero = false;
    const Game::HeroesManager& heroes = Game::HeroesManager::Get();
    const auto& unitDefinitions = Definitions::GetUnitDefinitions();
    for (auto* const& unitDefinition : unitDefinitions) {
        const GameCore::UnitTypes unitType = static_cast<GameCore::UnitTypes>(
            unitDefinition->GetCollectionIndex());
        if (unitDefinition->GetPseudoYieldReference() &&
            unitDefinition->GetPseudoYieldReference()->GetCollectionIndex() ==
                static_cast<unsigned>(GameCore::PSEUDOYIELD_UNIT_RELIGIOUS) &&
            m_favoredReligion != static_cast<GameCore::ReligionTypes>(-1)) {
            const int unitCost = m_player->GetUnits().GetCost(unitType);
            const GameCore::FixedPoint unitFaithValue = ValueManager::NormalizeYields(
                GameCore::FixedPoint{unitCost}, GameCore::YIELD_FAITH, nullptr);
            const GameCore::FixedPoint faithAvailable = m_player->GetReligion().GetFaithBalance();
            for (const City::Instance& city : m_player->GetCities().GetList()) {
                const GameCore::FixedPoint presentValue = city.GetCityBuildAI().PresentValueOf(
                    static_cast<GameCore::UnitTypes>(unitDefinition->GetCollectionIndex()));
                if (city.GetBuildQueue().CanTrain(unitType, true, nullptr,
                                                  static_cast<GameCore::MilitaryFormationTypes>(0), false, false) &&
                    (presentValue > unitFaithValue ||
                     faithAvailable >= GameCore::FixedPoint{unitCost * 2}) &&
                    (presentValue > bestPresentValue || bestReligiousUnit == static_cast<GameCore::UnitTypes>(-1)) &&
                    !bestUnitIsHero) {
                    bestReligiousUnit = static_cast<GameCore::UnitTypes>(unitDefinition->GetCollectionIndex());
                    bestPresentValue = presentValue;
                }
            }
        }

        if (static_cast<int>(Game::HeroesManager::GetUnitHeroClassType(unitType)) != -1) {
            for (const City::Instance& city : m_player->GetCities().GetList()) {
                if (!heroes.CanTrain(city, unitType, false, nullptr)) continue;
                const int unitCost = m_player->GetUnits().GetCost(unitType);
                const GameCore::FixedPoint unitFaithCost = ValueManager::NormalizeYields(
                    GameCore::FixedPoint{unitCost}, GameCore::YIELD_FAITH, nullptr);
                const GameCore::FixedPoint faithAvailable = m_player->GetReligion().GetFaithBalance();
                if (faithAvailable >= GameCore::FixedPoint{unitCost} &&
                    (unitFaithCost > bestPresentValue || bestReligiousUnit == static_cast<GameCore::UnitTypes>(-1) ||
                     !bestUnitIsHero)) {
                    bestReligiousUnit = static_cast<GameCore::UnitTypes>(unitDefinition->GetCollectionIndex());
                    bestPresentValue = unitFaithCost;
                    bestUnitIsHero = true;
                }
            }
        }
    }

    if (bestReligiousUnit != static_cast<GameCore::UnitTypes>(-1)) {
        m_religiousUnitContract =
            Context::Globals::GetGame()->GetGlobalAi().GetControlFactory().CreateContract(
                Control::ContractType::CreateUnit);
        m_religiousUnitContract = m_religiousUnitContract.edit().As<Control::UnitRequestContract>()->Initialize(
            bestReligiousUnit, m_player->GetID(), static_cast<unsigned>(m_player->GetID()),
            m_priority.get(), bestPresentValue.AsInt(), UINT32_MAX, false);
        m_player->GetAiControlManager().SubmitContract(m_religiousUnitContract.edit());

        const int unitCost = m_player->GetUnits().GetCost(bestReligiousUnit);
        if (static_cast<int>(GameCore::YIELD_FAITH) < 0) return true;
        if (m_player->GetReligion().GetFaithBalance() > GameCore::FixedPoint{unitCost}) {
            m_yieldPriorityBoost.edit()[static_cast<int>(GameCore::YIELD_FAITH)] -=
                GameCore::FixedPoint{0.25f};
        }
        if (static_cast<int>(GameCore::YIELD_FAITH) < 0) return true;
        if (m_player->GetReligion().GetFaithYield() >
            GameCore::FixedPoint{static_cast<float>(unitCost) * 0.5f}) {
            m_yieldPriorityBoost.edit()[static_cast<int>(GameCore::YIELD_FAITH)] -=
                GameCore::FixedPoint{0.25f};
        }
    }
    return true;
}

// Linux XP2 RVA 0x2174670
void Religious::OnReligionCreated() {
    Context::Globals::GetGame()->GetGlobalAi().WaitForJobs();
    if (!m_player || m_player->IsHuman()) {
        return;
    }
    auto& gameReligion = Game::Religion::Edit();
    m_favoredReligion = static_cast<ReligionTypes>(-1);
    Context::Globals::GetGame()->GetGlobalAi();
    const LeaderTypes eLeader = GlobalAi::GetLeaderType(m_player);
    if (eLeader != static_cast<LeaderTypes>(-1)) {
        for (const auto& pReligion :
             Definitions::GetLeaderDefinitions().At(static_cast<uint>(eLeader))->GetReligionCollection()) {
            if (pReligion &&
                !gameReligion.GetReligion(static_cast<ReligionTypes>(pReligion->GetCollectionIndex()))) {
                m_favoredReligion = static_cast<ReligionTypes>(pReligion->GetCollectionIndex());
                gameReligion.FoundReligion(m_player->GetID(), m_favoredReligion.get(), nullptr);
            }
        }
    }
    if (m_favoredReligion == static_cast<ReligionTypes>(-1)) {
        const auto* pCivilization =
            Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(m_player->GetCivilizationType()));
        if (pCivilization) {
            for (const auto& pReligion : pCivilization->GetReligionCollection()) {
                if (pReligion &&
                    !gameReligion.GetReligion(static_cast<ReligionTypes>(pReligion->GetCollectionIndex()))) {
                    m_favoredReligion = static_cast<ReligionTypes>(pReligion->GetCollectionIndex());
                    gameReligion.FoundReligion(m_player->GetID(), m_favoredReligion.get(), nullptr);
                }
            }
        }
    }
    if (m_favoredReligion == static_cast<ReligionTypes>(-1)) {
        const auto& religions = Definitions::GetReligionDefinitions();
        Utilities::WeightedVector<ReligionTypes, 1> choices;
        for (const auto& pReligion : religions) {
            if (pReligion->GetCollectionIndex() != 0 && !pReligion->IsRequiresCustomName() &&
                !gameReligion.GetReligion(static_cast<ReligionTypes>(pReligion->GetCollectionIndex()))) {
                choices.push_back(static_cast<ReligionTypes>(pReligion->GetCollectionIndex()), 1);
            }
        }
        if (choices.size() > 0) {
            Random::RandomNumberDelegate random =
                fastdelegate::MakeDelegate(Context::Globals::GetGame(), &Game::Instance::GetRandNum);
            m_favoredReligion = choices.ChooseAtRandom(&random, "Random Religion Choice");
            gameReligion.FoundReligion(m_player->GetID(), m_favoredReligion.get(), nullptr);
        }
    }
    const int iBeliefs = m_player->GetReligion().GetNumBeliefsEarned();
    for (int i = 1; i < iBeliefs; ++i) {
        OnReligiousBeliefAdded();
    }
}

// Linux XP2 RVA 0x2174a00
void Religious::OnReligiousBeliefAdded() {
    if (!m_player || m_player->IsHuman()) {
        return;
    }
    auto& gameReligion = Game::Religion::Edit();
    const ReligionTypes eReligion = m_player->GetReligion().GetReligionTypeCreated();
    Definitions::GetBeliefDefinitions();
    BeliefTypes eBestBelief = static_cast<BeliefTypes>(-1);
    GameCore::FixedPoint xBestBonus(0);
    bool bFoundFollowerBelief = false;
    for (const auto& analysis : m_beliefAnalyzers.get()) {
        const bool bFollowerBelief = analysis.GetBeliefClass() == static_cast<BeliefClassTypes>(1);
        if (analysis.IsTaken() || analysis.GetBeliefClass() == static_cast<BeliefClassTypes>(0)) {
            continue;
        }
        const bool bBetter = analysis.GetBonus() > xBestBonus;
        if ((eBestBelief == static_cast<BeliefTypes>(-1) || bBetter || (!bFoundFollowerBelief && bFollowerBelief)) &&
            gameReligion.IsNewTypeForReligion(analysis.GetBelief(), eReligion) &&
            (!bFoundFollowerBelief || bFollowerBelief)) {
            eBestBelief = analysis.GetBelief();
            xBestBonus = analysis.GetBonus();
            bFoundFollowerBelief = bFollowerBelief;
        }
    }
    if (eBestBelief != static_cast<BeliefTypes>(-1)) {
        gameReligion.AddBelief(m_player->GetID(), eBestBelief);
    }
}

// Linux XP2 RVA 0x2174bb0
bool Religious::ReceiveContract(GameCore::AI::Control::Handle & contract) {
    if (contract->Validate(*this)) {
        m_managedContracts.edit().push_back(contract);
        contract->LogContract<Religious>(Context::Globals::GetLogging()->GetLogFile(0xcbf885ac), *this);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2174cc0
GameCore::AI::OffTurnProcessingStatus Religious::DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue) {
    if (m_doneOffTurn || !m_player->GetGrandStrategicAI().GetUnitProduction().IsReady()) {
        return OffTurnProcessingStatus::NOT_PROCESSED;
    }
    if (!m_player->GetResearchAI().HasAnalyzedTechTree() || !m_player->GetCultureAI().HasAnalyzedCivicTree()) {
        return OffTurnProcessingStatus::PROCESSED_CONTINUE;
    }
    const auto* pPlayer = m_player;
    for (const auto& city : pPlayer->GetCities().GetList()) {
        if (!city.GetCityBuildAI().HasAnalyzedSurroundings()) {
            return OffTurnProcessingStatus::PROCESSED_CONTINUE;
        }
    }
    m_doneOffTurn = true;
    auto& globalAi = Context::Globals::GetGame()->GetGlobalAi();
    globalAi.SubmitJob(m_jobAnalyzer, "Belief Analysis");
    globalAi.RunJobs();

    m_conversionInfo.edit().clear();
    if (m_favoredReligion != static_cast<ReligionTypes>(-1)) {
        const auto& gameReligion = Game::Religion::Get();
        const PlotCoord holyCity = m_player->GetReligion().GetHolyCity()
                                       ? m_player->GetReligion().GetHolyCity()->GetLocation()
                                       : PlotCoord();
        const auto& knownCities = m_player->GetTargets().GetKnowledgeBase().GetKnownCities();
        m_conversionInfo.edit().reserve(knownCities.size());
        bool bHasHolyCityBonus = false;
        for (const auto& unit : m_player->GetUnits()) {
            if (unit.GetCombatModifiers().GetNumberHolyCitiesCombatModifier() > 0) {
                bHasHolyCityBonus = true;
                break;
            }
        }
        CityReligionAnalysis analysis;
        for (const auto& knownCity : knownCities) {
            if (knownCity.TimeSinceSeen() > 1) {
                continue;
            }
            const auto* pCity = City::CManager::GetCity(knownCity.GetId());
            if (!pCity || !pCity->GetReligion().CanConvert()) {
                continue;
            }
            if (m_player->GetDiplomacy().IsPromiseMade(knownCity.GetOwner(), PromiseTypes::PROMISE_DONT_CONVERT_MY_CITIES, nullptr, nullptr, nullptr)) {
                continue;
            }
            if (m_player->GetDiplomacy().HasPermanentAlliance(pCity->GetOwner()) &&
                gameReligion.GetReligionCreatedByPlayer(pCity->GetOwner())) {
                continue;
            }
            analysis.CityId = knownCity.GetId();
            analysis.Location = knownCity.GetLocation();
            analysis.ReachableLocation = knownCity.GetLocation();
            if (m_player->GetDiplomacy().IsAtWarWith(pCity->GetOwner())) {
                analysis.ReachableLocation.SetInvalid();
            }
            analysis.ConversionScore = 0;
            analysis.StrengthNeededForMajority = 0;
            analysis.CommittedConversionScore = 0;
            analysis.AssignedUnits.clear();
            const auto& cityReligion = pCity->GetReligion();
            analysis.AlreadyConverted = cityReligion.GetMajorityReligion() == m_favoredReligion.get();
            const ReligionTypes eMajority = cityReligion.GetMajorityReligion();
            bool bIsHolyCity = false;
            if (bHasHolyCityBonus && eMajority != static_cast<ReligionTypes>(-1)) {
                for (const auto& religion : Game::Religion::Get().GetReligions()) {
                    if (religion.m_kHolyCityCoord == analysis.Location) {
                        bIsHolyCity = true;
                        break;
                    }
                }
            }
            m_conversionInfo.edit().push_back(analysis);
            auto& conversion = m_conversionInfo.edit().back();
            auto& xScore = conversion.ConversionScore;
            if (analysis.AlreadyConverted) {
                if (pCity->GetOwner() == m_player->GetID() &&
                    pCity->GetPopulation() - cityReligion.GetNumFollowers(m_favoredReligion.get()) >
                        cityReligion.GetNumFollowers(static_cast<ReligionTypes>(-1))) {
                    xScore = 20;
                    if (pCity->GetLocation() == holyCity) {
                        xScore *= 10;
                    }
                }
                continue;
            }
            const GameCore::FixedPoint xPressure = cityReligion.PressureNeededForMajority(m_favoredReligion.get());
            m_conversionInfo.edit().back().StrengthNeededForMajority = xPressure;
            xScore = std::max(300 - xPressure.AsInt(), 50);
            if (pCity->GetOwner() == m_player->GetID()) {
                xScore *= 5;
            } else if (m_onlyConvertOwnCities.get()) {
                xScore = 0;
            } else if (!gameReligion.GetReligionCreatedByPlayer(pCity->GetOwner())) {
                xScore *= 3;
            }
            if (cityReligion.GetMajorityReligion() == static_cast<ReligionTypes>(-1)) {
                xScore *= 2;
            }
            if (pCity->GetLocation() == holyCity) {
                xScore *= 10;
            }
            if (bIsHolyCity) {
                xScore *= 5;
            }
            if (Player::Manager::GetInstance().IsMajor(pCity->GetOwner()) &&
                Player::Manager::GetInstance().GetPlayer(pCity->GetOwner()).GetReligion().GetReligionInMajorityOfCities() !=
                    m_favoredReligion.get()) {
                xScore = ValueManager::NormalizePseudoYields(xScore, PSEUDOYIELD_RELIGIOUS_CONVERT_EMPIRE, m_player,
                                                             static_cast<PlayerTypes>(-1));
            }
            if (m_player->GetInfluence().GetDuplicateTokensWhenSameReligion() > 0 &&
                Player::Manager::GetInstance().GetPlayer(pCity->GetOwner()).IsMinor()) {
                xScore *= m_player->GetInfluence().GetDuplicateTokensWhenSameReligion() + 1;
            }
        }
        m_conversionInfo.edit().resize(m_conversionInfo.get().size());
    } else {
        const auto& knownCities = m_player->GetTargets().GetKnowledgeBase().GetKnownCities();
        m_conversionInfo.edit().reserve(knownCities.size());
        CityReligionAnalysis analysis;
        for (const auto& knownCity : knownCities) {
            if (knownCity.TimeSinceSeen() > 1) {
                continue;
            }
            const auto* pCity = City::CManager::GetCity(knownCity.GetId());
            if (!pCity || pCity->GetOwner() == m_player->GetID() ||
                m_player->GetDiplomacy().HasPermanentAlliance(pCity->GetOwner())) {
                continue;
            }
            analysis.CityId = knownCity.GetId();
            analysis.Location = knownCity.GetLocation();
            analysis.ReachableLocation = knownCity.GetLocation();
            analysis.ConversionScore = 0;
            analysis.StrengthNeededForMajority = 0;
            analysis.CommittedConversionScore = 0;
            analysis.AssignedUnits.clear();
            m_conversionInfo.edit().push_back(analysis);
            auto& converted = m_conversionInfo.edit().back();
            converted.ConversionScore = GameCore::FixedPoint(100) - pCity->GetCulturalIdentity().GetLoyalty();
            if (m_player->GetDiplomacy().IsAtWarWith(pCity->GetOwner())) {
                converted.ConversionScore *= 1.5f;
            }
        }
        m_conversionInfo.edit().resize(m_conversionInfo.get().size());
    }
    return shouldContinue();
}

// Linux XP2 RVA 0x21758a0
void Religious::CalculateMissionaryMoves() {
    ::Types::Vector<const Unit::Instance*, ::Types::LinearAlloc::Default<1, 0>> religiousUnits;
    religiousUnits.reserve(m_player->GetUnits().GetCount());
    for (const Unit::Instance& unit : m_player->GetUnits()) {
        if (unit.GetReligion().GetReligiousStrength() > 0 || unit.GetActionCharges() > 0) {
            religiousUnits.push_back(&unit);
        }
    }

    auto& conversionInfo = m_conversionInfo.edit();
    const Map::IInstance* map = Context::Globals::GetMap();
    const GameCore::PlayerTypes player = m_player->GetID();
    using GENERALIZEDASSIGNMENT_ALGORITHM::IntVector;

    // Linux XP2 RVA 0x2176440
    auto profit = [&religiousUnits, &conversionInfo, player, map](
        unsigned unitIdx, unsigned cityIdx, int oldCity) -> unsigned {
        const Unit::Instance* const& unit = religiousUnits[unitIdx];
        const auto& city = conversionInfo[cityIdx];
        if (city.ReachableLocation.IsValid() &&
            !(unit->GetReligion().IsNoForeignSpread() && city.CityId.GetPlayer() != player)) {
            if (unit->GetActionCharges() > 0) {
                if (city.CityId.GetOwner() == player) return 0;
                return static_cast<unsigned>(city.ConversionScore.AsInt() -
                    map->GetPlotDistance(unit->GetLocation(), city.ReachableLocation));
            }
        } else {
            if (unit->GetActionCharges() <= 0) return 0;
            if (city.CityId.GetOwner() == player) return 0;
            return static_cast<unsigned>(city.ConversionScore.AsInt() -
                map->GetPlotDistance(unit->GetLocation(), city.ReachableLocation));
        }
        GameCore::FixedPoint score = city.ConversionScore;
        const GameCore::FixedPoint& committedScore = city.CommittedConversionScore;
        const int strength = unit->GetReligion().GetReligiousStrength();
        if (committedScore + GameCore::FixedPoint{strength} >=
            city.StrengthNeededForMajority) {
            score *= GameCore::FixedPoint{3};
        }
        if (oldCity >= 0) score -= GameCore::FixedPoint{10};
        if (!unit->CanAttack() && city.CityId.GetPlayer() != player) {
            score -= GameCore::FixedPoint{10};
        }
        const int distance = map->GetPlotDistance(unit->GetLocation(), city.ReachableLocation);
        score -= GameCore::FixedPoint{distance};
        score -= GameCore::FixedPoint{static_cast<int>(std::floor(distance / 15)) * 5};
        return static_cast<unsigned>(score.AsInt());
    };

    // Linux XP2 RVA 0x2176760
    auto unitWeight = [&religiousUnits](unsigned unitIdx, unsigned) -> unsigned {
        return static_cast<unsigned>(religiousUnits[unitIdx]->GetReligion().GetReligiousStrength());
    };

    // Linux XP2 RVA 0x2176850
    auto cityCapacity = [&conversionInfo](unsigned cityIdx) -> unsigned {
        return std::min(500, std::max(100, conversionInfo[cityIdx].StrengthNeededForMajority.AsInt() * 2));
    };

    // Linux XP2 RVA 0x2176970
    auto assign = [&religiousUnits, &conversionInfo](unsigned unitIdx, int newCity,
                                                    int oldCity, int) -> int {
        const Unit::Instance* const& unit = religiousUnits[unitIdx];
        if (oldCity >= 0) {
            CityReligionAnalysis& cityInfo =
                conversionInfo[oldCity];
            cityInfo.CommittedConversionScore -= GameCore::FixedPoint(unit->GetReligion().GetReligiousStrength());
        }
        CityReligionAnalysis& cityInfo = conversionInfo[newCity];
        cityInfo.CommittedConversionScore += GameCore::FixedPoint(unit->GetReligion().GetReligiousStrength());
        return -1;
    };

    // Linux XP2 RVA 0x2176b80
    auto knapsack = [&religiousUnits](IntVector weights, IntVector profits, unsigned capacity) -> IntVector {
        struct MissionaryAssignment {
            GameCore::IDType unitId;
            int runningWeight;
            int runningProfit;
            MissionaryAssignment() noexcept : unitId(UINT32_MAX), runningWeight(0), runningProfit(0) {}
            MissionaryAssignment operator+(const MissionaryAssignment& rhs) const {
                MissionaryAssignment result;
                result.runningWeight = runningWeight + rhs.runningWeight;
                result.runningProfit = runningProfit + rhs.runningProfit;
                return result;
            }
            bool operator>(const MissionaryAssignment& rhs) const {
                return runningProfit > rhs.runningProfit;
            }
        };
        ::Types::Vector<MissionaryAssignment, ::Types::LinearAlloc::Default<1, 0>> items(
            religiousUnits.size());
        for (std::size_t i = 0; i < religiousUnits.size(); ++i) {
            items[i].unitId = religiousUnits[i]->GetID();
            items[i].runningWeight = weights[static_cast<unsigned>(i)];
            items[i].runningProfit = profits[static_cast<unsigned>(i)];
        }
        auto getWeight = [](const MissionaryAssignment& item) { return item.runningWeight; };
        auto cmpGreater = [](const MissionaryAssignment& first, const MissionaryAssignment& second) {
            return first > second;
        };
        auto chosenEnd = BOUNDEDKNAPSACK_ALGORITHM::bounded_knapsack(
            items.begin(), items.end(), capacity, cmpGreater, getWeight);
        IntVector result;
        result.assign(static_cast<unsigned>(weights.size()), 0);
        int rank = 1;
        for (auto it = items.begin(); it != chosenEnd; ++it) {
            auto found = std::find_if(religiousUnits.begin(), religiousUnits.end(),
                [&id = it->unitId](const Unit::Instance* unit) { return unit->GetID() == id; });
            int index = static_cast<int>(found - religiousUnits.begin());
            const int nextRank = rank + 1;
            result[static_cast<unsigned>(index)] = rank;
            rank = nextRank;
        }
        return result;
    };

    // Linux XP2 RVA 0x2176330
    auto setup = [](IntVector&) {};

    IntVector assignments = GENERALIZEDASSIGNMENT_ALGORITHM::generalized_assignment(
        static_cast<unsigned>(religiousUnits.size()), static_cast<unsigned>(conversionInfo.size()),
        setup, profit, unitWeight, cityCapacity, assign, knapsack, 1u);
    for (unsigned i = 0; i < assignments.size(); ++i) {
        if (assignments[i] >= 0) {
            conversionInfo[assignments[i]].AssignedUnits.push_back(
                religiousUnits[i]->GetID());
        }
    }
}

// Linux XP2 RVA 0x2175d90
void Religious::PurchaseGreatPeople() {
    if (m_player->IsHuman()) return;
    const auto& greatPeople = Definitions::GetGreatPersonClassDefinitions();
    const Game::GreatPeople& timeline = Game::GreatPeople::Get();
    GameCore::FixedPoint bestCost{-1};
    const GameCore::FixedPoint faithAvailable = m_player->GetReligion().GetFaithBalance();
    GameCore::GreatPersonIndividualTypes bestGreatPerson = static_cast<GameCore::GreatPersonIndividualTypes>(-1);
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>> possibleUseSpots;
    for (auto* const& greatPersonClass : greatPeople) {
        const auto classType = static_cast<GameCore::GreatPersonClassTypes>(
            greatPersonClass->GetCollectionIndex());
        const auto individual = timeline.GetAvailablePersonByClass(classType);
        if (individual != static_cast<GameCore::GreatPersonIndividualTypes>(-1) &&
            timeline.CanPatronizePerson(m_player->GetID(), individual, GameCore::YIELD_FAITH)) {
            const GameCore::FixedPoint patronCost{
                timeline.GetPatronizeCost(m_player->GetID(), individual, GameCore::YIELD_FAITH)};
            if ((bestCost < GameCore::FixedPoint{0} || patronCost < bestCost) &&
                faithAvailable > patronCost) {
                possibleUseSpots.clear();
                Unit::GreatPerson::GetActivationPlots(individual, m_player->GetID(), possibleUseSpots);
                if (possibleUseSpots.size() > 0) {
                    bestCost = patronCost;
                    bestGreatPerson = individual;
                }
            }
        }
    }
    if (bestGreatPerson == static_cast<GameCore::GreatPersonIndividualTypes>(-1)) return;

    Player::Operations::Request patronRequest;
    Player::Operations::ParameterMap gpData;
    gpData.SetVariant(0x385fc342u, static_cast<int>(bestGreatPerson));
    gpData.SetVariant(0x2b8aba02u, static_cast<int>(GameCore::YIELD_FAITH));
    Player::Operations::Manager::MakeRequest(
        m_player->GetID(), Player::Operations::Types::PATRONIZE_GREAT_PERSON,
        gpData, &patronRequest);
    if (Player::Operations::Manager::CanStart(m_player->GetID(), patronRequest, false, nullptr)) {
        Messages::PlayerOperation patronOp(m_player->GetID(), patronRequest);
        patronOp.Execute();
    }
}

// Linux XP2 RVA 0x21760c0
void Religious::LogBeliefAnalyzers() {
    const int iTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    const PlayerTypes ePlayer = m_player->GetID();
    auto* pLog = Context::Globals::GetLogging()->GetLogFile(0x239efebdu);
    if (!pLog) {
        return;
    }
    for (const auto& analysis : m_beliefAnalyzers.get()) {
        const auto* pBelief = Definitions::GetBeliefDefinitions().At(static_cast<uint>(analysis.GetBelief()));
        if (pBelief) {
            pLog->Message("%d, %d, %s, %3.1f", iTurn, ePlayer, pBelief->GetBeliefType(),
                          analysis.GetBonus().AsFloat());
        }
    }
}

// Linux XP2 RVA 0x21738a0
GameCore::PlayerTypes Religious::GetOwner() const {
    return m_player->GetID();
}

// Linux XP2 RVA 0x21738b0
GameCore::PlotCoord Religious::GetBestCityForMissionary(
    const GameCore::Unit::Instance* missionary) const {
    const GameCore::IDType unitId = missionary->GetID();
    for (const auto& conversionInfo : m_conversionInfo.get()) {
        const auto assigned = std::find(conversionInfo.AssignedUnits.begin(),
                                        conversionInfo.AssignedUnits.end(), unitId);
        if (assigned != conversionInfo.AssignedUnits.end()) {
            return conversionInfo.ReachableLocation;
        }
    }
    return GameCore::PlotCoord{};
}

// Linux XP2 RVA 0x2174c80
void Religious::OnReligionFounded(GameCore::PlayerTypes founder, GameCore::ReligionTypes religion) {
    if (m_player->GetID() == founder) m_favoredReligion = religion;
}

} // namespace GameCore::AI

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::AI {
Religious::~Religious() = default;
}

// Linux XP2 RVA 0x2171ff0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::CityReligionAnalysis & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2171f70
AutoVariableString BeliefAnalysis::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("Belief %d, Player %d, Taken: %d, Value %3.1f",
        m_belief, m_player, m_isTaken, m_expectedBonusValue.AsFloat());
    return text;
}

// Linux XP2 RVA 0x2172040
AutoVariableString CityReligionAnalysis::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("City %d %d %d At: %i,%i (%i,%i), Priority: %i, Str Needed: %i, %s converted",
        CityId.GetOwner(), CityId.GetType(), CityId.GetID(), Location.x, Location.y,
        ReachableLocation.x, ReachableLocation.y, ConversionScore.AsInt(),
        StrengthNeededForMajority.AsInt(), (AlreadyConverted ? "Is" : "Not"));
    return text;
}

// Linux XP2 RVA 0x21723e0
BeliefAnalysisJob::BeliefAnalysisJob() : m_evaluations(nullptr), m_isUpdated(false) {}

// Linux XP2 RVA 0x2172410
void BeliefAnalysisJob::Initialize(::Types::Vector<GameCore::AI::BeliefAnalysis, ::Types::LinearAlloc::Default<1, 0> > & evaluations) { m_evaluations = &evaluations; }

// Linux XP2 RVA 0x2172c40
void Religious::InitializeArchive() {
    m_syncArchive.SetID(m_player->IsParticipant()
        ? Player::ComponentID{m_player->GetID(), 0, Player::ComponentID::AI_RELIGION}.GetBits()
        : UINT32_MAX);
}

// Linux XP2 RVA 0x2174c30
bool Religious::ClaimedHeroes(GameCore::UnitTypes unit) {
    const Game::HeroesManager& heroes = Game::HeroesManager::Get();
    const GameCore::HeroClassTypes heroType =
        static_cast<GameCore::HeroClassTypes>(Game::HeroesManager::GetUnitHeroClassType(unit));
    if (heroType != static_cast<GameCore::HeroClassTypes>(-1)) {
        if (heroes.GetHeroClaimPlayer(heroType) == m_player->GetID()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x21761c0
void Religious::PostAutoArchiveCreate(GameCore::Player::Instance * owner) {
    InitializeArchive();
    m_player = owner;
}

} // namespace GameCore::AI
