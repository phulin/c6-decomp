#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.h"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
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
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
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
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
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
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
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
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_BitField.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_CitizenGreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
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
#include "Reconstruction/src/GameCore/Message/Functions.inl"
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
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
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
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Bonuses.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include <algorithm>

namespace Serialization {

static const int CurrentVersion = 13;

// Linux XP2 RVA 0x2b10b30
OStream& operator<<(OStream& stream, const GameCore::Player::YieldChangePerEarnedGreatPersonClassOnResourceType& value) {
    stream << CurrentVersion;
    stream << value.m_eYield;
    stream << value.m_eGreatPersonClass;
    stream << value.m_eResource;
    stream << value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2b10b90
IStream& operator>>(IStream& stream, GameCore::Player::YieldChangePerEarnedGreatPersonClassOnResourceType& value) {
    int version;
    stream >> version;
    stream >> value.m_eYield;
    stream >> value.m_eGreatPersonClass;
    stream >> value.m_eResource;
    stream >> value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2b10bf0
OStream& operator<<(OStream& stream, const GameCore::Player::GreatPersonEarnedBoost& value) {
    stream << CurrentVersion;
    stream << value.m_eGreatPersonClass;
    stream << value.m_bTechBoost;
    stream << value.m_bOtherPlayers;
    return stream;
}

// Linux XP2 RVA 0x2b10cb0
OStream& operator<<(OStream& stream, const GameCore::Player::GreatPeoplePoints& value) {
    stream << CurrentVersion;

    const GameCore::PlayerTypes player = value.m_pPlayer != nullptr
        ? value.GetPlayer().GetID() : GameCore::PlayerTypes::NO_PLAYER;
    EnumToStream<GameCore::PlayerTypes>(stream, player);

    WriteIndexHashArray(stream, value.m_axPointsTotal.get().begin(),
                        GameCore::Definitions::GetGreatPersonClassDefinitions());
    WriteIndexHashArray(stream, value.m_axPointsEarnedThisTurn.get().begin(),
                        GameCore::Definitions::GetGreatPersonClassDefinitions());
    WriteIndexHashArray(stream, value.m_axBonusPointsPerTurn.get().begin(),
                        GameCore::Definitions::GetGreatPersonClassDefinitions());
    stream << value.m_iFreeGreatPersonPoints;
    stream << value.m_iPointsRefundPercent;
    stream << value.m_bNoPatronageFaith;
    stream << value.m_bNoPatronageGold;
    WriteIndexHashArray(stream, value.m_aiPatronageDiscountPercent.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_aiBonusPointsPerTurnPercent.get().begin(),
                        GameCore::Definitions::GetGreatPersonClassDefinitions());
    WriteIndexHashArray(stream, value.m_axYieldModifierPerEarnedGreatPerson.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    stream << value.m_aYieldChangePerEarnedGreatPersonClass;
    stream << value.m_aGreatPersonBoostList;
    stream << value.m_aGreatPersonClassNoPoints;
    return stream;
}

// Linux XP2 RVA 0x2b10e80
IStream& operator>>(IStream& stream, GameCore::Player::GreatPeoplePoints& value) {
    int version;
    stream >> version;

    GameCore::PlayerTypes player = GameCore::PlayerTypes::NO_PLAYER;
    EnumFromStream<GameCore::PlayerTypes>(stream, player);
    value.Initialize(&GameCore::Context::Globals::GetPlayer(player));

    if (version <= 2) {
        eastl::vector<int> oldPoints;
        oldPoints.resize(GameCore::Definitions::GetGreatPersonClassDefinitions().GetCount(), 0);
        ReadIndexHashArray(stream, oldPoints.begin(),
                           GameCore::Definitions::GetGreatPersonClassDefinitions());
        if (oldPoints.size() == value.m_axPointsTotal.get().size()) {
            for (int i = 0; i < static_cast<int>(oldPoints.size()); ++i) {
                value.m_axPointsTotal.edit()[i] = oldPoints[i];
            }
        }
    } else {
        ReadIndexHashArray(stream, value.m_axPointsTotal.edit().begin(),
                           GameCore::Definitions::GetGreatPersonClassDefinitions());
    }

    ReadIndexHashArrayVersioned(stream, value.m_axPointsEarnedThisTurn.edit().begin(),
                                GameCore::Definitions::GetGreatPersonClassDefinitions(),
                                version, 8, FixedPointT<8>(0));
    ReadIndexHashArray(stream, value.m_axBonusPointsPerTurn.edit().begin(),
                       GameCore::Definitions::GetGreatPersonClassDefinitions());
    ReadVersioned(stream, value.m_iFreeGreatPersonPoints.edit(), version, 2, 0);
    ReadVersioned(stream, value.m_iPointsRefundPercent.edit(), version, 4, 0);
    ReadVersioned(stream, value.m_bNoPatronageFaith, version, 9, false);
    ReadVersioned(stream, value.m_bNoPatronageGold, version, 9, false);
    ReadIndexHashArrayVersioned(stream, value.m_aiPatronageDiscountPercent.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 5, 0);
    ReadIndexHashArrayVersioned(stream, value.m_aiBonusPointsPerTurnPercent.edit().begin(),
                                GameCore::Definitions::GetGreatPersonClassDefinitions(),
                                version, 6, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldModifierPerEarnedGreatPerson.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 7, 0);
    ReadVersioned(stream, value.m_aYieldChangePerEarnedGreatPersonClass.edit(), version, 13,
                  value.m_aYieldChangePerEarnedGreatPersonClass.edit());
    if (version >= 10) stream >> value.m_aGreatPersonBoostList;
    ReadVersioned(stream, value.m_aGreatPersonClassNoPoints.edit(), version, 12,
                  value.m_aGreatPersonClassNoPoints);
    return stream;
}

// Linux XP2 RVA 0x2b10c40
IStream& operator>>(IStream& stream, GameCore::Player::GreatPersonEarnedBoost& value) {
    int version;
    stream >> version;
    stream >> value.m_eGreatPersonClass;
    stream >> value.m_bTechBoost;
    ReadVersioned(stream, value.m_bOtherPlayers, version, 11, true);
    return stream;
}

} // namespace Serialization

namespace GameCore {
extern YieldTypes YIELD_FAITH;
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b11300
GreatPeoplePoints::GreatPeoplePoints()
    : m_syncArchive(*this, AutoVariableString("PlayerGreatPeoplePoints"), AutoVariable::GetSyncManager()),
      m_axPointsTotal(AutoVariableString("m_axPointsTotal"), m_syncArchive),
      m_axPointsEarnedThisTurn(AutoVariableString("m_axPointsEarnedThisTurn"), m_syncArchive),
      m_axBonusPointsPerTurn(AutoVariableString("m_axBonusPointsPerTurn"), m_syncArchive),
      m_aiBonusPointsPerTurnPercent(AutoVariableString("m_aiBonusPointsPerTurnPercent"), m_syncArchive),
      m_iFreeGreatPersonPoints(AutoVariableString("m_iFreeGreatPersonPoints"), m_syncArchive),
      m_iPointsRefundPercent(AutoVariableString("m_iPointsRefundPercent"), m_syncArchive),
      m_aiPatronageDiscountPercent(AutoVariableString("m_aiPatronageDiscountPercent"), m_syncArchive),
      m_axYieldModifierPerEarnedGreatPerson(AutoVariableString("m_axYieldModifierPerEarnedGreatPerson"), m_syncArchive),
      m_aYieldChangePerEarnedGreatPersonClass(AutoVariableString("m_aYieldChangePerEarnedGreatPersonClass"), m_syncArchive),
      m_bNoPatronageFaith(AutoVariableString("m_bNoPatronageFaith"), m_syncArchive),
      m_bNoPatronageGold(AutoVariableString("m_bNoPatronageGold"), m_syncArchive),
      m_aGreatPersonBoostList(AutoVariableString("m_aGreatPersonBoostList"), m_syncArchive),
      m_aGreatPersonClassNoPoints(AutoVariableString("m_aGreatPersonClassNoPoints"), m_syncArchive),
      m_pPlayer(nullptr) {
    m_syncArchive.SetDebugFullPayloadDeltaUnion(true);
}

// Linux XP2 RVA 0x2b11290
void GreatPeoplePoints::Initialize(GameCore::Player::Instance * pPlayer) {
    m_pPlayer = pPlayer;
    ComponentID componentID(GetPlayer().GetID(), 0, ComponentID::PLAYER_GPPOINTS);
    m_syncArchive.SetID(componentID.GetBits());
    Reset();
}

// Linux XP2 RVA 0x2b12350
void GreatPeoplePoints::ChangePointsTotal(GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint xChange) {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(m_axPointsTotal.get().size())) return;
    if (!CanEarnPoints() && xChange > GameCore::FixedPoint(0)) return;
    SetPointsTotal(eClass, m_axPointsTotal.edit()[static_cast<uint>(index)] + xChange);
}

// Linux XP2 RVA 0x2b123f0
GameCore::FixedPoint GreatPeoplePoints::GetPointsTotal(GameCore::GreatPersonClassTypes eClass) const {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(m_axPointsTotal.get().size())) return GameCore::FixedPoint(0);
    return m_axPointsTotal.get()[static_cast<uint>(index)] + GameCore::FixedPoint(m_iFreeGreatPersonPoints.get());
}

// Linux XP2 RVA 0x2b12460
void GreatPeoplePoints::SetPointsTotal(GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint xValue) {
    if (static_cast<int>(eClass) < 0 ||
        static_cast<int>(eClass) >= static_cast<int>(m_axPointsTotal.get().size())) return;
    if (!(xValue >= GameCore::FixedPoint(0))) xValue = 0;
    if (!CanEarnPoints() && xValue > m_axPointsTotal.get()[static_cast<uint>(eClass)]) return;
    FixedPoint xOldValue = m_axPointsTotal.get()[static_cast<uint>(eClass)];
    if (xValue != xOldValue) {
        m_axPointsTotal.edit()[static_cast<uint>(eClass)] = xValue;
        Context::Globals::GetGame()->GetSignals().OnGreatPersonPointsChanged.Dispatch(
            m_pPlayer.edit(), eClass, xValue, xValue - xOldValue);
        Reporting::Event::Send(0x884c48ceu, static_cast<int>(GetPlayer().GetID()));
    }
}

// Linux XP2 RVA 0x2b12620
void GreatPeoplePoints::SetBonusPointsPerTurn(GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint xValue) {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(m_axBonusPointsPerTurn.get().size())) return;
    if (xValue.AsInt() < 0) xValue = 0;
    m_axBonusPointsPerTurn.edit()[static_cast<uint>(index)] = xValue;
}

// Linux XP2 RVA 0x2b12680
void GreatPeoplePoints::ChangeBonusPointsPerTurn(GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint xChange) {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(m_axBonusPointsPerTurn.get().size())) return;
    SetBonusPointsPerTurn(eClass, xChange + m_axBonusPointsPerTurn.edit()[static_cast<uint>(index)]);
}

