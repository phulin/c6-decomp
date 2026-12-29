#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_Repository.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include <deque>

namespace Serialization {

static const int CurrentVersion = 4;

// Linux XP2 RVA 0x2a1f610
OStream& operator<<(OStream& stream, const GameCore::GameSummary::Instance& value) {
    stream << CurrentVersion;
    stream << value.m_OldRepository;
    stream << value.m_Repository;
    return stream;
}

// Linux XP2 RVA 0x2a1f660
IStream& operator>>(IStream& stream, GameCore::GameSummary::Instance& value) {
    unsigned version;
    stream >> version;
    stream >> value.m_OldRepository;
    if (version >= 4) stream >> value.m_Repository;
    value.InternalUpdateDataSetReferences(false);
    return stream;
}

} // namespace Serialization

#include "Reconstruction/inc/c6elems.hpp"
#include "Reconstruction/src/MSVC2012.inl"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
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
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/Core/Common/Autoplay_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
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

// (conversion instantiation removed)

namespace GameCore::GameSummary {

// Linux XP2 RVA 0x2a21ee0
Instance::Instance(GameCore::Game::Instance * pkParent)
    : m_pkParent(pkParent), m_bTransferredData(false) {}

} // namespace GameCore::GameSummary

#include "Civ6/Src/GameCore/Shared/GameSummary_DataProviders.h"
#include "Reconstruction/src/GameCore/Interfaces/IHallofFame1.hpp"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"

#include <chrono>
#include <ctime>
#include <map>
#include <string>
#include <tuple>

