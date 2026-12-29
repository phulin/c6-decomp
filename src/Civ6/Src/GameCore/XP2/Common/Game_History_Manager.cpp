#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Serialization {

static const int CurrentVersion = 2;

// Linux XP2 RVA 0x29d9e40
OStream& operator<<(OStream& stream, const GameCore::Game::History::Manager& value) {
    stream << CurrentVersion;
    stream << value.m_vkMomentList;
    stream << value.m_iTotalMomentsRecorded;
    return stream;
}

// Linux XP2 RVA 0x29d9e90
IStream& operator>>(IStream& stream, GameCore::Game::History::Manager& value) {
    int version;
    stream >> version;
    stream >> value.m_vkMomentList;
    ReadVersioned(stream, value.m_iTotalMomentsRecorded, version, 2, 0);
    return stream;
}

} // namespace Serialization

#include "Reconstruction/src/Platform/SourcePaths.hpp"
#include "Reconstruction/inc/c6elems.hpp"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"
#include "Reconstruction/inc/GameCore/Game/History/OnFindNewContinent/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/History/OnFindWonder/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/History/OnGreatPersonCreated/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/History/OnImprovementDestroyedByUnit/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/History/OnPantheonFounded/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/History/OnPlayerGaveInfluenceToken/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/History/OnPlayerLevyMilitary/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/History/OnPlayersMet/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/History/OnPlotTriggerGoodyHut/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/History/OnUnitTriggerGoodyHut/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/History/OnWarDeclared/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/History/OnWorldCircumnavigated/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Era_Shared.h"
#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Platform/Functions.hpp"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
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
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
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
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Palette.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_List.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHutSubType.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

namespace GameCore::Game::History {

uint Manager::ms_uiComponentIndex = ~0u;
uint Manager::ms_uiComponentID = 0;

// Linux XP2 RVA 0x29d9fc0
Manager * Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Game_History_Manager.cpp"),
        67, 51, 0) Manager();
}

// Linux XP2 RVA 0x29da030
Manager::Manager()
    : m_syncArchive(*this, AutoVariableString("GameHistoryManager"), AutoVariable::GetSyncManager()),
      m_vkMomentList(AutoVariableString("m_vkMomentList"), m_syncArchive),
      m_iTotalMomentsRecorded(AutoVariableString("m_iTotalMomentsRecorded"), m_syncArchive, 0, false),
      m_vSignalHandlers() {
    m_syncArchive.SetID(GameCore::Player::ComponentID(
        GameCore::PlayerTypes(-1), 0, GameCore::Player::ComponentID::GAME_HISTORYMANAGER).GetBits());
}

// Linux XP2 RVA 0x29d9f00
const GameCore::Game::History::Manager & Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x29d9f20
GameCore::Game::History::Manager & Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x29d9f40
void Manager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x29da1d0
void Manager::Initialize(GameCore::Game::IInstance * pkParent) {
    m_pkParent = pkParent;
    Data::TypedVariantManager::GetDefault().RegisterKey("MomentTypeHash");
    Data::TypedVariantManager::GetDefault().RegisterKey("MomentID");
    Reset();
    SubscribeToSignals();
}

// Linux XP2 RVA 0x29da220
void Manager::SubscribeToSignals() {
    if (!GameCore::Context::Globals::GetContext()->GetCapabilities()->HasCapability(0xf10572be)) return;

    m_vSignalHandlers.push_back(GameCore::Game::History::OnGreatPersonCreated::SubscribeToSignal());
    m_vSignalHandlers.push_back(GameCore::Game::History::OnFindNewContinent::SubscribeToSignal());
    m_vSignalHandlers.push_back(GameCore::Game::History::OnFindWonder::SubscribeToSignal());
    m_vSignalHandlers.push_back(GameCore::Game::History::OnImprovementDestroyedByUnit::SubscribeToSignal());
    m_vSignalHandlers.push_back(GameCore::Game::History::OnPantheonFounded::SubscribeToSignal());
    m_vSignalHandlers.push_back(GameCore::Game::History::OnPlayerGaveInfluenceToken::SubscribeToSignal());
    m_vSignalHandlers.push_back(GameCore::Game::History::OnPlayerLevyMilitary::SubscribeToSignal());
    m_vSignalHandlers.push_back(GameCore::Game::History::OnPlayersMet::SubscribeToSignal());
    m_vSignalHandlers.push_back(GameCore::Game::History::OnPlotTriggerGoodyHut::SubscribeToSignal());
    m_vSignalHandlers.push_back(GameCore::Game::History::OnUnitTriggerGoodyHut::SubscribeToSignal());
    m_vSignalHandlers.push_back(GameCore::Game::History::OnWarDeclared::SubscribeToSignal());
    m_vSignalHandlers.push_back(GameCore::Game::History::OnWorldCircumnavigated::SubscribeToSignal());

    auto& dispatchers = GameCore::StaticRegistry<GameCore::Game::History::IHistoricMomentDispatcher>::GetTypes();
    for (auto& d : dispatchers) {
        bool result = d->Initialize();
        (void)result;
    }
}

