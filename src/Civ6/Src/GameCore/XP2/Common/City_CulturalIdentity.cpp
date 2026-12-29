#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include <climits>
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include <algorithm>
#include <cmath>
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Trade.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_LoyaltyLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_RebellionTag.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Initializer.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Lists.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Placement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "WIP/ASL.Shared/Public/Emu/MSVC/ASL.MSVCXhash2012.h"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_map"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_set"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/CircumCircleFuncPtr.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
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
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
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

namespace Serialization {

static const int CurrentVersion = 14;

// Linux XP2 RVA 0x2872120
OStream& operator<<(OStream& stream, const GameCore::City::PlayerIdentityPresence& value) {
    stream << CurrentVersion;
    stream << value.ePlayer;
    stream << value.xIdentityTotal;
    stream << value.bRejectedCity;
    return stream;
}

// Linux XP2 RVA 0x2872170
IStream& operator>>(IStream& stream, GameCore::City::PlayerIdentityPresence& value) {
    int version;
    stream >> version;
    stream >> value.ePlayer;
    if (version < 6) {
        int oldIdentity;
        GameCore::FixedPoint oldPressure;
        stream >> oldIdentity;
        stream >> oldPressure;
        value.xIdentityTotal = oldIdentity * 20;
    } else {
        stream >> value.xIdentityTotal;
    }
    ReadVersioned(stream, value.bRejectedCity, version, 14, false);
    return stream;
}

// Linux XP2 RVA 0x2872220
OStream& operator<<(OStream& stream, const GameCore::City::CulturalIdentity& value) {
    stream << CurrentVersion;
    stream << value.m_xLoyalty;
    stream << value.m_xLastLoyaltyChange;
    stream << value.m_aIdentitiesPresent;
    stream << value.m_eConversionOutcome;
    stream << value.m_iTurnsToConversion;
    stream << value.m_eTransferTo;
    stream << value.m_xIdentityPressureFromAges;
    stream << value.m_xIdentityPressureFromGovernorOnDomestic;
    stream << value.m_xIdentityPressureFromGovernorOnForeign;
    stream << value.m_xIdentityPressureFromModifiers;
    stream << value.m_iTurnLastNotifiedLosingCulturalIdentity;
    stream << value.m_eMartialLawTarget;
    stream << value.m_iAlwaysLoyalFlagCount;
    stream << value.m_xIdentityPerTurnFromModifiers;
    stream << value.m_eLoyaltyLevel;
    stream << value.m_xExtraIdentityPerTurnPerCitizen;
    return stream;
}

// Linux XP2 RVA 0x2872340
IStream& operator>>(IStream& stream, GameCore::City::CulturalIdentity& value) {
    int version;
    stream >> version;
    ReadVersioned(stream, value.m_xLoyalty, version, 6, 100);
    ReadVersioned(stream, value.m_xLastLoyaltyChange, version, 11, 0);
    stream >> value.m_aIdentitiesPresent;
    ReadVersioned(stream, value.m_eConversionOutcome, version, 2, static_cast<GameCore::IdentityConversionOutcome>(0));
    ReadVersioned(stream, value.m_iTurnsToConversion, version, 2, -1);
    ReadVersioned(stream, value.m_eTransferTo, version, 5, static_cast<GameCore::PlayerTypes>(-1));
    ReadVersioned(stream, value.m_xIdentityPressureFromAges, version, 3, 0);
    ReadVersioned(stream, value.m_xIdentityPressureFromGovernorOnDomestic, version, 9, 0);
    ReadVersioned(stream, value.m_xIdentityPressureFromGovernorOnForeign, version, 9, 0);
    ReadVersioned(stream, value.m_xIdentityPressureFromModifiers, version, 6, 0);
    ReadVersioned(stream, value.m_iTurnLastNotifiedLosingCulturalIdentity, version, 4, INT_MIN);
    ReadVersioned(stream, value.m_eMartialLawTarget, version, 7, static_cast<GameCore::PlayerTypes>(-1));
    ReadVersioned(stream, value.m_iAlwaysLoyalFlagCount, version, 8, 0);
    ReadVersioned(stream, value.m_xIdentityPerTurnFromModifiers, version, 10, 0);
    ReadVersioned(stream, value.m_eLoyaltyLevel, version, 12, static_cast<GameCore::LoyaltyLevels>(-1));
    ReadVersioned(stream, value.m_xExtraIdentityPerTurnPerCitizen, version, 13, 0);
    return stream;
}

} // namespace Serialization

template const GameCore::PlayerTypes& FAutoVariable<GameCore::PlayerTypes, GameCore::City::Instance>::get() const;

