#include "CivTech/Libs/Types/Types_Vector.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/src/FAutoVariableArithmetic.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Contracts.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_Purchase.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_RangeAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveBuilding.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Delete.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Upgrade.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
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
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_BitField.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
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
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include "Reconstruction/auto/Serialization/Functions.inl"

#include <algorithm>

namespace GameCore { extern YieldTypes YIELD_GOLD; }

namespace GameCore::AI {

// Linux XP2 RVA 0x20a3c80
bool Economic::Initialize(GameCore::Player::Instance * player) {
    if (!m_Initialized) {
        m_player = player;
        InitArchive();
        if (GlobalAi::HasAiPersonality(player) && !player->IsBarbarian()) {
            const GameCore::LeaderTypes leader = GlobalAi::GetLeaderType(player);
            auto& savingListReader = Context::Globals::GetGame()->GetGlobalAi().GetSavingsHandler();
            if (leader != static_cast<GameCore::LeaderTypes>(-1)) {
                const auto* leaderDefinition = Definitions::GetLeaderDefinitions().At(
                    static_cast<unsigned>(leader));
                const char* leaderName = leaderDefinition->GetLeaderType();
                savingListReader.ExecuteLeaderQuery(m_savingWeights.edit(), leaderName,
                    player->GetCivilizationType(), player->GetHandicap());
            }
        }

        unsigned totalSavingWeight = 0;
        for (int weight : m_savingWeights.get())
            totalSavingWeight += static_cast<unsigned>(weight);
        m_totalSavingWeight = static_cast<int>(totalSavingWeight);
        m_savings.edit().assign(static_cast<unsigned>(m_savingWeights.get().size()), FixedPoint{0});
        std::fill(m_savings.edit().begin(), m_savings.edit().end(), 0);
        m_tradeManager.edit().Initialize(player, 0);
        m_currentBalance = 0;
        m_cityIncome = 0;
        m_religiousIncome = 0;
        m_diplomaticIncome = 0;
        m_percentageBonusesIncome = 0;
        m_cityExpenses = 0;
        m_turnsWithNegativeIncome = 0;
        m_yieldPriorityBoost.edit().assign(
            Definitions::GetYieldDefinitions().GetCount(), FixedPoint{0});
        if (!m_player->IsBarbarian()) InitializeSignals();
        m_Initialized = true;
    }
    return true;
}

// Linux XP2 RVA 0x20a4280
void Economic::InitializePostLoad() {
    for (auto& contract : m_managedContracts.edit()) contract.InitializePostLoad();
}

// Linux XP2 RVA 0x20a7470
bool Economic::ReceiveContract(GameCore::AI::Control::Handle & contract) {
    if (contract->Validate(*this)) {
        m_managedContracts.edit().push_back(contract);
        contract->LogContract<Economic>(Context::Globals::GetLogging()->GetLogFile(0xcbf885acu), *this);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x20a7440
GameCore::AI::OffTurnProcessingStatus Economic::DoOffTurn(
    GameCore::AI::ShouldContinueFunction shouldContinue) {
    if (!m_doneOffTurn) {
        m_doneOffTurn = true;
        AnalyzeIncome();
        return shouldContinue();
    }
    return OffTurnProcessingStatus::NOT_PROCESSED;
}

// Linux XP2 RVA 0x20a5850
bool Economic::CanAfford(GameCore::FixedPoint cost, SAVINGS_TYPE savings,
                         GameCore::FixedPoint maxSlushFundPercentage) const {
    const FixedPoint & savingsAccount = m_savings.get()[static_cast<int>(savings)];
    const FixedPoint minimum = (FixedPoint{1} - maxSlushFundPercentage) * cost;
    return savingsAccount >= minimum && m_savings.get()[static_cast<int>(savings)] +
               m_savings.get()[static_cast<int>(SAVINGS_TYPE::SLUSH_FUND)] >= cost;
}

// Linux XP2 RVA 0x20a5770
bool Economic::CanPurchasePlot(const GameCore::PlotCoord & location) const {
    if (!location.IsValid()) return false;
    for (const GameCore::City::Instance & city : m_player->GetCities().GetList()) {
        if (city.GetGold().GetPlotPurchaseCost(location, false) > 0) return true;
    }
    return false;
}

// Linux XP2 RVA 0x20a4390
void Economic::Uninitialize() {
    if (!m_Initialized) return;
    m_Initialized = false;
    m_syncArchive.SetID(UINT32_MAX);
    m_managedContracts.edit().clear();
    if (m_player) {
        m_player->GetSignals().OnTurnActivate.Unsubscribe(m_turnActivatedSignal);
        m_player->GetSignals().OnStartNewTurn.Unsubscribe(m_startTurnSignal);
        m_player->GetSignals().OnOffTurnProcessing.Unsubscribe(m_offTurnSignal);
        m_player->GetSignals().OnReceivedNewContract.Unsubscribe(m_receivedContractSignal);
        m_player->GetSignals().OnUnitCreated.Unsubscribe(m_newUnitCallback);
    }
    m_savingWeights.edit().clear();
    m_yieldPriorityBoost.edit().clear();
    m_tradeManager.edit().Uninitialize();
}

// Linux XP2 RVA 0x20a3110
void Economic::Write(Serialization::OStream & stream) const {
    unsigned version = 4;
    stream << version;
    GameCore::PlayerTypes owner = m_player->GetID();
    stream << owner;
    stream << m_currentBalance;
    stream << m_cityIncome;
    stream << m_religiousIncome;
    stream << m_diplomaticIncome;
    stream << m_percentageBonusesIncome;
    stream << m_cityExpenses;
    stream << m_turnsWithNegativeIncome;
    stream << m_totalSavingWeight;
    stream << m_savingWeights;
    stream << m_savings;
    Serialization::WriteIndexHashArray(stream, m_yieldPriorityBoost.get().data(),
                                       GameCore::Definitions::GetYieldDefinitions());
    stream << m_managedContracts;
    stream << m_tradeManager;
}

// Linux XP2 RVA 0x20a3260
void Economic::Read(Serialization::IStream & stream) {
    unsigned version;
    int owner;
    stream >> version;
    stream >> owner;
    stream >> m_currentBalance;
    stream >> m_cityIncome;
    Serialization::ReadVersioned(stream, m_religiousIncome.edit(), static_cast<int>(version),
                                 2, FixedPoint{0});
    Serialization::ReadVersioned(stream, m_diplomaticIncome.edit(), static_cast<int>(version),
                                 2, FixedPoint{0});
    Serialization::ReadVersioned(stream, m_percentageBonusesIncome.edit(), static_cast<int>(version),
                                 3, FixedPoint{0});
    stream >> m_cityExpenses;
    m_player = &Context::Globals::GetPlayer(static_cast<GameCore::PlayerTypes>(owner));
    if (!m_player->IsBarbarian()) InitializeSignals();
    InitArchive();
    stream >> m_turnsWithNegativeIncome;
    stream >> m_totalSavingWeight;
    stream >> m_savingWeights;
    stream >> m_savings;
    m_yieldPriorityBoost.edit().assign(
        GameCore::Definitions::GetYieldDefinitions().GetCount(), FixedPoint{0});
    Serialization::ReadIndexHashArrayVersioned(
        stream, m_yieldPriorityBoost.edit().data(), GameCore::Definitions::GetYieldDefinitions(),
        static_cast<int>(version), 4, FixedPoint{0});
    stream >> m_managedContracts;
    stream >> m_tradeManager;
    m_Initialized = true;
}

// Linux XP2 RVA 0x20a44b0
void Economic::AnalyzeIncome() {
    m_cityIncome = FixedPoint{0};
    m_religiousIncome = FixedPoint{0};
    m_diplomaticIncome = FixedPoint{0};
    m_percentageBonusesIncome = FixedPoint{0};
    m_cityExpenses = m_player->GetTreasury().GetTotalMaintenance();

    const GameCore::Player::Cities & cities = m_player->GetCities();
    for (auto it = cities.Begin(); it != cities.End(); ++it) {
        const GameCore::City::Instance & kCity = *it;
        m_cityIncome += kCity.GetYield(GameCore::YIELD_GOLD);
    }

    m_religiousIncome = m_player->GetReligion().GetYieldFromBeliefs(GameCore::YIELD_GOLD);
    m_diplomaticIncome = m_player->GetInfluence().GetYieldFromGivenTokens(GameCore::YIELD_GOLD) +
                         m_player->GetInfluence().GetYieldFromTributaries(GameCore::YIELD_GOLD);

    FixedPoint unmodifiedIncome =
        m_cityIncome + m_religiousIncome.get() + m_diplomaticIncome.get();
    FixedPoint percentBonusModifier =
        m_player->GetInfluence().GetYieldModifierFromTributaries(GameCore::YIELD_GOLD);
    percentBonusModifier += m_player->GetGreatPeoplePoints().GetYieldModifierFromEarnedGreatPeople(
        GameCore::YIELD_GOLD);
    m_percentageBonusesIncome = unmodifiedIncome * percentBonusModifier / FixedPoint{100};
}

// Linux XP2 RVA 0x20a47a0
bool Economic::TryPurchasePlot(const GameCore::PlotCoord & location) {
    FixedPoint & savedForPlots = m_savings.edit()[static_cast<int>(SAVINGS_TYPE::EXPANSION_SAVING)];
    FixedPoint & slushFund = m_savings.edit()[static_cast<int>(SAVINGS_TYPE::SLUSH_FUND)];
    FixedPoint oneQuarter{0.25f};

    GameCore::City::Instance * bestPurchaseCity = nullptr;
    int bestPurchasePrice = -1;
    for (GameCore::City::Instance & city : m_player->EditCities()) {
        int price = city.GetGold().GetPlotPurchaseCost(location, false);
        if (price > 0 && (bestPurchaseCity == nullptr || price < bestPurchasePrice)) {
            bestPurchasePrice = price;
            bestPurchaseCity = &city;
        }
    }

    if (bestPurchaseCity != nullptr &&
        savedForPlots >= oneQuarter * FixedPoint{bestPurchasePrice} &&
        (savedForPlots + slushFund).AsInt() >= bestPurchasePrice) {
        GameCore::City::Commands::Request purchaseRequest;
        if (GameCore::City::Commands::Purchase::MakeRequest(location, &purchaseRequest)) {
            if (GameCore::City::Commands::Manager::Edit().CanStart(
                    bestPurchaseCity, nullptr, purchaseRequest, false, nullptr)) {
                GameCore::City::Commands::Manager::Edit().Start(
                    bestPurchaseCity, nullptr, purchaseRequest);

                FixedPoint cost{bestPurchasePrice};
                slushFund -= cost - savedForPlots > FixedPoint{0}
                    ? cost - savedForPlots
                    : FixedPoint{0};
                savedForPlots = savedForPlots - cost > FixedPoint{0}
                    ? savedForPlots - cost
                    : FixedPoint{0};
                m_currentBalance -= cost;
                return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x20a69f0
void Economic::PurchasePlots() {
    FixedPoint & savedForPlots = m_savings.edit()[static_cast<int>(SAVINGS_TYPE::EXPANSION_SAVING)];
    FixedPoint & slushFund = m_savings.edit()[static_cast<int>(SAVINGS_TYPE::SLUSH_FUND)];
    FixedPoint oneHalf{0.5f};

    GameCore::Player::Cities & kPlayerCities = m_player->EditCities();
    for (auto it = kPlayerCities.Begin(); it != kPlayerCities.End(); ++it) {
        const GameCore::PlotCoord & plotToBuy = it->GetCityBuildAI().GetBestPlotToBuy();
        if (plotToBuy.IsValid()) {
            FixedPoint cost{it->GetGold().GetPlotPurchaseCost(plotToBuy, false)};
            if (cost >= FixedPoint{0} && savedForPlots + slushFund > cost &&
                savedForPlots > oneHalf * cost) {
                GameCore::City::Commands::Request purchaseRequest;
                if (GameCore::City::Commands::Purchase::MakeRequest(plotToBuy, &purchaseRequest) &&
                    GameCore::City::Commands::Manager::Edit().CanStart(
                        &*it, nullptr, purchaseRequest, false, nullptr)) {
                    GameCore::City::Commands::Manager::Edit().Start(&*it, nullptr, purchaseRequest);
                    slushFund -= cost - savedForPlots > FixedPoint{0}
                        ? cost - savedForPlots
                        : FixedPoint{0};
                    savedForPlots = savedForPlots - cost > FixedPoint{0}
                        ? savedForPlots - cost
                        : FixedPoint{0};
                    m_currentBalance -= cost;
                }
            }
        }
    }
}

// Linux XP2 RVA 0x20a5a90
void Economic::DoTurnActivate(GameCore::AI::Control::ControlPriority priority,
                              bool firstActivation) {
    if (priority != m_priority.get() || m_player->IsBarbarian() ||
        m_player->IsFreeCities() || !firstActivation) return;

    FixedPoint netIncome = m_player->GetTreasury().GetGoldBalance() - m_currentBalance.get();
    FixedPoint grossIncome = m_player->GetTreasury().GetLastIncome();

    if (firstActivation) {
        m_turnsWithNegativeIncome = netIncome < FixedPoint{0}
            ? m_turnsWithNegativeIncome + 1
            : 0;

        FixedPoint amountSaved{0};
        for (int i = 0; i < 4; ++i) {
            FixedPoint ratio{static_cast<float>(m_savingWeights.get()[i]) /
                             static_cast<float>(m_totalSavingWeight.get())};
            m_savings.edit()[i] += ratio * netIncome;
            amountSaved += ratio * netIncome;
            if (m_savings.get()[i] < FixedPoint{0}) {
                amountSaved -= m_savings.get()[i];
                m_savings.edit()[i] = 0;
            }
        }

        m_yieldPriorityBoost.edit()[static_cast<int>(GameCore::YIELD_GOLD)] = 0;
        if (grossIncome < FixedPoint{0}) {
            m_yieldPriorityBoost.edit()[static_cast<int>(GameCore::YIELD_GOLD)] =
                grossIncome * FixedPoint{-0.2f};
        }

        const int MAX_SAVINGS_FOR_PLOTS = 150;
        if (m_savings.get().at(static_cast<int>(SAVINGS_TYPE::EXPANSION_SAVING)) >
            FixedPoint{MAX_SAVINGS_FOR_PLOTS}) {
            m_savings.edit()[static_cast<int>(SAVINGS_TYPE::SLUSH_FUND)] +=
                m_savings.get().at(static_cast<int>(SAVINGS_TYPE::EXPANSION_SAVING)) -
                FixedPoint{MAX_SAVINGS_FOR_PLOTS};
            m_savings.edit()[static_cast<int>(SAVINGS_TYPE::EXPANSION_SAVING)] =
                MAX_SAVINGS_FOR_PLOTS;
        }

        const GameCore::Game::GreatPeople & greatPeople = GameCore::Game::GreatPeople::Get();
        bool greatPeopleLeft = false;
        for (const auto& greatPersonClass : GameCore::Definitions::GetGreatPersonClassDefinitions()) {
            const GameCore::GreatPersonClassTypes greatPersonClassType =
                static_cast<GameCore::GreatPersonClassTypes>(greatPersonClass->GetCollectionIndex());
            if (greatPeople.IsClassAvailable(greatPersonClassType)) {
                greatPeopleLeft = true;
                break;
            }
        }
        if (!greatPeopleLeft) {
            m_savings.edit()[static_cast<int>(SAVINGS_TYPE::SLUSH_FUND)] +=
                m_savings.get().at(static_cast<int>(SAVINGS_TYPE::GREAT_PERSON_SAVING));
            m_savings.edit()[static_cast<int>(SAVINGS_TYPE::GREAT_PERSON_SAVING)] = 0;
        }

        m_savings.edit()[static_cast<int>(SAVINGS_TYPE::SLUSH_FUND)] += netIncome - amountSaved;
        amountSaved = netIncome;
        if (m_savings.get()[static_cast<int>(SAVINGS_TYPE::SLUSH_FUND)] < FixedPoint{0}) {
            if (m_player->GetTreasury().GetGoldBalance() <= 0) {
                for (FixedPoint & account : m_savings.edit()) account = 0;
            } else {
                FixedPoint excess = -m_savings.get()[static_cast<int>(SAVINGS_TYPE::SLUSH_FUND)];
                m_savings.edit()[static_cast<int>(SAVINGS_TYPE::SLUSH_FUND)] = 0;
                for (FixedPoint & account : m_savings.edit()) {
                    FixedPoint deduction = std::min(account, excess);
                    account -= deduction;
                    excess -= deduction;
                }
            }
        }

        FixedPoint totalSaved{0};
        for (int i = 0; i < 4; ++i) totalSaved += m_savings.get()[i];
        m_currentBalance = m_player->GetTreasury().GetGoldBalance();
    }

    m_managedContracts.edit().erase(std::remove_if(
        m_managedContracts.edit().begin(), m_managedContracts.edit().end(),
        [this](const Control::Handle & contract) {
            if (contract == nullptr) return true;
            if (contract->GetProgress() != Control::Contract::ContractProgress::CP_ACCEPTED) return true;
            return !contract->Validate(*this);
        }), m_managedContracts.edit().end());
    std::stable_sort(m_managedContracts.edit().begin(), m_managedContracts.edit().end(),
        [](const Control::Handle & left, const Control::Handle & right) {
            return left->GetPriority() > right->GetPriority();
        });

    if (!m_player->IsHuman()) {
        for (Control::Handle & contract : m_managedContracts.edit()) {
            if (contract != nullptr && contract->Update(*this)) contract->Execute(*this);
        }

        PurchaseGreatPeople();
        PurchasePlots();
        PayOffTribes();

        if (netIncome < FixedPoint{0}) {
            FixedPoint unitMaintenanceNeeded{0};
            if (m_player->GetTreasury().GetGoldBalance() < netIncome * FixedPoint{-3}) {
                unitMaintenanceNeeded = netIncome * FixedPoint{-1};
            } else if (m_turnsWithNegativeIncome.get() >= 11) {
                unitMaintenanceNeeded = std::max(FixedPoint{1}, netIncome * FixedPoint{-20} /
                    m_player->GetTreasury().GetGoldBalance());
            }
            DestroyUnitsForMaintenance(unitMaintenanceNeeded);
            m_turnsWithNegativeIncome = 0;
        }
    }

    m_tradeManager.edit().ManageTradeRoutes(this);
}

// Linux XP2 RVA 0x20a3fe0
void Economic::InitializeSignals() {
    m_doneOffTurn = false;
    m_turnActivatedSignal = m_player->GetSignals().OnTurnActivate.Subscribe(
        Message::Slot(this, &Economic::DoTurnActivate));
    m_startTurnSignal = m_player->GetSignals().OnStartNewTurn.Subscribe(
        // Linux XP2 RVA 0x20a8440
        [this](const Control::ControlPriority&) {
            m_doneOffTurn = false;
            return true;
        });
    m_offTurnSignal = m_player->GetSignals().OnOffTurnProcessing.Subscribe(
        Message::Slot(this, &Economic::DoOffTurn));
    m_receivedContractSignal = m_player->GetSignals().OnReceivedNewContract.Subscribe(
        Message::Slot(this, &Economic::ReceiveContract));
    m_newUnitCallback = m_player->GetSignals().OnUnitCreated.Subscribe(
        // Linux XP2 RVA 0x20a8520
        [this](GameCore::Unit::Instance* unit) {
            m_tradeManager.edit().AddNewTradeUnit(unit);
        });
}

// Linux XP2 RVA 0x20a42d0
void Economic::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& handler = Context::Globals::GetGame()->GetGlobalAi().GetSavingsHandler();
    handler.ExecuteAgendaQuery(m_savingWeights.edit(), agenda, m_player->GetHandicap());
    unsigned total = 0;
    for (int weight : m_savingWeights.get()) total += static_cast<unsigned>(weight);
    m_totalSavingWeight = static_cast<int>(total);
}

// Linux XP2 RVA 0x20a5a60
GameCore::PlayerTypes Economic::GetOwner() const {
    return m_player->GetID();
}

// Linux XP2 RVA 0x20a5a70
void Economic::UnlockNewTradeRoute(GameCore::RouteTypes route) {
    m_tradeManager.edit().UnlockNewRoute(route);
}

// Linux XP2 RVA 0x20a5920
void Economic::Spend(GameCore::FixedPoint cost, SAVINGS_TYPE savings) {
    FixedPoint & savedForUnits = m_savings.edit()[static_cast<int>(savings)];
    FixedPoint & slushFund = m_savings.edit()[static_cast<int>(SAVINGS_TYPE::SLUSH_FUND)];
    slushFund -= cost - savedForUnits > FixedPoint(0)
        ? cost - savedForUnits
        : FixedPoint(0);
    savedForUnits = savedForUnits - cost > FixedPoint(0)
        ? savedForUnits - cost
        : FixedPoint(0);
    m_currentBalance -= cost;
}

// Linux XP2 RVA 0x20a5450
bool Economic::TryUpgradeUnit(GameCore::Unit::Instance * unit) {
    FixedPoint & savedForUnits = m_savings.edit()[static_cast<int>(SAVINGS_TYPE::PURCHASE_SAVING)];
    FixedPoint & slushFund = m_savings.edit()[static_cast<int>(SAVINGS_TYPE::SLUSH_FUND)];
    GameCore::Unit::Commands::Request request;
    request.eCommand = GameCore::Unit::Commands::Upgrade::GetCommandType();
    FixedPoint upgradeCost = GameCore::Unit::Upgrade::Manager::Get().GetUpgradeCost(unit);

    if (slushFund + savedForUnits >= upgradeCost) {
        slushFund -= upgradeCost - savedForUnits > FixedPoint(0)
            ? upgradeCost - savedForUnits
            : FixedPoint(0);
        savedForUnits = savedForUnits - upgradeCost > FixedPoint(0)
            ? savedForUnits - upgradeCost
            : FixedPoint(0);
        m_currentBalance -= upgradeCost;
        if (GameCore::Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr)) {
            GameCore::Unit::Commands::Manager::Edit().Start(unit, request);
            return true;
        }
    } else if (m_currentBalance.get() > upgradeCost) {
        for (FixedPoint & account : m_savings.edit()) {
            FixedPoint deduction = std::min(account, upgradeCost);
            upgradeCost -= deduction;
            account -= deduction;
            m_currentBalance -= deduction;
            if (upgradeCost <= FixedPoint(0)) break;
        }
        if (GameCore::Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr)) {
            GameCore::Unit::Commands::Manager::Edit().Start(unit, request);
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x20a34b0
Economic::Economic()
    : m_syncArchive(*this, "AI::Economic", AutoVariable::GetSyncManager()),
      m_Initialized(false),
      m_player(nullptr),
      m_priority("m_priority", m_syncArchive, static_cast<Control::ControlPriority>(3), false),
      m_doneOffTurn(false),
      m_currentBalance("m_currentBalance", m_syncArchive, FixedPoint{0}, false),
      m_cityIncome("m_cityIncome", m_syncArchive, FixedPoint{0}, false),
      m_religiousIncome("m_religiousIncome", m_syncArchive, FixedPoint{0}, false),
      m_diplomaticIncome("m_diplomaticIncome", m_syncArchive, FixedPoint{0}, false),
      m_percentageBonusesIncome("m_percentageBonusesIncome", m_syncArchive, FixedPoint{0}, false),
      m_cityExpenses("m_cityExpenses", m_syncArchive, FixedPoint{0}, false),
      m_turnsWithNegativeIncome("m_turnsWithNegativeIncome", m_syncArchive, 0, false),
      m_totalSavingWeight("m_totalSavingWeight", m_syncArchive, 0, false),
      m_savingWeights("m_savingWeights", m_syncArchive),
      m_yieldPriorityBoost("m_yieldPriorityBoost", m_syncArchive),
      m_savings("m_savings", m_syncArchive),
      m_managedContracts("m_managedContracts", m_syncArchive),
      m_tradeManager("m_tradeManager", m_syncArchive) {}

// Linux XP2 RVA 0x20a5050
bool Economic::TryPurchaseBuilding(GameCore::City::Instance * city,
                                   GameCore::BuildingTypes building) {
    if (city == nullptr || building == static_cast<GameCore::BuildingTypes>(-1)) return false;

    const GameCore::Definition::Building * buildingDefinition =
        GameCore::Definitions::GetBuildingDefinitions().At(static_cast<unsigned>(building));
    if (!buildingDefinition->IsRequiresPlacement()) {
        FixedPoint & savedForUnits =
            m_savings.edit()[static_cast<int>(SAVINGS_TYPE::PURCHASE_SAVING)];
        FixedPoint & slushFund = m_savings.edit()[static_cast<int>(SAVINGS_TYPE::SLUSH_FUND)];
        FixedPoint oneHalf{0.5f};
        bool purchasedBuilding = false;

        if (city->GetBuildQueue().CanConstruct(building, false, GameCore::PlotCoord{}, nullptr,
                                                false, false, false, false, false)) {
            FixedPoint cost{city->GetGold().GetBuildingPurchaseCost(GameCore::YIELD_GOLD, building)};
            if (city->GetCityBuildAI().PresentValueOf(building, nullptr) <
                ValueManager::NormalizeYields(cost, GameCore::YIELD_GOLD, m_player) *
                    FixedPoint{0.25f}) {
                return false;
            }

            if (cost >= FixedPoint{0} && savedForUnits + slushFund > cost &&
                (savedForUnits > oneHalf * cost || slushFund > cost * FixedPoint{2})) {
                GameCore::City::Commands::Request purchaseRequest;
                if (GameCore::City::Commands::Purchase::MakeRequest(
                        building, city->GetLocation(), GameCore::YIELD_GOLD, &purchaseRequest) &&
                    GameCore::City::Commands::Manager::Edit().CanStart(
                        city, nullptr, purchaseRequest, false, nullptr)) {
                    GameCore::City::Commands::Manager::Edit().Start(city, nullptr, purchaseRequest);

                    slushFund -= cost - savedForUnits > FixedPoint{0}
                        ? cost - savedForUnits
                        : FixedPoint{0};
                    savedForUnits = savedForUnits - cost > FixedPoint{0}
                        ? savedForUnits - cost
                        : FixedPoint{0};
                    m_currentBalance -= cost;
                    purchasedBuilding = true;
                }
            }
        }
        return purchasedBuilding;
    }
    return false;
}

// Linux XP2 RVA 0x20a4af0
bool Economic::TryPurchaseUnit(GameCore::City::Instance * city,
                               GameCore::UnitTypes unit,
                               GameCore::MilitaryFormationTypes eMilitaryFormation) {
    FixedPoint & savedForUnits =
        m_savings.edit()[static_cast<int>(SAVINGS_TYPE::PURCHASE_SAVING)];
    FixedPoint & slushFund = m_savings.edit()[static_cast<int>(SAVINGS_TYPE::SLUSH_FUND)];
    FixedPoint oneHalf{0.5f};
    bool purchasedUnit = false;

    GameCore::Player::Cities & kPlayerCities = m_player->EditCities();
    for (auto tryCity = kPlayerCities.Begin(); tryCity != kPlayerCities.End(); ++tryCity) {
        if (city != nullptr && &*tryCity != city) continue;

        FixedPoint cost{tryCity->GetGold().GetUnitPurchaseCost(
            GameCore::YIELD_GOLD, unit, eMilitaryFormation)};
        const bool isCityUnderThreat = tryCity->GetCityBuildAI().IsUnderThreat();
        if (cost >= FixedPoint{0} &&
            ((savedForUnits + slushFund > cost &&
              (savedForUnits > oneHalf * cost || slushFund > cost * FixedPoint{2})) ||
             (isCityUnderThreat && m_currentBalance.get() >= cost))) {
            GameCore::City::Commands::Request purchaseRequest;
            if (GameCore::City::Commands::Purchase::MakeRequest(
                    unit, eMilitaryFormation, tryCity->GetLocation(), GameCore::YIELD_GOLD,
                    &purchaseRequest) &&
                GameCore::City::Commands::Manager::Edit().CanStart(
                    &*tryCity, nullptr, purchaseRequest, false, nullptr)) {
                GameCore::City::Commands::Manager::Edit().Start(&*tryCity, nullptr, purchaseRequest);

                if (!isCityUnderThreat) {
                    slushFund -= cost - savedForUnits > FixedPoint{0}
                        ? cost - savedForUnits
                        : FixedPoint{0};
                    savedForUnits = savedForUnits - cost > FixedPoint{0}
                        ? savedForUnits - cost
                        : FixedPoint{0};
                } else {
                    for (FixedPoint & account : m_savings.edit()) {
                        FixedPoint deduction = std::min(account, cost);
                        cost -= deduction;
                        account -= deduction;
                        m_currentBalance -= deduction;
                        if (cost <= FixedPoint{0}) break;
                    }
                }
                m_currentBalance -= cost;
                purchasedUnit = true;
                break;
            }
        }
    }
    return purchasedUnit;
}

// Linux XP2 RVA 0x20a6470
void Economic::PurchaseGreatPeople() {
    FixedPoint & savedForGreatPeople =
        m_savings.edit()[static_cast<int>(SAVINGS_TYPE::GREAT_PERSON_SAVING)];
    FixedPoint & slushFund = m_savings.edit()[static_cast<int>(SAVINGS_TYPE::SLUSH_FUND)];
    FixedPoint oneHalf{0.5f};

    const GameCore::Definition::DefinitionCollectionWithTypeIndex<
        GameCore::Definition::GreatPersonClass> & greatPeople =
            GameCore::Definitions::GetGreatPersonClassDefinitions();
    const GameCore::Game::GreatPeople & timeline = GameCore::Game::GreatPeople::Get();
    FixedPoint bestCostPerson{-1};
    GameCore::GreatPersonIndividualTypes bestGreatPerson = static_cast<GameCore::GreatPersonIndividualTypes>(-1);
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > possibleUseSpots;

    for (const auto& greatPersonClass : greatPeople) {
        const GameCore::GreatPersonClassTypes gpClass =
            static_cast<GameCore::GreatPersonClassTypes>(greatPersonClass->GetCollectionIndex());
        const GameCore::GreatPersonIndividualTypes gpIndividual =
            timeline.GetAvailablePersonByClass(gpClass);
        if (gpIndividual == static_cast<GameCore::GreatPersonIndividualTypes>(-1)) continue;

        if (timeline.CanRecruitPerson(m_player->GetID(), gpIndividual)) {
            GameCore::Player::Operations::Request recruitRequest;
            GameCore::Player::Operations::ParameterMap gpData;
            gpData.SetVariant(0x385fc342u, static_cast<int>(gpIndividual));
            GameCore::Player::Operations::Manager::MakeRequest(
                m_player->GetID(), GameCore::Player::Operations::Types::RECRUIT_GREAT_PERSON,
                gpData, &recruitRequest);
            if (GameCore::Player::Operations::Manager::CanStart(
                    m_player->GetID(), recruitRequest, false, nullptr)) {
                GameCore::Messages::PlayerOperation recruitOperation(
                    m_player->GetID(), recruitRequest);
                recruitOperation.Execute();
                return;
            }
        }

        if (!timeline.CanPatronizePerson(m_player->GetID(), gpIndividual,
                                         GameCore::YIELD_GOLD)) continue;
        FixedPoint patronCost{timeline.GetPatronizeCost(
            m_player->GetID(), gpIndividual, GameCore::YIELD_GOLD)};
        if (!((bestCostPerson < FixedPoint{0} || patronCost < bestCostPerson) &&
              savedForGreatPeople + slushFund > patronCost &&
              savedForGreatPeople > oneHalf * patronCost)) continue;

        possibleUseSpots.clear();
        GameCore::Unit::GreatPerson::GetActivationPlots(
            gpIndividual, m_player->GetID(), possibleUseSpots);
        if (possibleUseSpots.size() <= 0) continue;

        bestCostPerson = patronCost;
        bestGreatPerson = gpIndividual;
    }

    if (bestGreatPerson != static_cast<GameCore::GreatPersonIndividualTypes>(-1)) {
        GameCore::Player::Operations::Request patronizeRequest;
        GameCore::Player::Operations::ParameterMap greatPersonData;
        greatPersonData.SetVariant(0x385fc342u, static_cast<int>(bestGreatPerson));
        greatPersonData.SetVariant(0x2b8aba02u, static_cast<int>(GameCore::YIELD_GOLD));
        GameCore::Player::Operations::Manager::MakeRequest(
            m_player->GetID(), GameCore::Player::Operations::Types::PATRONIZE_GREAT_PERSON,
            greatPersonData, &patronizeRequest);
        if (!GameCore::Player::Operations::Manager::CanStart(
                m_player->GetID(), patronizeRequest, false, nullptr)) {
            return;
        }

        GameCore::Messages::PlayerOperation patronizeOperation(m_player->GetID(), patronizeRequest);
        patronizeOperation.Execute();
        slushFund -= bestCostPerson - savedForGreatPeople > FixedPoint{0}
            ? bestCostPerson - savedForGreatPeople
            : FixedPoint{0};
        savedForGreatPeople = savedForGreatPeople - bestCostPerson > FixedPoint{0}
            ? savedForGreatPeople - bestCostPerson
            : FixedPoint{0};
        m_currentBalance -= bestCostPerson;
    }
}

// Linux XP2 RVA 0x20a7050
void Economic::DestroyUnitsForMaintenance(GameCore::FixedPoint maintenanceNeeded) {
    bool foundUnitToDelete = true;
    int curMaintenanceDiscount = m_player->GetTreasury().GetMaintDiscountPerUnit();
    while (maintenanceNeeded > FixedPoint{0} && foundUnitToDelete) {
        foundUnitToDelete = false;
        GameCore::Unit::Instance * bestUnit = nullptr;
        bool bestUnitUnclaimed = false;
        int bestUnitCombatStrength = 0;
        unsigned bestUnitNumPromotions = 0;
        bool bestUnitInOwnTerritory = false;

        bool curUnitUnclaimed;
        unsigned curUnitNumPromotions;
        bool curUnitInOwnTerritory;
        int curUnitCombatStrength;

        for (GameCore::Unit::Instance & unit : m_player->EditUnits()) {
            if (unit.IsDelayedDeath() || unit.IsDead() || !unit.GetLocation().IsValid()) continue;

            curUnitUnclaimed = unit.GetAiController() == GameCore::IDType{0xffffffffu};
            curUnitNumPromotions = unit.GetExperience().GetPromotions().size();
            curUnitInOwnTerritory =
                unit.GetPlot() != nullptr && unit.GetPlot()->GetOwner() == m_player->GetID();
            curUnitCombatStrength = unit.GetCombat(false);
            if (!curUnitUnclaimed) continue;
            if (unit.GetDefinition()->GetMaintenance() <= curMaintenanceDiscount) continue;
            foundUnitToDelete = true;

            if (bestUnit == nullptr) {
                bestUnit = &unit;
                bestUnitUnclaimed = curUnitUnclaimed;
                bestUnitNumPromotions = curUnitNumPromotions;
                bestUnitInOwnTerritory = curUnitInOwnTerritory;
                bestUnitCombatStrength = curUnitCombatStrength;
            } else if (bestUnitUnclaimed != curUnitUnclaimed) {
                if (curUnitUnclaimed) {
                    bestUnit = &unit;
                    bestUnitUnclaimed = curUnitUnclaimed;
                    bestUnitNumPromotions = curUnitNumPromotions;
                    bestUnitInOwnTerritory = curUnitInOwnTerritory;
                    bestUnitCombatStrength = curUnitCombatStrength;
                }
            } else if (bestUnitNumPromotions != curUnitNumPromotions) {
                if (curUnitNumPromotions < bestUnitNumPromotions) {
                    bestUnit = &unit;
                    bestUnitUnclaimed = curUnitUnclaimed;
                    bestUnitNumPromotions = curUnitNumPromotions;
                    bestUnitInOwnTerritory = curUnitInOwnTerritory;
                    bestUnitCombatStrength = curUnitCombatStrength;
                }
            } else if (bestUnitInOwnTerritory != curUnitInOwnTerritory) {
                if (curUnitInOwnTerritory) {
                    bestUnit = &unit;
                    bestUnitUnclaimed = curUnitUnclaimed;
                    bestUnitNumPromotions = curUnitNumPromotions;
                    bestUnitInOwnTerritory = curUnitInOwnTerritory;
                    bestUnitCombatStrength = curUnitCombatStrength;
                }
            } else if (curUnitCombatStrength < bestUnitCombatStrength) {
                bestUnit = &unit;
                bestUnitUnclaimed = curUnitUnclaimed;
                bestUnitNumPromotions = curUnitNumPromotions;
                bestUnitInOwnTerritory = curUnitInOwnTerritory;
                bestUnitCombatStrength = curUnitCombatStrength;
            }
        }

        if (foundUnitToDelete) {
            GameCore::Unit::Commands::Request request;
            request.eCommand = GameCore::Unit::Commands::Delete::GetCommandType();
            if (GameCore::Unit::Commands::Manager::Edit().CanStart(
                    bestUnit, request, false, nullptr)) {
                maintenanceNeeded -= FixedPoint{bestUnit->GetDefinition()->GetMaintenance() - curMaintenanceDiscount};
                GameCore::Unit::Commands::Manager::Edit().Start(bestUnit, request);
            } else {
                foundUnitToDelete = false;
            }
        }
    }
}

} // namespace GameCore::AI

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::AI {
Economic::~Economic() = default;
}

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"

namespace Serialization {

// Linux XP2 RVA 0x20a30f0
OStream& operator<<(OStream& stream, const GameCore::AI::Economic& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x20a3240
IStream& operator>>(IStream& stream, GameCore::AI::Economic& value) {
    value.Read(stream);
    return stream;
}

} // namespace Serialization

namespace GameCore::AI {

// Linux XP2 RVA 0x20a3f70
void Economic::InitArchive() {
    m_syncArchive.SetID(m_player->IsParticipant()
        ? Player::ComponentID{m_player->GetID(), 0, Player::ComponentID::AI_ECONOMIC}.GetBits()
        : UINT32_MAX);
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x20a4380
bool GameCore::AI::Economic::IsInitialized() const {
    return m_Initialized;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20a6d80
void Economic::PayOffTribes() {
    bool hasCityUnderThreat = false;
    for (const GameCore::City::Instance & city : m_player->GetCities()) {
        if (city.GetCityBuildAI().IsUnderThreat()) {
            hasCityUnderThreat = true;
            break;
        }
    }
    if (!hasCityUnderThreat) return;

    const GameCore::Map::Instance * const map = Context::Globals::GetMap();
    const GameCore::Barbarian::Manager & barbManager = GameCore::Barbarian::Manager::Get();
    const GameCore::Barbarian::Instance * const attackingTribe =
        barbManager.GetAttackingTribe(m_player->GetID());
    if (attackingTribe) {
        const int tribePlotIndex = map->GetPlotIndex(attackingTribe->GetCampLocation());
        GameCore::Player::Operations::Request bribeRequest;
        GameCore::Player::Operations::ParameterMap tribeData;
        tribeData.SetVariant(0xd893a64u, tribePlotIndex);
        GameCore::Player::Operations::Manager::MakeRequest(
            m_player->GetID(), GameCore::Player::Operations::Types::BRIBE_CLAN,
            tribeData, &bribeRequest);
        if (GameCore::Player::Operations::Manager::CanStart(
                m_player->GetID(), bribeRequest, false, nullptr)) {
            GameCore::Messages::PlayerOperation bribeOp(m_player->GetID(), bribeRequest);
            bribeOp.Execute();
            return;
        }
    }

    const GameCore::Barbarian::Instance * const raidingTribe =
        barbManager.GetRaidingTribe(m_player->GetID());
    if (raidingTribe) {
        const int tribePlotIndex = map->GetPlotIndex(raidingTribe->GetCampLocation());
        GameCore::Player::Operations::Request bribeRequest;
        GameCore::Player::Operations::ParameterMap tribeData;
        tribeData.SetVariant(0xd893a64u, tribePlotIndex);
        GameCore::Player::Operations::Manager::MakeRequest(
            m_player->GetID(), GameCore::Player::Operations::Types::BRIBE_CLAN,
            tribeData, &bribeRequest);
        if (GameCore::Player::Operations::Manager::CanStart(
                m_player->GetID(), bribeRequest, false, nullptr)) {
            GameCore::Messages::PlayerOperation bribeOp(m_player->GetID(), bribeRequest);
            bribeOp.Execute();
        }
    }
}

} // namespace GameCore::AI
