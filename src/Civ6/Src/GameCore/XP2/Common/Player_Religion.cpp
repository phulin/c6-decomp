#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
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
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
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
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BeliefClass.h"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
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
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include <utility>
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace Serialization {

static const int CurrentVersion = 20;

// Linux XP2 RVA 0x2b5d020
OStream& operator<<(OStream& stream, const GameCore::Player::BeliefYield& value) {
    stream << CurrentVersion;
    stream << value.m_eBeliefYield;
    stream << value.m_eYield;
    stream << value.m_iAmount;
    stream << value.m_iPerXItems;
    stream << value.m_eDistrict;
    return stream;
}

// Linux XP2 RVA 0x2b5d100
OStream& operator<<(OStream& stream, const GameCore::Player::ReligionBuildingYieldModifier& value) {
    stream << CurrentVersion;
    stream << value.m_eYield;
    stream << value.m_iMultiplier;
    stream << value.m_bFounderOnly;
    return stream;
}

// Linux XP2 RVA 0x2b5d150
IStream& operator>>(IStream& stream, GameCore::Player::ReligionBuildingYieldModifier& value) {
    int version;
    stream >> version;
    stream >> value.m_eYield;
    stream >> value.m_iMultiplier;
    stream >> value.m_bFounderOnly;
    return stream;
}

// Linux XP2 RVA 0x2b5d1a0
OStream& operator<<(OStream& stream, const GameCore::Player::Religion& value) {
    stream << CurrentVersion;
    stream << value.m_xFaithBalance;
    stream << value.m_xFaithRateChange;
    stream << value.m_ePantheonType;
    stream << value.m_iNumBeliefsEarned;
    stream << value.m_kHolyCityCoord;
    stream << value.m_BeliefYields;
    stream << value.m_BuildingYieldModifiers;
    stream << value.m_iReligionBuildingDiscount;
    stream << value.m_iSpreadDistance;
    stream << value.m_iCombatLoss;
    stream << value.m_bInquisition;
    stream << value.m_bGainsAllFollowerBeliefs;
    stream << value.m_bFounderBeliefOfMajorityReligion;
    stream << value.m_iFaithPerPeacefulReligionFounder;
    stream << value.m_iAddFaithHarvestModifier;
    stream << value.m_iAddFaithChopModifier;
    stream << value.m_iAddFaithBarbarianPlunderModifier;
    stream << value.m_bAdoptsAllyFoundedReligions;
    stream << value.m_bTreatAllyCapitalAsHolyCity;
    stream << value.m_bTreatHolySitesAsHolyCity;
    stream << value.m_iSpreadMultiplier;
    stream << value.m_eSpreadEnhancingTech;
    stream << value.m_iTechEnabledSpreadMultiplier;
    stream << value.m_iNaturalWonderRelic;
    stream << value.m_iFaithFromDispersal;
    stream << value.m_iReligiousPressurePerGreatPersonActivated;
    stream << value.m_aiEnableWallAttackWholeGameSameReligion;
    WriteIndexHashArray(stream, &value.m_aiEnableWallAttackWholeGameSameReligionPromotionClass.get().front(),
                        GameCore::Definitions::GetUnitPromotionClassDefinitions());
    stream << value.m_iStartInquisitionCharges;
    stream << value.m_iSpreadTradeRoutePressureDestinationModifier;
    stream << value.m_iSpreadTradeRoutePressureOriginModifier;
    stream << value.m_eGreatPersonFounder;
    stream << value.m_aUnitsReligionStrengthByReligion;
    return stream;
}

// Linux XP2 RVA 0x2b5d3d0
IStream& operator>>(IStream& stream, GameCore::Player::Religion& value) {
    int iVersion;
    stream >> iVersion;
    stream >> value.m_xFaithBalance;
    stream >> value.m_xFaithRateChange;
    stream >> value.m_ePantheonType;
    stream >> value.m_iNumBeliefsEarned;
    stream >> value.m_kHolyCityCoord;
    stream >> value.m_BeliefYields;
    ReadVersioned(stream, value.m_BuildingYieldModifiers, iVersion, 9,
                  value.m_BuildingYieldModifiers);
    ReadVersioned(stream, value.m_iReligionBuildingDiscount, iVersion, 9, 0);
    stream >> value.m_iSpreadDistance;
    ReadVersioned(stream, value.m_iCombatLoss, iVersion, 11, 0);
    stream >> value.m_bInquisition;
    ReadVersioned(stream, value.m_bGainsAllFollowerBeliefs.edit(), iVersion, 3, 0);
    ReadVersioned(stream, value.m_bFounderBeliefOfMajorityReligion.edit(), iVersion, 10, false);
    ReadVersioned(stream, value.m_iFaithPerPeacefulReligionFounder.edit(), iVersion, 7, 0);
    ReadVersioned(stream, value.m_iAddFaithHarvestModifier.edit(), iVersion, 6, 0);
    ReadVersioned(stream, value.m_iAddFaithChopModifier.edit(), iVersion, 6, 0);
    ReadVersioned(stream, value.m_iAddFaithBarbarianPlunderModifier.edit(), iVersion, 6, 0);
    ReadVersioned(stream, value.m_bAdoptsAllyFoundedReligions.edit(), iVersion, 2, 0);
    ReadVersioned(stream, value.m_bTreatAllyCapitalAsHolyCity.edit(), iVersion, 2, 0);
    ReadVersioned(stream, value.m_bTreatHolySitesAsHolyCity.edit(), iVersion, 13, 0);
    ReadVersioned(stream, value.m_iSpreadMultiplier.edit(), iVersion, 4, 0);
    ReadVersioned(stream, value.m_eSpreadEnhancingTech.edit(), iVersion, 4,
                  static_cast<GameCore::TechTypes>(-1));
    ReadVersioned(stream, value.m_iTechEnabledSpreadMultiplier.edit(), iVersion, 4, 0);
    ReadVersioned(stream, value.m_iNaturalWonderRelic.edit(), iVersion, 8, 0);
    ReadVersioned(stream, value.m_iFaithFromDispersal.edit(), iVersion, 12, 0);
    ReadVersioned(stream, value.m_iReligiousPressurePerGreatPersonActivated.edit(), iVersion, 18, 0);
    ReadVersioned(stream, value.m_aiEnableWallAttackWholeGameSameReligion.edit(), iVersion, 19, 0);

    const auto& rPromotionClassDefinitions =
        GameCore::Definitions::GetUnitPromotionClassDefinitions();
    value.m_aiEnableWallAttackWholeGameSameReligionPromotionClass.edit().resize(
        rPromotionClassDefinitions.GetCount());
    ReadIndexHashArrayVersioned(
        stream,
        &value.m_aiEnableWallAttackWholeGameSameReligionPromotionClass.edit().front(),
        rPromotionClassDefinitions, iVersion, 20, 0);

    ReadVersioned(stream, value.m_iStartInquisitionCharges.edit(), iVersion, 15, -1);
    ReadVersioned(stream, value.m_iSpreadTradeRoutePressureDestinationModifier.edit(),
                  iVersion, 17, 0);
    ReadVersioned(stream, value.m_iSpreadTradeRoutePressureOriginModifier.edit(),
                  iVersion, 17, 0);
    ReadVersioned(stream, value.m_eGreatPersonFounder.edit(), iVersion, 14,
                  static_cast<GameCore::GreatPersonIndividualTypes>(-1));
    ReadVersioned(stream, value.m_aUnitsReligionStrengthByReligion.edit(), iVersion, 16,
                  value.m_aUnitsReligionStrengthByReligion.get());
    return stream;
}

// Linux XP2 RVA 0x2b5d080
IStream& operator>>(IStream& stream, GameCore::Player::BeliefYield& value) {
    int version;
    stream >> version;
    stream >> value.m_eBeliefYield;
    stream >> value.m_eYield;
    stream >> value.m_iAmount;
    stream >> value.m_iPerXItems;
    ReadVersioned(stream, value.m_eDistrict, version, 5, static_cast<GameCore::DistrictTypes>(-1));
    return stream;
}

} // namespace Serialization

