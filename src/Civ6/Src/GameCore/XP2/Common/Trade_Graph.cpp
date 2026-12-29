#include "CivTech/Libs/Serialization/Common/Serialization_HeapStreams.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Reconstruction/inc/Serialization/MemoryIStream.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "WIP/ASL.Shared/Public/Emu/MSVC/ASL.MSVCXhash2012.h"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_map"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_set"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Serialization/Common/Serialization_MemoryStreams.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_BitField.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Reconstruction/inc/GameCore/Rules/Districts/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"
#include "CivTech/Libs/Telemetry/src/Telemetry.h"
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
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/CircumCircleFuncPtr.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Trade.h"
#include <algorithm>
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Reconstruction/inc/FAutoVariableBase.hpp"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Movement.h"
#include "Civ6/Src/GameCore/Shared/Base/Trade_MovementPathfinder.h"
#include "Reconstruction/src/Platform/Logging.hpp"
#include "Reconstruction/src/Platform/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_SparseAttributeTable.h"
#include "Reconstruction/src/Platform/JobManager.hpp"
#include "Reconstruction/src/Platform/CompareExchange.hpp"

namespace GameCore::Trade {

// Linux XP2 RVA 0x2bf83c0
void Edge::Read(Serialization::IStream& loadFrom) {
    int iVersion;
    loadFrom >> iVersion;
    loadFrom >> m_iID;
    loadFrom >> m_kMostRecentRoute;
    loadFrom >> m_bHasActiveRoute;
    loadFrom >> m_iRoutesStarted;
    loadFrom >> m_iRoutesCompleted;
    loadFrom >> m_vMostRecentPath;
    if (iVersion == 2) {
        PlotIndexFixedArray kCachingJobResult;
        Serialization::ReadVersioned(loadFrom, kCachingJobResult, iVersion, 2, kCachingJobResult);
    }
    loadFrom >> m_iPathTraversalIndex;
    loadFrom >> m_bPathTraversalGoingForward;
    loadFrom >> m_kFromVertex;
    loadFrom >> m_kToVertex;
}

// Linux XP2 RVA 0x2bf8780
Edge::Edge()
    : m_syncArchive(*this, AutoVariableString("Trade::Edge"), AutoVariable::GetSyncManager()),
      m_iID(AutoVariableString("m_iID"), m_syncArchive, -1, false),
      m_kMostRecentRoute(AutoVariableString("m_kMostRecentRoute"), m_syncArchive),
      m_bHasActiveRoute(AutoVariableString("m_bHasActiveRoute"), m_syncArchive, false, false),
      m_iRoutesStarted(AutoVariableString("m_iRoutesStarted"), m_syncArchive, 0, false),
      m_iRoutesCompleted(AutoVariableString("m_iRoutesCompleted"), m_syncArchive, 0, false),
      m_vMostRecentPath(AutoVariableString("m_vMostRecentPath"), m_syncArchive),
      m_iPathTraversalIndex(AutoVariableString("m_iPathTraversalIndex"), m_syncArchive, 0, false),
      m_bPathTraversalGoingForward(AutoVariableString("m_bPathTraversalGoingForward"), m_syncArchive, false, false),
      m_kFromVertex(AutoVariableString("m_kFromVertex"), m_syncArchive),
      m_kToVertex(AutoVariableString("m_kToVertex"), m_syncArchive) {
    m_kFromVertex.SetDeltaDesyncCallback(
        fastdelegate::FastDelegate1<FAutoVariableBase*, void>(&Manager::EdgeVertexesChanged));
    m_kToVertex.SetDeltaDesyncCallback(
        fastdelegate::FastDelegate1<FAutoVariableBase*, void>(&Manager::EdgeVertexesChanged));
}

// Linux XP2 RVA 0x2bf8cc0
Edge::Edge(const GameCore::Trade::Edge& rhs)
    : m_syncArchive(*this, AutoVariableString("Trade::Edge"), AutoVariable::GetSyncManager()),
      m_iID(AutoVariableString("m_iID"), m_syncArchive, -1, false),
      m_kMostRecentRoute(AutoVariableString("m_kMostRecentRoute"), m_syncArchive),
      m_bHasActiveRoute(AutoVariableString("m_bHasActiveRoute"), m_syncArchive, false, false),
      m_iRoutesStarted(AutoVariableString("m_iRoutesStarted"), m_syncArchive, 0, false),
      m_iRoutesCompleted(AutoVariableString("m_iRoutesCompleted"), m_syncArchive, 0, false),
      m_vMostRecentPath(AutoVariableString("m_vMostRecentPath"), m_syncArchive),
      m_iPathTraversalIndex(AutoVariableString("m_iPathTraversalIndex"), m_syncArchive, 0, false),
      m_bPathTraversalGoingForward(AutoVariableString("m_bPathTraversalGoingForward"), m_syncArchive, false, false),
      m_kFromVertex(AutoVariableString("m_kFromVertex"), m_syncArchive),
      m_kToVertex(AutoVariableString("m_kToVertex"), m_syncArchive) {
    *this = rhs;
}

// Linux XP2 RVA 0x2bf92f0
void Edge::Initialize(int iID, const Vertex & fromVertex, const Vertex & toVertex) {
    m_iID = iID;
    m_kFromVertex = fromVertex;
    m_kToVertex = toVertex;
    AttachAutoArchive();
}

// Linux XP2 RVA 0x2bf9350
void Edge::AddNewRoute(const Route & tradeRoute) {
    if (m_bHasActiveRoute.get()) return;
    m_kMostRecentRoute = tradeRoute;
    m_iPathTraversalIndex = 0;
    m_bHasActiveRoute = true;
    m_bPathTraversalGoingForward = true;
    ++m_iRoutesStarted;
}

// Linux XP2 RVA 0x2bf9400
void Edge::RemoveCurrentRoute() {
    if (!m_bHasActiveRoute.get()) return;
    m_bHasActiveRoute = false;
    ++m_iRoutesCompleted;
}

// Linux XP2 RVA 0x2bf94a0
void Edge::AddNewPathFromCacheResult(const Pathfinder::ResultNodeArray & kReversePath) {
    auto& path = m_vMostRecentPath.edit();
    path.clear();
    if (kReversePath.size() <= 1) return;
    path.reserve(kReversePath.size() - 1);
    const auto& map = Map::GetInstance();
    for (int i = static_cast<int>(kReversePath.size() - 1); i >= 0; --i) {
        const auto location = kReversePath.at(i).GetLocation();
        if (map.IsPlot(location)) path.push_back(map.GetPlotIndex(location));
    }
}

// Linux XP2 RVA 0x2bf9210
int Edge::AdvancePathToNextPlot() {
    if (!IsValid() || !m_bHasActiveRoute.get()) return -1;
    if (m_vMostRecentPath.get().empty() || m_iPathTraversalIndex.get() < 0) return -1;
    if (static_cast<unsigned>(m_iPathTraversalIndex.get()) == m_vMostRecentPath.get().size() - 1)
        m_bPathTraversalGoingForward = false;
    if (!m_iPathTraversalIndex.get()) m_bPathTraversalGoingForward = true;
    const int pathDelta = m_bPathTraversalGoingForward.get() ? 1 : -1;
    m_iPathTraversalIndex += pathDelta;
    return m_vMostRecentPath.get().at(m_iPathTraversalIndex.get());
}

// Linux XP2 RVA 0x2bf8150
void Edge::Write(Serialization::OStream& out) const {
    const int version = 3;
    out << version;
    out << m_iID;
    out << m_kMostRecentRoute;
    out << m_bHasActiveRoute;
    out << m_iRoutesStarted;
    out << m_iRoutesCompleted;
    out << m_vMostRecentPath;
    out << m_iPathTraversalIndex;
    out << m_bPathTraversalGoingForward;
    out << m_kFromVertex;
    out << m_kToVertex;
}

// Linux XP2 RVA 0x2bf9110
Edge& Edge::Assign(const Edge& rhs) {
    Serialization::HeapMemoryOStream<Platform::c_eMPoolGameCore, 0, 1024> out;
    rhs.Write(out);
    Serialization::MemoryIStream in;
    in.Open(out.GetBytes(), out.GetOffset());
    Read(in);
    return *this;
}

} // namespace GameCore::Trade

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Trade {
Edge::~Edge() = default;
}

