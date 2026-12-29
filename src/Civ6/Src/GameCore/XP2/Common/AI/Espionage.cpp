#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Reconstruction/inc/GameCore/AI/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Promote.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyDisruptRocketry.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyGainSources.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyGreatWorkHeist.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyListeningPost.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyRecruitPartisans.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpySabotageProduction.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpySiphonFunds.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyStealTechBoost.h"
#include "Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyFabricateScandal.h"
#include "Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyFomentUnrest.h"
#include "Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyNeutralizeGovernor.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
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
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_BitField.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include <algorithm>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
#include <iterator>
#include "Reconstruction/src/AutoVariable/ToString.inl"

namespace Serialization {

// Linux XP2 RVA 0x20af660
OStream& operator<<(OStream& stream, const GameCore::AI::EspionageCityAnalysis& value) {
    const int version = 3;
    stream << version;
    stream << value.m_cityId;
    WriteArray(stream, value.m_actionValues, 11);
    stream << value.m_numCaptures;
    return stream;
}

// Linux XP2 RVA 0x20af6c0
IStream& operator>>(IStream& stream, GameCore::AI::EspionageCityAnalysis& value) {
    int version;
    stream >> version;
    stream >> value.m_cityId;
    if (version <= 1) {
        GameCore::FixedPoint previousValue;
        stream >> previousValue;
        GameCore::AI::EspionageAct previousAction;
        EnumFromStream(stream, previousAction);
    }
    ReadArrayVersioned(stream, value.m_actionValues, 11, version, 2, GameCore::AI::ValueManager::INVALID_PV);
    ReadVersioned(stream, value.m_numCaptures, version, 3, 0);
    return stream;
}

// Linux XP2 RVA 0x20af790
OStream& operator<<(OStream& stream, const GameCore::AI::Espionage& value) {
    const int version = 4;
    stream << version;
    stream << value.m_player->GetID();
    stream << value.m_priority;
    stream << value.m_analyses;
    stream << value.m_doneOffTurn;
    stream << value.m_citySpyMemoryCityId;
    stream << value.m_citySpyMemoryCaptures;
    stream << value.m_citySpyMemoryTurn;
    stream << value.m_spyMissionsAgainstMe;
    return stream;
}

// Linux XP2 RVA 0x20af840
IStream& operator>>(IStream& stream, GameCore::AI::Espionage& value) {
    int version;
    stream >> version;
    GameCore::PlayerTypes player;
    stream >> player;
    value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(player);
    stream >> value.m_priority;
    stream >> value.m_analyses;
    ReadVersioned(stream, value.m_doneOffTurn, version, 2, false);
    ReadVersioned(stream, value.m_citySpyMemoryCityId, version, 3, value.m_citySpyMemoryCityId);
    ReadVersioned(stream, value.m_citySpyMemoryCaptures, version, 3, value.m_citySpyMemoryCaptures);
    ReadVersioned(stream, value.m_citySpyMemoryTurn, version, 3, value.m_citySpyMemoryTurn);
    ReadVersioned(stream, value.m_spyMissionsAgainstMe, version, 4, value.m_spyMissionsAgainstMe);
    value.m_spyMissionsAgainstMe.edit().resize(11, 0);
    value.InitializeSignals();
    value.InitArchive();
    value.m_Initialized = true;
    return stream;
}

} // namespace Serialization

// (conversion instantiation removed)