namespace GameCore::GameSummary {

// Linux XP2 RVA 0x2a1f6b0
void Instance::InternalUpdateDataSetReferences(bool bFullCreate) {
    using CollectionType = Shared::GameSummaryRepository::CollectionType;
    using DataSetMapType = std::map<std::uint64_t,
        std::tuple<DataSetType *, std::string, std::string, std::string, bool,
                   CollectionType>>;
    std::MSVC2012::hash<std::string> hasher;

    m_CultureDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalGoldDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalCitiesBuiltDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalDistrictsBuiltDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalWondersBuiltDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalBuildingsBuiltDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalCitiesCapturedDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalCitiesLostDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalCitiesDestroyedDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalWarsDeclaredDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalWarsAgainstPlayerDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalWarsWonDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalCombatsDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalUnitsDestroyedDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalPlayerUnitsDestroyedDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalReligionsFoundedDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalPantheonsFoundedDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_GreatPeopleEarnedDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_ScorePerTurnDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_SciencePerTurnDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_FaithPerTurnDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_EraScorePerTurnDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalGovernorsDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalGovernorTitlesDataSet = Shared::GameSummaryRepository::InvalidDataSet;

    DataSetMapType memberMap = {
        std::make_pair(hasher("REPLAYDATASET_CULTURE"),
            std::make_tuple(&m_CultureDataSet, "REPLAYDATASET_CULTURE",
                "LOC_HOF_GRAPH_PLAYER_CULTURE", "", true,
                CollectionType::DATA_TOTAL)),
        std::make_pair(hasher("REPLAYDATASET_TOTALGOLD"),
            std::make_tuple(&m_TotalGoldDataSet, "REPLAYDATASET_TOTALGOLD",
                "LOC_HOF_GRAPH_PLAYER_GOLD", "", true,
                CollectionType::DATA_TOTAL)),
        std::make_pair(hasher("REPLAYDATASET_TOTALCITIESBUILT"),
            std::make_tuple(&m_TotalCitiesBuiltDataSet, "REPLAYDATASET_TOTALCITIESBUILT",
                "LOC_HOF_GRAPH_PLAYER_CITIES_FOUNDED", "", true,
                CollectionType::DATA_DELTA)),
        std::make_pair(hasher("REPLAYDATASET_TOTALDISTRICTSBUILT"),
            std::make_tuple(&m_TotalDistrictsBuiltDataSet, "REPLAYDATASET_TOTALDISTRICTSBUILT",
                "LOC_HOF_GRAPH_PLAYER_DISTRICTS", "", true,
                CollectionType::DATA_DELTA)),
        std::make_pair(hasher("REPLAYDATASET_TOTALWONDERSBUILT"),
            std::make_tuple(&m_TotalWondersBuiltDataSet, "REPLAYDATASET_TOTALWONDERSBUILT",
                "LOC_HOF_GRAPH_PLAYER_WONDERS", "", true,
                CollectionType::DATA_DELTA)),
        std::make_pair(hasher("REPLAYDATASET_TOTALBUILDINGSBUILT"),
            std::make_tuple(&m_TotalBuildingsBuiltDataSet, "REPLAYDATASET_TOTALBUILDINGSBUILT",
                "LOC_HOF_GRAPH_PLAYER_BUILDINGS", "", true,
                CollectionType::DATA_DELTA)),
        std::make_pair(hasher("REPLAYDATASET_TOTALCITIESCAPTURED"),
            std::make_tuple(&m_TotalCitiesCapturedDataSet, "REPLAYDATASET_TOTALCITIESCAPTURED",
                "LOC_HOF_GRAPH_PLAYER_CITIES_CAPTURED", "", true,
                CollectionType::DATA_DELTA)),
        std::make_pair(hasher("REPLAYDATASET_TOTALCITIESLOST"),
            std::make_tuple(&m_TotalCitiesLostDataSet, "REPLAYDATASET_TOTALCITIESLOST",
                "LOC_HOF_GRAPH_PLAYER_CITIES_LOST", "", true,
                CollectionType::DATA_DELTA)),
        std::make_pair(hasher("REPLAYDATASET_TOTALCITIESDESTROYED"),
            std::make_tuple(&m_TotalCitiesDestroyedDataSet, "REPLAYDATASET_TOTALCITIESDESTROYED",
                "LOC_REPLAYDATASET_TOTALCITIESDESTROYED_NAME", "", true,
                CollectionType::DATA_DELTA)),
        std::make_pair(hasher("REPLAYDATASET_TOTALWARSDECLARED"),
            std::make_tuple(&m_TotalWarsDeclaredDataSet, "REPLAYDATASET_TOTALWARSDECLARED",
                "LOC_HOF_GRAPH_PLAYER_WARS_DECLARED", "", true,
                CollectionType::DATA_DELTA)),
        std::make_pair(hasher("REPLAYDATASET_TOTALWARSAGAINSTPLAYER"),
            std::make_tuple(&m_TotalWarsAgainstPlayerDataSet, "REPLAYDATASET_TOTALWARSAGAINSTPLAYER",
                "LOC_HOF_GRAPH_PLAYER_WARS_RECEIVED", "", true,
                CollectionType::DATA_DELTA)),
        std::make_pair(hasher("REPLAYDATASET_TOTALWARSWON"),
            std::make_tuple(&m_TotalWarsWonDataSet, "REPLAYDATASET_TOTALWARSWON",
                "LOC_REPLAYDATASET_TOTALWARSWON_NAME", "", false,
                CollectionType::DATA_DELTA)),
        std::make_pair(hasher("REPLAYDATASET_TOTALCOMBATS"),
            std::make_tuple(&m_TotalCombatsDataSet, "REPLAYDATASET_TOTALCOMBATS",
                "LOC_HOF_GRAPH_PLAYER_COMBATS", "", true,
                CollectionType::DATA_DELTA)),
        std::make_pair(hasher("REPLAYDATASET_TOTALUNITSDESTROYED"),
            std::make_tuple(&m_TotalUnitsDestroyedDataSet, "REPLAYDATASET_TOTALUNITSDESTROYED",
                "LOC_HOF_GRAPH_PLAYER_UNITS_KILLED", "", true,
                CollectionType::DATA_DELTA)),
        std::make_pair(hasher("REPLAYDATASET_TOTALPLAYERUNITSDESTROYED"),
            std::make_tuple(&m_TotalPlayerUnitsDestroyedDataSet, "REPLAYDATASET_TOTALPLAYERUNITSDESTROYED",
                "LOC_HOF_GRAPH_PLAYER_UNITS_LOST", "", true,
                CollectionType::DATA_DELTA)),
        std::make_pair(hasher("REPLAYDATASET_TOTALRELIGIONSFOUNDED"),
            std::make_tuple(&m_TotalReligionsFoundedDataSet, "REPLAYDATASET_TOTALRELIGIONSFOUNDED",
                "LOC_REPLAYDATASET_TOTALRELIGIONSFOUNDED_NAME", "", true,
                CollectionType::DATA_DELTA)),
        std::make_pair(hasher("REPLAYDATASET_TOTALPANTHEONSFOUNDED"),
            std::make_tuple(&m_TotalPantheonsFoundedDataSet, "REPLAYDATASET_TOTALPANTHEONSFOUNDED",
                "LOC_REPLAYDATASET_TOTALPANTHEONSFOUNDED_NAME", "", false,
                CollectionType::DATA_DELTA)),
        std::make_pair(hasher("REPLAYDATASET_GREATPEOPLEEARNED"),
            std::make_tuple(&m_GreatPeopleEarnedDataSet, "REPLAYDATASET_GREATPEOPLEEARNED",
                "LOC_HOF_GRAPH_PLAYER_GREAT_PEOPLE", "", true,
                CollectionType::DATA_DELTA)),
        std::make_pair(hasher("REPLAYDATASET_SCOREPERTURN"),
            std::make_tuple(&m_ScorePerTurnDataSet, "REPLAYDATASET_SCOREPERTURN",
                "LOC_HOF_GRAPH_PLAYER_SCORE", "", true,
                CollectionType::DATA_TOTAL)),
        std::make_pair(hasher("REPLAYDATASET_SCIENCEPERTURN"),
            std::make_tuple(&m_SciencePerTurnDataSet, "REPLAYDATASET_SCIENCEPERTURN",
                "LOC_HOF_GRAPH_PLAYER_SCIENCE", "", true,
                CollectionType::DATA_TOTAL)),
        std::make_pair(hasher("REPLAYDATASET_FAITHPERTURN"),
            std::make_tuple(&m_FaithPerTurnDataSet, "REPLAYDATASET_FAITHPERTURN",
                "LOC_HOF_GRAPH_PLAYER_FAITH", "", true,
                CollectionType::DATA_TOTAL)),
        std::make_pair(hasher("REPLAYDATASET_ERASCORE"),
            std::make_tuple(&m_EraScorePerTurnDataSet, "REPLAYDATASET_ERASCORE",
                "LOC_HOF_GRAPH_PLAYER_ERASCORE", "", true,
                CollectionType::DATA_TOTAL)),
        std::make_pair(hasher("REPLAYDATASET_GOVERNORS"),
            std::make_tuple(&m_TotalGovernorsDataSet, "REPLAYDATASET_GOVERNORS",
                "LOC_REPLAYDATASET_GOVERNORS_NAME", "", true,
                CollectionType::DATA_DELTA)),
        std::make_pair(hasher("REPLAYDATASET_GOVERNORTITLES"),
            std::make_tuple(&m_TotalGovernorTitlesDataSet, "REPLAYDATASET_GOVERNORTITLES",
                "LOC_REPLAYDATASET_GOVERNORTITLES_NAME", "", true,
                CollectionType::DATA_DELTA))
    };

    if (!bFullCreate) {
        uint dataSetLength = m_OldRepository.GetDataSetCount();
        for (uint dataSetIdx = 0; dataSetIdx < dataSetLength; ++dataSetIdx) {
            const char * dataSetName = m_OldRepository.GetDataSetName(dataSetIdx);
            auto findMember = memberMap.find(hasher(std::string(dataSetName)));
            if (findMember != memberMap.end()) {
                auto& setDetails = findMember->second;
                if (m_OldRepository.UpdateDataSetDisplayInfo(
                        dataSetIdx, std::get<2>(setDetails),
                        std::get<3>(setDetails), std::get<4>(setDetails),
                        std::get<5>(setDetails)))
                    *std::get<0>(setDetails) = dataSetIdx;
            }
        }
    }

    for (auto createSet : memberMap) {
        auto& setDetails = createSet.second;
        if (*std::get<0>(setDetails) == Shared::GameSummaryRepository::InvalidDataSet)
            *std::get<0>(setDetails) = m_OldRepository.AddDataSet(
                std::get<1>(setDetails), std::get<2>(setDetails),
                std::get<3>(setDetails), std::get<4>(setDetails),
                std::get<5>(setDetails));
    }
}

// Linux XP2 RVA 0x2a21f40
void Instance::Initialize() {
    if (!m_pkParent) return;
    m_bTransferredData = false;

    // Linux XP2 RVA 0x2a24b00
    Listen(m_pkParent->GetSignals().PlayerDefeated.Subscribe(
        [this](GameCore::PlayerTypes player, GameCore::DefeatTypes) {
            if (GameCore::Game::Autoplay::Manager::IsActive()) return;
            if (GameCore::Context::Globals::GetConfiguration()->GetGameMode()
                == GameCore::Configuration::GameModeTypes::HOTSEAT) {
                const auto& aliveMajors = m_pkParent->GetPlayerManager().GetAliveMajors();
                for (auto* const& aliveMajor : aliveMajors) {
                    if (aliveMajor && aliveMajor->GetID() != player
                        && aliveMajor->IsHuman() && aliveMajor->IsAlive()) return;
                }
            } else if (m_pkParent->GetLocalPlayer() != player) {
                return;
            }
            TransferDataToHallofFame();
        }));
    Listen(m_pkParent->GetSignals().TeamVictorious.Subscribe(
        [this](GameCore::TeamTypes, GameCore::VictoryTypes) {
            if (!GameCore::Game::Autoplay::Manager::IsActive())
                TransferDataToHallofFame();
        }));
    Listen(m_pkParent->GetSignals().OnGameTurnStarted.Subscribe(
        [this](uint turn) { GatherPerTurnStatistics(turn); }));
    Listen(m_pkParent->GetSignals().OnCityBuilt.Subscribe(
        [this](GameCore::City::Instance * city, bool) { OnCityBuilt(city); }));
    Listen(m_pkParent->GetSignals().OnBuildingConstructed.Subscribe(
        [this](GameCore::City::Instance * city, GameCore::BuildingTypes building,
               int plot, bool originalConstruction) {
            OnBuildingConstructed(city, building, plot, originalConstruction);
        }));
    Listen(m_pkParent->GetSignals().OnDistrictConstructed.Subscribe(
        [this](GameCore::District::Instance * district, bool) {
            OnDistrictConstructed(district);
        }));
    Listen(m_pkParent->GetSignals().OnCityConquered.Subscribe(
        [this](GameCore::PlayerTypes player, const GameCore::City::Instance * city) {
            OnCityConquered(player, city);
        }));
    Listen(m_pkParent->GetSignals().OnCityLiberated.Subscribe(
        [this](GameCore::PlayerTypes player, const GameCore::City::Instance * city) {
            OnCityLiberated(player, city);
        }));
    Listen(m_pkParent->GetSignals().OnCityRazed.Subscribe(
        [this](GameCore::PlayerTypes player, GameCore::City::Instance * city) {
            OnCityRazed(player, city);
        }));
    Listen(m_pkParent->GetSignals().OnWarDeclared.Subscribe(
        [this](GameCore::Player::Instance * attacker, GameCore::Player::Instance * defender,
               GameCore::WarTypes warType, bool) {
            OnWarDeclared(attacker, defender, warType);
        }));
    Listen(m_pkParent->GetSignals().OnCombatOccurred.Subscribe(
        [this](const GameCore::Combat::Results& result) { OnCombatOccurred(result); }));
    Listen(m_pkParent->GetSignals().OnReligionFounded.Subscribe(
        [this](GameCore::PlayerTypes player, GameCore::ReligionTypes religion) {
            OnReligionFounded(player, religion);
        }));
    Listen(m_pkParent->GetSignals().OnPantheonFounded.Subscribe(
        [this](GameCore::PlayerTypes player, GameCore::BeliefTypes belief) {
            OnPantheonFounded(player, belief);
        }));
    Listen(m_pkParent->GetSignals().OnGreatPersonCreated.Subscribe(
        [this](GameCore::Unit::Instance * unit,
               GameCore::GreatPersonIndividualTypes individual,
               GameCore::YieldTypes, int) {
            OnGreatPersonCreated(unit, individual);
        }));
    Listen(m_pkParent->GetSignals().OnCityRenamed.Subscribe(
        [this](const GameCore::City::Instance& city) { OnCityNameChanged(city); }));
    Listen(m_pkParent->GetSignals().OnGovernorAppointed.Subscribe(
        [this](const GameCore::Governor::Instance * governor) {
            OnGovernorAppointed(governor);
        }));
    Listen(m_pkParent->GetSignals().OnGovernorPromoted.Subscribe(
        [this](const GameCore::Governor::Instance * governor,
               GameCore::GovernorPromotionTypes promotion) {
            OnGovernorPromoted(governor, promotion);
        }));

    InternalUpdateDataSetReferences(true);
    auto& types = Registry<IDataProvider>::GetTypes();
    for (auto& type : types) type->Initialize(this);
}

// Linux XP2 RVA 0x2a22ae0
void Instance::InitializeExistingGame() {
    const auto eLocalPlayer = m_pkParent->GetLocalPlayer();
    if (eLocalPlayer == PlayerTypes::NO_PLAYER) return;
    if (!Context::Globals::GetConfiguration()->IsPlayByCloud()) return;

    const Player::Manager& players = m_pkParent->GetPlayerManager();
    const auto& player = players.GetPlayer(eLocalPlayer);
    bool bAlive = true;
    if (player.IsParticipant() && player.WasEverAlive()) bAlive = player.IsAlive();
    if (bAlive && m_pkParent->GetVictoryManager().GetWinningTeam() == TeamTypes::NO_TEAM) return;
    TransferDataToHallofFame();
}

// Linux XP2 RVA 0x2a22b70
void Instance::TransferDataToHallofFame() {
    if (m_bTransferredData) return;

    auto& types = Registry<IDataProvider>::GetTypes();
    for (auto& type : types) type->ProvideData();
    m_bTransferredData = true;

    auto* pEngine = Context::Globals::GetEngineUtility();
    if (!pEngine) return;
    auto* pHallofFame = pEngine->GetHallofFame();
    if (!pHallofFame) return;
    const auto* pConfiguration = Context::Globals::GetConfiguration();
    if (!pConfiguration) return;

    const std::time_t uiTime = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    const auto eGameMode = pConfiguration->GetGameMode();
    const auto eWinner = m_pkParent->GetVictoryManager().GetWinningTeam();
    const auto eVictory = m_pkParent->GetVictoryManager().GetWinningVictoryType();
    const uint uiStartTurn = m_pkParent->GetGameStartTurn();
    const uint uiCurrentTurn = m_pkParent->GetCurrentGameTurn();
    const auto eGameSpeed = pConfiguration->GetGameSpeedType();
    const auto eStartEra = pConfiguration->GetStartEra();
    const auto eMapSize = pConfiguration->GetMapConfiguration().GetMapSize();
    const char* szRuleset = pConfiguration->GetRuleSet();
    const char* szStartEra = Types::GetName(eStartEra);
    const char* szGameSpeed = Types::GetName(eGameSpeed);
    const char* szMapSize = Types::GetName(eMapSize);
    const char* szVictory = eVictory != VictoryTypes::NO_VICTORY ? Types::GetName(eVictory) : nullptr;

    ::Path::FixedBuffer szMapPath;
    pConfiguration->GetMapConfiguration().GetScript(szMapPath.GetBufferWriter(), szMapPath.GetBufferSize());
    ::String::Buffer<260, ::String::Encoding::UTF8> szMap;
    szMap.TranslateFrom<::String::Encoding::WIDE_CHAR>(szMapPath.c_str());

    if (!pHallofFame->BeginGameTransfer(szRuleset)) return;

    pHallofFame->SetRulesetType(szRuleset, szStartEra, "KIND_ERA", Types::GetDisplayName(eStartEra), nullptr);
    pHallofFame->SetRulesetType(szRuleset, szGameSpeed, "KIND_GAMESPEED", Types::GetDisplayName(eGameSpeed), nullptr);
    pHallofFame->SetRulesetType(szRuleset, szMapSize, "KIND_MAPSIZE", Types::GetDisplayName(eMapSize), nullptr);
    if (eVictory != VictoryTypes::NO_VICTORY)
        pHallofFame->SetRulesetType(szRuleset, szVictory, "KIND_VICTORY", Types::GetDisplayName(eVictory), nullptr);

    const int iTurnCount = uiCurrentTurn - uiStartTurn;
    const int iGame = pHallofFame->CreateGame(szRuleset, int(eGameMode), iTurnCount, szGameSpeed,
        szMapSize, szMap.c_str(), szStartEra, uiStartTurn, int(eWinner), szVictory, uiTime);
    if (iGame != 0) {
        // Linux XP2 RVA 0x2a23e30
        const auto NullIfEmpty = [](const std::string& text) -> const char* {
            return text.empty() ? nullptr : text.c_str();
        };

        using IdMap = std::MSVC2012::unordered_map<int, int, std::MSVC2012::hash<int>, std::equal_to<int>,
            std::allocator<std::pair<const int, int>>>;
        IdMap objectIds;
        IdMap playerIds;

        for (auto* const& pPlayer : m_pkParent->GetPlayerManager().GetWasEverAlive()) {
            if (pPlayer->IsScratch() || pPlayer->IsBarbarian() || pPlayer->IsObserver()) continue;

            const auto& playerConfiguration = pPlayer->GetConfiguration();
            const auto eDifficulty = playerConfiguration.GetHandicapTypeID();
            const char* szDifficulty = Types::GetName(eDifficulty);
            const bool bIsLocal = m_pkParent->GetLocalPlayer() == pPlayer->GetID();
            pHallofFame->SetRulesetType(szRuleset, szDifficulty, "KIND_DIFFICULTY", Types::GetDisplayName(eDifficulty), nullptr);

            int iPlayerObject = pHallofFame->CreateObject(iGame, 0, "Player", nullptr, -1, nullptr, nullptr);
            playerIds.emplace(int(pPlayer->GetID()), iPlayerObject);

            Localization::String playerName = Localization::Lookup(playerConfiguration.GetPlayerName());
            Localization::String civilizationName = Localization::Lookup(playerConfiguration.GetCivilizationShortDescription());
            pHallofFame->CreatePlayer(iPlayerObject, bIsLocal, pPlayer->IsAI(), pPlayer->IsMajor(),
                playerConfiguration.GetLeaderTypeName(false), playerName.toUTF8(),
                playerConfiguration.GetCivilizationTypeName(false), civilizationName.toUTF8(),
                szDifficulty, pPlayer->GetScore(), int(pPlayer->GetID()), int(pPlayer->GetTeam()));
        }

        {
            auto objects = m_Repository.GetObjects();
            for (const auto& object : objects) {
                if (object.ComponentId.GetType() != Player::ComponentID::PLAYER
                    && object.OwnerPlayer != PlayerTypes::NO_PLAYER) {
                    bool bHasOwner = false;
                    int iOwnerObject = 0;
                    const auto owner = playerIds.find(int(object.OwnerPlayer));
                    if (owner != playerIds.end()) {
                        iOwnerObject = owner->second;
                        bHasOwner = true;
                    }

                    std::string name;
                    if (!object.Name.empty()) name = object.Name.c_str();
                    ResolveObjectName(object, name);
                    if (!name.empty()) name = Localization::Lookup(name.c_str()).toUTF8();

                    if (bHasOwner) {
                        int iObject = pHallofFame->CreateObject(iGame, iOwnerObject, object.Type.c_str(),
                            NullIfEmpty(name), object.PlotIndex, object.ExtraData.c_str(), object.Icon.c_str());
                        objectIds.emplace(object.Id, iObject);
                    }
                } else {
                    const auto player = playerIds.find(int(object.ComponentId.GetOwner()));
                    if (player != playerIds.end()) objectIds.emplace(object.Id, player->second);
                }
            }
        }

        {
            auto rulesetTypes = m_Repository.GetRulesetTypes();
            for (const auto& type : rulesetTypes) {
                Localization::String name = Localization::Lookup(type.Name.c_str());
                pHallofFame->SetRulesetType(szRuleset, type.Type.c_str(), type.Kind.c_str(), name.toUTF8(), type.Icon.c_str());
            }
        }

        {
            auto dataPoints = m_Repository.GetDataPoints();
            for (const auto& entry : dataPoints) {
                if (!entry.IsValid()) continue;
                const auto& point = entry.Get();

                int iValueObject = 0;
                if (point.ValueObjectId != Object::InvalidId) {
                    const auto object = objectIds.find(point.ValueObjectId);
                    if (object == objectIds.end()) continue;
                    iValueObject = object->second;
                }

                const auto& value = point.ValueNumeric;
                if (point.ObjectId == Object::InvalidId) {
                    pHallofFame->SetGameDataPoint(point.Id.c_str(), iGame, point.ValueType.c_str(), iValueObject,
                        point.ValueString.c_str(), value.IsValid() ? value.Get() : 0, value.IsValid());
                } else {
                    const auto object = objectIds.find(point.ObjectId);
                    if (object == objectIds.end()) continue;
                    const int iObject = object->second;
                    pHallofFame->SetObjectDataPoint(point.Id.c_str(), iObject, point.ValueType.c_str(), iValueObject,
                        point.ValueString.c_str(), value.IsValid() ? value.Get() : 0, value.IsValid());
                }
            }
        }

        {
            auto dataSets = m_Repository.GetDataSets();
            for (const auto& entry : dataSets) {
                if (!entry.IsValid()) continue;
                const auto& dataSet = entry.Get();

                int iDataset;
                if (dataSet.ObjectId != Object::InvalidId) {
                    const auto object = objectIds.find(dataSet.ObjectId);
                    if (object == objectIds.end()) continue;
                    const int iObject = object->second;
                    iDataset = pHallofFame->CreateObjectDataset(dataSet.Id.c_str(), iObject, dataSet.Type.c_str());
                } else {
                    iDataset = pHallofFame->CreateGameDataset(dataSet.Id.c_str(), iGame, dataSet.Type.c_str());
                }

                if (iDataset != 0) {
                    for (const auto& value : dataSet.Values) {
                        const int x = value.first;
                        const int y = value.second;
                        pHallofFame->SetDatasetValue(iDataset, x, y);
                    }
                }
            }
        }
    }
    pHallofFame->FinishedGameTransfer();
}

// Linux XP2 RVA 0x2a23da0
void Instance::ResolveObjectName(const GameCore::GameSummary::Object & object, std::string & name) {
    if (!object.Type.matches("City")) return;
    const auto eOwner = object.OwnerPlayer;
    const Player::ComponentID cityId = object.ComponentId;
    const auto* pCity = Context::Globals::GetPlayer(eOwner).GetCities().Find(cityId.GetID());
    if (pCity && pCity->GetName()) name = pCity->GetName();
}

// Linux XP2 RVA 0x2a23e90
void Instance::GatherPerTurnStatistics(uint turn) {
    if (!m_pkParent) return;
    for (auto* const& pPlayer : m_pkParent->GetPlayerManager().GetAlive()) {
        if (pPlayer && pPlayer->IsAlive() && !pPlayer->IsBarbarian())
            GatherPerTurnPlayerStatistics(turn, *pPlayer);
    }
}

// Linux XP2 RVA 0x2a23f30
void Instance::GatherPerTurnPlayerStatistics(uint turn, const GameCore::Player::Instance & player) {
    const auto ePlayer = player.GetID();
    const FixedPoint xGold = player.GetTreasury().GetGoldBalance();
    const FixedPoint xCulture = player.GetCulture().GetCultureYield();
    const FixedPoint xScience = player.GetTechs().GetScienceYield();
    const FixedPoint xFaith = player.GetReligion().GetFaithYield();
    const int iScore = player.GetScore();
    const int iEraScore = Game::Eras::Get().GetPlayerCurrentScore(ePlayer);

    m_OldRepository.SetDataSetValue(m_TotalGoldDataSet, uint(ePlayer), turn, xGold);
    m_OldRepository.SetDataSetValue(m_CultureDataSet, uint(ePlayer), turn, xCulture);
    m_OldRepository.SetDataSetValue(m_SciencePerTurnDataSet, uint(ePlayer), turn, xScience);
    m_OldRepository.SetDataSetValue(m_FaithPerTurnDataSet, uint(ePlayer), turn, xFaith);
    m_OldRepository.SetDataSetValue(m_ScorePerTurnDataSet, uint(ePlayer), turn, iScore);
    m_OldRepository.SetDataSetValue(m_EraScorePerTurnDataSet, uint(ePlayer), turn, iEraScore);
}

// Linux XP2 RVA 0x2a24160
void Instance::OnBuildingConstructed(GameCore::City::Instance * city, GameCore::BuildingTypes constructedBuilding, int plotIndex, bool originalConstruction) {
    if (!m_pkParent || !city || !originalConstruction) return;
    const uint turn = m_pkParent->GetCurrentGameTurn();
    m_OldRepository.AddValueToDataSet(m_TotalBuildingsBuiltDataSet, uint(city->GetOwner()), turn, 1);
    if (Definitions::GetBuildingDefinitions().At(uint(constructedBuilding))->IsIsWonder())
        m_OldRepository.AddValueToDataSet(m_TotalWondersBuiltDataSet, uint(city->GetOwner()), turn, 1);
}

// Linux XP2 RVA 0x2a24240
void Instance::OnDistrictConstructed(GameCore::District::Instance * district) {
    if (m_pkParent && district && district->IsSpecialty())
        m_OldRepository.AddValueToDataSet(m_TotalDistrictsBuiltDataSet, uint(district->GetOwner()), m_pkParent->GetCurrentGameTurn(), 1);
}

// Linux XP2 RVA 0x2a242c0
void Instance::OnCityConquered(GameCore::PlayerTypes previousOwner, const GameCore::City::Instance * city) {
    if (!m_pkParent || !city) return;
    const uint turn = m_pkParent->GetCurrentGameTurn();
    m_OldRepository.AddValueToDataSet(m_TotalCitiesCapturedDataSet, uint(city->GetOwner()), turn, 1);
    m_OldRepository.AddValueToDataSet(m_TotalCitiesLostDataSet, uint(previousOwner), turn, 1);
}

// Linux XP2 RVA 0x2a24440
void Instance::OnWarDeclared(GameCore::Player::Instance * attacker, GameCore::Player::Instance * defender, GameCore::WarTypes warType) {
    if (!m_pkParent) return;
    if (attacker)
        m_OldRepository.AddValueToDataSet(m_TotalWarsDeclaredDataSet, uint(attacker->GetID()), m_pkParent->GetCurrentGameTurn(), 1);
    if (defender)
        m_OldRepository.AddValueToDataSet(m_TotalWarsAgainstPlayerDataSet, uint(defender->GetID()), m_pkParent->GetCurrentGameTurn(), 1);
}

// Linux XP2 RVA 0x2a24510
void Instance::OnCombatOccurred(const GameCore::Combat::Results & combatResult) {
    if (!m_pkParent) return;
    const uint turn = m_pkParent->GetCurrentGameTurn();
    const auto* pAttacker = combatResult.GetUnit(Combat::MEMBER_ATTACKER);
    const auto* pDefender = combatResult.GetUnit(Combat::MEMBER_DEFENDER);

    if (const auto* pMember = combatResult.GetCombatMember(Combat::MEMBER_ATTACKER))
        m_OldRepository.AddValueToDataSet(m_TotalCombatsDataSet, uint(pMember->GetPlayer()), turn, 1);
    if (const auto* pMember = combatResult.GetCombatMember(Combat::MEMBER_DEFENDER))
        m_OldRepository.AddValueToDataSet(m_TotalCombatsDataSet, uint(pMember->GetPlayer()), turn, 1);

    if (!pAttacker || !pDefender) return;
    if (pAttacker->IsDead()) {
        m_OldRepository.AddValueToDataSet(m_TotalUnitsDestroyedDataSet, uint(pDefender->GetOwner()), turn, 1);
        m_OldRepository.AddValueToDataSet(m_TotalPlayerUnitsDestroyedDataSet, uint(pAttacker->GetOwner()), turn, 1);
    }
    if (pDefender->IsDead()) {
        m_OldRepository.AddValueToDataSet(m_TotalUnitsDestroyedDataSet, uint(pAttacker->GetOwner()), turn, 1);
        m_OldRepository.AddValueToDataSet(m_TotalPlayerUnitsDestroyedDataSet, uint(pDefender->GetOwner()), turn, 1);
    }
}

// The new name goes into a copy of the list, so it is lost.
// Linux XP2 RVA 0x2a24850
void Instance::OnCityNameChanged(const GameCore::City::Instance & city) {
    auto objects = m_Repository.GetObjects();
    for (auto& object : objects) {
        if (object.Type.matches("City") && object.ComponentId == city.GetComponentID())
            object.Name = m_Repository.PoolString(city.GetName());
    }
}

// Linux XP2 RVA 0x2a23a70
void Instance::Uninitialize() {
    auto& types = Registry<IDataProvider>::GetTypes();
    for (auto& type : types) type->Shutdown();
    for (auto& handle : m_SignalHandles) handle.Unsubscribe();
    m_OldRepository.ClearDataSets();
}

// Linux XP2 RVA 0x2a23e70
GameCore::FixedPoint Instance::SumTurnDataForPlayer(GameCore::PlayerTypes player, uint turn, GameCore::GameSummary::DataSetType dataSet) const {
    return m_OldRepository.SumTurnDataForPlayer(dataSet, unsigned(player), turn);
}

} // namespace GameCore::GameSummary

