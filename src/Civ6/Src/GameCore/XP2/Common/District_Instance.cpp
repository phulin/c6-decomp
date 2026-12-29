#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/Shared/GameCore_IndexTypes_Serializer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include <cstring>
#include <algorithm>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Reconstruction/inc/GameCore/Rules/Combat/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.h"
#include "Reconstruction/inc/GameCore/Rules/Placement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Validation.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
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
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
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
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/Localization/String.hpp"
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
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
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
#include "Reconstruction/src/FAutoVariableArithmetic.inl"

namespace Serialization {

static const int CurrentVersion = 15;

// Linux XP2 RVA 0x291cc10
OStream& operator<<(OStream& stream, const GameCore::District::AdjacencyBonusMirror& value) {
    stream << CurrentVersion;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eYieldToMirror), GameCore::Definitions::GetYieldDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eYieldToGrant), GameCore::Definitions::GetYieldDefinitions());
    stream << value.m_iMirrorCount;
    return stream;
}

// Linux XP2 RVA 0x291cc70
IStream& operator>>(IStream& stream, GameCore::District::AdjacencyBonusMirror& value) {
    int version;
    stream >> version;
    value.m_eYieldToMirror = static_cast<GameCore::YieldTypes>(ReadHashToIndex(stream, GameCore::Definitions::GetYieldDefinitions()));
    value.m_eYieldToGrant = static_cast<GameCore::YieldTypes>(ReadHashToIndex(stream, GameCore::Definitions::GetYieldDefinitions()));
    stream >> value.m_iMirrorCount;
    return stream;
}

// Linux XP2 RVA 0x291ccd0
OStream& operator<<(OStream& stream, const GameCore::District::AppealYieldChange& value) {
    stream << CurrentVersion;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eYield), GameCore::Definitions::GetYieldDefinitions());
    stream << value.m_iRequiredAppeal;
    stream << value.m_iYieldChange;
    return stream;
}

// Linux XP2 RVA 0x291cd20
IStream& operator>>(IStream& stream, GameCore::District::AppealYieldChange& value) {
    int version;
    stream >> version;
    value.m_eYield = static_cast<GameCore::YieldTypes>(ReadHashToIndex(stream, GameCore::Definitions::GetYieldDefinitions()));
    stream >> value.m_iRequiredAppeal;
    stream >> value.m_iYieldChange;
    return stream;
}

// Linux XP2 RVA 0x291cd70
OStream& operator<<(OStream& stream, const GameCore::District::Instance& value) {
    stream << CurrentVersion;
    stream << value.m_id;
    stream << value.m_kLocation;
    stream << value.m_iCityID;
    stream << value.m_eDistrictType;
    stream << value.m_iGarrisonDamage;
    stream << value.m_iOuterDefensesDamage;
    stream << value.m_iLastTurnDamaged;
    stream << value.m_iRemainingAttacks;
    stream << value.m_iCost;
    stream << value.m_bIsComplete;
    value.m_kProperties.get().Serialize(
        stream, Data::VariantSerializationOptions::SaveKeyNames);
    stream << value.m_aYieldChanges;
    stream << value.m_aBaseYieldChanges;
    stream << value.m_aYieldAdjacencyModifiers;
    stream << value.m_iExtraRegionalRange;
    stream << value.m_iExtraRegionalEntertainment;
    stream << value.m_iExtraEntertainment;
    stream << value.m_aExtraRegionalYields;
    stream << value.m_aTourismAdjacencyYieldModifier;
    stream << value.m_iTourismChange;
    stream << value.m_aYieldAdjacencyMirrors;
    WriteIndexHashArray(stream, value.m_aGreatPersonPointChanges.get().begin(),
                        GameCore::Definitions::GetGreatPersonClassDefinitions());
    stream << value.m_iGreatPersonPointMultiplier;
    stream << value.m_iGreatPersonPointAdder;
    stream << value.m_iAirSlotsModifier;
    stream << value.m_iWithinOneHexEspionageDefenseBonus;
    stream << value.m_bUnderSiege;
    stream << value.m_bPillaged;
    return stream;
}

// Linux XP2 RVA 0x291cf60
IStream& operator>>(IStream& stream, GameCore::District::Instance& value) {
    int version;
    stream >> version;
    stream >> value.m_id;
    stream >> value.m_kLocation;
    stream >> value.m_iCityID;
    stream >> value.m_eDistrictType;
    stream >> value.m_iGarrisonDamage;
    stream >> value.m_iOuterDefensesDamage;
    stream >> value.m_iLastTurnDamaged;
    stream >> value.m_iRemainingAttacks;
    stream >> value.m_iCost;
    stream >> value.m_bIsComplete;
    value.m_kProperties.edit().Unserialize(stream, nullptr);

    GameCore::IndexSerializer::YieldTypes_ReadArray(stream, value.m_aYieldChanges.edit(), false);
    using YieldIndexList = GameCore::IndexList<
        int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>,
        &GameCore::Definitions::GetYieldDefinitions, void>;
    ReadVersioned(stream, value.m_aBaseYieldChanges, version, 9, YieldIndexList(0));
    GameCore::IndexSerializer::YieldTypes_ReadArray(
        stream, value.m_aYieldAdjacencyModifiers.edit(), false);
    ReadVersioned(stream, value.m_iExtraRegionalRange, version, 2, 0);
    ReadVersioned(stream, value.m_iExtraRegionalEntertainment, version, 2, 0);
    ReadVersioned(stream, value.m_iExtraEntertainment, version, 10, 0);
    ReadVersioned(stream, value.m_aExtraRegionalYields, version, 2, YieldIndexList(0));
    ReadVersioned(stream, value.m_aTourismAdjacencyYieldModifier, version, 14,
                  YieldIndexList(0));
    ReadVersioned(stream, value.m_iTourismChange, version, 3, 0);
    if (version >= 4) {
        stream >> value.m_aYieldAdjacencyMirrors;
    }
    ReadIndexHashArrayVersioned(
        stream, value.m_aGreatPersonPointChanges.edit().begin(),
        GameCore::Definitions::GetGreatPersonClassDefinitions(), version, 5, 0);
    ReadVersioned(stream, value.m_iGreatPersonPointMultiplier, version, 11, 0);
    ReadVersioned(stream, value.m_iGreatPersonPointAdder, version, 12, 0);
    ReadVersioned(stream, value.m_iAirSlotsModifier, version, 6, 0);
    ReadVersioned(stream, value.m_iWithinOneHexEspionageDefenseBonus, version, 15, 0);
    ReadVersioned(stream, value.m_bUnderSiege, version, 7, false);
    ReadVersioned(stream, value.m_bPillaged, version, 13, false);
    value.m_syncArchive.SetID(value.GetComponentID().GetBits());
    return stream;
}

} // namespace Serialization