namespace GameCore::AI {
extern AiEvent AI_EVENT_MANAGE_SPY;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20b2040
void Espionage::DoTurnActivate(GameCore::AI::Control::ControlPriority priority,
                               bool firstActivation) {
    if (priority != m_priority.get() || m_player->IsHuman() || !firstActivation) return;

    GameEffects::DatabaseUtility & databaseUtility =
        GameCore::Context::Globals::GetGame()->GetGameEffects()->GetDatabaseUtility();
    const char * modQuery = databaseUtility.GetUnitPromotionModifiersSql();
    GameCore::Interfaces::ILogFile1 * log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(AI_ESPIONAGE_LOGGING);
    if (log && log->IsEnabled()) {
        const int gameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        for (const GameCore::AI::EspionageCityAnalysis & analysis : m_analyses.get()) {
            const GameCore::City::Instance * city =
                GameCore::City::CManager::GetCity(analysis.GetCity());
            if (!city) continue;
            String::Basic extraInfo;
            String::Basic number;
            for (const GameCore::FixedPoint & mission : analysis) {
                number.Format(", %3.2f", mission.AsFloat());
                extraInfo.Append(number.c_str());
            }
            String::Basic logInfo;
            logInfo.Format("%d, %d, %s", gameTurn, m_player->GetID(), city->GetName());
            logInfo.Append(extraInfo);
            log->Message(logInfo.c_str());
        }
    }

    const int clearTurn = static_cast<int>(
        static_cast<unsigned>(GameCore::Game::GetInstance().GetCurrentGameTurn()) -
        static_cast<unsigned>(GameCore::Game::GetInstance().GetGlobalAi().GetHorizon(
            GameCore::AI::ValueHorizon::STANDARD)));
    bool removedItem;
    do {
        removedItem = false;
        for (unsigned i = 0; i < m_citySpyMemoryTurn.get().size(); ++i) {
            if (m_citySpyMemoryTurn.get().at(i) < clearTurn) {
                m_citySpyMemoryCityId.edit().erase(
                    m_citySpyMemoryCityId.edit().get_iterator(i));
                m_citySpyMemoryCaptures.edit().erase(
                    m_citySpyMemoryCaptures.edit().get_iterator(i));
                m_citySpyMemoryTurn.edit().erase(
                    m_citySpyMemoryTurn.edit().get_iterator(i));
                removedItem = true;
                break;
            }
        }
    } while (removedItem);

    for (GameCore::Unit::Instance & unit : m_player->EditUnits()) {
        if (unit.GetType() == static_cast<GameCore::UnitTypes>(-1) || unit.IsDelayedDeath()) continue;
        if (unit.GetAiController() != 0xffffffffu || !unit.GetDefinition()->IsSpy() ||
            !unit.GetPlot()) continue;
        if (unit.GetExperience().CanPromote()) {
            const GameCore::Unit::Experience & experience = unit.GetExperience();
            GameCore::UnitPromotionTypes bestPromotion = static_cast<GameCore::UnitPromotionTypes>(-1);
            GameCore::FixedPoint bestValue(0);
            const GameCore::FixedPoint promotionDiscount = m_player->GetGrandStrategicAI().GetPlayerDiscount();
            for (GameCore::Definition::UnitPromotion * const & promotion :
                 GameCore::Definitions::GetUnitPromotionDefinitions()) {
                const GameCore::UnitPromotionTypes promotionType =
                    static_cast<GameCore::UnitPromotionTypes>(promotion->GetCollectionIndex());
                if (!experience.CanEarnPromotion(promotionType, false)) continue;
                GameEffects::ModifierDefinitionReferenceList modifiers =
                    databaseUtility.GetModifierDefinitions(modQuery,
                                                           promotion->GetUnitPromotionType());
                ::Types::Vector<GameCore::AI::ModifierAnalyzer,
                                ::Types::LinearAlloc::Default<1, 0>> modList;
                modList.reserve(static_cast<unsigned int>(modifiers.size()));
                for (std::shared_ptr<GameEffects::IModifierDefinition> & mod : modifiers) {
                    auto & analyzer = modList.emplace_back();
                    GameCore::Context::Globals::GetGame()->GetGlobalAi().GetEffectAnalyzer()
                        .InitializeModifierAnalysis(mod, analyzer);
                }
                const GameCore::FixedPoint promotionValue = GameCore::AI::ValueManager::Value(
                    promotionType, promotionDiscount, 0,
                    GameCore::Context::Globals::GetGame()->GetGlobalAi().GetHorizon(
                        GameCore::AI::ValueHorizon::SHORT),
                    unit, &modList);
                if (promotionValue > bestValue) {
                    bestValue = promotionValue;
                    bestPromotion = promotionType;
                }
            }
            if (bestPromotion != static_cast<GameCore::UnitPromotionTypes>(-1)) {
                GameCore::Unit::Commands::Request request;
                GameCore::Unit::Commands::Promote::MakeRequests(bestPromotion, &request);
                if (GameCore::Unit::Commands::Manager::Edit().CanStart(&unit, request, false, nullptr))
                    GameCore::Unit::Commands::Manager::Edit().Start(&unit, request);
            }
        } else {
            GameCore::AI::GameModifierAnalysis trigger;
            trigger.UnitList.push_back(unit.GetID());
            GameCore::FixedPoint bestValue(0);
            for (const GameCore::AI::EspionageCityAnalysis & analysis : m_analyses.get()) {
                const GameCore::City::Instance * city =
                    GameCore::City::CManager::GetCity(analysis.GetCity());
                if (!city) continue;
                for (int spyAction = 0; spyAction < static_cast<int>(GameCore::AI::EspionageAct::NUM_ESPIONAGE_ACTIONS); ++spyAction) {
                    GameCore::FixedPoint baseScore = analysis.GetBaseScoreFor(
                        static_cast<GameCore::AI::EspionageAct>(spyAction));
                    if (!(baseScore > bestValue)) continue;
                    const GameCore::UnitOperationTypes operationType =
                        GetUnitOperationOperationType(
                            static_cast<GameCore::AI::EspionageAct>(spyAction));
                    GameCore::FixedPoint odds =
                        GameCore::Rules::Espionage::Get().GetResultProbability(
                            GameCore::Rules::EspionageResultTypes::ESPIONAGE_SUCCESS_MUST_ESCAPE,
                            operationType, &unit, nullptr, city->GetLocation()) +
                        GameCore::Rules::Espionage::Get().GetResultProbability(
                            GameCore::Rules::EspionageResultTypes::ESPIONAGE_SUCCESS_UNDETECTED,
                            operationType, &unit, nullptr, city->GetLocation());
                    baseScore *= odds;
                    if (baseScore > bestValue) {
                        const int timeNeeded =
                            GameCore::Rules::Espionage::Get().GetTimeToComplete(operationType, &unit);
                        baseScore = GameCore::AI::ValueManager::DiscountFixedAmount(
                            baseScore, m_player->GetGrandStrategicAI().GetPlayerDiscount(), timeNeeded);
                        if (baseScore > bestValue) {
                            bestValue = baseScore;
                            trigger.Plot = city->GetPlot();
                        }
                    }
                }
            }
            if (bestValue > GameCore::FixedPoint(0)) {
                m_player->GetSignals().OnAiUnitEvent.Dispatch(
                    GameCore::AI::AI_EVENT_MANAGE_SPY, &trigger);
            }
        }
        unit.SetProcessedTurn(true);
    }
}

// Linux XP2 RVA 0x20b1c40
bool Espionage::Initialize(GameCore::Player::Instance * player) {
    if (m_Initialized) return true;
    m_player = player;
    m_doneOffTurn = false;
    InitArchive();
    InitializeSignals();
    m_citySpyMemoryCityId.edit().clear();
    m_citySpyMemoryCaptures.edit().clear();
    m_citySpyMemoryTurn.edit().clear();
    m_spyMissionsAgainstMe.edit().assign(static_cast<unsigned>(EspionageAct::NUM_ESPIONAGE_ACTIONS), 0);
    m_Initialized = true;
    return true;
}

// Linux XP2 RVA 0x20b2c70
GameCore::AI::OffTurnProcessingStatus Espionage::DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue) {
    if (m_doneOffTurn.get() || !m_player->GetResearchAI().HasAnalyzedTechTree()
        || !(m_player->GetCultureAI().HasAnalyzedPolicyTree() || m_player->IsBarbarian()))
        return OffTurnProcessingStatus::NOT_PROCESSED;

    const auto& knownCities = m_player->GetTargets().GetKnowledgeBase().GetKnownCities();
    m_analyses.edit().clear();
    m_analyses.edit().reserve(knownCities.size());
    for (const CityKnowledge& knownCity : knownCities) {
        m_analyses.edit().push_back();
        int numCaptures = 0;
        for (size_t i = 0; i < m_citySpyMemoryCityId.get().size(); ++i) {
            if (knownCity.GetId() == m_citySpyMemoryCityId.get().at(i)) {
                numCaptures = m_citySpyMemoryCaptures.get().at(i);
                break;
            }
        }
        m_analyses.edit().back().Initialize(knownCity.GetId(), numCaptures);
    }

    m_analyzer.Initialize(m_analyses.edit(), m_player->GetID());
    GlobalAi& globalAi = Context::Globals::GetGame()->GetGlobalAi();
    globalAi.SubmitJob(m_analyzer, "Espionage");
    globalAi.RunJobs();
    m_doneOffTurn = true;
    return shouldContinue();
}