#ifdef _MSC_VER

namespace GameCore::GameSummary {

int Instance::GetPlayerObjectId(PlayerTypes player) {
    const Player::ComponentID component(player, 0, Player::ComponentID::PLAYER);
    const auto id = m_Repository.FindObjectId("Player", PlayerTypes(-1), nullptr, component, -1, nullptr);
    if (id) return id;
    return m_Repository.CreateObject("Player", PlayerTypes(-1), nullptr, component, -1, nullptr, nullptr);
}

int Instance::GetCityObjectId(const City::Instance& city) {
    const auto component = city.GetComponentID();
    const auto id = m_Repository.FindFirstObjectId("City", city.GetOwner(), component, nullptr);
    if (id) return id;
    GetPlayerObjectId(city.GetOwner());
    return m_Repository.CreateObject("City", city.GetOwner(), city.GetName(), component,
                                     city.GetPlot()->GetIndex(), nullptr, nullptr);
}

int Instance::GetReligionObjectId(ReligionTypes type) {
    if (!Context::Globals::GetGame()) return 0;
    const auto* religion = Game::Religion::Get().GetReligion(type);
    if (!religion) return 0;
    const auto owner = religion->m_eFounder;
    const Player::ComponentID component(owner, static_cast<uint>(type), Player::ComponentID::GAME_RELIGION);
    const auto id = m_Repository.FindFirstObjectId("Religion", owner, component, nullptr);
    if (id) return id;
    GetPlayerObjectId(owner);
    return m_Repository.CreateObject("Religion", owner, religion->GetName().c_str(), component, -1, nullptr, nullptr);
}

} // namespace GameCore::GameSummary
#endif