namespace GameCore {
extern YieldTypes YIELD_FAITH;
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b60d20
void Religion::SetFaithRateChange(GameCore::FixedPoint xNewValue) {
    if (m_xFaithRateChange.get() != xNewValue) {
        m_xFaithRateChange = xNewValue;
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xb3495127u, 0x36053ec2u), static_cast<int>(GetPlayer().GetID()));
    }
}

// Linux XP2 RVA 0x2b60d80
void Religion::SetFaithBalance(GameCore::FixedPoint xNewValue) {
    if (m_xFaithBalance.get() != xNewValue) {
        m_xFaithBalance = xNewValue;
        GameCore::Context::Globals::GetGame()->GetSignals().OnFaithEarned.Dispatch(GetPlayer().GetID(), xNewValue);
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xb3495127u, 0xbc4e7323u), static_cast<int>(GetPlayer().GetID()));
    }
}

// Linux XP2 RVA 0x2b5fad0
void Religion::ChangeFaithBalance(GameCore::FixedPoint iDelta) {
    SetFaithBalance(m_xFaithBalance.get().AddClamped(iDelta, nullptr));
}

// Linux XP2 RVA 0x2b5ee20
GameCore::ReligionTypes Religion::GetReligionTypeCreated() const {
    const GameCore::Game::ReligionData* pReligion = m_pGameReligion->GetReligionCreatedByPlayer(GetPlayer().GetID());
    return pReligion ? pReligion->m_eReligion : GameCore::ReligionTypes(-1);
}

// Linux XP2 RVA 0x2b5fb10
bool Religion::HasCreatedPantheon() const {
    return GetPantheon() != GameCore::BeliefTypes(-1);
}

// Linux XP2 RVA 0x2b60fc0
bool Religion::HasCreatedReligion() const {
    const GameCore::Game::ReligionData* pReligion = m_pGameReligion->GetReligionCreatedByPlayer(GetPlayer().GetID());
    if (!pReligion) return false;
    return pReligion->m_eReligion > GameCore::ReligionTypes(0);
}

// Linux XP2 RVA 0x2b5fb20

bool Religion::CanCreatePantheon(bool bCheckFaithTotal) const {
    if (!GameCore::Context::Globals::GetContext()->GetCapabilities()->HasCapability(0xb9fc347cu) || HasCreatedPantheon()) return false;
    if (HasCreatedReligion()) return false;
    if (!m_pGameReligion->CanFoundPantheonThisTurn(GetPlayer().GetID())) return false;
    if (bCheckFaithTotal) return !(GetFaithBalance() < GameCore::FixedPoint(m_pGameReligion->GetMinimumFaithNextPantheon()));
    return true;
}

// Linux XP2 RVA 0x2b61020
bool Religion::IsReligionCreatedBy(GameCore::ReligionTypes eReligion, GameCore::PlayerTypes ePlayer) const {
    const GameCore::Game::ReligionData* pReligion = GetReligionCreated();
    return pReligion && pReligion->m_eReligion == eReligion && pReligion->m_eFounder == ePlayer;
}