// Linux XP2 RVA 0x20b1dc0
GameCore::PlayerTypes Espionage::GetOwner() const {
    return m_player->GetID();
}

// Linux XP2 RVA 0x20b13b0
GameCore::UnitOperationTypes Espionage::GetUnitOperationOperationType(
    GameCore::AI::EspionageAct act) {
    switch (static_cast<unsigned>(act)) {
    case 0:
        return GameCore::Unit::Operations::SpyListeningPost::GetOperationType();
    case 1:
        return GameCore::Unit::Operations::SpyGainSources::GetOperationType();
    case 2:
        return GameCore::Unit::Operations::SpyStealTechBoost::GetOperationType();
    case 3:
        return GameCore::Unit::Operations::SpyGreatWorkHeist::GetOperationType();
    case 4:
        return GameCore::Unit::Operations::SpySabotageProduction::GetOperationType();
    case 5:
        return GameCore::Unit::Operations::SpySiphonFunds::GetOperationType();
    case 6:
        return GameCore::Unit::Operations::SpyRecruitPartisans::GetOperationType();
    case 7:
        return GameCore::Unit::Operations::SpyDisruptRocketry::GetOperationType();
    case 8:
        return GameCore::Unit::Operations::XP1::SpyFabricateScandal::GetOperationType();
    case 9:
        return GameCore::Unit::Operations::XP1::SpyFomentUnrest::GetOperationType();
    case 10:
        return GameCore::Unit::Operations::XP1::SpyNeutralizeGovernor::GetOperationType();
    default:
        return static_cast<GameCore::UnitOperationTypes>(-1);
    }
}

// Linux XP2 RVA 0x20b1410
Espionage::Espionage()
    : m_syncArchive(*this, AutoVariableString("AI::Espionage"),
                    AutoVariable::GetSyncManager()),
      m_Initialized(false),
      m_player(nullptr),
      m_priority("m_priority", m_syncArchive, static_cast<Control::ControlPriority>(2), false),
      m_analyses("m_analyses", m_syncArchive),
      m_analyzer(),
      m_citySpyMemoryCityId("m_citySpyMemoryCityId", m_syncArchive),
      m_citySpyMemoryCaptures("m_citySpyMemoryCaptures", m_syncArchive),
      m_citySpyMemoryTurn("m_citySpyMemoryTurn", m_syncArchive),
      m_spyMissionsAgainstMe("m_spyMissionsAgainstMe", m_syncArchive),
      m_startTurnSignal(),
      m_turnActivatedSignal(),
      m_offTurnSignal(),
      m_onSpyDisruptRocketry(),
      m_onSpyGreatWorkHeist(),
      m_onSpyRecruitPartisans(),
      m_onSpySabotageProduction(),
      m_onSpySiphonFunds(),
      m_onSpyStealTechBoost(),
      m_onSpyFabricateScandal(),
      m_onSpyFomentUnrest(),
      m_onSpyNeutralizeGovernor(),
      m_onSpyBreachDam(),
      m_doneOffTurn("m_doneOffTurn", m_syncArchive, false, false) {
    String::Basic number;
    String::Basic extraInfo;
    number.Assign("Game Turn, Player, City");
    for (int i = 0; i < 11; ++i) {
        const GameCore::UnitOperationTypes opType =
            GetUnitOperationType(static_cast<GameCore::AI::EspionageAct>(i));
        const GameCore::Definition::UnitOperation * opDefinition =
            GameCore::Definitions::GetUnitOperationDefinitions().At(
                static_cast<unsigned>(opType));
        if (opDefinition) {
            extraInfo.Format(", %s", opDefinition->GetTypeName());
            number.Append(extraInfo.c_str());
        }
    }
    GameCore::Context::Globals::GetLogging()->SetLogFileName(AI_ESPIONAGE_LOGGING, L"AI_Espionage.csv", 0, number.c_str());
    GameCore::Context::Globals::GetLogging()->SetTypeEnabled(
        AI_ESPIONAGE_LOGGING,
        GameCore::Context::Globals::GetLogging()->IsEnabled(0x10b39140u));
}