namespace GameCore::City {

// Linux XP2 RVA 0x2872f00
void CulturalIdentity::DoCityCreated() {
    RecalculateConversionTrends();
}

// Linux XP2 RVA 0x28737b0
void CulturalIdentity::DoCityUnitChanged() {
    RecalculateConversionTrends();
}

// Linux XP2 RVA 0x28737c0
void CulturalIdentity::DoCityKept() {
    RecalculateConversionTrends();
}

// Linux XP2 RVA 0x28737d0
void CulturalIdentity::DoGovernorChanged() {
    RecalculateConversionTrends();
}

// Linux XP2 RVA 0x2876320
void CulturalIdentity::ChangeExtraIdentityPerTurnPerCitizen(GameCore::FixedPoint xDelta) {
    m_xExtraIdentityPerTurnPerCitizen += xDelta;
}

// Linux XP2 RVA 0x28775e0
void CulturalIdentity::ChangeIdentityPressureFromAges(GameCore::FixedPoint xChange) {
    m_xIdentityPressureFromAges += xChange;
}

// Linux XP2 RVA 0x2877650
void CulturalIdentity::ChangeIdentityPressureFromModifiers(GameCore::FixedPoint xChange) {
    m_xIdentityPressureFromModifiers += xChange;
}

// Linux XP2 RVA 0x28734c0
void CulturalIdentity::ResetAccumulatedIdentity() {
    m_aIdentitiesPresent.edit().clear();
}

// Linux XP2 RVA 0x2877ea0
void CulturalIdentity::ChangeCountAlwaysLoyalFlags(int iDelta) {
    m_iAlwaysLoyalFlagCount += iDelta;
    RecalculateConversionTrends();
}

// Linux XP2 RVA 0x2875f30
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromOriginalOwnership() const {
    if (Context::Globals::GetPlayer(GetCity().GetOwner()).IsFreeCities()) return FixedPoint(Context::Globals::GetParameters()->IDENTITY_PER_TURN_FROM_ORIGINAL_OWNER_ON_FREE_CITY());
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2875f80
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromOwnershipBeforeOccupation() const {
    if (Context::Globals::GetPlayer(GetCity().GetOwner()).IsFreeCities()) return FixedPoint(Context::Globals::GetParameters()->IDENTITY_PER_TURN_FROM_OWNER_BEFORE_OCCUPATION_ON_FREE_CITY());
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2875eb0
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromFreeCities(GameCore::PlayerTypes eCityPlayer, GameCore::PlotCoord kCityLocation) {
    if (Context::Globals::GetPlayer(eCityPlayer).IsFreeCities()) return FixedPoint(Context::Globals::GetParameters()->IDENTITY_PER_TURN_FROM_FREE_CITIES());
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2875ef0
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromCityStates(GameCore::PlayerTypes eCityPlayer, GameCore::PlotCoord kCityLocation) {
    if (Context::Globals::GetPlayer(eCityPlayer).IsMinor()) return FixedPoint(Context::Globals::GetParameters()->IDENTITY_PER_TURN_FROM_CITY_STATES());
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2872620
CulturalIdentity::CulturalIdentity()
    : m_syncArchive(*this, "City::CulturalIdentity", AutoVariable::GetSyncManager()),
      m_xLoyalty("m_xLoyalty", m_syncArchive),
      m_xLastLoyaltyChange("m_xLastLoyaltyChange", m_syncArchive),
      m_aIdentitiesPresent("m_aIdentitiesPresent", m_syncArchive),
      m_xIdentityPressureFromAges("m_xIdentityPressureFromAges", m_syncArchive),
      m_xIdentityPressureFromGovernorOnDomestic("m_xIdentityPressureFromGovernorOnDomestic", m_syncArchive),
      m_xIdentityPressureFromGovernorOnForeign("m_xIdentityPressureFromGovernorOnForeign", m_syncArchive),
      m_xIdentityPressureFromModifiers("m_xIdentityPressureFromModifiers", m_syncArchive),
      m_iTurnLastNotifiedLosingCulturalIdentity("m_iTurnLastNotifiedLosingCulturalIdentity", m_syncArchive, INT_MIN, false),
      m_eTransferTo("m_eTransferTo", m_syncArchive, PlayerTypes(-1), false),
      m_eMartialLawTarget("m_eMartialLawTarget", m_syncArchive, PlayerTypes(-1), false),
      m_iAlwaysLoyalFlagCount("m_iAlwaysLoyalFlagCount", m_syncArchive, 0, false),
      m_xIdentityPerTurnFromModifiers("m_xIdentityPerTurnFromModifiers", m_syncArchive),
      m_eLoyaltyLevel("m_eLoyaltyLevel", m_syncArchive),
      m_xExtraIdentityPerTurnPerCitizen("m_xExtraIdentityPerTurnPerCitizen", m_syncArchive) {
    Initialize(nullptr);
}

// Linux XP2 RVA 0x2872bb0
void CulturalIdentity::Initialize(GameCore::City::Instance * pCity) {
    m_pCity = pCity;
    m_xLoyalty = FixedPoint(Context::Globals::GetParameters()->LOYALTY_START());
    m_xLastLoyaltyChange = FixedPoint(0);
    m_aIdentitiesPresent.edit().clear();
    m_xIdentityPressureFromAges = FixedPoint(0);
    m_xIdentityPressureFromGovernorOnDomestic = FixedPoint(0);
    m_xIdentityPressureFromGovernorOnForeign = FixedPoint(0);
    m_xIdentityPressureFromModifiers = FixedPoint(0);
    m_iTurnLastNotifiedLosingCulturalIdentity = INT_MIN;
    m_eTransferTo = PlayerTypes(-1);
    m_eMartialLawTarget = PlayerTypes(-1);
    m_iAlwaysLoyalFlagCount = 0;
    m_xIdentityPerTurnFromModifiers = FixedPoint(0);
    m_eLoyaltyLevel = LoyaltyLevels(-1);
    m_xExtraIdentityPerTurnPerCitizen = FixedPoint(0);

    ::String::Basic sLogHeader(
        "Turn, EventType, CityName, Owner, OwnerName, Pop, IdentityA, IdentityB, IdentityC, IdentityD, IdentityE");
    Context::Globals::GetLogging()->SetLogFileName(
        CULTURAL_IDENTITY_LOGGING, L"Cultural_Identity.csv", 0, sLogHeader.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(CULTURAL_IDENTITY_LOGGING, true);
}

// Linux XP2 RVA 0x2873560
void CulturalIdentity::HandleLogging(::String::Basic sEventType) {
    const auto& kPlayer = Context::Globals::GetPlayer(m_pCity->GetOwner());
    auto* log = Context::Globals::GetLogging()->GetLogFile(CULTURAL_IDENTITY_LOGGING);
    if (log && log->IsEnabled()) {
        log->Message("%d, %s, %s, %d, %s, %d, %s, %s, %s, %s, %s",
            Context::Globals::GetGame()->GetCurrentGameTurn(), sEventType.c_str(),
            m_pCity->GetName(), static_cast<int>(m_pCity->GetOwner()), kPlayer.GetName(),
            m_pCity->GetPopulation(), GetLogIdentity(0).c_str(), GetLogIdentity(1).c_str(),
            GetLogIdentity(2).c_str(), GetLogIdentity(3).c_str(), GetLogIdentity(4).c_str());
    }
}

// Linux XP2 RVA 0x2877ee0
::String::Basic CulturalIdentity::GetLogIdentity(uint iIndex) {
    ::String::Basic sIdentityString("");
    if (iIndex < m_aIdentitiesPresent.get().size()) {
        const auto& kIdentity = m_aIdentitiesPresent.get()[iIndex];
        sIdentityString.Format("Player:%d Total:%d", static_cast<int>(kIdentity.ePlayer),
                               kIdentity.xIdentityTotal.AsInt());
    } else {
        sIdentityString = "NULL";
    }
    return sIdentityString;
}

// Linux XP2 RVA 0x28734e0
void CulturalIdentity::BeginMartialLaw(GameCore::PlayerTypes eResistingPlayer) {
    if (eResistingPlayer != PlayerTypes::NO_PLAYER &&
        eResistingPlayer != GetCity().GetOwner() &&
        Context::Globals::GetPlayerManager().IsMajor(eResistingPlayer))
        m_eMartialLawTarget = eResistingPlayer;
}

// Linux XP2 RVA 0x2872f10
void CulturalIdentity::RecalculateConversionTrends() {
    const GameCore::IdentityConversionOutcome eOldConversionOutcome = m_eConversionOutcome;
    const int iOldTurnsToConversion = m_iTurnsToConversion;
    if (IsAlwaysFullyLoyal()) {
        m_eConversionOutcome = GameCore::IdentityConversionOutcome::STABLE;
        m_iTurnsToConversion = -1;
    } else {
        const FixedPoint xLoyaltyChange = CalculateLoyaltyPerTurn();
        if (xLoyaltyChange > FixedPoint(0)) {
            m_eConversionOutcome = GameCore::IdentityConversionOutcome::GAINING_LOYALTY;
            FixedPoint xDistanceToMax =
                FixedPoint(Context::Globals::GetParameters()->LOYALTY_MAXIMUM()) - GetLoyalty();
            m_iTurnsToConversion = (xDistanceToMax / xLoyaltyChange).Abs().Ceil();
        } else if (xLoyaltyChange < FixedPoint(0)) {
            m_eConversionOutcome = GameCore::IdentityConversionOutcome::LOSING_LOYALTY;
            FixedPoint xDistanceToMin = GetLoyalty();
            m_iTurnsToConversion = (xDistanceToMin / xLoyaltyChange).Abs().Ceil();
        } else {
            m_eConversionOutcome = GameCore::IdentityConversionOutcome::STABLE;
            m_iTurnsToConversion = -1;
        }
    }
    if ((eOldConversionOutcome != m_eConversionOutcome || iOldTurnsToConversion != m_iTurnsToConversion) &&
        GetLoyalty() > FixedPoint(0)) {
        GameCore::Reporting::Event::Send(
            0x0242e68c, GetCity().GetComponentID(),
            static_cast<int>(m_eConversionOutcome));
    }
}

// Linux XP2 RVA 0x28763c0
void CulturalIdentity::ChangeIdentityPerTurnFromModifiers(GameCore::FixedPoint xDelta) {
    m_xIdentityPerTurnFromModifiers += xDelta;
    GameCore::Reporting::Event::Send(
        0x312df0f6, GetCity().GetComponentID(),
        static_cast<int>(m_eConversionOutcome));
}

// Linux XP2 RVA 0x28757c0
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromOwnership(
    GameCore::PlayerTypes eCityPlayer, GameCore::PlotCoord kCityLocation) {
    FixedPoint xIdentityPerTurn(0);
    const GameCore::City::Instance* pkCity = GameCore::City::CManager::GetCityAt(kCityLocation);
    if (pkCity && pkCity->GetOwner() == eCityPlayer) {
        if (pkCity->IsCapital()) {
            xIdentityPerTurn += FixedPoint(Context::Globals::GetParameters()
                ->OWNERSHIP_IDENTITY_PRESSURE_FROM_CAPITAL_TO_DOMESTIC_CITY());
        } else {
            xIdentityPerTurn += FixedPoint(Context::Globals::GetParameters()
                ->OWNERSHIP_IDENTITY_PRESSURE_FROM_CITY_TO_DOMESTIC_CITY());
        }
    } else {
        xIdentityPerTurn += FixedPoint(Context::Globals::GetParameters()
            ->OWNERSHIP_IDENTITY_PRESSURE_FROM_CITY_TO_DOMESTIC_CITY());
    }
    return xIdentityPerTurn;
}

// Linux XP2 RVA 0x2875860
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromMartialLaw() const {
    FixedPoint xIdentityPerTurn(0);
    if (m_pCity->IsOccupied(false)) {
        for (const unsigned int& districtId : m_pCity->GetDistricts()) {
            const GameCore::District::Instance*const district =
                m_pCity->GetDistricts().GetDistrictByID(districtId);
            if (district && district->IsDefensible() && district->HasGarrisonedUnit()) {
                xIdentityPerTurn += FixedPoint(Context::Globals::GetParameters()->IDENTITY_PER_TURN_FROM_MARTIAL_LAW());
                xIdentityPerTurn += FixedPoint(Context::Globals::GetPlayer(m_pCity->GetOwner())
                    .GetCulturalIdentity().GetMartialLawModifier());
                return xIdentityPerTurn;
            }
        }
    }
    return xIdentityPerTurn;
}

// Linux XP2 RVA 0x2875980
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromOccupation() const {
    FixedPoint xIdentityPerTurn(0);
    if (m_pCity->GetOwner() != m_pCity->GetOriginalOwner()
        && GameCore::Player::Manager::GetInstance().IsAlive(m_pCity->GetOriginalOwner())) {
        const GameCore::Player::Diplomacy& diplomacy =
            Context::Globals::GetPlayer(m_pCity->GetOriginalOwner()).GetDiplomacy();
        xIdentityPerTurn = diplomacy.GetGrievancesFromPlayer(m_pCity->GetOwner());
        xIdentityPerTurn *= FixedPoint(
            static_cast<float>(Context::Globals::GetParameters()->IDENTITY_PER_TURN_FROM_OCCUPATION_MULTIPLIER()) /
            1000.0f);
        xIdentityPerTurn = std::max(xIdentityPerTurn,
            FixedPoint(Context::Globals::GetParameters()->IDENTITY_PER_TURN_FROM_OCCUPATION_MIN()));
        xIdentityPerTurn = std::min(xIdentityPerTurn,
            FixedPoint(Context::Globals::GetParameters()->IDENTITY_PER_TURN_FROM_OCCUPATION_MAX()));
    }
    return -xIdentityPerTurn;
}

// Linux XP2 RVA 0x2875ae0
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromStarvation() const {
    if (Context::Globals::GetPlayer(GetCity().GetOwner()).IsFreeCities()) return FixedPoint(0);
    FixedPoint xIdentityPerTurn(0);
    if (m_pCity->GetGrowth().GetTurnsUntilStarvation() != -1) {
        xIdentityPerTurn += FixedPoint(Context::Globals::GetParameters()->IDENTITY_PER_TURN_FROM_STARVATION());
    }
    return xIdentityPerTurn;
}

// Linux XP2 RVA 0x2875c80
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromGovernor() const {
    const GameCore::Player::Instance& kCityOwner = Context::Globals::GetPlayer(m_pCity->GetOwner());
    const GameCore::Player::Governors& kPlayerGovernors = GameCore::Player::Governors::Get(kCityOwner);
    const GameCore::Governor::Instance* pkGovernor = kPlayerGovernors.GetAssignedGovernor(m_pCity);
    return pkGovernor ? FixedPoint(pkGovernor->GetIdentityPressure()) : FixedPoint(0);
}

// Linux XP2 RVA 0x2875ce0
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromHappiness() const {
    const GameCore::Player::Instance& kCityOwner = Context::Globals::GetPlayer(GetCity().GetOwner());
    if (kCityOwner.IsFreeCities()) return FixedPoint(0);
    const GameCore::HappinessTypes eHappiness = GetCity().GetGrowth().GetHappiness();
    return FixedPoint(GameCore::Rules::Economic::Get().GetHappinessIdentityPerTurnChange(eHappiness));
}

// Linux XP2 RVA 0x2875d60
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromReligion() const {
    FixedPoint xIdentityPerTurn(0);
    const GameCore::Player::Instance& kCityOwner =
        Context::Globals::GetPlayer(GetCity().GetOwner());
    GameCore::ReligionTypes eCityOwnerFoundedReligion =
        kCityOwner.GetReligion().GetReligionTypeCreated();
    if (static_cast<unsigned int>(eCityOwnerFoundedReligion) + 1u > 1u) {
        GameCore::ReligionTypes eCityReligion = GetCity().GetReligion().GetMajorityReligion();
        if (static_cast<unsigned int>(eCityReligion) + 1u > 1u) {
            if (eCityOwnerFoundedReligion == eCityReligion)
                xIdentityPerTurn += FixedPoint(
                    Context::Globals::GetParameters()->IDENTITY_PER_TURN_FROM_RELIGION_MATCHING_FOUNDED());
            else
                xIdentityPerTurn += FixedPoint(
                    Context::Globals::GetParameters()->IDENTITY_PER_TURN_FROM_RELIGION_MISMATCHING_FOUNDED());
        }
    }
    return xIdentityPerTurn;
}

// Linux XP2 RVA 0x2875e20
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromInfluenceTokens() const {
    FixedPoint xIdentityPerTurn(0);
    if (!GetCity().IsCityState()) return xIdentityPerTurn;
    const int iIdentityPerToken =
        Context::Globals::GetParameters()->IDENTITY_PER_TURN_FROM_HIGHEST_INFLUENCE_TOKENS_PER_TOKEN();
    if (iIdentityPerToken) {
        const GameCore::Player::Instance& kCityOwner =
            Context::Globals::GetPlayer(GetCity().GetOwner());
        xIdentityPerTurn += FixedPoint(iIdentityPerToken * kCityOwner.GetInfluence().GetMostTokensReceived());
    }
    return xIdentityPerTurn;
}

// Linux XP2 RVA 0x2875fd0
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromCapitalRadius(
    GameCore::PlayerTypes eCityPlayer, GameCore::PlotCoord kCityLocation,
    GameCore::PlayerTypes eIdentityPlayer) {
    const GameCore::Player::Instance& kIdentityPlayer = Context::Globals::GetPlayer(eIdentityPlayer);
    const GameCore::City::Instance* pkCapital = kIdentityPlayer.GetCities().GetCapitalCity();
    const GameCore::Map::Instance* pkMap = Context::Globals::GetMap();
    FixedPoint xIdentityPerTurn(0);
    if (pkMap && kCityLocation.IsValid() && pkCapital) {
        int iDistanceFromCapital = pkMap->GetPlotDistance(kCityLocation, pkCapital->GetLocation());
        int iMaxDistance = kIdentityPlayer.GetCulturalIdentity().GetCapitalPressureRadius();
        if (iDistanceFromCapital <=
            Context::Globals::GetParameters()->CAPITAL_IDENTITY_PRESSURE_TILE_RADIUS_MINIMUM()) {
            xIdentityPerTurn += FixedPoint(
                Context::Globals::GetParameters()->CAPITAL_IDENTITY_PRESSURE_MAXIMUM());
        } else if (iDistanceFromCapital <= iMaxDistance && iMaxDistance > 0) {
            FixedPoint xRatioOfMaxDistance = FixedPoint(iDistanceFromCapital) / FixedPoint(iMaxDistance);
            FixedPoint xRatioOfCapitalProximity = FixedPoint(1) - xRatioOfMaxDistance;
            xIdentityPerTurn += xRatioOfCapitalProximity *
                FixedPoint(Context::Globals::GetParameters()->CAPITAL_IDENTITY_PRESSURE_MAXIMUM());
            xIdentityPerTurn =
                FixedPoint(Context::Globals::GetParameters()->CAPITAL_IDENTITY_PRESSURE_MINIMUM()) >
                        xIdentityPerTurn
                    ? FixedPoint(Context::Globals::GetParameters()->CAPITAL_IDENTITY_PRESSURE_MINIMUM())
                    : xIdentityPerTurn;
        }
    }
    return xIdentityPerTurn;
}

// Linux XP2 RVA 0x28772b0
GameCore::FixedPoint CulturalIdentity::GetIdentityPressureFromPopulation(
    GameCore::PlayerTypes eToPlayer, GameCore::PlotCoord kToLocation) const {
    if (!kToLocation.IsValid()) return FixedPoint(0);
    const GameCore::Map::Instance*const pkMap = Context::Globals::GetMap();
    if (!pkMap) return FixedPoint(0);
    FixedPoint xPressure(0);
    int iPopulation = GetCity().GetPopulation();
    if (iPopulation > 0) {
        int iGreatWorkPopulation = 0;
        const int iLoyaltyFromGreatWorksCitizen = GetCity().GetCulture().GetLoyaltyFromGreatWorksCitizen();
        if (iLoyaltyFromGreatWorksCitizen > 0) {
            int iNumGreatWorks = GetCity().GetBuildings().GetNumGreatWorks(GameCore::GreatWorkObjectTypes(-1));
            iGreatWorkPopulation = GetCity().GetCulture().GetLoyaltyFromGreatWorksCitizen() * iNumGreatWorks;
        }
        xPressure = GetIdentityPerTurnPerCitizen() * FixedPoint(iPopulation + iGreatWorkPopulation);
        const GameCore::Map::Plot::Instance*const pkToPlot = pkMap->GetPlot(kToLocation);
        if (pkToPlot) {
            GameCore::PlayerTypes ePlotOwner = pkToPlot->GetOwner();
            if (ePlotOwner != PlayerTypes::NO_PLAYER && ePlotOwner != GetCity().GetOwner() &&
                Context::Globals::GetPlayer(GetCity().GetOwner()).GetCulture().IsDominantOver(ePlotOwner)) {
                const FixedPoint xCultDominanceMod(
                    100 + Context::Globals::GetParameters()->CITIZEN_IDENTITY_PRESSURE_MOD_CULTURAL_DOMINANCE());
                xPressure = xPressure.ScaleByPercentage(xCultDominanceMod, nullptr);
            }
        }
    }
    if (xPressure > FixedPoint(0)) {
        const FixedPoint xDistance(pkMap->GetPlotDistance(GetCity().GetLocation(), kToLocation));
        const FixedPoint xMaxDistance(
            Context::Globals::GetParameters()->CITIZEN_IDENTITY_PRESSURE_RADIUS_CUTOFF());
        if (xDistance <= xMaxDistance && xMaxDistance != FixedPoint(0)) {
            xPressure *= (xMaxDistance - xDistance) / xMaxDistance;
            if (xPressure > FixedPoint(0)) return xPressure;
        }
    }
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2874770
bool CulturalIdentity::IsAlwaysFullyLoyal() const {
    return m_iAlwaysLoyalFlagCount.get() > 0 ||
        IsAlwaysFullyLoyalAtLocation(GetCity().GetOwner(), GetCity().GetLocation(), GetCity().GetOriginalOwner());
}

// Linux XP2 RVA 0x2876e40
bool CulturalIdentity::IsAlwaysFullyLoyalAtLocation(GameCore::PlayerTypes eCityPlayer,
    GameCore::PlotCoord kCityLocation, GameCore::PlayerTypes eCityOriginalOwner) {
    if (eCityPlayer != PlayerTypes::NO_PLAYER && eCityPlayer == eCityOriginalOwner) {
        const GameCore::Player::Instance& kCityPlayer = Context::Globals::GetPlayer(eCityPlayer);
        if (kCityPlayer.GetCulturalIdentity().IsAlwaysLoyalCoastalHomeContinent()) {
            const GameCore::Map::IInstance* pkMap = Context::Globals::GetMap();
            if (!pkMap) return false;
            const GameCore::Map::Plot::Instance* const pkCityPlot = pkMap->GetPlot(kCityLocation);
            if (pkCityPlot && pkCityPlot->IsCoastalLand(-1)) {
                const GameCore::ContinentTypes eCityContinent = pkCityPlot->GetContinentType();
                if (eCityContinent == kCityPlayer.GetCities().GetHomeContinent()) return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x28771b0
GameCore::FixedPoint CulturalIdentity::GetIdentityPressureFromOwnership(GameCore::PlayerTypes eToPlayer) const {
    if (eToPlayer == PlayerTypes::NO_PLAYER) return FixedPoint(0);
    FixedPoint xPressure(0);
    const bool bForeignIdentity = eToPlayer != GetCity().GetOwner();
    if (bForeignIdentity) {
        if (GetCity().IsCapital())
            xPressure += FixedPoint(Context::Globals::GetParameters()->OWNERSHIP_IDENTITY_PRESSURE_FROM_CAPITAL_TO_FOREIGN_CITY());
        else
            xPressure += FixedPoint(Context::Globals::GetParameters()->OWNERSHIP_IDENTITY_PRESSURE_FROM_CITY_TO_FOREIGN_CITY());
    } else {
        if (GetCity().IsCapital())
            xPressure += FixedPoint(Context::Globals::GetParameters()->OWNERSHIP_IDENTITY_PRESSURE_FROM_CAPITAL_TO_DOMESTIC_CITY());
        else
            xPressure += FixedPoint(Context::Globals::GetParameters()->OWNERSHIP_IDENTITY_PRESSURE_FROM_CITY_TO_DOMESTIC_CITY());
    }
    return (xPressure < FixedPoint(0) ? FixedPoint(0) : xPressure);
}

// Linux XP2 RVA 0x28770a0
bool CulturalIdentity::CanIgnoreIdentityPressureFromPlayer(GameCore::PlayerTypes eCityPlayer,
    GameCore::PlayerTypes eIdentityPlayer) {
    if (eCityPlayer != PlayerTypes::NO_PLAYER && eIdentityPlayer != PlayerTypes::NO_PLAYER &&
        eCityPlayer != eIdentityPlayer) {
        const GameCore::AllianceTypes eAllianceCultural =
            GameCore::Types::GetIndex(GameCore::AllianceTypes::ALLIANCE_CULTURAL);
        const GameCore::PlayerTypes eCityCulturalAlly = Context::Globals::GetPlayerManager()
            .GetPlayer(eCityPlayer).GetDiplomacy().GetPlayerWithAllianceType(eAllianceCultural);
        if (eCityCulturalAlly == eIdentityPlayer) return true;
        const GameCore::Player::Governors& kCityPlayerGovernors = GameCore::Player::Governors::Get(eCityPlayer);
        for (const GameCore::Governor::Instance& kGovernor : kCityPlayerGovernors) {
            if (kGovernor.GetIgnoreIdentityPressure() &&
                kGovernor.GetAssignedCityID().GetPlayer() == eIdentityPlayer) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x28761b0
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnPerCitizen() const {
    const GameCore::Player::Instance& rPlayer = Context::Globals::GetPlayer(GetCity().GetOwner());
    FixedPoint xIdentity = rPlayer.GetCulturalIdentity().GetCivWideLoyaltyPerCivilian();
    if (rPlayer.GetCities().GetCapitalCity()) {
        xIdentity -= rPlayer.GetCities().GetCapitalCity()
            ->GetCulturalIdentity().GetExtraIdentityPerTurnPerCitizen();
        xIdentity += m_xExtraIdentityPerTurnPerCitizen.get();
    }
    if (GetCity().IsCapital())
        xIdentity += FixedPoint(Context::Globals::GetParameters()->CITIZEN_IDENTITY_PRESSURE_CAPITAL());
    GameCore::ProjectTypes eProductionProject =
        GetCity().GetBuildQueue().GetCurrentProductionProject();
    if (eProductionProject != GameCore::ProjectTypes::NO_PROJECT) {
        const GameCore::Definition::Project*const pkProjectInfo =
            GameCore::Definitions::GetProjectDefinitions().At(static_cast<uint32_t>(eProductionProject));
        if (pkProjectInfo) {
            const GameCore::Definition::Project_XP1*const pkProjectInfoXP1 =
                GameCore::Definitions::GetProject_XP1Definitions().Find(pkProjectInfo->GetProjectTypeHash());
            if (pkProjectInfoXP1 && pkProjectInfoXP1->GetIdentityPerCitizenChange() != 0.0f)
                xIdentity += FixedPoint(pkProjectInfoXP1->GetIdentityPerCitizenChange());
        }
    }
    return xIdentity;
}

// Linux XP2 RVA 0x2874ab0
GameCore::LoyaltyLevels CulturalIdentity::GetLoyaltyLevel() const {
    const FixedPoint xLoyalty = GetLoyalty();
    const int iLoyalty = xLoyalty.AsInt();
    GameCore::LoyaltyLevels eLoyaltyLevel = GameCore::LoyaltyLevels::NO_LOYALTY_LEVEL;
    const auto& loyaltyLevels = GameCore::Definitions::GetLoyaltyLevelDefinitions();
    for (const GameCore::Definition::LoyaltyLevel*const pkLoyaltyInfo : loyaltyLevels) {
        if (pkLoyaltyInfo && iLoyalty <= pkLoyaltyInfo->GetLoyaltyMax() &&
            iLoyalty >= pkLoyaltyInfo->GetLoyaltyMin()) {
            eLoyaltyLevel = static_cast<GameCore::LoyaltyLevels>(pkLoyaltyInfo->GetCollectionIndex());
            break;
        }
    }
    return eLoyaltyLevel;
}

// Linux XP2 RVA 0x2874960
GameCore::FixedPoint CulturalIdentity::CalculateLoyaltyPerTurn() const {
    FixedPoint xLoyaltyPerTurn(0);
    const GameCore::Player::IDList& alivePlayers = Context::Globals::GetPlayerManager().GetAliveIDs();
    for (GameCore::PlayerTypes eIdentityPlayer : alivePlayers) {
        const FixedPoint xIdentityStrength = CalculateIdentityPerTurn(eIdentityPlayer);
        if (xIdentityStrength != FixedPoint(0)) {
            if (eIdentityPlayer == GetCity().GetOwner())
                xLoyaltyPerTurn += xIdentityStrength;
            else
                xLoyaltyPerTurn -= xIdentityStrength;
        }
    }
    xLoyaltyPerTurn += GetLoyaltyPerTurnFromIdentityPressureRatio(
        GetCity().GetOwner(), GetCity().GetLocation(), GetCity().GetLiberator(), nullptr, false, false);
    return xLoyaltyPerTurn;
}

// Linux XP2 RVA 0x28752f0
GameCore::FixedPoint CulturalIdentity::CalculateIdentityPerTurn(GameCore::PlayerTypes eIdentityPlayer) const {
    if (eIdentityPlayer == PlayerTypes::NO_PLAYER ||
        !Context::Globals::GetPlayer(eIdentityPlayer).IsAlive()) return FixedPoint(0);

    FixedPoint xIdentityPerTurn(0);
    if (GetCity().GetOwner() == eIdentityPlayer) {
        xIdentityPerTurn += GetIdentityPerTurnFromOwnership(
            GetCity().GetOwner(), GetCity().GetLocation());
        xIdentityPerTurn += GetIdentityPerTurnFromMartialLaw();
        xIdentityPerTurn += GetIdentityPerTurnFromOccupation();
        xIdentityPerTurn += GetIdentityPerTurnFromStarvation();
        xIdentityPerTurn += GetIdentityPerTurnFromTradeRoutes();
        xIdentityPerTurn += GetIdentityPerTurnFromGovernor();
        xIdentityPerTurn += GetIdentityPerTurnFromHappiness();
        xIdentityPerTurn += GetIdentityPerTurnFromReligion();
        xIdentityPerTurn += GetIdentityPerTurnFromInfluenceTokens();
        xIdentityPerTurn += GetIdentityPerTurnFromModifiers();
        xIdentityPerTurn += GetIdentityPerTurnFromFreeCities(
            GetCity().GetOwner(), GetCity().GetLocation());
        xIdentityPerTurn += GetIdentityPerTurnFromCityStates(
            GetCity().GetOwner(), GetCity().GetLocation());
    }
    if (GetCity().GetOriginalOwner() == eIdentityPlayer)
        xIdentityPerTurn += GetIdentityPerTurnFromOriginalOwnership();
    if (GetCity().GetOwnerBeforeOccupation() == eIdentityPlayer)
        xIdentityPerTurn += GetIdentityPerTurnFromOwnershipBeforeOccupation();
    xIdentityPerTurn += GetIdentityPerTurnFromCapitalRadius(
        GetCity().GetOwner(), GetCity().GetLocation(), eIdentityPlayer);
    xIdentityPerTurn += GetIdentityPerTurnFromNearbyGovernors(
        GetCity().GetOwner(), GetCity().GetLocation(), eIdentityPlayer,
        GetCity().GetLiberator(), nullptr);
    xIdentityPerTurn += GetIdentityPerTurnFromNearbyGreatWorks(
        GetCity().GetOwner(), GetCity().GetLocation(), eIdentityPlayer,
        GetCity().GetLiberator(), nullptr);
    xIdentityPerTurn += GetIdentityPerTurnFromNearbyWonders(
        GetCity().GetOwner(), GetCity().GetLocation(), eIdentityPlayer,
        GetCity().GetLiberator(), nullptr);
    return xIdentityPerTurn;
}

// Linux XP2 RVA 0x28747e0
void CulturalIdentity::ChangeLoyalty(GameCore::FixedPoint xLoyaltyChange) {
    if (xLoyaltyChange != FixedPoint(0)) {
        m_xLoyalty += xLoyaltyChange;
        m_xLastLoyaltyChange = xLoyaltyChange;
        if (m_xLoyalty.get() >=
            FixedPoint(Context::Globals::GetParameters()->LOYALTY_MAXIMUM()))
            m_xLoyalty = FixedPoint(Context::Globals::GetParameters()->LOYALTY_MAXIMUM());
        if (m_xLoyalty.get() <= FixedPoint(0)) {
            m_xLoyalty = FixedPoint(0);
            m_eTransferTo = GetPotentialTransferPlayer();
        } else {
            m_eTransferTo = PlayerTypes::NO_PLAYER;
        }
        if (GameCore::Game::Instance* pkGame = Context::Globals::EditGame())
            pkGame->GetSignals().OnCityLoyaltyScoreChanged.Dispatch(m_pCity);
        GameCore::Reporting::Event::Send(
            0x89de2474, m_pCity->GetComponentID());
        RecalculateConversionTrends();
    }
}

// Linux XP2 RVA 0x28730f0
void CulturalIdentity::DoCityTransferred(
    const GameCore::City::PlayerIdentityPresenceList& kIdentitiesBeforeTransfer,
    GameCore::PlayerTypes eOwnerBeforeTransfer, GameCore::CityTransferTypes eTransferType,
    GameCore::FixedPoint xLoyaltyBeforeTransfer) {
    m_eTransferTo = PlayerTypes::NO_PLAYER;
    ResetAccumulatedIdentity();
    const auto& kCityOwner = Context::Globals::GetPlayer(GetCity().GetOwner());
    switch (eTransferType) {
    case CityTransferTypes::BY_GIFT:
        if (kCityOwner.IsFreeCities()) {
            m_aIdentitiesPresent = kIdentitiesBeforeTransfer;
            m_xLoyalty = FixedPoint(Context::Globals::GetParameters()->LOYALTY_START());
        } else {
            m_xLoyalty = xLoyaltyBeforeTransfer;
        }
        break;
    case CityTransferTypes::BY_COMBAT:
        if (GetCity().GetOwner() == GetCity().GetOriginalOwner())
            m_xLoyalty = FixedPoint(Context::Globals::GetParameters()->LOYALTY_AFTER_TRANSFERRED_BY_COMBAT_ORIGINAL_OWNER());
        else if (GetCity().GetOwner() == GetCity().GetOwnerBeforeOccupation())
            m_xLoyalty = FixedPoint(Context::Globals::GetParameters()->LOYALTY_AFTER_TRANSFERRED_BY_COMBAT_OWNER_BEFORE_OCCUPATION());
        else
            m_xLoyalty = FixedPoint(Context::Globals::GetParameters()->LOYALTY_AFTER_TRANSFERRED_BY_COMBAT());
        break;
    case CityTransferTypes::BY_LIBERATION:
        m_xLoyalty = FixedPoint(Context::Globals::GetParameters()->LOYALTY_AFTER_TRANSFERRED_BY_LIBERATION());
        break;
    case CityTransferTypes::BY_CULTURAL_IDENTITY:
        m_aIdentitiesPresent = kIdentitiesBeforeTransfer;
        m_xLoyalty = FixedPoint(Context::Globals::GetParameters()->LOYALTY_AFTER_TRANSFERRED_BY_CULTURAL_IDENTITY());
        break;
    default:
        m_xLoyalty = FixedPoint(Context::Globals::GetParameters()->LOYALTY_START());
        break;
    }

    if (eTransferType == CityTransferTypes::BY_COMBAT &&
        Context::Globals::GetPlayerManager().IsMajor(eOwnerBeforeTransfer) &&
        Context::Globals::GetPlayerManager().IsAlive(eOwnerBeforeTransfer))
        BeginMartialLaw(eOwnerBeforeTransfer);
    else if (IsMartialLaw())
        EndMartialLaw();

    auto& kPlayerManager = Player::Manager::GetInstance();
    if (eTransferType == CityTransferTypes::BY_CULTURAL_IDENTITY)
        Rules::Placement::Get().ExpelFromCity(m_pCity->GetComponentID(), Player::Diplomacy::ExpelReason::CULTURE_FLIP);
    Context::Globals::GetPlayer(m_pCity->GetOwner());
    const auto playerList = kPlayerManager.GetAliveMajorIDs();
    GameCore::PlotCoord kLocation = m_pCity->GetLocation();
    for (auto eOtherPlayer : playerList) {
        if (m_pCity->GetOwner() == eOtherPlayer) continue;
        auto& kOtherPlayer = Context::Globals::GetPlayer(eOtherPlayer);
        kOtherPlayer.EditDiplomacy().ExpelFromTile(Player::Diplomacy::ExpelReason::TRANSFER, kLocation, nullptr);
    }
    RecalculateConversionTrends();
    if (eTransferType == CityTransferTypes::BY_COMBAT)
        HandleLogging("City Captured");
    else
        HandleLogging("City Transferred");
}

// Linux XP2 RVA 0x28737e0
void CulturalIdentity::DoTurnActivate() {
    const GameCore::PlayerTypes eCityOwner = GetCity().GetOwner();
    const GameCore::Player::Instance& kCityOwner = Context::Globals::GetPlayer(eCityOwner);
    if (kCityOwner.IsFreeCities()) {
        GameCore::City::CityIdentityPressureList kCityIdentityPressures;
        GetLoyaltyPerTurnFromIdentityPressureRatio(eCityOwner, GetCity().GetLocation(),
            GetCity().GetLiberator(), &kCityIdentityPressures, false, false);
        for (const GameCore::City::CityIdentityPressure& kPressure : kCityIdentityPressures)
            ChangeAccumulatedIdentity(kPressure.kCityID.GetOwner(), kPressure.GetIdentityPressureTotal());
        GameCore::City::GovernorIdentityPressureList kGovernorIdentityPressures;
        GetIdentityPerTurnFromNearbyGovernors(eCityOwner, GetCity().GetLocation(), PlayerTypes::NO_PLAYER,
            GetCity().GetLiberator(), &kGovernorIdentityPressures);
        for (const GameCore::City::GovernorIdentityPressure& kPressure : kGovernorIdentityPressures)
            ChangeAccumulatedIdentity(kPressure.eGovernorOwner, kPressure.xIdentityPressureFromGovernor);
        GameCore::City::GreatWorkIdentityPressureList kGreatWorkIdentityPressures;
        GetIdentityPerTurnFromNearbyGreatWorks(eCityOwner, GetCity().GetLocation(), PlayerTypes::NO_PLAYER,
            GetCity().GetLiberator(), &kGreatWorkIdentityPressures);
        for (const GameCore::City::GreatWorkIdentityPressure& kPressure : kGreatWorkIdentityPressures)
            ChangeAccumulatedIdentity(kPressure.eGreatWorkOwner, kPressure.xIdentityPressureFromGreatWork);
        GameCore::City::WonderIdentityPressureList kWonderIdentityPressures;
        GetIdentityPerTurnFromNearbyWonders(eCityOwner, GetCity().GetLocation(), PlayerTypes::NO_PLAYER,
            GetCity().GetLiberator(), &kWonderIdentityPressures);
        for (const GameCore::City::WonderIdentityPressure& kPressure : kWonderIdentityPressures)
            ChangeAccumulatedIdentity(kPressure.eWonderOwner, kPressure.xIdentityPressureFromWonder);
    }
    FixedPoint xLoyaltyChange(0);
    const FixedPoint xPreviousLoyalty = GetLoyalty();
    const GameCore::IdentityConversionOutcome ePreviousOutcome = m_eConversionOutcome;
    if (IsAlwaysFullyLoyal()) {
        xLoyaltyChange =
            FixedPoint(Context::Globals::GetParameters()->LOYALTY_MAXIMUM()) - GetLoyalty();
        ChangeLoyalty(xLoyaltyChange);
        m_eConversionOutcome = GameCore::IdentityConversionOutcome::STABLE;
        m_iTurnsToConversion = -1;
    } else {
        xLoyaltyChange = CalculateLoyaltyPerTurn();
        ChangeLoyalty(xLoyaltyChange);
        const GameCore::LoyaltyLevels eCurrentLoyaltyLevel = GetLoyaltyLevel();
        if (eCurrentLoyaltyLevel != m_eLoyaltyLevel.get()) m_eLoyaltyLevel = eCurrentLoyaltyLevel;
    }
    RecalculateConversionTrends();
    if (!(ePreviousOutcome != m_eConversionOutcome &&
          m_eConversionOutcome == GameCore::IdentityConversionOutcome::LOSING_LOYALTY)) {
        const FixedPoint xWarningThreshold(
            Context::Globals::GetParameters()->LOYALTY_MAXIMUM() / 4);
        if (!(xPreviousLoyalty > xWarningThreshold && GetLoyalty() <= xWarningThreshold)) return;
    }
    Localization::String szMessage = Localization::Lookup(
        "LOC_NOTIFICATION_CITY_LOSING_CULTURAL_IDENTITY_MESSAGE");
    Localization::String szSummary = Localization::Lookup(
        "LOC_NOTIFICATION_CITY_LOSING_CULTURAL_IDENTITY_SUMMARY");
    szSummary << m_pCity->GetName();
    GameCore::Reporting::Notification::Send(
        m_pCity->GetOwner(), 0x8d5c2ec4,
        m_pCity->GetComponentID(), szMessage, szSummary);
}

// Linux XP2 RVA 0x2874b60
GameCore::PlayerTypes CulturalIdentity::GetPotentialTransferPlayer() const {
    const GameCore::Player::Instance& kCityOwner =
        Context::Globals::GetPlayer(GetCity().GetOwner());
    if (kCityOwner.IsFreeCities()) {
        FixedPoint xHighestIdentityTotal(0);
        GameCore::PlayerTypes eHighestIdentityNonOwner = PlayerTypes::NO_PLAYER;
        for (const GameCore::City::PlayerIdentityPresence& kIdentity : m_aIdentitiesPresent.get()) {
            if (kIdentity.ePlayer != GetCity().GetOwner()) {
                if (kIdentity.xIdentityTotal > xHighestIdentityTotal) {
                    xHighestIdentityTotal = kIdentity.xIdentityTotal;
                    eHighestIdentityNonOwner = kIdentity.ePlayer;
                } else if (kIdentity.xIdentityTotal == xHighestIdentityTotal) {
                    eHighestIdentityNonOwner = PlayerTypes::NO_PLAYER;
                }
            }
        }
        return eHighestIdentityNonOwner;
    }

    GameCore::City::PlayerTotalIdentityPressureList xPlayers;
    xPlayers.reserve(Context::Globals::GetPlayerManager().GetAliveMajorsCount());
    for (GameCore::Player::Instance* const pPlayer :
         Context::Globals::GetPlayerManager().GetAliveMajors()) {
        if (!pPlayer) continue;
        GameCore::City::PlayerTotalIdentityPressure kPressure;
        kPressure.ePlayer = pPlayer->GetID();
        kPressure.xIdentityPressure = 0;
        xPlayers.push_back(kPressure);
    }

    GameCore::City::CityIdentityPressureList kCityIdentityPressures;
    const GameCore::PlayerTypes eCityOwner = GetCity().GetOwner();
    FixedPoint xIdentityStrengthTemp = GetLoyaltyPerTurnFromIdentityPressureRatio(
        eCityOwner, GetCity().GetLocation(), GetCity().GetLiberator(), &kCityIdentityPressures, false, false);
    for (const GameCore::City::CityIdentityPressure& kPressure : kCityIdentityPressures) {
        if (kPressure.kCityID.GetOwner() == PlayerTypes::NO_PLAYER) continue;
        for (GameCore::City::PlayerTotalIdentityPressure& kTotal : xPlayers)
            if (kPressure.kCityID.GetOwner() == kTotal.ePlayer)
                kTotal.xIdentityPressure += kPressure.GetIdentityPressureTotal();
    }
    GameCore::City::GovernorIdentityPressureList kGovernorIdentityPressures;
    (void)GetIdentityPerTurnFromNearbyGovernors(
        eCityOwner, GetCity().GetLocation(), PlayerTypes::NO_PLAYER, GetCity().GetLiberator(),
        &kGovernorIdentityPressures);
    for (const GameCore::City::GovernorIdentityPressure& kPressure : kGovernorIdentityPressures) {
        if (kPressure.eGovernorOwner == PlayerTypes::NO_PLAYER) continue;
        for (GameCore::City::PlayerTotalIdentityPressure& kTotal : xPlayers)
            if (kPressure.eGovernorOwner == kTotal.ePlayer)
                kTotal.xIdentityPressure += kPressure.xIdentityPressureFromGovernor;
    }
    GameCore::City::GreatWorkIdentityPressureList kGreatWorkIdentityPressures;
    (void)GetIdentityPerTurnFromNearbyGreatWorks(
        eCityOwner, GetCity().GetLocation(), PlayerTypes::NO_PLAYER, GetCity().GetLiberator(),
        &kGreatWorkIdentityPressures);
    for (const GameCore::City::GreatWorkIdentityPressure& kPressure : kGreatWorkIdentityPressures) {
        if (kPressure.eGreatWorkOwner == PlayerTypes::NO_PLAYER) continue;
        for (GameCore::City::PlayerTotalIdentityPressure& kTotal : xPlayers)
            if (kPressure.eGreatWorkOwner == kTotal.ePlayer)
                kTotal.xIdentityPressure += kPressure.xIdentityPressureFromGreatWork;
    }
    GameCore::City::WonderIdentityPressureList kWonderIdentityPressures;
    (void)GetIdentityPerTurnFromNearbyWonders(
        eCityOwner, GetCity().GetLocation(), PlayerTypes::NO_PLAYER, GetCity().GetLiberator(),
        &kWonderIdentityPressures);
    for (const GameCore::City::WonderIdentityPressure& kPressure : kWonderIdentityPressures) {
        if (kPressure.eWonderOwner == PlayerTypes::NO_PLAYER) continue;
        for (GameCore::City::PlayerTotalIdentityPressure& kTotal : xPlayers)
            if (kPressure.eWonderOwner == kTotal.ePlayer)
                kTotal.xIdentityPressure += kPressure.xIdentityPressureFromWonder;
    }

    FixedPoint xHighestIdentityStrength(0);
    GameCore::PlayerTypes eHighestIdentityNonOwner = PlayerTypes::NO_PLAYER;
    for (const GameCore::City::PlayerTotalIdentityPressure& kPressure : xPlayers) {
        if (kPressure.ePlayer == GetCity().GetOwner()) continue;
        if (kPressure.ePlayer == PlayerTypes::NO_PLAYER ||
            static_cast<int>(kPressure.ePlayer) > 63) continue;
        if (kPressure.xIdentityPressure > FixedPoint(0) &&
            kPressure.ePlayer != PlayerTypes::NO_PLAYER &&
            kPressure.xIdentityPressure > xHighestIdentityStrength) {
            xHighestIdentityStrength = kPressure.xIdentityPressure;
            eHighestIdentityNonOwner = kPressure.ePlayer;
        }
    }
    if (xHighestIdentityStrength > FixedPoint(0) &&
        eHighestIdentityNonOwner != PlayerTypes::NO_PLAYER) {
        const auto& kHighestIdentityPlayer = Context::Globals::GetPlayer(eHighestIdentityNonOwner);
        if (kHighestIdentityPlayer.GetCulturalIdentity().GetSkipFreeCityStep())
            return eHighestIdentityNonOwner;
    }
    const GameCore::Player::Manager& kPlayerManager = GameCore::Player::Manager::GetInstance();
    for (GameCore::PlayerTypes eFreeCitiesPlayer : kPlayerManager.GetAliveFreeCityIDs())
        return eFreeCitiesPlayer;
    return PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x2877900
int CulturalIdentity::SpawnRebelPartisans(
    int iRebellionLevel, const GameCore::Map::Plot::Instance* pkPlot) {
    const GameCore::Player::Instance& kCityOwner = Context::Globals::GetPlayer(GetCity().GetOwner());
    const GameCore::Player::Manager& kPlayerManager = GameCore::Player::Manager::GetInstance();
    const GameCore::Player::List& kBarbs = kPlayerManager.GetAliveBarbarians();
    if (kBarbs.size() == 0) return 0;

    GameCore::PlotCoord kLocation;
    if (pkPlot)
        kLocation = pkPlot->GetLocation();
    else
        kLocation = GetCity().GetLocation();

    int iUnitsSpawned = 0;
    const auto& kTags = GameCore::Definitions::GetUnit_RebellionTagDefinitions();
    for (GameCore::Definition::Unit_RebellionTag* const& kUnitTag : kTags) {
        if (kUnitTag->GetRebellionLevel() != iRebellionLevel) continue;
        for (int iI = 0; iI < kUnitTag->GetNumCreated(); ++iI) {
            ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>> desiredTags;
            desiredTags.push_back(GameCore::Utilities::MakeHash(kUnitTag->GetTag()));
            ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>> forbiddenTags;
            const char* szForbiddenTag = kUnitTag->GetForbiddenTag();
            if (szForbiddenTag)
                forbiddenTags.push_back(GameCore::Utilities::MakeHash(szForbiddenTag));
            forbiddenTags.push_back(GameCore::Utilities::MakeHash("UNITTYPE_MAJOR_CIV_ONLY"));

            const GameCore::UnitTypes eUnit =
                kCityOwner.GetGrandStrategicAI().GetUnitProduction().GetBestUnitWith(
                    desiredTags, forbiddenTags, kCityOwner.GetID());
            if (eUnit != GameCore::UnitTypes::NO_UNIT) {
                GameCore::Unit::Instance* pkUnit = GameCore::Unit::Manager::Edit().InitUnit(
                    kBarbs[0], eUnit, kLocation);
                GameCore::PlotCoord kNewCoord;
                const auto eResult = GameCore::Unit::Placement::IsValidLocation(
                    pkUnit, kLocation, 0x20, &kNewCoord, 4, {});
                if (static_cast<int>(eResult) == 2) {
                    GameCore::Unit::Placement::Set(pkUnit, kNewCoord, 0, 0);
                    pkUnit->FinishMoves();
                    Context::Globals::GetGame()->GetSignals().OnUnitInitialized.Dispatch(pkUnit, nullptr);
                    ++iUnitsSpawned;
                } else {
                    GameCore::Unit::Manager::Edit().Kill(
                        pkUnit, false, static_cast<GameCore::PlayerTypes>(-1));
                }
            }
        }
    }
    return iUnitsSpawned;
}

// Linux XP2 RVA 0x28743d0
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromNearbyGovernors(
    GameCore::PlayerTypes eCityPlayer, GameCore::PlotCoord kCityLocation,
    GameCore::PlayerTypes eIdentityPlayer, GameCore::PlayerTypes eCityLiberator,
    GameCore::City::GovernorIdentityPressureList* pkSourcesList) {
    if (pkSourcesList) pkSourcesList->clear();
    if (eCityPlayer == PlayerTypes::NO_PLAYER) return FixedPoint(0);
    const GameCore::Map::Instance* pkMap = Context::Globals::GetMap();
    const GameCore::City::Instance* pkCity = GameCore::City::CManager::GetCityAt(kCityLocation);
    // Linux XP2 RVA 0x2876440
    const auto calculate = [pkMap, pkCity, eCityPlayer, kCityLocation, eCityLiberator, pkSourcesList](
                               GameCore::PlayerTypes ePlayer) {
        FixedPoint xIdentityPerTurn(0);
        if (CanIgnoreIdentityPressureFromPlayer(eCityPlayer, ePlayer) || ePlayer == eCityLiberator)
            return xIdentityPerTurn;
        bool bCityRejectedByGovernorOwner = false;
        if (pkCity) {
            bCityRejectedByGovernorOwner =
                pkCity->GetCulturalIdentity().HasBeenRejectedByPlayer(ePlayer);
        }
        const GameCore::Player::GovernorList& kGovernorList =
            GameCore::Player::Governors::Get(ePlayer).GetGovernors();
        bool bOnceByCity = false;
        for (const GameCore::Governor::Instance& kGov : kGovernorList) {
            const GameCore::City::Instance* pkPlotCity = kGov.GetAssignedCity();
            if (pkPlotCity) {
                const GameCore::PlotCoord kCoord = pkPlotCity->GetLocation();
                if (pkMap->GetPlotDistance(kCoord, kCityLocation) <=
                        Context::Globals::GetParameters()->CITIZEN_IDENTITY_PRESSURE_RADIUS_CUTOFF()) {
                    const bool bTeammateGovernor = ePlayer != eCityPlayer &&
                        GameCore::Rules::Players::Get().AreOnSameTeam(eCityPlayer, ePlayer);
                    if (!bCityRejectedByGovernorOwner && !bTeammateGovernor) {
                        GameCore::City::GovernorIdentityPressure kPlotGovernorIdentityPressure;
                        kPlotGovernorIdentityPressure.kCityID = pkPlotCity->GetComponentID();
                        kPlotGovernorIdentityPressure.eGovernorOwner = ePlayer;
                        int iOncePerCity = 0;
                        if (!bOnceByCity) {
                            if (ePlayer == eCityPlayer) {
                                if (kGov.GetIdentityPressureDomesticOncePerCity() != 0) {
                                    iOncePerCity = kGov.GetIdentityPressureDomesticOncePerCity();
                                    bOnceByCity = true;
                                }
                            } else {
                                if (kGov.GetIdentityPressureForeignOncePerCity() != 0) {
                                    iOncePerCity = kGov.GetIdentityPressureForeignOncePerCity();
                                    bOnceByCity = true;
                                }
                            }
                        }
                        if (ePlayer == eCityPlayer)
                            kPlotGovernorIdentityPressure.xIdentityPressureFromGovernor =
                                iOncePerCity + kGov.GetIdentityPressureDomestic();
                        else
                            kPlotGovernorIdentityPressure.xIdentityPressureFromGovernor =
                                iOncePerCity + kGov.GetIdentityPressureForeign();
                        if (pkSourcesList) pkSourcesList->push_back(kPlotGovernorIdentityPressure);
                        xIdentityPerTurn += kPlotGovernorIdentityPressure.xIdentityPressureFromGovernor;
                    }
                }
            }
        }
        return xIdentityPerTurn;
    };
    FixedPoint xIdentityPerTurn(0);
    if (eIdentityPlayer != PlayerTypes::NO_PLAYER) {
        xIdentityPerTurn += calculate(eIdentityPlayer);
    } else {
        for (GameCore::PlayerTypes ePlayer : Context::Globals::GetPlayerManager().GetAliveIDs())
            xIdentityPerTurn += calculate(ePlayer);
    }
    return xIdentityPerTurn;
}

// Linux XP2 RVA 0x2874510
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromNearbyGreatWorks(
    GameCore::PlayerTypes eCityPlayer, GameCore::PlotCoord kCityLocation,
    GameCore::PlayerTypes eIdentityPlayer, GameCore::PlayerTypes eCityLiberator,
    GameCore::City::GreatWorkIdentityPressureList* pkSourcesList) {
    if (pkSourcesList) pkSourcesList->clear();
    if (eCityPlayer == PlayerTypes::NO_PLAYER) return FixedPoint(0);
    const GameCore::Map::Instance* pkMap = Context::Globals::GetMap();
    if (!pkMap) return FixedPoint(0);
    if (!kCityLocation.IsValid()) return FixedPoint(0);
    const auto calculate = [pkMap, eCityPlayer, kCityLocation, eCityLiberator, pkSourcesList](
                               GameCore::PlayerTypes ePlayer) {
        FixedPoint xIdentityPerTurn(0);
        if (CanIgnoreIdentityPressureFromPlayer(eCityPlayer, ePlayer) || ePlayer == eCityLiberator)
            return xIdentityPerTurn;
        const GameCore::Player::Instance& kPlayer = Context::Globals::GetPlayer(ePlayer);
        if (ePlayer != eCityPlayer && !kPlayer.GetDiplomacy().HasMet(eCityPlayer))
            return xIdentityPerTurn;
        const GameCore::Player::CulturalIdentity& kPlayerCulturalIdentity = kPlayer.GetCulturalIdentity();
        const FixedPoint xDomesticGreatWorkIdentity =
            kPlayerCulturalIdentity.GetDomesticIdentityPerTurnFromNearbyGreatWorks();
        const FixedPoint xForeignGreatWorkIdentity =
            kPlayerCulturalIdentity.GetForeignIdentityPerTurnFromNearbyGreatWorks();
        if (xDomesticGreatWorkIdentity != FixedPoint(0) || xForeignGreatWorkIdentity != FixedPoint(0)) {
            const GameCore::Player::Cities& kCityList = kPlayer.GetCities();
            for (const GameCore::City::Instance& kCity : kCityList) {
                const GameCore::PlotCoord kCoord = kCity.GetLocation();
                if (kCoord != kCityLocation) {
                    if (pkMap->GetPlotDistance(kCoord, kCityLocation) <=
                        Context::Globals::GetParameters()->CITIZEN_IDENTITY_GREAT_WORK_RADIUS_CUTOFF()) {
                        const bool bCityRejectedByGreatWorkOwner =
                            kCity.GetCulturalIdentity().HasBeenRejectedByPlayer(ePlayer);
                        bool bTeammateGreatWork = false;
                        if (ePlayer != eCityPlayer) {
                            bTeammateGreatWork =
                                GameCore::Rules::Players::Get().AreOnSameTeam(eCityPlayer, ePlayer);
                        }
                        if (!bCityRejectedByGreatWorkOwner && !bTeammateGreatWork) {
                            const int iNumGreatWorks =
                                kCity.GetBuildings().GetNumGreatWorks(GameCore::GreatWorkObjectTypes(-1));
                            if (iNumGreatWorks > 0) {
                                GameCore::City::GreatWorkIdentityPressure kPlotGreatWorkIdentityPressure;
                                kPlotGreatWorkIdentityPressure.kCityID = kCity.GetComponentID();
                                kPlotGreatWorkIdentityPressure.eGreatWorkOwner = ePlayer;
                                if (ePlayer == eCityPlayer) {
                                    kPlotGreatWorkIdentityPressure.xIdentityPressureFromGreatWork =
                                        xDomesticGreatWorkIdentity * FixedPoint(iNumGreatWorks);
                                } else {
                                    kPlotGreatWorkIdentityPressure.xIdentityPressureFromGreatWork =
                                        xForeignGreatWorkIdentity * FixedPoint(iNumGreatWorks);
                                }
                                if (pkSourcesList) pkSourcesList->push_back(kPlotGreatWorkIdentityPressure);
                                xIdentityPerTurn +=
                                    kPlotGreatWorkIdentityPressure.xIdentityPressureFromGreatWork;
                            }
                        }
                    }
                }
            }
        }
        return xIdentityPerTurn;
    };
    FixedPoint xIdentityPerTurn(0);
    if (eIdentityPlayer != PlayerTypes::NO_PLAYER) {
        xIdentityPerTurn += calculate(eIdentityPlayer);
    } else {
        for (GameCore::PlayerTypes ePlayer : Context::Globals::GetPlayerManager().GetAliveIDs())
            xIdentityPerTurn += calculate(ePlayer);
    }
    return xIdentityPerTurn;
}

// Linux XP2 RVA 0x28777d0
GameCore::FixedPoint CulturalIdentity::GetAccumulatedIdentityPercent(GameCore::PlayerTypes ePlayer) const {
    FixedPoint xPlayerAccumulatedIdentity(0);
    FixedPoint xAllAccumulatedIdentity(0);
    for (const PlayerIdentityPresence& kIdentityPresent : m_aIdentitiesPresent.get()) {
        if (kIdentityPresent.ePlayer == ePlayer)
            xPlayerAccumulatedIdentity += kIdentityPresent.xIdentityTotal;
        xAllAccumulatedIdentity += kIdentityPresent.xIdentityTotal;
    }
    FixedPoint xPercent(0);
    if (xAllAccumulatedIdentity > FixedPoint(0))
        xPercent = xPlayerAccumulatedIdentity / xAllAccumulatedIdentity * FixedPoint(100);
    return xPercent;
}

// Linux XP2 RVA 0x2874280
void CulturalIdentity::ChangeAccumulatedIdentity(GameCore::PlayerTypes ePlayer, GameCore::FixedPoint xIdentityChange) {
    const GameCore::Player::Instance& kCityOwner = Context::Globals::GetPlayer(GetCity().GetOwner());
    if (!kCityOwner.IsFreeCities() || !Context::Globals::GetPlayer(ePlayer).IsMajor()) return;
    auto it = eastl::find_if(m_aIdentitiesPresent.edit().begin(), m_aIdentitiesPresent.edit().end(),
        [ePlayer](const PlayerIdentityPresence& identity) {
        return identity.ePlayer == ePlayer;
    });
    if (it && it != m_aIdentitiesPresent.get().end()) {
        if (!it->bRejectedCity) {
            it->xIdentityTotal += xIdentityChange;
            if (it->xIdentityTotal < FixedPoint(0)) it->xIdentityTotal = 0;
        }
    } else if (xIdentityChange > FixedPoint(0)) {
        PlayerIdentityPresence kNewPlayerIdentity;
        kNewPlayerIdentity.ePlayer = ePlayer;
        kNewPlayerIdentity.xIdentityTotal = xIdentityChange;
        kNewPlayerIdentity.bRejectedCity = false;
        m_aIdentitiesPresent.edit().push_back(kNewPlayerIdentity);
    }
}

// Linux XP2 RVA 0x2877d90
void CulturalIdentity::DoRejectedByPlayer(GameCore::PlayerTypes ePlayer) {
    auto it = eastl::find_if(m_aIdentitiesPresent.edit().begin(), m_aIdentitiesPresent.edit().end(),
        [ePlayer](const PlayerIdentityPresence& identity) {
        return identity.ePlayer == ePlayer;
    });
    if (!it || it == m_aIdentitiesPresent.get().end()) {
        PlayerIdentityPresence kNewPlayerIdentity;
        kNewPlayerIdentity.ePlayer = ePlayer;
        kNewPlayerIdentity.xIdentityTotal = 0;
        kNewPlayerIdentity.bRejectedCity = true;
        m_aIdentitiesPresent.edit().push_back(kNewPlayerIdentity);
    } else {
        it->xIdentityTotal = 0;
        it->bRejectedCity = true;
    }
    RecalculateConversionTrends();
}

// Linux XP2 RVA 0x2876c90
GameCore::FixedPoint CulturalIdentity::CalculateLoyaltyPerTurnAtPlot(
    GameCore::PlayerTypes eCityPlayer, GameCore::PlotCoord kCityLocation, bool assumeCaptured) {
    if (IsAlwaysFullyLoyalAtLocation(eCityPlayer, kCityLocation, eCityPlayer))
        return FixedPoint(Context::Globals::GetParameters()->LOYALTY_MAXIMUM());
    FixedPoint xLoyaltyPerTurn(0);
    const GameCore::Player::IDList& alivePlayers = Context::Globals::GetPlayerManager().GetAliveIDs();
    for (GameCore::PlayerTypes eIdentityPlayer : alivePlayers) {
        const FixedPoint xIdentityPerTurn =
            CalculateIdentityPerTurnAtLocation(eCityPlayer, eIdentityPlayer, kCityLocation);
        if (xIdentityPerTurn != FixedPoint(0)) {
            if (eIdentityPlayer == eCityPlayer)
                xLoyaltyPerTurn += xIdentityPerTurn;
            else
                xLoyaltyPerTurn -= xIdentityPerTurn;
        }
    }
    xLoyaltyPerTurn += GetLoyaltyPerTurnFromIdentityPressureRatio(
        eCityPlayer, kCityLocation, PlayerTypes::NO_PLAYER, nullptr, assumeCaptured, false);
    return xLoyaltyPerTurn;
}

// Linux XP2 RVA 0x2876ed0
GameCore::FixedPoint CulturalIdentity::CalculateIdentityPerTurnAtLocation(
    GameCore::PlayerTypes eCityPlayer, GameCore::PlayerTypes eIdentityPlayer,
    GameCore::PlotCoord kCityLocation) {
    if (PlayerTypes::NO_PLAYER == eIdentityPlayer) return FixedPoint(0);
    if (!Context::Globals::GetPlayer(eIdentityPlayer).IsAlive()) return FixedPoint(0);
    FixedPoint xIdentityPerTurn(0);
    if (eIdentityPlayer == eCityPlayer) {
        xIdentityPerTurn += GetIdentityPerTurnFromOwnership(eCityPlayer, kCityLocation);
        xIdentityPerTurn += GetIdentityPerTurnFromFreeCities(eCityPlayer, kCityLocation);
        xIdentityPerTurn += GetIdentityPerTurnFromCityStates(eCityPlayer, kCityLocation);
    }
    xIdentityPerTurn += GetIdentityPerTurnFromCapitalRadius(eCityPlayer, kCityLocation, eIdentityPlayer);
    xIdentityPerTurn += GetIdentityPerTurnFromNearbyGovernors(
        eCityPlayer, kCityLocation, eIdentityPlayer, PlayerTypes::NO_PLAYER, nullptr);
    xIdentityPerTurn += GetIdentityPerTurnFromNearbyGreatWorks(
        eCityPlayer, kCityLocation, eIdentityPlayer, PlayerTypes::NO_PLAYER, nullptr);
    xIdentityPerTurn += GetIdentityPerTurnFromNearbyWonders(
        eCityPlayer, kCityLocation, eIdentityPlayer, PlayerTypes::NO_PLAYER, nullptr);
    return FixedPoint(xIdentityPerTurn);
}

} // namespace GameCore::City

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::City {
CulturalIdentity::~CulturalIdentity() = default;
}

// Linux XP2 RVA 0x2877f80
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::PlayerIdentityPresence & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::City {

// Linux XP2 RVA 0x2875b90
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromTradeRoutes() const {
    GameCore::PlayerTypes ePlayer = GetCity().GetOwner();
    FixedPoint xIdentityPerTurnFromTradeRoutes(0);
    const GameCore::Player::Instance& kPlayer = Context::Globals::GetPlayer(ePlayer);
    FixedPoint xIdentityPerDomesticRoute = kPlayer.GetCulturalIdentity()
        .GetIdentityPerTurnForDomesticTradeRouteOrigin();
    if (xIdentityPerDomesticRoute != FixedPoint(0)) {
        GetCity().GetTrade().IterateOutgoingRoutes(
            [ePlayer, xIdentityPerDomesticRoute, &xIdentityPerTurnFromTradeRoutes](
                    const GameCore::Trade::Route& kRoute) {
                if (kRoute.GetDestinationCity().GetOwner() == ePlayer)
                    xIdentityPerTurnFromTradeRoutes += xIdentityPerDomesticRoute;
            });
    }
    return xIdentityPerTurnFromTradeRoutes;
}

// Linux XP2 RVA 0x2872ea0
void CulturalIdentity::Uninitialize() {
    m_eTransferTo = PlayerTypes(-1);
    m_eMartialLawTarget = PlayerTypes(-1);
    m_eLoyaltyLevel = LoyaltyLevels(-1);
}

// Linux XP2 RVA 0x2873540
void CulturalIdentity::EndMartialLaw() {
    m_eMartialLawTarget = PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x2874640
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromNearbyWonders(
    GameCore::PlayerTypes eCityPlayer, GameCore::PlotCoord kCityLocation,
    GameCore::PlayerTypes eIdentityPlayer, GameCore::PlayerTypes eCityLiberator,
    GameCore::City::WonderIdentityPressureList* pkSourcesList) {
    if (pkSourcesList) pkSourcesList->clear();
    if (eCityPlayer == PlayerTypes::NO_PLAYER) return FixedPoint(0);
    const GameCore::Map::Instance* pkMap = Context::Globals::GetMap();
    [[maybe_unused]] const GameCore::City::Instance* pkCity = GameCore::City::CManager::GetCityAt(kCityLocation);
    const auto calculate = [pkMap, eCityPlayer, kCityLocation, eCityLiberator, pkSourcesList](
                               GameCore::PlayerTypes ePlayer) {
        FixedPoint xIdentityPerTurn(0);
        if (CanIgnoreIdentityPressureFromPlayer(eCityPlayer, ePlayer) || ePlayer == eCityLiberator)
            return xIdentityPerTurn;
        const GameCore::Player::Instance& kPlayer = Context::Globals::GetPlayer(ePlayer);
        if (!kPlayer.IsMajor() ||
            (ePlayer != eCityPlayer &&
             !kPlayer.GetDiplomacy().HasMet(eCityPlayer))) return xIdentityPerTurn;
        const GameCore::Player::CulturalIdentity& kPlayerCulturalIdentity = kPlayer.GetCulturalIdentity();
        const FixedPoint xDomesticWonderIdentity =
            kPlayerCulturalIdentity.GetDomesticIdentityPerTurnFromNearbyWonders();
        const FixedPoint xForeignWonderIdentity =
            kPlayerCulturalIdentity.GetForeignIdentityPerTurnFromNearbyWonders();
        if ((ePlayer == eCityPlayer && xDomesticWonderIdentity != FixedPoint(0)) ||
            (ePlayer != eCityPlayer && xForeignWonderIdentity != FixedPoint(0))) {
            const GameCore::Player::Cities& kCityList = kPlayer.GetCities();
            for (const GameCore::City::Instance& kCity : kCityList) {
                const GameCore::PlotCoord kCoord = kCity.GetLocation();
                if (kCoord != kCityLocation) {
                    if (pkMap->GetPlotDistance(kCoord, kCityLocation) <=
                        Context::Globals::GetParameters()->CITIZEN_IDENTITY_WONDER_RADIUS_CUTOFF()) {
                        const bool bCityRejectedByWonderOwner =
                            kCity.GetCulturalIdentity().HasBeenRejectedByPlayer(ePlayer);
                        bool bTeammateGreatWork = false;
                        if (ePlayer != eCityPlayer) {
                            bTeammateGreatWork =
                                GameCore::Rules::Players::Get().AreOnSameTeam(eCityPlayer, ePlayer);
                        }
                        if (!bCityRejectedByWonderOwner && !bTeammateGreatWork) {
                            const int iNumWonders = static_cast<int>(kCity.GetBuildings().GetNumWonders());
                            if (iNumWonders > 0) {
                                GameCore::City::WonderIdentityPressure kPlotWonderIdentityPressure;
                                kPlotWonderIdentityPressure.kCityID = kCity.GetComponentID();
                                kPlotWonderIdentityPressure.eWonderOwner = ePlayer;
                                if (ePlayer == eCityPlayer) {
                                    kPlotWonderIdentityPressure.xIdentityPressureFromWonder =
                                        xDomesticWonderIdentity * FixedPoint(iNumWonders);
                                } else {
                                    kPlotWonderIdentityPressure.xIdentityPressureFromWonder =
                                        xForeignWonderIdentity * FixedPoint(iNumWonders);
                                }
                                if (pkSourcesList) pkSourcesList->push_back(kPlotWonderIdentityPressure);
                                xIdentityPerTurn +=
                                    kPlotWonderIdentityPressure.xIdentityPressureFromWonder;
                            }
                        }
                    }
                }
            }
        }
        return xIdentityPerTurn;
    };
    FixedPoint xIdentityPerTurn(0);
    if (eIdentityPlayer != PlayerTypes::NO_PLAYER) {
        xIdentityPerTurn += calculate(eIdentityPlayer);
    } else {
        for (GameCore::PlayerTypes ePlayer : Context::Globals::GetPlayerManager().GetAliveIDs())
            xIdentityPerTurn += calculate(ePlayer);
    }
    return xIdentityPerTurn;
}

// Linux XP2 RVA 0x2877580
GameCore::FixedPoint CulturalIdentity::GetIdentityPressureFromAges(GameCore::PlayerTypes eToPlayer) const {
    if (eToPlayer != PlayerTypes::NO_PLAYER && m_xIdentityPressureFromAges.get() > FixedPoint(0))
        return m_xIdentityPressureFromAges.get();
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2877620
GameCore::FixedPoint CulturalIdentity::GetIdentityPressureFromModifiers(GameCore::PlayerTypes eToPlayer) const {
    return eToPlayer == PlayerTypes::NO_PLAYER ? FixedPoint(0) : m_xIdentityPressureFromModifiers.get();
}

// Linux XP2 RVA 0x2877690
GameCore::FixedPoint CulturalIdentity::GetAccumulatedIdentity(GameCore::PlayerTypes ePlayer) const {
    if (!Context::Globals::GetPlayer(GetCity().GetOwner()).IsFreeCities()) return FixedPoint(0);
    const auto it = eastl::find_if(m_aIdentitiesPresent.get().begin(), m_aIdentitiesPresent.get().end(),
        [ePlayer](const PlayerIdentityPresence& identity) {
        return identity.ePlayer == ePlayer;
    });
    if (it && it != m_aIdentitiesPresent.get().end()) return it->xIdentityTotal;
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2877ce0
bool CulturalIdentity::HasBeenRejectedByPlayer(GameCore::PlayerTypes ePlayer) const {
    const auto it = eastl::find_if(m_aIdentitiesPresent.get().begin(), m_aIdentitiesPresent.get().end(),
        [ePlayer](const PlayerIdentityPresence& identity) {
        return identity.ePlayer == ePlayer;
    });
    return it && it != m_aIdentitiesPresent.get().end() && it->bRejectedCity;
}

} // namespace GameCore::City

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"

namespace GameCore::City {

GameCore::FixedPoint CulturalIdentity::GetLoyaltyPerTurnFromIdentityPressureRatio(
    GameCore::PlayerTypes eCityPlayer, GameCore::PlotCoord kCityLocation,
    GameCore::PlayerTypes eCityLiberator, GameCore::City::CityIdentityPressureList* pkSourcesList,
    bool assumeCityConquered, bool absoluteAmount) {
    if (eCityPlayer == PlayerTypes::NO_PLAYER) return FixedPoint(0);
    FixedPoint xMyPressure(0);
    FixedPoint xForeignPressure(0);
    const GameCore::Map::Instance* pkMap = Context::Globals::GetMap();
    if (pkMap && kCityLocation.IsValid()) {
        pkMap->IterateNeighbors(kCityLocation,
            Context::Globals::GetParameters()->CITIZEN_IDENTITY_PRESSURE_RADIUS_CUTOFF(),
            // Linux XP2 RVA 0x2878190
            [eCityPlayer, kCityLocation, eCityLiberator,
             &xMyPressure, &xForeignPressure, pkSourcesList, assumeCityConquered](
                const GameCore::Map::Plot::Instance* pkPlot) {
                if (!pkPlot) return;
                const GameCore::City::Instance* pkSourceCity =
                    GameCore::City::CManager::GetCityAt(pkPlot->GetLocation());
                if (pkSourceCity) {
                    GameCore::PlayerTypes ePlotCityOwner = pkSourceCity->GetOwner();
                    if (assumeCityConquered && pkPlot->GetLocation() == kCityLocation)
                        ePlotCityOwner = eCityPlayer;
                    const GameCore::Player::Instance& kAffectedPlayer =
                        Context::Globals::GetPlayer(ePlotCityOwner);
                    bool bCityRejectedByPlotCityOwner = false;
                    if (const GameCore::City::Instance* pkCity =
                            GameCore::City::CManager::GetCityAt(kCityLocation)) {
                        bCityRejectedByPlotCityOwner =
                            pkCity->GetCulturalIdentity().HasBeenRejectedByPlayer(ePlotCityOwner);
                    }
                    if (CanIgnoreIdentityPressureFromPlayer(eCityPlayer, ePlotCityOwner) ||
                        ePlotCityOwner == eCityLiberator || bCityRejectedByPlotCityOwner) return;
                    const bool bPlotCityIsSamePlayer = ePlotCityOwner == eCityPlayer;
                    const bool bPlotCityIsTeammate = !bPlotCityIsSamePlayer &&
                        GameCore::Rules::Players::Get().AreOnSameTeam(ePlotCityOwner, eCityPlayer);
                    const bool bPlotCityIsMetOtherMajorPlayer = ePlotCityOwner != eCityPlayer &&
                        kAffectedPlayer.GetDiplomacy().HasMet(eCityPlayer) && kAffectedPlayer.IsMajor();
                    if (bPlotCityIsTeammate ||
                        (!bPlotCityIsSamePlayer && !bPlotCityIsMetOtherMajorPlayer &&
                         !kAffectedPlayer.IsFreeCities())) return;
                    GameCore::City::CityIdentityPressure kPlotCityIdentityPressure;
                    kPlotCityIdentityPressure.kCityID = pkSourceCity->GetComponentID();
                    kPlotCityIdentityPressure.xIdentityPressureFromOwnership =
                        pkSourceCity->GetCulturalIdentity().GetIdentityPressureFromOwnership(eCityPlayer);
                    if (!bPlotCityIsSamePlayer && kAffectedPlayer.IsFreeCities()) {
                        const GameCore::Player::Instance& kCityPlayer =
                            Context::Globals::GetPlayer(eCityPlayer);
                        if (kCityPlayer.IsMajor()) {
                            const GameCore::Definition::Difficulty* pDifficultyDef =
                                GameCore::Definitions::GetDifficultyDefinitions().At(
                                    static_cast<unsigned int>(kCityPlayer.GetHandicap()));
                            if (pDifficultyDef) {
                                kPlotCityIdentityPressure.xIdentityPressureFromPopulation =
                                    pkSourceCity->GetCulturalIdentity()
                                        .GetIdentityPressureFromPopulation(eCityPlayer, kCityLocation) *
                                    FixedPoint(static_cast<float>(
                                        pDifficultyDef->GetProperty(0xdaee0b65u)));
                            }
                        }
                    } else {
                        kPlotCityIdentityPressure.xIdentityPressureFromPopulation =
                            pkSourceCity->GetCulturalIdentity()
                                .GetIdentityPressureFromPopulation(eCityPlayer, kCityLocation);
                    }
                    kPlotCityIdentityPressure.xIdentityPressureFromAges =
                        pkSourceCity->GetCulturalIdentity().GetIdentityPressureFromAges(eCityPlayer);
                    kPlotCityIdentityPressure.xIdentityPressureFromModifiers =
                        pkSourceCity->GetCulturalIdentity().GetIdentityPressureFromModifiers(eCityPlayer);
                    if (bPlotCityIsSamePlayer)
                        xMyPressure += kPlotCityIdentityPressure.GetIdentityPressureTotal();
                    else
                        xForeignPressure += kPlotCityIdentityPressure.GetIdentityPressureTotal();
                    if (pkSourcesList) pkSourcesList->push_back(kPlotCityIdentityPressure);
                } else {
                    if (pkPlot->GetLocation() == kCityLocation) {
                        const GameCore::Player::Instance& kCityPlayer =
                            Context::Globals::GetPlayer(eCityPlayer);
                        GameCore::City::Instance*const pkCityPlayerCapital =
                            kCityPlayer.GetCities().GetCapitalCity();
                        const GameCore::Configuration::Game::Instance*const pkConfig =
                            Context::Globals::GetConfiguration();
                        int iAssumedStartingCitizens = 0;
                        if (pkConfig) {
                            iAssumedStartingCitizens = pkCityPlayerCapital
                                ? GameCore::Player::Initializer::GetStartingOtherPopulation(*pkConfig)
                                : GameCore::Player::Initializer::GetStartingCapitalPopulation(*pkConfig);
                        }
                        const GameCore::ContinentTypes eCityContinent = pkPlot->GetContinentType();
                        const GameCore::ContinentTypes eHomeContinent = kCityPlayer.GetCities().GetHomeContinent();
                        if (eHomeContinent != GameCore::ContinentTypes(-1) &&
                            eCityContinent != GameCore::ContinentTypes(-1) && eCityContinent != eHomeContinent) {
                            iAssumedStartingCitizens +=
                                kCityPlayer.GetCities().GetExtraStartingPopulationOffHomeContinent();
                        }
                        FixedPoint xIdentityPerCitizen(
                            Context::Globals::GetParameters()->CITIZEN_IDENTITY_PRESSURE_BASE());
                        if (pkCityPlayerCapital) {
                            xIdentityPerCitizen += pkCityPlayerCapital->GetCulturalIdentity()
                                .GetIdentityPressureFromModifiers(eCityPlayer);
                        } else {
                            xIdentityPerCitizen =
                                Context::Globals::GetParameters()->CITIZEN_IDENTITY_PRESSURE_CAPITAL();
                        }
                        xMyPressure += xIdentityPerCitizen * FixedPoint(iAssumedStartingCitizens);
                    }
                }
            });
    }
    if (absoluteAmount) return xMyPressure - xForeignPressure;
    FixedPoint xLoyaltyPerTurn(0);
    if (xMyPressure != FixedPoint(0) || xForeignPressure != FixedPoint(0)) {
        const FixedPoint xLoyaltyMax(
            Context::Globals::GetParameters()->LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_MAX_LOYALTY());
        const FixedPoint xLoyaltyNeutral(
            Context::Globals::GetParameters()->LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_NEUTRAL_LOYALTY());
        const FixedPoint xRatioMax(static_cast<float>(
            Context::Globals::GetParameters()->LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_MAX_RATIO()));
        const FixedPoint xRatioNeutral(static_cast<float>(
            Context::Globals::GetParameters()->LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_NEUTRAL_RATIO()));
        if (xMyPressure == FixedPoint(0)) {
            xLoyaltyPerTurn = -xLoyaltyMax;
        } else if (xForeignPressure == FixedPoint(0)) {
            xLoyaltyPerTurn = xLoyaltyMax;
        } else if (xRatioMax != xRatioNeutral) {
            const FixedPoint xDominant = xMyPressure > xForeignPressure ? xMyPressure : xForeignPressure;
            const FixedPoint xSubordinate = xMyPressure < xForeignPressure ? xMyPressure : xForeignPressure;
            FixedPoint xRatio = xDominant / xSubordinate;
            xRatio = (xRatio > xRatioNeutral ? xRatio : xRatioNeutral) < xRatioMax
                ? (xRatio > xRatioNeutral ? xRatio : xRatioNeutral) : xRatioMax;
            const FixedPoint xLinearInterpolateFactor =
                (xRatio - xRatioNeutral) / (xRatioMax - xRatioNeutral);
            xLoyaltyPerTurn = xLoyaltyNeutral + xLinearInterpolateFactor * (xLoyaltyMax - xLoyaltyNeutral);
            xLoyaltyPerTurn = (xLoyaltyPerTurn > xLoyaltyNeutral ? xLoyaltyPerTurn : xLoyaltyNeutral) < xLoyaltyMax
                ? (xLoyaltyPerTurn > xLoyaltyNeutral ? xLoyaltyPerTurn : xLoyaltyNeutral) : xLoyaltyMax;
            if (xForeignPressure > xMyPressure) xLoyaltyPerTurn *= FixedPoint(-1);
        }
    }
    return xLoyaltyPerTurn;
}

} // namespace GameCore::City
