#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include <EASTL/algorithm.h>
#include <EASTL/sort.h>
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivicPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivicRandomCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_MODE.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_ValidSubType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Era_Shared.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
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
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Reconstruction/inc/GameCore/Rules/Districts/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
#include "CivTech/Libs/Telemetry/src/Telemetry.h"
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
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/CircumCircleFuncPtr.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"

namespace Serialization {

static const int CurrentVersion = 6;

// Linux XP2 RVA 0x2976e00
OStream& operator<<(OStream& stream, const GameCore::Game::CivicNode& value) {
    stream << CurrentVersion;
    stream << value.m_eType;
    stream << value.m_bActive;
    stream << value.m_xCost;
    stream << value.m_vPrereqs;
    return stream;
}

// Linux XP2 RVA 0x2976e60
IStream& operator>>(IStream& stream, GameCore::Game::CivicNode& value) {
    int version;
    stream >> version;
    stream >> value.m_eType;
    stream >> value.m_bActive;
    ReadVersioned(stream, value.m_xCost, version, 6, -1);
    stream >> value.m_vPrereqs;
    return stream;
}

// Linux XP2 RVA 0x2976ee0
OStream& operator<<(OStream& stream, const GameCore::Game::GreatWork& value) {
    stream << CurrentVersion;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eType), GameCore::Definitions::GetGreatWorkDefinitions());
    stream << value.m_ePlayer;
    stream << value.m_iTurnCreated;
    stream << value.m_szGreatPersonName;
    return stream;
}

// Linux XP2 RVA 0x2976f40
IStream& operator>>(IStream& stream, GameCore::Game::GreatWork& value) {
    int version;
    stream >> version;
    value.m_eType = static_cast<GameCore::GreatWorkTypes>(ReadHashToIndexVersioned(
        stream, GameCore::Definitions::GetGreatWorkDefinitions(), version, 3, -1));
    if (version < 3) {
        stream >> value.m_eType;
        if (version == 1 && static_cast<int>(value.m_eType) >= 165)
            value.m_eType = static_cast<GameCore::GreatWorkTypes>(static_cast<int>(value.m_eType) - 14);
        if (static_cast<int>(value.m_eType) >=
            static_cast<int>(GameCore::Definitions::GetGreatWorkDefinitions().GetCount()))
            value.m_eType = static_cast<GameCore::GreatWorkTypes>(0);
    }
    if (version == 3) {
        GameCore::GreatWorkTypes discarded;
        ReadVersioned(stream, discarded, version, 3, static_cast<GameCore::GreatWorkTypes>(-1));
    }
    stream >> value.m_ePlayer;
    stream >> value.m_iTurnCreated;
    stream >> value.m_szGreatPersonName;
    return stream;
}

// Linux XP2 RVA 0x2977030
OStream& operator<<(OStream& stream, const GameCore::Game::Culture& value) {
    stream << CurrentVersion;
    stream << value.m_vCivicNodes;
    stream << value.m_vActiveCivics;
    stream << value.m_kGreatWorks;
    return stream;
}

// Linux XP2 RVA 0x2977090
IStream& operator>>(IStream& stream, GameCore::Game::Culture& value) {
    int version;
    stream >> version;
    value.ClearCivics();
    ReadVersioned(stream, value.m_vCivicNodes.edit(), version, 5, value.m_vCivicNodes.get());
    ReadVersioned(stream, value.m_vActiveCivics.edit(), version, 5, value.m_vActiveCivics.get());
    stream >> value.m_kGreatWorks;
    value.ValidateCivics();
    return stream;
}

} // namespace Serialization

namespace GameCore { extern GreatWorkObjectTypes GREATWORKOBJECT_RELIC; }

namespace GameCore::Game {

uint Culture::ms_uiComponentIndex = ~0u;
uint Culture::ms_uiComponentID = 0;

// Linux XP2 RVA 0x2977380
Culture * Culture::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Game_Culture.cpp"),
        164, 51, 0) Culture();
}

// Linux XP2 RVA 0x2977680
Culture::Culture()
    : GameCore::Game::Component::IInstance(),
      m_syncArchive(*this, AutoVariableString("Game::Culture"), AutoVariable::GetSyncManager()),
      m_vCivicNodes(AutoVariableString("m_vCivicNodes"), m_syncArchive),
      m_vActiveCivics(AutoVariableString("m_vActiveCivics"), m_syncArchive),
      m_kGreatWorks(AutoVariableString("m_kGreatWorks"), m_syncArchive),
      m_vEmptyPrereqList() {
    m_syncArchive.SetID(GameCore::Player::ComponentID(
        GameCore::PlayerTypes(-1), 0, GameCore::Player::ComponentID::GAME_CULTURE).GetBits());
}