namespace GameCore { extern int NUM_YIELD_TYPES; }

namespace GameCore::District {

// Linux XP2 RVA 0x291d4b0
Instance::Instance()
    : m_syncArchive(*this, "District::Instance", AutoVariable::GetSyncManager()),
      m_id("m_id", m_syncArchive),
      m_MarkedForDelete(false),
      m_kLocation("m_kLocation", m_syncArchive),
      m_iCityID("m_iCityID", m_syncArchive),
      m_eDistrictType("m_eDistrictType", m_syncArchive),
      m_aYieldChanges("m_aYieldChanges", m_syncArchive),
      m_aBaseYieldChanges("m_aBaseYieldChanges", m_syncArchive),
      m_aYieldAdjacencyModifiers("m_aYieldAdjacencyModifiers", m_syncArchive),
      m_aYieldAdjacencyMirrors("m_aYieldAdjacencyMirrors", m_syncArchive),
      m_aAppealYieldChanges("m_aAppealYieldChanges", m_syncArchive),
      m_aGreatPersonPointChanges("m_aGreatPersonPointChanges", m_syncArchive),
      m_iGreatPersonPointMultiplier("m_iGreatPersonPointMultiplier", m_syncArchive),
      m_iGreatPersonPointAdder("m_iGreatPersonPointAdder", m_syncArchive),
      m_iTourismChange("m_iTourismChange", m_syncArchive),
      m_iExtraRegionalRange("m_iExtraRegionalRange", m_syncArchive),
      m_iExtraRegionalEntertainment("m_iExtraRegionalEntertainment", m_syncArchive),
      m_iExtraEntertainment("m_iExtraEntertainment", m_syncArchive),
      m_aExtraRegionalYields("m_aExtraRegionalYields", m_syncArchive),
      m_aTourismAdjacencyYieldModifier("m_aTourismAdjacencyYieldModifier", m_syncArchive),
      m_iGarrisonDamage("m_iGarrisonDamage", m_syncArchive),
      m_iOuterDefensesDamage("m_iOuterDefensesDamage", m_syncArchive),
      m_iLastTurnDamaged("m_iLastTurnDamaged", m_syncArchive),
      m_iRemainingAttacks("m_iRemainingAttacks", m_syncArchive),
      m_kProperties("m_kProperties", m_syncArchive),
      m_iCost("m_iCost", m_syncArchive),
      m_bIsComplete("m_bIsComplete", m_syncArchive),
      m_iAirSlotsModifier("m_iAirSlotsModifier", m_syncArchive),
      m_iWithinOneHexEspionageDefenseBonus("m_iWithinOneHexEspionageDefenseBonus", m_syncArchive),
      m_bUnderSiege("m_bUnderSiege", m_syncArchive),
      m_bPillaged("m_bPillaged", m_syncArchive) {
    Initialize();
}

// Linux XP2 RVA 0x291e020
void Instance::Initialize() {
    m_id = uint(-1);
    m_kLocation.edit().SetInvalid();
    m_iCityID = uint(-1);
    m_eDistrictType = DistrictTypes(-1);
    m_iTourismChange = 0;
    m_iExtraRegionalRange = 0;
    m_iExtraRegionalEntertainment = 0;
    m_iExtraEntertainment = 0;
    m_iGarrisonDamage = 0;
    m_iOuterDefensesDamage = 0;
    m_iLastTurnDamaged = -100;
    m_iRemainingAttacks = 0;
    m_iCost = 0;
    m_bIsComplete = false;
    m_aYieldChanges.edit().Reset(0);
    m_aBaseYieldChanges.edit().Reset(0);
    m_aYieldAdjacencyModifiers.edit().Reset(0);
    m_aYieldAdjacencyMirrors.edit().clear();
    m_aExtraRegionalYields.edit().Reset(0);
    m_aTourismAdjacencyYieldModifier.edit().Reset(0);
    m_aGreatPersonPointChanges.edit().clear();
    m_aGreatPersonPointChanges.edit().resize(Definitions::GetGreatPersonClassDefinitions().GetCount(), FixedPoint(0));
    m_iGreatPersonPointMultiplier = 0;
    m_iGreatPersonPointAdder = 0;
    m_iAirSlotsModifier = 0;
    m_iWithinOneHexEspionageDefenseBonus = 0;
    m_bUnderSiege = false;
    m_bPillaged = false;
    m_kCombat.Initialize(this);
    m_syncArchive.getHeader().SetPriority(1);
}

// Linux XP2 RVA 0x291e300
Instance::~Instance() {
    GameEffects::Instance * gameEffects = Context::Globals::GetGame()->GetGameEffects();
    if (gameEffects) {
        GameEffects::Validation validation(*gameEffects);
        validation.Check_NoDistrictReferences(this);
    }
}

} // namespace GameCore::District

// Linux XP2 RVA 0x291eb20
bool GameCore::District::Instance::IsPillaged() const { return m_bPillaged.get(); }

namespace GameCore::District {

// Linux XP2 RVA 0x291f320
void Instance::ChangeGreatPersonPointChange(GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint xChange) {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(m_aGreatPersonPointChanges.get().size())) return;
    m_aGreatPersonPointChanges.edit()[index] += xChange;
}

// Linux XP2 RVA 0x291f370
GameCore::FixedPoint Instance::GetGreatPersonPointChange(GameCore::GreatPersonClassTypes eClass) const {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(m_aGreatPersonPointChanges.get().size())) return FixedPoint(0);
    return m_aGreatPersonPointChanges.get()[index];
}

