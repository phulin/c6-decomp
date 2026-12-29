#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityAIManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Contracts.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Factory.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/FlavorManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_RangeAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/XP2/Common/Context_Achievements.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveBuilding.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_OccurrenceHandlers.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Area_Container.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Landmass_Container.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Team_Attributes.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Territory.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerOperations.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Bonuses.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Formations.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Goody_Hut.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Quests.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Tree.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_QuestData.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_Repository.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Tutorial_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/AttackRangeModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthReligionModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.hpp"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Alliance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Objects_ArtifactExtraction.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Belief.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_District.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Emergency.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_PotentialTradeRoute.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Team.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_TradeRoute.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Unit.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Objects_UnitDeath.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Reconstruction/inc/GameEffects/Serialization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Bitfield.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "au/Serialization/Functions.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/GovernmentSlotTypes.cpp.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Player/ComponentID.cpp.h"
#include "au/Serialization/GameCore/DiplomaticVisibilityTypes.cpp.h"
#include "au/Serialization/GameCore/DiplomaticSourceTypes.cpp.h"
#include "au/Serialization/GameCore/EndTurnBlockingTypes.cpp.h"
#include "au/Serialization/GameCore/PlotCoord.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x1fcf510
::Serialization::OStream & operator<<(::Serialization::OStream & stream, const GameCore::AI::CityManager & manager) {
    manager.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x1fcf580
::Serialization::IStream & operator>>(::Serialization::IStream & stream, GameCore::AI::CityManager & manager) {
    manager.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x2083d80
::Serialization::OStream & operator<<(::Serialization::OStream & out, const GameCore::AI::DiplomaticPreference & preference) {
    const int value = static_cast<int>(preference);
    out << value;
    return out;
}

// Linux XP2 RVA 0x23f8480
::Serialization::IStream & operator>>(::Serialization::IStream & in, GameEffects::ModifierObjectReferenceList & objects) {
    unsigned count = 0;
    in >> count;
    objects.resize(count);
    for (unsigned i = 0; i < count; ++i) in >> objects[i];
    return in;
}

// Linux XP2 RVA 0x23f85e0
::Serialization::OStream & operator<<(::Serialization::OStream & out, const ::Types::GUID & guid) {
    out << guid.data1;
    out << guid.data2;
    out << guid.data3;
    out << guid.data4[0];
    out << guid.data4[1];
    out << guid.data4[2];
    out << guid.data4[3];
    out << guid.data4[4];
    out << guid.data4[5];
    out << guid.data4[6];
    out << guid.data4[7];
    return out;
}

// Linux XP2 RVA 0x23f8680
::Serialization::IStream & operator>>(::Serialization::IStream & in, ::Types::GUID & guid) {
    in >> guid.data1;
    in >> guid.data2;
    in >> guid.data3;
    in >> guid.data4[0];
    in >> guid.data4[1];
    in >> guid.data4[2];
    in >> guid.data4[3];
    in >> guid.data4[4];
    in >> guid.data4[5];
    in >> guid.data4[6];
    in >> guid.data4[7];
    return in;
}

// Linux XP2 RVA 0x26c36e0
::Serialization::OStream & operator<<(::Serialization::OStream & stream, const GameCore::AI::BehaviorTree::DataEntry & value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x26c3770
::Serialization::IStream & operator>>(::Serialization::IStream & stream, GameCore::AI::BehaviorTree::DataEntry & value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x2bf7ef0
::Serialization::OStream & operator<<(::Serialization::OStream & out, const GameCore::Trade::Vertex & vertex) {
    vertex.Write(out);
    return out;
}

// Linux XP2 RVA 0x2bf7f70
::Serialization::IStream & operator>>(::Serialization::IStream & in, GameCore::Trade::Vertex & vertex) {
    vertex.Read(in);
    return in;
}

// Linux XP2 RVA 0x2c9aba0
::Serialization::OStream & operator<<(::Serialization::OStream & out, const GameCore::PlayerTypes & player) {
    const int value = static_cast<int>(player);
    out << value;
    return out;
}

// Linux XP2 RVA 0x2c9abd0
::Serialization::IStream & operator>>(::Serialization::IStream & in, GameCore::PlayerTypes & player) {
    int word;
    in >> word;
    player = static_cast<GameCore::PlayerTypes>(word);
    return in;
}

// Linux XP2 RVA 0x2d03e70
::Serialization::OStream & operator<<(::Serialization::OStream & out, const GameCore::Map::Territory::Instance & row) {
    row.Write(out);
    return out;
}

// Linux XP2 RVA 0x2d03fa0
::Serialization::IStream & operator>>(::Serialization::IStream & in, GameCore::Map::Territory::Instance & row) {
    row.Read(in);
    return in;
}

// Linux XP2 RVA 0x2d51b90
::Serialization::OStream & operator<<(::Serialization::OStream & out, const std::string & text) {
    out << static_cast<unsigned int>(text.size());
    for (unsigned int i = 0; i < text.size(); ++i) out << text.at(i);
    return out;
}

// Linux XP2 RVA 0x2d51c40
::Serialization::IStream & operator>>(::Serialization::IStream & in, std::string & text) {
    unsigned int size = 0;
    in >> size;
    text.resize(size, 'z');
    for (unsigned int i = 0; i < size; ++i) in >> text.at(i);
    return in;
}

// Linux XP2 RVA 0x2de3ec0
::Serialization::OStream & operator<<(::Serialization::OStream & out, const GameCore::Map::River::Instance & row) {
    row.Write(out);
    return out;
}

// Linux XP2 RVA 0x2de3f80
::Serialization::IStream & operator>>(::Serialization::IStream & in, GameCore::Map::River::Instance & row) {
    row.Read(in);
    return in;
}

// Linux XP2 RVA 0x2c9ac00
OStream& operator<<(OStream& stream, const GameCore::GovernmentSlotTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2c9ac30
IStream& operator>>(IStream& stream, GameCore::GovernmentSlotTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::GovernmentSlotTypes>(raw);
    return stream;
}

// Linux XP2 RVA 0x2c9ac60
OStream& operator<<(OStream& saveTo, const GameCore::Player::ComponentID& readFrom) {
    saveTo << static_cast<int16>(readFrom.GetOwner());
    saveTo << static_cast<int16>(readFrom.GetType());
    saveTo << readFrom.GetID();
    return saveTo;
}

// Linux XP2 RVA 0x2c9acc0
IStream& operator>>(IStream& loadFrom, GameCore::Player::ComponentID& writeTo) {
    int16 owner;
    int16 type;
    uint id;
    loadFrom >> owner;
    loadFrom >> type;
    loadFrom >> id;
    static_cast<GameCore::Player::ComponentID&>(writeTo).Set(
        static_cast<GameCore::PlayerTypes>(owner), id,
        static_cast<GameCore::Player::ComponentID::Type>(type));
    return loadFrom;
}

// Linux XP2 RVA 0x2c9ad10
OStream& operator<<(OStream& saveTo, const GameCore::Player::CityID& readFrom) {
    saveTo << static_cast<int16>(readFrom.GetOwner());
    saveTo << static_cast<int16>(readFrom.GetType());
    saveTo << readFrom.GetID();
    return saveTo;
}

// Linux XP2 RVA 0x2c9ad70
IStream& operator>>(IStream& loadFrom, GameCore::Player::CityID& writeTo) {
    int16 owner;
    int16 type;
    uint id;
    loadFrom >> owner;
    loadFrom >> type;
    loadFrom >> id;
    static_cast<GameCore::Player::ComponentID&>(writeTo).Set(
        static_cast<GameCore::PlayerTypes>(owner), id,
        static_cast<GameCore::Player::ComponentID::Type>(type));
    return loadFrom;
}

// Linux XP2 RVA 0x2c9adc0
OStream& operator<<(OStream& saveTo, const GameCore::Player::UnitID& readFrom) {
    saveTo << static_cast<int16>(readFrom.GetOwner());
    saveTo << static_cast<int16>(readFrom.GetType());
    saveTo << readFrom.GetID();
    return saveTo;
}

// Linux XP2 RVA 0x2c9ae20
IStream& operator>>(IStream& loadFrom, GameCore::Player::UnitID& writeTo) {
    int16 owner;
    int16 type;
    uint id;
    loadFrom >> owner;
    loadFrom >> type;
    loadFrom >> id;
    static_cast<GameCore::Player::ComponentID&>(writeTo).Set(
        static_cast<GameCore::PlayerTypes>(owner), id,
        static_cast<GameCore::Player::ComponentID::Type>(type));
    return loadFrom;
}

// Linux XP2 RVA 0x2c9ae70
OStream& operator<<(OStream& saveTo, const GameCore::Player::NotificationID& readFrom) {
    saveTo << static_cast<int16>(readFrom.GetOwner());
    saveTo << static_cast<int16>(readFrom.GetType());
    saveTo << readFrom.GetID();
    return saveTo;
}

// Linux XP2 RVA 0x2c9aed0
IStream& operator>>(IStream& loadFrom, GameCore::Player::NotificationID& writeTo) {
    int16 owner;
    int16 type;
    uint id;
    loadFrom >> owner;
    loadFrom >> type;
    loadFrom >> id;
    static_cast<GameCore::Player::ComponentID&>(writeTo).Set(
        static_cast<GameCore::PlayerTypes>(owner), id,
        static_cast<GameCore::Player::ComponentID::Type>(type));
    return loadFrom;
}

} // namespace Serialization

// Overload resolution instantiates the promise pair parameter types.
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "au/Serialization/FixedPoint.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2c9afe0
OStream& operator<<(OStream& out, const GameCore::FixedPoint& value) {
    out << value.GetRaw();
    return out;
}

// Linux XP2 RVA 0x2c9b010
IStream& operator>>(IStream& in, GameCore::FixedPoint& value) {
    int raw;
    in >> raw;
    value.SetRaw(raw);
    return in;
}

// Linux XP2 RVA 0x2c9b040
OStream& operator<<(OStream& stream, const GameCore::DiplomaticVisibilityTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2c9b070
IStream& operator>>(IStream& stream, GameCore::DiplomaticVisibilityTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::DiplomaticVisibilityTypes>(raw);
    return stream;
}

// Linux XP2 RVA 0x2c9b0a0
OStream& operator<<(OStream& stream, const GameCore::DiplomaticSourceTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2c9b0d0
IStream& operator>>(IStream& stream, GameCore::DiplomaticSourceTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::DiplomaticSourceTypes>(raw);
    return stream;
}

// Linux XP2 RVA 0x2c9af80
OStream& operator<<(OStream& stream, const GameCore::EndTurnBlockingTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2c9afb0
IStream& operator>>(IStream& stream, GameCore::EndTurnBlockingTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::EndTurnBlockingTypes>(raw);
    return stream;
}

// Linux XP2 RVA 0x2c9af20
OStream& operator<<(OStream& stream, const GameCore::PlotCoord& value) {
    stream << value.x;
    stream << value.y;
    return stream;
}

// Linux XP2 RVA 0x2c9af50
IStream& operator>>(IStream& stream, GameCore::PlotCoord& value) {
    stream >> value.x;
    stream >> value.y;
    return stream;
}

} // namespace Serialization