// Linux XP2 RVA 0x2977ab0
void Culture::BuildCivics() {
    ClearCivics();
    if (!Context::Globals::EditGame()) return;

    const uint uiMaxNodesPerCostColumn = 5;
    eastl::vector<eastl::pair<FixedPoint,
        eastl::vector<CivicTypes, eastl::allocator>>, eastl::allocator> vCostColumns;
    for (auto * const pkCivicInfo : Definitions::GetCivicDefinitions()) {
        if (!pkCivicInfo) continue;

        CivicTypes eType = static_cast<CivicTypes>(pkCivicInfo->GetCollectionIndex());
        bool bActive = true;
        FixedPoint xCost(pkCivicInfo->GetCost());
        Utilities::WeightedVector<FixedPoint, 1> vRandomCosts;
        for (auto * const pkCivicRandomCostInfo : Definitions::GetCivicRandomCostDefinitions()) {
            if (!pkCivicRandomCostInfo || !pkCivicRandomCostInfo->GetCivicReference()) continue;
            if (!pkCivicInfo->GetCivicTypeHash() !=
                pkCivicRandomCostInfo->GetCivicReference()->GetCivicTypeHash()) {
                FixedPoint xRandomCost(pkCivicRandomCostInfo->GetCost());
                auto * const pkRandomCostColumn = eastl::find_if(vCostColumns.begin(), vCostColumns.end(),
                    // Linux XP2 RVA 0x29796b0
                    [xRandomCost](const eastl::pair<FixedPoint,
                        eastl::vector<CivicTypes, eastl::allocator>> & kCostColumn) {
                        return xRandomCost == kCostColumn.first;
                    });
                if (pkRandomCostColumn && pkRandomCostColumn != vCostColumns.end() &&
                    pkRandomCostColumn->second.size() > uiMaxNodesPerCostColumn) continue;
                vRandomCosts.push_back(xRandomCost, 1);
            }
        }

        if (vRandomCosts.size() != 0) {
            Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
                Context::Globals::EditGame(), &Game::Instance::GetRandNum);
            xCost = vRandomCosts.ChooseAtRandom(&fcn, "Choosing a random cost for a civic to have");
        }

        CivicNode kCivicNode(eType, bActive, xCost);
        m_vCivicNodes.edit().push_back(kCivicNode);
        m_vActiveCivics.edit().push_back(eType);

        auto * const pkCostColumn = eastl::find_if(vCostColumns.begin(), vCostColumns.end(),
            // Linux XP2 RVA 0x2979700
            [xCost](const eastl::pair<FixedPoint,
                eastl::vector<CivicTypes, eastl::allocator>> & kCostColumn) {
                return xCost == kCostColumn.first;
            });
        if (pkCostColumn && pkCostColumn != vCostColumns.end()) {
            pkCostColumn->second.push_back(eType);
        } else {
            eastl::vector<CivicTypes, eastl::allocator> vCivics;
            vCivics.push_back(eType);
            vCostColumns.push_back(eastl::make_pair(FixedPoint(xCost),
                eastl::vector<CivicTypes, eastl::allocator>(vCivics)));
        }
    }

    eastl::sort(vCostColumns.begin(), vCostColumns.end(),
        // Linux XP2 RVA 0x2979750
        [](const eastl::pair<FixedPoint, eastl::vector<CivicTypes, eastl::allocator>> & kLeft,
           const eastl::pair<FixedPoint, eastl::vector<CivicTypes, eastl::allocator>> & kRight) {
            return kLeft.first < kRight.first;
        });

    for (int iColumnIndex = 0; iColumnIndex < static_cast<int>(vCostColumns.size()); ++iColumnIndex) {
        Utilities::WeightedVector<CivicTypes, 1> vPreviousColumnCivics;
        for (int iPreviousColumnIndex = iColumnIndex - 1;
             iPreviousColumnIndex >= 0 && vPreviousColumnCivics.size() == 0; --iPreviousColumnIndex) {
            for (CivicTypes ePreviousColumnCivic :
                    vCostColumns[static_cast<uint>(iPreviousColumnIndex)].second) {
                vPreviousColumnCivics.push_back(ePreviousColumnCivic, 100);
            }
        }

        for (const CivicTypes eType : vCostColumns[static_cast<uint>(iColumnIndex)].second) {
            CivicNode * pkCivicNode = EditCivicNode(eType);
            if (!pkCivicNode) continue;
            const Definition::Civic * pkCivicInfo = Definitions::GetCivicDefinitions().Find(
                static_cast<unsigned>(eType));
            if (!pkCivicInfo) continue;
            const Definition::Civic_XP2 * pkCivicInfoXP2 = Definitions::GetCivic_XP2Definitions().Find(
                pkCivicInfo->GetCivicTypeHash());
            if (pkCivicInfoXP2 && pkCivicInfoXP2->IsRandomPrereqs()) {
                if (vPreviousColumnCivics.size() == 0 ||
                    vCostColumns[static_cast<uint>(iColumnIndex)].second.size() == 0) continue;

                FixedPoint xEqualShareNumPrereqs(
                    static_cast<float>(vPreviousColumnCivics.size()) /
                    vCostColumns[static_cast<uint>(iColumnIndex)].second.size());
                if (xEqualShareNumPrereqs > FixedPoint(0)) {
                    int iNumPrereqs = Context::Globals::EditGame()->GetRandNum(xEqualShareNumPrereqs.Ceil(),
                        "Choosing how many prerequisites for a civic to have");
                    iNumPrereqs = vPreviousColumnCivics.size() > iNumPrereqs
                        ? iNumPrereqs + 1 : vPreviousColumnCivics.size();
                    Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
                        Context::Globals::EditGame(), &Game::Instance::GetRandNum);
                    for (int iPrereq = 0; iPrereq < iNumPrereqs; ++iPrereq) {
                        CivicTypes ePrereq = vPreviousColumnCivics.ChooseByWeight(
                            &fcn, "Choosing a random prerequisite for a civic to have");
                        pkCivicNode->AddPrereq(ePrereq);
                        for (int i = 0; i < vPreviousColumnCivics.size(); ++i) {
                            if (vPreviousColumnCivics.GetElement(static_cast<unsigned>(i)) == ePrereq) {
                                vPreviousColumnCivics.SetWeight(static_cast<unsigned>(i), 1);
                                break;
                            }
                        }
                    }
                }
            } else {
                for (const Definition::CivicPrereq * const pkPrereqCivicPair : pkCivicInfo->GetPrereqCivicCollection()) {
                    if (!pkPrereqCivicPair) continue;
                    const Definition::Civic * pkPrereqCivicInfo =
                        pkPrereqCivicPair->GetPrereqCivicReference();
                    if (!pkPrereqCivicInfo) continue;
                    CivicTypes ePrereqCivicType = static_cast<CivicTypes>(pkPrereqCivicInfo->GetCollectionIndex());
                    pkCivicNode->AddPrereq(ePrereqCivicType);
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2978330
const CivicNode * Culture::GetCivicNode(CivicTypes eCivic) const {
    if (eCivic != static_cast<CivicTypes>(-1)) {
        if (static_cast<int>(eCivic) >= 0) {
            if (static_cast<int>(eCivic) < static_cast<int>(m_vCivicNodes.get().size())) {
                const CivicNode * const pkCivicNode = &m_vCivicNodes.get().at(static_cast<uint>(eCivic));
                if (pkCivicNode->GetType() == eCivic) return pkCivicNode;
            }
        }
        const auto * pkNode = eastl::find_if(m_vCivicNodes.get().begin(), m_vCivicNodes.get().end(),
            // Linux XP2 RVA 0x2979560
            [eCivic](const CivicNode & node) {
                return node.GetType() == eCivic;
            });
        if (pkNode && pkNode != m_vCivicNodes.get().end()) return pkNode;
        return nullptr;
    }
    return nullptr;
}

// Linux XP2 RVA 0x29795b0
CivicNode * Culture::EditCivicNode(CivicTypes eCivic) {
    if (eCivic != static_cast<CivicTypes>(-1)) {
        if (static_cast<int>(eCivic) >= 0) {
            if (static_cast<int>(eCivic) < static_cast<int>(m_vCivicNodes.edit().size())) {
                CivicNode * pkNode = &m_vCivicNodes.edit().at(static_cast<uint>(eCivic));
                if (pkNode->GetType() == eCivic) return pkNode;
            }
        }
        CivicNode * pkNode = eastl::find_if(m_vCivicNodes.edit().begin(), m_vCivicNodes.edit().end(),
            // Linux XP2 RVA 0x2979660
            [eCivic](const CivicNode & node) {
                return node.GetType() == eCivic;
            });
        return pkNode && pkNode != m_vCivicNodes.edit().end() ? pkNode : nullptr;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2978310
bool Culture::HasCivic(CivicTypes eCivic) const {
    const CivicNode * const pkCivicNode = GetCivicNode(eCivic);
    if (pkCivicNode) return pkCivicNode->IsActive();
    return false;
}

// Linux XP2 RVA 0x29783d0
int Culture::GetCivicCost(CivicTypes eCivic, bool bBaseCostOnly) const {
    FixedPoint xCost(-1);
    const CivicNode * const pkCivicNode = GetCivicNode(eCivic);
    const Definition::Civic * const pkCivicInfo = Definitions::GetCivicDefinitions().Find(
        static_cast<uint>(eCivic));
    if (!pkCivicNode || !pkCivicInfo) return xCost.AsInt();

    int iBaseCost = pkCivicNode->GetCost().AsInt();
    if (iBaseCost == -1) iBaseCost = pkCivicInfo->GetCost();
    xCost = iBaseCost;

    if (!bBaseCostOnly) {
        Game::Instance * const pkGame = Context::Globals::GetGame();
        const Definition::Era * const pkEraInfo = pkCivicInfo->GetEraReference();
        if (pkGame && pkEraInfo) {
            const EraTypes eEra = static_cast<EraTypes>(pkEraInfo->GetCollectionIndex());
            const EraTypes eGameEra = Eras::Get().GetCurrentEra();
            if (eGameEra != static_cast<EraTypes>(-1) && eEra != eGameEra) {
                if (Rules::Era::Get().GetMaxEra(eEra, eGameEra) == eEra) {
                    xCost = xCost.ScaleByPercentage(FixedPoint(100 + Context::Globals::GetParameters()
                        ->CIVIC_COST_PERCENT_CHANGE_AFTER_GAME_ERA()), nullptr);
                } else if (Rules::Era::Get().GetMaxEra(eEra, eGameEra) == eGameEra) {
                    xCost = xCost.ScaleByPercentage(FixedPoint(100 + Context::Globals::GetParameters()
                        ->CIVIC_COST_PERCENT_CHANGE_BEFORE_GAME_ERA()), nullptr);
                }
            }
        }
        xCost = Rules::Economic::Get().AdjustForGameSpeed(xCost);
    }

    if (xCost <= FixedPoint(0)) xCost = 1;
    return xCost.AsInt();
}

// Linux XP2 RVA 0x29785a0
const CivicList & Culture::GetCivicPrerequisites(CivicTypes eCivic) const {
    const CivicNode * const pkCivicNode = GetCivicNode(eCivic);
    return pkCivicNode ? pkCivicNode->GetPrereqs() : m_vEmptyPrereqList;
}

// Linux XP2 RVA 0x29785d0
bool Culture::CanAddGreatWork(GreatPersonIndividualTypes eGreatPerson) const {
    const Definition::GreatPersonIndividual * const pkGreatPersonInfo =
        Definitions::GetGreatPersonIndividualDefinitions().At(static_cast<uint>(eGreatPerson));
    if (!pkGreatPersonInfo) return false;
    if (pkGreatPersonInfo->GetGreatWorkCollection().GetCount() == 0) return false;
    const auto & works = pkGreatPersonInfo->GetGreatWorkCollection();
    for (const Definition::GreatWork * const pkGreatWorkInfo : works) {
        if (!pkGreatWorkInfo) continue;
        const GreatWorkTypes eGreatWork = static_cast<GreatWorkTypes>(pkGreatWorkInfo->GetCollectionIndex());
        if (!HasGreatWorkBeenCreated(eGreatWork)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2978660
bool Culture::HasGreatWorkBeenCreated(GreatWorkTypes eWork) const {
    for (const GreatWork & kWork : m_kGreatWorks.get()) {
        if (kWork.m_eType == eWork) return true;
    }
    return false;
}

// Linux XP2 RVA 0x29786b0
bool Culture::CanAddGreatWorkToTile(PlayerTypes eOwningPlayer,
                                    GreatPersonIndividualTypes eGreatPerson, PlotCoord kCoord) const {
    if (!CanAddGreatWork(eGreatPerson)) return false;
    bool bCanAddGreatWork = true;
    const Map::Plot::Instance * pkPlot = Context::Globals::GetMap()->GetPlot(kCoord);
    if (pkPlot) {
        const Map::Plot::CityAttributes & kAttrib = pkPlot->GetCityAttributes();
        const PlayerTypes ePlayer = kAttrib.GetPlayer();
        if (ePlayer != static_cast<PlayerTypes>(-1) && ePlayer == eOwningPlayer) {
            const Player::Instance & kPlayer = Context::Globals::GetPlayer(ePlayer);
            const Player::Cities & kCities = kPlayer.GetCities();
            City::Instance * pkCity = kCities.Find(kAttrib.GetOwningCity().GetID());
            if (pkCity) bCanAddGreatWork = pkCity->GetBuildings().CanAddGreatWorkToBuilding(eGreatPerson, kCoord);
        }
    }
    return bCanAddGreatWork;
}

// Linux XP2 RVA 0x2978860
void Culture::AddGreatWorkToTile(const Unit::Instance * pkUnit,
                                 GreatPersonIndividualTypes eGreatPerson, PlotCoord kCoord) {
    if (!CanAddGreatWorkToTile(pkUnit->GetOwner(), eGreatPerson, kCoord)) return;
    const Map::Plot::Instance * pkPlot = Context::Globals::GetMap()->GetPlot(kCoord);
    if (!pkPlot) return;
    const Map::Plot::CityAttributes & kAttrib = pkPlot->GetCityAttributes();
    const PlayerTypes ePlayer = kAttrib.GetPlayer();
    if (ePlayer == static_cast<PlayerTypes>(-1)) return;
    if (pkUnit->GetOwner() != ePlayer) return;
    City::Instance * pkCity = Context::Globals::GetPlayer(ePlayer).GetCities().Find(kAttrib.GetOwningCity().GetID());
    if (!pkCity) return;
    BuildingTypes eBuilding;
    const GreatWorkTypes eWork = pkCity->EditBuildings().AddGreatWorkToBuilding(
        eGreatPerson, kCoord, eBuilding);
    GreatWork kWork(eWork, ePlayer, pkUnit->GetName());
    m_kGreatWorks.edit().push_back(kWork);
    pkCity->GetBuildings().CheckForThemedBuilding(eBuilding);
    const int iIndex = static_cast<int>(m_kGreatWorks.edit().size()) - 1;
    Reporting::Event::Send(0x1a71e9f0, pkUnit->GetComponentID(),
                           pkCity->GetLocation(), static_cast<int>(eBuilding), iIndex);
}

// Linux XP2 RVA 0x2978a70
GreatWorkTypes Culture::AddRelic(City::Instance * pkCity, BuildingTypes eBuilding, int iSlot,
                                 RelicSource eRelicSource) {
    Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
        Context::Globals::GetGame(), &Game::Instance::GetRandNum);
    Utilities::WeightedVector<int, 30> aRelics;
    const Definition::GreatWorkCollection & greatWorks = Definitions::GetGreatWorkDefinitions();
    const Definition::GreatWork_MODECollection & greatWorksMODE = Definitions::GetGreatWork_MODEDefinitions();
    const Player::Governors & kPlayerGovernors = Player::Governors::Get(pkCity->GetOwner());

    for (Definition::GreatWork * const & pWork : greatWorks) {
        if (Definition::Utility::NameToGreatWorkObjectType(
                static_cast<int>(pWork->GetGreatWorkObjectTypeHash())) != GREATWORKOBJECT_RELIC) continue;
        if (HasGreatWorkBeenCreated(static_cast<GreatWorkTypes>(pWork->GetCollectionIndex()))) continue;
        const Definition::GreatWork_MODE * const greatWorksMODEdef =
            greatWorksMODE.Find(pWork->GetGreatWorkTypeHash());
        if (greatWorksMODEdef) {
            const Definition::Governor * const kGovernor = Definitions::GetGovernorDefinitions().Find(
                greatWorksMODEdef->GetRequiredGovernorHash());
            if (kGovernor) {
                if (eRelicSource != RelicSource::RELIC_SOURCE_GOVERNOR) continue;
                if (!kPlayerGovernors.HasGovernor(static_cast<GovernorTypes>(kGovernor->GetCollectionIndex()))) continue;
                aRelics.push_back(static_cast<int>(pWork->GetCollectionIndex()), 1);
                continue;
            }
        }
        if (eRelicSource == RelicSource::RELIC_SOURCE_GOVERNOR) continue;
        aRelics.push_back(static_cast<int>(pWork->GetCollectionIndex()), 1);
    }

    if (aRelics.size() <= 0) return static_cast<GreatWorkTypes>(-1);
    int iChoice = aRelics.ChooseAtRandom(&fcn, "Choosing a Relic");

    const GreatWorkTypes eGreatWork = static_cast<GreatWorkTypes>(iChoice);
    String::Basic sString;
    switch (eRelicSource) {
    case RelicSource::RELIC_SOURCE_RELIGIOUS_UNIT:
        sString = "LOC_RELIGION_MARTYRED_APOSTLE";
        break;
    case RelicSource::RELIC_SOURCE_TRIBAL_VILLAGE:
        sString = "LOC_RELIC_TRIBAL_VILLAGE";
        break;
    case RelicSource::RELIC_SOURCE_CITY_STATE:
        sString = "LOC_RELIC_CITY_STATE";
        break;
    case RelicSource::RELIC_SOURCE_NATURAL_WONDER:
        sString = "LOC_NATURAL_WONDER_NAME";
        break;
    case RelicSource::RELIC_SOURCE_GOVERNOR: {
        const Definition::GreatWork * const greatWorkInfo =
            Definitions::GetGreatWorkDefinitions().At(static_cast<uint>(eGreatWork));
        if (greatWorkInfo) {
            sString = "LOC_RELIC_GOVERNOR";
            const Definition::GreatWork_MODE * const greatWorksMODEdef =
                greatWorksMODE.Find(greatWorkInfo->GetGreatWorkTypeHash());
            if (greatWorksMODEdef) {
                const Definition::Governor * const kGovernor = Definitions::GetGovernorDefinitions().Find(
                    greatWorksMODEdef->GetRequiredGovernorHash());
                sString = kGovernor->GetName();
            }
        }
        break;
    }
    default:
        break;
    }

    GreatWork kWork(eGreatWork, pkCity->GetOwner(), sString);
    m_kGreatWorks.edit().push_back(kWork);
    GreatWorkListIndex iIndex = static_cast<GreatWorkListIndex>(m_kGreatWorks.edit().size() - 1);
    pkCity->EditBuildings().AddGreatWorkToSlot(iIndex, eBuilding, iSlot);
    Game::Signals & gameSignals = Context::Globals::GetGame()->GetSignals();
    gameSignals.OnRelicReceived.Dispatch(pkCity->GetOwner(), eGreatWork);

    const Definition::GreatWorkCollection & kWorks = Definitions::GetGreatWorkDefinitions();
    const auto & kBuildings = Definitions::GetBuildingDefinitions();
    Data::TypedVariantVectorMap kVarMap;
    kVarMap.SetVariant(0xa8154907, pkCity->GetLocation().x);
    kVarMap.SetVariant(0xdf127991, pkCity->GetLocation().y);
    kVarMap.SetVariant(0x7e902faf, static_cast<int>(eBuilding));
    kVarMap.SetVariant(0x8f3d7aef, static_cast<int>(iIndex));

    Localization::String szSummary;
    szSummary = static_cast<const Localization::String &>(
        Localization::Lookup("LOC_NOTIFICATION_RELIC_CREATED_SUMMARY"));
    szSummary << kWorks.At(static_cast<uint>(eGreatWork))->GetName();
    szSummary << kBuildings.At(static_cast<uint>(eBuilding))->GetName();
    szSummary << pkCity->GetName();

    Localization::String szMessage;
    szMessage = static_cast<const Localization::String &>(
        Localization::Lookup("LOC_NOTIFICATION_RELIC_CREATED_MESSAGE"));
    Reporting::Notification::Send(pkCity->GetOwner(), 0xae278cfa,
                                  szMessage, szSummary, kVarMap);
    return eGreatWork;
}

// Linux XP2 RVA 0x29790f0
int Culture::AddArtifactToArchaeologist(Unit::Instance * pkUnit, bool bActingPlayer,
                                        GreatWorkTypes eGreatWorkType) {
    if (eGreatWorkType != static_cast<GreatWorkTypes>(-1)) {
        GreatWork kWork;
        kWork.m_eType = eGreatWorkType;
        kWork.m_iTurnCreated = Game::Instance::Get().GetCurrentGameTurn();
        const Map::Plot::Instance * pkPlot = pkUnit->GetPlot();
        int iArtifactIndex = Archaeology::Get().GetObjectAtPlot(pkPlot->GetIndex());
        const eastl::vector<ArchaeologicalRecord, eastl::allocator> & kList =
            Archaeology::Get().GetArchaeologyList();
        if (iArtifactIndex >= 0 && iArtifactIndex < static_cast<int>(kList.size())) {
            if (bActingPlayer)
                kWork.m_ePlayer = kList[static_cast<uint>(iArtifactIndex)].m_eActingPlayerID;
            else
                kWork.m_ePlayer = kList[static_cast<uint>(iArtifactIndex)].m_eTargetPlayerID;
            kWork.m_szGreatPersonName = pkUnit->GetName();
            m_kGreatWorks.edit().push_back(kWork);
            pkUnit->EditArchaeology().SetArtifactIndex(iArtifactIndex);
            pkUnit->EditArchaeology().SetGreatWorkIndex(
                static_cast<GreatWorkListIndex>(m_kGreatWorks.edit().size() - 1));
            return static_cast<int>(m_kGreatWorks.edit().size()) - 1;
        }
    }
    return -1;
}

// Linux XP2 RVA 0x2979270
void Culture::AddArtifactToBuilding(Unit::Instance * pkUnit) {
    Player::Instance & kPlayer = Context::Globals::GetPlayer(pkUnit->GetOwner());
    GreatWorkListIndex iGreatWorkIndex = pkUnit->GetArchaeology().GetGreatWorkIndex();
    const GreatWorkList & kList = GetGreatWorks();
    if (static_cast<int>(iGreatWorkIndex) < 0 ||
        static_cast<int>(iGreatWorkIndex) >= static_cast<int>(kList.size())) return;
    GreatWorkTypes eGreatWork = kList[static_cast<uint>(iGreatWorkIndex)].m_eType;
    const Definition::GreatWork * const pGreatWorkInfo =
        Definitions::GetGreatWorkDefinitions().At(static_cast<uint>(eGreatWork));
    if (pGreatWorkInfo && HeroesManager::Edit().TryAddHeroArtifactToBuilding(pkUnit)) return;
    BuildingTypes eBuilding = pkUnit->GetArchaeology().GetHomeBuilding();
    IDType kCityID = pkUnit->GetArchaeology().GetHomeCityID();
    City::Instance * pkCity = kPlayer.GetCities().Find(kCityID);
    int iFreeSlot = pkCity->GetBuildings().GetFreeSlot(eBuilding);
    if (iFreeSlot < 0) return;
    pkCity->EditBuildings().AddGreatWorkToSlot(iGreatWorkIndex, eBuilding, iFreeSlot);
    Reporting::Event::Send(0x1a71e9f0, pkUnit->GetComponentID(),
                           pkCity->GetLocation(), static_cast<int>(eBuilding),
                           static_cast<int>(iGreatWorkIndex));
}

// Linux XP2 RVA 0x29793c0
GreatWorkTypes Culture::GetFreeGreatWorkForSlot(GreatPersonIndividualTypes eGreatPerson,
                                                GreatWorkSlotTypes eSlot, GreatWorkObjectTypes eObject) const {
    const Definition::DefinitionCollectionWithTypeIndex<Definition::GreatWork> & greatWorks =
        Definitions::GetGreatWorkDefinitions();
    const Definition::DefinitionCollectionWithTypeIndex<Definition::GreatPersonIndividual> & greatPeople =
        Definitions::GetGreatPersonIndividualDefinitions();
    for (Definition::GreatWork * const & pWork : greatWorks) {
        if (HasGreatWorkBeenCreated(static_cast<GreatWorkTypes>(pWork->GetCollectionIndex()))) continue;
        if (!pWork->GetGreatPersonIndividualType()) continue;
        if (Utilities::MakeHash(pWork->GetGreatPersonIndividualType()) != greatPeople.At(static_cast<uint>(eGreatPerson))
                ->GetGreatPersonIndividualTypeHash()) continue;
        const GreatWorkObjectTypes eObjectType = Definition::Utility::NameToGreatWorkObjectType(
            static_cast<int>(pWork->GetGreatWorkObjectTypeHash()));
        if (IsValidObjectForSlot(eSlot, eObjectType)) {
            return static_cast<GreatWorkTypes>(pWork->GetCollectionIndex());
        }
    }
    return static_cast<GreatWorkTypes>(-1);
}

// Linux XP2 RVA 0x29794b0
bool Culture::IsValidObjectForSlot(GreatWorkSlotTypes eSlot, GreatWorkObjectTypes eObject) const {
    const Definition::DefinitionCollection<Definition::GreatWork_ValidSubType> & validSlots =
        Definitions::GetGreatWork_ValidSubTypeDefinitions();
    for (Definition::GreatWork_ValidSubType * const & kValidObject : validSlots) {
        if (Definition::Utility::NameToGreatWorkSlotType(
                static_cast<int>(kValidObject->GetGreatWorkSlotTypeHash())) == eSlot &&
            Definition::Utility::NameToGreatWorkObjectType(
                static_cast<int>(kValidObject->GetGreatWorkObjectTypeHash())) == eObject) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2979530
void Culture::SetGreatWorkPlayer(int iIndex, PlayerTypes ePlayer) {
    m_kGreatWorks.edit()[static_cast<uint>(iIndex)].m_ePlayer = ePlayer;
}

// Linux XP2 RVA 0x2977a90
void Culture::Reset() {
    ClearCivics();
}

// Linux XP2 RVA 0x29772c0
const GameCore::Game::Culture & Culture::Get() {
    return *static_cast<const Culture*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x29772e0
GameCore::Game::Culture & Culture::Edit() {
    return *static_cast<Culture*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2977300
void Culture::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x2977a60
void Culture::Uninitialize() {
    m_kGreatWorks.edit().clear();
    ClearCivics();
}

} // namespace GameCore::Game

namespace GameCore {
GreatWorkSlotTypes GREATWORKSLOT_ART;
GreatWorkSlotTypes GREATWORKSLOT_ARTIFACT;
GreatWorkSlotTypes GREATWORKSLOT_CATHEDRAL;
GreatWorkSlotTypes GREATWORKSLOT_MUSIC;
GreatWorkSlotTypes GREATWORKSLOT_PALACE;
GreatWorkSlotTypes GREATWORKSLOT_RELIC;
GreatWorkSlotTypes GREATWORKSLOT_WRITING;
GreatWorkSlotTypes GREATWORKSLOT_HERO;
GreatWorkSlotTypes GREATWORKSLOT_PRODUCT;
GreatWorkObjectTypes GREATWORKOBJECT_SCULPTURE;
GreatWorkObjectTypes GREATWORKOBJECT_PORTRAIT;
GreatWorkObjectTypes GREATWORKOBJECT_LANDSCAPE;
GreatWorkObjectTypes GREATWORKOBJECT_RELIGIOUS;
GreatWorkObjectTypes GREATWORKOBJECT_ARTIFACT;
GreatWorkObjectTypes GREATWORKOBJECT_WRITING;
GreatWorkObjectTypes GREATWORKOBJECT_MUSIC;
GreatWorkObjectTypes GREATWORKOBJECT_RELIC;
GreatWorkObjectTypes GREATWORKOBJECT_HERO;
GreatWorkObjectTypes GREATWORKOBJECT_PRODUCT;
} // namespace GameCore

namespace GameCore::Game {

// Linux XP2 RVA 0x29778d0
void Culture::Initialize(Game::IInstance* parent) {
    m_pkParent = parent;
    m_kGreatWorks.edit().clear();
    GREATWORKSLOT_ART = Types::GetIndex(GreatWorkSlotTypes::HASH_GREATWORKSLOT_ART);
    GREATWORKSLOT_ARTIFACT = Types::GetIndex(GreatWorkSlotTypes::HASH_GREATWORKSLOT_ARTIFACT);
    GREATWORKSLOT_CATHEDRAL = Types::GetIndex(GreatWorkSlotTypes::HASH_GREATWORKSLOT_CATHEDRAL);
    GREATWORKSLOT_MUSIC = Types::GetIndex(GreatWorkSlotTypes::HASH_GREATWORKSLOT_MUSIC);
    GREATWORKSLOT_PALACE = Types::GetIndex(GreatWorkSlotTypes::HASH_GREATWORKSLOT_PALACE);
    GREATWORKSLOT_RELIC = Types::GetIndex(GreatWorkSlotTypes::HASH_GREATWORKSLOT_RELIC);
    GREATWORKSLOT_WRITING = Types::GetIndex(GreatWorkSlotTypes::HASH_GREATWORKSLOT_WRITING);
    GREATWORKSLOT_HERO = Types::GetIndex(GreatWorkSlotTypes::HASH_GREATWORKSLOT_HERO);
    GREATWORKSLOT_PRODUCT = Types::GetIndex(GreatWorkSlotTypes::HASH_GREATWORKSLOT_PRODUCT);
    GREATWORKOBJECT_SCULPTURE = Types::GetIndex(GreatWorkObjectTypes::HASH_GREATWORKOBJECT_SCULPTURE);
    GREATWORKOBJECT_PORTRAIT = Types::GetIndex(GreatWorkObjectTypes::HASH_GREATWORKOBJECT_PORTRAIT);
    GREATWORKOBJECT_LANDSCAPE = Types::GetIndex(GreatWorkObjectTypes::HASH_GREATWORKOBJECT_LANDSCAPE);
    GREATWORKOBJECT_RELIGIOUS = Types::GetIndex(GreatWorkObjectTypes::HASH_GREATWORKOBJECT_RELIGIOUS);
    GREATWORKOBJECT_ARTIFACT = Types::GetIndex(GreatWorkObjectTypes::HASH_GREATWORKOBJECT_ARTIFACT);
    GREATWORKOBJECT_WRITING = Types::GetIndex(GreatWorkObjectTypes::HASH_GREATWORKOBJECT_WRITING);
    GREATWORKOBJECT_MUSIC = Types::GetIndex(GreatWorkObjectTypes::HASH_GREATWORKOBJECT_MUSIC);
    GREATWORKOBJECT_RELIC = Types::GetIndex(GreatWorkObjectTypes::HASH_GREATWORKOBJECT_RELIC);
    GREATWORKOBJECT_HERO = Types::GetIndex(GreatWorkObjectTypes::HASH_GREATWORKOBJECT_HERO);
    GREATWORKOBJECT_PRODUCT = Types::GetIndex(GreatWorkObjectTypes::HASH_GREATWORKOBJECT_PRODUCT);
}

// Linux XP2 RVA 0x2977160
void Culture::ValidateCivics() {
    const auto& definitions = Definitions::GetCivicDefinitions();
    auto nodesEnd = eastl::remove_if(m_vCivicNodes.edit().begin(), m_vCivicNodes.edit().end(),
        // Linux XP2 RVA 0x297a1d0
        [&definitions](CivicNode& node) {
            return !definitions.Find(static_cast<unsigned>(node.GetType()));
        });
    m_vCivicNodes.edit().erase(nodesEnd, m_vCivicNodes.edit().end());
    auto activeEnd = eastl::remove_if(m_vActiveCivics.edit().begin(), m_vActiveCivics.edit().end(),
        // Linux XP2 RVA 0x297a290
        [&definitions](CivicTypes type) {
            return !definitions.Find(static_cast<unsigned>(type));
        });
    m_vActiveCivics.edit().erase(activeEnd, m_vActiveCivics.edit().end());
    for (auto& node : m_vCivicNodes.edit()) {
        auto& prerequisites = node.m_vPrereqs;
        auto end = eastl::remove_if(prerequisites.begin(), prerequisites.end(),
            // Linux XP2 RVA 0x297a350
            [&definitions](CivicTypes type) {
                return !definitions.Find(static_cast<unsigned>(type));
            });
        prerequisites.erase(end, prerequisites.end());
    }
}

} // namespace GameCore::Game

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Game {
Culture::~Culture() = default;
}

namespace GameCore::Game {

int Culture::FindOrAddGreatWork(GreatWorkTypes eGreatWorkType) {
    int i;
    for (i = 0; i < static_cast<int>(m_kGreatWorks.get().size()); ++i) {
        if (m_kGreatWorks.get()[static_cast<uint>(i)].m_eType == eGreatWorkType) return i;
    }
    GreatWork kWork;
    kWork.m_eType = eGreatWorkType;
    kWork.m_iTurnCreated = Game::Instance::Get().GetCurrentGameTurn();
    m_kGreatWorks.edit().push_back(kWork);
    return static_cast<int>(m_kGreatWorks.edit().size()) - 1;
}

} // namespace GameCore::Game

// Linux XP2 RVA 0x2979870
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::GreatWork & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2979820
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::CivicNode & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Game {

// Linux XP2 RVA 0x2977130
void Culture::ClearCivics() {
    m_vCivicNodes.edit().clear();
    m_vActiveCivics.edit().clear();
}

// Linux XP2 RVA 0x2977450
void CivicNode::AddPrereq(GameCore::CivicTypes ePrereq) {
    const auto found = eastl::find_if(m_vPrereqs.begin(), m_vPrereqs.end(),
        [ePrereq](GameCore::CivicTypes value) { return value == ePrereq; });
    if (!found || found == m_vPrereqs.end()) m_vPrereqs.push_back(ePrereq);
}

// Linux XP2 RVA 0x2977500
AutoVariableString CivicNode::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_eType = %i, m_bActive = %i, m_xCost = %d",
        m_eType, m_bActive, m_xCost.AsFloat());
    text += ", m_vPrereqs = ";
    AutoVariable::toStringVec(text, m_vPrereqs);
    return text;
}

// Linux XP2 RVA 0x2977600
AutoVariableString GreatWork::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_eType = %i, m_ePlayer = %i, m_iTurnCreated = %i, m_szGreatPersonName = %s",
        m_eType, m_ePlayer, m_iTurnCreated, m_szGreatPersonName.c_str());
    return text;
}

// Linux XP2 RVA 0x2977aa0
void Culture::InitializeNewGame() {
    BuildCivics();
}

// Linux XP2 RVA 0x29782e0
void Culture::InitializePostLoad() {
    if (m_vActiveCivics.get().empty() || m_vCivicNodes.get().empty()) BuildCivics();
}

} // namespace GameCore::Game