// Linux XP2 RVA 0x29da450
void Manager::Uninitialize() {
    UnsubscribeFromSignals();
    Reset();
}

// Linux XP2 RVA 0x29da470
void Manager::UnsubscribeFromSignals() {
    if (!GameCore::Context::Globals::GetContext()->GetCapabilities()->HasCapability(0xf10572be)) return;
    auto& dispatchers = GameCore::StaticRegistry<GameCore::Game::History::IHistoricMomentDispatcher>::GetTypes();
    for (auto& d : dispatchers) d->Shutdown();
    for (auto& handle : m_vSignalHandlers) handle.Unsubscribe();
    m_vSignalHandlers.clear();
}

// Linux XP2 RVA 0x29dafd0
void Manager::Reset() {
    m_vkMomentList.edit().clear();
    m_iTotalMomentsRecorded = 0;
    m_vSignalHandlers.clear();
}

// Linux XP2 RVA 0x29da520
const GameCore::Game::History::MomentList & Manager::GetMomentList() const {
    return m_vkMomentList.get();
}

// Linux XP2 RVA 0x29da530
const GameCore::Game::History::Moment * Manager::GetMomentByID(int iID) const {
    if (iID >= 0 && iID < static_cast<int>(m_vkMomentList.get().size())) {
        auto& moment = m_vkMomentList.get()[iID];
        if (iID == moment.GetID()) return &moment;
    }
    for (auto& moment : m_vkMomentList.get())
        if (iID == moment.GetID()) return &moment;
    return nullptr;
}

// Linux XP2 RVA 0x29da5d0
const int Manager::GetEraScore(GameCore::MomentTypes moment, GameCore::PlayerTypes ePlayer) const {
    int iScore = 0;
    const auto * pkMomentInfo = GameCore::Definitions::GetMomentDefinitions().Find(static_cast<uint32_t>(moment));
    if (pkMomentInfo && pkMomentInfo->GetEraScore().IsValid()) {
        iScore = pkMomentInfo->GetEraScore().Get();
        const int iExtraScore = GameCore::Game::Eras::Get().GetExtraScorePerPrideMoment(ePlayer);
        if (iExtraScore > 0 && iScore >= GameCore::Game::Eras::Get().GetMinScoreForExtraEraScore(ePlayer))
            iScore += iExtraScore;
    }
    return iScore;
}

// Linux XP2 RVA 0x29da6d0
void Manager::FindTopMoments(
    int iNumMoments, GameCore::Game::History::MomentList & kMoments,
    const std::function<bool(const GameCore::Game::History::Moment&)>& momentFilterFunction) const {
    kMoments.clear();
    GameCore::Utilities::WeightedVector<const GameCore::Game::History::Moment*, 1> kCandidates;
    for (const auto& kRecordedMoment : m_vkMomentList.get()) {
        if (!momentFilterFunction(kRecordedMoment)) continue;
        const auto* pkMomentInfo = GameCore::Definitions::GetMomentDefinitions().Find(static_cast<uint32_t>(kRecordedMoment.GetType()));
        if (!pkMomentInfo) continue;
        const int iScore = GetEraScore(kRecordedMoment.GetType(), kRecordedMoment.GetActingPlayerID());
        if (iScore > 0) kCandidates.push_back(&kRecordedMoment, iScore);
    }
    kCandidates.StableSortItems();
    if (iNumMoments > 0) {
        for (int i = 0; i < iNumMoments; ++i) {
            if (i >= kCandidates.size()) break;
            if (kCandidates.GetElement(i)) kMoments.push_back(*kCandidates.GetElement(i));
        }
    }
}

