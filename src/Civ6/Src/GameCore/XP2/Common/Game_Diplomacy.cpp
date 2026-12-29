#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Lists.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Diplomacy.h"
#include "Reconstruction/inc/GameCore/Rules/Diplomacy/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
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
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP2.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/inc/Localization/String.hpp"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include <cstdio>
#include <cstdlib>

namespace Serialization {

static const int CurrentVersion = 16;

// Linux XP2 RVA 0x29806c0
OStream& operator<<(OStream& stream, const GameCore::Game::GrievanceLogItem& value) {
    stream << CurrentVersion;
    stream << value.m_eTarget;
    stream << value.m_eInitiator;
    stream << value.m_iAmount;
    stream << value.m_iGameTurn;
    stream << value.m_szDescriptionKey;
    stream << value.m_szDescArgKey;
    return stream;
}

// Linux XP2 RVA 0x2980730
IStream& operator>>(IStream& stream, GameCore::Game::GrievanceLogItem& value) {
    int version;
    stream >> version;
    stream >> value.m_eTarget;
    stream >> value.m_eInitiator;
    stream >> value.m_iAmount;
    stream >> value.m_iGameTurn;
    stream >> value.m_szDescriptionKey;
    ReadVersioned(stream, value.m_szDescArgKey, version, 16, "");
    return stream;
}

} // namespace Serialization

// Linux XP2 RVA 0x2986e10
// Linux XP2 RVA 0x2986fe0
// Linux XP2 RVA 0x29871b0
template<class T>
void RemapSymmetricDeal(const T& from, uint fromSize, T& to, uint) {
    const auto& players = GameCore::Player::Manager::GetInstance().GetWasEverAliveIDs();
    const uint toCount = to.size();
    const uint fromCount = from.size();
    for (uint i = 0; i < fromSize / 2; ++i) {
        for (uint j = i + 1; j < fromSize; ++j) {
            const int a = int(players[i]);
            const int b = int(players[j]);
            const auto& relationship = from[fromCount - ((j * (j + 1)) >> 1) + i];
            const int high = a < b ? b : a;
            const int low = a < b ? a : b;
            to[toCount - ((high * (high + 1)) >> 1) + low] = relationship;
        }
    }
}

namespace Serialization {

// Linux XP2 RVA 0x29807b0
OStream& operator<<(OStream& stream, const GameCore::Game::DiplomaticRelations& value) {
    stream << CurrentVersion;
    stream << value.m_maxNumPlayers;
    stream << value.m_hasMet;
    stream << value.m_hasDeclaredFriendship;
    stream << value.m_isPermanentlyAllied;
    stream << value.m_isInDefensivePact;
    stream << value.m_researchAgreementTech;
    stream << value.m_atWar;
    stream << value.m_warInitiator;
    stream << value.m_jointWarTarget;
    stream << value.m_alliesShareVis;
    stream << value.m_TypeofAlliance;
    stream << value.m_SharesSuzerain;
    stream << value.m_AmountOfAlliance;
    stream << value.m_numGrievances;
    stream << value.m_grievanceHolder;
    stream << value.m_TensionScore;
    stream << value.m_GrievanceLog;
    return stream;
}

// Linux XP2 RVA 0x29808e0
IStream& operator>>(IStream& stream, GameCore::Game::DiplomaticRelations& value) {
    value.Reset();
    int version;
    stream >> version;

    using BoolRelationships = ::Types::Vector<
        GameCore::Game::DiplomaticRelationship<bool>,
        ::Types::LinearAlloc::Default<1, 0> >;
    using WarRelationships = ::Types::Vector<
        GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>,
        ::Types::LinearAlloc::Default<1, 0> >;
    using PlayerRelationships = ::Types::Vector<
        GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>,
        ::Types::LinearAlloc::Default<1, 0> >;

    if (version == 1) {
        int maxNumPlayers;
        stream >> maxNumPlayers;

        BoolRelationships hasMet;
        stream >> hasMet;
        RemapSymmetricDeal(hasMet, maxNumPlayers, value.m_hasMet.edit(), 0x40);

        BoolRelationships hasDeclaredFriendship;
        stream >> hasDeclaredFriendship;
        RemapSymmetricDeal(hasDeclaredFriendship, maxNumPlayers,
                           value.m_hasDeclaredFriendship.edit(), 0x40);

        BoolRelationships fakeLoader;
        BoolRelationships isAllied;
        stream >> isAllied;
        RemapSymmetricDeal(isAllied, maxNumPlayers, fakeLoader, 0x40);

        WarRelationships atWar;
        stream >> atWar;
        RemapSymmetricDeal(atWar, maxNumPlayers, value.m_atWar.edit(), 0x40);

        PlayerRelationships warInitiator;
        stream >> warInitiator;
        RemapSymmetricDeal(warInitiator, maxNumPlayers, value.m_warInitiator.edit(), 0x40);
        return stream;
    }

    stream >> value.m_maxNumPlayers;
    stream >> value.m_hasMet;
    stream >> value.m_hasDeclaredFriendship;
    if (version <= 8) {
        ::Types::Vector<GameCore::Game::DiplomaticRelationship<bool>,
                        ::Types::LinearAlloc::Default<1, 0> > fakeLoader;
        stream >> fakeLoader;
    }
    ReadVersioned(stream, value.m_isPermanentlyAllied, version, 7,
                  value.m_isPermanentlyAllied);
    ReadVersioned(stream, value.m_isInDefensivePact, version, 3,
                  value.m_isInDefensivePact);
    ReadVersioned(stream, value.m_researchAgreementTech, version, 4,
                  value.m_researchAgreementTech);
    stream >> value.m_atWar;
    stream >> value.m_warInitiator;

    if (version == 5) {
        int symmetricDealCount =
            (value.m_maxNumPlayers.get() - 1) * value.m_maxNumPlayers.get() >> 1;
        GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes> noPlayer;
        noPlayer.Value = GameCore::PlayerTypes::NO_PLAYER;
        noPlayer.GameTurn = -1;
        value.m_jointWarTarget.edit().assign(symmetricDealCount, noPlayer);

        PlayerRelationships aJointWarPartnerArray;
        stream >> aJointWarPartnerArray;

        int COUNT = (value.m_maxNumPlayers.get() - 1) * value.m_maxNumPlayers.get() >> 1;
        auto MakeIndex = [COUNT](int i, int j) {
            int larger = (i > j) ? i : j;
            int smaller = (i > j) ? j : i;
            return smaller - (larger * (larger + 1) >> 1) + COUNT;
        };
        for (int i = 0; i < value.m_maxNumPlayers.get(); ++i) {
            for (int j = i + 1; j < value.m_maxNumPlayers.get(); ++j) {
                int oldIndex = MakeIndex(i, j);
                GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes> oldPartner =
                    aJointWarPartnerArray[oldIndex];
                if (oldPartner.Value != GameCore::PlayerTypes::NO_PLAYER) {
                    if (value.GetWarType(static_cast<GameCore::PlayerTypes>(i), oldPartner.Value) ==
                        GameCore::WarTypes::JOINT_WAR) {
                        value.SetJointWarTarget(static_cast<GameCore::PlayerTypes>(j), oldPartner.Value,
                                                static_cast<GameCore::PlayerTypes>(i));
                    } else {
                        value.SetJointWarTarget(static_cast<GameCore::PlayerTypes>(i), oldPartner.Value,
                                                static_cast<GameCore::PlayerTypes>(j));
                    }
                }
            }
        }
    } else if (version >= 6) {
        stream >> value.m_jointWarTarget;
    }

    ReadVersioned(stream, value.m_alliesShareVis, version, 12, value.m_alliesShareVis);
    ReadVersioned(stream, value.m_TypeofAlliance, version, 8, value.m_TypeofAlliance);
    ReadVersioned(stream, value.m_SharesSuzerain, version, 10, value.m_SharesSuzerain);
    ReadVersioned(stream, value.m_AmountOfAlliance, version, 11, value.m_AmountOfAlliance);
    ReadVersioned(stream, value.m_numGrievances, version, 13, value.m_numGrievances);
    ReadVersioned(stream, value.m_grievanceHolder, version, 14, value.m_grievanceHolder);
    ReadVersioned(stream, value.m_TensionScore, version, 13, value.m_TensionScore);
    ReadVersioned(stream, value.m_GrievanceLog, version, 15, value.m_GrievanceLog);
    return stream;
}

} // namespace Serialization

// The two grievance queries at 0x2985240 have no exception cleanup.
template const bool& FAutoVariable<bool, GameCore::Player::Diplomacy>::get() const;
template const int& FAutoVariable<int, GameCore::Player::Diplomacy>::get() const;

// Make both indexing operations visible before IsAtWar (0x2983ba0),
// which can return for identical players without opening a stack frame.
using WarRelationship = GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>;
// (conversion instantiation removed)
template const WarRelationship&
::Types::Vector<WarRelationship, ::Types::LinearAlloc::Default<1, 0>>::operator[](size_t) const;

