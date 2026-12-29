#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Reconstruction/src/GameCore/InvalidID.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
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
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Serialization {

// Linux XP2 RVA 0x294b990
OStream& operator<<(OStream& stream, const GameCore::FreeCities::Instance& value) {
    int version = 5;
    stream << version;
    stream << value.m_player->GetID();
    stream << value.m_cityIndex;
    stream << value.m_cityLocation;
    stream << value.m_living;
    stream << value.m_turnsSinceLastUnit;
    stream << value.m_iUrbanDefenses;
    stream << value.m_retaliationTarget;
    stream << value.m_retaliationBehaviorTree;
    stream << value.m_buildableUnits;
    stream << value.m_buildableWalls;
    return stream;
}

// Linux XP2 RVA 0x294ba50
IStream& operator>>(IStream& stream, GameCore::FreeCities::Instance& value) {
    int version;
    stream >> version;

    GameCore::PlayerTypes player;
    stream >> player;
    value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(player);

    stream >> value.m_cityIndex;
    stream >> value.m_cityLocation;
    stream >> value.m_living;
    ReadVersioned(stream, value.m_turnsSinceLastUnit, version, 2, 0);
    ReadVersioned(stream, value.m_iUrbanDefenses, version, 5, 0);
    ReadVersioned(stream, value.m_retaliationTarget, version, 4, GameCore::PlayerTypes(-1));
    ReadVersioned(stream, value.m_retaliationBehaviorTree, version, 4, GameCore::INVALID_ID);

    value.m_buildableUnits.Reset();
    stream >> value.m_buildableUnits;
    ReadVersioned(stream, value.m_buildableWalls, version, 3, value.m_buildableWalls);
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianAttackForce.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapConditionSet.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Cities.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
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
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_BitField.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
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
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Cities_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Definition_Properties.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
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

namespace GameCore::AI {
extern AiTargetType TARGET_HIGH_PRIORITY_UNIT;
}

namespace GameCore::FreeCities {

// Linux XP2 RVA 0x294bce0
void Instance::Initialize(GameCore::Player::Instance * player,
                          const GameCore::City::Instance * referenceCity, int index) {
    m_player = GameCore::ParentPtr<GameCore::Player::Instance>(player);
    m_cityIndex = index;
    m_cityLocation = referenceCity->GetLocation();
    m_living = true;
    m_turnsSinceLastUnit = 0;
    m_iUrbanDefenses = 0;
    m_retaliationTarget = GameCore::PlayerTypes(-1);
    m_retaliationBehaviorTree = GameCore::IDType(-1);

    m_buildableUnits.Reset(false);
    m_buildableWalls.Reset(false);
    for (const auto & unitDef : GameCore::Definitions::GetUnitDefinitions()) {
        GameCore::UnitTypes unit = GameCore::UnitTypes(unitDef->GetCollectionIndex());
        if (unitDef->IsEnabledByReligion() || unitDef->GetReligiousStrength() > 0) continue;
        if (unitDef->GetFormationClassHash() == 2 && unitDef->GetBuildCharges() == 0) continue;
        const auto * unitXP2 = GameCore::Definitions::GetUnit_XP2Definitions().Find(unitDef->GetTypeHash());
        if (unitXP2 && unitXP2->IsMajorCivOnly()) continue;
        if (!referenceCity->GetBuildQueue().CanTrain(unit, false, nullptr,
                GameCore::MilitaryFormationTypes(0), false, true)) continue;

        const auto * trait = unitDef->GetTraitReference();
        if (trait) {
            for (const auto & unitReplaces : unitDef->GetReplacesCollection()) {
                if (!unitReplaces) continue;
                if (!unitReplaces->GetBaseUnitReference()->GetTraitReference()) {
                    m_buildableUnits.edit()[unitReplaces->GetBaseUnitReference()->GetCollectionIndex()] = true;
                }
            }
        } else {
            m_buildableUnits.edit()[static_cast<int>(unit)] = true;
        }
    }

    for (const auto & buildingDef : GameCore::Definitions::GetBuildingDefinitions()) {
        GameCore::BuildingTypes building = GameCore::BuildingTypes(buildingDef->GetCollectionIndex());
        if (buildingDef->GetOuterDefenseHitPoints().IsValid() &&
            buildingDef->GetOuterDefenseHitPoints().Get() > 0 &&
            referenceCity->GetBuildQueue().CanConstruct(building, false, GameCore::PlotCoord(), nullptr,
                false, false, true, false, false)) {
            m_buildableWalls.edit()[static_cast<int>(building)] = true;
        }
    }

    const GameCore::Player::Instance & kPreviousOwner =
        GameCore::Context::Globals::GetPlayer(referenceCity->GetOwner());
    int iPreviousUrbanDefenses = kPreviousOwner.GetCities().GetCityUrbanDefenses();
    if (iPreviousUrbanDefenses > 0) m_iUrbanDefenses = iPreviousUrbanDefenses;
    const char * const DEFENDER_CLASS = "CLASS_MELEE";
    CreateUnits(DEFENDER_CLASS, m_cityLocation, 3, 2);
}

// Linux XP2 RVA 0x294c2b0
void Instance::SetAlive(bool living) {
    m_living = living;
    if (living) return;
    ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > myUnits;
    for (GameCore::Unit::Instance & unit : m_player->EditUnits()) {
        if (unit.GetBarbarianTribeIndex() != m_cityIndex) continue;
        myUnits.push_back(&unit);
    }
    for (GameCore::Unit::Instance *& unit : myUnits) {
        GameCore::Unit::Manager::Edit().Kill(unit, true, GameCore::PlayerTypes(-1));
    }
    if (m_retaliationBehaviorTree != GameCore::IDType(-1)) {
        m_player->GetBehaviorTreeManager().DestroyTree(
            m_retaliationBehaviorTree, GameCore::IDType(-1));
        m_retaliationBehaviorTree = GameCore::IDType(-1);
    }
}

// Linux XP2 RVA 0x294c420
void Instance::OnTurnActivate() {
    if (!m_living) return;
    const GameCore::AI::BehaviorTree::Manager & behaviorManager = m_player->GetBehaviorTreeManager();
    if (m_retaliationBehaviorTree != GameCore::IDType(-1) &&
        !behaviorManager.FindById(m_retaliationBehaviorTree)) {
        m_retaliationBehaviorTree = GameCore::IDType(-1);
    }

    const int FREE_CITY_BUILD_TIME = 4;
    const int MAX_FREE_CITIES_UNITS = 6;
    if (m_turnsSinceLastUnit++ >= FREE_CITY_BUILD_TIME) {
        int curUnits = 0;
        GameCore::Unit::Instance * builder = nullptr;
        for (GameCore::Unit::Instance & unit : m_player->EditUnits()) {
            if (unit.GetBarbarianTribeIndex() != m_cityIndex ||
                unit.GetAiController() != GameCore::IDType(-1)) continue;
            if (unit.GetBuildCharges() > 0) builder = &unit;
            else ++curUnits;
        }
        if (curUnits < MAX_FREE_CITIES_UNITS) {
            bool creatingUnit = false;
            const GameCore::AI::Targets & targets = m_player->GetTargets();
            if (!builder) {
                int numPlotsAroundCity = GameCore::City::CityHexspace::GetNumPlots();
                const GameCore::City::Instance * city = GameCore::City::CManager::GetCityAt(m_cityLocation);
                if (city) {
                    const GameCore::Map::Instance & map = GameCore::Context::Globals::GetGame()->GetMap();
                    GameCore::AI::TargetList validTargets = targets.GetTargetList().Filter(
                        [this, &map](const GameCore::AI::AiTarget & target) {
                            if (target.TargetType != GameCore::AI::TARGET_HIGH_PRIORITY_UNIT) return false;
                            const GameCore::Unit::Instance * unit = GameCore::Unit::CManager::GetUnit(target.TargetId);
                            return unit && map.GetPlotDistance(unit->GetLocation(), m_cityLocation) < 6;
                        });
                    if (validTargets.size() == 0) {
                        for (int i = 0; i < numPlotsAroundCity; ++i) {
                            const GameCore::Map::Plot::Instance * plot =
                                GameCore::City::CityHexspace::GetPlotFromCityIndex(city, i);
                            if (plot && plot->GetImprovementType() != GameCore::ImprovementTypes(-1) &&
                                plot->IsImprovementPillaged()) {
                                CreateUnits("CLASS_BUILDER", m_cityLocation, 3, 1);
                                creatingUnit = true;
                                break;
                            }
                        }
                    }
                }
            }

            if (!creatingUnit) {
                GameCore::Utilities::WeightedVector<const char *, 1> unitClassList;
                unitClassList.push_back("CLASS_MELEE", 1);
                unitClassList.push_back("CLASS_RANGED", 1);
                unitClassList.push_back("CLASS_LIGHT_CAVALRY", 1);
                auto random = fastdelegate::MakeDelegate(
                    GameCore::Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
                const char * chosenClass = unitClassList.ChooseAtRandom(&random, "Free Cities Unit Choice");
                CreateUnits(chosenClass, m_cityLocation, 3, 1);
            }
            m_turnsSinceLastUnit = 0;
        }
    }

    GameCore::City::Instance * city = GameCore::City::CManager::EditCityAt(m_cityLocation);
    if (!city) return;
    if (!city->GetBuildQueue().IsEmpty()) return;
    const GameCore::City::Districts & cityDistricts = city->GetDistricts();
    bool repairing = false;
    for (const auto & district : GameCore::Definitions::GetDistrictDefinitions()) {
        if (cityDistricts.AreAllPillaged(GameCore::DistrictTypes(district->GetCollectionIndex())) &&
            city->GetBuildQueue().CanZone(GameCore::DistrictTypes(district->GetCollectionIndex()),
                false, GameCore::PlotCoord(), nullptr)) {
            const GameCore::PlotCoord districtLocation =
                cityDistricts.GetDistrict(
                    GameCore::DistrictTypes(district->GetCollectionIndex()), false)->GetLocation();
            GameCore::City::Operations::Request request;
            GameCore::City::Operations::Build::MakeRequest(
                GameCore::DistrictTypes(district->GetCollectionIndex()), districtLocation, &request);
            if (GameCore::City::Operations::Manager::Get().CanStart(city, request, false, nullptr)) {
                GameCore::City::Operations::Manager::Edit().Add(city, request,
                    GameCore::City::Operations::Request::USE_REQUEST);
                repairing = true;
                break;
            }
        }
    }
    if (repairing) return;

    const GameCore::City::Buildings & cityBuildings = city->GetBuildings();
    GameCore::BuildingTypes bestWall = GameCore::BuildingTypes(-1);
    for (const auto & building : GameCore::Definitions::GetBuildingDefinitions()) {
        if (cityBuildings.IsPillaged(GameCore::BuildingTypes(building->GetCollectionIndex())) &&
            city->GetBuildQueue().CanConstruct(GameCore::BuildingTypes(building->GetCollectionIndex()),
                false, GameCore::PlotCoord(), nullptr, false, false, false, false, false)) {
            GameCore::City::Operations::Request request;
            GameCore::City::Operations::Build::MakeRequest(
                GameCore::BuildingTypes(building->GetCollectionIndex()), &request);
            if (GameCore::City::Operations::Manager::Get().CanStart(city, request, false, nullptr)) {
                GameCore::City::Operations::Manager::Edit().Add(city, request,
                    GameCore::City::Operations::Request::USE_REQUEST);
                repairing = true;
                break;
            }
        } else if (m_buildableWalls.get()[building->GetCollectionIndex()] &&
            city->GetBuildQueue().CanConstruct(GameCore::BuildingTypes(building->GetCollectionIndex()),
                false, GameCore::PlotCoord(), nullptr, false, false, false, false, false)) {
            bestWall = GameCore::BuildingTypes(building->GetCollectionIndex());
        }
    }
    if (!repairing && bestWall != GameCore::BuildingTypes(-1)) {
        GameCore::City::Operations::Request request;
        GameCore::City::Operations::Build::MakeRequest(bestWall, &request);
        if (GameCore::City::Operations::Manager::Get().CanStart(city, request, false, nullptr)) {
            GameCore::City::Operations::Manager::Edit().Add(city, request,
                GameCore::City::Operations::Request::USE_REQUEST);
        }
    }
}

// Linux XP2 RVA 0x294c040
::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> >
Instance::CreateUnits(const char * tag, const GameCore::PlotCoord & location, int range, int numUnits) {
    const GameCore::Tag::Repository * const & globalTags = GameCore::Context::Globals::GetTags();
    GameCore::UnitTypes bestUnit = GameCore::UnitTypes(-1);
    int bestCombat = 0;
    GameCore::DomainTypes domain = GameCore::DomainTypes(-1);
    ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > createdUnits;
    if (tag) {
        for (const auto & unitDef : GameCore::Definitions::GetUnitDefinitions()) {
            GameCore::UnitTypes unit = GameCore::UnitTypes(unitDef->GetCollectionIndex());
            if (!m_buildableUnits.get()[static_cast<int>(unit)] ||
                !globalTags->HasTag(unitDef->GetTypeHash(), tag)) continue;
            if (bestUnit != GameCore::UnitTypes(-1) && unitDef->GetCombat() <= bestCombat) continue;
            bestUnit = GameCore::UnitTypes(unitDef->GetCollectionIndex());
            bestCombat = unitDef->GetCombat();
        }
        if (bestUnit == GameCore::UnitTypes(-1)) return createdUnits;

        int numSpawned = 0;
        int numToSpawn = numUnits;
        auto unitPlacer = [&numSpawned, &createdUnits, numToSpawn, domain, bestUnit, this]
            (const GameCore::Map::Plot::Instance * plot) {
                if (numSpawned >= numToSpawn || plot->IsImpassable()) return;
                if (plot->GetCityAttributes().GetDistrictType() != GameCore::DistrictTypes(-1)) return;
                if (plot->GetUnitCount() != 0) return;
                if (plot->IsWater() != (domain == GameCore::DomainTypes::DOMAIN_SEA)) return;

                GameCore::Unit::Instance * unit = GameCore::Unit::Manager::Edit().InitUnit(
                    m_player.edit(), bestUnit, plot->GetLocation());
                if (!unit->GetLocation().IsValid()) {
                    GameCore::Unit::Manager::Edit().Kill(unit, true, GameCore::PlayerTypes(-1));
                    return;
                }
                unit->SetBarbarianTribeIndex(m_cityIndex);
                createdUnits.push_back(unit);
                ++numSpawned;
            };
        GameCore::Context::Globals::GetMap()->IterateNeighbors(location, range, unitPlacer);
        return createdUnits;
    }
    return createdUnits;
}

// Linux XP2 RVA 0x294cbd0
bool Instance::StartRetaliationBehaviorTree(GameCore::PlayerTypes target) {
    if (m_retaliationBehaviorTree != GameCore::IDType(-1) ||
        m_retaliationTarget != GameCore::PlayerTypes(-1)) return false;
    GameCore::AI::Military & militaryAi = m_player->GetMilitaryAI();
    uint opHash = GameCore::Utilities::MakeHash("Free Cities Raid");
    GameCore::Player::Instance & targetPlayer =
        GameCore::Player::Manager::GetInstance().GetPlayer(target);
    const GameCore::Player::Cities & enemyCities = targetPlayer.GetCities();
    GameCore::PlotCoord initialLocation;
    if (enemyCities.GetCount() > 0) {
        initialLocation = enemyCities.GetList().cbegin()->GetLocation();
    }
    GameCore::AI::Operation::Operation * operation =
        militaryAi.StartMilitaryOperation(opHash, initialLocation, true);
    const bool started = operation != nullptr;
    if (operation) {
        operation->SetTargetAndRallyPoints(initialLocation, m_cityLocation);
        GameCore::AI::BehaviorTree::Manager & behaviorManager = m_player->GetBehaviorTreeManager();
        GameCore::AI::BehaviorTree::BehaviorTree * tree =
            behaviorManager.FindById(operation->GetTreeManagerId());
        if (tree) {
            ::String::Basic treeOwner;
            treeOwner.Format("Free City %d", m_cityIndex);
            tree->ChangeOwnerName(treeOwner);
            m_retaliationBehaviorTree = tree->GetTreeId();
            m_retaliationTarget = target;
        }
    }
    return started;
}

} // namespace GameCore::FreeCities

// Linux XP2 RVA 0x294bbd0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::FreeCities::Instance & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::FreeCities {
Instance::Instance() = default;
}

// Linux XP2 RVA 0x294bbc0
void GameCore::FreeCities::Instance::InitializeSignals() {
}

namespace GameCore::FreeCities {

// Linux XP2 RVA 0x294bc20
AutoVariableString Instance::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("Free City: %d, UrbanDefenses: %d", m_cityIndex, m_iUrbanDefenses);
    return text;
}

// Linux XP2 RVA 0x294c230
void Instance::Reset() {
    m_living = false;
    m_turnsSinceLastUnit = 0;
    m_iUrbanDefenses = 0;
    m_retaliationTarget = GameCore::PlayerTypes(-1);
    m_player->GetBehaviorTreeManager().RemoveTree(m_retaliationBehaviorTree);
    m_retaliationBehaviorTree = GameCore::IDType(-1);
    m_buildableUnits.Reset(false);
    m_buildableWalls.Reset(false);
}

// Linux XP2 RVA 0x294c2a0
void Instance::Uninitialize() {
    Reset();
}

} // namespace GameCore::FreeCities