// Linux XP2 RVA 0x2b12750
void GreatPeoplePoints::ChangeBonusPointsPerTurnPercent(GameCore::GreatPersonClassTypes eClass, int iChange) {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(m_axBonusPointsPerTurn.get().size())) return;
    m_aiBonusPointsPerTurnPercent.edit()[static_cast<uint>(index)] += iChange;
    if (m_aiBonusPointsPerTurnPercent.get()[static_cast<uint>(index)] < 0)
        m_aiBonusPointsPerTurnPercent.edit()[static_cast<uint>(index)] = 0;
}

// Linux XP2 RVA 0x2b128b0
int GreatPeoplePoints::GetPatronageDiscountPercent(GameCore::YieldTypes eYield) const {
    const int index = static_cast<int>(eYield);
    if (index < 0 || index >= static_cast<int>(m_aiPatronageDiscountPercent.get().size())) return 0;
    return m_aiPatronageDiscountPercent.get()[static_cast<uint>(index)];
}

// Linux XP2 RVA 0x2b128f0
void GreatPeoplePoints::ChangePatronageDiscountPercent(GameCore::YieldTypes eYield, int iChange) {
    const int index = static_cast<int>(eYield);
    if (index < 0 || index >= static_cast<int>(m_aiPatronageDiscountPercent.get().size())) return;
    m_aiPatronageDiscountPercent.edit()[static_cast<uint>(index)] += iChange;
    if (m_aiPatronageDiscountPercent.get()[static_cast<uint>(index)] > 100)
        m_aiPatronageDiscountPercent.edit()[static_cast<uint>(index)] = 100;
    if (m_aiPatronageDiscountPercent.get()[static_cast<uint>(index)] < 0)
        m_aiPatronageDiscountPercent.edit()[static_cast<uint>(index)] = 0;
}