// Linux XP2 RVA 0x291f3c0
void Instance::SetExtraRegionalYield(GameCore::YieldTypes eYield, int iValue) {
    if ((int(eYield) >= 0 && int(eYield) < NUM_YIELD_TYPES))
        m_aExtraRegionalYields.edit()[int(eYield)] = iValue;
}

// Linux XP2 RVA 0x291f400
void Instance::ChangeExtraRegionalYield(GameCore::YieldTypes eYield, int iDelta) {
    if (!(int(eYield) >= 0 && int(eYield) < NUM_YIELD_TYPES)) return;
    auto& value = m_aExtraRegionalYields.edit()[int(eYield)];
    value = static_cast<int>(unsigned(value) + iDelta);
}

// Linux XP2 RVA 0x291f440
int Instance::GetExtraRegionalYield(GameCore::YieldTypes eYield) const {
    if (!(int(eYield) >= 0 && int(eYield) < NUM_YIELD_TYPES)) return 0;
    return m_aExtraRegionalYields.get()[int(eYield)];
}

// Linux XP2 RVA 0x291f470
void Instance::ChangeTourismAdjacencyYieldModifier(GameCore::YieldTypes eYield, int iDelta) {
    if (!(int(eYield) >= 0 && int(eYield) < NUM_YIELD_TYPES)) return;
    auto& value = m_aTourismAdjacencyYieldModifier.edit()[int(eYield)];
    value = static_cast<int>(unsigned(value) + iDelta);
}

// Linux XP2 RVA 0x291f4b0
int Instance::GetTourismAdjacencyYieldModifier(GameCore::YieldTypes eYield) const {
    if (!(int(eYield) >= 0 && int(eYield) < NUM_YIELD_TYPES)) return 0;
    return m_aTourismAdjacencyYieldModifier.get()[int(eYield)];
}

// Linux XP2 RVA 0x291d3b0
GameCore::Player::DistrictID Instance::GetComponentID() const {
    return Player::DistrictID(GetPlot()->GetOwner(), m_id.get());
}

// Linux XP2 RVA 0x291e640
const GameCore::Map::Plot::Instance * Instance::GetPlot() const {
    return Context::Globals::GetMap()->GetPlot(GetLocation());
}

// Linux XP2 RVA 0x291e670
GameCore::PlayerTypes Instance::GetOwner() const {
    return GetPlot()->GetOwner();
}

// Linux XP2 RVA 0x291e730
GameCore::IDType Instance::GetCityID() const {
    return m_iCityID.get();
}

// Linux XP2 RVA 0x291eb70
bool Instance::IsSpecialty() const {
    return Rules::Economic::Get().IsSpecialtyDistrict(GetType());
}

// Linux XP2 RVA 0x291f5a0
int Instance::GetAirSlots() const {
    return static_cast<int>(unsigned(GetDefinition()->GetAirSlots()) + m_iAirSlotsModifier.get());
}

// Linux XP2 RVA 0x291f5c0
GameCore::Definition::DistrictReference Instance::GetDefinition() const {
    return Definitions::GetDistrictDefinitions().At(uint(m_eDistrictType.get()));
}

// Linux XP2 RVA 0x291f660
bool Instance::IsDefensible() const {
    bool defensible = true;
    if (!IsCityCenter()) {
        if (GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON) <= 0 || !IsComplete() || IsPillaged())
            defensible = false;
    }
    return defensible;
}

// Linux XP2 RVA 0x291f920
bool Instance::HasMaxDamage() const {
    return GetDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON) >= GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON);
}

// Linux XP2 RVA 0x29204f0
bool Instance::HasGarrisonedUnit() const {
    if (!IsComplete() || GetDefinition()->IsInternalOnly()) return false;
    const auto* unit = GameCore::Combat::Manager::GetBestDefender(GetLocation(), PlayerTypes::NO_PLAYER,
        PlayerTypes::NO_PLAYER, nullptr, 0);
    if (unit && unit->IsCombat()) return true;
    return false;
}

// Linux XP2 RVA 0x2920550
const GameCore::Unit::Instance * Instance::GetGarrisonedUnit() const {
    if (!IsComplete() || GetDefinition()->IsInternalOnly()) return nullptr;
    const auto * pkUnit = GameCore::Combat::Manager::GetBestDefender(GetLocation(), PlayerTypes::NO_PLAYER,
        PlayerTypes::NO_PLAYER, nullptr, 0);
    if (pkUnit && pkUnit->IsCombat()) return pkUnit;
    return nullptr;
}

// Linux XP2 RVA 0x2920240
bool Instance::IsBesieged() const {
    const GameCore::Map::Instance * pkMap = Context::Globals::GetMap();
    bool bBesieged = true;
    const GameCore::Player::Instance & kOwner = Context::Globals::GetPlayer(GetOwner());
    const GameCore::City::Instance * pkCity = GetCity();
    if (pkCity && pkCity->GetCombat().HasSiegeProtection()) return false;

    const GameCore::Unit::Instance * pkDefender = GameCore::Combat::Manager::GetBestDefender(
        GetLocation(), PlayerTypes::NO_PLAYER, GetOwner(), nullptr, 1);
    if (pkDefender) return true;

    const GameCore::Map::UnitContainer & kUnits = pkMap->GetUnits();
    const auto & unitAbilities = Definitions::GetUnitAbilityDefinitions();
    const UnitAbilityTypes eAutoSiegeAbility =
        static_cast<UnitAbilityTypes>(unitAbilities.FindIndex("ABILITY_AUTO_SIEGE"));
    for (int i = 0; 6 > i; ++i) {
        const auto * pkAdjacentPlot = pkMap->GetAdjacentPlot(GetLocation(), DirectionTypes(i));
        if (!pkAdjacentPlot) continue;
        if (!pkAdjacentPlot->GetLocation().IsValid() || pkAdjacentPlot->IsImpassable()) continue;
        const GameCore::Map::ComponentIDFixedVector & kUnitList =
            kUnits.GetUnits(pkAdjacentPlot->GetLocation(), uint(0));
        for (GameCore::Map::ComponentIDFixedVector::const_iterator itr = kUnitList.begin();
             itr != kUnitList.end(); ++itr) {
            if (!itr->IsValid()) continue;
            const GameCore::Player::Instance & kPlayer = Context::Globals::GetPlayer(itr->GetOwner());
            GameCore::Unit::Instance * pkUnit = kPlayer.GetUnits().Find(itr->GetID());
            if (pkUnit && pkUnit->HasAbility(eAutoSiegeAbility) && kOwner.IsAtWarWith(kPlayer.GetID()))
                return true;
        }
        if (!GameCore::Combat::Manager::IsEnemyOrZOC(GetOwner(), pkAdjacentPlot->GetLocation()))
            bBesieged = false;
    }
    return bBesieged;
}

