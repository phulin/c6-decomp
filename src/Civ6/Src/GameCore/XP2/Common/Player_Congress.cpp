#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MinorCivBonus.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Reconstruction/src/FAutoVariableArithmetic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResolutionEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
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
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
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
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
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
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

namespace Serialization {

static const int CurrentVersion = 12;

// Linux XP2 RVA 0x2a653e0
OStream& operator<<(OStream& stream, const GameCore::Player::ResolutionEffectRefund& value) {
    stream << CurrentVersion;
    stream << value.eResolution;
    stream << value.iWhichEffect;
    stream << value.iRefundPercent;
    return stream;
}

// Linux XP2 RVA 0x2a65430
IStream& operator>>(IStream& stream, GameCore::Player::ResolutionEffectRefund& value) {
    int version;
    stream >> version;
    stream >> value.eResolution;
    stream >> value.iWhichEffect;
    stream >> value.iRefundPercent;
    return stream;
}

// Linux XP2 RVA 0x2a65480
OStream& operator<<(OStream& stream, const GameCore::Player::Congress& value) {
    stream << CurrentVersion;
    stream << value.m_iPlayerFavor;
    stream << value.m_iLifetimeFavor;
    stream << value.m_iPlayerFavorEnteringCongress;
    stream << value.m_iExtraFavorPerTurn;
    stream << value.m_iSuzerainFavorMultiplier;
    stream << value.m_iAllianceFavorMultiplier;
    WriteIndexHashArray(stream, &value.m_aiSuzerainFavorByType.get().front(),
                        GameCore::Definitions::GetMinorCivBonusDefinitions());
    WriteIndexHashArray(stream, &value.m_aiInfluenceTokenFavorByType.get().front(),
                        GameCore::Definitions::GetMinorCivBonusDefinitions());
    WriteIndexHashArray(stream, &value.m_aiTradeRouteFavorByType.get().front(),
                        GameCore::Definitions::GetMinorCivBonusDefinitions());
    stream << value.m_iFavorFromGovernmentSlots;
    WriteIndexHashArray(stream, &value.m_aiTradeRouteByTypeModifier.get().front(),
                        GameCore::Definitions::GetMinorCivBonusDefinitions());
    stream << value.m_iEmergencyTargetFavorModifier;
    stream << value.m_iEmergencyMemberFavorModifier;
    stream << value.m_iGreatPersonFavorModifier;
    stream << value.m_iBidCostModifier;
    stream << value.m_vResolutionEffectRefunds;
    stream << value.m_bWantsCongresstoMeet;
    stream << value.m_iDiploVPLastTurn;
    return stream;
}

// Linux XP2 RVA 0x2a65600
IStream& operator>>(IStream& stream, GameCore::Player::Congress& value) {
    int version;
    stream >> version;
    stream >> value.m_iPlayerFavor;
    ReadVersioned(stream, value.m_iLifetimeFavor, version, 3, 0);
    ReadVersioned(stream, value.m_iPlayerFavorEnteringCongress, version, 7, 0);
    stream >> value.m_iExtraFavorPerTurn;
    stream >> value.m_iSuzerainFavorMultiplier;
    ReadVersioned(stream, value.m_iAllianceFavorMultiplier, version, 12, 0);

    value.m_aiSuzerainFavorByType.edit().resize(
        GameCore::Definitions::GetMinorCivBonusDefinitions().GetCount());
    ReadIndexHashArrayVersioned(
        stream, &value.m_aiSuzerainFavorByType.edit().front(),
        GameCore::Definitions::GetMinorCivBonusDefinitions(), version, 4, 0);

    value.m_aiInfluenceTokenFavorByType.edit().resize(
        GameCore::Definitions::GetMinorCivBonusDefinitions().GetCount());
    ReadIndexHashArrayVersioned(
        stream, &value.m_aiInfluenceTokenFavorByType.edit().front(),
        GameCore::Definitions::GetMinorCivBonusDefinitions(), version, 5, 0);

    value.m_aiTradeRouteFavorByType.edit().resize(
        GameCore::Definitions::GetMinorCivBonusDefinitions().GetCount());
    ReadIndexHashArrayVersioned(
        stream, &value.m_aiTradeRouteFavorByType.edit().front(),
        GameCore::Definitions::GetMinorCivBonusDefinitions(), version, 5, 0);

    ReadVersioned(stream, value.m_iFavorFromGovernmentSlots, version, 9,
                  value.m_iFavorFromGovernmentSlots);

    value.m_aiTradeRouteByTypeModifier.edit().resize(
        GameCore::Definitions::GetMinorCivBonusDefinitions().GetCount());
    ReadIndexHashArrayVersioned(
        stream, &value.m_aiTradeRouteByTypeModifier.edit().front(),
        GameCore::Definitions::GetMinorCivBonusDefinitions(), version, 10, 0);

    stream >> value.m_iEmergencyTargetFavorModifier;
    stream >> value.m_iEmergencyMemberFavorModifier;
    ReadVersioned(stream, value.m_iGreatPersonFavorModifier, version, 8, 0);
    stream >> value.m_iBidCostModifier;
    ReadVersioned(stream, value.m_vResolutionEffectRefunds, version, 2,
                  value.m_vResolutionEffectRefunds);
    ReadVersioned(stream, value.m_bWantsCongresstoMeet, version, 6, false);
    ReadVersioned(stream, value.m_iDiploVPLastTurn, version, 11, 0);
    return stream;
}

} // namespace Serialization