// Linux XP2 RVA 0x2b12990
bool GreatPeoplePoints::IsNoPatronageWith(GameCore::YieldTypes eYield) const {
    if (eYield == GameCore::YIELD_GOLD) return m_bNoPatronageGold.get();
    if (eYield == GameCore::YIELD_FAITH) return m_bNoPatronageFaith.get();
    return false;
}

// Linux XP2 RVA 0x2b129c0
void GreatPeoplePoints::SetNoPatronageWith(GameCore::YieldTypes eYield, bool bNewValue) {
    if (eYield == GameCore::YIELD_GOLD) m_bNoPatronageGold = bNewValue;
    else if (eYield == GameCore::YIELD_FAITH) m_bNoPatronageFaith = bNewValue;
}

// Linux XP2 RVA 0x2b12a00
bool GreatPeoplePoints::IsGreatPersonClassNoPoints(GameCore::GreatPersonClassTypes eGPClass) const {
    for (const auto eClass : m_aGreatPersonClassNoPoints.get())
        if (eClass == eGPClass) return true;
    return false;
}

// Linux XP2 RVA 0x2b12a50
GameCore::FixedPoint GreatPeoplePoints::GetCachedPointsPerTurn(GameCore::GreatPersonClassTypes eClass) const {
    GameCore::FixedPoint xPoints(0);
    if (!CanEarnPoints()) return xPoints;
    for (const auto & city : GetPlayer().GetCities()) {
        if (city.HasCityBuildAI()) {
            const auto & classInfo = Definitions::GetGreatPersonClassDefinitions().At(static_cast<uint>(eClass));
            const auto pseudoYield = classInfo->GetPseudoYieldReference()->GetCollectionIndex();
            xPoints += city.GetCityBuildAI().GetCityPseudoYield(static_cast<GameCore::PseudoYieldTypes>(pseudoYield));
        }
        const auto eHappiness = city.GetGrowth().GetHappiness();
        xPoints += city.GetCityHappinessGreatPersonModifier(eHappiness, eClass);
    }
    xPoints += GameCore::FixedPoint(GetBonusPointsPerTurn(eClass).AsInt());
    const int iPercent = GetBonusPointsPerTurnPercent(eClass);
    if (0 < iPercent) {
        xPoints += xPoints * (GameCore::FixedPoint(iPercent) / GameCore::FixedPoint(100));
    }
    return xPoints;
}