namespace GameCore::Game {

uint DiplomaticRelations::ms_uiComponentIndex = ~0u;
uint DiplomaticRelations::ms_uiComponentID = 0;

// Linux XP2 RVA 0x2981040
DiplomaticRelations::DiplomaticRelations()
    : m_syncArchive(*this, "GameDiplomacy", AutoVariable::GetSyncManager()),
      m_maxNumPlayers("m_maxNumPlayers", m_syncArchive, 0, false),
      m_hasMet("m_hasMet", m_syncArchive),
      m_hasDeclaredFriendship("m_hasDeclaredFriendship", m_syncArchive),
      m_isPermanentlyAllied("m_isPermanentlyAllied", m_syncArchive),
      m_isInDefensivePact("m_isInDefensivePact", m_syncArchive),
      m_researchAgreementTech("m_researchAgreementTech", m_syncArchive),
      m_atWar("m_atWar", m_syncArchive),
      m_warInitiator("m_warInitiator", m_syncArchive),
      m_jointWarTarget("m_jointWarTarget", m_syncArchive),
      m_TypeofAlliance("m_TypeofAlliance", m_syncArchive),
      m_SharesSuzerain("m_SharesSuzerain", m_syncArchive),
      m_AmountOfAlliance("m_AmountOfAlliance", m_syncArchive),
      m_numGrievances("m_numGrievances", m_syncArchive),
      m_grievanceHolder("m_grievanceHolder", m_syncArchive),
      m_TensionScore("m_TensionScore", m_syncArchive),
      m_GrievanceLog("m_GrievanceLog", m_syncArchive),
      m_alliesShareVis("m_alliesShareVis", m_syncArchive) {}

// Linux XP2 RVA 0x29819d0
void DiplomaticRelations::Initialize(GameCore::Game::IInstance * pkParent) {
    m_pkParent = pkParent;
    m_syncArchive.SetID(GameCore::Player::ComponentID(
        static_cast<GameCore::PlayerTypes>(-1), 0,
        GameCore::Player::ComponentID::GAME_DIPLOMACY).GetBits());
    m_maxNumPlayers = 64;
    m_alliesShareVis = true;
    const int relationshipCount = (m_maxNumPlayers.get() - 1) * m_maxNumPlayers.get() >> 1;

    GameCore::Game::DiplomaticRelationship<bool> noRelationship;
    noRelationship.GameTurn = -1;
    noRelationship.Value = false;
    m_hasMet.edit().assign(relationshipCount, noRelationship);
    m_hasDeclaredFriendship.edit().assign(relationshipCount, noRelationship);
    m_isPermanentlyAllied.edit().assign(relationshipCount, noRelationship);
    m_isInDefensivePact.edit().assign(relationshipCount, noRelationship);

    GameCore::Game::DiplomaticRelationship<GameCore::TechTypes> noResearchAgreement;
    noResearchAgreement.Value = static_cast<GameCore::TechTypes>(-1);
    noResearchAgreement.GameTurn = -1;
    m_researchAgreementTech.edit().assign(relationshipCount, noResearchAgreement);

    GameCore::Game::DiplomaticRelationship<GameCore::WarTypes> noWar;
    noWar.Value = static_cast<GameCore::WarTypes>(-1);
    noWar.GameTurn = -1;
    m_atWar.edit().assign(relationshipCount, noWar);

    GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes> noPlayer;
    noPlayer.Value = static_cast<GameCore::PlayerTypes>(-1);
    noPlayer.GameTurn = -1;
    m_warInitiator.edit().assign(relationshipCount, noPlayer);
    m_jointWarTarget.edit().assign(relationshipCount, noPlayer);

    GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes> noAlliance;
    noAlliance.Value = static_cast<GameCore::AllianceTypes>(-1);
    noAlliance.GameTurn = -1;
    m_TypeofAlliance.edit().assign(relationshipCount, noAlliance);

    GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes> noAmountofAlliance;
    noAmountofAlliance.Value = static_cast<GameCore::AllianceTypes>(-1);
    noAmountofAlliance.GameTurn = 0;
    m_AmountOfAlliance.edit().assign(relationshipCount, noAmountofAlliance);

    GameCore::Game::DiplomaticRelationship<int> noCount;
    noCount.Value = 0;
    noCount.GameTurn = -1;
    m_numGrievances.edit().assign(relationshipCount, noCount);
    m_grievanceHolder.edit().assign(relationshipCount, noPlayer);
    m_TensionScore.edit().assign(relationshipCount, noCount);
    m_SharesSuzerain.edit().assign(relationshipCount, noRelationship);
    m_GrievanceLog.edit().clear();

    ::String::Basic header(
        "Game Turn, Initiator, Recipient, Action, Details, Mayhem, Visibility");
    GameCore::Context::Globals::GetLogging()->SetLogFileName(0xb9fc3e2e, L"DiplomacySummary.csv", 0, header.c_str());
    GameCore::Context::Globals::GetLogging()->SetTypeEnabled(0xb9fc3e2e, true);

    if (m_pkParent) {
        auto & signals = GameCore::Context::Globals::GetGame()->GetSignals();
        m_allianceStartsHandle = signals.OnAllianceDeclared.Subscribe(
            GameCore::Message::Slot(this, &DiplomaticRelations::LogAllianceMade));
        m_allianceEndsHandle = signals.OnAllianceEnded.Subscribe(
            GameCore::Message::Slot(this, &DiplomaticRelations::LogAllianceEnded));
        m_gaveInfluenceHandle = signals.OnPlayerGaveInfluenceToken.Subscribe(
            [this](GameCore::Player::Instance * player1,
                   GameCore::Player::Instance * player2, int numTokens,
                   GameCore::PlayerTypes, bool) {
                LogGaveInfluence(player1, player2, numTokens);
            });
        m_dealOfferedHandle = signals.OnDealOffered.Subscribe(
            GameCore::Message::Slot(this, &DiplomaticRelations::LogDeal));
        m_denouncedHandle = signals.OnPlayerDenounced.Subscribe(
            [this](const GameCore::Player::Instance * player1,
                   const GameCore::Player::Instance * player2) {
                LogDenouncement(player1, player2);
            });
        m_cityConqueredHandle = signals.OnCityConquered.Subscribe(
            [this](GameCore::PlayerTypes previousOwner,
                   const GameCore::City::Instance * city) {
                LogCityConquered(previousOwner, city);
            });
        m_delegationHandle = signals.OnDelegationEstablished.Subscribe(
            [this](const GameCore::Player::Instance * player1,
                   const GameCore::Player::Instance * player2) {
                LogDelegation(player1, player2);
            });
        m_embassyHandle = signals.OnEmbassyEstablished.Subscribe(
            [this](const GameCore::Player::Instance * player1,
                   const GameCore::Player::Instance * player2) {
                LogEmbassy(player1, player2);
            });
    }
}

// Linux XP2 RVA 0x2982610
void DiplomaticRelations::Uninitialize() {
    m_allianceStartsHandle.Unsubscribe();
    m_allianceEndsHandle.Unsubscribe();
    m_gaveInfluenceHandle.Unsubscribe();
    m_dealOfferedHandle.Unsubscribe();
    m_denouncedHandle.Unsubscribe();
    m_cityConqueredHandle.Unsubscribe();
    m_delegationHandle.Unsubscribe();
    m_embassyHandle.Unsubscribe();
    m_syncArchive.SetID(0xffffffffu);
}

// Linux XP2 RVA 0x2980fd0
DiplomaticRelations * DiplomaticRelations::CreateComponent() {
    return new (Platform::GetMemBlockType(),
                C6_SRC_XP2_COMMON("Game_Diplomacy.cpp"),
                0x102, 0x33, 0) DiplomaticRelations();
}

// Linux XP2 RVA 0x2980ec0
void DiplomaticRelations::SetJointWarTarget(GameCore::PlayerTypes initiator,
                                            GameCore::PlayerTypes partner,
                                            GameCore::PlayerTypes target) {
    auto & relationship = GetSymmetricDeal(initiator, partner, m_jointWarTarget.edit());
    relationship.Value = target;
    relationship.GameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
}

// Linux XP2 RVA 0x2983170
bool DiplomaticRelations::IsAllied(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    if (a == b) return false;
    return GetSymmetricDealValue(a, b, m_TypeofAlliance.get()) != static_cast<GameCore::AllianceTypes>(-1);
}

// Linux XP2 RVA 0x2983880
bool DiplomaticRelations::IsPermanentlyAllied(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    if (a == b) return false;
    return GetSymmetricDealValue(a, b, m_isPermanentlyAllied.get());
}

// Linux XP2 RVA 0x2983190
int DiplomaticRelations::GetAlliancePointsPerTurn(GameCore::PlayerTypes a, GameCore::PlayerTypes b,
                                                  ::String::Basic * TooltipString) const {
    const GameCore::Game::GlobalParameters * const & globals =
        GameCore::Context::Globals::GetParameters();
    const GameCore::Player::Instance & player1 = GameCore::Player::Manager::GetInstance().GetPlayer(a);
    const GameCore::Player::Instance & player2 = GameCore::Player::Manager::GetInstance().GetPlayer(b);
    const GameCore::Player::Diplomacy & pDiplomacy1 = player1.GetDiplomacy();
    const GameCore::Player::Diplomacy & pDiplomacy2 = player2.GetDiplomacy();
    int multiplier = globals->ALLIANCE_POINTS_MULTIPLIER();
    int points = globals->ALLIANCE_POINTS_MULTIPLIER();
    if (TooltipString) {
        Localization::String tempLocString =
            Localization::Lookup("LOC_ALLIANCE_POINTS_FROM_DEFAULT");
        tempLocString << (static_cast<float>(points) / multiplier);
        TooltipString->Append(tempLocString.toUTF8());
    }

    int tradePoints = 0;
    if (GameCore::Trade::Manager::Get().CountOutgoingRoutesTo(a, b)) {
        tradePoints = globals->ALLIANCE_POINTS_FOR_TRADE() +
                      pDiplomacy1.GetAlliancePointsForTradeModifier() +
                      pDiplomacy2.GetAlliancePointsForTradeModifier();
    }
    points += tradePoints;
    if (TooltipString) {
        Localization::String tempLocString =
            Localization::Lookup("LOC_ALLIANCE_POINTS_FROM_TRADE_ROUTES_TO_THEM");
        tempLocString << (static_cast<float>(tradePoints) / multiplier);
        TooltipString->Append(tempLocString.toUTF8());
    }

    tradePoints = 0;
    if (GameCore::Trade::Manager::Get().CountOutgoingRoutesTo(b, a)) {
        tradePoints = globals->ALLIANCE_POINTS_FOR_TRADE() +
                      pDiplomacy1.GetAlliancePointsForTradeModifier() +
                      pDiplomacy2.GetAlliancePointsForTradeModifier();
    }
    points += tradePoints;
    if (TooltipString) {
        Localization::String tempLocString =
            Localization::Lookup("LOC_ALLIANCE_POINTS_FROM_TRADE_ROUTES_FROM_THEM");
        tempLocString << (static_cast<float>(tradePoints) / multiplier);
        TooltipString->Append(tempLocString.toUTF8());
    }

    int warPoints = pDiplomacy1.GetAlliancePointsForCommonEnemyModifier() +
                    pDiplomacy2.GetAlliancePointsForCommonEnemyModifier();
    int pointsFromWar = 0;
    if (warPoints == true) {
        for (GameCore::PlayerTypes otherPlayer :
             GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
            if (player1.IsAtWarWith(otherPlayer) && player2.IsAtWarWith(otherPlayer)) {
                pointsFromWar = warPoints;
                break;
            }
        }
        points += pointsFromWar;
        if (TooltipString) {
            Localization::String tempLocString =
                Localization::Lookup("LOC_ALLIANCE_POINTS_FROM_COMMON_ENEMY");
            tempLocString << (static_cast<float>(pointsFromWar) / multiplier);
            TooltipString->Append(tempLocString.toUTF8());
        }
    }

    const auto society =
        GameCore::Game::SecretSocietyManager::Get().AreMembersOfSameSociety(a, b);
    if (society != static_cast<decltype(society)>(-1)) {
        const int societyPoints = globals->ALLIANCE_POINTS_FOR_SOCIETY();
        points += societyPoints;
        if (TooltipString) {
            Localization::String tempLocString =
                Localization::Lookup("LOC_ALLIANCE_POINTS_FROM_SOCIETIES");
            tempLocString << (static_cast<float>(societyPoints) / multiplier);
            TooltipString->Append(tempLocString.toUTF8());
        }
    }

    int iModifier = pDiplomacy1.GetAlliancePointsModifier();
    if (iModifier) {
        points += iModifier;
        if (TooltipString) {
            Localization::String tempLocString =
                Localization::Lookup("LOC_ALLIANCE_POINTS_FROM_YOUR_MODIFIER");
            tempLocString << (static_cast<float>(iModifier) / multiplier);
            TooltipString->Append(tempLocString.toUTF8());
        }
    }
    iModifier = pDiplomacy2.GetAlliancePointsModifier();
    if (iModifier) {
        points += iModifier;
        if (TooltipString) {
            Localization::String tempLocString =
                Localization::Lookup("LOC_ALLIANCE_POINTS_FROM_THEIR_MODIFIER");
            tempLocString << (static_cast<float>(iModifier) / multiplier);
            TooltipString->Append(tempLocString.toUTF8());
        }
    }

    const GameCore::Player::Governors & kPlayerGovernorsA =
        GameCore::Player::Governors::Get(a);
    for (const GameCore::Governor::Instance & gov : kPlayerGovernorsA) {
        if (gov.GetAssignedCity()) {
            if (const GameCore::Governor::Instance * pkGovernor =
                    kPlayerGovernorsA.GetAssignedGovernor(gov.GetAssignedCity())) {
                if (pkGovernor->IsEstablished()) {
                    const int iPointsFromGovernors = pkGovernor->GetAlliancePoints();
                    if (iPointsFromGovernors > 0) {
                        points += iPointsFromGovernors;
                        if (TooltipString) {
                            Localization::String tempLocString = Localization::Lookup(
                                "LOC_ALLIANCE_POINTS_FROM_YOUR_GOVERNOR");
                            tempLocString << (static_cast<float>(iPointsFromGovernors) / multiplier);
                            TooltipString->Append(tempLocString.toUTF8());
                        }
                    }
                }
            }
        }
    }

    const GameCore::Player::Governors & kPlayerGovernorsB =
        GameCore::Player::Governors::Get(b);
    for (const GameCore::Governor::Instance & gov : kPlayerGovernorsB) {
        if (gov.GetAssignedCity()) {
            if (const GameCore::Governor::Instance * pkGovernor =
                    kPlayerGovernorsB.GetAssignedGovernor(gov.GetAssignedCity())) {
                if (pkGovernor->IsEstablished()) {
                    const int iPointsFromGovernors = pkGovernor->GetAlliancePoints();
                    if (iPointsFromGovernors > 0) {
                        points += iPointsFromGovernors;
                        if (TooltipString) {
                            Localization::String tempLocString = Localization::Lookup(
                                "LOC_ALLIANCE_POINTS_FROM_THEIR_GOVERNOR");
                            tempLocString << (static_cast<float>(iPointsFromGovernors) / multiplier);
                            TooltipString->Append(tempLocString.toUTF8());
                        }
                    }
                }
            }
        }
    }
    return points;
}

// Linux XP2 RVA 0x29838e0
void DiplomaticRelations::SetHasDeclaredFriendship(GameCore::PlayerTypes a,
                                                    GameCore::PlayerTypes b,
                                                    bool friendship) {
    auto & relationship = GetSymmetricDeal(a, b, m_hasDeclaredFriendship.edit());
    relationship.Value = friendship;
    relationship.GameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    if (friendship) {
        GameCore::Context::Globals::GetGame()->GetSignals().OnFriendshipDeclared.Dispatch(
            &GameCore::Player::Manager::GetInstance().GetPlayer(a),
            &GameCore::Player::Manager::GetInstance().GetPlayer(b));
        LogDiplomaticEvent(a, b, "Declared Friends", "");
    } else {
        GameCore::Context::Globals::GetGame()->GetSignals().OnFriendshipEnded.Dispatch(
            &GameCore::Player::Manager::GetInstance().GetPlayer(a),
            &GameCore::Player::Manager::GetInstance().GetPlayer(b));
        LogDiplomaticEvent(a, b, "Friendship Ends", "");
    }
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0xeaa9d373, 0x8654469f),
        GameCore::Reporting::Value(0xd6fcf3e4, static_cast<int>(a)),
        GameCore::Reporting::Value(0xa1fbc372, static_cast<int>(b)),
        GameCore::Reporting::Value(0x15808e44, relationship.Value));
}