// Linux XP2 RVA 0x2920650
GameCore::BuildingTypes Instance::GetFirstPillagableBuilding() const {
    const GameCore::Definition::BuildingCollection & buildings = Definitions::GetBuildingDefinitions();
    if (GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON) > 0) return static_cast<BuildingTypes>(-1);
    const auto * pkDefinition = Definitions::GetDistrictDefinitions().At(uint(GetType()));
    if (!pkDefinition->IsInternalOnly()) {
        const auto * pkCity = GetCity();
        GameCore::City::BuildingTypeArray kBuildingList;
        pkCity->GetBuildings().GetBuildingsAtLocation(GetPlot()->GetIndex(), kBuildingList);
        BuildingTypes eReturnValue = static_cast<BuildingTypes>(-1);
        int iMaxCost = -1;
        for (BuildingTypes it : kBuildingList) {
            BuildingTypes eBuilding = it;
            if (pkCity->GetBuildings().IsPillaged(eBuilding)) continue;
            int iCost = buildings.At(uint(eBuilding))->GetCost();
            const int iPreviousMaxCost = iMaxCost;
            if (iCost >= iMaxCost) iMaxCost = iCost;
            if (iCost > iPreviousMaxCost) eReturnValue = eBuilding;
        }
        return eReturnValue;
    }
    return static_cast<BuildingTypes>(-1);
}

// Linux XP2 RVA 0x2920880
bool Instance::GetAirUnits(GameCore::District::Instance::ComponentIDArray & kUnitList) const {
    const auto & kChildArray = ObjectPairing::Manager::GetInstance().GetChildren(GetComponentID());
    for (auto it = kChildArray.begin(); it != kChildArray.end(); ++it) {
        if (it->GetType() != Player::ComponentID::UNIT) continue;
        const auto & pkPlayer = Context::Globals::GetPlayer(GetOwner());
        const auto & pkPlayerUnits = pkPlayer.GetUnits();
        const GameCore::Unit::Instance * pkUnit = pkPlayerUnits.Find(it->GetID());
        if (pkUnit && pkUnit->GetDomain() == DomainTypes::DOMAIN_AIR)
            kUnitList.push_back(pkUnit->GetComponentID());
    }
    return kUnitList.size() > 0;
}

// Linux XP2 RVA 0x2920ab0
void Instance::SetCity(GameCore::City::Instance * pCity) {
    m_iCityID = pCity->GetID();
}

// Linux XP2 RVA 0x291e6f0
const GameCore::City::Instance * Instance::GetCity() const {
    const auto owner = GetPlot()->GetOwner();
    if (owner != PlayerTypes::NO_PLAYER) return Context::Globals::GetPlayer(owner).GetCities().Find(m_iCityID.get());
    return nullptr;
}

// Linux XP2 RVA 0x291e780
void Instance::SetComplete(bool bState, bool bOriginalCompletion) {
    m_bIsComplete = bState;
    if (bState && Context::Globals::GetGame() && GetCity()) {
        GameCore::Player::Instance & kPlayer = Context::Globals::EditPlayer(GetOwner());
        GameCore::City::Instance * pkCity = EditCity();
        kPlayer.GetSignals().OnDistrictCreatedInCity.Dispatch(GetType(), pkCity->GetID());
        Context::Globals::GetGame()->GetSignals().OnDistrictConstructed.Dispatch(this, bOriginalCompletion);

        const auto * pkDefinition = Definitions::GetDistrictDefinitions().At(uint(GetType()));
        uint32 districtHash = pkDefinition->GetTypeHash();
        uint32 foundDistrictHash = districtHash;
        const GameCore::Player::UnitHashCountHashMap * startUnits =
            kPlayer.GetUnits().GetAddOnDistrictFounding(districtHash, &foundDistrictHash);
        if (!startUnits) return;
        for (GameCore::Player::UnitHashCountHashMap::const_iterator startUnitIter = startUnits->begin();
             startUnitIter != startUnits->end(); ++startUnitIter) {
            if (startUnitIter->second <= 0) continue;
            uint32 startUnitHash = startUnitIter->first;
            GameCore::Game::GreatPeople & greatPeopleManager = GameCore::Game::GreatPeople::Edit();
            GameCore::GreatPersonClassTypes greatPersonClass =
                greatPeopleManager.GreatPersonClassTypeForUnitHash(startUnitHash);
            if (greatPersonClass != GameCore::GreatPersonClassTypes(-1)) {
                greatPeopleManager.AwardFreePersonByClass(pkCity->GetOwner(), greatPersonClass);
            } else {
                const auto * unitDef = Definitions::GetUnitDefinitions().Find(startUnitHash);
                if (unitDef) {
                    GameCore::UnitTypes eUnitType = static_cast<GameCore::UnitTypes>(unitDef->GetCollectionIndex());
                    eUnitType = kPlayer.GetUnits().GetBuildUnit(eUnitType);
                    GameCore::PlotCoord initialSpawnLocation = GetLocation();
                    uint uiTargetUnitMapLayer = Rules::Placement::GetInstance().GetDefaultMapLayer(eUnitType);
                    const auto & kMap = *Context::Globals::GetMap();
                    const auto & kUnitManager = GameCore::Unit::Manager::Get();
                    const GameCore::Map::ComponentIDFixedVector & kDistrictUnits =
                        kMap.GetUnits().GetUnits(initialSpawnLocation, uiTargetUnitMapLayer);
                    const GameCore::Unit::Instance * interferingUnit = nullptr;
                    for (GameCore::Map::ComponentIDFixedVector::const_iterator itr = kDistrictUnits.begin();
                         itr != kDistrictUnits.end(); ++itr) {
                        const GameCore::Unit::Instance * const pkDistrictUnit = GameCore::Unit::CManager::GetUnit(*itr);
                        if (!pkDistrictUnit) continue;
                        const auto eDistrictUnit = pkDistrictUnit->GetType();
                        if (kUnitManager.AreSameFormationClass(eUnitType, eDistrictUnit)) {
                            interferingUnit = pkDistrictUnit;
                            break;
                        }
                    }
                    if (interferingUnit) {
                        const auto * validPlotForNewUnit = GameCore::Unit::Placement::FindAlternateLocation(
                            interferingUnit, initialSpawnLocation, 1, false, {});
                        if (validPlotForNewUnit) initialSpawnLocation = validPlotForNewUnit->GetLocation();
                    }
                    GameCore::City::Manager::CreateUnit(pkCity, eUnitType, initialSpawnLocation,
                        MilitaryFormationTypes::STANDARD_MILITARY_FORMATION, false);
                }
            }
            kPlayer.EditUnits().ChangeAddOnDistrictFounding(foundDistrictHash, startUnitHash, -1);
        }
    }
}