// Linux XP2 RVA 0x2b12c20
GameCore::FixedPoint GreatPeoplePoints::GetFaithFromUnusedGreatPeoplePoints() const {
    GameCore::FixedPoint xUnusedPoints(0);
    for (const auto * pClassInfo : Definitions::GetGreatPersonClassDefinitions()) {
        if (!pClassInfo) continue;
        const auto eClass = static_cast<GameCore::GreatPersonClassTypes>(pClassInfo->GetCollectionIndex());
        if (!Game::GreatPeople::Get().CanEverEarnClass(GetPlayer().GetID(), eClass, false, nullptr))
            xUnusedPoints += GetPointsEarnedThisTurn(eClass);
    }
    GameCore::FixedPoint xFaith(0);
    if (xUnusedPoints > GameCore::FixedPoint(0)) {
        GameCore::FixedPoint xRate(Context::Globals::GetParameters()->FAITH_PER_UNUSED_GREAT_PERSON_POINT());
        xFaith = xRate * xUnusedPoints;
    }
    return xFaith;
}

// Linux XP2 RVA 0x2b12d50
GameCore::FixedPoint GreatPeoplePoints::GetYieldModifierFromEarnedGreatPeople(GameCore::YieldTypes eYield) const {
    GameCore::FixedPoint xModifier(0);
    GameCore::Game::Instance * const pkGame = Context::Globals::GetGame();
    if (pkGame) {
        const FixedPoint xModifierPerPerson = GetYieldModifierPerEarnedGreatPerson(eYield);
        if (xModifierPerPerson > GameCore::FixedPoint(0)) {
            const int iGreatPeopleEarned = Game::GreatPeople::Get().CountPeopleReceivedByPlayer(
                static_cast<GameCore::GreatPersonClassTypes>(-1), GetPlayer().GetID());
            xModifier += xModifierPerPerson * GameCore::FixedPoint(iGreatPeopleEarned);
        }
    }
    const int iMaxModifier = Context::Globals::GetParameters()->YIELD_MODIFIER_PER_EARNED_GREAT_PERSON_MAXIMUM();
    if (xModifier > GameCore::FixedPoint(iMaxModifier)) xModifier = iMaxModifier;
    return xModifier;
}

// Linux XP2 RVA 0x2b12e50
GameCore::FixedPoint GreatPeoplePoints::GetYieldModifierPerEarnedGreatPerson(GameCore::YieldTypes eYield) const {
    const uint index = static_cast<uint>(eYield);
    if (index < m_axYieldModifierPerEarnedGreatPerson.get().size()) return m_axYieldModifierPerEarnedGreatPerson.get()[index];
    return GameCore::FixedPoint(0);
}

// Linux XP2 RVA 0x2b12ea0
void GreatPeoplePoints::SetYieldModifierPerEarnedGreatPerson(GameCore::YieldTypes eYield, GameCore::FixedPoint xValue) {
    const uint index = static_cast<uint>(eYield);
    if (index >= m_axYieldModifierPerEarnedGreatPerson.get().size()) return;
    m_axYieldModifierPerEarnedGreatPerson.edit()[index] = xValue;
}