using SummaryList = std::deque<GameCore::GameSummary::Object>;

// Linux XP2 RVA 0x2a25ac0
template std::deque<GameCore::GameSummary::Object>::deque(const SummaryList&);

namespace GameCore::GameSummary {

// Linux XP2 RVA 0x2a22890
void Instance::Listen(GameCore::Message::Handle handle) {
    m_SignalHandles.push_back(std::move(handle));
}

// Linux XP2 RVA 0x2a240e0
void Instance::OnCityBuilt(GameCore::City::Instance * city) {
    const uint turn = m_pkParent->GetCurrentGameTurn();
    if (m_pkParent && city && turn == city->GetTurnCityFounded())
        m_OldRepository.AddValueToDataSet(m_TotalCitiesBuiltDataSet, uint(city->GetOwner()), turn, 1);
}

// Linux XP2 RVA 0x2a24360
void Instance::OnCityLiberated(GameCore::PlayerTypes liberator, const GameCore::City::Instance * city) {
    if (m_pkParent && city)
        m_OldRepository.AddValueToDataSet(m_TotalCitiesLostDataSet, uint(city->GetOwner()), m_pkParent->GetCurrentGameTurn(), -1);
}

// Linux XP2 RVA 0x2a243d0
void Instance::OnCityRazed(GameCore::PlayerTypes previousOwner, const GameCore::City::Instance * city) {
    if (m_pkParent && city)
        m_OldRepository.AddValueToDataSet(m_TotalCitiesDestroyedDataSet, uint(previousOwner), m_pkParent->GetCurrentGameTurn(), 1);
}

// Linux XP2 RVA 0x2a24720
void Instance::OnReligionFounded(GameCore::PlayerTypes player, GameCore::ReligionTypes religionType) {
    if (m_pkParent)
        m_OldRepository.AddValueToDataSet(m_TotalReligionsFoundedDataSet, uint(player), m_pkParent->GetCurrentGameTurn(), 1);
}

// Linux XP2 RVA 0x2a24780
void Instance::OnPantheonFounded(GameCore::PlayerTypes player, GameCore::BeliefTypes belief) {
    if (m_pkParent)
        m_OldRepository.AddValueToDataSet(m_TotalPantheonsFoundedDataSet, uint(player), m_pkParent->GetCurrentGameTurn(), 1);
}

// Linux XP2 RVA 0x2a247e0
void Instance::OnGreatPersonCreated(GameCore::Unit::Instance * greatPerson, GameCore::GreatPersonIndividualTypes individualType) {
    if (m_pkParent && greatPerson)
        m_OldRepository.AddValueToDataSet(m_GreatPeopleEarnedDataSet, uint(greatPerson->GetOwner()), m_pkParent->GetCurrentGameTurn(), 1);
}

// Linux XP2 RVA 0x2a24950
void Instance::OnGovernorAppointed(const GameCore::Governor::Instance * governor) {
    if (m_pkParent && governor)
        m_OldRepository.AddValueToDataSet(m_TotalGovernorsDataSet, uint(governor->GetOwner()), m_pkParent->GetCurrentGameTurn(), 1);
}

// Linux XP2 RVA 0x2a249c0
void Instance::OnGovernorPromoted(const GameCore::Governor::Instance * governor, GameCore::GovernorPromotionTypes ePromotion) {
    if (m_pkParent && governor)
        m_OldRepository.AddValueToDataSet(m_TotalGovernorTitlesDataSet, uint(governor->GetOwner()), m_pkParent->GetCurrentGameTurn(), 1);
}

} // namespace GameCore::GameSummary