// Linux XP2 RVA 0x291e740
GameCore::City::Instance * Instance::EditCity() {
    const auto owner = GetPlot()->GetOwner();
    if (owner != PlayerTypes::NO_PLAYER) return Context::Globals::GetPlayer(owner).GetCities().Find(m_iCityID.get());
    return nullptr;
}

// Linux XP2 RVA 0x291e6a0
bool Instance::IsCityCenter() const {
    const auto* city = GetCity();
    if (city) return GetLocation() == city->GetLocation();
    return false;
}

// Linux XP2 RVA 0x291eb30
uint32 Instance::GetTypeHash() const {
    const auto* def = Definitions::GetDistrictDefinitions().At(uint(GetType()));
    return def ? def->GetTypeHash() : 0;
}

// Linux XP2 RVA 0x2920a90
const char * Instance::GetName() const {
    const auto* def = GetDefinition();
    return def ? def->GetName() : "Unknown Unit";
}

// Linux XP2 RVA 0x291eba0
int Instance::GetYield(GameCore::YieldTypes eYield) const {
    return static_cast<int>(unsigned(GetBaseYield(eYield)) + GetAdjacencyYield(eYield, true));
}

// Linux XP2 RVA 0x291ee40
int Instance::GetYieldIncludingBuildings(GameCore::YieldTypes eYield) const {
    int iAmount = GetYield(eYield);
    const GameCore::City::Instance * city = GetCity();
    if (!city) return iAmount;

    const Definition::BuildingCollection & kBuildings = Definitions::GetBuildingDefinitions();
    for (int iI = 0; iI < static_cast<int>(kBuildings.GetCount()); ++iI) {
        const auto eBuilding = static_cast<BuildingTypes>(iI);
        if (!city->GetBuildings().HasBuilding(eBuilding)) continue;
        if (city->GetBuildings().IsPillaged(eBuilding)) continue;
        if (city->GetBuildings().GetBuildingLocation(eBuilding) != GetPlot()->GetIndex()) continue;
        for (const auto * yieldChange : kBuildings.At(uint(eBuilding))->GetYieldChanges()) {
            if (yieldChange && static_cast<int>(yieldChange->GetYieldReference()->GetCollectionIndex()) == int(eYield))
                iAmount += yieldChange->GetYieldChange();
        }
    }
    return iAmount;
}

// Linux XP2 RVA 0x291ed00
int Instance::GetAdjacencyYield(GameCore::YieldTypes eYield, bool bIncludeMultipliers) const {
    if (IsPillaged()) return 0;
    unsigned value = Context::Globals::GetMap()->GetImprovementYields().GetYieldFrom(GetType(), eYield, GetPlot(), nullptr);
    value += GetBaseYieldChange(eYield);
    value += GetAppealYield(eYield);
    if (bIncludeMultipliers) {
        const int modifier = GetAdjacencyYieldModifier(eYield);
        if (modifier) return static_cast<int>(value * (100u + modifier)) / 100;
    }
    return static_cast<int>(value);
}