// Linux XP2 RVA 0x2b11cb0
GameCore::FixedPoint GreatPeoplePoints::CalculatePointsPerTurn(GameCore::GreatPersonClassTypes eClass) {
    GameCore::FixedPoint xPoints(0);
    if (CanEarnPoints()) {
        if (IsGreatPersonClassNoPoints(eClass)) return GameCore::FixedPoint(0);
        const auto & districtPoints = Definitions::GetDistrict_GreatPersonPointDefinitions();
        const auto & districtPointsPerCitizen = Definitions::GetDistrict_CitizenGreatPersonPointDefinitions();
        for (GameCore::City::Instance & city : EditPlayer().EditCities()) {
            GameCore::FixedPoint xCityPoints(0);
            for (const unsigned int & districtID : city.GetDistricts().GetList()) {
                const GameCore::District::Instance * pkDistrict = city.GetDistricts().GetDistrictByID(districtID);
                if (!pkDistrict->IsComplete()) continue;
                if (pkDistrict->IsPillaged()) continue;
                for (auto * const & it : districtPoints) {
                    const GameCore::Definition::District * const pDistrictReference = it->GetDistrictReference();
                    if (!pDistrictReference) continue;
                    if (static_cast<uint>(pkDistrict->GetType()) != pDistrictReference->GetCollectionIndex()) continue;
                    const GameCore::Definition::GreatPersonClass * const pClassReference = it->GetGreatPersonClassReference();
                    if (!pClassReference) continue;
                    if (pClassReference->GetCollectionIndex() != static_cast<uint>(eClass)) continue;
                    xCityPoints += GameCore::FixedPoint(pkDistrict->GetGreatPersonPointAdjuster());
                    xCityPoints += GameCore::FixedPoint(
                        it->GetPointsPerTurn() * (pkDistrict->GetGreatPersonPointMultiplier() + 100) / 100);
                }
                xCityPoints += pkDistrict->GetGreatPersonPointChange(eClass);
                for (auto * const & it : districtPointsPerCitizen) {
                    const GameCore::Definition::District * const pDistrictReference = it->GetDistrictReference();
                    if (!pDistrictReference) continue;
                    if (static_cast<uint>(pkDistrict->GetType()) != pDistrictReference->GetCollectionIndex()) continue;
                    const GameCore::Definition::GreatPersonClass * const pClassReference = it->GetGreatPersonClassReference();
                    if (!pClassReference) continue;
                    if (pClassReference->GetCollectionIndex() != static_cast<uint>(eClass)) continue;
                    const GameCore::Map::Plot::Instance * districtPlot = pkDistrict->GetPlot();
                    if (!districtPlot) break;
                    const int citizensWorkingDistrict = city.GetCitizens().GetPlotWorkers(districtPlot) +
                        city.GetCitizens().GetPlotForcedWorkers(districtPlot);
                    if (citizensWorkingDistrict <= 0) continue;
                    xCityPoints += GameCore::FixedPoint(it->GetPointsPerTurn() * citizensWorkingDistrict);
                }
            }
            const auto & buildingPoints = Definitions::GetBuilding_GreatPersonPointDefinitions();
            for (auto * const & it : buildingPoints) {
                const GameCore::Definition::GreatPersonClass * const pClassReference = it->GetGreatPersonClassReference();
                if (!pClassReference) continue;
                if (pClassReference->GetCollectionIndex() != static_cast<uint>(eClass)) continue;
                const GameCore::Definition::Building * const pBuildingReference = it->GetBuildingReference();
                if (!pBuildingReference) continue;
                const GameCore::BuildingTypes eBuilding = static_cast<GameCore::BuildingTypes>(pBuildingReference->GetCollectionIndex());
                const int iNumBuildings = city.GetBuildings().HasBuilding(eBuilding);
                if (iNumBuildings == 0) continue;
                if (city.GetBuildings().IsPillaged(eBuilding)) continue;
                xCityPoints += GameCore::FixedPoint(it->GetPointsPerTurn());
            }
            const int iCityBonusPercent = city.GetGreatPersonPointBonusPercent();
            if (xCityPoints != GameCore::FixedPoint(0)) {
                if (iCityBonusPercent != 0) {
                    xCityPoints = (xCityPoints * GameCore::FixedPoint(iCityBonusPercent + 100)) /
                        GameCore::FixedPoint(100);
                }
            }
            xPoints += xCityPoints;
            if (city.HasCityBuildAI()) {
                city.EditCityBuildAI().CacheCityPseudoYield(
                    xCityPoints,
                    static_cast<GameCore::PseudoYieldTypes>(Definitions::GetGreatPersonClassDefinitions()
                        .At(static_cast<uint>(eClass))->GetPseudoYieldReference()->GetCollectionIndex()));
            }
        }
        for (const GameCore::City::Instance & kCity : GetPlayer().GetCities()) {
            const GameCore::HappinessTypes eHappiness = kCity.GetGrowth().GetHappiness();
            xPoints += kCity.GetCityHappinessGreatPersonModifier(eHappiness, eClass);
        }
        xPoints += GameCore::FixedPoint(GetBonusPointsPerTurn(eClass).AsInt());
        const int iModifier = GetBonusPointsPerTurnPercent(eClass);
        if (iModifier > 0) {
            xPoints += xPoints * (GameCore::FixedPoint(iModifier) / GameCore::FixedPoint(100));
        }
    }
    return xPoints;
}

// Linux XP2 RVA 0x2b134e0
void GreatPeoplePoints::OnGreatPersonCreated(GameCore::Unit::Instance * greatPerson,
                                              GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int) {
    GreatPersonEarnedBoostList aList = GetGreatPersonEarnedBoosts(greatPerson->GetGreatPerson().GetClass());
    for (auto & kBoost : aList) {
        if (kBoost.m_bOtherPlayers && greatPerson->GetOwner() == m_pPlayer->GetID()) continue;
        if (!kBoost.m_bOtherPlayers && greatPerson->GetOwner() != m_pPlayer->GetID()) continue;
        if (kBoost.m_bTechBoost)
            m_pPlayer->EditTechs().GrantRandomBoostGoodyHut(1, GameCore::BOOST_SOURCE_WONDER);
        else
            m_pPlayer->EditCulture().GrantRandomBoostGoodyHut(1, GameCore::BOOST_SOURCE_WONDER);
    }
}