// Linux XP2 RVA 0x29da8f0
void Manager::FindGlobalTopMoments(GameCore::EraTypes eGameEra, int iNumMoments,
                                   GameCore::Game::History::MomentList & kMoments) const {
    FindTopMoments(iNumMoments, kMoments, [eGameEra](const GameCore::Game::History::Moment& kMoment) {
        return eGameEra == kMoment.GetGameEra();
    });
}

// Linux XP2 RVA 0x29da970
void Manager::HandleMoment(GameCore::Game::History::Moment & kMoment) {
    if (!GameCore::Context::Globals::GetContext()->GetCapabilities()->HasCapability(0xdf1fe6a1)) return;
    if (kMoment.GetActingPlayerID() == GameCore::PlayerTypes(-1)) return;
    const GameCore::Player::Instance& kActingPlayer = GameCore::Context::Globals::GetPlayer(kMoment.GetActingPlayerID());
    if (!kActingPlayer.IsMajor()) return;
    auto* pkGame = EditParent();
    if (!pkGame) return;
    const int iGameTurn = pkGame->GetCurrentGameTurn();
    const GameCore::Definition::Moment *const pkMomentInfo =
        GameCore::Definitions::GetMomentDefinitions().Find(static_cast<uint32_t>(kMoment.GetType()));
    if (!pkMomentInfo) return;

    GameCore::EraTypes eGameEra = GameCore::Game::Eras::Get().GetCurrentEra();
    const GameCore::Definition::Era *const pkEarliestEraInfo = pkMomentInfo->GetMinimumGameEraReference();
    GameCore::EraTypes eEarliestEra = GameCore::EraTypes(-1);
    GameCore::EraTypes eLatestEra = GameCore::EraTypes(-1);
    if (pkEarliestEraInfo)
        eEarliestEra = static_cast<GameCore::EraTypes>(pkEarliestEraInfo->GetCollectionIndex());
    const GameCore::Definition::Era *const pkLatestEraInfo = pkMomentInfo->GetMaximumGameEraReference();
    if (pkLatestEraInfo)
        eLatestEra = static_cast<GameCore::EraTypes>(pkLatestEraInfo->GetCollectionIndex());
    const GameCore::Configuration::Game::Instance *const pkConfiguration = GameCore::Context::Globals::GetConfiguration();
    if (!pkConfiguration) return;
    const GameCore::EraTypes eGameStartEra = pkConfiguration->GetStartEra();
    const GameCore::Definition::Era *const pkObsoleteEraInfo = pkMomentInfo->GetObsoleteEraReference();
    GameCore::EraTypes eObsoleteEra = pkObsoleteEraInfo
        ? static_cast<GameCore::EraTypes>(pkObsoleteEraInfo->GetEraTypeHash()) : GameCore::EraTypes(-1);

    if (eEarliestEra != GameCore::EraTypes(-1) && eEarliestEra != eGameEra &&
        GameCore::Rules::Era::Get().GetMaxEra(eEarliestEra, eGameEra) == eEarliestEra) return;
    if (eLatestEra != GameCore::EraTypes(-1) && eLatestEra != eGameEra &&
        GameCore::Rules::Era::Get().GetMaxEra(eLatestEra, eGameEra) == eGameEra) return;
    if (eObsoleteEra == GameCore::EraTypes(-1) &&
        (eObsoleteEra == eGameStartEra ||
         GameCore::Rules::Era::Get().GetMaxEra(eObsoleteEra, eGameStartEra) == eGameStartEra)) {
        if (pkMomentInfo->GetRepeatTurnCooldown().IsValid()) {
            int iRepeatTurnCooldown = pkMomentInfo->GetRepeatTurnCooldown().Get();
            if (iRepeatTurnCooldown > 0) {
                iRepeatTurnCooldown = GameCore::Rules::Economic::Get().AdjustForGameSpeed(iRepeatTurnCooldown);
                const auto& moments = m_vkMomentList.get();
                auto pkPastMoment = moments.rbegin();
                if (pkPastMoment != moments.rend()) {
                    const int iTurnCutoff = iGameTurn - iRepeatTurnCooldown;
                    do {
                        if (pkPastMoment->GetTurn() < iTurnCutoff) break;
                        if (pkPastMoment->GetType() == kMoment.GetType() &&
                            pkPastMoment->GetActingPlayerID() == kMoment.GetActingPlayerID()) return;
                        ++pkPastMoment;
                    } while (pkPastMoment != moments.rend());
                }
            }
        }

        if (kMoment.GetCityName().IsEmpty()) {
            if (kMoment.GetActionPlot().IsValid()) {
                const GameCore::City::Instance *const pkActionCity = GameCore::City::CManager::GetCityAt(kMoment.GetActionPlot());
                if (pkActionCity)
                    kMoment.SetCityName(GameCore::LocalizationString(pkActionCity->GetName()));
            }
        }

        const int iScore = GetEraScore(kMoment.GetType(), kMoment.GetActingPlayerID());
        kMoment.SetEraScore(iScore);
        kMoment.SetGameData(pkGame);
        kMoment.SetID(++m_iTotalMomentsRecorded - 1);
        m_vkMomentList.edit().push_back(kMoment);
        pkGame->GetSignals().OnMomentRecorded.Dispatch(kMoment.GetID(), kMoment.GetType(), kMoment.GetActingPlayerID());
        GameCore::Reporting::Event::Send(0x4710f1a4, kMoment.GetID(), static_cast<int>(kMoment.GetType()));
        if (iScore <= 0) return;

        GameCore::Game::Eras::Edit().ChangeEraScore(kMoment.GetActingPlayerID(), iScore,
            GameCore::Game::Eras::EraScoreTypes::PRIDE_MOMENT);
        Localization::String szMessage = Localization::Lookup(pkMomentInfo->GetName());
        Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_PRIDE_MOMENT_RECORDED_SUMMARY");
        szSummary << kMoment.GenerateInstanceDescription();
        szSummary << iScore;
        Data::TypedVariantVectorMap kVariantMap;
        kVariantMap.SetVariant(0xa63970dd, static_cast<uint32_t>(kMoment.GetType()));
        kVariantMap.SetVariant(0x68081e66, kMoment.GetID());
        GameCore::Reporting::Notification::Send(kMoment.GetActingPlayerID(),
            0xc19b649, szMessage, szSummary, kVariantMap);
    }
}

} // namespace GameCore::Game::History

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29da670
void Manager::FindPlayerTopMoments(GameCore::EraTypes eGameEra, GameCore::PlayerTypes ePlayer,
                                   int iNumMoments, GameCore::Game::History::MomentList & kMoments) const {
    FindTopMoments(iNumMoments, kMoments, [eGameEra, ePlayer](const GameCore::Game::History::Moment& kMoment) {
        const GameCore::EraTypes eMomentEra = eGameEra;
        if (!(eMomentEra == kMoment.GetGameEra())) return false;
        const GameCore::PlayerTypes eMomentPlayer = ePlayer;
        return eMomentPlayer == kMoment.GetActingPlayerID();
    });
}