// Linux XP2 RVA 0x291ebd0
int Instance::GetBaseYield(GameCore::YieldTypes eYield) const {
    if (IsPillaged()) return 0;
    unsigned total = GetYieldChange(eYield);
    for (const auto& row : m_aYieldAdjacencyMirrors.get()) {
        if (row.m_eYieldToGrant != eYield) continue;
        unsigned value = Context::Globals::GetMap()->GetImprovementYields().GetYieldFrom(GetType(), row.m_eYieldToMirror, GetPlot(), nullptr);
        value += GetBaseYieldChange(row.m_eYieldToMirror);
        value += GetAppealYield(row.m_eYieldToMirror);
        const int modifier = GetAdjacencyYieldModifier(row.m_eYieldToMirror);
        total += modifier ? static_cast<int>(value * (100u + modifier)) / 100 : static_cast<int>(value);
    }
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x291edc0
int Instance::GetAppealYield(GameCore::YieldTypes eYield) const {
    unsigned total = 0;
    for (const auto& row : m_aAppealYieldChanges.get())
        if (row.m_eYield == eYield && GetPlot()->GetAppeal() >= row.m_iRequiredAppeal)
            total += row.m_iYieldChange;
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x291efb0
void Instance::AddYieldAdjacencyBonusMirror(GameCore::YieldTypes eYieldToMirror, GameCore::YieldTypes eYieldToGrant) {
    auto it = eastl::find_if(m_aYieldAdjacencyMirrors.edit().begin(), m_aYieldAdjacencyMirrors.edit().end(),
        [eYieldToMirror, eYieldToGrant](const AdjacencyBonusMirror& row) {
            return row.m_eYieldToMirror == eYieldToMirror && row.m_eYieldToGrant == eYieldToGrant;
        });
    if (it != m_aYieldAdjacencyMirrors.edit().end()) {
        it->m_iMirrorCount = static_cast<int>(unsigned(it->m_iMirrorCount) + 1);
        return;
    }
    AdjacencyBonusMirror row;
    row.m_eYieldToGrant = eYieldToGrant;
    row.m_eYieldToMirror = eYieldToMirror;
    row.m_iMirrorCount = 1;
    m_aYieldAdjacencyMirrors.edit().push_back(row);
}

// Linux XP2 RVA 0x291f0b0
void Instance::RemoveYieldAdjacencyBonusMirror(GameCore::YieldTypes eYieldToMirror, GameCore::YieldTypes eYieldToGrant) {
    auto it = eastl::find_if(m_aYieldAdjacencyMirrors.edit().begin(), m_aYieldAdjacencyMirrors.edit().end(),
        [eYieldToMirror, eYieldToGrant](const AdjacencyBonusMirror& row) {
            return row.m_eYieldToMirror == eYieldToMirror && row.m_eYieldToGrant == eYieldToGrant;
        });
    if (it == m_aYieldAdjacencyMirrors.edit().end()) return;
    const int count = it->m_iMirrorCount;
    it->m_iMirrorCount = static_cast<int>(unsigned(count) - 1);
    if (count <= 1) {
        m_aYieldAdjacencyMirrors.edit().erase(it);
    }
}

// Linux XP2 RVA 0x291f4e0
int Instance::GetAllCalculatedTourismAdjacencyYieldModifier() const {
    unsigned total = 0;
    for (int i = 0; i < NUM_YIELD_TYPES; ++i)
        if (CalculateTourismAdjacencyYieldModifier(YieldTypes(i)) > 0)
            total += CalculateTourismAdjacencyYieldModifier(YieldTypes(i));
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x291f540
int Instance::CalculateTourismAdjacencyYieldModifier(GameCore::YieldTypes eYield) const {
    if (GetTourismAdjacencyYieldModifier(eYield) <= 0) return 0;
    return static_cast<int>(GetAdjacencyYield(eYield, true) * GetTourismAdjacencyYieldModifier(eYield)) / 100;
}

// Linux XP2 RVA 0x291f5e0
GameCore::DomainTypes Instance::GetMilitaryDomain() const {
    const auto* def = GetDefinition();
    if (!def) return DomainTypes::NO_DOMAIN;
    if (!std::strcmp(def->GetMilitaryDomain(), "DOMAIN_LAND")) return DomainTypes::DOMAIN_LAND;
    if (!std::strcmp(def->GetMilitaryDomain(), "DOMAIN_SEA")) return DomainTypes::DOMAIN_SEA;
    if (!std::strcmp(def->GetMilitaryDomain(), "DOMAIN_AIR")) return DomainTypes::DOMAIN_AIR;
    return DomainTypes::NO_DOMAIN;
}

// Linux XP2 RVA 0x291f6b0
int Instance::GetMaxDamage(GameCore::DefenseTypes eDefenseType) const {
    const auto* def = GetDefinition();
    if (!def) return 0;
    if (eDefenseType == DefenseTypes::DISTRICT_DEFENSE_GARRISON) {
        if (!def->GetHitPoints().IsValid()) return 0;
        return def->GetHitPoints().Get();
    }
    if (eDefenseType == DefenseTypes::DISTRICT_DEFENSE_OUTER &&
        GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON) > 0)
        return GetCity()->GetCombat().GetOuterDefenseHitPoints();
    return 0;
}

// Linux XP2 RVA 0x291f760
int Instance::GetDamage(GameCore::DefenseTypes eDefenseType) const {
    if (eDefenseType == DefenseTypes::DISTRICT_DEFENSE_OUTER) return m_iOuterDefensesDamage.get();
    if (eDefenseType == DefenseTypes::DISTRICT_DEFENSE_GARRISON) return m_iGarrisonDamage.get();
    return 0;
}

// Linux XP2 RVA 0x291f790
void Instance::SetDamage(GameCore::DefenseTypes eDefenseType, int iNewValue) {
    const int value = Utilities::Range(iNewValue, 0, GetMaxDamage(eDefenseType));
    if (eDefenseType != DefenseTypes::DISTRICT_DEFENSE_GARRISON &&
        eDefenseType != DefenseTypes::DISTRICT_DEFENSE_OUTER) return;
    int old;
    if (eDefenseType == DefenseTypes::DISTRICT_DEFENSE_GARRISON) {
        old = m_iGarrisonDamage.get();
        m_iGarrisonDamage = value;
    } else {
        old = m_iOuterDefensesDamage.get();
        m_iOuterDefensesDamage = value;
    }
    if (old != value)
        Reporting::Event::Send(Reporting::Event::Type(0xf74afc79, uint(eDefenseType)), GetComponentID(), value, old);
}

// Linux XP2 RVA 0x291f840
void Instance::ChangeDamage(GameCore::DefenseTypes eDefenseType, int iChange, GameCore::PlayerTypes eAttackingPlayer) {
    if (eDefenseType == DefenseTypes::DISTRICT_DEFENSE_GARRISON && eAttackingPlayer != PlayerTypes::NO_PLAYER &&
        !Player::Manager::GetInstance().GetPlayer(eAttackingPlayer).IsMajor() && IsCityCenter() &&
        !Rules::Players::Get().CanRaze(GetCity(), eAttackingPlayer)) {
        iChange = std::min(iChange, static_cast<int>(GetMaxDamage(eDefenseType) - GetDamage(eDefenseType) - 1));
    }
    SetDamage(eDefenseType, static_cast<int>(unsigned(GetDamage(eDefenseType)) + iChange));
    if (iChange > 0) SetLastTurnDamaged(Context::Globals::GetGame()->GetCurrentGameTurn());
}

// Linux XP2 RVA 0x291f950
GameCore::FixedPoint Instance::GetBaseDefenseStrength() const {
    FixedPoint xStrength(0);
    const auto * const pkDefinition = GetDefinition();
    if (pkDefinition && pkDefinition->GetHitPoints().IsValid() && pkDefinition->GetHitPoints().Get() > 0) {
        const auto & kOwningPlayer = Context::Globals::GetPlayer(GetOwner());
        GameCore::PlayerTypes eStrengthPlayer =
            kOwningPlayer.IsFreeCities() ? GetCity()->GetOriginalOwner() : GetOwner();
        xStrength = FixedPoint(Context::Globals::GetPlayer(eStrengthPlayer).GetStats().GetMaxMeleeStrengthTrained()) -
            FixedPoint(Context::Globals::GetParameters()->COMBAT_GARRISON_MILITIA_MODIFIER());
    }
    return xStrength;
}

// Linux XP2 RVA 0x291fa60
GameCore::FixedPoint Instance::GetBaseDefenseStrengthModifiers(GameCore::Combat::Results * pkResults,
                                                                 bool bIgnoreDefensiveUnit) const {
    FixedPoint xStrength(0);
    FixedPoint xBaseStrength = GetBaseDefenseStrength();
    const auto * const pkDefinition = GetDefinition();
    if (!pkDefinition || !pkDefinition->GetHitPoints().IsValid() || 0 >= pkDefinition->GetHitPoints().Get())
        return xStrength;

    auto * pkUnit = GameCore::Combat::Manager::GetBestDefender(GetLocation(), PlayerTypes::NO_PLAYER,
        PlayerTypes::NO_PLAYER, nullptr, 0x10);
    if (pkUnit && !bIgnoreDefensiveUnit) {
        FixedPoint xUnitStrength(pkUnit->GetCombat(false));
        xUnitStrength -= Rules::Combat::Get().GetStrengthReductionForDamage(
            pkUnit->GetDamage() * 100 / Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS(),
            pkUnit->GetCombatModifiers().GetStrengthReductionForDamageModifier(), -1, nullptr);
        if (xUnitStrength > xBaseStrength) {
            xStrength = xUnitStrength - xBaseStrength;
            if (pkResults && xStrength.Round() > 0) {
                Localization::String szString = Localization::Lookup("LOC_COMBAT_PREVIEW_DISTRICT_GARRISONED_UNIT_BONUS");
                szString << xStrength.Round();
                szString << Localization::Lookup(pkUnit->GetName());
                pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                    ::GameCore::Combat::Member::PreviewTextType(6), szString);
            }
        }
    }

    if (HasWalls()) {
        const auto & kBuildingDefinitions = Definitions::GetBuildingDefinitions();
        int iStrMod = 0;
        for (int iI = 0; iI < static_cast<int>(kBuildingDefinitions.GetCount()); ++iI) {
            const auto eBuilding = static_cast<BuildingTypes>(iI);
            if (GetCity()->GetBuildings().HasBuilding(eBuilding))
                iStrMod += kBuildingDefinitions.At(uint(eBuilding))->GetOuterDefenseStrength();
        }
        if (iStrMod > 0) {
            int iOuterDefenseStrengthModifier = GetCity()->GetCombat().GetOuterDefenseStrengthModifier();
            xStrength += FixedPoint(iStrMod + iOuterDefenseStrengthModifier);
            if (pkResults) {
                Localization::String szString = Localization::Lookup("LOC_COMBAT_PREVIEW_DISTRICT_WALLS_BONUS");
                szString << iStrMod;
                pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                    ::GameCore::Combat::Member::PreviewTextType(6), szString);
                if (iOuterDefenseStrengthModifier > 0) {
                    Localization::String szEnhancedWalls = Localization::Lookup("LOC_COMBAT_PREVIEW_DISTRICT_ENHANCED_WALLS_BONUS");
                    szEnhancedWalls << iOuterDefenseStrengthModifier;
                    pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                        ::GameCore::Combat::Member::PreviewTextType(6), szEnhancedWalls);
                }
            }
        }
    }

    FixedPoint xBonusFromDistricts(0);
    int iBonusFromDistricts = 0;
    const auto & kPlayerDistricts = Context::Globals::GetPlayer(GetOwner()).GetDistricts();
    const auto & kCityDistricts = GetCity()->GetDistricts();
    for (auto it = kCityDistricts.Begin(); it != kCityDistricts.End(); ++it) {
        auto * pkDistrict = kPlayerDistricts.Find(*it);
        if (!pkDistrict || !pkDistrict->IsComplete() || pkDistrict->IsPillaged()) continue;
        const auto * pkDistrictDefinition = Definitions::GetDistrictDefinitions().Find(pkDistrict->GetTypeHash());
        iBonusFromDistricts += pkDistrictDefinition->GetCityStrengthModifier();
    }
    if (iBonusFromDistricts > 0) {
        xStrength += FixedPoint(iBonusFromDistricts);
        if (pkResults) {
            Localization::String szString = Localization::Lookup("LOC_COMBAT_PREVIEW_DISTRICT_STRENGTH_BONUS");
            szString << iBonusFromDistricts;
            pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                ::GameCore::Combat::Member::PreviewTextType(6), szString);
        }
    }

    const auto & kPlayerInfluence = Context::Globals::GetPlayer(GetOwner()).GetInfluence();
    if (kPlayerInfluence.CanReceiveInfluence()) {
        int iHighestEnvoyCount = kPlayerInfluence.GetMostTokensReceived();
        if (iHighestEnvoyCount > 0) {
            FixedPoint xStrFromInfluence = FixedPoint(iHighestEnvoyCount) *
                FixedPoint(Context::Globals::GetParameters()->COMBAT_STRENGTH_FROM_ENVOYS());
            xStrength += xStrFromInfluence;
            if (pkResults && xStrFromInfluence > FixedPoint(0)) {
                Localization::String szString = Localization::Lookup("LOC_COMBAT_PREVIEW_ENVOY_STRENGTH_BONUS");
                szString << xStrFromInfluence.AsInt();
                pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                    ::GameCore::Combat::Member::PreviewTextType(6), szString);
            }
        }
    }

    const FixedPoint xInnerDefenseStrengthModifier(GetCity()->GetCombat().GetInnerDefenseStrengthModifier());
    xStrength += xInnerDefenseStrengthModifier;
    if (pkResults && xInnerDefenseStrengthModifier.AsInt() > 0) {
        Localization::String szString = Localization::Lookup("LOC_COMBAT_PREVIEW_DISTRICT_PALACE_BONUS");
        szString << xInnerDefenseStrengthModifier.AsInt();
        pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
            ::GameCore::Combat::Member::PreviewTextType(6), szString);
    }
    return xStrength;
}