// Linux XP2 RVA 0x20b1ad0
GameCore::UnitOperationTypes Espionage::GetUnitOperationType(
    GameCore::AI::EspionageAct act) {
    static const char * const operationNames[11] = {
        "UNITOPERATION_SPY_LISTENING_POST",
        "UNITOPERATION_SPY_GAIN_SOURCES",
        "UNITOPERATION_SPY_STEAL_TECH_BOOST",
        "UNITOPERATION_SPY_GREAT_WORK_HEIST",
        "UNITOPERATION_SPY_SABOTAGE_PRODUCTION",
        "UNITOPERATION_SPY_SIPHON_FUNDS",
        "UNITOPERATION_SPY_RECRUIT_PARTISANS",
        "UNITOPERATION_SPY_DISRUPT_ROCKETRY",
        "UNITOPERATION_SPY_FABRICATE_SCANDAL",
        "UNITOPERATION_SPY_FOMENT_UNREST",
        "UNITOPERATION_SPY_NEUTRALIZE_GOVERNOR"
    };
    const int index = static_cast<int>(act);
    if (static_cast<unsigned>(index) > 10) return static_cast<GameCore::UnitOperationTypes>(-1);
    const char * operationName = operationNames[index];
    const GameCore::Definition::UnitOperation * operationDef =
        GameCore::Definitions::GetUnitOperationDefinitions().Find(
            GameCore::Utilities::MakeHash(operationName));
    if (operationDef) return static_cast<GameCore::UnitOperationTypes>(operationDef->GetCollectionIndex());
    return static_cast<GameCore::UnitOperationTypes>(-1);
}

// Linux XP2 RVA 0x20b1d00
void Espionage::Uninitialize() {
    if (!m_Initialized) return;
    m_startTurnSignal.Unsubscribe();
    m_offTurnSignal.Unsubscribe();
    m_turnActivatedSignal.Unsubscribe();
    m_onSpyDisruptRocketry.Unsubscribe();
    m_onSpyGreatWorkHeist.Unsubscribe();
    m_onSpyRecruitPartisans.Unsubscribe();
    m_onSpySabotageProduction.Unsubscribe();
    m_onSpySiphonFunds.Unsubscribe();
    m_onSpyStealTechBoost.Unsubscribe();
    m_onSpyFabricateScandal.Unsubscribe();
    m_onSpyNeutralizeGovernor.Unsubscribe();
    m_onSpyFomentUnrest.Unsubscribe();
    m_Initialized = false;
    m_syncArchive.SetID(0xfffffffful);
}