namespace Serialization {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2bf7fe0
OStream& operator<<(OStream& stream, const GameCore::Trade::Graph& value) {
    stream << CurrentVersion;
    stream << value.m_iTotalEdgesCreated;
    stream << static_cast<int>(value.m_kOriginMap.size());

    for (auto outer = value.m_kOriginMap.begin(); outer != value.m_kOriginMap.end(); ++outer) {
        outer->first.Write(stream);
        stream << static_cast<int>(outer->second.size());
        for (auto edge = outer->second.begin(); edge != outer->second.end(); ++edge) {
            edge.key().Write(stream);
            edge.value()->Write(stream);
        }
    }
    return stream;
}

// Linux XP2 RVA 0x2bf8210
IStream& operator>>(IStream& stream, GameCore::Trade::Graph& value) {
    int version;
    stream >> version;
    stream >> value.m_iTotalEdgesCreated;

    int outerCount;
    stream >> outerCount;
    for (int i = 0; i < outerCount; ++i) {
        GameCore::Trade::Vertex origin;
        origin.Read(stream);
        auto* originEntry = value.m_kOriginMap.insert(origin).first.operator->();

        int edgeCount;
        stream >> edgeCount;
        for (int j = 0; j < edgeCount; ++j) {
            GameCore::Trade::Vertex destination;
            destination.Read(stream);

            GameCore::Trade::Edge* edge = value.m_kEdgeAlloc.Alloc();
            edge->Read(stream);
            edge->AttachAutoArchive();
            value.m_kEdgeMap.Set(edge->GetID(), edge);
            originEntry->second.Set(destination, edge);
            value.m_kDestinationMap.insert(destination).first->second.Set(origin, edge);
        }
    }
    return stream;
}

} // namespace Serialization