// Linux XP2 RVA 0x29200f0
GameCore::FixedPoint Instance::GetDefenseStrength(bool bIgnoreDefensiveUnit) const {
    return GetBaseDefenseStrength() + GetBaseDefenseStrengthModifiers(nullptr, bIgnoreDefensiveUnit);
}

// Linux XP2 RVA 0x2920150
GameCore::FixedPoint Instance::GetAttackStrength(bool bIgnoreDamage) const {
    const bool canAttack = HasWalls() || bIgnoreDamage;
    FixedPoint strength = canAttack
        ? FixedPoint(Context::Globals::GetPlayer(GetOwner()).GetStats().GetMaxRangedStrengthTrained())
        : FixedPoint(0);
    if (canAttack) strength += GetCity()->GetCombat().GetRangedStrikeStrengthModifier();
    return strength;
}

// Linux XP2 RVA 0x29201f0
void Instance::ChangeRemainingAttackCount(int iDelta) {
    m_iRemainingAttacks += iDelta;
    if (m_iRemainingAttacks.get() < 0) m_iRemainingAttacks = 0;
}

// Linux XP2 RVA 0x2920480
void Instance::SetSiegeStatus(bool bIsUnderSiege) {
    if (bIsUnderSiege == m_bUnderSiege.get()) return;
    m_bUnderSiege = bIsUnderSiege;
    Reporting::Event::Send(0xfbada2c8, GetCity()->GetComponentID(), int(m_bUnderSiege.get()));
}