// Linux XP2 RVA 0x2983ba0
bool DiplomaticRelations::IsAtWar(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    if (a == b) return false;
    return GetSymmetricDealValue(a, b, m_atWar.get()) != static_cast<GameCore::WarTypes>(-1);
}

// Linux XP2 RVA 0x2983be0
void DiplomaticRelations::DecayGrievanceScore(GameCore::PlayerTypes a, GameCore::PlayerTypes b) {
    auto & grievance = GetSymmetricDeal(a, b, m_numGrievances.edit());
    auto & holder = GetSymmetricDeal(a, b, m_grievanceHolder.edit());
    const int iDelta = ComputeGrievanceChangePerTurn(a, b, nullptr);
    const int newValue = grievance.Value + iDelta;
    grievance.Value = std::max(0, newValue);
    if (newValue <= 0) holder.Value = static_cast<GameCore::PlayerTypes>(-1);
}

// Linux XP2 RVA 0x2983c70
void DiplomaticRelations::SetHasMet(GameCore::PlayerTypes a, GameCore::PlayerTypes b) {
    auto & relationship = GetSymmetricDeal(a, b, m_hasMet.edit());
    relationship.Value = true;
    relationship.GameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    LogDiplomaticEvent(a, b, "Met", "");
}

// Linux XP2 RVA 0x2983e90
void DiplomaticRelations::SetIsAllied(GameCore::PlayerTypes a, GameCore::PlayerTypes b,
                                      GameCore::AllianceTypes allied) {
    auto & relationship = GetSymmetricDeal(a, b, m_TypeofAlliance.edit());
    if (relationship.Value == allied &&
        relationship.GameTurn == GameCore::Context::Globals::GetGame()->GetCurrentGameTurn())
        return;
    const GameCore::AllianceTypes oldValue = relationship.Value;
    relationship.Value = allied;
    relationship.GameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    if (allied != static_cast<GameCore::AllianceTypes>(-1)) {
        GameCore::Context::Globals::GetGame()->GetSignals().OnAllianceDeclared.Dispatch(
            &GameCore::Player::Manager::GetInstance().GetPlayer(a),
            &GameCore::Player::Manager::GetInstance().GetPlayer(b), allied);
        SetIsInDefensivePact(a, b, true);
        LogDiplomaticEvent(a, b, "Allied", "");
    } else {
        GameCore::Context::Globals::GetGame()->GetSignals().OnAllianceEnded.Dispatch(
            &GameCore::Player::Manager::GetInstance().GetPlayer(a),
            &GameCore::Player::Manager::GetInstance().GetPlayer(b), oldValue);
        GameCore::Reporting::Event::Send(0x068c17ef,
                                         static_cast<int>(a), static_cast<int>(b),
                                         static_cast<int>(oldValue));
        SetIsInDefensivePact(a, b, false);
        LogDiplomaticEvent(a, b, "Alliance Ends", "");
    }
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0xeaa9d373, 0x450c5dde),
        GameCore::Reporting::Value(0xd6fcf3e4, static_cast<int>(a)),
        GameCore::Reporting::Value(0xa1fbc372, static_cast<int>(b)),
        GameCore::Reporting::Value(0x15808e44, relationship.Value != AllianceTypes(0)));

    if (GameCore::Player::Manager::GetInstance().GetPlayer(a).GetDiplomacy().IsAlliancesProvideSharedVis() ||
        GameCore::Player::Manager::GetInstance().GetPlayer(b).GetDiplomacy().IsAlliancesProvideSharedVis()) {
        if (allied != AllianceTypes(-1) && oldValue == AllianceTypes(-1)) {
            Map::Player::Visibility::Manager::GetInstance().AddOutgoingVisibility(a, b);
            Map::Player::Visibility::Manager::GetInstance().AddOutgoingVisibility(b, a);
        } else if (allied == AllianceTypes(-1) && oldValue != AllianceTypes(-1)) {
            Map::Player::Visibility::Manager::GetInstance().RemoveOutgoingVisibility(a, b);
            Map::Player::Visibility::Manager::GetInstance().RemoveOutgoingVisibility(b, a);
        }
    }
}

// Linux XP2 RVA 0x2984270
void DiplomaticRelations::SetIsInDefensivePact(GameCore::PlayerTypes a, GameCore::PlayerTypes b,
                                                bool pact) {
    auto & relationship = GetSymmetricDeal(a, b, m_isInDefensivePact.edit());
    relationship.Value = pact;
    relationship.GameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    if (pact) {
        GameCore::Context::Globals::GetGame()->GetSignals().OnDefensivePactDeclared.Dispatch(
            &GameCore::Player::Manager::GetInstance().GetPlayer(a),
            &GameCore::Player::Manager::GetInstance().GetPlayer(b));
        LogDiplomaticEvent(a, b, "Defensive Pact", "");
    } else {
        GameCore::Context::Globals::GetGame()->GetSignals().OnDefensivePactEnded.Dispatch(
            &GameCore::Player::Manager::GetInstance().GetPlayer(a),
            &GameCore::Player::Manager::GetInstance().GetPlayer(b));
        LogDiplomaticEvent(a, b, "Defensive Pact Ends", "");
    }
}

