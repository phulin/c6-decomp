#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "CivTech/Libs/Types/Types_BitField.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TargetType.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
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
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_RangeAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Area_Container.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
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
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.inl"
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
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/CircumCircleFuncPtr.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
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

// Linux XP2 RVA 0x21a7720
OStream& operator<<(OStream& stream, const GameCore::AI::AiTarget& value) {
    const int version = 3;
    stream << version;
    EnumToStream(stream, value.TargetType);
    stream << value.Location;
    stream << value.TargetId;
    stream << value.TargetRange;
    stream << value.TargetPriority;
    stream << value.RefreshLocation;
    stream << value.RefreshPriority;
    stream << value.IsCurrentlyVisible;
    return stream;
}

// Linux XP2 RVA 0x21a77b0
IStream& operator>>(IStream& stream, GameCore::AI::AiTarget& value) {
    int version;
    stream >> version;
    EnumFromStream(stream, value.TargetType);
    stream >> value.Location;
    stream >> value.TargetId;
    ReadVersioned(stream, value.TargetRange, version, 2, 0);
    stream >> value.TargetPriority;
    ReadVersioned(stream, value.RefreshLocation, version, 2, false);
    ReadVersioned(stream, value.RefreshPriority, version, 2, false);
    ReadVersioned(stream, value.IsCurrentlyVisible, version, 3, true);
    return stream;
}

// Linux XP2 RVA 0x21a7950
OStream& operator<<(OStream& stream, const GameCore::AI::TargetList& value) {
    const int version = 1;
    stream << version;
    stream << value.m_targets;
    return stream;
}

// Linux XP2 RVA 0x21a7990
IStream& operator>>(IStream& stream, GameCore::AI::TargetList& value) {
    int version;
    stream >> version;
    stream >> value.m_targets;
    return stream;
}

template<class Key, class Value>
OStream& operator<<(OStream&, const eastl::map<Key, Value>&);

template<class Key, class Value>
IStream& operator>>(IStream&, eastl::map<Key, Value>&);

template<class T, T Bits>
IStream& operator>>(IStream&, ::Types::StaticBitField<T, Bits>&);

// Linux XP2 RVA 0x21a79c0
OStream& operator<<(OStream& stream, const GameCore::AI::Targets& value) {
    const int version = 4;
    stream << version;
    stream << value.m_player->GetID();
    stream << value.m_desiredTargets;
    stream << value.m_newWarStarted;
    stream << value.m_knowledgeBase;
    stream << value.m_operationStartPoints;
    stream << value.m_releaseTurn;
    stream << value.m_mapAreaVisibility;
    stream << value.m_mapVisibility;
    stream << value.m_targets;
    return stream;
}

// Linux XP2 RVA 0x21a7a80
IStream& operator>>(IStream& stream, GameCore::AI::Targets& value) {
    int version;
    stream >> version;
    int owner;
    stream >> owner;
    value.m_player = &GameCore::Context::Globals::GetPlayer(static_cast<GameCore::PlayerTypes>(owner));
    value.m_prioritizeUnits = value.m_player->IsBarbarian()
        ? &GameCore::AI::Targets::PrioritizeUnitsNearCamps
        : &GameCore::AI::Targets::PrioritizeUnitsNearMyCities;
    if (version <= 2) {
        // SetBit reads the old word even though this field is discarded.
        ::Types::StaticBitField<int, 16> tempField;
        stream >> tempField;
        value.m_desiredTargets.Reset(true);
    } else {
        stream >> value.m_desiredTargets;
    }
    ReadVersioned(stream, value.m_newWarStarted, version, 4, false);
    stream >> value.m_knowledgeBase;
    stream >> value.m_operationStartPoints;
    stream >> value.m_releaseTurn;
    stream >> value.m_mapAreaVisibility;
    stream >> value.m_mapVisibility;
    ReadVersioned(stream, value.m_targets.edit(), version, 2, value.m_targets.edit());
    value.InitializeSignals();
    value.InitArchive();
    value.m_Initialized = true;
    return stream;
}

} // namespace Serialization

// XP2 sees the owner variable accessor when generating IInstance::GetOwner.
template const GameCore::PlayerTypes& FAutoVariable<GameCore::PlayerTypes, GameCore::Unit::IInstance>::get() const;