// Linux XP2 RVA 0x29205b0
int Instance::GetAttackRange() const {
    if ((GetAttackStrength(false) > FixedPoint(0))) {
        const auto* def = Definitions::GetDistrict_XP2Definitions().Find(GetTypeHash());
        if (!def) return 0;
        const unsigned range = def->GetAttackRange();
        return static_cast<int>(range + GetCity()->GetCombat().GetAttackRangeModifier());
    }
    return 0;
}

} // namespace GameCore::District

// Linux XP2 RVA 0x2920990
bool GameCore::District::Instance::RestoreVisualState() {
    Reporting::Event::Send(0xc3183902u, GetComponentID(), GetLocation(), (IsComplete() ? 100 : GetCity()->GetBuildQueue().GetPercentComplete(GetType())), 0);
    RestoreVisibility();
    return true;
}

// Linux XP2 RVA 0x2920a20
bool GameCore::District::Instance::RestoreVisibility() {
    const int state = static_cast<int>(Context::Globals::GetLocalPlayerVisibility().GetRevealedState(GetLocation()));
    if (state)
        Reporting::Event::Send(0x28d6ebbeu, GetComponentID(), state);
    return true;
}

#include "Reconstruction/inc/AutoVariableBodies.hpp"

// Linux XP2 RVA 0x2920b50
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::District::AppealYieldChange & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2920b00
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::District::AdjacencyBonusMirror & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::District {

// Linux XP2 RVA 0x291d3f0
AutoVariableString AdjacencyBonusMirror::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eYieldToMirror=%i, m_eYieldToGrant=%i, m_iMirrorCount=%i",
        m_eYieldToMirror, m_eYieldToGrant, m_iMirrorCount);
    return text;
}

// Linux XP2 RVA 0x291d450
AutoVariableString AppealYieldChange::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eYield=%i, m_iMinimumAppeal=%i, m_iYieldChange=%i",
        m_eYield, m_iRequiredAppeal, m_iYieldChange);
    return text;
}

// Linux XP2 RVA 0x291e680
bool Instance::IsBarbarian() const {
    return Context::Globals::GetPlayer(GetOwner()).IsBarbarian();
}

// Linux XP2 RVA 0x291f1a0
void Instance::AddAppealYieldChange(GameCore::YieldTypes eYield, int iRequiredAppeal, int iYieldChange) {
    const AppealYieldChange row{eYield, iRequiredAppeal, iYieldChange};
    m_aAppealYieldChanges.edit().push_back(row);
}

// Linux XP2 RVA 0x291f1d0
void Instance::RemoveAppealYieldChange(GameCore::YieldTypes eYield, int iRequiredAppeal, int iYieldChange) {
    auto it = eastl::find_if(m_aAppealYieldChanges.edit().begin(), m_aAppealYieldChanges.edit().end(),
        [eYield, iRequiredAppeal, iYieldChange](const AppealYieldChange& row) {
            return row.m_eYield == eYield && row.m_iRequiredAppeal == iRequiredAppeal &&
                row.m_iYieldChange == iYieldChange;
        });
    if (it != m_aAppealYieldChanges.edit().end())
        if (it != m_aAppealYieldChanges.edit().end())
            m_aAppealYieldChanges.edit().erase(it);
}

// Linux XP2 RVA 0x291f2d0
void Instance::SetGreatPersonPointChange(GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint xValue) {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(m_aGreatPersonPointChanges.get().size())) return;
    m_aGreatPersonPointChanges.edit()[index] = xValue;
}

// Linux XP2 RVA 0x29207a0
int Instance::GetAirUnitCount() const {
    const auto & kChildren = ObjectPairing::Manager::GetInstance().GetChildren(GetComponentID());
    int iUnitCount = 0;
    for (auto it = kChildren.begin(); it != kChildren.end(); ++it) {
        if (it->GetType() != Player::ComponentID::UNIT) continue;
        const auto & pkPlayer = Context::Globals::GetPlayer(GetOwner());
        const auto & pkPlayerUnits = pkPlayer.GetUnits();
        Unit::Instance * pkUnit = pkPlayerUnits.Find(it->GetID());
        if (pkUnit && pkUnit->GetDomain() == DomainTypes::DOMAIN_AIR) ++iUnitCount;
    }
    return iUnitCount;
}

// Linux XP2 RVA 0x2920ae0
void Instance::SetCityID(GameCore::IDType idCity) {
    m_iCityID = idCity;
}

} // namespace GameCore::District