// Linux XP2 RVA 0x2984420
void DiplomaticRelations::ResetAllianceDuration(GameCore::PlayerTypes a, GameCore::PlayerTypes b) {
    auto & relationship = GetSymmetricDeal(a, b, m_TypeofAlliance.edit());
    if (relationship.Value != static_cast<GameCore::AllianceTypes>(-1))
        relationship.GameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
}

// Linux XP2 RVA 0x2984470
void DiplomaticRelations::SetPermanentAlliance(GameCore::PlayerTypes a, GameCore::PlayerTypes b) {
    SetHasDeclaredFriendship(a, b, true);
    auto & relationship = GetSymmetricDeal(a, b, m_isPermanentlyAllied.edit());
    relationship.Value = true;
    relationship.GameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    GameCore::Context::Globals::GetGame()->GetSignals().OnAllianceDeclared.Dispatch(
        &GameCore::Player::Manager::GetInstance().GetPlayer(a),
        &GameCore::Player::Manager::GetInstance().GetPlayer(b), AllianceTypes::NO_ALLIANCE);
    LogDiplomaticEvent(a, b, "Permanently Allied", "");
    GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xeaa9d373, 0x450c5dde),
                                     GameCore::Reporting::Value(0xd6fcf3e4, static_cast<int>(a)),
                                     GameCore::Reporting::Value(0xa1fbc372, static_cast<int>(b)),
                                     GameCore::Reporting::Value(0x15808e44, true));
    if (GameCore::Rules::Diplomacy::Get().AlliesShareVisibility()) {
        GameCore::Map::Player::Visibility::Manager::GetInstance().AddOutgoingVisibility(a, b);
        GameCore::Map::Player::Visibility::Manager::GetInstance().AddOutgoingVisibility(b, a);
    }
}

// Linux XP2 RVA 0x2984690
void DiplomaticRelations::SetResearchAgreementTech(GameCore::PlayerTypes a, GameCore::PlayerTypes b,
                                                   GameCore::TechTypes tech) {
    auto & relationship = GetSymmetricDeal(a, b, m_researchAgreementTech.edit());
    relationship.Value = tech;
    relationship.GameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    if (tech != static_cast<GameCore::TechTypes>(-1)) {
        GameCore::Context::Globals::GetGame()->GetSignals().OnResearchAgreementDeclared.Dispatch(
            &GameCore::Player::Manager::GetInstance().GetPlayer(a),
            &GameCore::Player::Manager::GetInstance().GetPlayer(b));
        LogDiplomaticEvent(a, b, "Research Agreement", "");
    } else {
        GameCore::Context::Globals::GetGame()->GetSignals().OnResearchAgreementEnded.Dispatch(
            &GameCore::Player::Manager::GetInstance().GetPlayer(a),
            &GameCore::Player::Manager::GetInstance().GetPlayer(b));
        LogDiplomaticEvent(a, b, "Research Agreement Ends", "");
    }
}

// Linux XP2 RVA 0x2983d30
void DiplomaticRelations::LogDiplomaticEvent(PlayerTypes eInitiator, PlayerTypes eRecipient,
                                             ::String::Basic szEvent, ::String::Basic szDetails) {
    auto* log = Context::Globals::GetLogging()->GetLogFile(0xb9fc3e2e);
    if (log && log->IsEnabled()) {
        const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
        const float fMayhem = Context::Globals::GetGame()->GetGlobalAi().GetMayhemTracker().GetMayhem();
        const int iVisibility = static_cast<int>(
            Context::Globals::GetPlayer(eInitiator).GetDiplomacy().GetVisibilityOn(eRecipient));
        ::String::Basic event("");
        event.Format("%d, %d, %d, %s, %s, %6.1f, %d", turn, static_cast<int>(eInitiator),
                     static_cast<int>(eRecipient), szEvent.c_str(), szDetails.c_str(), fMayhem, iVisibility);
        log->Message(event.c_str());
    }
}

// Linux XP2 RVA 0x29820f0
void DiplomaticRelations::LogAllianceMade(const Player::Instance* player1,
                                          const Player::Instance* player2, uint alliance) {
    if (static_cast<AllianceTypes>(alliance) != AllianceTypes::NO_ALLIANCE)
        LogDiplomaticEvent(player1->GetID(), player2->GetID(), "Alliance Starts",
                           GameCore::Types::GetDisplayName(static_cast<AllianceTypes>(alliance)));
}

// Linux XP2 RVA 0x2982190
void DiplomaticRelations::LogAllianceEnded(const Player::Instance* player1,
                                           const Player::Instance* player2, uint alliance) {
    if (static_cast<AllianceTypes>(alliance) != AllianceTypes::NO_ALLIANCE)
        LogDiplomaticEvent(player1->GetID(), player2->GetID(), "Alliance Ends",
                           GameCore::Types::GetDisplayName(static_cast<AllianceTypes>(alliance)));
}

// Linux XP2 RVA 0x2982250
void DiplomaticRelations::LogDeal(const Player::Instance* player1, const Player::Instance* player2,
                                  Diplomacy::Deal::ProposalAction status,
                                  const Diplomacy::Deal::Instance& deal) {
    using Diplomacy::Deal::ProposalAction;
    ::String::Basic szEvent("Deal ERROR");
    switch (status) {
    case ProposalAction::ACCEPTED:
        szEvent = "Deal Accepted";
        break;
    case ProposalAction::REJECTED:
        szEvent = "Deal Rejected";
        break;
    case ProposalAction::ADJUSTED:
        szEvent = "Deal Adjusted";
        break;
    case ProposalAction::PROPOSED:
        szEvent = "Deal Proposed";
        break;
    case ProposalAction::DEMANDED:
        szEvent = "Deal Demanded";
        break;
    default:
        szEvent.Format("Deal status %d", status);
        break;
    case ProposalAction::CLOSED:
        szEvent = "Deal Closed";
        break;
    case ProposalAction::GIFTED:
        szEvent = "Deal Gifted";
        break;
    case ProposalAction::REJECTED_PERMANENT:
        szEvent = "Deal Rejected For Good";
        break;
    }

    ::String::Basic szDetails;
    ::String::Basic szItem;
    for (const auto& pItem : deal.GetItems()) {
        if (!pItem) continue;
        ::String::Buffer<256, ::String::Encoding::ASCII> szDescription;
        pItem->ItemDescription(szDescription.GetBufferWriter(), szDescription.GetBufferSize());
        szItem.Format("%d %s for %d turns from %d to %d; ", pItem->GetAmount(), szDescription.c_str(),
                      pItem->GetDuration(), static_cast<int>(pItem->GetFromPlayer()),
                      static_cast<int>(pItem->GetToPlayer()));
        szDetails += szItem;
    }
    LogDiplomaticEvent(player1->GetID(), player2->GetID(), szEvent, szDetails);
}

// Linux XP2 RVA 0x2986160
void DiplomaticRelations::LogPromiseKept(const Player::Instance* player1, const Player::Instance* player2,
                                         PromiseTypes promise) {
    const char* szPromise = "";
    switch (promise) {
    case PromiseTypes::PROMISE_DONT_CONVERT_MY_CITIES:
        szPromise = "Convert Cities";
        break;
    case PromiseTypes::PROMISE_DONT_DIG_UP_MY_ARTIFACTS:
        szPromise = "Artifacts";
        break;
    case PromiseTypes::PROMISE_DONT_SPY_ON_ME:
        szPromise = "Spy";
        break;
    case PromiseTypes::PROMISE_DONT_SETTLE_NEAR_ME:
        szPromise = "Settle";
        break;
    default:
        break;
    }
    LogDiplomaticEvent(player1->GetID(), player2->GetID(), "Promise Kept", szPromise);
}

// Linux XP2 RVA 0x2986250
void DiplomaticRelations::LogPromiseBroken(const Player::Instance* player1, const Player::Instance* player2,
                                           PromiseTypes promise, bool bPromiseMade) {
    const char* szPromise = "";
    switch (promise) {
    case PromiseTypes::PROMISE_DONT_CONVERT_MY_CITIES:
        szPromise = "Convert Cities";
        break;
    case PromiseTypes::PROMISE_DONT_DIG_UP_MY_ARTIFACTS:
        szPromise = "Artifacts";
        break;
    case PromiseTypes::PROMISE_DONT_SPY_ON_ME:
        szPromise = "Spy";
        break;
    case PromiseTypes::PROMISE_DONT_SETTLE_NEAR_ME:
        szPromise = "Settle";
        break;
    default:
        break;
    }
    if (bPromiseMade)
        LogDiplomaticEvent(player1->GetID(), player2->GetID(), "Promise Broken", szPromise);
    else
        LogDiplomaticEvent(player1->GetID(), player2->GetID(), "Promise Not Made But Behavior Repeated", szPromise);
}

// Linux XP2 RVA 0x2985c70
void DiplomaticRelations::LogGaveInfluence(Player::Instance* player1, Player::Instance* player2,
                                            int iNumTokens) {
    if (iNumTokens > 0)
        LogDiplomaticEvent(player1->GetID(), player2->GetID(), "Gave Influence", "");
}

// Linux XP2 RVA 0x2985d10
void DiplomaticRelations::LogDenouncement(const Player::Instance* player1,
                                          const Player::Instance* player2) {
    LogDiplomaticEvent(player1->GetID(), player2->GetID(), "Denounced", "");
}

// Linux XP2 RVA 0x2985db0
void DiplomaticRelations::LogCityConquered(PlayerTypes ePrevOwner, const City::Instance* pkNewCity) {
    LogDiplomaticEvent(pkNewCity->GetOwner(), ePrevOwner, "City Capture", pkNewCity->GetName());
}

// Linux XP2 RVA 0x2985e40
void DiplomaticRelations::LogDelegation(const Player::Instance* player1,
                                        const Player::Instance* player2) {
    LogDiplomaticEvent(player1->GetID(), player2->GetID(), "Delegation", "");
}

// Linux XP2 RVA 0x2985ee0
void DiplomaticRelations::LogEmbassy(const Player::Instance* player1,
                                    const Player::Instance* player2) {
    LogDiplomaticEvent(player1->GetID(), player2->GetID(), "Embassy", "");
}