// Linux XP2 RVA 0x2b136c0
void GreatPeoplePoints::RemoveGreatPersonEarnedBoost(GameCore::GreatPersonClassTypes eGPClass,
                                                      bool bTechBoost, bool bOtherPlayers) {
    const auto newEnd = std::remove_if(m_aGreatPersonBoostList.edit().begin(), m_aGreatPersonBoostList.edit().end(),
        [eGPClass, bTechBoost, bOtherPlayers](const GreatPersonEarnedBoost & boost) {
            return boost.m_eGreatPersonClass == eGPClass && boost.m_bTechBoost == bTechBoost &&
                   boost.m_bOtherPlayers == bOtherPlayers;
        });
    m_aGreatPersonBoostList.edit().erase(newEnd, m_aGreatPersonBoostList.edit().end());
}

// Linux XP2 RVA 0x2b137e0
void GreatPeoplePoints::SetGreatPersonClassNoPoints(GameCore::GreatPersonClassTypes eGPClass, bool bNoPoints) {
    if (eGPClass == static_cast<GameCore::GreatPersonClassTypes>(-1)) return;
    if (bNoPoints) {
        m_aGreatPersonClassNoPoints.edit().push_back(eGPClass);
        return;
    }
    for (auto it = m_aGreatPersonClassNoPoints.edit().begin(); it != m_aGreatPersonClassNoPoints.edit().end(); ++it) {
        if (*it == eGPClass) {
            m_aGreatPersonClassNoPoints.edit().erase(it);
            return;
        }
    }
}

// Linux XP2 RVA 0x2b12830
int GreatPeoplePoints::GetPointsRefundPercent() const {
    return m_iPointsRefundPercent.get();
}

// Linux XP2 RVA 0x2b13690
void GreatPeoplePoints::AddGreatPersonEarnedBoost(GameCore::GreatPersonClassTypes eGPClass, bool bTechBoost, bool bOtherPlayers) {
    const GreatPersonEarnedBoost entry{eGPClass, bTechBoost, bOtherPlayers};
    m_aGreatPersonBoostList.edit().push_back(entry);
}

// Linux XP2 RVA 0x2b11c10
bool GreatPeoplePoints::CanEarnPoints() const {
    if (!(m_pPlayer != nullptr)) return false;
    if (!GetPlayer().IsAlive()) return false;
    const auto* level = Definitions::GetCivilizationLevelDefinitions().Find(
        static_cast<uint>(GetPlayer().GetLevel()));
    if (level) return level->IsCanEarnGreatPeople();
    return false;
}

// Linux XP2 RVA 0x2b127d0
void GreatPeoplePoints::ChangeFreeGreatPersonPoints(int iChange) {
    m_iFreeGreatPersonPoints += iChange;
    const int playerId = static_cast<int>(GetPlayer().GetID());
    Reporting::Event::Send(0x884c48ceu, playerId);
}

// Linux XP2 RVA 0x2b12840
void GreatPeoplePoints::ChangePointsRefundPercent(int iChange) {
    m_iPointsRefundPercent += iChange;
    if (m_iPointsRefundPercent.get() > 100) m_iPointsRefundPercent = 100;
    if (m_iPointsRefundPercent.get() < 0) m_iPointsRefundPercent = 0;
}

// Linux XP2 RVA 0x2b11a80
void GreatPeoplePoints::Uninitialize() {
    m_axPointsTotal.edit().clear();
    m_axPointsEarnedThisTurn.edit().clear();
    m_axBonusPointsPerTurn.edit().clear();
    m_aiBonusPointsPerTurnPercent.edit().clear();
    m_aiPatronageDiscountPercent.edit().clear();
    m_axYieldModifierPerEarnedGreatPerson.edit().clear();
    m_aYieldChangePerEarnedGreatPersonClass.edit().clear();
    m_syncArchive.SetID(UINT32_MAX);
}