namespace GameCore::Trade {

// Linux XP2 RVA 0x2bf8680
PlayerTypes Vertex::GetPlayer() const {
    if (m_eType == VertexTypes::VERTEX_CITY || m_eType == VertexTypes::VERTEX_UNIT)
        return static_cast<PlayerTypes>(m_iData1);
    if (m_eType == VertexTypes::VERTEX_PLOT) {
        const auto* plot = Context::Globals::GetMap()->GetPlotAtHex(m_iData1, m_iData2);
        if (plot) return plot->GetOwner();
    }
    return PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x2bf86d0
Player::CityID Vertex::AsCityID() const {
    return Player::CityID(static_cast<PlayerTypes>(m_iData1), m_iData2);
}

// Linux XP2 RVA 0x2bf86f0
Player::UnitID Vertex::AsUnitID() const {
    return Player::UnitID(static_cast<PlayerTypes>(m_iData1), m_iData2);
}

// Linux XP2 RVA 0x2bf8710
PlotCoord Vertex::AsPlotCoord() const {
    return PlotCoord(m_iData1, m_iData2);
}

// Linux XP2 RVA 0x2bf8730
bool Vertex::HasActiveTradingPost(PlayerTypes ePlayer) const {
    if (m_eType != VertexTypes::VERTEX_CITY) return false;
    const auto* city = City::CManager::GetCity(AsCityID());
    return city && city->GetTrade().HasActiveTradingPost(ePlayer);
}

// Linux XP2 RVA 0x2bf7f10
void Vertex::Write(::Serialization::OStream & saveTo) const {
    const int version = 1;
    saveTo << version;
    saveTo << static_cast<int>(m_eType);
    saveTo << m_iData1;
    saveTo << m_iData2;
}

// Linux XP2 RVA 0x2bf7f90
void Vertex::Read(::Serialization::IStream & loadFrom) {
    int version, type;
    loadFrom >> version;
    loadFrom >> type;
    m_eType = static_cast<VertexTypes>(type);
    loadFrom >> m_iData1;
    loadFrom >> m_iData2;
}

} // namespace GameCore::Trade

// Linux XP2 RVA 0x2bfc9c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Trade::Vertex & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#ifdef _MSC_VER
namespace Types {

// Linux XP2 0x2c04380. Preserve the probe sequence, including empty slots.
// The graph owns the edges, so copies of the index share their edge pointers.
template<>
HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0>::HashMap(
    const HashMap& rhs) : BASE_TYPE(), m_fMaxLoadFactor(rhs.m_fMaxLoadFactor) {
    m_nCapacity = rhs.m_nCapacity;
    m_nElements = rhs.m_nElements;
    m_nMaxProbe = rhs.m_nMaxProbe;
    if (!m_nCapacity) return;
    const char* file = C6_SRC_TYPES("Types_HashTable.h");
    std::unique_ptr<INTERNAL_VALUE_T[]> values(new (Platform::GetMemBlockType(), file,
        1793, 51, 0) INTERNAL_VALUE_T[m_nCapacity]);
    m_pHashes = new (Platform::GetMemBlockType(), file, 1794, 51, 0) uint[m_nCapacity];
    m_pValues = values.release();
    for (uint j = 0; j < m_nCapacity; ++j) m_pHashes[j] = rhs.m_pHashes[j];
    for (uint j = 0; j < m_nCapacity; ++j) m_pValues[j] = rhs.m_pValues[j];
}

} // namespace Types
#endif

namespace GameCore::Trade {

// Linux XP2 RVA 0x2bf9740
Graph::Graph()
    : m_syncArchive(*this, AutoVariableString("Trade::Graph"), AutoVariable::GetSyncManager()),
      m_iTotalEdgesCreated(AutoVariableString("m_iTotalEdgesCreated"), m_syncArchive, 0, false),
      m_kEdgeAlloc(Platform::StaticHeapAllocator<51, 0>()),
      m_kEdgeMap(),
      m_kOriginMap(51, eastl::hash<Vertex>(), eastl::equal_to<Vertex>(), eastl::allocator("EASTL hash_map")),
      m_kDestinationMap(51, eastl::hash<Vertex>(), eastl::equal_to<Vertex>(), eastl::allocator("EASTL hash_map")),
      m_kJobs(),
      m_kJobList(0) {
    m_syncArchive.SetID(Player::ComponentID(PlayerTypes(-1), 0, Player::ComponentID::GAME_TRADEGRAPH).GetBits());
    m_syncArchive.SetDebugFullPayloadDeltaUnion(true);
}

// Linux XP2 RVA 0x2bf99a0
void Graph::Initialize() {
    Clear();
    m_kJobList = Platform::JobManager::CreateJobList();
}

// Linux XP2 RVA 0x2bf9aa0
void Graph::Uninitialize() {
    Clear();
    Platform::JobManager::FreeJobList(m_kJobList);
    m_kJobList = 0;
}

// Linux XP2 RVA 0x2bfa910
void Graph::IterateOutgoingRoutes(Player::CityID fromCity, const std::function<void (const Route &)> & fnCallback) const {
    auto it = m_kOriginMap.find(Vertex(fromCity));
    if (!(it != m_kOriginMap.end())) return;
    for (auto entry = it->second.begin(); entry != it->second.end(); ++entry) {
        const auto* edge = entry.value();
        if (edge->m_bHasActiveRoute.get() && it->first.m_eType == Vertex::VertexTypes::VERTEX_CITY &&
            entry.key().m_eType == Vertex::VertexTypes::VERTEX_CITY)
            fnCallback(edge->m_kMostRecentRoute.get());
    }
}

// Linux XP2 RVA 0x2bfaa70
void Graph::IterateIncomingRoutes(Player::CityID toCity, const std::function<void (const Route &)> & fnCallback) const {
    auto it = m_kDestinationMap.find(Vertex(toCity));
    if (!(it != m_kDestinationMap.end())) return;
    for (auto entry = it->second.begin(); entry != it->second.end(); ++entry) {
        const auto* edge = entry.value();
        if (edge->m_bHasActiveRoute.get() && it->first.m_eType == Vertex::VertexTypes::VERTEX_CITY &&
            entry.key().m_eType == Vertex::VertexTypes::VERTEX_CITY)
            fnCallback(edge->m_kMostRecentRoute.get());
    }
}

// Linux XP2 RVA 0x2bfabd0
int Graph::CountOutgoingRoutes(Player::CityID fromCity) const {
    return CountOutgoingRoutes(Vertex(fromCity));
}

// Linux XP2 RVA 0x2bfad00
int Graph::CountIncomingRoutes(Player::CityID toCity) const {
    return CountIncomingRoutes(Vertex(toCity));
}

// Linux XP2 RVA 0x2bfae30
FixedPoint Graph::CountOutgoingRoutesYield(Player::CityID fromCity, YieldTypes yield) const {
    return CountOutgoingRoutesYield(Vertex(fromCity), yield);
}

// Linux XP2 RVA 0x2bfafb0
FixedPoint Graph::CountIncomingRoutesYield(Player::CityID toCity, YieldTypes yield) const {
    return CountIncomingRoutesYield(Vertex(toCity), yield);
}

// Linux XP2 RVA 0x2bfb130
void Graph::UpdatePathsFromCity(Player::CityID fromCity) {
    UpdatePaths(Vertex(fromCity), fromCity.GetOwner());
}

// Linux XP2 RVA 0x2bfa340
uint64 Graph::GetPlotRouteConnectivity(PlotCoord kPlot) const {
    uint64 nConnectivityMask = 0;
    const Map::Instance * pkMap = Context::Globals::GetMap();
    int iMapWidth = pkMap->GetGridWidth();
    int iMapHeight = pkMap->GetGridHeight();
    bool bMapWrapX = pkMap->IsWrapX();
    bool bMapWrapY = pkMap->IsWrapY();
    int nPlotIndex = Context::Globals::GetMap()->GetPlotIndex(kPlot);

    for (Edge * pEdge : m_kEdgeMap) {
        const PlotIndexArray & path = pEdge->m_vMostRecentPath.get();
        for (uint iPlot = 0; iPlot < path.size(); ++iPlot) {
            if (path[iPlot] != nPlotIndex) continue;
            if (pEdge->m_iRoutesCompleted == 0) {
                if (!pEdge->m_bHasActiveRoute.get()) continue;
                if (pEdge->m_bPathTraversalGoingForward.get() &&
                    iPlot >= static_cast<uint>(pEdge->m_iPathTraversalIndex.get())) continue;
            }

            if (iPlot == 0 && path.size() != 1) {
                PlotCoord kNextCoord = pkMap->GetPlotXY(path[iPlot + 1]);
                const DirectionTypes eDirOut = pkMap->GetDirectionToPlot(kPlot, kNextCoord);
                nConnectivityMask |= static_cast<uint64>((static_cast<int>(eDirOut) + 1) & 7) << 60;
                if (pEdge->m_bHasActiveRoute.get()) nConnectivityMask |= uint64(1) << 63;
            } else if (iPlot == path.size() - 1 && path.size() != 1) {
                PlotCoord kNextCoord = pkMap->GetPlotXY(path[iPlot - 1]);
                const DirectionTypes eDirOut = pkMap->GetDirectionToPlot(kPlot, kNextCoord);
                nConnectivityMask |= static_cast<uint64>((static_cast<int>(eDirOut) + 1) & 7) << 60;
                if (pEdge->m_bHasActiveRoute.get()) nConnectivityMask |= uint64(1) << 63;
            } else {
                // XP2 assumes a matching path contains at least two plots.
                PlotCoord kPrevCoord = pkMap->GetPlotXY(path[iPlot - 1]);
                PlotCoord kNextCoord = pkMap->GetPlotXY(path[iPlot + 1]);
                DirectionTypes eDirIn = pkMap->GetDirectionToPlot(kPlot, kPrevCoord);
                DirectionTypes eDirOut = pkMap->GetDirectionToPlot(kPlot, kNextCoord);
                const bool bPrevAdjacent = Map::IsAdjacentPlotCoord(
                    kPrevCoord, kPlot, iMapWidth, iMapHeight, bMapWrapX, bMapWrapY);
                const bool bNextAdjacent = Map::IsAdjacentPlotCoord(
                    kPlot, kNextCoord, iMapWidth, iMapHeight, bMapWrapX, bMapWrapY);
                const Map::Route::Manager & kRouteManager = Map::Route::Manager::Get();

                if (!bPrevAdjacent) {
                    const Map::Route::Portal::Instance * pkFromPortal = kRouteManager.GetPortalAtPlot(kPrevCoord);
                    const Map::Route::Portal::Instance * pkToPortal = kRouteManager.GetPortalAtPlot(kPlot);
                    if (pkFromPortal && pkToPortal) {
                        const Map::Area::Instance * pkArea = kRouteManager.GetSharedArea(kPrevCoord, kPlot);
                        if (pkArea) {
                            const int srcplot = kRouteManager.GetSourcePlotInArea(pkArea, pkFromPortal->GetSourcePlots());
                            const PlotCoord kTunnelCoord = pkMap->GetPlotXY(srcplot);
                            eDirIn = pkMap->GetDirectionToPlot(kPlot, kTunnelCoord);
                        }
                    }
                }

                if (!bNextAdjacent) {
                    const Map::Route::Portal::Instance * pkFromPortal = kRouteManager.GetPortalAtPlot(kPlot);
                    if (pkFromPortal && kRouteManager.GetPortalAtPlot(kNextCoord)) {
                        const Map::Area::Instance * pkArea = kRouteManager.GetSharedArea(kPlot, kNextCoord);
                        if (pkArea) {
                            const int srcplot = kRouteManager.GetSourcePlotInArea(pkArea, pkFromPortal->GetSourcePlots());
                            const PlotCoord kTunnelCoord = pkMap->GetPlotXY(srcplot);
                            eDirOut = pkMap->GetDirectionToPlot(kPlot, kTunnelCoord);
                        }
                    }
                }

                if (eDirIn != eDirOut) {
                    const uint64 nFlag = pEdge->m_bHasActiveRoute.get() ? 1u : 3u;
                    const uint nDirInOffset = static_cast<uint>(eDirIn) * 10;
                    const uint nDirOutOffset = (static_cast<uint>(eDirOut) - (eDirIn < eDirOut)) * 2;
                    // With two distinct hex directions the offset is at most 58.
                    nConnectivityMask |= nFlag << (nDirInOffset + nDirOutOffset);
                }
            }
        }
    }
    return nConnectivityMask;
}

// Linux XP2 RVA 0x2bfb180
void Graph::UpdatePaths(Vertex fromVertex, PlayerTypes fromPlayer) {
    if (fromVertex.m_eType != Vertex::VertexTypes::VERTEX_CITY || fromPlayer == PlayerTypes::NO_PLAYER) return;

    Player::CityID kOriginCityID = fromVertex.AsCityID();
    const City::Instance *const pkOriginCity = City::CManager::GetCity(kOriginCityID);
    if (!pkOriginCity) return;

    Movement & kTradeMovement = Movement::Edit();
    uint uiPathFinderCount = kTradeMovement.GetMaxPathFinders();
    using WorkEntryArray = ::Types::Vector<PathfinderCachingJob::WorkEntry, ::Types::LinearAlloc::Default<1, 0>>;
    using WorkEntryInUseArray = ::Types::Vector<std::int64_t, ::Types::LinearAlloc::Default<1, 0>>;
    using PathfinderCachingJobVector = ::Types::Vector<PathfinderCachingJob, ::Types::LinearAlloc::Default<1, 0>>;
    WorkEntryArray aWorkEntries;
    WorkEntryInUseArray aAvailableEntries;
    PathfinderCachingJob kThisThreadJob;
    kThisThreadJob.Initialize(&aWorkEntries, &aAvailableEntries);

    for (Player::Instance *const pkDestinationPlayer : Context::Globals::GetPlayerManager().GetAlive()) {
        if (pkDestinationPlayer) {
            for (const City::Instance & kDestinationCity : pkDestinationPlayer->GetCities().GetList()) {
                const Player::CityID kDestinationCityID = kDestinationCity.GetComponentID();
                if (kOriginCityID != kDestinationCityID) {
                    Edge * pkEdge = EditEdge(kOriginCityID, kDestinationCityID);
                    if (!pkEdge) {
                        pkEdge = AddEdge(kOriginCityID, kDestinationCityID);
                        if (!pkEdge) continue;
                    }
                    if (!pkEdge->m_bHasActiveRoute.get()) {
                        PathfinderCachingJob::WorkEntry kEntry;
                        kEntry.m_eOriginPlayer = fromPlayer;
                        kEntry.m_kOrigin = pkOriginCity->GetLocation();
                        kEntry.m_kDestination = kDestinationCity.GetLocation();
                        kEntry.m_pkEdge = pkEdge;
                        if (uiPathFinderCount == 1) {
                            MovementPathFinder * pkPathfinder = kTradeMovement.AcquirePathFinder();
                            if (pkPathfinder) {
                                kThisThreadJob.Execute(pkPathfinder, kEntry);
                                pkPathfinder->ReleaseLock();
                            }
                        } else {
                            aWorkEntries.push_back(kEntry);
                        }
                    }
                }
            }
        }
    }

    const uint uiWorkSize = aWorkEntries.size();
    if (!uiWorkSize) return;
    if (uiWorkSize > 1) {
        aAvailableEntries.resize(uiWorkSize, 0L);
        PathfinderCachingJobVector aJobs;
        const uint uiJobCount = std::min(uiPathFinderCount - 1, uiWorkSize - 1);
        aJobs.resize(uiJobCount);
        for (auto & kJob : aJobs) kJob.Initialize(&aWorkEntries, &aAvailableEntries);
        for (auto & kJob : aJobs) SubmitJob(kJob, "Trade Graph Update");
        RunJobs();
        kThisThreadJob.Execute(0);
        WaitForJobs();
    } else {
        MovementPathFinder * pkPathfinder = kTradeMovement.AcquirePathFinder();
        if (pkPathfinder && aAvailableEntries.size()) {
            (void)aAvailableEntries[0];
            kThisThreadJob.Execute(0);
            pkPathfinder->ReleaseLock();
        }
    }
}

// Linux XP2 RVA 0x2bfb680
void Graph::AddRouteToCity(Player::CityID fromCity, Player::CityID toCity, const Route & tradeRoute) {
    AddRoute(Vertex(fromCity), Vertex(toCity), tradeRoute);
}

// Linux XP2 RVA 0x2bfb740
bool Graph::HasRouteToCity(Player::CityID fromCity, Player::CityID toCity) const {
    return HasRoute(Vertex(fromCity), Vertex(toCity));
}

// Linux XP2 RVA 0x2bfb7c0
bool Graph::HasRouteToCity(Player::CityID fromCity, Player::CityID toCity, Player::UnitID traderUnit) const {
    return HasRoute(Vertex(fromCity), Vertex(toCity), traderUnit);
}

// Linux XP2 RVA 0x2bfb890
Route * Graph::EditRoute(Player::CityID fromCity, Player::CityID toCity) {
    return EditRoute(Vertex(fromCity), Vertex(toCity));
}

// Linux XP2 RVA 0x2bfb930
const Route * Graph::GetRoute(Player::CityID fromCity, Player::CityID toCity) const {
    return GetRoute(Vertex(fromCity), Vertex(toCity));
}

// Linux XP2 RVA 0x2bfbaf0
void Graph::AddPathToCity(Player::CityID fromCity, Player::CityID toCity, const PlotIndexArray & pathPlots) {
    AddPath(Vertex(fromCity), Vertex(toCity), pathPlots);
}

// Linux XP2 RVA 0x2bfbbe0
const PlotIndexArray * Graph::GetPathToCity(Player::CityID fromCity, Player::CityID toCity) const {
    return GetPath(Vertex(fromCity), Vertex(toCity));
}

// Linux XP2 RVA 0x2bfbc80
FAutoArchive * Graph::CreateEdge(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData) {
    Edge edge;
    edge.GetAutoArchive().load(archiveData);
    const Vertex originVertex = edge.m_kFromVertex.get();
    const Vertex destinationVertex = edge.m_kToVertex.get();
    InnerMap & innerOriginMap = m_kOriginMap[originVertex];
    InnerMap & innerDestMap = m_kDestinationMap[destinationVertex];
    innerOriginMap.Find(destinationVertex);
    innerDestMap.Find(originVertex);
    Edge * pEdge = m_kEdgeAlloc.Alloc();
    pEdge->Assign(edge);
    innerOriginMap.Set(destinationVertex, pEdge);
    innerDestMap.Set(originVertex, pEdge);
    m_kEdgeMap.Set(pEdge->GetID(), pEdge);
    (void)archiveHeader;
    return &pEdge->GetAutoArchive();
}

// Linux XP2 RVA 0x2bfc1d0
const Edge * Graph::GetEdge(Player::CityID fromCity, Player::CityID toCity) const {
    return GetEdge(Vertex(fromCity), Vertex(toCity));
}

// Linux XP2 RVA 0x2bfc2d0
Edge * Graph::EditEdge(Player::CityID fromCity, Player::CityID toCity) {
    return EditEdge(Vertex(fromCity), Vertex(toCity));
}

// Linux XP2 RVA 0x2bf99c0
void Graph::Clear() {
    for (auto* edge : m_kEdgeMap) m_kEdgeAlloc.Free(edge);
    m_kEdgeMap.Clear();
    m_kOriginMap.clear();
    m_kDestinationMap.clear();
    m_iTotalEdgesCreated = 0;
}

// Linux XP2 RVA 0x2bfbdc0
bool Graph::DestroyEdge(FAutoArchiveHeader & destroyArchive) {
    return RemoveEdgeByID(Player::ComponentID(destroyArchive.GetID()).GetID());
}

// Linux XP2 RVA 0x2bfbec0
void Graph::EdgeVertexesChanged(FAutoVariableBase * desyncedVariableBase) {
    FAutoVariable<Vertex, Edge> * autoVariable = static_cast<FAutoVariable<Vertex, Edge> *>(desyncedVariableBase);
    Player::ComponentID edgeCompID(autoVariable->GetOwnerID());
    m_kOriginMap.clear();
    m_kDestinationMap.clear();
    for (auto * pEdge : m_kEdgeMap) {
        m_kOriginMap[pEdge->m_kFromVertex.get()].Set(pEdge->m_kToVertex.get(), pEdge);
        m_kDestinationMap[pEdge->m_kToVertex.get()].Set(pEdge->m_kFromVertex.get(), pEdge);
    }

    std::uint64_t globalTimestampEnable = 1;
    std::uint64_t globalDisplayAssertEnable = 1;
    char szTmp[0x117];
    const uint uiMaxBufferSize = 0x117;
    Platform::DateTime time;
    Platform::GetLoggingOptions(globalTimestampEnable, globalDisplayAssertEnable);
    if (globalTimestampEnable) {
        Platform::LocalTimeFromEpoch(&time, Platform::GetSecondsSinceEpoch());
        const uint uiLen = Platform::vscprintf_dargs(
            "EdgeVertexesChanged couldn't find edge (%llu)\r\n", edgeCompID.GetBits());
        const uint uiTimestampLength = Platform::snprintf(
            szTmp, 0x17, "[%04d-%02d-%02d %02d:%02d:%02d]\t", time.Year,
            time.Month, time.Day, time.Hour, time.Minute, time.Second);
        const uint uiFullLength = uiLen + uiTimestampLength;
        if (uiFullLength >= 0x118) {
            const uint uiTotalLength = uiFullLength + 1;
            const std::uint64_t bufferSize = uiTotalLength;
            char * szHeapTmp = static_cast<char *>(Platform::Malloc(
                bufferSize, C6_SRC_XP2_COMMON("Trade_Graph.cpp"),
                0x3e3, 3, 0));
            char * szHeapTmp2 = static_cast<char *>(Platform::Malloc(
                bufferSize, C6_SRC_XP2_COMMON("Trade_Graph.cpp"),
                0x3e3, 3, 0));
            Platform::memset(szHeapTmp, 0, bufferSize);
            Platform::memset(szHeapTmp2, 0, bufferSize);
            Platform::snprintf(szHeapTmp, uiFullLength,
                               "EdgeVertexesChanged couldn't find edge (%llu)\r\n", edgeCompID.GetBits());
            Platform::strncat(szHeapTmp2, szTmp, uiFullLength);
            Platform::strncat(szHeapTmp2, szHeapTmp, uiFullLength);
            Platform::LogEvent(L"net_message_debug.log", szHeapTmp2, uiFullLength);
            Platform::Free(szHeapTmp);
            Platform::Free(szHeapTmp2);
        } else {
            char szTmp2[0x100];
            Platform::snprintf(szTmp2, sizeof(szTmp2),
                               "EdgeVertexesChanged couldn't find edge (%llu)\r\n", edgeCompID.GetBits());
            Platform::strncat(szTmp, szTmp2, uiMaxBufferSize - uiTimestampLength);
            Platform::LogEvent(L"net_message_debug.log", szTmp, uiFullLength);
        }
    } else {
        const int uiLen = Platform::snprintf(
            szTmp, uiMaxBufferSize,
            "EdgeVertexesChanged couldn't find edge (%llu)\r\n", edgeCompID.GetBits());
        Platform::LogEvent(L"net_message_debug.log", szTmp, static_cast<uint>(uiLen));
    }
}

// Linux XP2 RVA 0x2bfc240
const Edge * Graph::GetEdge(Vertex fromVertex, Vertex toVertex) const {
    auto it = m_kOriginMap.find(fromVertex);
    if (it != m_kOriginMap.end()) {
        Edge* edge = nullptr;
        it->second.Find(toVertex, &edge);
        return edge;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2bfb700
void Graph::AddRoute(Vertex fromVertex, Vertex toVertex, const Route & tradeRoute) {
    auto* edge = EditEdge(fromVertex, toVertex);
    if (edge && !edge->m_vMostRecentPath.get().empty()) edge->AddNewRoute(tradeRoute);
}

// Linux XP2 RVA 0x2bfb900
Route * Graph::EditRoute(Vertex fromVertex, Vertex toVertex) {
    auto* edge = EditEdge(fromVertex, toVertex);
    return edge && edge->m_bHasActiveRoute.get() ? &edge->m_kMostRecentRoute.edit() : nullptr;
}

// Linux XP2 RVA 0x2bfb9a0
const Route * Graph::GetRoute(Vertex fromVertex, Vertex toVertex) const {
    const auto* edge = GetEdge(fromVertex, toVertex);
    return edge && edge->m_bHasActiveRoute.get() ? &edge->m_kMostRecentRoute.get() : nullptr;
}

// Linux XP2 RVA 0x2bfb7b0
bool Graph::HasRoute(Vertex fromVertex, Vertex toVertex) const {
    return GetRoute(fromVertex, toVertex) != nullptr;
}

// Linux XP2 RVA 0x2bfb850
bool Graph::HasRoute(Vertex fromVertex, Vertex toVertex, Player::UnitID traderUnit) const {
    const auto* route = GetRoute(fromVertex, toVertex);
    if (route && route->GetTraderUnit() == traderUnit) return true;
    return false;
}

// Linux XP2 RVA 0x2bfba40
int Graph::CountRouteStarts(Vertex fromVertex, Vertex toVertex) const {
    const auto* edge = GetEdge(fromVertex, toVertex);
    return edge ? edge->m_iRoutesStarted.get() : 0;
}

// Linux XP2 RVA 0x2bfbad0
int Graph::CountRouteCompletions(Vertex fromVertex, Vertex toVertex) const {
    const auto* edge = GetEdge(fromVertex, toVertex);
    return edge ? edge->m_iRoutesCompleted.get() : 0;
}

// Linux XP2 RVA 0x2bfbb70
void Graph::AddPath(Vertex fromVertex, Vertex toVertex, const PlotIndexArray & pathPlots) {
    auto* edge = EditEdge(fromVertex, toVertex);
    if (!edge) edge = AddEdge(fromVertex, toVertex);
    if (edge) edge->AddNewPath(pathPlots);
}

// Linux XP2 RVA 0x2bfbc50
const PlotIndexArray * Graph::GetPath(Vertex fromVertex, Vertex toVertex) const {
    const auto* edge = GetEdge(fromVertex, toVertex);
    if (!edge || edge->m_vMostRecentPath.get().empty()) return nullptr;
    return &edge->m_vMostRecentPath.get();
}

// Linux XP2 RVA 0x2bfc680
bool Graph::HasPath(Vertex fromVertex, Vertex toVertex) const {
    return GetPath(fromVertex, toVertex) != nullptr;
}

// Linux XP2 RVA 0x2bfa860
void Graph::IterateRoutes(const std::function<void (const Route &)> & fnCallback) const {
    for (const auto* edge : m_kEdgeMap)
        if (edge->m_bHasActiveRoute.get()) fnCallback(edge->m_kMostRecentRoute.get());
}

// Linux XP2 RVA 0x2bfa270
bool Graph::HasActiveRoute(int plotIndex) const {
    for (const auto* edge : m_kEdgeMap) {
        if (!edge->m_bHasActiveRoute.get()) continue;
        const auto& path = edge->m_vMostRecentPath.get();
        for (auto index = path.begin(); index != path.end(); ++index)
            if (*index == plotIndex) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bfac10
int Graph::CountOutgoingRoutes(Vertex fromVertex) const {
    int total(0);
    auto it = m_kOriginMap.find(fromVertex);
    if (it != m_kOriginMap.end()) {
        for (const auto* edge : it->second)
            if (edge->m_bHasActiveRoute.get()) ++total;
    }
    return total;
}

// Linux XP2 RVA 0x2bfae90
FixedPoint Graph::CountOutgoingRoutesYield(Vertex fromVertex, YieldTypes yield) const {
    FixedPoint total(0);
    auto it = m_kOriginMap.find(fromVertex);
    if (it != m_kOriginMap.end()) {
        for (const auto* edge : it->second)
            if (edge->m_bHasActiveRoute.get()) total += edge->m_kMostRecentRoute.get().GetOriginYieldAmount(yield);
    }
    return total;
}

// Linux XP2 RVA 0x2bfad40
int Graph::CountIncomingRoutes(Vertex toVertex) const {
    int total(0);
    auto it = m_kDestinationMap.find(toVertex);
    if (it != m_kDestinationMap.end()) {
        for (const auto* edge : it->second)
            if (edge->m_bHasActiveRoute.get()) ++total;
    }
    return total;
}

// Linux XP2 RVA 0x2bfb010
FixedPoint Graph::CountIncomingRoutesYield(Vertex toVertex, YieldTypes yield) const {
    FixedPoint total(0);
    auto it = m_kDestinationMap.find(toVertex);
    if (it != m_kDestinationMap.end()) {
        for (const auto* edge : it->second)
            if (edge->m_bHasActiveRoute.get()) total += edge->m_kMostRecentRoute.get().GetDestinationYieldAmount(yield);
    }
    return total;
}

// Linux XP2 RVA 0x2bfc610
void Graph::SubmitJob(Platform::Job & job, const char * pszJobName) {
    const Platform::JobListHandle jobList = m_kJobList;
    Platform::JobSet * pkJobSet = &m_kJobs;
    Platform::JobID jobID(pszJobName, 31);
    Platform::JobManager::PushJobOntoList(jobList, &job, pkJobSet, jobID);
}

// Linux XP2 RVA 0x2bfc660
void Graph::RunJobs() {
    Platform::JobManager::SpawnList(m_kJobList);
}

// Linux XP2 RVA 0x2bfc440
Edge * Graph::AddEdge(Vertex fromVertex, Vertex toVertex) {
    if (GetEdge(fromVertex, toVertex)) return nullptr;
    auto* edge = m_kEdgeAlloc.Alloc();
    edge->Initialize(++m_iTotalEdgesCreated - 1, fromVertex, toVertex);
    m_kEdgeMap.Set(edge->GetID(), edge);
    auto origin = m_kOriginMap.find(fromVertex);
    if (origin == m_kOriginMap.end()) origin = m_kOriginMap.insert(fromVertex).first;
    origin->second.Set(toVertex, edge);
    auto destination = m_kDestinationMap.find(toVertex);
    if (destination == m_kDestinationMap.end()) destination = m_kDestinationMap.insert(toVertex).first;
    destination->second.Set(fromVertex, edge);
    return edge;
}

// Linux XP2 RVA 0x2bfbe00
bool Graph::RemoveEdgeByID(int iID) {
    Edge* edge = nullptr;
    if (!m_kEdgeMap.Find(iID, &edge)) return false;
    m_kOriginMap[edge->m_kFromVertex.get()].Erase(edge->m_kToVertex.get());
    m_kDestinationMap[edge->m_kToVertex.get()].Erase(edge->m_kFromVertex.get());
    m_kEdgeMap.Erase(edge->GetID());
    m_kEdgeAlloc.Free(edge);
    return true;
}

// Linux XP2 RVA 0x2bf9ad0
void Graph::RemoveRouteByCityPair(Player::CityID fromCity, Player::CityID toCity, CityRouteInfo & removedRoute) {
    auto it = m_kOriginMap.find(Vertex(fromCity));
    if ((it != m_kOriginMap.end())) {
        Vertex destination(toCity);
        Edge* edge = nullptr;
        if (!it->second.Find(destination, &edge) || !edge->m_bHasActiveRoute.get()) return;
        if (it->first.m_eType != Vertex::VertexTypes::VERTEX_CITY ||
            destination.m_eType != Vertex::VertexTypes::VERTEX_CITY) return;
        removedRoute.m_kRoute = edge->m_kMostRecentRoute.get();
        removedRoute.m_kOriginCity = it->first.AsCityID();
        removedRoute.m_kDestinationCity = destination.AsCityID();
        edge->RemoveCurrentRoute();
    }
}

// Linux XP2 RVA 0x2bf9dc0
void Graph::RemoveRouteByUnit(Player::UnitID unit, CityRouteInfo & removedRoute) {
    for (auto* edge : m_kEdgeMap) {
        if (!edge->m_bHasActiveRoute.get() || !(edge->m_kMostRecentRoute.get().GetTraderUnit() == unit)) continue;
        const auto& from = edge->m_kFromVertex.get();
        const auto& to = edge->m_kToVertex.get();
        if (from.m_eType != Vertex::VertexTypes::VERTEX_CITY || to.m_eType != Vertex::VertexTypes::VERTEX_CITY) return;
        removedRoute.m_kRoute = edge->m_kMostRecentRoute.get();
        removedRoute.m_kOriginCity = from.AsCityID();
        removedRoute.m_kDestinationCity = to.AsCityID();
        edge->RemoveCurrentRoute();
        return;
    }
}

// Linux XP2 RVA 0x2bf9c20
void Graph::RemoveRoutesByPlayerPair(PlayerTypes fromPlayer, PlayerTypes toPlayer, CityRouteInfoArray & removedRoutes) {
    for (auto* edge : m_kEdgeMap) {
        const auto& from = edge->m_kFromVertex.get();
        const auto& to = edge->m_kToVertex.get();
        if (from.GetPlayer() != fromPlayer || to.GetPlayer() != toPlayer) continue;
        if (!edge->m_bHasActiveRoute.get() || from.m_eType != Vertex::VertexTypes::VERTEX_CITY ||
            to.m_eType != Vertex::VertexTypes::VERTEX_CITY) continue;
        CityRouteInfo removed;
        removed.m_kRoute = edge->m_kMostRecentRoute.get();
        removed.m_kOriginCity = from.AsCityID();
        removed.m_kDestinationCity = to.AsCityID();
        removedRoutes.push_back(removed);
        edge->RemoveCurrentRoute();
    }
}

// Linux XP2 RVA 0x2bf9f00
void Graph::RemoveRoutesByCity(Player::CityID city, CityRouteInfoArray & removedRoutes) {
    for (auto* edge : m_kEdgeMap) {
        if (edge->m_bHasActiveRoute.get()) {
            const auto& from = edge->m_kFromVertex.get();
            const auto& to = edge->m_kToVertex.get();
            if (from.m_eType == Vertex::VertexTypes::VERTEX_CITY &&
                to.m_eType == Vertex::VertexTypes::VERTEX_CITY &&
                (from.AsCityID() == city || to.AsCityID() == city)) {
                CityRouteInfo removed;
                removed.m_kRoute = edge->m_kMostRecentRoute.get();
                removed.m_kOriginCity = from.AsCityID();
                removed.m_kDestinationCity = to.AsCityID();
                removedRoutes.push_back(removed);
                edge->RemoveCurrentRoute();
            }
        }
    }
}

// Linux XP2 RVA 0x2bfa0c0
void Graph::RemoveRoutesByPlayer(PlayerTypes player, CityRouteInfoArray & removedRoutes) {
    for (auto* edge : m_kEdgeMap) {
        if (!edge->m_bHasActiveRoute.get()) continue;
        const auto& from = edge->m_kFromVertex.get();
        const auto& to = edge->m_kToVertex.get();
        if (from.m_eType != Vertex::VertexTypes::VERTEX_CITY ||
            to.m_eType != Vertex::VertexTypes::VERTEX_CITY) continue;
        if (from.GetPlayer() != player && to.GetPlayer() != player) continue;
        CityRouteInfo removed;
        removed.m_kRoute = edge->m_kMostRecentRoute.get();
        removed.m_kOriginCity = from.AsCityID();
        removed.m_kDestinationCity = to.AsCityID();
        removedRoutes.push_back(removed);
        edge->RemoveCurrentRoute();
    }
}

// Linux XP2 RVA 0x2bfc690
bool Graph::Validate() const {
    if (m_kEdgeMap.size() != m_kEdgeAlloc.size()) return false;
    for (auto* edge : m_kEdgeMap) {
        Edge* found = nullptr;
        m_kEdgeMap.Find(edge->GetID(), &found);
        if (found != edge) return false;
        auto origin = m_kOriginMap.find(edge->m_kFromVertex.get());
        if (!(origin != m_kOriginMap.end())) return false;
        origin->second.Find(edge->m_kToVertex.get(), &found);
        if (found != edge) return false;
        auto destination = m_kDestinationMap.find(edge->m_kToVertex.get());
        if (!(destination != m_kDestinationMap.end())) return false;
        destination->second.Find(edge->m_kFromVertex.get(), &found);
        if (found != edge) return false;
    }
    unsigned origins = 0;
    for (const auto& entry : m_kOriginMap) origins += entry.second.size();
    if (origins != m_kEdgeMap.size()) return false;
    unsigned destinations = 0;
    for (const auto& entry : m_kDestinationMap) destinations += entry.second.size();
    return destinations == m_kEdgeMap.size();
}

Graph::~Graph() = default;
}

namespace GameCore::Trade {

// Linux XP2 RVA 0x2bf9630
void PathfinderCachingJob::Execute(const uint32 threadID) {
    MovementPathFinder * pkPathfinder = Movement::Edit().AcquirePathFinder();
    if (pkPathfinder) {
        const unsigned int uiCount = m_pkWorkInUseEntries->size();
        for (std::uint64_t i = 0; i < uiCount; ++i) {
            if (Platform::CompareExchange(
                    reinterpret_cast<volatile int *>(&m_pkWorkInUseEntries->at(i)), 1, 0) == 0)
                Execute(pkPathfinder, m_pkWorkEntries->at(i));
        }
        pkPathfinder->ReleaseLock();
    }
    (void)threadID;
}

} // namespace GameCore::Trade

// Trade routes keep their graph in these tables.
template struct Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0>;
template struct Types::HashTable_Base<Types::_HashMapValueType<GameCore::Trade::Vertex, GameCore::Trade::Edge*>>;
template struct Types::HashTableView<Types::_HashMapValueType<GameCore::Trade::Vertex, GameCore::Trade::Edge*>>;
template class Types::ConstHashTableForwardIterator<Types::_HashMapValueType<GameCore::Trade::Vertex, GameCore::Trade::Edge*>>;

template struct Types::HashTable<GameCore::Trade::Edge*, 51, 0>;
template struct Types::HashTable_Base<GameCore::Trade::Edge*>;
template struct Types::HashTableView<GameCore::Trade::Edge*>;
template class Types::HashTableForwardIterator<GameCore::Trade::Edge*>;
template class Types::ConstHashTableForwardIterator<GameCore::Trade::Edge*>;

template struct Types::HashTable<unsigned char, 1, 0>;
template struct Types::HashTable_Base<unsigned char>;

// Script names are looked up in this table.
template class Types::ConstHashTableForwardIterator<unsigned char>;

#include "Reconstruction/inc/GameEffects/Serialization/Functions.hpp"

namespace Serialization {

// Linux XP2 RVA 0x2bf7ef0
::Serialization::OStream & operator<<(::Serialization::OStream & out, const GameCore::Trade::Vertex & vertex) {
    vertex.Write(out);
    return out;
}

// Linux XP2 RVA 0x2bf7f70
::Serialization::IStream & operator>>(::Serialization::IStream & in, GameCore::Trade::Vertex & vertex) {
    vertex.Read(in);
    return in;
}

} // namespace Serialization

namespace GameCore::Trade {

// Linux XP2 RVA 0x2bf84e0
void Edge::AttachAutoArchive() {
    m_syncArchive.SetID(Player::ComponentID(PlayerTypes::NO_PLAYER, m_iID.get(), Player::ComponentID::GAME_TRADEEDGE).GetBits());
}

// Linux XP2 RVA 0x2bf8530
bool Vertex::IsValid() const {
    return m_eType != VertexTypes::NO_VERTEX;
}

// Linux XP2 RVA 0x2bf8540
size_t Vertex::GetHash() const {
    auto packed = (static_cast<uint64_t>(m_eType) << 48) |
                  (static_cast<uint64_t>(m_iData1) << 32) | static_cast<uint64_t>(m_iData2);
    return std::MSVC2012::Detail::_Bitwise_hash<std::uint64_t>{}(packed);
}

// Linux XP2 RVA 0x2bf8580
AutoVariableString Vertex::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eType = %i, m_iData1 = %i, m_iData2 = %i", static_cast<int>(m_eType), m_iData1, m_iData2);
    return text;
}

// Linux XP2 RVA 0x2bf91c0
bool Edge::IsValid() const {
    return m_iID != -1 && m_kFromVertex.get().IsValid() && m_kToVertex.get().IsValid();
}

// Linux XP2 RVA 0x2bf9460
void Edge::AddNewPath(const PlotIndexArray & pathPlots) {
    m_vMostRecentPath.edit().clear();
    m_vMostRecentPath = pathPlots;
}

// Linux XP2 RVA 0x2bf9570
FAutoArchive & Edge::GetAutoArchive() { return m_syncArchive; }

// Linux XP2 RVA 0x2bf9620
void PathfinderCachingJob::Initialize(PathfinderCachingJob::WorkEntryArray * pkWorkEntries, PathfinderCachingJob::WorkEntryInUseArray * pkInUseEntries) {
    m_pkWorkEntries = pkWorkEntries;
    m_pkWorkInUseEntries = pkInUseEntries;
}

// Linux XP2 RVA 0x2bfb9d0
int Graph::CountRouteToCityStarts(Player::CityID fromCity, Player::CityID toCity) const {
    return CountRouteStarts(Vertex(fromCity), Vertex(toCity));
}

// Linux XP2 RVA 0x2bfba60
int Graph::CountRouteToCityCompletions(Player::CityID fromCity, Player::CityID toCity) const {
    return CountRouteCompletions(Vertex(fromCity), Vertex(toCity));
}

// Linux XP2 RVA 0x2bfc670
void Graph::WaitForJobs() {
    m_kJobs.Wait(nullptr, 0);
}

} // namespace GameCore::Trade

namespace GameCore::Trade {

PathfinderCachingJob::~PathfinderCachingJob() {}

Vertex::Vertex() : m_eType(VertexTypes::NO_VERTEX) {}

Vertex::Vertex(Vertex::VertexTypes eType)
    : m_eType(eType), m_iData1(-1), m_iData2(-1) {}

Vertex::Vertex(Player::CityID kCityID)
    : m_eType(VertexTypes::VERTEX_CITY), m_iData1(static_cast<int>(kCityID.GetPlayer())), m_iData2(kCityID.GetID()) {}

Vertex::Vertex(Player::UnitID kUnitID)
    : m_eType(VertexTypes::VERTEX_UNIT), m_iData1(static_cast<int>(kUnitID.GetPlayer())), m_iData2(kUnitID.GetID()) {}

Vertex::Vertex(PlotCoord kPlotCoord)
    : m_eType(VertexTypes::VERTEX_PLOT), m_iData1(kPlotCoord.x), m_iData2(kPlotCoord.y) {}

Vertex::Vertex(Vertex::VertexTypes eType, int iData1, int iData2)
    : m_eType(eType), m_iData1(iData1), m_iData2(iData2) {}

GameCore::Trade::Edge & Edge::operator=(const GameCore::Trade::Edge & other) { return Assign(other); }

void PathfinderCachingJob::Execute(MovementPathFinder * pkPathfinder, PathfinderCachingJob::WorkEntry & kEntry) {
    if (pkPathfinder && Movement::TestPath(pkPathfinder, kEntry.m_eOriginPlayer, kEntry.m_kOrigin,
                                           kEntry.m_kDestination, 0, &m_kResults) && kEntry.m_pkEdge)
        kEntry.m_pkEdge->AddNewPathFromCacheResult(m_kResults);
}

Edge * Graph::AddEdge(Player::CityID fromCity, Player::CityID toCity) {
    return AddEdge(Vertex(fromCity), Vertex(toCity));
}

Edge * Graph::EditEdge(int iID) {
    Edge* edge = nullptr;
    m_kEdgeMap.Find(iID, &edge);
    return edge;
}

Edge * Graph::EditEdge(Vertex fromVertex, Vertex toVertex) {
    auto it = m_kOriginMap.find(fromVertex);
    if (it != m_kOriginMap.end()) {
        Edge* edge = nullptr;
        it->second.Find(toVertex, &edge);
        return edge;
    }
    return nullptr;
}

} // namespace GameCore::Trade