// Linux XP2 RVA 0x2984c20
::String::Basic DiplomaticRelations::GetWarTypeString(WarTypes war) const {
    ::String::Basic warString("");
    switch (war) {
    case WarTypes::FORMAL_WAR: warString = "Formal"; break;
    case WarTypes::HOLY_WAR: warString = "Holy"; break;
    case WarTypes::LIBERATION_WAR: warString = "Liberation"; break;
    case WarTypes::RECONQUEST_WAR: warString = "Reconquest"; break;
    case WarTypes::PROTECTORATE_WAR: warString = "Protectorate"; break;
    case WarTypes::COLONIAL_WAR: warString = "Colonial"; break;
    case WarTypes::TERRITORIAL_WAR: warString = "Territorial"; break;
    case WarTypes::SURPRISE_WAR: warString = "Surprise"; break;
    case WarTypes::DEFENSIVE_PACT: warString = "Defensive Pact"; break;
    case WarTypes::JOINT_WAR: warString = "Joint War"; break;
    case WarTypes::SUZERAIN_WAR: warString = "Suzerain War"; break;
    case WarTypes::GOLDEN_AGE_WAR: warString = "Golden Age War"; break;
    case WarTypes::EMERGENCY_WAR: warString = "Emergency War"; break;
    case WarTypes::WAR_OF_RETRIBUTION: warString = "War of Retribution"; break;
    case WarTypes::IDEOLOGICAL_WAR: warString = "Ideological War"; break;
    default: break;
    }
    return warString;
}

// Linux XP2 RVA 0x2984860
void DiplomaticRelations::SetAtWar(GameCore::PlayerTypes a, GameCore::PlayerTypes b,
                                   GameCore::WarTypes war) {
    if (!HasMet(a, b) && war != static_cast<GameCore::WarTypes>(-1))
        GameCore::Player::Manager::GetInstance().Meet(
            a, b, nullptr, GameCore::Player::ComponentID());

    auto & relationship = GetSymmetricDeal(a, b, m_atWar.edit());
    relationship.Value = war;
    relationship.GameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    auto & initiator = GetSymmetricDeal(a, b, m_warInitiator.edit());
    initiator.GameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();

    if (war != static_cast<GameCore::WarTypes>(-1)) {
        initiator.Value = a;
        ::String::Basic warString = GetWarTypeString(war);
        LogDiplomaticEvent(a, b, "At War", warString);
        GameCore::Player::Manager::Edit().EditPlayer(a).EditDiplomacy().ResetDenouncement(b);
        GameCore::Player::Manager::Edit().EditPlayer(b).EditDiplomacy().ResetDenouncement(a);
        if (GameCore::Player::Manager::GetInstance().GetPlayer(a).IsAlive() &&
            GameCore::Player::Manager::GetInstance().GetPlayer(b).IsAlive()) {
            GameCore::Player::Manager::Edit().EditPlayer(a).EditDiplomacy().ExpelFromTerritory(
                b, GameCore::Player::Diplomacy::ExpelReason::WAR_DECLARED, nullptr);
            GameCore::Player::Manager::Edit().EditPlayer(b).EditDiplomacy().ExpelFromTerritory(
                a, GameCore::Player::Diplomacy::ExpelReason::WAR_DECLARED, nullptr);
            GameCore::Map::Player::Visibility::Manager::GetInstance().AddOutgoingVisibilityBlocker(b, a);
            GameCore::Map::Player::Visibility::Manager::GetInstance().AddOutgoingVisibilityBlocker(b, a);
            GameCore::Map::Player::Visibility::Manager::GetInstance().AddOutgoingVisibilityBlocker(a, b);
        }
    } else {
        initiator.Value = static_cast<GameCore::PlayerTypes>(-1);
        LogDiplomaticEvent(a, b, "Peace", "");
        if (GameCore::Player::Manager::GetInstance().GetPlayer(a).IsAlive() &&
            GameCore::Player::Manager::GetInstance().GetPlayer(b).IsAlive()) {
            GameCore::Player::Manager::Edit().EditPlayer(a).EditDiplomacy().ExpelFromTerritory(
                b, GameCore::Player::Diplomacy::ExpelReason::PEACE_DECLARED, nullptr);
            GameCore::Player::Manager::Edit().EditPlayer(b).EditDiplomacy().ExpelFromTerritory(
                a, GameCore::Player::Diplomacy::ExpelReason::PEACE_DECLARED, nullptr);
            GameCore::Map::Player::Visibility::Manager::GetInstance().RemoveOutgoingVisibilityBlocker(b, a);
            GameCore::Map::Player::Visibility::Manager::GetInstance().RemoveOutgoingVisibilityBlocker(b, a);
            GameCore::Map::Player::Visibility::Manager::GetInstance().RemoveOutgoingVisibilityBlocker(a, b);
        }
    }
}

// Linux XP2 RVA 0x2984ee0
void DiplomaticRelations::SetSharesSuzerain(GameCore::PlayerTypes a, GameCore::PlayerTypes b,
                                            bool shares) {
    auto & relationship = GetSymmetricDeal(a, b, m_SharesSuzerain.edit());
    relationship.Value = shares;
    relationship.GameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    if (shares)
        LogDiplomaticEvent(a, b, "Shares Suzerain", "");
    else
        LogDiplomaticEvent(a, b, "No longer shares Suzerain", "");
}

// Linux XP2 RVA 0x29850e0
void DiplomaticRelations::ChangeGrievanceAndTension(GameCore::PlayerTypes a, GameCore::PlayerTypes b,
                                                    int amount) {
    ChangeGrievanceScore(a, b, amount);
    ChangeTensionScore(a, b, amount < 0 ? -amount : amount);
}

// Linux XP2 RVA 0x2985120
void DiplomaticRelations::ChangeGrievanceScore(GameCore::PlayerTypes a, GameCore::PlayerTypes b,
                                               int amount) {
    auto & grievance = GetSymmetricDeal(a, b, m_numGrievances.edit());
    auto & holder = GetSymmetricDeal(a, b, m_grievanceHolder.edit());
    grievance.GameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    GameCore::PlayerTypes otherPlayer;
    if (holder.Value == a || holder.Value == GameCore::PlayerTypes::NO_PLAYER) {
        if (holder.Value == GameCore::PlayerTypes::NO_PLAYER) holder.Value = a;
        otherPlayer = b;
        grievance.Value += amount;
    } else {
        otherPlayer = a;
        grievance.Value -= amount;
    }
    if (grievance.Value < 0) {
        holder.Value = otherPlayer;
        grievance.Value = std::abs(grievance.Value);
    }
}

// Linux XP2 RVA 0x29851e0
void DiplomaticRelations::ChangeTensionScore(GameCore::PlayerTypes a, GameCore::PlayerTypes b,
                                             int amount) {
    auto & tension = GetSymmetricDeal(a, b, m_TensionScore.edit());
    if (amount > 0) tension.GameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    tension.Value += amount;
    if (tension.Value < 0) tension.Value = 0;
}

// Linux XP2 RVA 0x2985b00
int DiplomaticRelations::GetGrievanceScore(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    int result = 0;
    if (a != b) {
        const GameCore::PlayerTypes holder =
            GetSymmetricDealValue(a, b, m_grievanceHolder.get());
        if (holder != static_cast<GameCore::PlayerTypes>(-1)) {
            const int score = GetSymmetricDealValue(a, b, m_numGrievances.get());
            result = (holder == a ? 1 : -1) * score;
        }
    }
    return result;
}