// Linux XP2 RVA 0x20af990
void Espionage::InitializeSignals() {
    m_startTurnSignal = m_player->GetSignals().OnStartNewTurn.Subscribe(
        // Linux XP2 RVA 0x20b3160
        [this](const GameCore::AI::Control::ControlPriority&) {
            m_doneOffTurn = false;
            return true;
        });
    m_turnActivatedSignal = m_player->GetSignals().OnTurnActivate.Subscribe(
        GameCore::Message::Slot(this, &Espionage::DoTurnActivate));
    if (m_player->IsMajor()) {
        m_offTurnSignal = m_player->GetSignals().OnOffTurnProcessing.Subscribe(
            GameCore::Message::Slot(this, &Espionage::DoOffTurn));
    }

    GameCore::Game::Signals & gameSignals = GameCore::Game::GetInstance().GetSignals();
    m_onSpyDisruptRocketry = gameSignals.OnSpyDisruptRocketry.Subscribe(
        [this](GameCore::PlayerTypes player, GameCore::City::Instance * city, bool detected) {
            OnSpyMissionCompleted(GameCore::AI::EspionageAct::DISRUPT_ROCKETRY,
                                  player, city, detected);
        });
    m_onSpyGreatWorkHeist = gameSignals.OnSpyGreatWorkHeist.Subscribe(
        [this](GameCore::PlayerTypes player, GameCore::City::Instance * city, bool detected) {
            OnSpyMissionCompleted(GameCore::AI::EspionageAct::STEAL_GREAT_WORK,
                                  player, city, detected);
        });
    m_onSpyRecruitPartisans = gameSignals.OnSpyRecruitPartisans.Subscribe(
        [this](GameCore::PlayerTypes player, GameCore::City::Instance * city, bool detected) {
            OnSpyMissionCompleted(GameCore::AI::EspionageAct::RECRUIT_PARTISANS,
                                  player, city, detected);
        });
    m_onSpySabotageProduction = gameSignals.OnSpySabotageProduction.Subscribe(
        [this](GameCore::PlayerTypes player, GameCore::City::Instance * city, bool detected) {
            OnSpyMissionCompleted(GameCore::AI::EspionageAct::SABOTAGE_PRODUCTION,
                                  player, city, detected);
        });
    m_onSpySiphonFunds = gameSignals.OnSpySiphonFunds.Subscribe(
        [this](GameCore::PlayerTypes player, GameCore::City::Instance * city, bool detected) {
            OnSpyMissionCompleted(GameCore::AI::EspionageAct::STEAL_FUNDS,
                                  player, city, detected);
        });
    m_onSpyStealTechBoost = gameSignals.OnSpyStealTechBoost.Subscribe(
        [this](GameCore::PlayerTypes player, GameCore::City::Instance * city, bool detected) {
            OnSpyMissionCompleted(GameCore::AI::EspionageAct::STEAL_TECH_BOOST,
                                  player, city, detected);
        });
    m_onSpyFabricateScandal = gameSignals.OnSpyFabricateScandal.Subscribe(
        [this](GameCore::PlayerTypes player, GameCore::City::Instance * city, bool detected) {
            OnSpyMissionCompleted(GameCore::AI::EspionageAct::FABRICATE_SCANDAL,
                                  player, city, detected);
        });
    m_onSpyNeutralizeGovernor = gameSignals.OnSpyNeutralizeGovernor.Subscribe(
        [this](GameCore::PlayerTypes player, GameCore::City::Instance * city, bool detected) {
            OnSpyMissionCompleted(GameCore::AI::EspionageAct::NEUTRALIZE_GOVERNOR,
                                  player, city, detected);
        });
    m_onSpyFomentUnrest = gameSignals.OnSpyFomentUnrest.Subscribe(
        [this](GameCore::PlayerTypes player, GameCore::City::Instance * city, bool detected) {
            OnSpyMissionCompleted(GameCore::AI::EspionageAct::FOMENT_UNREST,
                                  player, city, detected);
        });
}

// Linux XP2 RVA 0x20b2bd0
GameCore::UnitOperationTypes Espionage::GetMostUsedSpyMission() const {
    const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> & counts =
        m_spyMissionsAgainstMe.get();
    const int * biggestElement = std::max_element(counts.begin(), counts.end());
    if (biggestElement == counts.end()) return static_cast<GameCore::UnitOperationTypes>(-1);
    const int bestAction = static_cast<int>(biggestElement - counts.begin());
    return GetUnitOperationType(static_cast<GameCore::AI::EspionageAct>(bestAction));
}

// Linux XP2 RVA 0x20b1dd0
GameCore::AI::EspionageAct Espionage::GetBestOpFor(
    GameCore::Player::CityID city, const GameCore::Unit::Instance * spy) const {
    EspionageAct bestAct = static_cast<EspionageAct>(-1);
    FixedPoint bestValue(0);
    const FixedPoint discount = m_player->GetGrandStrategicAI().GetPlayerDiscount();
    for (const EspionageCityAnalysis & analysis : m_analyses.get()) {
        if (!(analysis.GetCity() == city)) continue;
        const City::Instance * target = City::CManager::GetCity(city);
        if (!target) continue;
        for (int i = 0; i < 11; ++i) {
            const EspionageAct act = static_cast<EspionageAct>(i);
            FixedPoint value = analysis.GetBaseScoreFor(act);
            if (!(value > bestValue)) continue;
            const UnitOperationTypes operation = GetUnitOperationOperationType(act);
            const FixedPoint probability = Rules::Espionage::Get().GetResultProbability(
                Rules::EspionageResultTypes::ESPIONAGE_SUCCESS_MUST_ESCAPE, operation, spy, nullptr,
                target->GetLocation()) + Rules::Espionage::Get().GetResultProbability(
                Rules::EspionageResultTypes::ESPIONAGE_SUCCESS_UNDETECTED, operation, spy, nullptr,
                target->GetLocation());
            value *= probability;
            if (!(value > bestValue)) continue;
            const int turns = Rules::Espionage::Get().GetTimeToComplete(operation, spy);
            value = ValueManager::DiscountFixedAmount(value, discount, turns);
            if (value > bestValue) {
                bestValue = value;
                bestAct = act;
            }
        }
    }
    return bestAct;
}

} // namespace GameCore::AI

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::AI {
Espionage::~Espionage() = default;
}

template FixedPointT<8>::FixedPointT(const FixedPointT<8>&);

namespace GameCore {
extern YieldTypes YIELD_GOLD;
extern YieldTypes YIELD_PRODUCTION;
extern PseudoYieldTypes PSEUDOYIELD_GPP_ARTIST;
} // namespace GameCore