// Linux XP2 RVA 0x2b11850
void GreatPeoplePoints::Reset() {
    m_iFreeGreatPersonPoints = 0;
    m_iPointsRefundPercent = 0;
    m_bNoPatronageFaith = false;
    m_bNoPatronageGold = false;
    m_axPointsTotal.edit().clear();
    m_axBonusPointsPerTurn.edit().clear();
    m_aiBonusPointsPerTurnPercent.edit().clear();
    auto&& r_ = m_aiPatronageDiscountPercent.edit();
    r_.clear();
    m_axYieldModifierPerEarnedGreatPerson.edit().clear();

    const auto classes = Definitions::GetGreatPersonClassDefinitions().GetCount();
    m_axPointsTotal.edit().resize(classes, FixedPoint(0));
    m_axPointsEarnedThisTurn.edit().assign(classes, FixedPoint(0));
    m_axBonusPointsPerTurn.edit().resize(classes, FixedPoint(0));
    m_aiBonusPointsPerTurnPercent.edit().resize(classes, 0);
    const auto yields = Definitions::GetYieldDefinitions().GetCount();
    r_.resize(yields, 0);
    m_axYieldModifierPerEarnedGreatPerson.edit().resize(yields, FixedPoint(0));
    m_aYieldChangePerEarnedGreatPersonClass.edit().clear();
    m_aGreatPersonBoostList.edit().clear();
    m_aGreatPersonClassNoPoints.edit().clear();
}

// Linux XP2 RVA 0x2b11b20
void GreatPeoplePoints::DoTurn() {
    if (!CanEarnPoints()) return;
    for (const auto* row : Definitions::GetGreatPersonClassDefinitions()) {
        const auto type = GreatPersonClassTypes(row->GetCollectionIndex());
        const auto points = CalculatePointsPerTurn(type);
        m_axPointsEarnedThisTurn.edit()[static_cast<size_t>(type)] = points;
        if (FixedPoint(0) != points) ChangePointsTotal(type, points);
    }
}

} // namespace GameCore::Player

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Player {

int GreatPeoplePoints::CalculateYieldChangePerEarnedGreatPersonClassOnResource(
    GameCore::YieldTypes eYield, GameCore::ResourceTypes eResource) const {
    int iReturn = 0;
    if (Context::Globals::GetGame()) {
        const GameCore::Definition::GreatPersonClassCollection & greatPersonClasses = Definitions::GetGreatPersonClassDefinitions();
        for (const auto * it : greatPersonClasses) {
            const auto eGreatPersonClass = static_cast<GameCore::GreatPersonClassTypes>(it->GetCollectionIndex());
            const int iValuePerGreatPerson =
                GetYieldChangePerEarnedGreatPersonClassOnResource(eYield, eGreatPersonClass, eResource);
            if (iValuePerGreatPerson > 0) {
                iReturn += iValuePerGreatPerson * Game::GreatPeople::Get().CountPeopleReceivedByPlayer(
                    eGreatPersonClass, GetPlayer().GetID());
            }
        }
    }
    return iReturn;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2b13880
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::YieldChangePerEarnedGreatPersonClassOnResourceType & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2b138d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::GreatPersonEarnedBoost & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b125d0
GameCore::FixedPoint GreatPeoplePoints::GetBonusPointsPerTurn(GameCore::GreatPersonClassTypes eClass) const {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(m_axBonusPointsPerTurn.get().size())) return GameCore::FixedPoint(0);
    return m_axBonusPointsPerTurn.get()[static_cast<uint>(index)];
}

// Linux XP2 RVA 0x2b126f0
int GreatPeoplePoints::GetBonusPointsPerTurnPercent(GameCore::GreatPersonClassTypes eClass) const {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(m_axBonusPointsPerTurn.get().size())) return 0;
    return m_aiBonusPointsPerTurnPercent.get()[static_cast<uint>(index)] +
           Bonuses::Get(GetPlayer()).GetTotalBonus(GameCore::GovernmentBonusTypes::GOVERNMENTBONUS_GREAT_PEOPLE);
}

// Linux XP2 RVA 0x2b12ef0
void GreatPeoplePoints::ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(
    GameCore::YieldTypes eYield, GameCore::GreatPersonClassTypes eClass, GameCore::ResourceTypes eResource, int iChange) {
    if (iChange < 0) {
        YieldChangePerEarnedGreatPersonClassOnResourceTypeArray kYields;
        bool bRemoved = false;
        for (const auto & kYieldChangePerEarned : m_aYieldChangePerEarnedGreatPersonClass.get()) {
            // XP2 keeps only the prefix before the first matching adjustment.
            if (bRemoved) continue;
            if (kYieldChangePerEarned.m_eYield == eYield &&
                kYieldChangePerEarned.m_eGreatPersonClass == eClass &&
                kYieldChangePerEarned.m_eResource == eResource &&
                static_cast<unsigned>(kYieldChangePerEarned.m_iAmount) == 0u - static_cast<unsigned>(iChange)) {
                bRemoved = true;
            } else {
                kYields.push_back(kYieldChangePerEarned);
            }
        }
        m_aYieldChangePerEarnedGreatPersonClass.edit() = kYields;
    } else if (eYield != static_cast<GameCore::YieldTypes>(-1) &&
               eClass != static_cast<GameCore::GreatPersonClassTypes>(-1) &&
               eResource != static_cast<GameCore::ResourceTypes>(-1)) {
        YieldChangePerEarnedGreatPersonClassOnResourceType kModifier;
        kModifier.m_eYield = eYield;
        kModifier.m_eGreatPersonClass = eClass;
        kModifier.m_eResource = eResource;
        kModifier.m_iAmount = iChange;
        m_aYieldChangePerEarnedGreatPersonClass.edit().push_back(kModifier);
    }
}