// Linux XP2 RVA 0x2985240
int DiplomaticRelations::ComputeGrievanceChangePerTurn(GameCore::PlayerTypes eTarget,
                                                       GameCore::PlayerTypes eInitiator,
                                                       ::String::Basic * szString) {
    int iReturnValue = 0;
    ::String::Basic szLineItems;
    GameCore::Player::Instance & kInitiator =
        GameCore::Context::Globals::GetPlayer(eInitiator);
    GameCore::Player::Instance & kTarget = GameCore::Context::Globals::GetPlayer(eTarget);
    if (IsAtWar(eTarget, eInitiator)) {
        if (szString) {
            *szString = Localization::Lookup("LOC_DIPLO_GRIEVANCE_TOOLTIP_AT_WAR").toUTF8();
        }
        return 0;
    }

    auto & grievanceValue = GetSymmetricDeal(eTarget, eInitiator, m_numGrievances.edit());
    auto & grievanceHolder = GetSymmetricDeal(eTarget, eInitiator, m_grievanceHolder.edit());
    GameCore::Player::Instance * pkGrievanceCauser;
    if (grievanceHolder.Value == eTarget)
        pkGrievanceCauser = &kInitiator;
    else
        pkGrievanceCauser = &kTarget;
    if (pkGrievanceCauser->GetDiplomacy().IsGrievanceDecayDisabled()) {
        if (szString) {
            *szString = Localization::Lookup("LOC_DIPLO_GRIEVANCE_TOOLTIP_DISABLED").toUTF8();
        }
        return 0;
    }

    if (grievanceValue.Value != 0) {
        const GameCore::EraTypes currentEra = GameCore::Game::Eras::Get().GetCurrentEra();
        const uint32 eraHash = GameCore::Definitions::GetEraDefinitions()
                                   .At(static_cast<uint>(currentEra))->GetEraTypeHash();
        const GameCore::Definition::Era_XP2 * pEraDef =
            GameCore::Definitions::GetEra_XP2Definitions().Find(eraHash);
        if (pEraDef) {
            const int iDecayAmount = pEraDef->GetGrievanceDecayRate();
            iReturnValue -= iDecayAmount;
            if (szString) {
                Localization::String szLocString =
                    Localization::Lookup("LOC_DIPLO_GRIEVANCE_TOOLTIP_DECAY");
                szLocString << -iDecayAmount;
                szLocString << GameCore::Definitions::GetEraDefinitions()
                                   .At(static_cast<uint>(currentEra))->GetName();
                szLineItems += szLocString.toUTF8();
            }
        }
    }

    if (grievanceHolder.Value == eTarget) {
        const GameCore::Player::Governors & kPlayerGovernorsA =
            GameCore::Player::Governors::Get(eInitiator);
        for (const GameCore::Governor::Instance& gov : kPlayerGovernorsA) {
            if (gov.GetAssignedCity() && gov.GetAssignedCity()->GetOwner() == eTarget &&
                gov.GetAssignedCity()->IsCapital()) {
                if (const GameCore::Governor::Instance * pkGovernor =
                        kPlayerGovernorsA.GetAssignedGovernor(gov.GetAssignedCity())) {
                    if (pkGovernor->IsEstablished()) {
                        const int iGovernorDelta =
                            pkGovernor->GetModifiedGrievancePointsCalculated();
                        iReturnValue -= iGovernorDelta;
                        if (szString) {
                            Localization::String szLocString = Localization::Lookup(
                                "LOC_DIPLO_GRIEVANCE_TOOLTIP_GOVERNOR");
                            szLocString << -iGovernorDelta;
                            szLineItems += szLocString.toUTF8();
                        }
                    }
                }
            }
        }
    }
    if (grievanceHolder.Value == eInitiator) {
        const GameCore::Player::Governors & kPlayerGovernorsB =
            GameCore::Player::Governors::Get(eTarget);
        for (const GameCore::Governor::Instance& gov : kPlayerGovernorsB) {
            if (gov.GetAssignedCity() && gov.GetAssignedCity()->GetOwner() == eInitiator &&
                gov.GetAssignedCity()->IsCapital()) {
                if (const GameCore::Governor::Instance * pkGovernor =
                        kPlayerGovernorsB.GetAssignedGovernor(gov.GetAssignedCity())) {
                    if (pkGovernor->IsEstablished()) {
                        const int iGovernorDelta =
                            pkGovernor->GetModifiedGrievancePointsCalculated();
                        iReturnValue -= iGovernorDelta;
                        if (szString) {
                            Localization::String szLocString = Localization::Lookup(
                                "LOC_DIPLO_GRIEVANCE_TOOLTIP_GOVERNOR");
                            szLocString << -iGovernorDelta;
                            szLineItems += szLocString.toUTF8();
                        }
                    }
                }
            }
        }
    }

    // Preserve XP2 integer wrap when reversing the occupation penalty.
    const int iMultiplier = grievanceHolder.Value == eInitiator ? 1 : -1;
    if (kTarget.GetDiplomacy().IsOccupyingOriginalCapital(eInitiator)) {
        const int iDelta = static_cast<int>(static_cast<unsigned>(
            GameCore::Context::Globals::GetParameters()->GRIEVANCES_POSSESS_CAPITAL_PER_TURN()) * iMultiplier);
        iReturnValue = static_cast<int>(static_cast<unsigned>(iReturnValue) + iDelta);
        if (szString) {
            Localization::String szLocString =
                Localization::Lookup("LOC_DIPLO_GRIEVANCE_TOOLTIP_POSSESS_CAPITAL");
            szLocString << iDelta;
            szLineItems += szLocString.toUTF8();
        }
    } else if (kTarget.GetDiplomacy().IsOccupyingOriginalCity(eInitiator)) {
        const int iDelta = static_cast<int>(static_cast<unsigned>(
            GameCore::Context::Globals::GetParameters()->GRIEVANCES_POSSESS_NON_CAPITAL_PER_TURN()) * iMultiplier);
        iReturnValue = static_cast<int>(static_cast<unsigned>(iReturnValue) + iDelta);
        if (szString) {
            Localization::String szLocString =
                Localization::Lookup("LOC_DIPLO_GRIEVANCE_TOOLTIP_POSSESS_NON_CAPITAL");
            szLocString << iDelta;
            szLineItems += szLocString.toUTF8();
        }
    }
    if (kInitiator.GetDiplomacy().IsOccupyingOriginalCapital(eTarget)) {
        const int iDelta = static_cast<int>(-static_cast<unsigned>(
            GameCore::Context::Globals::GetParameters()->GRIEVANCES_POSSESS_CAPITAL_PER_TURN()) * iMultiplier);
        iReturnValue = static_cast<int>(static_cast<unsigned>(iReturnValue) + iDelta);
        if (szString) {
            Localization::String szLocString =
                Localization::Lookup("LOC_DIPLO_GRIEVANCE_TOOLTIP_POSSESS_CAPITAL");
            szLocString << iDelta;
            szLineItems += szLocString.toUTF8();
        }
    } else if (kInitiator.GetDiplomacy().IsOccupyingOriginalCity(eTarget)) {
        const int iDelta = static_cast<int>(-static_cast<unsigned>(
            GameCore::Context::Globals::GetParameters()->GRIEVANCES_POSSESS_NON_CAPITAL_PER_TURN()) * iMultiplier);
        iReturnValue = static_cast<int>(static_cast<unsigned>(iReturnValue) + iDelta);
        if (szString) {
            Localization::String szLocString =
                Localization::Lookup("LOC_DIPLO_GRIEVANCE_TOOLTIP_POSSESS_NON_CAPITAL");
            szLocString << iDelta;
            szLineItems += szLocString.toUTF8();
        }
    }

    if (grievanceHolder.Value != static_cast<GameCore::PlayerTypes>(-1)) {
        const int iModifier = GameCore::Context::Globals::GetPlayer(grievanceHolder.Value)
                                  .GetDiplomacy().GetGrievanceDecayModifier();
        if (iModifier > 0) {
            iReturnValue = static_cast<int>((100u + iModifier) * iReturnValue) / 100;
            if (szString) {
                Localization::String szLocString = Localization::Lookup(
                    "LOC_DIPLO_GRIEVANCE_TOOLTIP_DECAY_MODIFIER");
                szLocString << iModifier;
                szLineItems += szLocString.toUTF8();
            }
        }
    }

    if (szString) {
        ::String::Basic szOutputString;
        if (iReturnValue < 0) {
            szOutputString = Localization::Lookup("LOC_DIPLO_GRIEVANCE_TOOLTIP_LOSING").toUTF8();
        } else if (iReturnValue > 0) {
            szOutputString = Localization::Lookup("LOC_DIPLO_GRIEVANCE_TOOLTIP_GAINING").toUTF8();
        } else {
            szOutputString = Localization::Lookup("LOC_DIPLO_GRIEVANCE_TOOLTIP_UNCHANGED").toUTF8();
        }
        szOutputString += szLineItems;
        *szString = szOutputString;
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2985bb0
void DiplomaticRelations::AddGrievanceLogEntry(GameCore::Game::GrievanceLogItem & item, bool) {
    m_GrievanceLog.edit().push_back(item);
}

// Linux XP2 RVA 0x2985c10
int DiplomaticRelations::GetGrievanceChangePerTurn(GameCore::PlayerTypes target,
                                                   GameCore::PlayerTypes initiator) {
    return ComputeGrievanceChangePerTurn(target, initiator, nullptr);
}

// Linux XP2 RVA 0x2986500
void DiplomaticRelations::GetAllianceTypeLevelEffectText(
    ::String::Basic & sText, GameCore::AllianceTypes eAllianceType,
    int iAllianceLevel, bool bIncludePrevious) const {
    sText = "";
    if (eAllianceType == NO_ALLIANCE)
        return;

    GameCore::Game::Instance *const pkGame = GameCore::Context::Globals::GetGame();
    const GameCore::Definition::Alliance *const pkAllianceInfo =
        GameCore::Definitions::GetAllianceDefinitions().At(eAllianceType);
    if (!pkGame || !pkAllianceInfo)
        return;

    GameEffects::Instance *const pkGameEffects = pkGame->GetGameEffects();
    if (!pkGameEffects)
        return;

    const GameEffects::TextProvider & kTextProvider = pkGameEffects->GetTextProvider();
    const GameEffects::DatabaseUtility & kDatabaseUtility = pkGameEffects->GetDatabaseUtility();
    GameEffects::ModifierDefinitionReferenceList kModifiers;
    char cAllianceLevel[2];
    if (iAllianceLevel > 0 && iAllianceLevel < 10)
        std::snprintf(cAllianceLevel, sizeof(cAllianceLevel), "%d", iAllianceLevel);
    else
        std::snprintf(cAllianceLevel, sizeof(cAllianceLevel), "%d", 0);

    if (bIncludePrevious) {
        kModifiers = kDatabaseUtility.GetModifierDefinitions(
            GameEffects::DatabaseUtility::GetAllianceModifiersSql(),
            pkAllianceInfo->GetAllianceType(), cAllianceLevel);
    } else {
        kModifiers = kDatabaseUtility.GetModifierDefinitions(
            GameEffects::DatabaseUtility::GetAllianceModifiersSingleLevelSql(),
            pkAllianceInfo->GetAllianceType(), cAllianceLevel);
    }

    for (auto & kModifierInfo : kModifiers) {
        ::String::Basic sModifierText(kTextProvider.GetSummary(kModifierInfo->GetId()).toUTF8());
        if (sModifierText.GetLength() > 0) {
            if (sText.GetLength() > 0)
                sText += "[NEWLINE]";
            sText += sModifierText;
        }
    }
}

// Linux XP2 RVA 0x2986760
int DiplomaticRelations::GetLastTurnPlayerWasOfferedDeal(GameCore::PlayerTypes player) const {
    for (GameCore::Player::Instance *const other : GameCore::Player::Manager::Get().GetAliveMajors()) {
        if (player != other->GetID())
            (void)other->GetDiplomacy().GetLastTurnOfferedDeal(player);
    }
    return 0;
}

// Linux XP2 RVA 0x29826a0
void DiplomaticRelations::DoTurn() {
    GameCore::Player::Manager & kPlayerManager = GameCore::Player::Manager::GetInstance();
    for (const GameCore::PlayerTypes & a : kPlayerManager.GetAliveMajorIDs()) {
        for (const GameCore::PlayerTypes & b : kPlayerManager.GetAliveMajorIDs()) {
            if (a >= b || !IsAllied(a, b))
                continue;
            GameCore::Player::Instance & aPlayer =
                GameCore::Player::Manager::GetInstance().GetPlayer(a);
            GameCore::Player::Instance & bPlayer =
                GameCore::Player::Manager::GetInstance().GetPlayer(b);
            const int points = GetAlliancePointsPerTurn(a, b, nullptr);
            const int initialLevelA = aPlayer.GetDiplomacy().GetAllianceLevelWithPlayer(b);
            aPlayer.EditDiplomacy().ChangeAlliancePointsWithPlayer(b, points);
            bPlayer.EditDiplomacy().ChangeAlliancePointsWithPlayer(a, points);
            const int iNewLevelA = aPlayer.GetDiplomacy().GetAllianceLevelWithPlayer(b);
            if (initialLevelA != iNewLevelA) {
                GameCore::Context::Globals::GetGame()->GetSignals().OnAllianceLeveled.Dispatch(
                    aPlayer, bPlayer, iNewLevelA);
                Localization::String szSummary;
                szSummary = Localization::Lookup("LOC_NOTIFICATION_ALLIANCE_LEVELED_SUMMARY");
                szSummary << GameCore::Player::Manager::GetInstance().GetPlayer(a).GetName();
                Localization::String szMessage;
                szMessage = Localization::Lookup("LOC_NOTIFICATION_ALLIANCE_LEVELED_MESSAGE");

                GameCore::Reporting::Notification::Send(
                    b, 0x26f5feec,
                    GameCore::City::CManager::GetLocation(
                        kPlayerManager.GetPlayer(a).GetCities().GetCapitalCity()),
                    szMessage, szSummary);

                szSummary = Localization::Lookup("LOC_NOTIFICATION_ALLIANCE_LEVELED_SUMMARY");
                szSummary << GameCore::Player::Manager::GetInstance().GetPlayer(b).GetName();
                GameCore::Reporting::Notification::Send(
                    a, 0x26f5feec,
                    GameCore::City::CManager::GetLocation(
                        kPlayerManager.GetPlayer(b).GetCities().GetCapitalCity()),
                    szMessage, szSummary);
            }
        }
    }

    const int friendshipsExpireTurn = Context::Globals::GetGame()->GetCurrentGameTurn() -
        Rules::Economic::Get().AdjustForGameSpeed(
            Context::Globals::GetParameters()->DIPLOMACY_DECLARED_FRIENDSHIP_TIME_LIMIT(),
            GameSpeed_ScalingTypes::SCALING_HALF);
    const int allianceExpireTurn = Context::Globals::GetGame()->GetCurrentGameTurn() -
        Rules::Economic::Get().AdjustForGameSpeed(
            Context::Globals::GetParameters()->DIPLOMACY_ALLIANCE_TIME_LIMIT(),
            GameSpeed_ScalingTypes::SCALING_HALF);
    if (friendshipsExpireTurn > 0) {
        for (const GameCore::PlayerTypes & a : kPlayerManager.GetAliveMajorIDs()) {
            for (const GameCore::PlayerTypes & b : kPlayerManager.GetAliveMajorIDs()) {
                if (!IsAllied(a, b) && !IsPermanentlyAllied(a, b) &&
                    HasDeclaredFriendship(a, b) &&
                    GetDeclaredFriendshipTurn(a, b) < friendshipsExpireTurn) {
                    SetHasDeclaredFriendship(a, b, false);
                    Localization::String szSummary;
                    szSummary = Localization::Lookup("LOC_NOTIFICATION_DIPLO_FRIENDSHIP_EXPIRED_SUMMARY");
                    szSummary << GameCore::Player::Manager::GetInstance().GetPlayer(a).GetName();
                    Localization::String szMessage;
                    szMessage = Localization::Lookup("LOC_NOTIFICATION_DIPLO_FRIENDSHIP_EXPIRED_MESSAGE");
                    GameCore::Reporting::Notification::Send(
                        b, 0x8090125a,
                        GameCore::City::CManager::GetLocation(
                            kPlayerManager.GetPlayer(a).GetCities().GetCapitalCity()),
                        szMessage, szSummary);
                    szSummary = Localization::Lookup("LOC_NOTIFICATION_DIPLO_FRIENDSHIP_EXPIRED_SUMMARY");
                    szSummary << GameCore::Player::Manager::GetInstance().GetPlayer(b).GetName();
                    GameCore::Reporting::Notification::Send(
                        a, 0x8090125a,
                        GameCore::City::CManager::GetLocation(
                            kPlayerManager.GetPlayer(b).GetCities().GetCapitalCity()),
                        szMessage, szSummary);
                }

                if (IsAllied(a, b) &&
                    GetDeclaredAllianceTurn(a, b) < allianceExpireTurn) {
                    kPlayerManager.EditValidPlayer(a)->EditDiplomacy().SetHasAllied(
                        b, static_cast<GameCore::AllianceTypes>(-1));
                    if (!IsPermanentlyAllied(a, b))
                        SetHasDeclaredFriendship(a, b, false);
                    Localization::String szSummary;
                    szSummary = Localization::Lookup("LOC_NOTIFICATION_DIPLO_ALLIANCE_EXPIRED_SUMMARY");
                    szSummary << GameCore::Player::Manager::GetInstance().GetPlayer(a).GetName();
                    Localization::String szMessage;
                    szMessage = Localization::Lookup("LOC_NOTIFICATION_DIPLO_ALLIANCE_EXPIRED_MESSAGE");
                    GameCore::Reporting::Notification::Send(
                        b, 0xff0932c7,
                        GameCore::City::CManager::GetLocation(
                            kPlayerManager.GetPlayer(a).GetCities().GetCapitalCity()),
                        szMessage, szSummary);
                    szSummary = Localization::Lookup("LOC_NOTIFICATION_DIPLO_ALLIANCE_EXPIRED_SUMMARY");
                    szSummary << GameCore::Player::Manager::GetInstance().GetPlayer(b).GetName();
                    GameCore::Reporting::Notification::Send(
                        a, 0xff0932c7,
                        GameCore::City::CManager::GetLocation(
                            kPlayerManager.GetPlayer(b).GetCities().GetCapitalCity()),
                        szMessage, szSummary);
                }

                const GameCore::Definition::Alliance * allianceRef =
                    GameCore::Definitions::GetAllianceDefinitions().Find(0xd22c5d65);
                if (!allianceRef || GetAllianceType(a, b) !=
                        static_cast<GameCore::AllianceTypes>(allianceRef->GetCollectionIndex()) || a >= b)
                    continue;
                GameCore::Player::Instance & kFromPlayer = kPlayerManager.GetPlayer(a);
                GameCore::Player::Instance & kToPlayer = kPlayerManager.GetPlayer(b);
                const int numturns = kFromPlayer.GetDiplomacy().GetAllianceResearchTurns();
                if (numturns == 0)
                    continue;
                const int turnssinceenact =
                    GameCore::Game::GetInstance().GetCurrentGameTurn() -
                    GetDeclaredAllianceTurn(a, b);
                if (turnssinceenact <= 0 || turnssinceenact % numturns != 0)
                    continue;
                GameCore::TechTypes eTech = kFromPlayer.GetTechs().FindBestTechtoStealFromPlayer(b);
                if (eTech != static_cast<GameCore::TechTypes>(-1))
                    kFromPlayer.EditTechs().TriggerBoost(eTech, static_cast<GameCore::BoostSource>(5));
                eTech = kToPlayer.GetTechs().FindBestTechtoStealFromPlayer(a);
                if (eTech != static_cast<GameCore::TechTypes>(-1))
                    kToPlayer.EditTechs().TriggerBoost(eTech, static_cast<GameCore::BoostSource>(5));
            }
        }
    }

    for (const GameCore::PlayerTypes & a : kPlayerManager.GetWasEverAliveMajorIDs()) {
        for (const GameCore::PlayerTypes & b : kPlayerManager.GetWasEverAliveMajorIDs()) {
            if (a < b && !IsAtWar(a, b) && HasMet(a, b))
                DecayGrievanceScore(a, b);
        }
    }
}

// Linux XP2 RVA 0x2980f10
const GameCore::Game::DiplomaticRelations & DiplomaticRelations::Get() {
    return *static_cast<const DiplomaticRelations*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2980f30
GameCore::Game::DiplomaticRelations & DiplomaticRelations::Edit() {
    return *static_cast<DiplomaticRelations*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2980f50
void DiplomaticRelations::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x2983bc0
bool DiplomaticRelations::HasMet(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    if (a == b) return true;
    return GetSymmetricDealValue(a, b, m_hasMet.get());
}

// Linux XP2 RVA 0x2983e70
int DiplomaticRelations::GetMetTurn(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    return a == b ? -1 : GetSymmetricDealGameTurn(a, b, m_hasMet.get());
}

// Linux XP2 RVA 0x29838a0
bool DiplomaticRelations::HasDeclaredFriendship(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    if (a == b) return false;
    return GetSymmetricDealValue(a, b, m_hasDeclaredFriendship.get());
}

// Linux XP2 RVA 0x29838c0
int DiplomaticRelations::GetDeclaredFriendshipTurn(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    return a == b ? -1 : GetSymmetricDealGameTurn(a, b, m_hasDeclaredFriendship.get());
}

// Linux XP2 RVA 0x2983b60
int DiplomaticRelations::GetDeclaredAllianceTurn(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    return a == b ? -1 : GetSymmetricDealGameTurn(a, b, m_TypeofAlliance.get());
}

// Linux XP2 RVA 0x2983b80
GameCore::AllianceTypes DiplomaticRelations::GetAllianceType(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    return a == b ? static_cast<GameCore::AllianceTypes>(-1) : GetSymmetricDealValue(a, b, m_TypeofAlliance.get());
}

// Linux XP2 RVA 0x2984670
bool DiplomaticRelations::IsInDefensivePact(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    if (a == b) return false;
    return GetSymmetricDealValue(a, b, m_isInDefensivePact.get());
}

// Linux XP2 RVA 0x2984840
GameCore::TechTypes DiplomaticRelations::GetResearchAgreementTech(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    return a == b ? static_cast<GameCore::TechTypes>(-1) : GetSymmetricDealValue(a, b, m_researchAgreementTech.get());
}

// Linux XP2 RVA 0x2984e60
bool DiplomaticRelations::StartedWarWith(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    if (a == b) return false;
    return GetSymmetricDealValue(a, b, m_warInitiator.get()) == a;
}

// Linux XP2 RVA 0x2980ea0
GameCore::WarTypes DiplomaticRelations::GetWarType(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    return a == b ? static_cast<GameCore::WarTypes>(-1) : GetSymmetricDealValue(a, b, m_atWar.get());
}

// Linux XP2 RVA 0x2984e80
int DiplomaticRelations::GetWarChangedTurn(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    return a == b ? -1 : GetSymmetricDealGameTurn(a, b, m_atWar.get());
}

// Linux XP2 RVA 0x2984ea0
int & DiplomaticRelations::EditWarChangedTurn(GameCore::PlayerTypes a, GameCore::PlayerTypes b) {
    return EditSymmetricDealGameTurn(a, b, m_atWar.edit());
}

// Linux XP2 RVA 0x2984ed0
GameCore::PlayerTypes DiplomaticRelations::GetJointWarTarget(GameCore::PlayerTypes initiator, GameCore::PlayerTypes partner) const {
    return GetSymmetricDealValue(initiator, partner, m_jointWarTarget.get());
}

// Linux XP2 RVA 0x2985010
bool DiplomaticRelations::SharesSuzerain(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    if (a == b) return true;
    return GetSymmetricDealValue(a, b, m_SharesSuzerain.get());
}

// Linux XP2 RVA 0x2985b70
int DiplomaticRelations::GetTensionScore(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    return a == b ? 0 : GetSymmetricDealValue(a, b, m_TensionScore.get());
}

// Linux XP2 RVA 0x2985f80
void DiplomaticRelations::LogPromiseMade(const Player::Instance* player1, const Player::Instance* player2,
                                         PromiseTypes promise) {
    const char* details = "";
    switch (promise) {
        case PromiseTypes::PROMISE_DONT_CONVERT_MY_CITIES: details = "Convert Cities"; break;
        case PromiseTypes::PROMISE_DONT_DIG_UP_MY_ARTIFACTS: details = "Artifacts"; break;
        case PromiseTypes::PROMISE_DONT_SPY_ON_ME: details = "Spy"; break;
        case PromiseTypes::PROMISE_DONT_SETTLE_NEAR_ME: details = "Settle"; break;
        default: break;
    }
    LogDiplomaticEvent(player1->GetID(), player2->GetID(), "Promise Made", details);
}

// Linux XP2 RVA 0x2986070
void DiplomaticRelations::LogPromiseRefused(const Player::Instance* player1, const Player::Instance* player2,
                                         PromiseTypes promise) {
    const char* details = "";
    switch (promise) {
        case PromiseTypes::PROMISE_DONT_CONVERT_MY_CITIES: details = "Convert Cities"; break;
        case PromiseTypes::PROMISE_DONT_DIG_UP_MY_ARTIFACTS: details = "Artifacts"; break;
        case PromiseTypes::PROMISE_DONT_SPY_ON_ME: details = "Spy"; break;
        case PromiseTypes::PROMISE_DONT_SETTLE_NEAR_ME: details = "Settle"; break;
        default: break;
    }
    LogDiplomaticEvent(player1->GetID(), player2->GetID(), "Promise Refused", details);
}

// Linux XP2 RVA 0x29863a0
void DiplomaticRelations::LogTeamWarDeclaration(const Player::Instance* initiator, TeamTypes eTargetTeam,
                                                WarTypes warType, bool start) const {
    auto* log = Context::Globals::GetLogging()->GetLogFile(0xb9fc3e2eu);
    if (!log || !log->IsEnabled()) return;
    const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
    const ::String::Basic war = GetWarTypeString(warType);
    const float mayhem = Context::Globals::GetGame()->GetGlobalAi().GetMayhemTracker().GetMayhem();
    ::String::Basic line("");
    line.Format("%d, %d, Team %d, %s %s, %s, %6.1f", turn, initiator->GetID(), eTargetTeam,
                "Individual Declaring War on Team", start ? "START" : "END", war.c_str(), mayhem);
    log->Message(line.c_str());
}

} // namespace GameCore::Game

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Game {
DiplomaticRelations::~DiplomaticRelations() = default;
}

#ifdef _MSC_VER

namespace GameCore::Game {

::String::Basic DiplomaticRelations::GetGrievanceChangeTooltip(PlayerTypes target, PlayerTypes initiator) {
    ::String::Basic text;
    ComputeGrievanceChangePerTurn(target, initiator, &text);
    return text;
}

} // namespace GameCore::Game
#endif

namespace GameCore::Game {

template const bool DiplomaticRelations::GetSymmetricDealValue(
    PlayerTypes, PlayerTypes,
    const ::Types::Vector<DiplomaticRelationship<bool>, ::Types::LinearAlloc::Default<1, 0> > &) const;
template const GameCore::AllianceTypes DiplomaticRelations::GetSymmetricDealValue(
    PlayerTypes, PlayerTypes,
    const ::Types::Vector<DiplomaticRelationship<GameCore::AllianceTypes>, ::Types::LinearAlloc::Default<1, 0> > &) const;
template const GameCore::TechTypes DiplomaticRelations::GetSymmetricDealValue(
    PlayerTypes, PlayerTypes,
    const ::Types::Vector<DiplomaticRelationship<GameCore::TechTypes>, ::Types::LinearAlloc::Default<1, 0> > &) const;
template const GameCore::WarTypes DiplomaticRelations::GetSymmetricDealValue(
    PlayerTypes, PlayerTypes,
    const ::Types::Vector<DiplomaticRelationship<GameCore::WarTypes>, ::Types::LinearAlloc::Default<1, 0> > &) const;
template const GameCore::PlayerTypes DiplomaticRelations::GetSymmetricDealValue(
    PlayerTypes, PlayerTypes,
    const ::Types::Vector<DiplomaticRelationship<GameCore::PlayerTypes>, ::Types::LinearAlloc::Default<1, 0> > &) const;
template const int DiplomaticRelations::GetSymmetricDealValue(
    PlayerTypes, PlayerTypes,
    const ::Types::Vector<DiplomaticRelationship<int>, ::Types::LinearAlloc::Default<1, 0> > &) const;

template int DiplomaticRelations::GetSymmetricDealGameTurn(
    PlayerTypes, PlayerTypes,
    const ::Types::Vector<DiplomaticRelationship<bool>, ::Types::LinearAlloc::Default<1, 0> > &) const;
template int DiplomaticRelations::GetSymmetricDealGameTurn(
    PlayerTypes, PlayerTypes,
    const ::Types::Vector<DiplomaticRelationship<GameCore::AllianceTypes>, ::Types::LinearAlloc::Default<1, 0> > &) const;
template int DiplomaticRelations::GetSymmetricDealGameTurn(
    PlayerTypes, PlayerTypes,
    const ::Types::Vector<DiplomaticRelationship<GameCore::WarTypes>, ::Types::LinearAlloc::Default<1, 0> > &) const;
template int DiplomaticRelations::GetSymmetricDealGameTurn(
    PlayerTypes, PlayerTypes,
    const ::Types::Vector<DiplomaticRelationship<int>, ::Types::LinearAlloc::Default<1, 0> > &) const;

template int & DiplomaticRelations::EditSymmetricDealGameTurn(
    PlayerTypes, PlayerTypes,
    ::Types::Vector<DiplomaticRelationship<GameCore::WarTypes>, ::Types::LinearAlloc::Default<1, 0> > &);

template DiplomaticRelationship<bool> & DiplomaticRelations::GetSymmetricDeal(
    PlayerTypes, PlayerTypes,
    ::Types::Vector<DiplomaticRelationship<bool>, ::Types::LinearAlloc::Default<1, 0> > &);
template DiplomaticRelationship<GameCore::AllianceTypes> & DiplomaticRelations::GetSymmetricDeal(
    PlayerTypes, PlayerTypes,
    ::Types::Vector<DiplomaticRelationship<GameCore::AllianceTypes>, ::Types::LinearAlloc::Default<1, 0> > &);
template DiplomaticRelationship<GameCore::TechTypes> & DiplomaticRelations::GetSymmetricDeal(
    PlayerTypes, PlayerTypes,
    ::Types::Vector<DiplomaticRelationship<GameCore::TechTypes>, ::Types::LinearAlloc::Default<1, 0> > &);
template DiplomaticRelationship<GameCore::WarTypes> & DiplomaticRelations::GetSymmetricDeal(
    PlayerTypes, PlayerTypes,
    ::Types::Vector<DiplomaticRelationship<GameCore::WarTypes>, ::Types::LinearAlloc::Default<1, 0> > &);
template DiplomaticRelationship<GameCore::PlayerTypes> & DiplomaticRelations::GetSymmetricDeal(
    PlayerTypes, PlayerTypes,
    ::Types::Vector<DiplomaticRelationship<GameCore::PlayerTypes>, ::Types::LinearAlloc::Default<1, 0> > &);
template DiplomaticRelationship<int> & DiplomaticRelations::GetSymmetricDeal(
    PlayerTypes, PlayerTypes,
    ::Types::Vector<DiplomaticRelationship<int>, ::Types::LinearAlloc::Default<1, 0> > &);

// Linux XP2 RVA 0x2985bd0
const GameCore::Game::GrievanceLogItem * DiplomaticRelations::GetGrievanceLogEntryByIndex(int iIndex) const {
    return iIndex < GetNumGrievanceLogEntries() ? &m_GrievanceLog.get()[iIndex] : nullptr;
}

// Linux XP2 RVA 0x2985c00
int DiplomaticRelations::GetNumGrievanceLogEntries() const {
    return static_cast<int>(m_GrievanceLog.get().size());
}

} // namespace GameCore::Game

// Linux XP2 RVA 0x29867e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::GrievanceLogItem & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2982690
void GameCore::Game::DiplomaticRelations::Reset() {
}

namespace GameCore::Game {

// Linux XP2 RVA 0x2985030
int DiplomaticRelations::GetSharesSuzerainTurn(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    return a == b ? -1 : GetSymmetricDealGameTurn(a, b, m_SharesSuzerain.get());
}

// Linux XP2 RVA 0x2985050
void DiplomaticRelations::SetAllianceModifierAmount(GameCore::PlayerTypes a, GameCore::PlayerTypes b,
                                                     GameCore::AllianceTypes alliance, int amount) {
    auto & relationship = GetSymmetricDeal(a, b, m_AmountOfAlliance.edit());
    relationship.Value = alliance;
    relationship.GameTurn = amount;
}

// Linux XP2 RVA 0x29850a0
int DiplomaticRelations::GetAllianceModifierAmount(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    return a == b ? 0 : GetSymmetricDealGameTurn(a, b, m_AmountOfAlliance.get());
}

// Linux XP2 RVA 0x29850c0
GameCore::AllianceTypes DiplomaticRelations::GetAllianceModifierType(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    return a == b ? static_cast<GameCore::AllianceTypes>(-1) : GetSymmetricDealValue(a, b, m_AmountOfAlliance.get());
}

// Linux XP2 RVA 0x2985b90
int DiplomaticRelations::GetLastTensionIncreaseTurn(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    return a == b ? -1 : GetSymmetricDealGameTurn(a, b, m_TensionScore.get());
}

} // namespace GameCore::Game