namespace GameCore::AI {

extern GameCore::AI::AiEvent AI_EVENT_UNIT_CAPTURED;
extern GameCore::AI::AiTargetType TARGET_MY_CITY;
extern GameCore::AI::AiTargetType TARGET_ENEMY_COMBAT_DISTRICT;
extern GameCore::AI::AiTargetType TARGET_ENEMY_PASSIVE_DISTRICT;
extern GameCore::AI::AiTargetType TARGET_NEUTRAL_CITY;
extern GameCore::AI::AiTargetType TARGET_BARBARIAN_CAMP;
extern GameCore::AI::AiTargetType TARGET_NEUTRAL_CIVILIAN;
extern GameCore::AI::AiTargetType TARGET_RELIGIOUS_UNIT;
extern GameCore::AI::AiTargetType TARGET_TRADER;
extern GameCore::AI::AiTargetType TARGET_CIVILIAN;
extern GameCore::AI::AiTargetType TARGET_LOW_PRIORITY_UNIT;
extern GameCore::AI::AiTargetType TARGET_HIGH_PRIORITY_UNIT;
extern GameCore::AI::AiTargetType TARGET_MEDIUM_PRIORITY_UNIT;
extern GameCore::AI::AiTargetType TARGET_ENEMY_IMPROVEMENT;
extern GameCore::AI::AiTargetType TARGET_GOODY_HUT;
extern GameCore::AI::AiTargetType TARGET_ALLY_SUPPORT;
extern GameCore::AI::AiTargetType TARGET_AIR_UNIT;

// Linux XP2 RVA 0x21a8e60
bool Targets::Initialize(GameCore::Player::Instance * player) {
    if (m_Initialized) return true;
    m_player = player;
    m_newWarStarted = false;
    m_targets.edit().reserve(ESTIMATE_NUMBER_TARGETS);
    InitArchive();
    m_prioritizeUnits = player->IsBarbarian()
        ? &Targets::PrioritizeUnitsNearCamps
        : &Targets::PrioritizeUnitsNearMyCities;
    m_desiredTargets.Reset(true);
    m_releaseTurn = 0;
    if (m_player->IsBarbarian() && GameCore::Context::Globals::GetGame())
        m_releaseTurn = 1;
    m_knowledgeBase.edit().Initialize(player);
    InitializeSignals();
    m_Initialized = true;
    return true;
}

// Linux XP2 RVA 0x21ab6f0
GameCore::AI::CivKnowledge & Targets::EditKnowledgeBase() {
    return m_knowledgeBase.edit();
}

// Linux XP2 RVA 0x21ab700
float Targets::GetRegionPercentRevealed(GameCore::IDType regionId) const {
    const auto it = m_mapVisibility.find(regionId);
    if (it != m_mapVisibility.end())
        return static_cast<float>(it->second.CellsRevealed) / static_cast<float>(it->second.NumCells);
    return 0.0f;
}

// Linux XP2 RVA 0x21ab790
float Targets::GetAreaPercentRevealed(GameCore::IDType areaId) const {
    const auto it = m_mapAreaVisibility.find(areaId);
    if (it != m_mapAreaVisibility.end())
        return static_cast<float>(it->second.CellsRevealed) / static_cast<float>(it->second.NumCells);
    return 0.0f;
}

// Linux XP2 RVA 0x21ab820
int Targets::NumNotVisibleTiles() const {
    unsigned count = 0;
    for (const auto& entry : m_mapAreaVisibility)
        count += entry.second.NumCells - entry.second.CellsVisible;
    return int(count);
}

// Linux XP2 RVA 0x21ab8b0
int Targets::NumUnrevealedTiles() const {
    unsigned count = 0;
    for (const auto& entry : m_mapAreaVisibility)
        count += entry.second.NumCells - entry.second.CellsRevealed;
    return int(count);
}

// Linux XP2 RVA 0x21a8720
Targets::Targets()
    : m_syncArchive(*this, AutoVariableString("AI::Targets"), AutoVariable::GetSyncManager()),
      m_Initialized(false),
      m_player(nullptr),
      m_prioritizeUnits(nullptr),
      m_releaseTurn(AutoVariableString("m_releaseTurn"), m_syncArchive, 0, false),
      m_newWarStarted(AutoVariableString("m_newWarStarted"), m_syncArchive, false, false),
      m_priority(AutoVariableString("m_priority"), m_syncArchive, Control::ControlPriority(4), false),
      m_mapVisibility(eastl::allocator("EASTL map")),
      m_mapAreaVisibility(eastl::allocator("EASTL map")),
      m_targets(AutoVariableString("m_targets"), m_syncArchive),
      m_knowledgeBase(AutoVariableString("m_knowledgeBase"), m_syncArchive),
      m_operationStartPoints(AutoVariableString("m_operationStartPoints"), m_syncArchive) {}

// Linux XP2 RVA 0x21aaf20
bool Targets::DoTurn(Control::ControlPriority) {
    if (m_newWarStarted.get()) {
        CollectTargets();
        m_player->GetMilitaryAI().WarUpdateOps();
        m_player->EditUnitPlanning().OnWarDeclared();
        m_newWarStarted = false;
    }
    return true;
}

// Linux XP2 RVA 0x21ab510
void Targets::UnitCreated(GameCore::Unit::Instance * unit, GameCore::IDType) {
    m_knowledgeBase.edit().UpdateUnit(unit->GetOwner(), unit->GetType(), unit->GetLocation(),
        unit->GetDamage(), unit->GetMilitaryFormation(), unit->GetID());
}

// Linux XP2 RVA 0x21ab5a0
void Targets::WarStarted(GameCore::Player::Instance * a, GameCore::Player::Instance * b,
                         GameCore::WarTypes war, bool) {
    GameCore::Player::Instance * opponent;
    if (a == m_player) {
        opponent = b;
    } else if (m_player == b) {
        opponent = a;
    } else {
        return;
    }
    const GameCore::PlayerTypes opponentId = opponent->GetID();
    if (opponentId == GameCore::PlayerTypes(-1)) return;
    m_knowledgeBase.edit().StartWar(opponentId, war, FixedPoint(0));
    m_newWarStarted = true;
}

// Linux XP2 RVA 0x21aaf90
void Targets::CityDestroyed(GameCore::City::Instance * city) {
    const GameCore::Map::Player::Visibility::Instance & visibility =
        GameCore::Context::Globals::GetPlayerVisibility(m_player->GetID());
    for (const GameCore::IDType & districtId : city->GetDistricts()) {
        GameCore::District::Instance * const district = city->GetDistricts().Find(districtId);
        if (district && visibility.IsRevealed(district->GetLocation())) {
            m_knowledgeBase.edit().DestroyCity(city->GetComponentID());
            return;
        }
    }
}

// Linux XP2 RVA 0x21ab060
void Targets::UnitCaptured(GameCore::AI::AiEvent aiEvent, GameCore::AI::GameModifierAnalysis * trigger) {
    if (!trigger) return;
    if (aiEvent != AI_EVENT_UNIT_CAPTURED) return;
    if (trigger->UnitList.size() <= 0) return;

    unsigned int capturedUnitId = trigger->UnitList.at(0);
    GameCore::Unit::Instance * const capturedUnit = m_player->GetUnits().Find(capturedUnitId);
    if (!capturedUnit) return;

    FixedPoint unitValue(0);
    const GameCore::Player::Cities & cities = m_player->GetCities();
    for (const GameCore::City::Instance & city : cities) {
        FixedPoint cityValue = city.GetCityBuildAI().PresentValueOf(capturedUnit->GetType());
        unitValue = cityValue < unitValue ? unitValue : cityValue;
    }
}

// Linux XP2 RVA 0x21a7c00
void Targets::PrioritizeUnitsNearCamps() {
    const int TURNS_TO_CAMP = GameCore::Context::Globals::GetParameters()->BARBARIAN_DEFENSE_ALL_UNITS();
    int DISTANCE_TO_CAMP = GameCore::Context::Globals::GetParameters()->BARBARIAN_DEFENSE_RANGED_UNITS();
    const GameCore::Map::Instance & map = GameCore::Context::Globals::GetGame()->GetMap();

    for (const_iterator campIt = begin(); campIt != end(); ++campIt) {
        if (campIt->TargetType != TARGET_BARBARIAN_CAMP) continue;
        for (GameCore::AI::AiTarget & target : m_targets.edit()) {
            if (target.TargetType != TARGET_LOW_PRIORITY_UNIT &&
                target.TargetType != TARGET_MEDIUM_PRIORITY_UNIT) continue;
            const GameCore::Unit::Instance * enemyUnit =
                GameCore::Unit::CManager::GetUnit(target.TargetId);
            const int plotDistance = map.GetPlotDistance(enemyUnit->GetLocation(), campIt->Location);
            if (plotDistance <= TURNS_TO_CAMP) {
                target.TargetType = TARGET_HIGH_PRIORITY_UNIT;
            } else if (enemyUnit->GetRangedCombat() > 0 || enemyUnit->GetBombardCombat() > 0) {
                if (plotDistance <= enemyUnit->GetRange() + DISTANCE_TO_CAMP)
                    target.TargetType = TARGET_HIGH_PRIORITY_UNIT;
            }
        }
    }
}

// Linux XP2 RVA 0x21a7d80
void Targets::PrioritizeUnitsNearMyCities() {
    const int TURNS_TO_CITY = 2;
    const GameCore::Map::Instance & map = GameCore::Context::Globals::GetGame()->GetMap();

    for (const_iterator cityIt = begin(); cityIt != end(); ++cityIt) {
        if (cityIt->TargetType != TARGET_MY_CITY && cityIt->TargetType != TARGET_ALLY_SUPPORT) continue;
        for (GameCore::AI::AiTarget & target : m_targets.edit()) {
            if (target.TargetType != TARGET_LOW_PRIORITY_UNIT &&
                target.TargetType != TARGET_MEDIUM_PRIORITY_UNIT) continue;
            const GameCore::Unit::Instance * enemyUnit =
                GameCore::Unit::CManager::GetUnit(target.TargetId);
            const int plotDistance = map.GetPlotDistance(enemyUnit->GetLocation(), cityIt->Location);
            if (enemyUnit->GetRangedCombat() > 0 || enemyUnit->GetBombardCombat() > 0) {
                if (plotDistance > enemyUnit->GetRange()) continue;

            } else {
                if (plotDistance > TURNS_TO_CITY * enemyUnit->GetMaxMoves()) continue;
                if (plotDistance < TURNS_TO_CITY * enemyUnit->GetMaxMoves()) {

                }
            }
            target.TargetType = cityIt->TargetType == TARGET_MY_CITY
                ? TARGET_HIGH_PRIORITY_UNIT : TARGET_MEDIUM_PRIORITY_UNIT;
        }
    }
}

// Linux XP2 RVA 0x21a8f90
void Targets::Uninitialize() {
    if (!m_Initialized) return;
    m_Initialized = false;
    m_syncArchive.SetID(UINT32_MAX);
    m_operationStartPoints.edit().clear();
    m_targets.edit().clear();
    m_knowledgeBase.edit().Uninitialize();
    m_newWarStarted = false;
    if (!m_player) return;

    m_player->GetSignals().OnTurnActivate.Unsubscribe(m_turnActivatedSignal);
    m_player->GetSignals().OnDoTurnDeactivate.Unsubscribe(m_turnDeactivatedSignal);
    m_player->GetSignals().OnAiUnitEvent.Unsubscribe(m_unitCapturedSignal);
    m_player->GetSignals().OnUnitCreatedInCity.Unsubscribe(m_unitCreatedSignal);
    m_player->GetSignals().OnUnitDamagedBy.Unsubscribe(m_unitDamagedBySignal);

    GameCore::Game::Signals & gameSignals = GameCore::Context::Globals::GetGame()->GetSignals();
    gameSignals.OnPlotRevealed.Unsubscribe(m_plotVisibilitySignal);
    gameSignals.OnCityDestroyed.Unsubscribe(m_cityDestroyedSignal);
    gameSignals.OnCombatOccurred.Unsubscribe(m_unitKilledSignal);
    gameSignals.OnPlayerDestroyed.Unsubscribe(m_playerDestroyedSignal);
    gameSignals.OnPlayersMet.Unsubscribe(m_playerMetSignal);
    gameSignals.OnWarDeclared.Unsubscribe(m_warStartedSignal);
    gameSignals.OnPlayerIntroduced.Unsubscribe(m_playerIntroducedSignal);
}

// Linux XP2 RVA 0x21ab1a0
void Targets::UnitKilled(const GameCore::Combat::Results & results) {
    const GameCore::Unit::Instance * attackingUnit =
        results.GetUnit(GameCore::Combat::MEMBER_ATTACKER);
    const GameCore::Unit::Instance * defendingUnit =
        results.GetUnit(GameCore::Combat::MEMBER_DEFENDER);
    const GameCore::Unit::Instance * interceptorUnit =
        results.GetUnit(GameCore::Combat::MEMBER_INTERCEPTOR);
    const GameCore::District::Instance * attackingDistrict =
        results.GetDistrict(GameCore::Combat::MEMBER_ATTACKER);
    const GameCore::District::Instance * defendingDistrict =
        results.GetDistrict(GameCore::Combat::MEMBER_DEFENDER);

    const GameCore::PlayerTypes attacker = attackingUnit ? attackingUnit->GetOwner()
        : attackingDistrict ? attackingDistrict->GetOwner() : GameCore::PlayerTypes(-1);
    const GameCore::PlayerTypes defender = defendingUnit ? defendingUnit->GetOwner()
        : defendingDistrict ? results.GetCombatMember(GameCore::Combat::MEMBER_DEFENDER)->GetPlayer()
            : GameCore::PlayerTypes(-1);

    if ((attacker != m_player->GetID() && defender != m_player->GetID()) ||
        attacker == GameCore::PlayerTypes(-1) || defender == GameCore::PlayerTypes(-1)) return;

    if (attackingUnit && attackingUnit->IsDead()) {
        const GameCore::PlayerTypes unitOwner = attackingUnit->GetOwner();
        const GameCore::PlayerTypes playerId = m_player->GetID();
        GameCore::AI::CivKnowledge & knowledge = m_knowledgeBase.edit();
        if (unitOwner == playerId) {
            GameCore::AI::WarKnowledge & warKnowledge = knowledge.EditWarKnowledge(defender);
            warKnowledge.EnemyKilledMyUnit(attackingUnit);
        } else {
            GameCore::AI::WarKnowledge & warKnowledge = knowledge.EditWarKnowledge(attacker);
            warKnowledge.KilledEnemyUnit(attackingUnit);
        }
        return;
    }

    if (defendingUnit && defendingUnit->IsDead()) {
        const GameCore::PlayerTypes unitOwner = defendingUnit->GetOwner();
        const GameCore::PlayerTypes playerId = m_player->GetID();
        GameCore::AI::CivKnowledge & knowledge = m_knowledgeBase.edit();
        if (unitOwner == playerId) {
            GameCore::AI::WarKnowledge & warKnowledge = knowledge.EditWarKnowledge(attacker);
            warKnowledge.EnemyKilledMyUnit(defendingUnit);
        } else {
            GameCore::AI::WarKnowledge & warKnowledge = knowledge.EditWarKnowledge(defender);
            warKnowledge.KilledEnemyUnit(defendingUnit);
        }
        return;
    }

    if (!defendingDistrict) return;
    GameCore::Player::CityID cityID(defender, defendingDistrict->GetCityID());
    const GameCore::AI::CityKnowledge * const & cityKnowledge =
        m_knowledgeBase.get().GetKnownCity(cityID);
    if (!cityKnowledge) return;
    const GameCore::PlayerTypes districtOwner = defendingDistrict->GetOwner();
    const GameCore::PlayerTypes playerId = m_player->GetID();
    if (districtOwner == playerId) {
        if (!defendingDistrict->GetDamage(GameCore::DefenseTypes::DISTRICT_DEFENSE_GARRISON) <
            defendingDistrict->GetMaxDamage(GameCore::DefenseTypes::DISTRICT_DEFENSE_GARRISON)) {
            m_knowledgeBase.edit().EditWarKnowledge(attacker).LoseCity(cityID, *cityKnowledge, true);
        } else {
            m_knowledgeBase.edit().EditWarKnowledge(attacker).CityAttacked(cityID, *cityKnowledge, true);
        }
    } else {
        GameCore::AI::WarKnowledge & warKnowledge = m_knowledgeBase.edit().EditWarKnowledge(defender);
        if (defendingDistrict->GetDamage(GameCore::DefenseTypes::DISTRICT_DEFENSE_GARRISON) >=
            defendingDistrict->GetMaxDamage(GameCore::DefenseTypes::DISTRICT_DEFENSE_GARRISON)) {
            warKnowledge.LoseCity(cityID, *cityKnowledge, false);
        } else {
            warKnowledge.CityAttacked(cityID, *cityKnowledge, false);
        }
    }
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x21aa8a0
const GameCore::AI::CivKnowledge & GameCore::AI::Targets::GetKnowledgeBase() const { return m_knowledgeBase.get(); }

namespace GameCore::AI {

// Linux XP2 RVA 0x21a8570
void Targets::InitArchive() {
    m_syncArchive.SetID(m_player->IsParticipant()
        ? Player::ComponentID{m_player->GetID(), 0, Player::ComponentID::AI_TARGETS}.GetBits()
        : UINT32_MAX);
    m_knowledgeBase.edit().InitLogging();
}

// Linux XP2 RVA 0x21a7f20
void Targets::InitializeSignals() {
    m_turnActivatedSignal = m_player->GetSignals().OnTurnActivate.Subscribe(
        GameCore::Message::Slot(this, &Targets::DoTurnActivate));
    m_turnDeactivatedSignal = m_player->GetSignals().OnDoTurnDeactivate.Subscribe(
        GameCore::Message::Slot(this, &Targets::UpdateKnowledgeBase));
    m_plotVisibilitySignal = GameCore::Context::Globals::GetGame()->GetSignals().OnPlotRevealed.Subscribe(
        GameCore::Message::Slot(this, &Targets::RevealedPlot));
    m_unitKilledSignal = GameCore::Context::Globals::GetGame()->GetSignals().OnCombatOccurred.Subscribe(
        GameCore::Message::Slot(this, &Targets::UnitKilled));
    m_warStartedSignal = GameCore::Context::Globals::GetGame()->GetSignals().OnWarDeclared.Subscribe(
        GameCore::Message::Slot(this, &Targets::WarStarted));
    m_playerIntroducedSignal = GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerIntroduced.Subscribe(
        GameCore::Message::Slot(this, &Targets::PlayerIntroduced));
    m_cityDestroyedSignal = GameCore::Context::Globals::GetGame()->GetSignals().OnCityDestroyed.Subscribe(
        GameCore::Message::Slot(this, &Targets::CityDestroyed));
    m_playerDestroyedSignal = GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerDestroyed.Subscribe(
        // Linux XP2 RVA 0x21aba70
        [this](GameCore::Player::Instance * player) {
            m_knowledgeBase.edit().RemovePlayer(player->GetID());
        });
    m_playerMetSignal = GameCore::Context::Globals::GetGame()->GetSignals().OnPlayersMet.Subscribe(
        // Linux XP2 RVA 0x21abb80
        [this](GameCore::Player::Instance * player1, GameCore::Player::Instance * player2) {
            if (m_player == player1)
                m_knowledgeBase.edit().InitializePlayer(player2->GetID());
            else if (m_player == player2)
                m_knowledgeBase.edit().InitializePlayer(player1->GetID());
        });
    m_unitCapturedSignal = m_player->GetSignals().OnAiUnitEvent.Subscribe(
        GameCore::Message::Slot(this, &Targets::UnitCaptured));
    m_unitCreatedSignal = m_player->GetSignals().OnUnitCreatedInCity.Subscribe(
        GameCore::Message::Slot(this, &Targets::UnitCreated));
    m_unitDamagedBySignal = m_player->GetSignals().OnUnitDamagedBy.Subscribe(
        // Linux XP2 RVA 0x21abcc0
        [this](const GameCore::Unit::Instance * unit) {
            m_knowledgeBase.edit().UpdateUnit(unit->GetOwner(), unit->GetType(), unit->GetLocation(),
                unit->GetDamage(), unit->GetMilitaryFormation(), unit->GetID());
        });
}

// Linux XP2 RVA 0x21aaeb0
void Targets::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    if (!firstActivation || m_priority != priority) return;
    m_knowledgeBase.edit().IncrementTurn();
    UpdateKnowledgeBase(priority);
    m_newWarStarted = false;
    CollectTargets();
}

// Linux XP2 RVA 0x21a9160
void Targets::CollectTargets() {
    m_targets.edit().clear();
    std::MSVC2012::unordered_set<unsigned int, std::MSVC2012::hash<unsigned int>,
        std::equal_to<unsigned int>, std::allocator<unsigned int>> knownRegions;
    const GameCore::Map::Instance & map = GameCore::Map::GetInstance();
    const GameCore::Map::UnitContainer & mapUnits = map.GetUnits();
    const GameCore::Map::Player::Visibility::Instance & visibility =
        GameCore::Context::Globals::GetPlayerVisibility(m_player->GetID());
    const int numPlots = map.GetPlotCount();
    const bool released = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn() >= m_releaseTurn.get();

    if (m_mapVisibility.size() == 0) {
        // XP2 uses the const-reference map overload for both temporary IDs.
        for (const auto & region : map.GetRegions()) {
            m_mapVisibility[static_cast<const GameCore::IDType &>(region.GetID())] =
                GameCore::AI::ExplorationInfo(region.GetPlotCount());
        }
        int iterIndex = 0;
        const GameCore::Map::Area::Instance * area = map.GetAreas().First(&iterIndex, false);
        while (area) {
            m_mapAreaVisibility[static_cast<const GameCore::IDType &>(area->GetID())] =
                GameCore::AI::ExplorationInfo(area->GetPlotCount());
            area = map.GetAreas().Next(&iterIndex, false);
        }
    } else {
        for (auto & entry : m_mapVisibility) {
            entry.second.CellsRevealed = 0;
            entry.second.CellsVisible = 0;
        }
        for (auto & entry : m_mapAreaVisibility) {
            entry.second.CellsRevealed = 0;
            entry.second.CellsVisible = 0;
        }
    }

    const GameCore::ImprovementTypes barbarianCamp = map.GetImprovementBuilder().GetBarbarianCampImprovement();
    const GameCore::Map::Plot::Instance * plot;
    GameCore::AI::AiTarget newTarget;
    {
        const GameCore::PlayerTypes playerId = m_player->GetID();
        const GameCore::Player::Diplomacy & playerDiplomacy = m_player->GetDiplomacy();
        const GameCore::Map::SparseComponentIDGrid * const pMapPrimaryUnitLayer = mapUnits.FindLayer(0);
        const GameCore::Map::SparseComponentIDGrid * const pMapReligiousUnitLayer = mapUnits.FindLayer(3);
        const GameCore::Map::SparseComponentIDGrid * const pMapTradeUnitLayer = mapUnits.FindLayer(1);

        for (int i = 0; i < numPlots; ++i) {
            if (visibility.IsVisible(i)) {
                plot = map.GetPlotUnchecked(i);
                const auto * const region = plot->GetRegion();
                if (region) {
                    const GameCore::IDType regionId = region->GetID();
                    GameCore::AI::ExplorationInfo & regionVisibility = m_mapVisibility[regionId];
                    ++regionVisibility.CellsRevealed;
                    ++regionVisibility.CellsVisible;
                    knownRegions.insert(regionId);
                }
                const auto * const area = plot->GetArea();
                if (area) {
                    const GameCore::IDType areaId = area->GetID();
                    GameCore::AI::ExplorationInfo & areaVisibility = m_mapAreaVisibility[areaId];
                    ++areaVisibility.CellsRevealed;
                    ++areaVisibility.CellsVisible;
                }
                if (!released && plot->IsOwned() && plot->GetOwner() != playerId) continue;
                const GameCore::PlotCoord plotLocation = plot->GetLocation();
                newTarget.Location = plotLocation;
                const GameCore::PlayerTypes plotOwner = plot->GetOwner();
                bool checkForUnits = true;
                if (plot->GetCityAttributes().GetDistrictType() != GameCore::DistrictTypes::NO_DISTRICT) {
                    const GameCore::PlayerTypes districtOwner =
                        plot->GetCityAttributes().GetDistrict().GetOwner();
                    newTarget.TargetId = plot->GetCityAttributes().GetDistrict();
                    newTarget.TargetPriority = m_player->GetInfluenceMap().GetInfluence(i);
                    newTarget.RefreshLocation = false;
                    newTarget.RefreshPriority = true;
                    const GameCore::District::Instance * district = GameCore::City::CManager::GetDistrict(
                        plot->GetCityAttributes().GetDistrict());
                    const bool isCombatDistrict = district->IsDefensible();
                    const bool isSpecialtyDistrict = GameCore::Rules::Economic::Get().IsSpecialtyDistrict(district->GetType());
                    if (districtOwner == playerId) {
                        if (m_desiredTargets[int(TARGET_MY_CITY)]) {
                            newTarget.TargetType = TARGET_MY_CITY;
                            m_targets.edit().push_back(newTarget);
                        }
                    } else if (m_player->IsAtWarWith(districtOwner)) {
                        if (isCombatDistrict && m_desiredTargets[int(TARGET_ENEMY_COMBAT_DISTRICT)]) {
                            newTarget.TargetType = TARGET_ENEMY_COMBAT_DISTRICT;
                            newTarget.TargetRange = district->GetAttackRange();
                            m_targets.edit().push_back(newTarget);
                        }
                        if (isSpecialtyDistrict && m_desiredTargets[int(TARGET_ENEMY_PASSIVE_DISTRICT)] &&
                            district->IsComplete() && !district->IsPillaged())
                        {
                            newTarget.TargetType = TARGET_ENEMY_PASSIVE_DISTRICT;
                            m_targets.edit().push_back(newTarget);
                        }
                    } else if (playerDiplomacy.HasAllied(districtOwner) && m_desiredTargets[int(TARGET_ALLY_SUPPORT)]) {
                        newTarget.TargetType = TARGET_ALLY_SUPPORT;
                        m_targets.edit().push_back(newTarget);
                    } else if (m_desiredTargets[int(TARGET_NEUTRAL_CITY)]) {
                        newTarget.TargetType = TARGET_NEUTRAL_CITY;
                        m_targets.edit().push_back(newTarget);
                    }
                    checkForUnits = !isCombatDistrict;
                }
                if (!checkForUnits) continue;

                GameCore::Unit::Instance * defender = GameCore::Combat::Manager::GetBestDefender(
                    plotLocation, GameCore::PlayerTypes::NO_PLAYER, playerId, nullptr, 1);
                if (defender && !defender->IsDead() && !defender->IsDelayedDeath() &&
                    (!defender->HasHiddenVisibility() || m_player->GetVisibility().IsVisible(defender))) {
                    if (defender->GetDomain() == DomainTypes::DOMAIN_AIR) {
                        if (m_desiredTargets[int(TARGET_AIR_UNIT)]) {
                            newTarget.TargetType = TARGET_AIR_UNIT;
                            newTarget.TargetId = defender->GetComponentID();
                            newTarget.TargetPriority = defender->GetDamage();
                            newTarget.TargetRange = defender->GetRange();
                            newTarget.RefreshLocation = true;
                            newTarget.RefreshPriority = true;
                            m_targets.edit().push_back(newTarget);
                        }
                    } else if (m_desiredTargets[int(TARGET_LOW_PRIORITY_UNIT)]) {
                        newTarget.TargetType = TARGET_LOW_PRIORITY_UNIT;
                        newTarget.TargetId = defender->GetComponentID();
                        newTarget.TargetPriority = defender->GetDamage();
                        newTarget.TargetRange = defender->GetRange();
                        newTarget.RefreshLocation = true;
                        newTarget.RefreshPriority = true;
                        m_targets.edit().push_back(newTarget);
                    }
                    continue;
                }
                if (barbarianCamp != GameCore::ImprovementTypes::NO_IMPROVEMENT &&
                    plot->GetImprovementType() == barbarianCamp) {
                    if (m_desiredTargets[int(TARGET_BARBARIAN_CAMP)]) {
                        newTarget.TargetType = TARGET_BARBARIAN_CAMP;
                        newTarget.TargetId = GameCore::Player::ComponentID();
                        newTarget.TargetPriority = 0;
                        newTarget.RefreshLocation = false;
                        newTarget.RefreshPriority = false;
                        m_targets.edit().push_back(newTarget);
                    }
                    continue;
                }
                if (plot->IsGoodyHut()) {
                    if (m_desiredTargets[int(TARGET_GOODY_HUT)]) {
                        newTarget.TargetType = TARGET_GOODY_HUT;
                        newTarget.TargetId = GameCore::Player::ComponentID();
                        newTarget.TargetPriority = 0;
                        newTarget.RefreshLocation = false;
                        newTarget.RefreshPriority = false;
                        m_targets.edit().push_back(newTarget);
                    }
                    continue;
                }

                const GameCore::Map::ComponentIDFixedVector & plotTraderUnitLayer =
                    mapUnits.GetUnits(plotLocation, pMapTradeUnitLayer);
                if (plotTraderUnitLayer.size() != 0) {
                    if (m_desiredTargets[int(TARGET_CIVILIAN)]) {
                        for (const GameCore::Player::ComponentID & possibleTraderId : plotTraderUnitLayer) {
                            const auto * possibleTrader = GameCore::Unit::CManager::GetUnit(possibleTraderId);
                            if (!possibleTrader || possibleTrader->GetOwner() == playerId ||
                                possibleTrader->GetFormationClass() != FormationClassTypes::FORMATION_CLASS_CIVILIAN ||
                                !possibleTrader->GetTrade().IsOnActiveRoute() ||
                                !playerDiplomacy.IsAtWarWith(possibleTrader->GetOwner()) ||
                                possibleTrader->GetTrade().IsImmuneToPlunder(
                                    plot->IsWater() ? DomainTypes::DOMAIN_SEA : DomainTypes::DOMAIN_LAND))
                                continue;
                            newTarget.TargetType = TARGET_TRADER;
                            newTarget.TargetId = possibleTrader->GetComponentID();
                            newTarget.TargetPriority = possibleTrader->GetDamage();
                            newTarget.RefreshLocation = true;
                            newTarget.RefreshPriority = false;
                            m_targets.edit().push_back(newTarget);
                        }
                    }
                    continue;
                }

                const GameCore::Map::ComponentIDFixedVector & aPlotPrimaryUnitsLayer =
                    mapUnits.GetUnits(plotLocation, pMapPrimaryUnitLayer);
                if (aPlotPrimaryUnitsLayer.size() == 1 && aPlotPrimaryUnitsLayer[0].GetOwner() != playerId) {
                    if (m_desiredTargets[int(TARGET_CIVILIAN)]) {
                        for (const GameCore::Player::ComponentID & possibleCivilianId : aPlotPrimaryUnitsLayer) {
                            const auto * possibleCivilian = GameCore::Unit::CManager::GetUnit(possibleCivilianId);
                            if (possibleCivilian && !possibleCivilian->IsDelayedDeath() &&
                                possibleCivilian->GetOwner() != playerId && !possibleCivilian->GetDefinition()->IsSpy() &&
                                (!possibleCivilian->HasHiddenVisibility() || m_player->GetVisibility().IsVisible(possibleCivilian))) {
                                if (possibleCivilian->GetFormationClass() == FormationClassTypes::FORMATION_CLASS_CIVILIAN) {
                                    if (playerDiplomacy.IsAtWarWith(possibleCivilian->GetOwner()))
                                        newTarget.TargetType = TARGET_CIVILIAN;
                                    else
                                        newTarget.TargetType = TARGET_NEUTRAL_CIVILIAN;
                                    newTarget.TargetId = possibleCivilian->GetComponentID();
                                    newTarget.TargetPriority = possibleCivilian->GetDamage();
                                    newTarget.RefreshLocation = true;
                                    newTarget.RefreshPriority = false;
                                    m_targets.edit().push_back(newTarget);
                                } else if (possibleCivilian->GetFormationClass() == FormationClassTypes::FORMATION_CLASS_SUPPORT &&
                                           playerDiplomacy.IsAtWarWith(possibleCivilian->GetOwner())) {
                                    newTarget.TargetType = TARGET_LOW_PRIORITY_UNIT;
                                    newTarget.TargetId = possibleCivilian->GetComponentID();
                                    newTarget.TargetPriority = possibleCivilian->GetDamage();
                                    newTarget.RefreshLocation = true;
                                    newTarget.RefreshPriority = true;
                                    m_targets.edit().push_back(newTarget);
                                }
                            }
                        }
                    }
                    continue;
                }

                const GameCore::Map::ComponentIDFixedVector & aPlotReligiousUnitLayer =
                    mapUnits.GetUnits(plotLocation, pMapReligiousUnitLayer);
                if (aPlotReligiousUnitLayer.size() == 1 && aPlotReligiousUnitLayer[0].GetOwner() != playerId) {
                    const GameCore::ReligionTypes myReligion = m_player->GetReligion().GetReligionTypeCreated();
                    if (m_desiredTargets[int(TARGET_CIVILIAN)]) {
                        for (const GameCore::Player::ComponentID & possibleCivilianId : aPlotReligiousUnitLayer) {
                            const auto * possibleCivilian = GameCore::Unit::CManager::GetUnit(possibleCivilianId);
                            if (possibleCivilian && possibleCivilian->GetOwner() != playerId &&
                                possibleCivilian->GetReligion().GetReligionType() != myReligion)
                            {
                                newTarget.TargetType = TARGET_RELIGIOUS_UNIT;
                                newTarget.TargetId = possibleCivilian->GetComponentID();
                                newTarget.TargetPriority = possibleCivilian->GetDamage();
                                newTarget.RefreshLocation = true;
                                newTarget.RefreshPriority = false;
                                m_targets.edit().push_back(newTarget);
                            }
                        }
                    }
                    continue;
                }
                if (plot->GetImprovementType() != GameCore::ImprovementTypes::NO_IMPROVEMENT &&
                    !plot->IsImprovementPillaged() && plotOwner != GameCore::PlayerTypes::NO_PLAYER &&
                    playerDiplomacy.IsAtWarWith(plotOwner) &&
                    m_desiredTargets[int(TARGET_ENEMY_IMPROVEMENT)]) {
                    newTarget.TargetType = TARGET_ENEMY_IMPROVEMENT;
                    newTarget.TargetId = GameCore::Player::ComponentID();
                    newTarget.TargetPriority = 0;
                    newTarget.RefreshLocation = false;
                    newTarget.RefreshPriority = false;
                    m_targets.edit().push_back(newTarget);
                }
            } else if (visibility.IsRevealed(i)) {
                plot = map.GetPlotUnchecked(i);
                const auto * const region = plot->GetRegion();
                if (region) {
                    const GameCore::IDType regionId = region->GetID();
                    ++m_mapVisibility[regionId].CellsRevealed;
                    // XP2 also indexes the area count by region on revealed-only plots.
                    ++m_mapAreaVisibility[regionId].CellsRevealed;
                    knownRegions.insert(regionId);
                }
                if (plot->IsGoodyHut()) {
                    if (m_desiredTargets[int(TARGET_GOODY_HUT)]) {
                        newTarget.Location = plot->GetLocation();
                        newTarget.TargetType = TARGET_GOODY_HUT;
                        newTarget.TargetId = GameCore::Player::ComponentID();
                        newTarget.TargetPriority = 0;
                        newTarget.RefreshLocation = false;
                        newTarget.RefreshPriority = false;
                        newTarget.IsCurrentlyVisible = false;
                        m_targets.edit().push_back(newTarget);
                    }
                } else if (plot->GetImprovementType() == barbarianCamp) {
                    newTarget.Location = plot->GetLocation();
                    newTarget.TargetType = TARGET_BARBARIAN_CAMP;
                    newTarget.TargetId = GameCore::Player::ComponentID();
                    newTarget.TargetPriority = 0;
                    newTarget.RefreshLocation = false;
                    newTarget.RefreshPriority = false;
                    newTarget.IsCurrentlyVisible = false;
                    m_targets.edit().push_back(newTarget);
                } else if (plot->GetImprovementType() != GameCore::ImprovementTypes::NO_IMPROVEMENT &&
                    !plot->IsImprovementPillaged() && plot->GetOwner() != GameCore::PlayerTypes::NO_PLAYER &&
                    playerDiplomacy.IsAtWarWith(plot->GetOwner())) {
                    if (m_desiredTargets[int(TARGET_ENEMY_IMPROVEMENT)]) {
                        newTarget.Location = plot->GetLocation();
                        newTarget.TargetType = TARGET_ENEMY_IMPROVEMENT;
                        newTarget.TargetId = GameCore::Player::ComponentID();
                        newTarget.TargetPriority = 0;
                        newTarget.RefreshLocation = false;
                        newTarget.RefreshPriority = false;
                        newTarget.IsCurrentlyVisible = false;
                        m_targets.edit().push_back(newTarget);
                    }
                } else if (plot->GetCityAttributes().GetDistrictType() != GameCore::DistrictTypes::NO_DISTRICT) {
                    const GameCore::PlayerTypes districtOwner =
                        plot->GetCityAttributes().GetDistrict().GetOwner();
                    newTarget.Location = plot->GetLocation();
                    newTarget.TargetId = plot->GetCityAttributes().GetDistrict();
                    newTarget.TargetPriority = m_player->GetInfluenceMap().GetInfluence(i);
                    newTarget.RefreshLocation = false;
                    newTarget.RefreshPriority = true;
                    newTarget.IsCurrentlyVisible = false;
                    const GameCore::District::Instance * district = GameCore::City::CManager::GetDistrict(
                        plot->GetCityAttributes().GetDistrict());
                    const bool isCombatDistrict = district->IsDefensible();
                    const bool isSpecialtyDistrict = GameCore::Rules::Economic::Get().IsSpecialtyDistrict(district->GetType());
                    if (districtOwner == playerId) {
                        if (m_desiredTargets[int(TARGET_MY_CITY)]) {
                            newTarget.TargetType = TARGET_MY_CITY;
                            m_targets.edit().push_back(newTarget);
                        }
                    } else if (playerDiplomacy.IsAtWarWith(districtOwner)) {
                        if (isCombatDistrict && m_desiredTargets[int(TARGET_ENEMY_COMBAT_DISTRICT)]) {
                            newTarget.TargetType = TARGET_ENEMY_COMBAT_DISTRICT;
                            newTarget.TargetRange = district->GetAttackRange();
                            m_targets.edit().push_back(newTarget);
                        }
                        if (isSpecialtyDistrict && m_desiredTargets[int(TARGET_ENEMY_PASSIVE_DISTRICT)] &&
                            district->IsComplete() && !district->IsPillaged())
                        {
                            newTarget.TargetType = TARGET_ENEMY_PASSIVE_DISTRICT;
                            m_targets.edit().push_back(newTarget);
                        }
                    } else if (playerDiplomacy.HasAllied(districtOwner) && m_desiredTargets[int(TARGET_ALLY_SUPPORT)]) {
                        newTarget.TargetType = TARGET_ALLY_SUPPORT;
                        m_targets.edit().push_back(newTarget);
                    } else if (m_desiredTargets[int(TARGET_NEUTRAL_CITY)]) {
                        newTarget.TargetType = TARGET_NEUTRAL_CITY;
                        m_targets.edit().push_back(newTarget);
                    }
                }
            }
        }
    }
    m_player->GetGrandStrategicAI().CreateTertiaryRegions(knownRegions);
    {
        GameCore::AI::CivKnowledge::ArmyInfo unseenUnits;
        for (GameCore::PlayerTypes other : GameCore::Player::Manager::GetInstance().GetAliveIDs()) {
            if (!m_player->IsAtWarWith(other)) continue;
            GetKnowledgeBase().GetUnseenUnits(other, unseenUnits, 1, 2);
            for (const GameCore::AI::CivKnowledge::ArmyUnitInfo & unseenUnit : unseenUnits) {
                if (visibility.IsVisible(unseenUnit.Location)) continue;
                newTarget.TargetType =
                    GameCore::Definitions::GetUnitDefinitions().At(unsigned(unseenUnit.UnitType))->GetCombat() > 0
                        ? TARGET_LOW_PRIORITY_UNIT : TARGET_CIVILIAN;
                newTarget.Location = unseenUnit.Location;
                newTarget.TargetId = GameCore::Player::UnitID(other, unseenUnit.Num);
                newTarget.TargetPriority = 0;
                newTarget.RefreshLocation = false;
                newTarget.RefreshPriority = false;
                m_targets.edit().push_back(newTarget);
            }
        }
    }
    PrioritizeCivilianEscorts();
    (this->*m_prioritizeUnits)();
    m_knowledgeBase.get().LogCivKnowledge();
}

// Linux XP2 RVA 0x21aa8b0
void Targets::PrioritizeCivilianEscorts() {
    const GameCore::Map::Instance & map = GameCore::Context::Globals::GetGame()->GetMap();
    GameCore::AI::TargetList & targets = m_targets.edit();
    auto target = targets.begin();
    const auto targetEnd = targets.end();
    for (; target != targetEnd; ++target) {
        if (target->TargetType != TARGET_LOW_PRIORITY_UNIT) continue;
        const GameCore::Map::ComponentIDFixedVector & units = map.GetUnits().GetUnits(target->Location, 0u);
        if (units.size() <= 1) continue;
        for (auto unitId = units.begin(); unitId != units.end(); ++unitId) {
            const GameCore::Unit::Instance * unit = GameCore::Unit::CManager::GetUnit(*unitId);
            if (!unit || unit->IsCombat()) continue;
            target->TargetType = TARGET_MEDIUM_PRIORITY_UNIT;
            break;
        }
    }
}

// Linux XP2 RVA 0x21aa9b0
void Targets::UpdateKnowledgeBase(GameCore::AI::Control::ControlPriority) {
    const GameCore::Map::Instance & map = GameCore::Context::Globals::GetGame()->GetMap();
    const GameCore::ImprovementTypes barbarianCamp = map.GetImprovementBuilder().GetBarbarianCampImprovement();
    const GameCore::Map::Player::Visibility::Instance & visibility =
        GameCore::Context::Globals::GetPlayerVisibility(m_player->GetID());
    const int numPlots = map.GetPlotCount();
    const GameCore::Map::UnitContainer & mapUnits = map.GetUnits();
    const GameCore::Map::SparseComponentIDGrid * const pMapPrimaryUnitLayer = mapUnits.FindLayer(0);
    const GameCore::Map::Plot::Instance * plot;
    for (int i = 0; i < numPlots; ++i) {
        if (visibility.IsVisible(i)) {
            plot = map.GetPlotUnchecked(i);
            if (plot->GetCityAttributes().GetDistrict().IsValid()) {
                m_knowledgeBase.edit().UpdateCity(plot->GetCityAttributes().GetDistrict());
            } else {
                if (GameCore::BuildingTypes::NO_BUILDING != plot->GetCityAttributes().GetWonderType())
                    m_knowledgeBase.edit().UpdateWonder(plot->GetCityAttributes().GetWonderType(), plot->GetLocation());
            }
            const GameCore::Map::ComponentIDFixedVector & plotUnits = mapUnits.GetUnits(plot->GetLocation(), pMapPrimaryUnitLayer);
            if (plotUnits.size() != 0) {
                for (auto it = plotUnits.begin(); it != plotUnits.end(); ++it) {
                    const GameCore::Unit::Instance * unit = GameCore::Unit::CManager::GetUnit(*it);
                    if (unit && (!unit->HasHiddenVisibility() || m_player->GetVisibility().IsVisible(unit))) {
                        m_knowledgeBase.edit().UpdateUnit(unit->GetOwner(), unit->GetType(), unit->GetLocation(),
                                                          unit->GetDamage(), unit->GetMilitaryFormation(), unit->GetID());
                    }
                }
            }
            if (plot->GetImprovementType() != GameCore::ImprovementTypes::NO_IMPROVEMENT) {
                if (plot->GetImprovementType() == barbarianCamp)
                    m_knowledgeBase.edit().UpdateBarbarianCamp(*plot);
            }
        } else if (visibility.IsRevealed(i)) {
            plot = map.GetPlotUnchecked(i);
            if (plot->GetCityAttributes().GetDistrict().IsValid()) {
                m_knowledgeBase.edit().UpdateCity(plot->GetCityAttributes().GetDistrict());
            } else if (plot->GetImprovementType() == barbarianCamp) {
                m_knowledgeBase.edit().UpdateBarbarianCamp(*plot);
            }
        }
    }

    if (m_player->IsBarbarian()) {
        m_operationStartPoints.edit().clear();
        m_operationStartPoints.edit().reserve(m_knowledgeBase.edit().GetKnownBarbCamps().size());
        for (const auto & camp : m_knowledgeBase.edit().GetKnownBarbCamps())
            m_operationStartPoints.edit().push_back(camp.GetLocation());
    } else {
        m_operationStartPoints.edit().clear();
        m_operationStartPoints.edit().reserve(m_player->GetCities().GetCount());
        for (const auto & city : m_player->GetCities().GetList())
            m_operationStartPoints.edit().push_back(city.GetLocation());
    }
}

// Linux XP2 RVA 0x21ab630
void Targets::RevealedPlot(const GameCore::Unit::Instance * unit,
                           const GameCore::Map::Plot::Instance * plot) {
    if (unit->GetOwner() != m_player->GetID()) return;
    if (plot->GetCityAttributes().GetDistrictType() == GameCore::DistrictTypes::NO_DISTRICT) return;
    m_knowledgeBase.edit().UpdateCity(plot->GetCityAttributes().GetDistrict());
}

} // namespace GameCore::AI

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::AI {
Targets::~Targets() = default;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x21a8d30
GameCore::AI::TargetList & TargetList::operator=(GameCore::AI::TargetList && rhs) {
    m_targets = std::move(rhs.m_targets);
    return *this;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x21a8630
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::TargetList & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::AI {
TargetList::TargetList() = default;
TargetList::~TargetList() = default;
}

// Linux XP2 RVA 0x21a85f0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::AiTarget & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("Type %i at %i, %i", readFrom.TargetType, readFrom.Location.x, readFrom.Location.y);
    return saveTo;
}

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"

namespace Serialization {

// Linux XP2 RVA 0x21a78b0
OStream& operator<<(OStream& stream, const GameCore::AI::ExplorationInfo& value) {
    const int version = 1;
    stream << version;
    stream << value.NumCells;
    stream << value.CellsVisible;
    stream << value.CellsRevealed;
    return stream;
}

// Linux XP2 RVA 0x21a7900
IStream& operator>>(IStream& stream, GameCore::AI::ExplorationInfo& value) {
    int version = 1;
    stream >> version;
    stream >> value.NumCells;
    stream >> value.CellsVisible;
    stream >> value.CellsRevealed;
    return stream;
}

} // namespace Serialization

namespace GameCore::AI {

// Linux XP2 RVA 0x21a8680
AutoVariableString TargetList::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("%d targets: ", m_targets.size());
    text << m_targets;
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x21a8f80
bool GameCore::AI::Targets::IsInitialized() const {
    return m_Initialized;
}

// Linux XP2 RVA 0x21a9150
void GameCore::AI::Targets::InitializePostLoad() {
}

namespace GameCore::AI {

// Linux XP2 RVA 0x21ab6b0
void Targets::PlayerIntroduced(const GameCore::Player::Instance * pkPlayer, GameCore::PlayerIntroductionTypes) {
    if (pkPlayer) m_knowledgeBase.edit().IntroducePlayer(pkPlayer->GetID());
}

} // namespace GameCore::AI