// Linux XP2 RVA 0x2b13060
int GreatPeoplePoints::GetYieldChangePerEarnedGreatPersonClassOnResource(
    GameCore::YieldTypes eYield, GameCore::GreatPersonClassTypes eClass, GameCore::ResourceTypes eResource) const {
    int iReturnValue = 0;
    for (const auto & kYieldChangePerEarned : m_aYieldChangePerEarnedGreatPersonClass.get())
        if (kYieldChangePerEarned.m_eYield == eYield && kYieldChangePerEarned.m_eGreatPersonClass == eClass &&
            kYieldChangePerEarned.m_eResource == eResource)
            iReturnValue += kYieldChangePerEarned.m_iAmount;
    return iReturnValue;
}

// Linux XP2 RVA 0x2b131b0
void GreatPeoplePoints::OnProjectAdvanced(GameCore::ProjectTypes eProject, GameCore::IDType cityID) {
    const GameCore::Definition::Project * const pProjectInfo = Definitions::GetProjectDefinitions().At(static_cast<uint>(eProject));
    if (!pProjectInfo) return;
    const GameCore::Definition::Project_GreatPersonPointReferenceCollection & kPointInfos =
        pProjectInfo->GetGreatPersonPointsReference();
    const GameCore::City::Instance * pCity = GetPlayer().GetCities().Find(cityID);
    const GameCore::Definition::District * pDistrictRef = pProjectInfo->GetPrereqDistrictReference();
    int pointsMultiplierFromBuildings = 100;
    if (pCity && pDistrictRef) {
        const GameCore::District::Instance * pDistrict = pCity->GetDistricts().GetDistrict(
            static_cast<GameCore::DistrictTypes>(pDistrictRef->GetCollectionIndex()), true);
        if (pDistrict && pDistrict->GetPlot() && !pDistrict->IsPillaged() && pDistrict->IsComplete()) {
            const int iNumBuildings = pCity->GetBuildings().GetNumBuildingsAtLocation(pDistrict->GetPlot()->GetIndex());
            pointsMultiplierFromBuildings += iNumBuildings * static_cast<int>(GetPlayer().GetDynamicProperties().GetVariant(0x27be6039));
        }
    }
    for (const GameCore::Definition::Project_GreatPersonPoint * const & pPointInfo : kPointInfos) {
        if (!pPointInfo) continue;
        const GameCore::Definition::GreatPersonClass * const pClassReference = pPointInfo->GetGreatPersonClassReference();
        if (!pClassReference) continue;
        const auto eClass = static_cast<GameCore::GreatPersonClassTypes>(pClassReference->GetCollectionIndex());
        int iPoints = IsGreatPersonClassNoPoints(eClass) ? 0 : pPointInfo->GetPoints();
        iPoints = iPoints * pointsMultiplierFromBuildings / 100;
        const GameCore::CostProgressionModels eModel = GameCore::Definition::Utility::NameToCostProgressionModel(
            static_cast<int>(pPointInfo->GetPointProgressionModelHash()));
        if (eModel == GameCore::CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS) {
            const int iParam1 = pPointInfo->GetPointProgressionParam1();
            const int iTechProgress = GetPlayer().GetTechs().GetPercentCompleteAllTechs();
            const int iCivicProgress = GetPlayer().GetCulture().GetPercentCompleteAllCivics();
            const int iData1 = iTechProgress > iCivicProgress ? GetPlayer().GetTechs().GetPercentCompleteAllTechs()
                                                               : GetPlayer().GetCulture().GetPercentCompleteAllCivics();
            iPoints = Rules::Economic::Get().ComputeCostEscalation(eModel, iPoints, iParam1, iData1, m_pPlayer.edit());
        }
        const GameCore::FixedPoint xPoints(iPoints);
        m_axPointsEarnedThisTurn.edit()[static_cast<size_t>(eClass)] += xPoints;
        ChangePointsTotal(eClass, GameCore::FixedPoint(iPoints));
    }
}

// Linux XP2 RVA 0x2b13610
GreatPersonEarnedBoostList GreatPeoplePoints::GetGreatPersonEarnedBoosts(GameCore::GreatPersonClassTypes eGPClass) const {
    GreatPersonEarnedBoostList aReturnList;
    const auto & boosts = m_aGreatPersonBoostList.get();
    GreatPersonEarnedBoostList::const_iterator it = boosts.begin();
    for (; it != boosts.end(); ++it)
        if (it->m_eGreatPersonClass == eGPClass) aReturnList.push_back(*it);
    return aReturnList;
}

} // namespace GameCore::Player