// Linux XP2 RVA 0x29da860
void Manager::FindRivalTopMoments(GameCore::EraTypes eGameEra, GameCore::PlayerTypes eObserver,
                                  int iNumMoments, GameCore::Game::History::MomentList & kMoments) const {
    const auto* kObserver = &GameCore::Context::Globals::GetPlayer(eObserver);
    FindTopMoments(iNumMoments, kMoments, [eGameEra, kObserver](const GameCore::Game::History::Moment& kMoment) {
        if (eGameEra != kMoment.GetGameEra()) return false;
        if (kObserver->GetID() == kMoment.GetActingPlayerID()) return false;
        return kObserver->GetDiplomacy().HasMet(kMoment.GetActingPlayerID());
    });
}

// Linux XP2 RVA 0x29dafc0
GameCore::Game::Instance * Manager::EditParent() {
    return static_cast<Game::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x29db020
GameCore::Game::History::Moment * Manager::EditMomentByID(int iID) {
    if (iID >= 0 && iID < static_cast<int>(m_vkMomentList.get().size())) {
        auto& moment = m_vkMomentList.edit()[iID];
        if (moment.GetID() == iID) return &moment;
    }
    for (auto& moment : m_vkMomentList.edit())
        if (moment.GetID() == iID) return &moment;
    return nullptr;
}

// Linux XP2 RVA 0x29db0d0
const GameCore::Game::Instance * Manager::GetParent() const {
    return static_cast<Game::Instance*>(m_pkParent);
}

} // namespace GameCore::Game::History