namespace GameCore::AI {

// Linux XP2 RVA 0x20b0180
void EspionageAnalyzer::Execute(const uint32 nThreadID) {
    using ::GameCore::Unit::Operations::SpyDisruptRocketry;
    using ::GameCore::Unit::Operations::SpyGreatWorkHeist;
    using ::GameCore::Unit::Operations::SpyRecruitPartisans;
    using ::GameCore::Unit::Operations::SpySabotageProduction;
    using ::GameCore::Unit::Operations::SpySiphonFunds;
    using ::GameCore::Unit::Operations::SpyStealTechBoost;
    namespace XP1 = ::GameCore::Unit::Operations::XP1;

    if (m_analyzers) {
        const Player::Instance& player = Player::Manager::GetInstance().GetPlayer(m_playerId);
        for (EspionageCityAnalysis& analysis : *m_analyzers) {
            std::fill(std::begin(analysis.m_actionValues), std::end(analysis.m_actionValues),
                      ValueManager::INVALID_PV);

            const City::Instance* city = City::CManager::GetCity(analysis.m_cityId);
            if (!city) continue;
            const Player::Instance& owner = Player::Manager::GetInstance().GetPlayer(analysis.m_cityId.GetOwner());

            if (owner.IsMinor()
                && Definitions::GetUnitOperationDefinitions().Find(XP1::SpyFabricateScandal::GetOperationHash())
                && !Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(
                    m_playerId, Espionage::GetUnitOperationOperationType(EspionageAct::FABRICATE_SCANDAL),
                    city->GetLocation())) {
                if (player.GetTargets().GetKnowledgeBase().GetKnownCity(analysis.GetCity())) {
                    const int envoysRemoved =
                        Context::Globals::GetParameters()->ESPIONAGE_FABRICATE_SCANDAL_BASE_ENVOYS_REMOVED();
                    FixedPoint value = ValueManager::InfluenceValue(
                        envoysRemoved, player.GetGrandStrategicAI().GetPlayerDiscount(), 0,
                        Context::Globals::GetGame()->GetGlobalAi().GetHorizon(ValueHorizon::STANDARD), player, owner,
                        &owner.GetDiplomaticAI().GetInfluenceModifiers());
                    if (owner.GetInfluence().GetSuzerain() != PlayerTypes(-1)
                        && owner.GetInfluence().GetSuzerain() != player.GetID()
                        && owner.GetInfluence().GetMostTokensReceived()
                                - owner.GetInfluence().GetTokensReceived(player.GetID()) <= envoysRemoved) {
                        value += FixedPoint(75);
                        if (player.GetDiplomacy().HasDenounced(owner.GetInfluence().GetSuzerain())
                            || player.GetDiplomacy().IsAtWarWith(owner.GetInfluence().GetSuzerain()))
                            value += FixedPoint(75);
                    }
                    for (const auto& major : Player::Manager::GetInstance().GetAliveMajors()) {
                        if (major != &player && Player::Governors::Get(major).GetAssignedGovernor(city)) {
                            value += FixedPoint(25);
                            if (player.GetDiplomacy().HasDenounced(major->GetID())
                                || player.GetDiplomacy().IsAtWarWith(major->GetID()))
                                value += FixedPoint(25);
                        }
                    }
                    analysis.m_actionValues[static_cast<int>(EspionageAct::FABRICATE_SCANDAL)] = 0;
                }
            }

            if (!owner.IsMajor() || owner.GetID() == m_playerId) continue;
            if (player.GetDiplomacy().IsPromiseMade(owner.GetID(), PromiseTypes::PROMISE_DONT_SPY_ON_ME, nullptr,
                                                    nullptr, nullptr))
                continue;

            if (owner.GetID() != m_playerId
                && static_cast<int>(player.GetDiplomacy().GetVisibilityOn(owner.GetID())) <= 3
                && !Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(
                    m_playerId, Espionage::GetUnitOperationOperationType(EspionageAct::LISTENING_POST),
                    city->GetLocation())) {
                FixedPoint value(static_cast<int>(player.GetDiplomacy().GetVisibilityOn(owner.GetID())));
                value += FixedPoint(owner.GetScore() > player.GetScore() ? 2 : 0);
                analysis.m_actionValues[static_cast<int>(EspionageAct::LISTENING_POST)] = value;
            }

            const TechTypes tech = SpyStealTechBoost::FindBestBoostToSteal(m_playerId, owner.GetID());
            if (tech != TechTypes(-1)) {
                const auto* operation =
                    Definitions::GetUnitOperationDefinitions().Find(SpyStealTechBoost::GetOperationHash());
                if (operation
                    && city->GetDistricts().GetDistrict(
                        static_cast<DistrictTypes>(operation->GetTargetDistrictReference()->GetCollectionIndex()), true)
                    && !Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(
                        m_playerId, Espionage::GetUnitOperationOperationType(EspionageAct::STEAL_TECH_BOOST),
                        city->GetDistricts().GetDistrict(
                            static_cast<DistrictTypes>(operation->GetTargetDistrictReference()->GetCollectionIndex()),
                            true)->GetLocation())) {
                    analysis.m_actionValues[static_cast<int>(EspionageAct::STEAL_TECH_BOOST)] =
                        player.GetResearchAI().TechValue(tech);
                }
            }

            for (int i = 0; i < city->GetDistricts().GetNumDistricts(false, false, false, false, false); ++i) {
                const District::Instance* district = city->GetDistricts().GetDistrictByIndex(i);
                if (!Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(
                        m_playerId, Espionage::GetUnitOperationOperationType(EspionageAct::FABRICATE_SCANDAL),
                        district->GetLocation())
                    && SpyGreatWorkHeist::FindBestGreatWorkToSteal(m_playerId, district) != GreatWorkListIndex(-1)) {
                    analysis.m_actionValues[static_cast<int>(EspionageAct::STEAL_GREAT_WORK)] =
                        ValueManager::NormalizePseudoYields(FixedPoint(250), PSEUDOYIELD_GPP_ARTIST, &player,
                                                            PlayerTypes(-1));
                }
            }

            const auto* sabotage =
                Definitions::GetUnitOperationDefinitions().Find(SpySabotageProduction::GetOperationHash());
            if (sabotage
                && city->GetDistricts().GetDistrict(
                    static_cast<DistrictTypes>(sabotage->GetTargetDistrictReference()->GetCollectionIndex()), true)) {
                const District::Instance* district = city->GetDistricts().GetDistrict(
                    static_cast<DistrictTypes>(sabotage->GetTargetDistrictReference()->GetCollectionIndex()), true);
                if (district && district->IsComplete()
                    && !Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(
                        m_playerId, Espionage::GetUnitOperationOperationType(EspionageAct::SABOTAGE_PRODUCTION),
                        district->GetLocation())) {
                    FixedPoint value(0);
                    ::Types::Vector<BuildingTypes, ::Types::LinearAlloc::Default<1, 0>> buildings;
                    city->GetBuildings().GetBuildingsAtLocation(district->GetPlot()->GetIndex(), buildings);
                    for (const BuildingTypes& building : buildings)
                        value += FixedPoint(
                            Definitions::GetBuildingDefinitions().At(static_cast<uint>(building))->GetCost() * 0.5f);
                    value = ValueManager::NormalizeYields(value, YIELD_PRODUCTION, &player);
                    analysis.m_actionValues[static_cast<int>(EspionageAct::SABOTAGE_PRODUCTION)] = value;
                }
            }

            const auto* siphon = Definitions::GetUnitOperationDefinitions().Find(SpySiphonFunds::GetOperationHash());
            if (siphon
                && city->GetDistricts().GetDistrict(
                    static_cast<DistrictTypes>(siphon->GetTargetDistrictReference()->GetCollectionIndex()), true)) {
                const District::Instance* district = city->GetDistricts().GetDistrict(
                    static_cast<DistrictTypes>(siphon->GetTargetDistrictReference()->GetCollectionIndex()), true);
                if (district && district->IsComplete()
                    && !Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(
                        m_playerId, Espionage::GetUnitOperationOperationType(EspionageAct::STEAL_FUNDS),
                        district->GetLocation())) {
                    FixedPoint value = city->GetYield(YIELD_GOLD) * FixedPoint(siphon->GetTurns());
                    value = ValueManager::NormalizeYields(value, YIELD_GOLD, &player);
                    analysis.m_actionValues[static_cast<int>(EspionageAct::STEAL_FUNDS)] = value;
                }
            }

            const auto* partisans =
                Definitions::GetUnitOperationDefinitions().Find(SpyRecruitPartisans::GetOperationHash());
            const bool isFriend = player.GetDiplomacy().HasDeclaredFriendship(owner.GetID());
            if (partisans && !isFriend
                && city->GetDistricts().GetDistrict(
                    static_cast<DistrictTypes>(partisans->GetTargetDistrictReference()->GetCollectionIndex()), true)) {
                const District::Instance* district = city->GetDistricts().GetDistrict(
                    static_cast<DistrictTypes>(partisans->GetTargetDistrictReference()->GetCollectionIndex()), true);
                if (district && district->IsComplete()
                    && !Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(
                        m_playerId, Espionage::GetUnitOperationOperationType(EspionageAct::RECRUIT_PARTISANS),
                        district->GetLocation())) {
                    const CityKnowledge* known = player.GetTargets().GetKnowledgeBase().GetKnownCity(analysis.GetCity());
                    if (known)
                        analysis.m_actionValues[static_cast<int>(EspionageAct::RECRUIT_PARTISANS)] =
                            ValueManager::CityValue(*known, &player);
                }
            }

            const auto* rocketry =
                Definitions::GetUnitOperationDefinitions().Find(SpyDisruptRocketry::GetOperationHash());
            if (rocketry
                && city->GetDistricts().GetDistrict(
                    static_cast<DistrictTypes>(rocketry->GetTargetDistrictReference()->GetCollectionIndex()), true)) {
                const District::Instance* district = city->GetDistricts().GetDistrict(
                    static_cast<DistrictTypes>(rocketry->GetTargetDistrictReference()->GetCollectionIndex()), true);
                if (district && district->IsComplete()
                    && !Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(
                        m_playerId, Espionage::GetUnitOperationOperationType(EspionageAct::DISRUPT_ROCKETRY),
                        district->GetLocation())) {
                    if (player.GetTargets().GetKnowledgeBase().GetKnownCity(analysis.GetCity())) {
                        FixedPoint value((player.GetDiplomaticAI().GetNumMajorsMet()
                                          - player.GetDiplomaticAI().GetThreatRanking(owner.GetID())) * 150);
                        if (city->GetBuildQueue().GetCurrentProductionProject() != ProjectTypes(-1)
                            && Definitions::GetProjectDefinitions()
                                   .At(static_cast<uint>(city->GetBuildQueue().GetCurrentProductionProject()))
                                   ->IsSpaceRace())
                            value *= FixedPoint(3);
                        analysis.m_actionValues[static_cast<int>(EspionageAct::DISRUPT_ROCKETRY)] = value;
                    }
                }
            }

            if (Definitions::GetUnitOperationDefinitions().Find(XP1::SpyFomentUnrest::GetOperationHash())
                && !Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(
                    m_playerId, Espionage::GetUnitOperationOperationType(EspionageAct::FOMENT_UNREST),
                    city->GetLocation())) {
                const CityKnowledge* known = player.GetTargets().GetKnowledgeBase().GetKnownCity(analysis.GetCity());
                if (known
                    && ((known->GetLoyaltyChange() < FixedPoint(0) && known->GetNextHighestIdentity() == m_playerId)
                        || (player.GetDiplomacy().IsAtWarWith(known->GetOwner())
                            && known->GetLoyalty() < FixedPoint(20))))
                    analysis.m_actionValues[static_cast<int>(EspionageAct::FOMENT_UNREST)] =
                        ValueManager::CityValue(*known, &player);
            }

            if (Definitions::GetUnitOperationDefinitions().Find(XP1::SpyNeutralizeGovernor::GetOperationHash())
                && !Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(
                    m_playerId, Espionage::GetUnitOperationOperationType(EspionageAct::NEUTRALIZE_GOVERNOR),
                    city->GetLocation())) {
                const CityKnowledge* known = player.GetTargets().GetKnowledgeBase().GetKnownCity(analysis.GetCity());
                if (known
                    && (player.GetDiplomacy().HasDenounced(known->GetOwner())
                        || player.GetDiplomacy().IsAtWarWith(known->GetOwner()))
                    && Player::Governors::Get(owner).GetAssignedGovernor(known->GetId()))
                    analysis.m_actionValues[static_cast<int>(EspionageAct::NEUTRALIZE_GOVERNOR)] =
                        ValueManager::CityValue(*known, &player);
            }

            if (analysis.m_numCaptures > 0) {
                for (FixedPoint& value : analysis.m_actionValues)
                    if (value > FixedPoint(0)) value -= FixedPoint(analysis.m_numCaptures * 150);
            }
        }
    }
    m_isUpdated = true;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x20affa0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::EspionageCityAnalysis & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20aff30
void Espionage::InitArchive() {
    m_syncArchive.SetID(m_player->IsParticipant()
        ? Player::ComponentID{m_player->GetID(), 0, Player::ComponentID::AI_ESPIONAGE}.GetBits()
        : UINT32_MAX);
}

// Linux XP2 RVA 0x20afff0
AutoVariableString EspionageCityAnalysis::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("City %d:%d, Actions=", m_cityId.GetOwner(), m_cityId.GetID());
    for (size_t action = 0; action < 11; ++action) {
        if (action != 0) text.append(", ");
        text << m_actionValues[action];
    }
    return text;
}

// Linux XP2 RVA 0x20b00e0
void EspionageCityAnalysis::Initialize(GameCore::Player::CityID cityId, int numCaptures) {
    m_cityId = cityId;
    for (auto& value : m_actionValues) value = ValueManager::INVALID_PV;
    m_numCaptures = numCaptures;
}

// Linux XP2 RVA 0x20b0140
EspionageAnalyzer::EspionageAnalyzer() {
    m_analyzers = nullptr;
    m_playerId = static_cast<PlayerTypes>(-1);
    m_isUpdated = false;
}

// Linux XP2 RVA 0x20b0170
void EspionageAnalyzer::Initialize(
    ::Types::Vector<EspionageCityAnalysis, ::Types::LinearAlloc::Default<1, 0>>& analyzers, PlayerTypes playerId) {
    m_analyzers = &analyzers;
    m_playerId = playerId;
    m_isUpdated = false;
}

// Linux XP2 RVA 0x20b2a90
void Espionage::NoteCapturedSpy(const GameCore::Player::CityID & cityId,
                                GameCore::PlayerTypes player) {
    bool haveCity = false;
    for (unsigned i = 0; i < m_citySpyMemoryCityId.get().size(); ++i) {
        if (m_citySpyMemoryCityId.get().at(i) == cityId) {
            m_citySpyMemoryCaptures.edit()[i] += 1;
            m_citySpyMemoryTurn.edit()[i] =
                GameCore::Game::GetInstance().GetCurrentGameTurn();
            haveCity = true;
        }
    }
    if (haveCity) return;
    m_citySpyMemoryCityId.edit().push_back(cityId);
    m_citySpyMemoryCaptures.edit().push_back(1);
    m_citySpyMemoryTurn.edit().push_back(
        GameCore::Game::GetInstance().GetCurrentGameTurn());
}

// Linux XP2 RVA 0x20b2ef0
void Espionage::OnSpyMissionCompleted(GameCore::AI::EspionageAct spyMission, GameCore::PlayerTypes player, GameCore::City::Instance * city, bool detected) {
    if (!detected || city->GetOwner() != m_player->GetID()) return;
    auto& count = m_spyMissionsAgainstMe.edit()[static_cast<unsigned>(spyMission)];
    count = int(unsigned(count) + 1u);
}

} // namespace GameCore::AI