// Linux XP2 RVA 0x2b61050
bool Religion::HasReligiousFoundingUnit() const {
    const auto& kUnits = GameCore::Definitions::GetUnitDefinitions();
    for (auto it = kUnits.begin(); it != kUnits.end(); ++it) {
        if ((*it)->IsFoundReligion() &&
            GetPlayer().GetUnits().GetNumUnitsOfType(static_cast<GameCore::UnitTypes>((*it)->GetCollectionIndex())) > 0)
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b60e30
bool Religion::CanAffordUnit(uint uiCityID, GameCore::UnitTypes eUnit,
                             GameCore::MilitaryFormationTypes eFormation) const {
    const GameCore::City::Instance* pkCity = GetPlayer().GetCities().Find(uiCityID);
    if (pkCity) {
        const int iFaithCost = pkCity->GetGold().GetUnitPurchaseCost(GameCore::YIELD_FAITH, eUnit, eFormation);
        if (iFaithCost <= GetFaithBalance().AsInt()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b60eb0
bool Religion::CanAffordBuilding(uint uiCityID, GameCore::BuildingTypes eBuilding) const {
    const GameCore::City::Instance* pkCity = GetPlayer().GetCities().Find(uiCityID);
    if (pkCity) {
        const int iFaithCost = pkCity->GetGold().GetBuildingPurchaseCost(GameCore::YIELD_FAITH, eBuilding);
        if (iFaithCost <= GetFaithBalance().AsInt()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b60f30
bool Religion::CanAffordDistrict(uint uiCityID, GameCore::DistrictTypes eDistrict) const {
    const GameCore::City::Instance* pkCity = GetPlayer().GetCities().Find(uiCityID);
    if (pkCity) {
        const int iFaithCost = pkCity->GetGold().GetDistrictPurchaseCost(GameCore::YIELD_FAITH, eDistrict);
        if (iFaithCost <= GetFaithBalance().AsInt()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b616f0
void Religion::SetSpreadModifier(int iSpreadMultiplier, GameCore::TechTypes eSpreadEnhancingTech,
                                 int iTechEnabledSpreadMultiplier) {
    m_iSpreadMultiplier = iSpreadMultiplier;
    m_eSpreadEnhancingTech = eSpreadEnhancingTech;
    m_iTechEnabledSpreadMultiplier = iTechEnabledSpreadMultiplier;
}

// Linux XP2 RVA 0x2b61740
int Religion::GetUnitsReligionStrengthByReligion(GameCore::ReligionTypes eReligion) const {
    if (eReligion == GameCore::ReligionTypes(-1)) return 0;
    const auto* pReligion = GameCore::Definitions::GetReligionDefinitions().Find(static_cast<uint>(eReligion));
    const int iIndex = static_cast<int>(pReligion->GetCollectionIndex());
    return m_aUnitsReligionStrengthByReligion.get()[static_cast<size_t>(iIndex)];
}

// Linux XP2 RVA 0x2b605b0
void Religion::AddBeliefYield(GameCore::BeliefYieldTypes eBeliefYieldType, GameCore::YieldTypes eYield,
                              int iAmount, int iPerXItems, GameCore::DistrictTypes eDistrict) {
    GameCore::Player::BeliefYield kYield;
    kYield.m_eBeliefYield = eBeliefYieldType;
    kYield.m_eYield = eYield;
    kYield.m_iAmount = iAmount;
    kYield.m_iPerXItems = iPerXItems;
    kYield.m_eDistrict = eDistrict;
    m_BeliefYields.edit().push_back(kYield);
}

// Linux XP2 RVA 0x2b60620
int Religion::GetReligiousBuildingYieldMultiplier(GameCore::YieldTypes eYield, bool bIsFounder) const {
    int iReturnValue = 0;
    auto it = m_BuildingYieldModifiers.get().begin();
    const auto kEnd = m_BuildingYieldModifiers.get().end();
    for (; it != kEnd; ++it) {
        if (it->m_eYield == eYield && (bIsFounder || !it->m_bFounderOnly))
            iReturnValue += it->m_iMultiplier;
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2b60680
void Religion::AddReligiousBuildingModifier(GameCore::YieldTypes eYield, int iMultiplier, bool bFounderOnly) {
    GameCore::Player::ReligionBuildingYieldModifier kModifier;
    kModifier.m_eYield = eYield;
    kModifier.m_iMultiplier = iMultiplier;
    kModifier.m_bFounderOnly = bFounderOnly;
    m_BuildingYieldModifiers.edit().push_back(kModifier);
}

// Linux XP2 RVA 0x2b606e0
GameCore::BuildingTypes Religion::GetWorshipBuilding() const {
    const GameCore::Game::ReligionData* pReligion = m_pGameReligion->GetReligionCreatedByPlayer(GetPlayer().GetID());
    if (pReligion && pReligion->m_BuildingsEnabled.size() > 0)
        return pReligion->m_BuildingsEnabled[0];
    return GameCore::BuildingTypes(-1);
}

// Linux XP2 RVA 0x2b5fe00
GameAttribute Religion::CalculateFaithYield(bool bIncludeSteps) const {
    GameAttribute value(bIncludeSteps);
    if (GetPlayer().GetCulture().IsInAnarchy()) {
        value.Base().AddStep("LOC_PLAYER_YIELD_FAITH_FROM_ANARCHY");
        return value;
    }

    const auto& kPlayerCities = GetPlayer().GetCities();
    if (kPlayerCities.GetCount() != 0) {
        TrackedValue fromCities(bIncludeSteps);
        RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator city;
        for (city = kPlayerCities.Begin(); city != kPlayerCities.End(); city++) {
            const auto& kCity = *city;
            fromCities.AddStep(kCity.GetYield(GameCore::YIELD_FAITH),
                                "LOC_PLAYER_YIELD_FAITH_FROM_CITY", kCity.GetName());
        }
        value.Base().AddStep(std::move(fromCities), "LOC_PLAYER_YIELD_FAITH_FROM_CITIES");
    }

    value.Base().AddStep(GetPlayer().GetReligion().GetYieldFromBeliefs(GameCore::YIELD_FAITH),
                          "LOC_PLAYER_YIELD_FAITH_FROM_BELIEFS");
    value.Base().AddStep(GetPlayer().GetInfluence().GetYieldFromGivenTokens(GameCore::YIELD_FAITH),
                          "LOC_PLAYER_YIELD_FAITH_FROM_TOKENS");
    value.Base().AddStep(GetPlayer().GetInfluence().GetYieldFromTributaries(GameCore::YIELD_FAITH),
                          "LOC_PLAYER_YIELD_FAITH_FROM_TRIBUTARIES");
    value.Base().AddStep(GameCore::FixedPoint(
        GetPlayer().GetDiplomacy().CalculateYieldPerDelegation(GameCore::YIELD_FAITH)),
        "LOC_PLAYER_YIELD_DELEGATIONS");
    value.Base().AddStep(GameCore::FixedPoint(
        GetPlayer().GetDiplomacy().CalculateYieldPerEmbassy(GameCore::YIELD_FAITH)),
        "LOC_PLAYER_YIELD_EMBASSIES");
    value.Base().AddStep(GameCore::FixedPoint(GetFaithFromPeacefulReligionFounders()),
                          "LOC_PLAYER_YIELD_FAITH_FROM_FOUNDERS");
    value.Base().AddStep(GetFaithRateChange(), "LOC_PLAYER_YIELD_FAITH_FROM_OTHER");
    value.Base().AddStep(GetPlayer().GetDiplomacy().GetFaithBonusFromAlliances(),
                          "LOC_PLAYER_YIELD_FAITH_FROM_ALLIANCES");
    value.Base().AddStep(GetPlayer().GetGreatPeoplePoints().GetFaithFromUnusedGreatPeoplePoints(),
                          "LOC_PLAYER_YIELD_FAITH_FROM_UNUSED_GREAT_PEOPLE_POINTS");
    value.Modifier().AddStep(
        GetPlayer().GetInfluence().GetYieldModifierFromTributaries(GameCore::YIELD_FAITH),
        "LOC_PLAYER_YIELD_FAITH_MODIFIER_FROM_TRIBUTARIES");
    value.Modifier().AddStep(
        GetPlayer().GetGreatPeoplePoints().GetYieldModifierFromEarnedGreatPeople(GameCore::YIELD_FAITH),
        "LOC_PLAYER_YIELD_FAITH_MODIFIER_FROM_EARNED_GREAT_PEOPLE");
    return value;
}

// Linux XP2 RVA 0x2b5ee50

GameCore::ReligionTypes Religion::GetReligionInMajorityOfCities() const {
    const auto& kCollection = GameCore::Definitions::GetReligionDefinitions();
    int iNumReligions = kCollection.GetCount();
    if (iNumReligions <= 0) return GameCore::ReligionTypes(-1);

    eastl::vector<int, eastl::allocator> aTempCounts;
    aTempCounts.resize(static_cast<uint>(iNumReligions), 0);
    int iTotalCities = 0;
    for (auto city = GetPlayer().GetCities().Begin(); city != GetPlayer().GetCities().End();
         ++iTotalCities, ++city) {
        GameCore::ReligionTypes eReligion = city->GetReligion().GetMajorityReligion();
        const uint iReligion = static_cast<uint>(eReligion);
        if (iReligion + 1U >= 2U) ++aTempCounts[iReligion];
    }

    GameCore::ReligionTypes eMostPopular = GameCore::ReligionTypes(-1);
    int iCountMostPopular = 0;
    for (int iI = 1; iNumReligions > iI; ++iI) {
        if (aTempCounts[static_cast<uint>(iI)] > iCountMostPopular) {
            iCountMostPopular = aTempCounts[static_cast<uint>(iI)];
            eMostPopular = static_cast<GameCore::ReligionTypes>(iI);
        }
    }
    return iCountMostPopular > iTotalCities / 2 ? eMostPopular : GameCore::ReligionTypes(-1);
}

// Linux XP2 RVA 0x2b60740
void Religion::SpreadReligionFromOneCity(GameCore::ReligionTypes eReligion,
                                          GameCore::City::Instance* pkCity) {
    if (!pkCity) return;
    for (auto* pkLoopPlayer : GameCore::Player::Manager::GetInstance().EditWasEverAlive()) {
        auto& kPlayerCities = pkLoopPlayer->EditCities();
        for (auto city = kPlayerCities.Begin(); city != kPlayerCities.End(); ++city) {
            if (city->GetLocation().x == pkCity->GetLocation().x &&
                city->GetLocation().y == pkCity->GetLocation().y) continue;
            GameCore::FixedPoint xPressure = GetAdjacentCityReligiousPressure(eReligion, pkCity, &*city);
            if (xPressure > GameCore::FixedPoint(0)) {
                city->EditReligion().AddReligiousPressure(
                    GameCore::City::ReligiousFollowerChangeReason(2), eReligion, xPressure,
                    GameCore::PlayerTypes(-1));
                city->EditReligion().SetNextReligionDirty();
            }
        }
    }
}

// Linux XP2 RVA 0x2b60910
GameCore::FixedPoint Religion::GetAdjacentCityReligiousPressure(
    GameCore::ReligionTypes eReligion, const GameCore::City::Instance* pkFromCity,
    const GameCore::City::Instance* pkToCity) const {
    GameCore::FixedPoint xPressure(0);
    const auto& kGameReligion = GameCore::Game::Religion::Get();
    const auto* pFromReligion = kGameReligion.GetReligion(pkFromCity->GetReligion().GetMajorityReligion());
    const auto* pToReligion = kGameReligion.GetReligion(pkToCity->GetReligion().GetMajorityReligion());
    if (pFromReligion && pToReligion && pFromReligion != pToReligion) {
        const GameCore::AllianceTypes allianceType =
            GameCore::Context::Globals::GetPlayer(pFromReligion->m_eFounder)
                .GetDiplomacy().GetAllianceType(pToReligion->m_eFounder);
        const auto* pAlliance = GameCore::Definitions::GetAllianceDefinitions().Find(0xd71225deu);
        if (pAlliance && allianceType ==
            static_cast<GameCore::AllianceTypes>(pAlliance->GetCollectionIndex()))
            return GameCore::FixedPoint(0);
    }

    if (pkToCity->GetReligion().IsReligionIgnorePressure()) {
        const auto* pFounded = GameCore::Context::Globals::GetPlayer(pkToCity->GetOwner())
            .GetReligion().GetReligionCreated();
        if (pFounded && pFounded->m_eReligion != eReligion) return GameCore::FixedPoint(0);
    }

    const int iSpreadDistance = GetSpreadDistance();
    int iDistance = GameCore::Context::Globals::GetMap()->GetPlotDistance(
        pkFromCity->GetLocation(), pkToCity->GetLocation());
    if (iDistance <= iSpreadDistance &&
        pkFromCity->GetReligion().GetMajorityReligion() == eReligion)
        xPressure += pkFromCity->GetReligion().GetPressureFromCity();

    auto& kTrade = GameCore::Trade::Manager::Get();
    if (eReligion == pkFromCity->GetReligion().GetMajorityReligion()) {
        if (kTrade.HasOutgoingRoute(pkFromCity->GetComponentID(), pkToCity->GetComponentID()))
            xPressure += kTrade.CalculateDestinationReligiousPressureFromPotentialRoute(
                pkFromCity->GetComponentID(), pkToCity->GetComponentID(), eReligion);
        if (kTrade.HasOutgoingRoute(pkToCity->GetComponentID(), pkFromCity->GetComponentID()))
            xPressure += kTrade.CalculateOriginReligiousPressureFromPotentialRoute(
                pkToCity->GetComponentID(), pkFromCity->GetComponentID(), eReligion);
    }
    return xPressure;
}

// Linux XP2 RVA 0x2b60c00

void Religion::ApplyReligiousCombatImpact(GameCore::ReligionTypes eWinningReligion,
                                           GameCore::ReligionTypes eLosingReligion,
                                           GameCore::PlotCoord kLocation,
                                           GameCore::PlayerTypes eResponsiblePlayer,
                                           bool bCapture) {
    GameCore::FixedPoint xPressureRemoved(0);
    int iRange = GameCore::Context::Globals::GetParameters()->RELIGION_SPREAD_RANGE_COMBAT_VICTORY();
    int iPressure = GameCore::Context::Globals::GetParameters()->RELIGION_SPREAD_COMBAT_VICTORY();
    if (bCapture) {
        iRange = GameCore::Context::Globals::GetParameters()->RELIGION_SPREAD_RANGE_UNIT_CAPTURE();
        iPressure = GameCore::Context::Globals::GetParameters()->RELIGION_SPREAD_UNIT_CAPTURE();
    }
    if (eLosingReligion != GameCore::ReligionTypes(-1)) {
        const auto* pLosingReligion = GameCore::Game::Religion::Get().GetReligion(eLosingReligion);
        if (pLosingReligion) {
            const int iCombatLoss = GameCore::Context::Globals::GetPlayer(pLosingReligion->m_eFounder)
                .GetReligion().GetCombatLoss();
            xPressureRemoved = ((iCombatLoss + 100) * iPressure) / 100;
        }
    }
    SpreadReligiousPressure(eWinningReligion, eLosingReligion, kLocation, eResponsiblePlayer,
                            iPressure, xPressureRemoved, iRange);
}

// Linux XP2 RVA 0x2b5fbd0
void Religion::SpreadMyReligion() {
    const GameCore::ReligionTypes eReligion = GetReligionTypeCreated();
    if (eReligion == GameCore::ReligionTypes(-1)) return;
    const auto& players = GameCore::Player::Manager::GetInstance().EditWasEverAlive();
    for (auto* pkLoopPlayer : players) {
        auto& kPlayerCities = pkLoopPlayer->EditCities();
        auto city = kPlayerCities.Begin();
        while (city != kPlayerCities.End()) {
            if (city->GetReligion().GetMajorityReligion() == eReligion)
                SpreadReligionFromOneCity(eReligion, &*city);
            ++city;
        }
    }
}

// Linux XP2 RVA 0x2b5fcd0
void Religion::CheckNotifications() {
    const auto* kCapabilities = GameCore::Context::Globals::GetContext()->GetCapabilities();
    if (kCapabilities->HasCapability(0xb9fc347cu))
        GameCore::Reporting::Notification::Send(GetPlayer().GetID(),
            0x9456ed4au);
    if (kCapabilities->HasCapability(0xf3113a05u)) {
        GameCore::Reporting::Notification::Send(GetPlayer().GetID(),
            0xa6fdd52eu);
        GameCore::Reporting::Notification::Send(GetPlayer().GetID(),
            0x276cf66cu);
    }
}

// Linux XP2 RVA 0x2b5f430
void Religion::DoReligion() {
    const GameCore::FixedPoint xFaith = GetFaithYield();
    CheckNewPurchases(xFaith);
    ChangeFaithBalance(xFaith);
    if (!HasCreatedPantheon()) {
        if (CanCreatePantheon(true) && !GetPlayer().IsHuman()) EditPlayer().GetReligiousAI().ChoosePantheon();
    }
    SpreadMyReligion();
    GameCore::Game::Religion::Edit().UpdateNextReligionForCities();
    CheckNotifications();
}

// Linux XP2 RVA 0x2b5f500
GameCore::FixedPoint Religion::GetFaithYield() const {
    return CalculateFaithYield(false).Value();
}

// Linux XP2 RVA 0x2b5f550
void Religion::CheckNewPurchases(GameCore::FixedPoint xFaithIncome) {
    auto& kNotifications = GameCore::Reporting::Notification::Manager::Get();
    if (!kNotifications.AcceptsNotifications(GetPlayer().GetID())) return;

    GameCore::FixedPoint xNewBalance = m_xFaithBalance.get().AddClamped(xFaithIncome, nullptr);
    const uint numUnitTypes = GameCore::Definitions::GetUnitDefinitions().GetCount();
    for (uint i = 0; numUnitTypes > i; ++i) {
        GameCore::UnitTypes eUnit = static_cast<GameCore::UnitTypes>(i);
        if (GameCore::Definitions::GetUnitDefinitions().At(i)->GetReligiousStrength() <= 0 &&
            !GameCore::Definitions::GetUnitDefinitions().At(i)->IsEnabledByReligion()) continue;
        bool bFoundIt = false;
        for (const GameCore::City::Instance& city : GetPlayer().GetCities()) {
            if (city.GetBuildQueue().CanTrain(
                    eUnit, true, nullptr, GameCore::MilitaryFormationTypes(0), false, false)) {
                const int iCost = city.GetGold().GetUnitPurchaseCost(
                    GameCore::YIELD_FAITH, eUnit, GameCore::MilitaryFormationTypes(0));
                if (iCost <= xNewBalance.AsInt() && iCost > m_xFaithBalance.get().AsInt()) {
                    bFoundIt = true;
                    break;
                }
            }
        }
        if (bFoundIt) {
            Localization::String szMessage;
            Localization::String szSummary;
            szMessage = static_cast<const Localization::String&>(
                Localization::Lookup("LOC_NOTIFICATION_CAN_PURCHASE_WITH_FAITH_MESSAGE"));
            szSummary = static_cast<const Localization::String&>(
                Localization::Lookup("LOC_NOTIFICATION_CAN_PURCHASE_WITH_FAITH_SUMMARY"));
            szSummary << GameCore::Types::GetDisplayName(eUnit);
            GameCore::Reporting::Notification::Send(
                GetPlayer().GetID(), 0x0c0377c5u,
                GameCore::PlotCoord(), szMessage, szSummary);
        }
    }

    const uint numBuildingTypes = GameCore::Definitions::GetBuildingDefinitions().GetCount();
    for (uint i = 0; numBuildingTypes > i; ++i) {
        GameCore::BuildingTypes eBuilding = static_cast<GameCore::BuildingTypes>(i);
        if (!GameCore::Definitions::GetBuildingDefinitions().At(i)->IsEnabledByReligion()) continue;
        bool bFoundIt = false;
        for (const GameCore::City::Instance& city : GetPlayer().GetCities()) {
            GameCore::Requirements::Results kResults;
            if (city.GetBuildQueue().CanConstruct(
                    eBuilding, kResults, false, false, false, false, false)) {
                const int iCost = city.GetGold().GetBuildingPurchaseCost(GameCore::YIELD_FAITH, eBuilding);
                if (iCost <= xNewBalance.AsInt() && iCost > m_xFaithBalance.get().AsInt()) {
                    bFoundIt = true;
                    break;
                }
            }
        }
        if (bFoundIt) {
            Localization::String szMessage;
            Localization::String szSummary;
            szMessage = static_cast<const Localization::String&>(
                Localization::Lookup("LOC_NOTIFICATION_CAN_PURCHASE_WITH_FAITH_MESSAGE"));
            szSummary = static_cast<const Localization::String&>(
                Localization::Lookup("LOC_NOTIFICATION_CAN_PURCHASE_WITH_FAITH_SUMMARY"));
            szSummary << GameCore::Types::GetDisplayName(eBuilding);
            GameCore::Reporting::Notification::Send(
                GetPlayer().GetID(), 0x0c0377c5u,
                GameCore::PlotCoord(), szMessage, szSummary);
        }
    }

    GameCore::Context::Globals::GetGame()->GetSignals().OnCheckNewFaithPurchases.Dispatch(
        GetPlayer().GetID(), xNewBalance, m_xFaithBalance.get());
}

// Linux XP2 RVA 0x2b602c0
GameCore::FixedPoint Religion::GetYieldFromBeliefs(GameCore::YieldTypes eYield) const {
    GameCore::FixedPoint xReturnValue(0);
    for (const auto& beliefYield : m_BeliefYields.get()) {
        if (beliefYield.m_eYield != eYield) continue;
        int iCount = 0;
        GameCore::FixedPoint xTemp;
        switch (beliefYield.m_eBeliefYield) {
        case GameCore::BeliefYieldTypes::BELIEF_YIELD_PER_CITY:
            iCount = GetPlayer().GetStats().GetNumCitiesFollowingReligion(false);
            break;
        case GameCore::BeliefYieldTypes::BELIEF_YIELD_PER_FOLLOWER:
            iCount = GetPlayer().GetStats().GetNumFollowers(false, true);
            break;
        case GameCore::BeliefYieldTypes::BELIEF_YIELD_PER_FOREIGN_CITY:
            iCount = GetPlayer().GetStats().GetNumForeignCitiesFollowingReligion(false);
            break;
        case GameCore::BeliefYieldTypes::BELIEF_YIELD_PER_FOREIGN_FOLLOWER:
            iCount = GetPlayer().GetStats().GetNumForeignFollowers(false);
            break;
        case GameCore::BeliefYieldTypes::BELIEF_YIELD_PER_DISTRICT:
            iCount = GetPlayer().GetStats().GetNumDistrictsFollowingReligion(beliefYield.m_eDistrict, false);
            break;
        case GameCore::BeliefYieldTypes::BELIEF_YIELD_PER_CITY_WITH_WONDER:
            iCount = GetPlayer().GetStats().GetNumCitiesFollowingReligionWithWonder(false);
            break;
        default:
            break;
        }
        xTemp = iCount * beliefYield.m_iAmount;
        if (beliefYield.m_iPerXItems > 0) {
            xTemp = xTemp / GameCore::FixedPoint(beliefYield.m_iPerXItems);
            xReturnValue = xReturnValue + xTemp;
        }
    }
    return xReturnValue;
}

// Linux XP2 RVA 0x2b5efd0
void Religion::SpreadReligiousPressure(GameCore::ReligionTypes eWinningReligion,
                                        GameCore::ReligionTypes eLosingReligion,
                                        GameCore::PlotCoord kLocation,
                                        GameCore::PlayerTypes eResponsiblePlayer,
                                        int iPressure,
                                        GameCore::FixedPoint xPressureRemoved,
                                        int iRange) {
    for (auto* pkLoopPlayer : GameCore::Player::Manager::GetInstance().EditWasEverAlive()) {
        const auto ePlayersReligion = pkLoopPlayer->GetReligion().GetReligionTypeCreated();
        auto& kPlayerCities = pkLoopPlayer->EditCities();
        for (auto city = kPlayerCities.Begin(); city != kPlayerCities.End(); ++city) {
            if (Context::Globals::GetMap()->GetPlotDistance(city->GetLocation(), kLocation) <= iRange) {
                FixedPoint xPressureAdded(iPressure);
                if (xPressureRemoved > FixedPoint(0) &&
                    !(city->GetReligion().IsReligionIgnoreCombat() &&
                      ePlayersReligion != ReligionTypes::NO_RELIGION && ePlayersReligion == eLosingReligion)) {
                    city->EditReligion().RemovePressureOneReligion(
                        eLosingReligion, xPressureRemoved, eResponsiblePlayer);
                    if (Context::Globals::GetLocalPlayerVisibility().IsVisible(city->GetLocation())) {
                        if (const auto* pkReligion = Game::Religion::Get().GetReligion(eLosingReligion)) {
                            Localization::String szString = Localization::Lookup("LOC_KILL_FAITH_MINUS");
                            szString << iPressure;
                            szString << pkReligion->GetName().c_str();
                            Reporting::Event::Send(
                                Reporting::Event::Type(0x45b517d6, static_cast<uint>(YIELD_FAITH)),
                                city->GetComponentID(), city->GetLocation(), szString);
                        }
                    }
                }
                if (eWinningReligion != ReligionTypes::NO_RELIGION &&
                    (!city->GetReligion().IsReligionIgnoreCombat() ||
                     ePlayersReligion == ReligionTypes::NO_RELIGION || ePlayersReligion == eWinningReligion)) {
                    city->EditReligion().AddReligiousPressure(
                        City::FOLLOWER_CHANGE_RELIGIOUS_COMBAT, eWinningReligion,
                        xPressureAdded, PlayerTypes::NO_PLAYER);
                    if (Context::Globals::GetLocalPlayerVisibility().IsVisible(city->GetLocation())) {
                        if (const auto* pkReligion = Game::Religion::Get().GetReligion(eWinningReligion)) {
                            Localization::String szString = Localization::Lookup("LOC_KILL_FAITH_PLUS");
                            szString << iPressure;
                            szString << pkReligion->GetName().c_str();
                            Reporting::Event::Send(
                                Reporting::Event::Type(0x45b517d6, static_cast<uint>(YIELD_FAITH)),
                                city->GetComponentID(), city->GetLocation(), szString);
                        }
                    }
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2b604b0
int Religion::GetFaithFromPeacefulReligionFounders() const {
    int iReturnValue = m_iFaithPerPeacefulReligionFounder.get();
    if (0 < iReturnValue) {
        int iCount = 0;
        const auto& players = GameCore::Context::Globals::GetPlayerManager().GetAliveMajors();
        for (auto* const player : players) {
            if (player->GetID() != GetPlayer().GetID() &&
                !GetPlayer().GetDiplomacy().HasMet(player->GetID()))
                continue;
            if (player->GetReligion().HasCreatedReligion() && !player->GetDiplomacy().IsAtWarWithAnyMajorCiv())
                ++iCount;
        }
        return iReturnValue * iCount;
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2b610d0
void Religion::ChangeNumBeliefsEarned(int iNewValue) {
    m_iNumBeliefsEarned += iNewValue;
    const GameCore::Game::ReligionData* pReligion =
        m_pGameReligion->GetReligionCreatedByPlayer(GetPlayer().GetID());
    if (pReligion) {
        const int iReligionBeliefs = pReligion->GetNumBeliefs();
        if (iReligionBeliefs > m_iNumBeliefsEarned.get())
            m_iNumBeliefsEarned = iReligionBeliefs;
        else if (iNewValue >= 1)
            for (uint i = 0; i < iNewValue; ++i)
                m_pPlayer->GetSignals().OnReligiousBeliefAdded.Dispatch();
    } else if (0 < iNewValue) {
        for (int i = 0; i < iNewValue; ++i)
            m_pPlayer->GetSignals().OnReligiousBeliefAdded.Dispatch();
    }
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0xb3495127u, 0xb0cb22d9u), static_cast<int>(GetPlayer().GetID()));
    CheckNotifications();
}

// Linux XP2 RVA 0x2b61230
void Religion::SetHolyCity(GameCore::City::Instance* pkCity) {
    if (!pkCity) return;
    m_kHolyCityCoord = pkCity->GetLocation();
    GameCore::Reporting::Event::Send(
        0x305c2e09u, pkCity->GetComponentID());
}

// Linux XP2 RVA 0x2b613c0
GameCore::City::Instance* Religion::GetNearestRelicSlot(
    GameCore::PlotCoord kInputLocation, GameCore::BuildingTypes& eReturnedBuildingType,
    int& iReturnedSlot) const {
    GameCore::City::Instance* pkBestRelicCity = nullptr;
    int iBestRelicDistance = 0x7fffffff;
    GameCore::BuildingTypes eBestRelicBuilding = GameCore::BuildingTypes::NO_BUILDING;
    int iBestSlot = -1;

    const auto& greatWorkObjects = GameCore::Definitions::GetGreatWorkObjectTypeDefinitions();
    const uint uiGreatWorkObject_Relic = GameCore::Utilities::MakeHash("GREATWORKOBJECT_RELIC");
    const auto* const relicObject = greatWorkObjects.Find(uiGreatWorkObject_Relic);
    if (relicObject) {
        const auto& playerCities = GetPlayer().GetCities();
        const auto& validBuildings = relicObject->GetBuildingCollection();
        for (const auto* building : validBuildings) {
            if (!building) continue;
            const auto eBuilding = static_cast<GameCore::BuildingTypes>(building->GetCollectionIndex());
            for (const auto& city : playerCities) {
                const auto& cityBuildings = city.GetBuildings();
                if (!cityBuildings.HasBuilding(eBuilding)) continue;
                const int freeSlot = cityBuildings.GetFreeSlot(eBuilding);
                if (freeSlot == -1) continue;

                const int iPlotIndex = cityBuildings.GetBuildingLocation(eBuilding);
                const auto kBuildingLocation = GameCore::Context::Globals::GetMap()->GetPlotXY(iPlotIndex);
                if (kInputLocation.IsValid()) {
                    const int iDistance = GameCore::Context::Globals::GetMap()->GetPlotDistance(
                        kBuildingLocation, kInputLocation);
                    if (iDistance < iBestRelicDistance) {
                        pkBestRelicCity = const_cast<GameCore::City::Instance*>(&city);
                        iBestRelicDistance = iDistance;
                        eBestRelicBuilding = eBuilding;
                        iBestSlot = freeSlot;
                    }
                } else {
                    // Callers with no origin only query whether any city has a slot.
                    return const_cast<GameCore::City::Instance*>(&city);
                }
            }
        }
    }
    if (pkBestRelicCity) {
        eReturnedBuildingType = eBestRelicBuilding;
        iReturnedSlot = iBestSlot;
    }
    return pkBestRelicCity;
}

// Linux XP2 RVA 0x2b61000
void Religion::SetPantheon(GameCore::BeliefTypes ePantheon) {
    m_ePantheonType = ePantheon;
}

// Linux XP2 RVA 0x2b61200
void Religion::SetGreatPersonFounder(GameCore::GreatPersonIndividualTypes eGreatPersonIndividual) {
    m_eGreatPersonFounder = eGreatPersonIndividual;
}

// Linux XP2 RVA 0x2b61290
bool Religion::HasLaunchedInquisition() const {
    return m_bInquisition.get() != 0;
}

// Linux XP2 RVA 0x2b61600
bool Religion::GainsAllFollowerBeliefs() const {
    return m_bGainsAllFollowerBeliefs.get();
}

// Linux XP2 RVA 0x2b61610
void Religion::SetGainsAllFollowerBeliefs(bool bNewValue) {
    m_bGainsAllFollowerBeliefs = bNewValue;
}

// Linux XP2 RVA 0x2b60be0
GameCore::Game::ReligionData * Religion::GetReligionCreated() const {
    return m_pGameReligion->GetReligionCreatedByPlayer(GetPlayer().GetID());
}

// Linux XP2 RVA 0x2b61220
GameCore::City::Instance * Religion::GetHolyCity() const {
    return City::CManager::EditCityAt(m_kHolyCityCoord.get());
}

// Linux XP2 RVA 0x2b612a0
void Religion::SetLaunchedInquisition(bool bNewValue) {
    m_bInquisition = static_cast<int>(bNewValue);
}

// Linux XP2 RVA 0x2b61630
void Religion::SetTreatHolySitesAsHolyCities(bool bValue) {
    m_bTreatHolySitesAsHolyCity = static_cast<int>(bValue);
}

// Linux XP2 RVA 0x2b61650
void Religion::SetAdoptsAllyFoundedReligions(bool bshouldAdopt) {
    m_bAdoptsAllyFoundedReligions = static_cast<int>(bshouldAdopt);
}

// Linux XP2 RVA 0x2b61670
void Religion::SetTreatAllyCapitalAsHolyCity(bool bValue) {
    m_bTreatAllyCapitalAsHolyCity = static_cast<int>(bValue);
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2b60ff0
GameCore::BeliefTypes GameCore::Player::Religion::GetPantheon() const { return m_ePantheonType.get(); }

namespace GameCore::Player {

// Linux XP2 RVA 0x2b61690
int Religion::GetSpreadModifier() const {
    int modifier = m_iSpreadMultiplier.get();
    if (m_eSpreadEnhancingTech != TechTypes(-1) && GetPlayer().GetTechs().HasTech(m_eSpreadEnhancingTech.get()))
        modifier += m_iTechEnabledSpreadMultiplier.get();
    return modifier;
}

// Linux XP2 RVA 0x2b5edc0
void Religion::Uninitialize() {
    m_syncArchive.SetID(0xffffffffu);
    m_pPlayer = nullptr;
    m_pGameReligion = nullptr;
    m_kGreatPersonActivatedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2b5d9b0
Religion::Religion(GameCore::Player::Instance* pPlayer)
    : m_syncArchive(*this, AutoVariableString("PlayerReligion"), AutoVariable::GetSyncManager()),
      m_pPlayer(pPlayer),
      m_xFaithBalance(AutoVariableString("m_xFaithBalance"), m_syncArchive),
      m_xFaithRateChange(AutoVariableString("m_xFaithRateChange"), m_syncArchive),
      m_ePantheonType(AutoVariableString("m_ePantheonType"), m_syncArchive),
      m_iNumBeliefsEarned(AutoVariableString("m_iNumBeliefsEarned"), m_syncArchive),
      m_eGreatPersonFounder(AutoVariableString("m_eGreatPersonFounder"), m_syncArchive),
      m_kHolyCityCoord(AutoVariableString("m_kHolyCityCoord"), m_syncArchive),
      m_BeliefYields(AutoVariableString("m_BeliefYields"), m_syncArchive),
      m_BuildingYieldModifiers(AutoVariableString("m_BuildingYieldModifiers"), m_syncArchive),
      m_iReligionBuildingDiscount(AutoVariableString("m_iReligionBuildingDiscount"), m_syncArchive),
      m_iSpreadDistance(AutoVariableString("m_iSpreadDistance"), m_syncArchive),
      m_iCombatLoss(AutoVariableString("m_iCombatLoss"), m_syncArchive),
      m_bInquisition(AutoVariableString("m_bInquisition"), m_syncArchive),
      m_bGainsAllFollowerBeliefs(AutoVariableString("m_bGainsAllFollowerBeliefs"), m_syncArchive),
      m_bFounderBeliefOfMajorityReligion(AutoVariableString("m_bFounderBeliefOfMajorityReligion"), m_syncArchive),
      m_iFaithPerPeacefulReligionFounder(AutoVariableString("m_iFaithPerPeacefulReligionFounder"), m_syncArchive),
      m_iSpreadMultiplier(AutoVariableString("m_iSpreadMultiplier"), m_syncArchive),
      m_eSpreadEnhancingTech(AutoVariableString("m_eSpreadEnhancingTech"), m_syncArchive),
      m_iTechEnabledSpreadMultiplier(AutoVariableString("m_iTechEnabledSpreadMultiplier"), m_syncArchive),
      m_iNaturalWonderRelic(AutoVariableString("m_iNaturalWonderRelic"), m_syncArchive),
      m_iFaithFromDispersal(AutoVariableString("m_iFaithFromDispersal"), m_syncArchive),
      m_iReligiousPressurePerGreatPersonActivated(AutoVariableString("m_iReligiousPressurePerGreatPersonActivated"), m_syncArchive),
      m_aiEnableWallAttackWholeGameSameReligion(AutoVariableString("m_aiEnableWallAttackWholeGameSameReligion"), m_syncArchive),
      m_iStartInquisitionCharges(AutoVariableString("m_iStartInquisitionCharges"), m_syncArchive),
      m_iSpreadTradeRoutePressureDestinationModifier(AutoVariableString("m_iSpreadTradeRoutePressureDestinationModifier"), m_syncArchive),
      m_iSpreadTradeRoutePressureOriginModifier(AutoVariableString("m_iSpreadTradeRoutePressureOriginModifier"), m_syncArchive),
      m_iAddFaithHarvestModifier(AutoVariableString("m_iAddFaithHarvestModifier"), m_syncArchive),
      m_iAddFaithChopModifier(AutoVariableString("m_iAddFaithChopModifier"), m_syncArchive),
      m_iAddFaithBarbarianPlunderModifier(AutoVariableString("m_iAddFaithBarbarianPlunderModifier"), m_syncArchive),
      m_bAdoptsAllyFoundedReligions(AutoVariableString("m_bAdoptsAllyFoundedReligions"), m_syncArchive),
      m_bTreatAllyCapitalAsHolyCity(AutoVariableString("m_bTreatAllyCapitalAsHolyCity"), m_syncArchive),
      m_bTreatHolySitesAsHolyCity(AutoVariableString("m_bTreatHolySitesAsHolyCity"), m_syncArchive),
      m_aUnitsReligionStrengthByReligion(AutoVariableString("m_aUnitsReligionStrengthByReligion"), m_syncArchive) {}

// Linux XP2 RVA 0x2b5e830
void Religion::Initialize(GameCore::Player::Instance* pPlayer, GameCore::Game::Religion* pGameReligion) {
    m_pPlayer = pPlayer;
    m_pGameReligion = pGameReligion;
    m_syncArchive.SetID(GameCore::Player::ComponentID(GetPlayer().GetID(), 0,
        GameCore::Player::ComponentID::PLAYER_RELIGION).GetBits());

    const uint iReligionCount = GameCore::Definitions::GetReligionDefinitions().GetCount();
    m_aUnitsReligionStrengthByReligion.edit().clear();
    m_aUnitsReligionStrengthByReligion.edit().resize(iReligionCount, 0);

    m_kGreatPersonActivatedHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnGreatPersonActivated.Subscribe(
        GameCore::Message::Slot(this, &Religion::OnGreatPersonActivated));
    Reset();
}

// Linux XP2 RVA 0x2b5eaa0
void Religion::Reset() {
    m_xFaithBalance = GameCore::FixedPoint(0);
    m_xFaithRateChange = GameCore::FixedPoint(0);
    m_ePantheonType = GameCore::BeliefTypes(-1);
    m_iNumBeliefsEarned = 0;
    m_eGreatPersonFounder = GameCore::GreatPersonIndividualTypes(-1);
    m_kHolyCityCoord.edit().x = -9999;
    m_kHolyCityCoord.edit().y = -9999;
    m_BeliefYields.edit().clear();
    m_BuildingYieldModifiers.edit().clear();
    m_iReligionBuildingDiscount = 0;
    m_iSpreadDistance = GameCore::Context::Globals::GetParameters()->RELIGION_SPREAD_ADJACENT_CITY_DISTANCE();
    m_iCombatLoss = 0;
    m_iAddFaithHarvestModifier = 0;
    m_iAddFaithChopModifier = 0;
    m_iAddFaithBarbarianPlunderModifier = 0;
    m_bAdoptsAllyFoundedReligions = 0;
    m_bTreatAllyCapitalAsHolyCity = 0;
    m_bTreatHolySitesAsHolyCity = 0;
    m_bInquisition = 0;
    m_bGainsAllFollowerBeliefs = false;
    m_bFounderBeliefOfMajorityReligion = false;
    m_iFaithPerPeacefulReligionFounder = 0;
    m_iSpreadMultiplier = 0;
    m_eSpreadEnhancingTech = GameCore::TechTypes(-1);
    m_iTechEnabledSpreadMultiplier = 0;
    m_iNaturalWonderRelic = 0;
    m_iFaithFromDispersal = 0;
    m_iReligiousPressurePerGreatPersonActivated = 0;
    m_aiEnableWallAttackWholeGameSameReligion = 0;
    m_aiEnableWallAttackWholeGameSameReligionPromotionClass.edit().clear();
    m_aiEnableWallAttackWholeGameSameReligionPromotionClass.edit().resize(
        GameCore::Definitions::GetUnitPromotionClassDefinitions().GetCount(), 0);
    m_iStartInquisitionCharges = -1;
    m_iSpreadTradeRoutePressureDestinationModifier = 0;
    m_iSpreadTradeRoutePressureOriginModifier = 0;
}

// Linux XP2 RVA 0x2b5e980
void Religion::OnGreatPersonActivated(GameCore::Unit::Instance* unit,
                                      GameCore::GreatPersonIndividualTypes greatPersonType) {
    if (!unit || greatPersonType == GameCore::GreatPersonIndividualTypes(-1)) return;
    if (unit->GetOwner() != m_pPlayer->GetID()) return;
    if (!unit->GetPlot()) return;
    if (GetReligiousPressurePerGreatPersonActivated() <= 0) return;

    GameCore::ReligionTypes eReligion = GetReligionTypeCreated();
    if (eReligion != GameCore::ReligionTypes(-1)) {
        eReligion = GetReligionTypeCreated();
    } else {
        if (GetReligionInMajorityOfCities() == GameCore::ReligionTypes(-1)) return;
        eReligion = GetReligionInMajorityOfCities();
    }
    if (eReligion == GameCore::ReligionTypes(-1)) return;

    const int iRange = GameCore::Context::Globals::GetParameters()->RELIGION_SPREAD_RANGE_COMBAT_VICTORY();
    SpreadReligiousPressure(eReligion, GameCore::ReligionTypes(-1), unit->GetLocation(), unit->GetOwner(),
        GetReligiousPressurePerGreatPersonActivated(), GameCore::FixedPoint(-1), iRange);
}

} // namespace GameCore::Player

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Player {
Religion::~Religion() = default;
}

namespace GameCore::Player {

bool Religion::GetEnableWallAttackWholeGameSameReligionPromotionClass(
    GameCore::UnitPromotionClassTypes ePromotionClass) const {
    const int iIndex = static_cast<int>(GameCore::Types::GetIndex(ePromotionClass));
    const int iSize = static_cast<int>(m_aiEnableWallAttackWholeGameSameReligionPromotionClass.get().size());
    if (iIndex == -1 || iSize <= iIndex) return false;
    return m_aiEnableWallAttackWholeGameSameReligionPromotionClass.get()[static_cast<uint>(iIndex)] > 0;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2b61790
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::BeliefYield & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2b617e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::ReligionBuildingYieldModifier & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b60fb0
bool Religion::CanAffordPlot(uint uiCityID, GameCore::PlotCoord & location) const {
    return false;
}

// Linux XP2 RVA 0x2b612c0
void Religion::CreateRelic(GameCore::PlotCoord kLocation, GameCore::RelicSource eRelicSource) {
    GameCore::BuildingTypes eBuilding = GameCore::BuildingTypes(-1);
    int iSlot = -1;
    GameCore::City::Instance* pkCity = GetNearestRelicSlot(kLocation, eBuilding, iSlot);
    if (!pkCity) return;
    const GameCore::GreatWorkTypes eGreatWork =
        GameCore::Game::Culture::Edit().AddRelic(pkCity, eBuilding, iSlot, eRelicSource);
    if (eGreatWork == GameCore::GreatWorkTypes(-1)) return;
    GameCore::Player::UnitID kPlayerID(m_pPlayer->GetID(), uint(-1));
    const GameCore::GreatWorkListIndex iWork = pkCity->GetBuildings().GetGreatWorkInSlot(eBuilding, iSlot);
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0x1a71e9f0u), kPlayerID, pkCity->GetLocation(), static_cast<int>(eBuilding),
        static_cast<int>(iWork));
}

} // namespace GameCore::Player