namespace GameCore::Player {

// Linux XP2 RVA 0x2a65ae0
GameCore::Player::Congress * Congress::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Player_Congress.cpp"),
        122, 51, 0) Congress();
}

// Linux XP2 RVA 0x2a664f0
void Congress::Uninitialize() { m_syncArchive.SetID(UINT32_MAX); }

// Linux XP2 RVA 0x2a65990
const GameCore::Player::Congress & Congress::Get(GameCore::PlayerTypes ePlayer) {
    return *static_cast<const Congress *>(Manager::GetInstance().GetPlayer(ePlayer).GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a659c0
const GameCore::Player::Congress & Congress::Get(const GameCore::Player::IInstance * pkPlayer) {
    return *static_cast<const Congress *>(pkPlayer->GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a659e0
const GameCore::Player::Congress & Congress::Get(const GameCore::Player::IInstance & kPlayer) {
    return *static_cast<const Congress *>(kPlayer.GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a65a00
GameCore::Player::Congress & Congress::Edit(GameCore::PlayerTypes ePlayer) {
    return *static_cast<Congress *>(Manager::GetInstance().GetPlayer(ePlayer).EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a65a30
GameCore::Player::Congress & Congress::Edit(GameCore::Player::IInstance * pkPlayer) {
    return *static_cast<Congress *>(pkPlayer->EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a65a50
GameCore::Player::Congress & Congress::Edit(GameCore::Player::IInstance & kPlayer) {
    return *static_cast<Congress *>(kPlayer.EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a65a70
void Congress::Register(const char* name, CreateComponentFunc factory) {
    ms_uiComponentIndex = Manager::GetInstance().RegisterComponent(name, factory);
}

// Linux XP2 RVA 0x2a65b50
Congress::Congress()
    : m_syncArchive(*this, "Player::Congress", AutoVariable::GetSyncManager()),
      m_iPlayerFavor("m_iPlayerFavor", m_syncArchive, 0, false),
      m_iLifetimeFavor("m_iLifetimeFavor", m_syncArchive, 0, false),
      m_iPlayerFavorEnteringCongress("m_iPlayerFavorEnteringCongress", m_syncArchive, 0, false),
      m_iExtraFavorPerTurn("m_iExtraFavorPerTurn", m_syncArchive, 0, false),
      m_iSuzerainFavorMultiplier("m_iSuzerainFavorMultiplier", m_syncArchive, 0, false),
      m_iAllianceFavorMultiplier("m_iAllianceFavorMultiplier", m_syncArchive, 0, false),
      m_aiSuzerainFavorByType("m_aiSuzerainFavorByType", m_syncArchive),
      m_aiInfluenceTokenFavorByType("m_aiInfluenceTokenFavorByType", m_syncArchive),
      m_aiTradeRouteFavorByType("m_aiTradeRouteFavorByType", m_syncArchive),
      m_iFavorFromGovernmentSlots("m_iFavorFromGovernmentSlots", m_syncArchive),
      m_aiTradeRouteByTypeModifier("m_aiTradeRouteByTypeModifier", m_syncArchive),
      m_iEmergencyTargetFavorModifier("m_iEmergencyTargetFavorModifier", m_syncArchive, 0, false),
      m_iEmergencyMemberFavorModifier("m_iEmergencyMemberFavorModifier", m_syncArchive, 0, false),
      m_iGreatPersonFavorModifier("m_iGreatPersonFavorModifier", m_syncArchive, 0, false),
      m_iBidCostModifier("m_iBidCostModifier", m_syncArchive, 0, false),
      m_vResolutionEffectRefunds("m_vResolutionEffectRefunds", m_syncArchive),
      m_bWantsCongresstoMeet("m_bWantsCongresstoMeet", m_syncArchive),
      m_iDiploVPLastTurn("m_iDiploVPLastTurn", m_syncArchive) {
    Reset();
}

// Linux XP2 RVA 0x2a66450
void Congress::Initialize(GameCore::Player::IInstance* player) {
    m_pPlayer = ParentPtr<Instance>(static_cast<Instance*>(player));
    m_syncArchive.SetID(m_pPlayer->IsParticipant()
        ? ComponentID(m_pPlayer->GetID(), 0, ComponentID::PLAYER_CONGRESS).GetBits() : UINT32_MAX);
    Reset();
}

// Linux XP2 RVA 0x2a66500
void Congress::Reset() {
    m_vResolutionEffectRefunds.edit().clear();
    m_aiSuzerainFavorByType.edit().clear();
    m_aiSuzerainFavorByType.edit().resize(Definitions::GetMinorCivBonusDefinitions().GetCount(), 0);
    m_aiInfluenceTokenFavorByType.edit().clear();
    m_aiInfluenceTokenFavorByType.edit().resize(Definitions::GetMinorCivBonusDefinitions().GetCount(), 0);
    m_aiTradeRouteFavorByType.edit().clear();
    m_aiTradeRouteFavorByType.edit().resize(Definitions::GetMinorCivBonusDefinitions().GetCount(), 0);
    m_iFavorFromGovernmentSlots.edit().clear();
    m_iFavorFromGovernmentSlots.edit().resize(Definitions::GetGovernmentSlotDefinitions().GetCount(), 0);
    m_aiTradeRouteByTypeModifier.edit().clear();
    m_aiTradeRouteByTypeModifier.edit().resize(Definitions::GetMinorCivBonusDefinitions().GetCount(), 0);
}

// Linux XP2 RVA 0x2a66690
void Congress::DoTurn() {
    const int change = static_cast<int>(static_cast<uint32_t>(
        m_pPlayer->GetStats().GetDiplomaticVictoryPoints().Value().AsInt()) -
        static_cast<uint32_t>(m_iDiploVPLastTurn.get()));
    if (change != 0) {
        Localization::String message = Localization::Lookup("LOC_NOTIFICATION_GAIN_DIPLO_POINTS_MESSAGE");
        Localization::String summary = Localization::Lookup("LOC_NOTIFICATION_GAIN_DIPLO_POINTS_SUMMARY");
        summary << change;
        const GameCore::Reporting::Value value(0xd6fcf3e4, change);
        GameCore::Reporting::Notification::Send(m_pPlayer->GetID(),
            0xbafc3368, message, summary, value);
        m_iDiploVPLastTurn += change;
    }
}

// Linux XP2 RVA 0x2a668c0
GameAttribute Congress::GetDiplomaticFavorPerTurn(bool includeSteps) const {
    const int baseline = GameCore::Context::Globals::GetParameters()->WORLD_CONGRESS_BASELINE_FAVOR_PER_TURN();
    GameAttribute favor(includeSteps, 0, 0);
    favor.Base().AddStep(GameCore::FixedPoint(baseline),
        "LOC_PLAYER_YIELD_FAVOR_PER_TURN_BASE");
    favor.Base().AddStep(GameCore::FixedPoint(GetExtraFavorPerTurn()),
        "LOC_PLAYER_YIELD_FAVOR_PER_TURN_EXTRA");

    const int fromSuzerain = GameCore::Congress::Manager::Get().CalculateSuzerainFavor(m_pPlayer->GetID());
    favor.Base().AddStep(GameCore::FixedPoint(fromSuzerain),
        "LOC_PLAYER_YIELD_FAVOR_PER_TURN_FROM_SUZERAIN");
    const int fromTourism = m_pPlayer->GetCulture().GetTourismIntoFavorCalculated();
    favor.Base().AddStep(GameCore::FixedPoint(fromTourism),
        "LOC_PLAYER_YIELD_FAVOR_PER_TURN_FROM_TOURISM");
    const int fromPolicies = m_pPlayer->GetCulture().CalcFavorPerTurnFromCurrentPolicies();
    favor.Base().AddStep(GameCore::FixedPoint(fromPolicies),
        "LOC_PLAYER_YIELD_FAVOR_PER_TURN_FROM_POLICIES");
    const int fromBuildings = m_pPlayer->GetCulture().CalcFavorPerTurnFromCurrentBuildings();
    favor.Base().AddStep(GameCore::FixedPoint(fromBuildings),
        "LOC_PLAYER_YIELD_FAVOR_PER_TURN_FROM_BUILDINGS");
    const int fromPollution = GameCore::Congress::Manager::Get().CalculateCO2Favor(m_pPlayer->GetID());
    favor.Base().AddStep(GameCore::FixedPoint(fromPollution),
        "LOC_PLAYER_YIELD_FAVOR_PER_TURN_FROM_CO2");
    const int fromGrievances = GameCore::Congress::Manager::Get().CalculateGrievancesFavor(m_pPlayer->GetID());
    favor.Base().AddStep(GameCore::FixedPoint(fromGrievances),
        "LOC_PLAYER_YIELD_FAVOR_PER_TURN_FROM_GRIEVANCES");
    const int fromCapitals = GameCore::Congress::Manager::Get().CalculateOriginalCapitalFavor(m_pPlayer->GetID());
    favor.Base().AddStep(GameCore::FixedPoint(fromCapitals),
        "LOC_PLAYER_YIELD_FAVOR_PER_TURN_FROM_ORIGINAL_CAPITALS");

    const GameCore::GovernmentTypes government = m_pPlayer->GetCulture().GetCurrentGovernment();
    if (!m_pPlayer->GetCulture().IsInAnarchy() && government != static_cast<GameCore::GovernmentTypes>(-1)) {
        uint32_t governmentFavor = 0;
        const GameCore::Definition::Government_XP2* definition =
            GameCore::Definitions::GetGovernment_XP2Definitions().Find(static_cast<uint32_t>(government));
        if (definition) governmentFavor = static_cast<uint32_t>(definition->GetFavor());
        const GameCore::Definition::GovernmentSlotCollection& slots = GameCore::Definitions::GetGovernmentSlotDefinitions();
        for (const auto& slot : slots) {
            const GameCore::GovernmentSlotTypes type =
                static_cast<GameCore::GovernmentSlotTypes>(slot->GetCollectionIndex());
            if (GetFavorFromGovernmentSlots(type) > 0) {
                governmentFavor += static_cast<uint32_t>(GetFavorFromGovernmentSlots(type)) * static_cast<uint32_t>(
                    m_pPlayer->GetCulture().GetNumPolicySlotsSpecificType(type));
            }
        }
        if (static_cast<int>(governmentFavor) > 0) {
            favor.Base().AddStep(GameCore::FixedPoint(static_cast<int>(governmentFavor)),
                "LOC_PLAYER_YIELD_FAVOR_PER_TURN_FROM_GOVERNMENT");
        }
    }

    const int fromTradePartners = m_pPlayer->GetTrade().CalcFavorPerTurnFromTradePartners();
    favor.Base().AddStep(GameCore::FixedPoint(fromTradePartners),
        "LOC_PLAYER_YIELD_FAVOR_PER_TURN_FROM_TRADE_PARTNERS");
    const int fromAlliances = m_pPlayer->GetDiplomacy().CalcFavorPerTurnFromAlliances();
    favor.Base().AddStep(GameCore::FixedPoint(fromAlliances),
        "LOC_PLAYER_YIELD_FAVOR_PER_TURN_FROM_ALLIANCES");
    const int fromDelegations = m_pPlayer->GetDiplomacy().CalculateFavorPerDelegation();
    favor.Base().AddStep(GameCore::FixedPoint(fromDelegations),
        "LOC_PLAYER_YIELD_DELEGATIONS");
    const int fromEmbassies = m_pPlayer->GetDiplomacy().CalculateFavorPerEmbassy();
    favor.Base().AddStep(GameCore::FixedPoint(fromEmbassies),
        "LOC_PLAYER_YIELD_EMBASSIES");
    return favor;
}

// Linux XP2 RVA 0x2a667f0
void Congress::ChangeDiplomaticFavor(int change, FavorChangeReason reason) {
    m_iPlayerFavor += change;
    m_iPlayerFavor = std::max(m_iPlayerFavor.get(), 0);
    if (change > 0) m_iLifetimeFavor += change;
    Reporting::Event::Send(0x68e7d3da, static_cast<int>(m_pPlayer->GetID()),
                           change, static_cast<int>(reason));
}

// Linux XP2 RVA 0x2a66e60
int Congress::GetResolutionEffectRefundPercent(ResolutionTypes resolution, int effect) const {
    uint total = 0;
    for (const auto& row : m_vResolutionEffectRefunds.get())
        if (row.eResolution == resolution && row.iWhichEffect == effect) total += row.iRefundPercent;
    return (100 > std::max(0, static_cast<int>(total)) ? std::max(0, static_cast<int>(total)) : 100);
}

// Linux XP2 RVA 0x2a66ed0
void Congress::ChangeResolutionEffectRefundPercent(ResolutionTypes resolution, int effect, int change) {
    for (auto& row : m_vResolutionEffectRefunds.edit()) {
        if (row.eResolution == resolution && row.iWhichEffect == effect) {
            row.iRefundPercent = static_cast<int>(static_cast<uint>(row.iRefundPercent) + change);
            return;
        }
    }
    const ResolutionEffectRefund refund{resolution, effect, change};
    m_vResolutionEffectRefunds.edit().push_back(refund);
}

// Linux XP2 RVA 0x2a67120
void Congress::ChangeWantsCongressToMeet(bool wants) {
    m_bWantsCongresstoMeet = wants;
    Reporting::Event::Send(0x23aceece);
}

uint Congress::ms_uiComponentIndex = ~0u;

} // namespace GameCore::Player

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Player {
Congress::~Congress() = default;
}

// Linux XP2 RVA 0x2a671b0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::ResolutionEffectRefund & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

template const AutoVariableString* FAutoArchiveClassContainerBase<GameCore::Player::Congress>::getVariableName(const FAutoVariableBase&) const;
template void FAutoArchiveClassContainerBase<GameCore::Player::Congress>::setVariableName(const FAutoVariableBase&, const AutoVariableString&);
template AutoVariableNameMap* FAutoArchiveClassContainerBase<GameCore::Player::Congress>::getNames() const;
template AutoVariableString FAutoArchiveClassContainer<GameCore::Player::Congress>::debugDump(const FAutoVariableBase&) const;
template AutoVariableString FAutoArchiveClassContainer<GameCore::Player::Congress>::stackTraceRemark(const FAutoVariableBase&) const;
