#pragma once

#include <EASTL/vector.h>

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

namespace Serialization {

// Linux XP2 template Serialization.HashToIndex
template<class Collection>
[[nodiscard]] int HashToIndex(uint hash, const Collection& definitions) {
    const auto row = definitions.Find(hash);
    return row ? static_cast<int>(row->GetCollectionIndex()) : -1;
}

// Linux XP2 RVA 0x2d514d0
// Linux XP2 template Serialization.ValidateHash
template<class Collection>
[[nodiscard]] uint ValidateHash(uint hash, const Collection& definitions) {
    const auto row = definitions.Find(hash);
    return row ? row->GetTypeHash() : UINT32_MAX;
}

// Linux XP2 template Serialization.IndexToHash
template<class Collection>
[[nodiscard]] uint IndexToHash(uint index, const Collection& definitions) {
    if (index < definitions.GetCount()) return definitions.At(index)->GetTypeHash();
    // Some callers already hold a hash. Preserve it only if the catalog resolves it.
    return definitions.Find(index) ? index : UINT32_MAX;
}

// Linux XP2 template Serialization.WriteIndexToHash
template<class Collection>
void WriteIndexToHash(OStream& out, uint index, const Collection& definitions) {
    const uint hash = IndexToHash(index, definitions);
    out << hash;
}

// Linux XP2 template Serialization.ReadHashToIndex
template<class Collection>
[[nodiscard]] int ReadHashToIndex(IStream& in, const Collection& definitions) {
    uint hash;
    in >> hash;
    return HashToIndex(hash, definitions);
}

// Linux XP2 template Serialization.ReadHashToIndexVersioned
template<class Collection>
[[nodiscard]] int ReadHashToIndexVersioned(IStream& in, const Collection& definitions,
                                           int version, int&& required, int&& fallback) {
    if (version < required) return fallback;
    uint hash;
    in >> hash;
    return HashToIndex(hash, definitions);
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

namespace Serialization {

// Linux XP2 RVA 0x2a7e160
template<class T>
bool WriteArray(OStream& stream, const T* values, size_t count) {
    stream << static_cast<uint>(count);
    for (uint i = 0; i < count; ++i) stream << values[i];
    return true;
}

// Linux XP2 RVA 0x2a7ea50
// Linux XP2 RVA 0x2ba94a0
template<class T>
int ReadArray(IStream& stream, T* values, size_t capacity) {
    uint count;
    stream >> count;
    if (count != 0) {
        for (uint i = 0; i < count; ++i) {
            if (i < capacity) {
                stream >> values[i];
            } else {
                T discarded;
                stream >> discarded;
            }
        }
    }
    return static_cast<int>(count);
}

} // namespace Serialization

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include <EASTL/list.h>
#include <type_traits>
#include <utility>

// These free XP2 operators take precedence over the scalar stream members.
template<class T, class Owner>
Serialization::OStream& operator<<(Serialization::OStream&, const FAutoVariable<T, Owner>&);
template<class T, class Owner>
Serialization::IStream& operator>>(Serialization::IStream&, FAutoVariable<T, Owner>&);

namespace Serialization {

template<class T>
OStream& operator<<(OStream&, const eastl::vector<T>&);
template<class T>
IStream& operator>>(IStream&, eastl::vector<T>&);
template<class T>
IStream& operator>>(IStream&, eastl::list<T>&);
template<class T>
OStream& operator<<(OStream&, const eastl::list<T>&);
template<class A, String::Encoding E>
OStream& operator<<(OStream&, const String::BasicT<A, E>&);
template<class A, String::Encoding E>
IStream& operator>>(IStream&, String::BasicT<A, E>&);

// A scoped enum default is stored through its underlying type when the archived field is an integer.
template<class T, class Default>
void AssignDefault(T& field, Default&& fallback, C6Bool<true>) {
    field = static_cast<std::underlying_type_t<std::decay_t<Default>>>(fallback);
}

template<class T, class Default>
void AssignDefault(T& field, Default&& fallback, C6Bool<false>) {
    field = std::forward<Default>(fallback);
}

// Linux XP2 RVA 0x20191f0
// Linux XP2 RVA 0x201cf40
// Linux XP2 RVA 0x2dd87f0
template<class T, class Default>
IStream& ReadVersioned(IStream& stream, T& field, int version, int&& required, Default&& fallback) {
    using StoreUnderlying = C6Bool<std::is_enum<std::decay_t<Default>>::value &&
                                   !std::is_assignable<T&, Default&&>::value>;
    if (version < required)
        AssignDefault(field, std::forward<Default>(fallback), StoreUnderlying());
    else
        stream >> field;
    return stream;
}

} // namespace Serialization

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"

namespace Serialization {

// Linux XP2 RVA 0x2b9fe60
template<class First, class Second>
IStream& operator>>(IStream& stream, std::pair<First, Second>& value) {
    stream >> value.first;
    stream >> value.second;
    return stream;
}

// Linux XP2 RVA 0x2b9ffd0
template<class First, class Second>
OStream& operator<<(OStream& stream, const std::pair<First, Second>& value) {
    stream << value.first;
    stream << value.second;
    return stream;
}

// Free templates called by the XP2 target streams.
template<class T, class Default>
IStream& ReadVersioned(IStream&, T&, int, int&&, Default&&);

} // namespace Serialization

#include <cstddef>
#include <memory>
#include <string>
#include <EASTL/functional.h>
#include "CivTech/SDKSources/EASTL/EASTL/vector_map.h"

namespace GameCore::AI { class ActionEvalVector; }
namespace GameCore::AI { struct AiTarget; }
namespace GameCore::AI { class ArmyKnowledge; }
namespace GameCore::AI { class BarbarianKnowledge; }
namespace GameCore::AI::BehaviorTree { class BehaviorTree; }
namespace GameCore::AI::BehaviorTree { class Blackboard; }
namespace GameCore::AI::BehaviorTree { struct DataEntry; }
namespace GameCore::AI::BehaviorTree { struct DecisionState; }
namespace GameCore::AI::BehaviorTree { class Manager; }
namespace GameCore::AI::BehaviorTree { struct NodeDefinition; }
namespace GameCore::AI::BehaviorTree { class StringTable; }
namespace GameCore::AI { class BeliefAnalysis; }
namespace GameCore::AI { class BoostManager; }
namespace GameCore::AI { class CityBuild; }
namespace GameCore::AI { class CityKnowledge; }
namespace GameCore::AI { class CityManager; }
namespace GameCore::AI { class CityPlanner; }
namespace GameCore::AI { class CityPlotEvaluation; }
namespace GameCore::AI { struct CityPlotReservationInfo; }
namespace GameCore::AI { struct CityReligionAnalysis; }
namespace GameCore::AI { struct CitySettleSiteEvaluation; }
namespace GameCore::AI { struct CitySiteEvaluation; }
namespace GameCore::AI { class CivKnowledge; }
namespace GameCore::AI { class CivicAnalysis; }
namespace GameCore::AI::Control { class CivicResearchContract; }
namespace GameCore::AI::Control { class Contract; }
namespace GameCore::AI::Control { class DiplomaticActionContract; }
namespace GameCore::AI::Control { class Factory; }
namespace GameCore::AI::Control { class Handle; }
namespace GameCore::AI::Control { class Instance; }
namespace GameCore::AI::Control { class Manager; }
namespace GameCore::AI::Control { class PurchasePlotContract; }
namespace GameCore::AI::Control { class TechResearchContract; }
namespace GameCore::AI::Control { class UnitRequestContract; }
namespace GameCore::AI { class CultureAi; }
namespace GameCore::AI { class CultureAi_GreatWorks; }
namespace GameCore::AI { class Diplomatic; }
namespace GameCore::AI { class DiplomaticActionHandler; }
namespace GameCore::AI { class DiplomaticState; }
namespace GameCore::AI { class DiplomaticTransition; }
namespace GameCore::AI { struct DistrictDefenses; }
namespace GameCore::AI { class Economic; }
namespace GameCore::AI { class Espionage; }
namespace GameCore::AI { class EspionageCityAnalysis; }
namespace GameCore::AI { class EspionageManager; }
namespace GameCore::AI { struct ExplorationInfo; }
namespace GameCore::AI { class FlavorManager; }
namespace GameCore::AI { struct GameModifierAnalysis; }
namespace GameCore::AI { class GlobalAi; }
namespace GameCore::AI { class GovernorAnalysis; }
namespace GameCore::AI { class GovernorPromotionAnalysis; }
namespace GameCore::AI { class Governors; }
namespace GameCore::AI { class GrandStrategic; }
namespace GameCore::AI { class GreatWorkCollectionAnalysis; }
namespace GameCore::AI { class Homeland; }
namespace GameCore::AI { class InfluenceMap; }
namespace GameCore::AI { class MayhemTracker; }
namespace GameCore::AI { class Military; }
namespace GameCore::AI { class MilitaryDefense; }
namespace GameCore::AI { class Move; }
namespace GameCore::AI { class MoveList; }
namespace GameCore::AI::Operation { class Operation; }
namespace GameCore::AI::Operation { struct OperationDef; }
namespace GameCore::AI::Operation { struct OperationTarget; }
namespace GameCore::AI::Operation { class OperationTeam; }
namespace GameCore::AI::Operation { struct TeamDefinition; }
namespace GameCore::AI::Operation { struct TeamRequirement; }
namespace GameCore::AI::Planning { class Instance; }
namespace GameCore::AI::Planning { class Manager; }
namespace GameCore::AI { class PlayerKnowledge; }
namespace GameCore::AI { struct PlotEvaluation; }
namespace GameCore::AI { class PolicyAnalysis; }
namespace GameCore::AI { class Religious; }
namespace GameCore::AI { class ReligiousManager; }
namespace GameCore::AI { class Research; }
namespace GameCore::AI { class ResolutionAnalysis; }
namespace GameCore::AI { class RockBandAnalysis; }
namespace GameCore::AI { class SiteEvaluationJob; }
namespace GameCore::AI { class StateVector; }
namespace GameCore::AI { class Tactical; }
namespace GameCore::AI { class TargetList; }
namespace GameCore::AI { class Targets; }
namespace GameCore::AI { class TechTreeAnalysis; }
namespace GameCore::AI::Trade { class City; }
namespace GameCore::AI::Trade { struct CityTradeConnection; }
namespace GameCore::AI::Trade { class Player; }
namespace GameCore::AI { struct TradeItem; }
namespace GameCore::AI { class TradeKnowledge; }
namespace GameCore::AI { class TriggeredTransition; }
namespace GameCore::AI { struct UnitEfficiencyInfo; }
namespace GameCore::AI { struct UnitInfo; }
namespace GameCore::AI { class UnitProduction; }
namespace GameCore::AI { class VictoryStrategy; }
namespace GameCore::AI { class WarKnowledge; }
namespace GameCore::Barbarian { class CampLocation; }
namespace GameCore::Barbarian { class ClansManager; }
namespace GameCore::Barbarian { class Instance; }
namespace GameCore::Barbarian { class Manager; }
namespace GameCore::Barbarian { class UniqueUnitClaimData; }
namespace GameCore::City { class BuildQueue; }
namespace GameCore::City { struct BuildingName; }
namespace GameCore::City { class Buildings; }
namespace GameCore::City { class Citizens; }
namespace GameCore::City { class Combat; }
namespace GameCore::City { class CulturalIdentity; }
namespace GameCore::City { class Culture; }
namespace GameCore::City { class DistrictBuildingProductionModifier; }
namespace GameCore::City { class Districts; }
namespace GameCore::City { struct DynamicAdjacencyBonus; }
namespace GameCore::City { struct FeatureOverride; }
namespace GameCore::City { struct FreePowerSource; }
namespace GameCore::City { struct GeneratedPowerSource; }
namespace GameCore::City { class Gold; }
namespace GameCore::City { class GreatWorkSlot; }
namespace GameCore::City { struct GreatWorkYieldModifier; }
namespace GameCore::City { class Growth; }
namespace GameCore::City { struct HappinessModifiers; }
namespace GameCore::City { struct ImprovementValidTerrain; }
namespace GameCore::City { class Instance; }
namespace GameCore::City { struct PlayerIdentityPresence; }
namespace GameCore::City { class Power; }
namespace GameCore::City { class Religion; }
namespace GameCore::City { class ReligionInCity; }
namespace GameCore::City { struct RequiredPowerSource; }
namespace GameCore::City { class Resources; }
namespace GameCore::City { struct TemporaryPowerSource; }
namespace GameCore::City { struct TerrainClassYieldImprovementModifiers; }
namespace GameCore::City { struct TerrainModifiers; }
namespace GameCore::City { struct TourismModifier; }
namespace GameCore::City { class Trade; }
namespace GameCore::City { struct YieldChangeFromFeatures; }
namespace GameCore::City { struct YieldPerTerrainType; }
namespace GameCore::Congress { class Discussion; }
namespace GameCore::Congress { class Manager; }
namespace GameCore::Congress { class Resolution; }
namespace GameCore::Congress { class ResolutionTarget; }
namespace GameCore::Context { class Achievements; }
namespace GameCore::Diplomacy::Deal { class Instance; }
namespace GameCore::District { class AdjacencyBonusMirror; }
namespace GameCore::District { class AppealYieldChange; }
namespace GameCore::District { class Instance; }
namespace GameCore::Emergency { class EmergencySignal; }
namespace GameCore::Emergency { class Instance; }
namespace GameCore::Emergency { class Manager; }
namespace GameCore::Formation { class Instance; }
namespace GameCore::FreeCities { class Instance; }
namespace GameCore::FreeCities { class Manager; }
namespace GameCore::Game { class ArchaeologicalRecord; }
namespace GameCore::Game { class Archaeology; }
namespace GameCore::Game { class CivicNode; }
namespace GameCore::Game::Climate { class CarbonSequestered; }
namespace GameCore::Game::Climate { class Drought; }
namespace GameCore::Game::Climate { class Manager; }
namespace GameCore::Game::Climate { class OneOff; }
namespace GameCore::Game::Climate { class ResourceConsumed; }
namespace GameCore::Game::Climate { class Storm; }
namespace GameCore::Game { class Culture; }
namespace GameCore::Game { class DiplomaticRelations; }
namespace GameCore::Game::Economic { class Manager; }
namespace GameCore::Game::Economic { struct PlayerCorporation; }
namespace GameCore::Game::Economic { struct PlayerIndustry; }
namespace GameCore::Game::Economic { struct ResourceMonopolySummary; }
namespace GameCore::Game { class Eras; }
namespace GameCore::Game::Fallout { class Instance; }
namespace GameCore::Game::Fallout { class Manager; }
namespace GameCore::Game::Fallout { struct NuclearReactors; }
namespace GameCore::Game::Gossip { struct AgendaData; }
namespace GameCore::Game::Gossip { struct AnarchyData; }
namespace GameCore::Game::Gossip { struct ArtifactData; }
namespace GameCore::Game::Gossip { struct CityBuildingData; }
namespace GameCore::Game::Gossip { struct CityData; }
namespace GameCore::Game::Gossip { struct CityDistrictData; }
namespace GameCore::Game::Gossip { struct CityStateData; }
namespace GameCore::Game::Gossip { struct ConquerCityData; }
namespace GameCore::Game::Gossip { struct GovernmentData; }
namespace GameCore::Game::Gossip { struct GreatPersonData; }
namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Game::Gossip { struct OtherPlayerData; }
namespace GameCore::Game::Gossip { struct PlayerBeliefData; }
namespace GameCore::Game::Gossip { struct PlayerCivicData; }
namespace GameCore::Game::Gossip { struct PlayerEraData; }
namespace GameCore::Game::Gossip { struct PlayerFeatureData; }
namespace GameCore::Game::Gossip { struct PlayerReligionData; }
namespace GameCore::Game::Gossip { struct PlayerTechData; }
namespace GameCore::Game::Gossip { struct PlotData; }
namespace GameCore::Game::Gossip { struct PolicyData; }
namespace GameCore::Game::Gossip { struct ProjectData; }
namespace GameCore::Game::Gossip { struct RandomEventData; }
namespace GameCore::Game::Gossip { struct RockConcertData; }
namespace GameCore::Game::Gossip { struct SpyData; }
namespace GameCore::Game::Gossip { struct StrategyData; }
namespace GameCore::Game::Gossip { class TurnVisibility; }
namespace GameCore::Game::Gossip { struct UnitData; }
namespace GameCore::Game::Gossip { struct UnitImprovementBuildingData; }
namespace GameCore::Game::Gossip { struct UnitImprovementData; }
namespace GameCore::Game::Gossip { struct UnitPromotionData; }
namespace GameCore::Game::Gossip { struct WMDData; }
namespace GameCore::Game::Gossip { struct WMDStrikeData; }
namespace GameCore::Game { class GreatPeople; }
namespace GameCore::Game { class GreatWork; }
namespace GameCore::Game { struct GrievanceLogItem; }
namespace GameCore::Game { class HeroesManager; }
namespace GameCore::Game { struct HistoricalEvent; }
namespace GameCore::Game::History { class Manager; }
namespace GameCore::Game::History { class Moment; }
namespace GameCore::Game { class Instance; }
namespace GameCore::Game { class NameManager; }
namespace GameCore::Game { class NationalParks; }
namespace GameCore::Game { class ParkData; }
namespace GameCore::Game { class RandomEvents; }
namespace GameCore::Game { class Religion; }
namespace GameCore::Game { class ReligionData; }
namespace GameCore::Game { class SecretSociety; }
namespace GameCore::Game { class SecretSocietyManager; }
namespace GameCore::Game { class Stats; }
namespace GameCore::Game { class TechNode; }
namespace GameCore::Game { class Techs; }
namespace GameCore::Game { class VictoryManager; }
namespace GameCore::GameSummary { class Instance; }
namespace GameCore::GameSummary { class Repository; }
namespace GameCore::Governor { struct GrievenceScoreModifier; }
namespace GameCore::Governor { class Instance; }
namespace GameCore::Map::Area { class Container; }
namespace GameCore::Map::Area { class Instance; }
namespace GameCore::Map::Continent { class Instance; }
namespace GameCore::Map::Feature { struct Eruption; }
namespace GameCore::Map::Feature { struct ExtraYield; }
namespace GameCore::Map::Feature { class FeatureYields; }
namespace GameCore::Map::Feature { struct Ice; }
namespace GameCore::Map::Feature { class NaturalWonderVolcano; }
namespace GameCore::Map::Feature { class Volcano; }
namespace GameCore::Map { class FeatureLayout; }
namespace GameCore::Map { class FeaturePlots; }
namespace GameCore::Map { class Instance; }
namespace GameCore::Map::Landmass { class Container; }
namespace GameCore::Map::Landmass { class Instance; }
namespace GameCore::Map::Player::Visibility { class Instance; }
namespace GameCore::Map::Player::Visibility { class Manager; }
namespace GameCore::Map::Player::Visibility { struct PlayerTypeCount; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Map::Region { class Chokepoint; }
namespace GameCore::Map::Region { class Container; }
namespace GameCore::Map::Region { class Instance; }
namespace GameCore::Map::River { struct Flood; }
namespace GameCore::Map::River { class Instance; }
namespace GameCore::Map::StartRegion { class Instance; }
namespace GameCore::Map::Team { class Attributes; }
namespace GameCore::Map::Terrain { class CoastalLowland; }
namespace GameCore::Map::Terrain { class Desert; }
namespace GameCore::Map::Terrain { class MountainRange; }
namespace GameCore::Map::Terrain { class NamedTerritory; }
namespace GameCore::Map::Territory { class Instance; }
namespace GameCore::Map { class UnitContainer; }
namespace GameCore::ObjectPairing { class Manager; }
namespace GameCore::Pathfinder { class ResultNode; }
namespace GameCore::Pathfinder { class ResultNodeArray; }
namespace GameCore::Player { struct AdditionalPillaging; }
namespace GameCore::Player { struct BannedDiploActionsSpecificCivilizations; }
namespace GameCore::Player { class BasePromotion; }
namespace GameCore::Player { struct BeliefYield; }
namespace GameCore::Player { class Bonuses; }
namespace GameCore::Player { class BuildingFavor; }
namespace GameCore::Player { struct CapturedSpy; }
namespace GameCore::Player { struct CasusBelliData; }
namespace GameCore::Player { struct ChopFeatureBehavior; }
namespace GameCore::Player { class Cities; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class CityResource; }
namespace GameCore::Player { struct CityWarWeariness; }
namespace GameCore::Player { struct CityWithSources; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::Player { class Congress; }
namespace GameCore::Player { struct CounterSpyYieldAward; }
namespace GameCore::Player { class CulturalIdentity; }
namespace GameCore::Player { class Culture; }
namespace GameCore::Player { class CultureBombTrigger; }
namespace GameCore::Player { struct DiploActionPrereqOverride; }
namespace GameCore::Player { struct DiploVisibilityAddition; }
namespace GameCore::Player { class Diplomacy; }
namespace GameCore::Player { class DiplomacyBlackboard; }
namespace GameCore::Player { struct DiplomaticCombatModifier; }
namespace GameCore::Player { class DiplomaticModifierTracker; }
namespace GameCore::Player { struct DiplomaticMovementModifier; }
namespace GameCore::Player { struct DiplomaticYieldModifier; }
namespace GameCore::Player { struct DistrictAndBuildingsCreateUnitWithAbilityByClass; }
namespace GameCore::Player { struct DistrictCreateUnit; }
namespace GameCore::Player { struct DistrictCreateYield; }
namespace GameCore::Player { struct DistrictUnlockCivic; }
namespace GameCore::Player { struct DistrictUnlockTech; }
namespace GameCore::Player { class Districts; }
namespace GameCore::Player { class Eras; }
namespace GameCore::Player { class Espionage; }
namespace GameCore::Player { struct FeatureUnlock; }
namespace GameCore::Player { class Formations; }
namespace GameCore::Player { class Goody_Hut; }
namespace GameCore::Player { class GovernmentSlot; }
namespace GameCore::Player { class GovernmentSlotReplacement; }
namespace GameCore::Player { class GovernmentTypeSlotModifier; }
namespace GameCore::Player { class Governors; }
namespace GameCore::Player { class GreatPeoplePoints; }
namespace GameCore::Player { struct GreatPersonEarnedBoost; }
namespace GameCore::Player { class GreatWorkObjectTourismModifier; }
namespace GameCore::Player { class HeroClaimData; }
namespace GameCore::Player { class HeroDiscoveryWeightData; }
namespace GameCore::Player { class Heroes; }
namespace GameCore::Player { class Improvements; }
namespace GameCore::Player { struct IncursionData; }
namespace GameCore::Player { class Influence; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Player { class Manager; }
namespace GameCore::Player { struct MessageData; }
namespace GameCore::Player { struct MissionHistoryRecord; }
namespace GameCore::Player { class NameManager; }
namespace GameCore::Player { class NotificationID; }
namespace GameCore::Player { struct OffMapSpy; }
namespace GameCore::Player { struct OldPromiseData_Do_Not_Use; }
namespace GameCore::Player { class PolicyFavor; }
namespace GameCore::Player { struct PromiseData; }
namespace GameCore::Player { class ProposedPromotion; }
namespace GameCore::Player { class Quests; }
namespace GameCore::Player { class RandomPromotionSelection; }
namespace GameCore::Player { class Religion; }
namespace GameCore::Player { struct ReligionBuildingYieldModifier; }
namespace GameCore::Player { struct ResolutionEffectRefund; }
namespace GameCore::Player { class Resources; }
namespace GameCore::Player { class Stats; }
namespace GameCore::Player { struct TargetCitySpyYieldPercent; }
namespace GameCore::Player { class Techs; }
namespace GameCore::Player { class TourismIntoFavor; }
namespace GameCore::Player { class TourismLocation; }
namespace GameCore::Player { class TouristCount; }
namespace GameCore::Player { class Trade; }
namespace GameCore::Player { class Treasury; }
namespace GameCore::Player { class TreeManagement; }
namespace GameCore::Player { class UnitID; }
namespace GameCore::Player { class Units; }
namespace GameCore::Player { class WMDs; }
namespace GameCore::Player { struct YieldChangePerEarnedGreatPersonClassOnResourceType; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Quests { class Manager; }
namespace GameCore::Quests { class QuestData; }
namespace GameCore { class Random; }
namespace GameCore::Reporting::Notification { class PlayerNotifications; }
namespace GameCore::Requirements { struct Results; }
namespace GameCore::Shared { class GameSummaryRepository; }
namespace GameCore::Trade { class Graph; }
namespace GameCore::Trade { class Manager; }
namespace GameCore::Trade { class Route; }
namespace GameCore::Trade { struct Vertex; }
namespace GameCore::Tutorial { class Instance; }
namespace GameCore::Unit { class Archaeology; }
namespace GameCore::Unit { class AttackRangeModifiers; }
namespace GameCore::Unit { class CombatModifiers; }
namespace GameCore::Unit { class Espionage; }
namespace GameCore::Unit { struct EspionageBonus; }
namespace GameCore::Unit { struct EspionageTimeReduction; }
namespace GameCore::Unit { class Experience; }
namespace GameCore::Unit { class GreatPerson; }
namespace GameCore::Unit { class HealthModifiers; }
namespace GameCore::Unit { class HealthReligionModifiers; }
namespace GameCore::Unit { class Hero; }
namespace GameCore::Unit { struct InitiationYieldPopulation; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit { class MovementModifiers; }
namespace GameCore::Unit::Operations { class OperationQueue; }
namespace GameCore::Unit { class Religion; }
namespace GameCore::Unit { class RockBand; }
namespace GameCore::Unit::Sight { class PlotEntry; }
namespace GameCore::Unit { class SightModifiers; }
namespace GameCore::Unit { class Trade; }
namespace GameEffects { struct ArgumentDefinition; }
namespace GameEffects { class Instance; }
namespace GameEffects { class ModifierSystem; }
namespace GameEffects::Objects { class Alliance; }
namespace GameEffects::Objects { class ArtifactExtraction; }
namespace GameEffects::Objects { class Belief; }
namespace GameEffects::Objects { class Congress; }
namespace GameEffects::Objects { class District; }
namespace GameEffects::Objects { class Emergency; }
namespace GameEffects::Objects { class Game; }
namespace GameEffects::Objects { class Improvement; }
namespace GameEffects::Objects { class Player; }
namespace GameEffects::Objects { class PotentialTradeRoute; }
namespace GameEffects::Objects { class Team; }
namespace GameEffects::Objects { class TradeRoute; }
namespace GameEffects::Objects { class Unit; }
namespace GameEffects::Objects { class UnitDeath; }
namespace GameEffects { class RequirementSystem; }
namespace Localization { class String; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace Serialization {

// XP2 declaration 0x2d50760
int ReadArray(::Serialization::IStream & loadFrom, bool * pArray, size_t uiArraySize);
// XP2 declaration 0x2d504c0
int ReadArray(::Serialization::IStream & loadFrom, int32 * pArray, size_t uiArraySize);
// XP2 declaration 0x2d503e0
int ReadArray(::Serialization::IStream & loadFrom, uint32 * pArray, size_t uiArraySize);
// XP2 declaration 0x2d50680
int ReadArray(::Serialization::IStream & loadFrom, int16 * pArray, size_t uiArraySize);
// XP2 declaration 0x2d505a0
int ReadArray(::Serialization::IStream & loadFrom, uint16 * pArray, size_t uiArraySize);
// XP2 declaration 0x2d50970
bool WriteArray(::Serialization::OStream & saveTo, const bool * pArray, size_t uiCount);
// XP2 declaration 0x2d50880
bool WriteArray(::Serialization::OStream & saveTo, const int32 * pArray, size_t uiCount);
// XP2 declaration 0x2d50830
bool WriteArray(::Serialization::OStream & saveTo, const uint32 * pArray, size_t uiCount);
// XP2 declaration 0x2d50920
bool WriteArray(::Serialization::OStream & saveTo, const int16 * pArray, size_t uiCount);
// XP2 declaration 0x2d508d0
bool WriteArray(::Serialization::OStream & saveTo, const uint16 * pArray, size_t uiCount);
// XP2 declaration 0x2c9afe0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::FixedPoint & readFrom);
// XP2 declaration 0x23f5750
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameEffects::ModifierSystem & modifierSystem);
// XP2 declaration 0x23f54c0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameEffects::RequirementSystem & requirementSystem);
// XP2 declaration 0x23f8720
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameEffects::ArgumentDefinition & readFrom);
// XP2 declaration 0x23f4b20
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameEffects::Instance & readFrom);
// XP2 declaration 0x2d4e3c0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const Localization::String & readFrom);
// XP2 declaration 0x23f85e0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const ::Types::GUID & readFrom);
// XP2 declaration 0x2a9e5a0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::GossipTypeCountList & readFrom);
// XP2 declaration 0x2a9e9c0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::IncursionMadeList & readFrom);
// XP2 declaration 0x2a9e860
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::PromiseTypeMadeList & readFrom);
// XP2 declaration 0x2a9e700
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::OldPromiseTypeMadeList & readFrom);
// XP2 declaration 0x29b6c60
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Gossip::OccurrenceList & kReadFrom);
// XP2 declaration 0x2a9e540
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const eastl::vector_map<GameCore::GossipTypes, unsigned int, eastl::less<GameCore::GossipTypes>, eastl::allocator>::value_type & readFrom);
// XP2 declaration 0x2a9e960
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const eastl::vector_map<GameCore::PromiseTypes, ::Types::Vector<GameCore::Player::IncursionData, ::Types::LinearAlloc::Default<1, 0> >, eastl::less<GameCore::PromiseTypes>, eastl::allocator>::value_type & readFrom);
// XP2 declaration 0x2a9e800
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const eastl::vector_map<GameCore::PromiseTypes, GameCore::Player::PromiseData, eastl::less<GameCore::PromiseTypes>, eastl::allocator>::value_type & readFrom);
// XP2 declaration 0x2a9e6a0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const eastl::vector_map<GameCore::PromiseTypes, GameCore::Player::OldPromiseData_Do_Not_Use, eastl::less<GameCore::PromiseTypes>, eastl::allocator>::value_type & readFrom);
// XP2 declaration 0x2a47240
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Map::PlotVector & readFrom);
// XP2 declaration 0x2d4eb70
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::CivicTypes & readFrom);
// XP2 declaration 0x294d890
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::FreeCities::Manager & readFrom);
// XP2 declaration 0x294b990
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::FreeCities::Instance & readFrom);
// XP2 declaration 0x2d500b0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::OrderTypes & readFrom);
// XP2 declaration 0x2a53b90
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Pathfinder::ResultNode & readFrom);
// XP2 declaration 0x2a53c50
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Pathfinder::ResultNodeArray & readFrom);
// XP2 declaration 0x2d4f490
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::QuestTypes & readFrom);
// XP2 declaration 0x2d4f5e0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::RouteTypes & readFrom);
// XP2 declaration 0x2d4fb70
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::YieldTypes & readFrom);
// XP2 declaration 0x2d4eb00
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AgendaTypes & readFrom);
// XP2 declaration 0x2d4f7a0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::BeliefTypes & readFrom);
// XP2 declaration 0x2d4f270
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::DomainTypes & readFrom);
// XP2 declaration 0x2d34940
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::GameSummary::Repository & readFrom);
// XP2 declaration 0x2a1f610
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::GameSummary::Instance & readFrom);
// XP2 declaration 0x2d50110
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::GossipTypes & readFrom);
// XP2 declaration 0x2bf6d80
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::MomentTypes & readFrom);
// XP2 declaration 0x2c9aba0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::PlayerTypes & readFrom);
// XP2 declaration 0x2d4f200
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::PolicyTypes & readFrom);
// XP2 declaration 0x2d50290
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::RelicSource & readFrom);
// XP2 declaration 0x2d4fc30
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::UnitAITypes & readFrom);
// XP2 declaration 0x2d4f120
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::FeatureTypes & readFrom);
// XP2 declaration 0x2d4ef60
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::MapSizeTypes & readFrom);
// XP2 declaration 0x2d4fab0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::PlunderTypes & readFrom);
// XP2 declaration 0x2d4f500
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::ProjectTypes & readFrom);
// XP2 declaration 0x2d50170
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::PromiseTypes & readFrom);
// XP2 declaration 0x2bcaf60
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Requirements::Results & readFrom);
// XP2 declaration 0x2d4f040
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::TerrainTypes & readFrom);
// XP2 declaration 0x2bf6bd0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AllianceTypes & readFrom);
// XP2 declaration 0x2d4ed30
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::BuildingTypes & readFrom);
// XP2 declaration 0x2d4ebe0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::DistrictTypes & readFrom);
// XP2 declaration 0x2bf6cb0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::GovernorTypes & readFrom);
// XP2 declaration 0x2d4f570
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::HandicapTypes & readFrom);
// XP2 declaration 0x2bf6eb0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::LoyaltyLevels & readFrom);
// XP2 declaration 0x2d2d580
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Notifications::Types & readFrom);
// XP2 declaration 0x2d2d5e0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Notifications::Severity::Types & readFrom);
// XP2 declaration 0x26961a0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::ObjectPairing::Manager & readFrom);
// XP2 declaration 0x2d4f730
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::ReligionTypes & readFrom);
// XP2 declaration 0x2d4ee80
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::ResourceTypes & readFrom);
// XP2 declaration 0x2d4efd0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::ContinentTypes & readFrom);
// XP2 declaration 0x2d4fcf0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::DirectionTypes & readFrom);
// XP2 declaration 0x2bf6c40
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::EmergencyTypes & readFrom);
// XP2 declaration 0x2d4f420
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::GreatWorkTypes & readFrom);
// XP2 declaration 0x2d4f810
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::HappinessTypes & readFrom);
// XP2 declaration 0x2d4fa40
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::HeroClassTypes & readFrom);
// XP2 declaration 0x2bf7610
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::DiscussionTypes & readFrom);
// XP2 declaration 0x2d4f190
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::GovernmentTypes & readFrom);
// XP2 declaration 0x2bf6de0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::MomentDataTypes & readFrom);
// XP2 declaration 0x2bf7450
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::NamedRiverTypes & readFrom);
// XP2 declaration 0x2bf75a0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::ResolutionTypes & readFrom);
// XP2 declaration 0x2d4fbd0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::BeliefYieldTypes & readFrom);
// XP2 declaration 0x2d4ee10
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::ImprovementTypes & readFrom);
// XP2 declaration 0x2bf7370
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::NamedDesertTypes & readFrom);
// XP2 declaration 0x2bf7530
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::RandomEventTypes & readFrom);
// XP2 declaration 0x2d4f9d0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::TurnSegmentTypes & readFrom);
// XP2 declaration 0x2d4f2d0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::UnitAbilityTypes & readFrom);
// XP2 declaration 0x2d4fd50
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::CityTransferTypes & readFrom);
// XP2 declaration 0x2d4f960
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::CivilizationTypes & readFrom);
// XP2 declaration 0x2bf74c0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::NamedVolcanoTypes & readFrom);
// XP2 declaration 0x2d4f0b0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::TerrainClassTypes & readFrom);
// XP2 declaration 0x2d4fdb0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::UnitActivityTypes & readFrom);
// XP2 declaration 0x2d4fe10
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::UnitAutomateTypes & readFrom);
// XP2 declaration 0x2d50050
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::CityOperationTypes & readFrom);
// XP2 declaration 0x2bf6e40
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::CommemorationTypes & readFrom);
// XP2 declaration 0x2bf76f0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::DeforestationTypes & readFrom);
// XP2 declaration 0x2d4fff0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::GreatWorkListIndex & readFrom);
// XP2 declaration 0x2d4ff30
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::GreatWorkSlotTypes & readFrom);
// XP2 declaration 0x2bf77d0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::MinorCivBonusTypes & readFrom);
// XP2 declaration 0x2bf73e0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::NamedMountainTypes & readFrom);
// XP2 declaration 0x2bf6f20
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::SecretSocietyTypes & readFrom);
// XP2 declaration 0x2d4f880
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::UnitOperationTypes & readFrom);
// XP2 declaration 0x2d4ecc0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::UnitPromotionTypes & readFrom);
// XP2 declaration 0x2bf7300
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::CoastalLowlandTypes & readFrom);
// XP2 declaration 0x2c9ac00
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::GovernmentSlotTypes & readFrom);
// XP2 declaration 0x2bf7680
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::RockBandResultTypes & readFrom);
// XP2 declaration 0x2c9af80
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::EndTurnBlockingTypes & readFrom);
// XP2 declaration 0x2d50230
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::FreePowerSourceTypes & readFrom);
// XP2 declaration 0x2d4ff90
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::GreatWorkObjectTypes & readFrom);
// XP2 declaration 0x2c9b0a0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::DiplomaticSourceTypes & readFrom);
// XP2 declaration 0x2d4f340
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::GreatPersonClassTypes & readFrom);
// XP2 declaration 0x2d4fe70
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::HiddenVisibilityTypes & readFrom);
// XP2 declaration 0x2d501d0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::DiplomaticYieldSources & readFrom);
// XP2 declaration 0x2d4fc90
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::MilitaryFormationTypes & readFrom);
// XP2 declaration 0x2d4fed0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::UnitOperationDirective & readFrom);
// XP2 declaration 0x2d502f0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::UnitPromotionClassTypes & readFrom);
// XP2 declaration 0x2bf7760
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::DeforestationEffectTypes & readFrom);
// XP2 declaration 0x2c9b040
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::DiplomaticVisibilityTypes & readFrom);
// XP2 declaration 0x2bf6d20
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::IdentityConversionOutcome & readFrom);
// XP2 declaration 0x2d4f3b0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::GreatPersonIndividualTypes & readFrom);
// XP2 declaration 0x2d4f8f0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::DiplomaticVisibilitySources & readFrom);
// XP2 declaration 0x205b820
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::Diplomatic & readFrom);
// XP2 declaration 0x21a7950
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::TargetList & readFrom);
// XP2 declaration 0x1fcf510
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::CityManager & readFrom);
// XP2 declaration 0x211e990
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::CityPlanner & readFrom);
// XP2 declaration 0x2094810
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::StateVector & readFrom);
// XP2 declaration 0x26c38d0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::Blackboard & readFrom);
// XP2 declaration 0x26c3820
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::StringTable & readFrom);
// XP2 declaration 0x26e9e90
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::ACTION_STATE & readFrom);
// XP2 declaration 0x26b38b0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BehaviorTree & readFrom);
// XP2 declaration 0x26e9eb0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::DecisionState & readFrom);
// XP2 declaration 0x26e9f80
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::NodeDefinition & readFrom);
// XP2 declaration 0x26c3300
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes> & readFrom);
// XP2 declaration 0x26c3260
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes> & readFrom);
// XP2 declaration 0x26c33a0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes> & readFrom);
// XP2 declaration 0x26c3440
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes> & readFrom);
// XP2 declaration 0x26c34e0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes> & readFrom);
// XP2 declaration 0x26c3580
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes> & readFrom);
// XP2 declaration 0x26c3620
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int> & readFrom);
// XP2 declaration 0x26e4040
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::Manager & readFrom);
// XP2 declaration 0x26c36e0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::BehaviorTree::DataEntry & readFrom);
// XP2 declaration 0x1fc9580
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::BoostManager & readFrom);
// XP2 declaration 0x1ffd300
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::CivKnowledge & readFrom);
// XP2 declaration 0x2140e00
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::InfluenceMap & readFrom);
// XP2 declaration 0x1ffd120
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::WarKnowledge & readFrom);
// XP2 declaration 0x1ffceb0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::ArmyKnowledge & readFrom);
// XP2 declaration 0x1ffc7c0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::CityKnowledge & readFrom);
// XP2 declaration 0x20280d0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::CivicAnalysis & readFrom);
// XP2 declaration 0x20ba5e0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::FlavorManager & readFrom);
// XP2 declaration 0x20f4140
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::MayhemTracker & readFrom);
// XP2 declaration 0x2171680
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::BeliefAnalysis & readFrom);
// XP2 declaration 0x211e160
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::GrandStrategic & readFrom);
// XP2 declaration 0x2191b90
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::PlotEvaluation & readFrom);
// XP2 declaration 0x2028680
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::PolicyAnalysis & readFrom);
// XP2 declaration 0x1ffd1e0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::TradeKnowledge & readFrom);
// XP2 declaration 0x21bcce0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::UnitProduction & readFrom);
// XP2 declaration 0x2094c40
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::DiplomaticState & readFrom);
// XP2 declaration 0x21a78b0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::ExplorationInfo & readFrom);
// XP2 declaration 0x21452f0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::MilitaryDefense & readFrom);
// XP2 declaration 0x1ffd090
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::PlayerKnowledge & readFrom);
// XP2 declaration 0x21d7fe0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::VictoryStrategy & readFrom);
// XP2 declaration 0x20841f0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::ActionEvalVector & readFrom);
// XP2 declaration 0x1ffcd90
::Serialization::OStream & operator<<(::Serialization::OStream & stream, const GameCore::AI::DistrictDefenses & readFrom);
// XP2 declaration 0x20b9200
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::EspionageManager & readFrom);
// XP2 declaration 0x2115780
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::GovernorAnalysis & readFrom);
// XP2 declaration 0x2182800
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::ReligiousManager & readFrom);
// XP2 declaration 0x2028b50
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::RockBandAnalysis & readFrom);
// XP2 declaration 0x2183b10
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::TechTreeAnalysis & readFrom);
// XP2 declaration 0x2d4f6c0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::DiplomaticActions & readFrom);
// XP2 declaration 0x2191a70
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::SiteEvaluationJob & readFrom);
// XP2 declaration 0x1ffcfe0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::BarbarianKnowledge & readFrom);
// XP2 declaration 0x1fd2d20
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::CityPlotEvaluation & readFrom);
// XP2 declaration 0x211e6c0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::CitySiteEvaluation & readFrom);
// XP2 declaration 0x2028950
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::ResolutionAnalysis & readFrom);
// XP2 declaration 0x21bc9e0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::UnitEfficiencyInfo & readFrom);
// XP2 declaration 0x2094ba0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::TriggeredTransition & readFrom);
// XP2 declaration 0x21718c0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::CityReligionAnalysis & readFrom);
// XP2 declaration 0x2053dc0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::CultureAi_GreatWorks & readFrom);
// XP2 declaration 0x2083d80
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::DiplomaticPreference & readFrom);
// XP2 declaration 0x20948c0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::DiplomaticTransition & readFrom);
// XP2 declaration 0x20e3660
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::GameModifierAnalysis & readFrom);
// XP2 declaration 0x20af660
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::EspionageCityAnalysis & readFrom);
// XP2 declaration 0x1fd2c80
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::CityPlotReservationInfo & readFrom);
// XP2 declaration 0x2083de0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::DiplomaticActionHandler & readFrom);
// XP2 declaration 0x211e900
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::CitySettleSiteEvaluation & readFrom);
// XP2 declaration 0x21159c0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::GovernorPromotionAnalysis & readFrom);
// XP2 declaration 0x2028400
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::GreatWorkCollectionAnalysis & readFrom);
// XP2 declaration 0x215a380
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::Move & readFrom);
// XP2 declaration 0x21b4580
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::Trade::CityTradeConnection & readFrom);
// XP2 declaration 0x21b4620
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::Trade::City & readFrom);
// XP2 declaration 0x21b4770
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::Trade::Player & readFrom);
// XP2 declaration 0x2d4fb10
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::Control::ControlPriority & readFrom);
// XP2 declaration 0x2009750
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::Control::UnitRequestContract & readFrom);
// XP2 declaration 0x2009810
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::Control::PurchasePlotContract & readFrom);
// XP2 declaration 0x2009790
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::Control::TechResearchContract & readFrom);
// XP2 declaration 0x20097d0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::Control::CivicResearchContract & readFrom);
// XP2 declaration 0x2009850
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::Control::DiplomaticActionContract & readFrom);
// XP2 declaration 0x2018250
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::Control::Handle & readFrom);
// XP2 declaration 0x201c890
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::Control::Factory & readFrom);
// XP2 declaration 0x201cf60
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::Control::Manager & readFrom);
// XP2 declaration 0x2018210
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::Control::Contract & readFrom);
// XP2 declaration 0x201cde0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::Control::Instance & readFrom);
// XP2 declaration 0x21a79c0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::Targets & readFrom);
// XP2 declaration 0x21a7720
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::AiTarget & readFrom);
// XP2 declaration 0x20a30f0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::Economic & readFrom);
// XP2 declaration 0x20f41b0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::GlobalAi & readFrom);
// XP2 declaration 0x2134860
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::Homeland & readFrom);
// XP2 declaration 0x21453f0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::Military & readFrom);
// XP2 declaration 0x215a450
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::MoveList & readFrom);
// XP2 declaration 0x21b7560
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::Planning::Manager & readFrom);
// XP2 declaration 0x21b7420
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::Planning::Instance & readFrom);
// XP2 declaration 0x2183d00
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::Research & readFrom);
// XP2 declaration 0x2195460
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::Tactical & readFrom);
// XP2 declaration 0x1ffcc40
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::UnitInfo & readFrom);
// XP2 declaration 0x1fd2f90
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::CityBuild & readFrom);
// XP2 declaration 0x2028c60
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::CultureAi & readFrom);
// XP2 declaration 0x20af790
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::Espionage & readFrom);
// XP2 declaration 0x2115ba0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::Governors & readFrom);
// XP2 declaration 0x215be50
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::Operation::OperationDef & readFrom);
// XP2 declaration 0x215c250
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::Operation::OperationTeam & readFrom);
// XP2 declaration 0x215bd40
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::Operation::TeamDefinition & readFrom);
// XP2 declaration 0x215c180
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::Operation::OperationTarget & readFrom);
// XP2 declaration 0x215bc20
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::Operation::TeamRequirement & readFrom);
// XP2 declaration 0x215c490
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::Operation::Operation & readFrom);
// XP2 declaration 0x2171a40
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::Religious & readFrom);
// XP2 declaration 0x205b750
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::TradeItem & readFrom);
// XP2 declaration 0x2d03be0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Map::StartRegion::Instance & readFrom);
// XP2 declaration 0x2a427a0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Map::FeaturePlots & readFrom);
// XP2 declaration 0x2a42740
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Map::FeatureLayout & readFrom);
// XP2 declaration 0x2a4dab0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Map::UnitContainer & readFrom);
// XP2 declaration 0x2d00dc0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Map::Area::Instance & readFrom);
// XP2 declaration 0x2cec530
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Map::Area::Container & readFrom);
// XP2 declaration 0x2bc84b0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Map::Plot::Instance & readFrom);
// XP2 declaration 0x2a4da30
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Map::Team::Attributes & readFrom);
// XP2 declaration 0x2de3dd0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Map::River::Flood & kReadFrom);
// XP2 declaration 0x2de3ec0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Map::River::Instance & kReadFrom);
// XP2 declaration 0x2bba610
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Map::Player::Visibility::PlayerTypeCount & readFrom);
// XP2 declaration 0x2bc0f50
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Map::Player::Visibility::Manager & readFrom);
// XP2 declaration 0x2bba130
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Map::Player::Visibility::Instance & readFrom);
// XP2 declaration 0x2d028a0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Map::Region::Chokepoint & readFrom);
// XP2 declaration 0x2d027d0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Map::Region::Instance & readFrom);
// XP2 declaration 0x2d09830
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Map::Region::Container & readFrom);
// XP2 declaration 0x2dd1ac0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Map::Feature::ExtraYield & kReadFrom);
// XP2 declaration 0x2dd1b40
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Map::Feature::FeatureYields & kReadFrom);
// XP2 declaration 0x2dd20b0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Map::Feature::NaturalWonderVolcano & kReadFrom);
// XP2 declaration 0x2dd1bc0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Map::Feature::Ice & kReadFrom);
// XP2 declaration 0x2dd1d20
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Map::Feature::Volcano & kReadFrom);
// XP2 declaration 0x2dd1c60
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Map::Feature::Eruption & kReadFrom);
// XP2 declaration 0x2ded890
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Map::Terrain::MountainRange & kReadFrom);
// XP2 declaration 0x2ded470
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Map::Terrain::CoastalLowland & kReadFrom);
// XP2 declaration 0x2ded960
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Map::Terrain::NamedTerritory & kReadFrom);
// XP2 declaration 0x2ded7c0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Map::Terrain::Desert & kReadFrom);
// XP2 declaration 0x2a46dd0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Map::Instance & readFrom);
// XP2 declaration 0x2d025c0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Map::Landmass::Instance & readFrom);
// XP2 declaration 0x2ceeb30
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Map::Landmass::Container & readFrom);
// XP2 declaration 0x2d01750
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Map::Continent::Instance & readFrom);
// XP2 declaration 0x2d03e70
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Map::Territory::Instance & readFrom);
// XP2 declaration 0x284c220
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::City::BuildQueue & readFrom);
// XP2 declaration 0x28627e0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::City::BuildingName & readFrom);
// XP2 declaration 0x2862690
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::City::GreatWorkSlot & readFrom);
// XP2 declaration 0x28c2810
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::City::ReligionInCity & readFrom);
// XP2 declaration 0x284c120
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::City::FeatureOverride & kReadFrom);
// XP2 declaration 0x28bdf70
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::City::FreePowerSource & readFrom);
// XP2 declaration 0x287f7d0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::City::TourismModifier & kReadFrom);
// XP2 declaration 0x2872220
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::City::CulturalIdentity & readFrom);
// XP2 declaration 0x2890db0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::City::TerrainModifiers & kReadFrom);
// XP2 declaration 0x2890d00
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::City::HappinessModifiers & kReadFrom);
// XP2 declaration 0x28be120
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::City::RequiredPowerSource & readFrom);
// XP2 declaration 0x2890bf0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::City::YieldPerTerrainType & kReadFrom);
// XP2 declaration 0x28be1c0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::City::GeneratedPowerSource & readFrom);
// XP2 declaration 0x28be070
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::City::TemporaryPowerSource & readFrom);
// XP2 declaration 0x2890910
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::City::DynamicAdjacencyBonus & kReadFrom);
// XP2 declaration 0x287f8f0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::City::GreatWorkYieldModifier & kReadFrom);
// XP2 declaration 0x2872120
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::City::PlayerIdentityPresence & readFrom);
// XP2 declaration 0x2890e50
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::City::ImprovementValidTerrain & kReadFrom);
// XP2 declaration 0x2862740
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::City::YieldChangeFromFeatures & readFrom);
// XP2 declaration 0x284c1a0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::City::DistrictBuildingProductionModifier & kReadFrom);
// XP2 declaration 0x2890eb0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::City::TerrainClassYieldImprovementModifiers & kReadFrom);
// XP2 declaration 0x2887340
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::City::Gold & readFrom);
// XP2 declaration 0x28be2d0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::City::Power & readFrom);
// XP2 declaration 0x28c71e0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::City::Trade & readFrom);
// XP2 declaration 0x2871980
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::City::Combat & readFrom);
// XP2 declaration 0x2889970
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::City::Growth & readFrom);
// XP2 declaration 0x287f9e0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::City::Culture & readFrom);
// XP2 declaration 0x286e7b0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::City::Citizens & readFrom);
// XP2 declaration 0x2890f30
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::City::Instance & readFrom);
// XP2 declaration 0x28c28e0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::City::Religion & readFrom);
// XP2 declaration 0x2862860
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::City::Buildings & readFrom);
// XP2 declaration 0x2884a40
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::City::Districts & readFrom);
// XP2 declaration 0x28c6190
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::City::Resources & readFrom);
// XP2 declaration 0x295eae0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::Archaeology & readFrom);
// XP2 declaration 0x29cdf90
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::GreatPeople & kReadFrom);
// XP2 declaration 0x29ff7f0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::NameManager & readFrom);
// XP2 declaration 0x2a0dda0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::RandomEvents & readFrom);
// XP2 declaration 0x2a15560
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::ReligionData & readFrom);
// XP2 declaration 0x2654a30
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::HeroesManager & readFrom);
// XP2 declaration 0x2a049b0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::NationalParks & readFrom);
// XP2 declaration 0x2dcbba0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::SecretSociety & readFrom);
// XP2 declaration 0x2a31790
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::VictoryManager & readFrom);
// XP2 declaration 0x2a0db90
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::HistoricalEvent & kReadFrom);
// XP2 declaration 0x29806c0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::GrievanceLogItem & readFrom);
// XP2 declaration 0x29807b0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::DiplomaticRelations & readFrom);
// XP2 declaration 0x295ea00
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::ArchaeologicalRecord & readFrom);
// XP2 declaration 0x2dcbc80
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::SecretSocietyManager & readFrom);
// XP2 declaration 0x2993d70
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::Eras & readFrom);
// XP2 declaration 0x2a1b4b0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::Stats & readFrom);
// XP2 declaration 0x2a2c1b0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::Techs & readFrom);
// XP2 declaration 0x29b5d30
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Gossip::AgendaData & kReadFrom);
// XP2 declaration 0x29b65b0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Gossip::PolicyData & kReadFrom);
// XP2 declaration 0x29b5e30
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Gossip::AnarchyData & kReadFrom);
// XP2 declaration 0x29b6610
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Gossip::ProjectData & kReadFrom);
// XP2 declaration 0x29b5ed0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Gossip::ArtifactData & kReadFrom);
// XP2 declaration 0x29b6850
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Gossip::StrategyData & kReadFrom);
// XP2 declaration 0x29b6090
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Gossip::CityStateData & kReadFrom);
// XP2 declaration 0x29b63b0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Gossip::PlayerEraData & kReadFrom);
// XP2 declaration 0x29b6940
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Gossip::WMDStrikeData & kReadFrom);
// XP2 declaration 0x29b6190
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Gossip::GovernmentData & kReadFrom);
// XP2 declaration 0x29b64f0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Gossip::PlayerTechData & kReadFrom);
// XP2 declaration 0x29b0fb0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Gossip::TurnVisibility & kReadFrom);
// XP2 declaration 0x29b6110
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Gossip::ConquerCityData & kReadFrom);
// XP2 declaration 0x29b61f0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Gossip::GreatPersonData & kReadFrom);
// XP2 declaration 0x29b6290
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Gossip::OtherPlayerData & kReadFrom);
// XP2 declaration 0x29b6350
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Gossip::PlayerCivicData & kReadFrom);
// XP2 declaration 0x29b6690
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Gossip::RandomEventData & kReadFrom);
// XP2 declaration 0x29b66f0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Gossip::RockConcertData & kReadFrom);
// XP2 declaration 0x29b5f90
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Gossip::CityBuildingData & kReadFrom);
// XP2 declaration 0x29b6010
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Gossip::CityDistrictData & kReadFrom);
// XP2 declaration 0x29b62f0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Gossip::PlayerBeliefData & kReadFrom);
// XP2 declaration 0x29b6430
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Gossip::PlayerFeatureData & kReadFrom);
// XP2 declaration 0x29b6be0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Gossip::UnitPromotionData & kReadFrom);
// XP2 declaration 0x29b6490
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Gossip::PlayerReligionData & kReadFrom);
// XP2 declaration 0x29b6a00
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Gossip::UnitImprovementData & kReadFrom);
// XP2 declaration 0x29b6a80
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Gossip::UnitImprovementBuildingData & kReadFrom);
// XP2 declaration 0x29b1160
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::Gossip::Manager & readFrom);
// XP2 declaration 0x29b67b0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Gossip::SpyData & kReadFrom);
// XP2 declaration 0x29b68e0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Gossip::WMDData & kReadFrom);
// XP2 declaration 0x29b5f30
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Gossip::CityData & kReadFrom);
// XP2 declaration 0x29b6550
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Gossip::PlotData & kReadFrom);
// XP2 declaration 0x29b69a0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Gossip::UnitData & kReadFrom);
// XP2 declaration 0x2966f40
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Climate::ResourceConsumed & kReadFrom);
// XP2 declaration 0x29670c0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Climate::CarbonSequestered & kReadFrom);
// XP2 declaration 0x2966b00
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Climate::Storm & kReadFrom);
// XP2 declaration 0x2966e00
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Climate::OneOff & kReadFrom);
// XP2 declaration 0x2966ce0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::Climate::Drought & kReadFrom);
// XP2 declaration 0x2967140
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::Climate::Manager & readFrom);
// XP2 declaration 0x2977030
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::Culture & readFrom);
// XP2 declaration 0x29a8070
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::Fallout::NuclearReactors & readFrom);
// XP2 declaration 0x29a8130
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::Fallout::Manager & readFrom);
// XP2 declaration 0x29a7ff0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::Fallout::Instance & readFrom);
// XP2 declaration 0x29df6f0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::History::Moment & readFrom);
// XP2 declaration 0x29d9e40
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::History::Manager & readFrom);
// XP2 declaration 0x26461c0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::Economic::PlayerIndustry & readFrom);
// XP2 declaration 0x2646280
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::Economic::PlayerCorporation & readFrom);
// XP2 declaration 0x2646140
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::Economic::ResourceMonopolySummary & readFrom);
// XP2 declaration 0x26463a0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::Economic::Manager & readFrom);
// XP2 declaration 0x2d7a7c0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::Instance & readFrom);
// XP2 declaration 0x2a048f0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::ParkData & readFrom);
// XP2 declaration 0x2a157c0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::Religion & readFrom);
// XP2 declaration 0x2a2c0c0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::TechNode & readFrom);
// XP2 declaration 0x2976e00
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::CivicNode & readFrom);
// XP2 declaration 0x2976ee0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::GreatWork & readFrom);
// XP2 declaration 0x2c17db0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Unit::Experience & readFrom);
// XP2 declaration 0x2da66b0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Unit::Operations::OperationQueue & readFrom);
// XP2 declaration 0x2c11e30
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Unit::Archaeology & readFrom);
// XP2 declaration 0x2c194b0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Unit::GreatPerson & kReadFrom);
// XP2 declaration 0x2c15aa0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Unit::EspionageBonus & kReadFrom);
// XP2 declaration 0x2c24e30
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Unit::SightModifiers & readFrom);
// XP2 declaration 0x2c24370
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Unit::CombatModifiers & readFrom);
// XP2 declaration 0x2c241d0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Unit::HealthModifiers & readFrom);
// XP2 declaration 0x2c24bd0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Unit::MovementModifiers & readFrom);
// XP2 declaration 0x2c24eb0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Unit::AttackRangeModifiers & readFrom);
// XP2 declaration 0x2c15b40
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Unit::EspionageTimeReduction & kReadFrom);
// XP2 declaration 0x2c242a0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Unit::HealthReligionModifiers & readFrom);
// XP2 declaration 0x2c43db0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Unit::InitiationYieldPopulation & kReadFrom);
// XP2 declaration 0x2c1bb20
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Unit::Hero & kReadFrom);
// XP2 declaration 0x2c458e0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Unit::Sight::PlotEntry & readFrom);
// XP2 declaration 0x2c48500
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Unit::Trade & kReadFrom);
// XP2 declaration 0x2c22d00
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Unit::Instance & readFrom);
// XP2 declaration 0x2c43ad0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Unit::Religion & readFrom);
// XP2 declaration 0x2c44af0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Unit::RockBand & kReadFrom);
// XP2 declaration 0x2c15bc0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Unit::Espionage & readFrom);
// XP2 declaration 0x2bf7fe0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Trade::Graph & readFrom);
// XP2 declaration 0x2c113f0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Trade::Route & readFrom);
// XP2 declaration 0x2bf7ef0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Trade::Vertex & readFrom);
// XP2 declaration 0x2c050b0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Trade::Manager & readFrom);
// XP2 declaration 0x2b04d70
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::Formations & readFrom);
// XP2 declaration 0x2b5d020
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::BeliefYield & readFrom);
// XP2 declaration 0x2aefe20
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::CapturedSpy & readFrom);
// XP2 declaration 0x2c9ac60
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::ComponentID & readFrom);
// XP2 declaration 0x2a9c0e0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Player::MessageData & kReadFrom);
// XP2 declaration 0x2b54eb0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::NameManager & readFrom);
// XP2 declaration 0x2a6e230
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::PolicyFavor & readFrom);
// XP2 declaration 0x2a9be20
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Player::PromiseData & kReadFrom);
// XP2 declaration 0x2b6bca0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::CityResource & readFrom);
// XP2 declaration 0x2b1cd70
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::Improvements & readFrom);
// XP2 declaration 0x2a6def0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::TouristCount & readFrom);
// XP2 declaration 0x2ba19e0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::BasePromotion & readFrom);
// XP2 declaration 0x2a6e2b0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::BuildingFavor & readFrom);
// XP2 declaration 0x2a6e090
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::FeatureUnlock & readFrom);
// XP2 declaration 0x269b540
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::HeroClaimData & readFrom);
// XP2 declaration 0x2a9bf40
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Player::IncursionData & kReadFrom);
// XP2 declaration 0x2a9bf60
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Player::CasusBelliData & kReadFrom);
// XP2 declaration 0x2a6dd30
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::GovernmentSlot & readFrom);
// XP2 declaration 0x2c9ae70
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::NotificationID & readFrom);
// XP2 declaration 0x2ba0990
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::TreeManagement & readFrom);
// XP2 declaration 0x2af0150
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::CityWithSources & readFrom);
// XP2 declaration 0x2a6df50
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::TourismLocation & readFrom);
// XP2 declaration 0x2a9bd40
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Player::CityWarWeariness & kReadFrom);
// XP2 declaration 0x2a6b4b0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::CulturalIdentity & readFrom);
// XP2 declaration 0x2a6e110
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::TourismIntoFavor & readFrom);
// XP2 declaration 0x2b10cb0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Player::GreatPeoplePoints & kReadFrom);
// XP2 declaration 0x2ba1960
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::ProposedPromotion & readFrom);
// XP2 declaration 0x2a6dfd0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::CultureBombTrigger & readFrom);
// XP2 declaration 0x2adfd70
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::DistrictCreateUnit & readFrom);
// XP2 declaration 0x2adfe90
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::DistrictUnlockTech & readFrom);
// XP2 declaration 0x2b4ed60
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Player::AdditionalPillaging & kReadFrom);
// XP2 declaration 0x2b4ecc0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Player::ChopFeatureBehavior & kReadFrom);
// XP2 declaration 0x2ada390
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::DiplomacyBlackboard & readFrom);
// XP2 declaration 0x2adfc90
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::DistrictCreateYield & readFrom);
// XP2 declaration 0x2adff10
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::DistrictUnlockCivic & readFrom);
// XP2 declaration 0x2af03a0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Player::CounterSpyYieldAward & kReadFrom);
// XP2 declaration 0x2af01f0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::MissionHistoryRecord & readFrom);
// XP2 declaration 0x2b10bf0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Player::GreatPersonEarnedBoost & kReadFrom);
// XP2 declaration 0x2a653e0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::ResolutionEffectRefund & readFrom);
// XP2 declaration 0x2a9bca0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Player::DiploVisibilityAddition & kReadFrom);
// XP2 declaration 0x2a9c1a0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Player::DiplomaticYieldModifier & kReadFrom);
// XP2 declaration 0x269b4c0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::HeroDiscoveryWeightData & readFrom);
// XP2 declaration 0x2a9c330
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Player::DiplomaticCombatModifier & kReadFrom);
// XP2 declaration 0x2ba18e0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::RandomPromotionSelection & readFrom);
// XP2 declaration 0x2a9c3f0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Player::DiploActionPrereqOverride & kReadFrom);
// XP2 declaration 0x2ada7c0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::DiplomaticModifierTracker & readFrom);
// XP2 declaration 0x2a6dd90
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::GovernmentSlotReplacement & readFrom);
// XP2 declaration 0x2a9bda0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Player::OldPromiseData_Do_Not_Use & kReadFrom);
// XP2 declaration 0x2af0440
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Player::TargetCitySpyYieldPercent & kReadFrom);
// XP2 declaration 0x2a9c290
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Player::DiplomaticMovementModifier & kReadFrom);
// XP2 declaration 0x2a6de50
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::GovernmentTypeSlotModifier & readFrom);
// XP2 declaration 0x2b5d100
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::ReligionBuildingYieldModifier & readFrom);
// XP2 declaration 0x2a6e190
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::GreatWorkObjectTourismModifier & readFrom);
// XP2 declaration 0x2a9c490
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Player::BannedDiploActionsSpecificCivilizations & kReadFrom);
// XP2 declaration 0x2adfdf0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::DistrictAndBuildingsCreateUnitWithAbilityByClass & readFrom);
// XP2 declaration 0x2aee400
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::Eras & readFrom);
// XP2 declaration 0x2bc5fb0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::WMDs & readFrom);
// XP2 declaration 0x2b10b30
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::YieldChangePerEarnedGreatPersonClassOnResourceType & readFrom);
// XP2 declaration 0x2b7c710
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::Stats & readFrom);
// XP2 declaration 0x2b89f90
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::Techs & readFrom);
// XP2 declaration 0x2b92910
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::Trade & readFrom);
// XP2 declaration 0x2ba1a80
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::Units & readFrom);
// XP2 declaration 0x2a579d0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::Cities & readFrom);
// XP2 declaration 0x2c9ad10
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::CityID & readFrom);
// XP2 declaration 0x269b310
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::Heroes & readFrom);
// XP2 declaration 0x2b5cb40
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::Quests & readFrom);
// XP2 declaration 0x2c9adc0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::UnitID & readFrom);
// XP2 declaration 0x2a562e0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::Bonuses & readFrom);
// XP2 declaration 0x2a6e330
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::Culture & readFrom);
// XP2 declaration 0x2b51060
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::Manager & readFrom);
// XP2 declaration 0x2a65480
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::Congress & readFrom);
// XP2 declaration 0x2b4ee00
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::Instance & readFrom);
// XP2 declaration 0x2b5d1a0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::Religion & readFrom);
// XP2 declaration 0x2b99260
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::Treasury & readFrom);
// XP2 declaration 0x2a9c520
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::Diplomacy & readFrom);
// XP2 declaration 0x2adff90
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::Districts & readFrom);
// XP2 declaration 0x2af04c0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::Espionage & readFrom);
// XP2 declaration 0x2b06130
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::Goody_Hut & readFrom);
// XP2 declaration 0x2b09260
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::Governors & readFrom);
// XP2 declaration 0x2b1ed50
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Player::Influence & kReadFrom);
// XP2 declaration 0x2aeff70
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::OffMapSpy & readFrom);
// XP2 declaration 0x2b6b0f0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::Resources & readFrom);
// XP2 declaration 0x26a6c00
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Quests::Manager & readFrom);
// XP2 declaration 0x2c9a940
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Quests::QuestData & kReadFrom);
// XP2 declaration 0x2d48a00
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Random & readFrom);
// XP2 declaration 0x2d3a900
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Shared::GameSummaryRepository & readFrom);
// XP2 declaration 0x28ec5d0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Context::Achievements & readFrom);
// XP2 declaration 0x2c49a10
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Congress::Discussion & readFrom);
// XP2 declaration 0x2c55a20
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Congress::Resolution & readFrom);
// XP2 declaration 0x2c55ac0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Congress::ResolutionTarget & readFrom);
// XP2 declaration 0x2c496e0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Congress::Manager & readFrom);
// XP2 declaration 0x291ccd0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::District::AppealYieldChange & readFrom);
// XP2 declaration 0x291cc10
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::District::AdjacencyBonusMirror & readFrom);
// XP2 declaration 0x291cd70
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::District::Instance & readFrom);
// XP2 declaration 0x2d4eda0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::EraTypes & readFrom);
// XP2 declaration 0x2a36ab0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Governor::GrievenceScoreModifier & readFrom);
// XP2 declaration 0x2a36430
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Governor::Instance & readFrom);
// XP2 declaration 0x2c11de0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Tutorial::Instance & readFrom);
// XP2 declaration 0x2d4f650
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::WMDTypes & readFrom);
// XP2 declaration 0x2d50360
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::WarTypes & readFrom);
// XP2 declaration 0x282d290
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Barbarian::CampLocation & kReadFrom);
// XP2 declaration 0x2636cb0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Barbarian::ClansManager & readFrom);
// XP2 declaration 0x2636d80
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Barbarian::UniqueUnitClaimData & readFrom);
// XP2 declaration 0x282d310
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Barbarian::Manager & readFrom);
// XP2 declaration 0x2824c40
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Barbarian::Instance & readFrom);
// XP2 declaration 0x2c67c20
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Diplomacy::Deal::Instance & kReadFrom);
// XP2 declaration 0x292a200
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Emergency::EmergencySignal & readFrom);
// XP2 declaration 0x292a2e0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Emergency::Manager & readFrom);
// XP2 declaration 0x2929f00
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Emergency::Instance & readFrom);
// XP2 declaration 0x293b440
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Formation::Instance & readFrom);
// XP2 declaration 0x2c9af20
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::PlotCoord & readFrom);
// XP2 declaration 0x2d305c0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Reporting::Notification::PlayerNotifications & readFrom);
// XP2 declaration 0x2d4eef0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::TechTypes & readFrom);
// XP2 declaration 0x2d4ec50
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::UnitTypes & readFrom);
// XP2 declaration 0x23f4d70
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameEffects::ModifierObjectReference & object);
// XP2 declaration 0x23f7fe0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameEffects::ModifierDefinitionReference & definition);
// XP2 declaration 0x23f09e0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const std::shared_ptr<GameEffects::Objects::TradeRoute> & readFrom);
// XP2 declaration 0x23ed1f0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const std::shared_ptr<GameEffects::Objects::Improvement> & readFrom);
// XP2 declaration 0x2372a20
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const std::shared_ptr<GameEffects::Objects::ArtifactExtraction> & readFrom);
// XP2 declaration 0x23eefb0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const std::shared_ptr<GameEffects::Objects::PotentialTradeRoute> & readFrom);
// XP2 declaration 0x23eb990
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const std::shared_ptr<GameEffects::Objects::Game> & readFrom);
// XP2 declaration 0x23efe00
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const std::shared_ptr<GameEffects::Objects::Team> & readFrom);
// XP2 declaration 0x23f1570
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const std::shared_ptr<GameEffects::Objects::Unit> & readFrom);
// XP2 declaration 0x23e8c00
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const std::shared_ptr<GameEffects::Objects::Belief> & readFrom);
// XP2 declaration 0x23edb70
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const std::shared_ptr<GameEffects::Objects::Player> & readFrom);
// XP2 declaration 0x23e84c0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const std::shared_ptr<GameEffects::Objects::Alliance> & readFrom);
// XP2 declaration 0x23e9d80
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const std::shared_ptr<GameEffects::Objects::Congress> & readFrom);
// XP2 declaration 0x23ea980
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const std::shared_ptr<GameEffects::Objects::District> & readFrom);
// XP2 declaration 0x23eb4b0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const std::shared_ptr<GameEffects::Objects::Emergency> & readFrom);
// XP2 declaration 0x23739b0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const std::shared_ptr<GameEffects::Objects::UnitDeath> & readFrom);
// XP2 declaration 0x2d51b90
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const std::string & readFrom);
// XP2 declaration 0x23f84f0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameEffects::ModifierObjectReferenceList & readFrom);
// XP2 declaration 0x2c9b010
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::FixedPoint & writeTo);
// XP2 declaration 0x23f7030
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameEffects::ModifierSystem & modifierSystem);
// XP2 declaration 0x23f7d20
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameEffects::RequirementSystem & requirementSystem);
// XP2 declaration 0x23f87e0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameEffects::ArgumentDefinition & writeTo);
// XP2 declaration 0x23f5e70
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameEffects::Instance & instance);
// XP2 declaration 0x2d4e6e0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, Localization::String & writeTo);
// XP2 declaration 0x23f8680
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, ::Types::GUID & writeTo);
// XP2 declaration 0x2a9e620
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::GossipTypeCountList & writeTo);
// XP2 declaration 0x2a9ea40
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::IncursionMadeList & writeTo);
// XP2 declaration 0x2a9e8e0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::PromiseTypeMadeList & writeTo);
// XP2 declaration 0x2a9e780
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::OldPromiseTypeMadeList & writeTo);
// XP2 declaration 0x29b6d30
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Gossip::OccurrenceList & kWriteTo);
// XP2 declaration 0x2a9e570
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, eastl::vector_map<GameCore::GossipTypes, unsigned int, eastl::less<GameCore::GossipTypes>, eastl::allocator>::value_type & writeTo);
// XP2 declaration 0x2a9e990
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, eastl::vector_map<GameCore::PromiseTypes, ::Types::Vector<GameCore::Player::IncursionData, ::Types::LinearAlloc::Default<1, 0> >, eastl::less<GameCore::PromiseTypes>, eastl::allocator>::value_type & writeTo);
// XP2 declaration 0x2a9e830
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, eastl::vector_map<GameCore::PromiseTypes, GameCore::Player::PromiseData, eastl::less<GameCore::PromiseTypes>, eastl::allocator>::value_type & writeTo);
// XP2 declaration 0x2a9e6d0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, eastl::vector_map<GameCore::PromiseTypes, GameCore::Player::OldPromiseData_Do_Not_Use, eastl::less<GameCore::PromiseTypes>, eastl::allocator>::value_type & writeTo);
// XP2 declaration 0x2a472c0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Map::PlotVector & writeTo);
// XP2 declaration 0x2d4eba0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::CivicTypes & writeTo);
// XP2 declaration 0x294d930
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::FreeCities::Manager & writeTo);
// XP2 declaration 0x294ba50
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::FreeCities::Instance & writeTo);
// XP2 declaration 0x2d500e0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::OrderTypes & writeTo);
// XP2 declaration 0x2a53bf0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Pathfinder::ResultNode & writeTo);
// XP2 declaration 0x2a53cb0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Pathfinder::ResultNodeArray & writeTo);
// XP2 declaration 0x2d4f4c0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::QuestTypes & writeTo);
// XP2 declaration 0x2d4f610
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::RouteTypes & writeTo);
// XP2 declaration 0x2d4fba0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::YieldTypes & writeTo);
// XP2 declaration 0x2d4eb30
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AgendaTypes & writeTo);
// XP2 declaration 0x2d4f7d0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::BeliefTypes & writeTo);
// XP2 declaration 0x2d4f2a0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::DomainTypes & writeTo);
// XP2 declaration 0x2d34ee0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::GameSummary::Repository & writeTo);
// XP2 declaration 0x2a1f660
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::GameSummary::Instance & writeTo);
// XP2 declaration 0x2d50140
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::GossipTypes & writeTo);
// XP2 declaration 0x2bf6db0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::MomentTypes & writeTo);
// XP2 declaration 0x2c9abd0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::PlayerTypes & writeTo);
// XP2 declaration 0x2d4f230
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::PolicyTypes & writeTo);
// XP2 declaration 0x2d502c0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::RelicSource & writeTo);
// XP2 declaration 0x2d4fc60
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::UnitAITypes & writeTo);
// XP2 declaration 0x2d4f150
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::FeatureTypes & writeTo);
// XP2 declaration 0x2d4ef90
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::MapSizeTypes & writeTo);
// XP2 declaration 0x2d4fae0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::PlunderTypes & writeTo);
// XP2 declaration 0x2d4f530
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::ProjectTypes & writeTo);
// XP2 declaration 0x2d501a0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::PromiseTypes & writeTo);
// XP2 declaration 0x2bcb210
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Requirements::Results & writeTo);
// XP2 declaration 0x2d4f070
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::TerrainTypes & writeTo);
// XP2 declaration 0x2bf6c00
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AllianceTypes & writeTo);
// XP2 declaration 0x2d4ed60
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::BuildingTypes & writeTo);
// XP2 declaration 0x2d4ec10
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::DistrictTypes & writeTo);
// XP2 declaration 0x2bf6ce0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::GovernorTypes & writeTo);
// XP2 declaration 0x2d4f5a0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::HandicapTypes & writeTo);
// XP2 declaration 0x2bf6ee0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::LoyaltyLevels & writeTo);
// XP2 declaration 0x2d2d5b0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Notifications::Types & writeTo);
// XP2 declaration 0x2d2d610
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Notifications::Severity::Types & writeTo);
// XP2 declaration 0x26962f0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::ObjectPairing::Manager & writeTo);
// XP2 declaration 0x2d4f760
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::ReligionTypes & writeTo);
// XP2 declaration 0x2d4eeb0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::ResourceTypes & writeTo);
// XP2 declaration 0x2d4f000
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::ContinentTypes & writeTo);
// XP2 declaration 0x2d4fd20
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::DirectionTypes & writeTo);
// XP2 declaration 0x2bf6c70
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::EmergencyTypes & writeTo);
// XP2 declaration 0x2d4f450
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::GreatWorkTypes & writeTo);
// XP2 declaration 0x2d4f840
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::HappinessTypes & writeTo);
// XP2 declaration 0x2d4fa70
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::HeroClassTypes & writeTo);
// XP2 declaration 0x2bf7640
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::DiscussionTypes & writeTo);
// XP2 declaration 0x2d4f1c0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::GovernmentTypes & writeTo);
// XP2 declaration 0x2bf6e10
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::MomentDataTypes & writeTo);
// XP2 declaration 0x2bf7480
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::NamedRiverTypes & writeTo);
// XP2 declaration 0x2bf75d0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::ResolutionTypes & writeTo);
// XP2 declaration 0x2d4fc00
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::BeliefYieldTypes & writeTo);
// XP2 declaration 0x2d4ee40
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::ImprovementTypes & writeTo);
// XP2 declaration 0x2bf73a0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::NamedDesertTypes & writeTo);
// XP2 declaration 0x2bf7560
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::RandomEventTypes & writeTo);
// XP2 declaration 0x2d4fa00
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::TurnSegmentTypes & writeTo);
// XP2 declaration 0x2d4f300
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::UnitAbilityTypes & writeTo);
// XP2 declaration 0x2d4fd80
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::CityTransferTypes & writeTo);
// XP2 declaration 0x2d4f990
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::CivilizationTypes & writeTo);
// XP2 declaration 0x2bf74f0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::NamedVolcanoTypes & writeTo);
// XP2 declaration 0x2d4f0e0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::TerrainClassTypes & writeTo);
// XP2 declaration 0x2d4fde0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::UnitActivityTypes & writeTo);
// XP2 declaration 0x2d4fe40
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::UnitAutomateTypes & writeTo);
// XP2 declaration 0x2d50080
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::CityOperationTypes & writeTo);
// XP2 declaration 0x2bf6e70
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::CommemorationTypes & writeTo);
// XP2 declaration 0x2bf7720
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::DeforestationTypes & writeTo);
// XP2 declaration 0x2d50020
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::GreatWorkListIndex & writeTo);
// XP2 declaration 0x2d4ff60
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::GreatWorkSlotTypes & writeTo);
// XP2 declaration 0x2bf7800
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::MinorCivBonusTypes & writeTo);
// XP2 declaration 0x2bf7410
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::NamedMountainTypes & writeTo);
// XP2 declaration 0x2bf6f50
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::SecretSocietyTypes & writeTo);
// XP2 declaration 0x2d4f8b0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::UnitOperationTypes & writeTo);
// XP2 declaration 0x2d4ecf0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::UnitPromotionTypes & writeTo);
// XP2 declaration 0x2bf7330
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::CoastalLowlandTypes & writeTo);
// XP2 declaration 0x2c9ac30
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::GovernmentSlotTypes & writeTo);
// XP2 declaration 0x2bf76b0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::RockBandResultTypes & writeTo);
// XP2 declaration 0x2c9afb0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::EndTurnBlockingTypes & writeTo);
// XP2 declaration 0x2d50260
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::FreePowerSourceTypes & writeTo);
// XP2 declaration 0x2d4ffc0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::GreatWorkObjectTypes & writeTo);
// XP2 declaration 0x2c9b0d0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::DiplomaticSourceTypes & writeTo);
// XP2 declaration 0x2d4f370
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::GreatPersonClassTypes & writeTo);
// XP2 declaration 0x2d4fea0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::HiddenVisibilityTypes & writeTo);
// XP2 declaration 0x2d50200
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::DiplomaticYieldSources & writeTo);
// XP2 declaration 0x2d4fcc0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::MilitaryFormationTypes & writeTo);
// XP2 declaration 0x2d4ff00
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::UnitOperationDirective & writeTo);
// XP2 declaration 0x2d50320
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::UnitPromotionClassTypes & writeTo);
// XP2 declaration 0x2bf7790
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::DeforestationEffectTypes & writeTo);
// XP2 declaration 0x2c9b070
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::DiplomaticVisibilityTypes & writeTo);
// XP2 declaration 0x2bf6d50
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::IdentityConversionOutcome & writeTo);
// XP2 declaration 0x2d4f3e0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::GreatPersonIndividualTypes & writeTo);
// XP2 declaration 0x2d4f920
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::DiplomaticVisibilitySources & writeTo);
// XP2 declaration 0x205ba90
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::Diplomatic & writeTo);
// XP2 declaration 0x21a7990
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::TargetList & writeTo);
// XP2 declaration 0x1fcf580
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::CityManager & writeTo);
// XP2 declaration 0x211e9f0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::CityPlanner & writeTo);
// XP2 declaration 0x2094860
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::StateVector & writeTo);
// XP2 declaration 0x26c39e0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::Blackboard & writeTo);
// XP2 declaration 0x26c3880
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::StringTable & writeTo);
// XP2 declaration 0x26e9ea0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::ACTION_STATE & writeTo);
// XP2 declaration 0x26b3a40
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BehaviorTree & writeTo);
// XP2 declaration 0x26e9f20
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::DecisionState & writeTo);
// XP2 declaration 0x26eaf70
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::NodeDefinition & writeTo);
// XP2 declaration 0x26c3350
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes> & writeTo);
// XP2 declaration 0x26c32b0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes> & writeTo);
// XP2 declaration 0x26c33f0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes> & writeTo);
// XP2 declaration 0x26c3490
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes> & writeTo);
// XP2 declaration 0x26c3530
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes> & writeTo);
// XP2 declaration 0x26c35d0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes> & writeTo);
// XP2 declaration 0x26c3660
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int> & writeTo);
// XP2 declaration 0x26e40c0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::Manager & writeTo);
// XP2 declaration 0x26c3770
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::BehaviorTree::DataEntry & writeTo);
// XP2 declaration 0x1fc9630
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::BoostManager & writeTo);
// XP2 declaration 0x1ffd410
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::CivKnowledge & writeTo);
// XP2 declaration 0x2140e50
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::InfluenceMap & writeTo);
// XP2 declaration 0x1ffd180
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::WarKnowledge & writeTo);
// XP2 declaration 0x1ffcf20
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::ArmyKnowledge & writeTo);
// XP2 declaration 0x1ffc970
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::CityKnowledge & writeTo);
// XP2 declaration 0x20281a0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::CivicAnalysis & writeTo);
// XP2 declaration 0x20ba660
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::FlavorManager & writeTo);
// XP2 declaration 0x20f4180
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::MayhemTracker & writeTo);
// XP2 declaration 0x2171710
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::BeliefAnalysis & writeTo);
// XP2 declaration 0x211e290
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::GrandStrategic & writeTo);
// XP2 declaration 0x2191cd0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::PlotEvaluation & writeTo);
// XP2 declaration 0x2028730
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::PolicyAnalysis & writeTo);
// XP2 declaration 0x1ffd270
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::TradeKnowledge & writeTo);
// XP2 declaration 0x21bcd40
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::UnitProduction & writeTo);
// XP2 declaration 0x2094d20
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::DiplomaticState & writeTo);
// XP2 declaration 0x21a7900
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::ExplorationInfo & writeTo);
// XP2 declaration 0x2145370
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::MilitaryDefense & writeTo);
// XP2 declaration 0x1ffd0e0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::PlayerKnowledge & writeTo);
// XP2 declaration 0x21d8170
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::VictoryStrategy & writeTo);
// XP2 declaration 0x2084240
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::ActionEvalVector & writeTo);
// XP2 declaration 0x1ffce10
::Serialization::IStream & operator>>(::Serialization::IStream & stream, GameCore::AI::DistrictDefenses & writeTo);
// XP2 declaration 0x20b9280
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::EspionageManager & writeTo);
// XP2 declaration 0x2115810
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::GovernorAnalysis & writeTo);
// XP2 declaration 0x2182880
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::ReligiousManager & writeTo);
// XP2 declaration 0x2028be0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::RockBandAnalysis & writeTo);
// XP2 declaration 0x2183be0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::TechTreeAnalysis & writeTo);
// XP2 declaration 0x2d4f6f0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::DiplomaticActions & writeTo);
// XP2 declaration 0x2191af0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::SiteEvaluationJob & writeTo);
// XP2 declaration 0x1ffd040
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::BarbarianKnowledge & writeTo);
// XP2 declaration 0x1fd2e60
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::CityPlotEvaluation & writeTo);
// XP2 declaration 0x211e790
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::CitySiteEvaluation & writeTo);
// XP2 declaration 0x20289e0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::ResolutionAnalysis & writeTo);
// XP2 declaration 0x21bcb20
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::UnitEfficiencyInfo & writeTo);
// XP2 declaration 0x2094bf0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::TriggeredTransition & writeTo);
// XP2 declaration 0x2171950
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::CityReligionAnalysis & writeTo);
// XP2 declaration 0x2053e30
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::CultureAi_GreatWorks & writeTo);
// XP2 declaration 0x2083db0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::DiplomaticPreference & writeTo);
// XP2 declaration 0x2094a10
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::DiplomaticTransition & writeTo);
// XP2 declaration 0x20e3a50
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::GameModifierAnalysis & writeTo);
// XP2 declaration 0x20af6c0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::EspionageCityAnalysis & writeTo);
// XP2 declaration 0x1fd2cd0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::CityPlotReservationInfo & writeTo);
// XP2 declaration 0x2083eb0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::DiplomaticActionHandler & writeTo);
// XP2 declaration 0x211e950
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::CitySettleSiteEvaluation & writeTo);
// XP2 declaration 0x2115a50
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::GovernorPromotionAnalysis & writeTo);
// XP2 declaration 0x20284f0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::GreatWorkCollectionAnalysis & writeTo);
// XP2 declaration 0x215a3f0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::Move & writeTo);
// XP2 declaration 0x21b45d0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::Trade::CityTradeConnection & writeTo);
// XP2 declaration 0x21b46a0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::Trade::City & writeTo);
// XP2 declaration 0x21b47e0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::Trade::Player & writeTo);
// XP2 declaration 0x2d4fb40
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::Control::ControlPriority & writeTo);
// XP2 declaration 0x2009770
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::Control::UnitRequestContract & writeTo);
// XP2 declaration 0x2009830
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::Control::PurchasePlotContract & writeTo);
// XP2 declaration 0x20097b0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::Control::TechResearchContract & writeTo);
// XP2 declaration 0x20097f0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::Control::CivicResearchContract & writeTo);
// XP2 declaration 0x2009870
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::Control::DiplomaticActionContract & writeTo);
// XP2 declaration 0x20182a0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::Control::Handle & writeTo);
// XP2 declaration 0x201c8d0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::Control::Factory & writeTo);
// XP2 declaration 0x201d0a0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::Control::Manager & writeTo);
// XP2 declaration 0x2018230
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::Control::Contract & writeTo);
// XP2 declaration 0x201ce50
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::Control::Instance & writeTo);
// XP2 declaration 0x21a7a80
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::Targets & writeTo);
// XP2 declaration 0x21a77b0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::AiTarget & writeTo);
// XP2 declaration 0x20a3240
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::Economic & writeTo);
// XP2 declaration 0x20f42b0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::GlobalAi & writeTo);
// XP2 declaration 0x21348f0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::Homeland & writeTo);
// XP2 declaration 0x2145620
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::Military & writeTo);
// XP2 declaration 0x215a4a0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::MoveList & writeTo);
// XP2 declaration 0x21b75b0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::Planning::Manager & writeTo);
// XP2 declaration 0x21b74b0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::Planning::Instance & writeTo);
// XP2 declaration 0x2183e20
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::Research & writeTo);
// XP2 declaration 0x21954f0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::Tactical & writeTo);
// XP2 declaration 0x1ffccc0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::UnitInfo & writeTo);
// XP2 declaration 0x1fd3340
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::CityBuild & writeTo);
// XP2 declaration 0x2028e20
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::CultureAi & writeTo);
// XP2 declaration 0x20af840
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::Espionage & writeTo);
// XP2 declaration 0x2115c40
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::Governors & writeTo);
// XP2 declaration 0x215bf90
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::Operation::OperationDef & writeTo);
// XP2 declaration 0x215c340
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::Operation::OperationTeam & writeTo);
// XP2 declaration 0x215bdc0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::Operation::TeamDefinition & writeTo);
// XP2 declaration 0x215c1f0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::Operation::OperationTarget & writeTo);
// XP2 declaration 0x215bca0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::Operation::TeamRequirement & writeTo);
// XP2 declaration 0x215c5d0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::Operation::Operation & writeTo);
// XP2 declaration 0x2171b50
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::Religious & writeTo);
// XP2 declaration 0x205b7c0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::TradeItem & writeTo);
// XP2 declaration 0x2d03c90
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Map::StartRegion::Instance & writeTo);
// XP2 declaration 0x2a427f0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Map::FeaturePlots & writeTo);
// XP2 declaration 0x2a42770
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Map::FeatureLayout & writeTo);
// XP2 declaration 0x2a4dc50
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Map::UnitContainer & writeTo);
// XP2 declaration 0x2d00fb0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Map::Area::Instance & writeTo);
// XP2 declaration 0x2cec560
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Map::Area::Container & writeTo);
// XP2 declaration 0x2bc8800
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Map::Plot::Instance & writeTo);
// XP2 declaration 0x2a4da50
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Map::Team::Attributes & writeTo);
// XP2 declaration 0x2de3e30
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Map::River::Flood & kWriteTo);
// XP2 declaration 0x2de3f80
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Map::River::Instance & kWriteTo);
// XP2 declaration 0x2bba650
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Map::Player::Visibility::PlayerTypeCount & writeTo);
// XP2 declaration 0x2bc0fe0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Map::Player::Visibility::Manager & writeTo);
// XP2 declaration 0x2bba1e0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Map::Player::Visibility::Instance & writeTo);
// XP2 declaration 0x2d02900
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Map::Region::Chokepoint & writeTo);
// XP2 declaration 0x2d02830
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Map::Region::Instance & writeTo);
// XP2 declaration 0x2d09870
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Map::Region::Container & writeTo);
// XP2 declaration 0x2dd1b00
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Map::Feature::ExtraYield & kWriteTo);
// XP2 declaration 0x2dd1b80
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Map::Feature::FeatureYields & kWriteTo);
// XP2 declaration 0x2dd2100
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Map::Feature::NaturalWonderVolcano & kWriteTo);
// XP2 declaration 0x2dd1c00
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Map::Feature::Ice & kWriteTo);
// XP2 declaration 0x2dd1dc0
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Map::Feature::Volcano & kWriteTo);
// XP2 declaration 0x2dd1cb0
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Map::Feature::Eruption & kWriteTo);
// XP2 declaration 0x2ded8f0
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Map::Terrain::MountainRange & kWriteTo);
// XP2 declaration 0x2ded590
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Map::Terrain::CoastalLowland & kWriteTo);
// XP2 declaration 0x2ded9c0
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Map::Terrain::NamedTerritory & kWriteTo);
// XP2 declaration 0x2ded820
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Map::Terrain::Desert & kWriteTo);
// XP2 declaration 0x2a46ff0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Map::Instance & writeTo);
// XP2 declaration 0x2d02620
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Map::Landmass::Instance & writeTo);
// XP2 declaration 0x2ceeb60
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Map::Landmass::Container & writeTo);
// XP2 declaration 0x2d017b0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Map::Continent::Instance & writeTo);
// XP2 declaration 0x2d03fa0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Map::Territory::Instance & writeTo);
// XP2 declaration 0x284c6e0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::City::BuildQueue & writeTo);
// XP2 declaration 0x2862820
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::City::BuildingName & writeTo);
// XP2 declaration 0x28626d0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::City::GreatWorkSlot & writeTo);
// XP2 declaration 0x28c2870
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::City::ReligionInCity & writeTo);
// XP2 declaration 0x284c160
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::City::FeatureOverride & kWriteTo);
// XP2 declaration 0x28bdfd0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::City::FreePowerSource & writeTo);
// XP2 declaration 0x287f840
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::City::TourismModifier & kWriteTo);
// XP2 declaration 0x2872340
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::City::CulturalIdentity & writeTo);
// XP2 declaration 0x2890e00
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::City::TerrainModifiers & kWriteTo);
// XP2 declaration 0x2890d60
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::City::HappinessModifiers & kWriteTo);
// XP2 declaration 0x28be170
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::City::RequiredPowerSource & writeTo);
// XP2 declaration 0x2890c50
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::City::YieldPerTerrainType & kWriteTo);
// XP2 declaration 0x28be220
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::City::GeneratedPowerSource & writeTo);
// XP2 declaration 0x28be0c0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::City::TemporaryPowerSource & writeTo);
// XP2 declaration 0x28909f0
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::City::DynamicAdjacencyBonus & kWriteTo);
// XP2 declaration 0x287f950
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::City::GreatWorkYieldModifier & kWriteTo);
// XP2 declaration 0x2872170
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::City::PlayerIdentityPresence & writeTo);
// XP2 declaration 0x2890e80
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::City::ImprovementValidTerrain & kWriteTo);
// XP2 declaration 0x2862790
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::City::YieldChangeFromFeatures & writeTo);
// XP2 declaration 0x284c1e0
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::City::DistrictBuildingProductionModifier & kWriteTo);
// XP2 declaration 0x2890ef0
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::City::TerrainClassYieldImprovementModifiers & kWriteTo);
// XP2 declaration 0x2887460
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::City::Gold & writeTo);
// XP2 declaration 0x28be390
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::City::Power & writeTo);
// XP2 declaration 0x28c73f0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::City::Trade & writeTo);
// XP2 declaration 0x2871a10
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::City::Combat & writeTo);
// XP2 declaration 0x2889bf0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::City::Growth & writeTo);
// XP2 declaration 0x287fad0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::City::Culture & writeTo);
// XP2 declaration 0x286e890
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::City::Citizens & writeTo);
// XP2 declaration 0x28913c0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::City::Instance & writeTo);
// XP2 declaration 0x28c29b0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::City::Religion & writeTo);
// XP2 declaration 0x2862c70
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::City::Buildings & writeTo);
// XP2 declaration 0x2884a90
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::City::Districts & writeTo);
// XP2 declaration 0x28c6270
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::City::Resources & writeTo);
// XP2 declaration 0x295eb40
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::Archaeology & writeTo);
// XP2 declaration 0x29ce020
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::GreatPeople & kWriteTo);
// XP2 declaration 0x29ff830
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::NameManager & writeTo);
// XP2 declaration 0x2a0dea0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::RandomEvents & writeTo);
// XP2 declaration 0x2a15630
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::ReligionData & writeTo);
// XP2 declaration 0x2654aa0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::HeroesManager & writeTo);
// XP2 declaration 0x2a049f0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::NationalParks & writeTo);
// XP2 declaration 0x2dcbc10
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::SecretSociety & writeTo);
// XP2 declaration 0x2a31870
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::VictoryManager & writeTo);
// XP2 declaration 0x2a0dc70
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::HistoricalEvent & kWriteTo);
// XP2 declaration 0x2980730
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::GrievanceLogItem & writeTo);
// XP2 declaration 0x29808e0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::DiplomaticRelations & writeTo);
// XP2 declaration 0x295ea70
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::ArchaeologicalRecord & writeTo);
// XP2 declaration 0x2dcbcc0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::SecretSocietyManager & writeTo);
// XP2 declaration 0x2993ea0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::Eras & writeTo);
// XP2 declaration 0x2a1b570
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::Stats & writeTo);
// XP2 declaration 0x2a2c200
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::Techs & writeTo);
// XP2 declaration 0x29b5da0
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Gossip::AgendaData & kWriteTo);
// XP2 declaration 0x29b65e0
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Gossip::PolicyData & kWriteTo);
// XP2 declaration 0x29b5e80
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Gossip::AnarchyData & kWriteTo);
// XP2 declaration 0x29b6650
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Gossip::ProjectData & kWriteTo);
// XP2 declaration 0x29b5f00
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Gossip::ArtifactData & kWriteTo);
// XP2 declaration 0x29b68a0
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Gossip::StrategyData & kWriteTo);
// XP2 declaration 0x29b60d0
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Gossip::CityStateData & kWriteTo);
// XP2 declaration 0x29b63f0
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Gossip::PlayerEraData & kWriteTo);
// XP2 declaration 0x29b6970
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Gossip::WMDStrikeData & kWriteTo);
// XP2 declaration 0x29b61c0
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Gossip::GovernmentData & kWriteTo);
// XP2 declaration 0x29b6520
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Gossip::PlayerTechData & kWriteTo);
// XP2 declaration 0x29b1070
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Gossip::TurnVisibility & kWriteTo);
// XP2 declaration 0x29b6150
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Gossip::ConquerCityData & kWriteTo);
// XP2 declaration 0x29b6240
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Gossip::GreatPersonData & kWriteTo);
// XP2 declaration 0x29b62c0
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Gossip::OtherPlayerData & kWriteTo);
// XP2 declaration 0x29b6380
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Gossip::PlayerCivicData & kWriteTo);
// XP2 declaration 0x29b66c0
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Gossip::RandomEventData & kWriteTo);
// XP2 declaration 0x29b6750
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Gossip::RockConcertData & kWriteTo);
// XP2 declaration 0x29b5fd0
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Gossip::CityBuildingData & kWriteTo);
// XP2 declaration 0x29b6050
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Gossip::CityDistrictData & kWriteTo);
// XP2 declaration 0x29b6320
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Gossip::PlayerBeliefData & kWriteTo);
// XP2 declaration 0x29b6460
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Gossip::PlayerFeatureData & kWriteTo);
// XP2 declaration 0x29b6c20
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Gossip::UnitPromotionData & kWriteTo);
// XP2 declaration 0x29b64c0
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Gossip::PlayerReligionData & kWriteTo);
// XP2 declaration 0x29b6a40
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Gossip::UnitImprovementData & kWriteTo);
// XP2 declaration 0x29b6af0
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Gossip::UnitImprovementBuildingData & kWriteTo);
// XP2 declaration 0x29b11c0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::Gossip::Manager & writeTo);
// XP2 declaration 0x29b6800
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Gossip::SpyData & kWriteTo);
// XP2 declaration 0x29b6910
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Gossip::WMDData & kWriteTo);
// XP2 declaration 0x29b5f60
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Gossip::CityData & kWriteTo);
// XP2 declaration 0x29b6580
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Gossip::PlotData & kWriteTo);
// XP2 declaration 0x29b69d0
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Gossip::UnitData & kWriteTo);
// XP2 declaration 0x2966fb0
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Climate::ResourceConsumed & kWriteTo);
// XP2 declaration 0x2967100
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Climate::CarbonSequestered & kWriteTo);
// XP2 declaration 0x2966ba0
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Climate::Storm & kWriteTo);
// XP2 declaration 0x2966d70
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Climate::OneOff & kWriteTo);
// XP2 declaration 0x2966e70
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::Climate::Drought & kWriteTo);
// XP2 declaration 0x2967380
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::Climate::Manager & writeTo);
// XP2 declaration 0x2977090
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::Culture & writeTo);
// XP2 declaration 0x29a80d0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::Fallout::NuclearReactors & writeTo);
// XP2 declaration 0x29a8190
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::Fallout::Manager & writeTo);
// XP2 declaration 0x29a8030
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::Fallout::Instance & writeTo);
// XP2 declaration 0x29df7b0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::History::Moment & writeTo);
// XP2 declaration 0x29d9e90
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::History::Manager & writeTo);
// XP2 declaration 0x2646210
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::Economic::PlayerIndustry & writeTo);
// XP2 declaration 0x26462e0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::Economic::PlayerCorporation & writeTo);
// XP2 declaration 0x2646180
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::Economic::ResourceMonopolySummary & writeTo);
// XP2 declaration 0x2646400
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::Economic::Manager & writeTo);
// XP2 declaration 0x2d7aaa0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::Instance & writeTo);
// XP2 declaration 0x2a04950
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::ParkData & writeTo);
// XP2 declaration 0x2a15820
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::Religion & writeTo);
// XP2 declaration 0x2a2c120
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::TechNode & writeTo);
// XP2 declaration 0x2976e60
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::CivicNode & writeTo);
// XP2 declaration 0x2976f40
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::GreatWork & writeTo);
// XP2 declaration 0x2c17e70
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Unit::Experience & writeTo);
// XP2 declaration 0x2da6780
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Unit::Operations::OperationQueue & writeTo);
// XP2 declaration 0x2c11ea0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Unit::Archaeology & writeTo);
// XP2 declaration 0x2c19500
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Unit::GreatPerson & kWriteTo);
// XP2 declaration 0x2c15af0
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Unit::EspionageBonus & kWriteTo);
// XP2 declaration 0x2c24e70
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Unit::SightModifiers & writeTo);
// XP2 declaration 0x2c24590
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Unit::CombatModifiers & writeTo);
// XP2 declaration 0x2c24230
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Unit::HealthModifiers & writeTo);
// XP2 declaration 0x2c24c80
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Unit::MovementModifiers & writeTo);
// XP2 declaration 0x2c24ee0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Unit::AttackRangeModifiers & writeTo);
// XP2 declaration 0x2c15b80
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Unit::EspionageTimeReduction & kWriteTo);
// XP2 declaration 0x2c24300
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Unit::HealthReligionModifiers & writeTo);
// XP2 declaration 0x2c43df0
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Unit::InitiationYieldPopulation & kWriteTo);
// XP2 declaration 0x2c1bb60
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Unit::Hero & kWriteTo);
// XP2 declaration 0x2c45910
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Unit::Sight::PlotEntry & writeTo);
// XP2 declaration 0x2c48550
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Unit::Trade & kWriteTo);
// XP2 declaration 0x2c231f0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Unit::Instance & writeTo);
// XP2 declaration 0x2c43bd0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Unit::Religion & writeTo);
// XP2 declaration 0x2c44c50
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Unit::RockBand & kWriteTo);
// XP2 declaration 0x2c15cc0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Unit::Espionage & writeTo);
// XP2 declaration 0x2bf8210
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Trade::Graph & writeTo);
// XP2 declaration 0x2c114b0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Trade::Route & writeTo);
// XP2 declaration 0x2bf7f70
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Trade::Vertex & writeTo);
// XP2 declaration 0x2c05100
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Trade::Manager & writeTo);
// XP2 declaration 0x2b04da0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::Formations & writeTo);
// XP2 declaration 0x2b5d080
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::BeliefYield & writeTo);
// XP2 declaration 0x2aefe90
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::CapturedSpy & writeTo);
// XP2 declaration 0x2c9acc0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::ComponentID & writeTo);
// XP2 declaration 0x2a9c140
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Player::MessageData & kWriteTo);
// XP2 declaration 0x2b54f20
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::NameManager & writeTo);
// XP2 declaration 0x2a6e270
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::PolicyFavor & writeTo);
// XP2 declaration 0x2a9be90
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Player::PromiseData & kWriteTo);
// XP2 declaration 0x2b6bcd0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::CityResource & writeTo);
// XP2 declaration 0x2b1cdc0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::Improvements & writeTo);
// XP2 declaration 0x2a6df20
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::TouristCount & writeTo);
// XP2 declaration 0x2ba1a30
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::BasePromotion & writeTo);
// XP2 declaration 0x2a6e2f0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::BuildingFavor & writeTo);
// XP2 declaration 0x2a6e0d0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::FeatureUnlock & writeTo);
// XP2 declaration 0x269b5a0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::HeroClaimData & writeTo);
// XP2 declaration 0x2a9bf50
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Player::IncursionData & kWriteTo);
// XP2 declaration 0x2a9bff0
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Player::CasusBelliData & kWriteTo);
// XP2 declaration 0x2a6dd60
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::GovernmentSlot & writeTo);
// XP2 declaration 0x2c9aed0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::NotificationID & writeTo);
// XP2 declaration 0x2ba09c0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::TreeManagement & writeTo);
// XP2 declaration 0x2af01a0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::CityWithSources & writeTo);
// XP2 declaration 0x2a6df90
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::TourismLocation & writeTo);
// XP2 declaration 0x2a9bd70
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Player::CityWarWeariness & kWriteTo);
// XP2 declaration 0x2a6b5b0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::CulturalIdentity & writeTo);
// XP2 declaration 0x2a6e150
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::TourismIntoFavor & writeTo);
// XP2 declaration 0x2b10e80
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Player::GreatPeoplePoints & kWriteTo);
// XP2 declaration 0x2ba19a0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::ProposedPromotion & writeTo);
// XP2 declaration 0x2a6e030
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::CultureBombTrigger & writeTo);
// XP2 declaration 0x2adfdb0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::DistrictCreateUnit & writeTo);
// XP2 declaration 0x2adfed0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::DistrictUnlockTech & writeTo);
// XP2 declaration 0x2b4edb0
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Player::AdditionalPillaging & kWriteTo);
// XP2 declaration 0x2b4ed10
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Player::ChopFeatureBehavior & kWriteTo);
// XP2 declaration 0x2ada4a0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::DiplomacyBlackboard & writeTo);
// XP2 declaration 0x2adfd00
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::DistrictCreateYield & writeTo);
// XP2 declaration 0x2adff50
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::DistrictUnlockCivic & writeTo);
// XP2 declaration 0x2af03f0
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Player::CounterSpyYieldAward & kWriteTo);
// XP2 declaration 0x2af02a0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::MissionHistoryRecord & writeTo);
// XP2 declaration 0x2b10c40
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Player::GreatPersonEarnedBoost & kWriteTo);
// XP2 declaration 0x2a65430
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::ResolutionEffectRefund & writeTo);
// XP2 declaration 0x2a9bcf0
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Player::DiploVisibilityAddition & kWriteTo);
// XP2 declaration 0x2a9c210
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Player::DiplomaticYieldModifier & kWriteTo);
// XP2 declaration 0x269b500
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::HeroDiscoveryWeightData & writeTo);
// XP2 declaration 0x2a9c390
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Player::DiplomaticCombatModifier & kWriteTo);
// XP2 declaration 0x2ba1920
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::RandomPromotionSelection & writeTo);
// XP2 declaration 0x2a9c440
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Player::DiploActionPrereqOverride & kWriteTo);
// XP2 declaration 0x2ada870
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::DiplomaticModifierTracker & writeTo);
// XP2 declaration 0x2a6dde0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::GovernmentSlotReplacement & writeTo);
// XP2 declaration 0x2a9bde0
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Player::OldPromiseData_Do_Not_Use & kWriteTo);
// XP2 declaration 0x2af0480
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Player::TargetCitySpyYieldPercent & kWriteTo);
// XP2 declaration 0x2a9c2e0
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Player::DiplomaticMovementModifier & kWriteTo);
// XP2 declaration 0x2a6dea0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::GovernmentTypeSlotModifier & writeTo);
// XP2 declaration 0x2b5d150
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::ReligionBuildingYieldModifier & writeTo);
// XP2 declaration 0x2a6e1e0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::GreatWorkObjectTourismModifier & writeTo);
// XP2 declaration 0x2a9c4e0
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Player::BannedDiploActionsSpecificCivilizations & kWriteTo);
// XP2 declaration 0x2adfe40
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::DistrictAndBuildingsCreateUnitWithAbilityByClass & writeTo);
// XP2 declaration 0x2aee450
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::Eras & writeTo);
// XP2 declaration 0x2bc6000
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::WMDs & writeTo);
// XP2 declaration 0x2b10b90
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::YieldChangePerEarnedGreatPersonClassOnResourceType & writeTo);
// XP2 declaration 0x2b7cb00
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::Stats & writeTo);
// XP2 declaration 0x2b8a090
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::Techs & writeTo);
// XP2 declaration 0x2b92f00
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::Trade & writeTo);
// XP2 declaration 0x2ba1e60
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::Units & writeTo);
// XP2 declaration 0x2a57ac0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::Cities & writeTo);
// XP2 declaration 0x2c9ad70
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::CityID & writeTo);
// XP2 declaration 0x269b3a0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::Heroes & writeTo);
// XP2 declaration 0x2b5cbe0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::Quests & writeTo);
// XP2 declaration 0x2c9ae20
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::UnitID & writeTo);
// XP2 declaration 0x2a56330
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::Bonuses & writeTo);
// XP2 declaration 0x2a6e880
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::Culture & writeTo);
// XP2 declaration 0x2b510f0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::Manager & writeTo);
// XP2 declaration 0x2a65600
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::Congress & writeTo);
// XP2 declaration 0x2b4f490
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::Instance & writeTo);
// XP2 declaration 0x2b5d3d0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::Religion & writeTo);
// XP2 declaration 0x2b99350
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::Treasury & writeTo);
// XP2 declaration 0x2a9c9b0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::Diplomacy & writeTo);
// XP2 declaration 0x2ae00e0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::Districts & writeTo);
// XP2 declaration 0x2af0580
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::Espionage & writeTo);
// XP2 declaration 0x2b06180
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::Goody_Hut & writeTo);
// XP2 declaration 0x2b092e0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::Governors & writeTo);
// XP2 declaration 0x2b1eff0
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Player::Influence & kWriteTo);
// XP2 declaration 0x2af0010
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::OffMapSpy & writeTo);
// XP2 declaration 0x2b6b310
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::Resources & writeTo);
// XP2 declaration 0x26a6d20
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Quests::Manager & writeTo);
// XP2 declaration 0x2c9a9c0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Quests::QuestData & kWriteTo);
// XP2 declaration 0x2d48a90
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Random & writeTo);
// XP2 declaration 0x2d3ac30
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Shared::GameSummaryRepository & writeTo);
// XP2 declaration 0x28ec790
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Context::Achievements & writeTo);
// XP2 declaration 0x2c49aa0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Congress::Discussion & writeTo);
// XP2 declaration 0x2c55b00
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Congress::Resolution & writeTo);
// XP2 declaration 0x2c564f0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Congress::ResolutionTarget & writeTo);
// XP2 declaration 0x2c49780
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Congress::Manager & writeTo);
// XP2 declaration 0x291cd20
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::District::AppealYieldChange & writeTo);
// XP2 declaration 0x291cc70
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::District::AdjacencyBonusMirror & writeTo);
// XP2 declaration 0x291cf60
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::District::Instance & writeTo);
// XP2 declaration 0x2d4edd0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::EraTypes & writeTo);
// XP2 declaration 0x2a36af0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Governor::GrievenceScoreModifier & writeTo);
// XP2 declaration 0x2a36660
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Governor::Instance & writeTo);
// XP2 declaration 0x2c11df0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Tutorial::Instance & writeTo);
// XP2 declaration 0x2d4f680
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::WMDTypes & writeTo);
// XP2 declaration 0x2d503a0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::WarTypes & writeTo);
// XP2 declaration 0x282d2d0
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Barbarian::CampLocation & kWriteTo);
// XP2 declaration 0x2636d00
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Barbarian::ClansManager & writeTo);
// XP2 declaration 0x2636dd0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Barbarian::UniqueUnitClaimData & writeTo);
// XP2 declaration 0x282d410
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Barbarian::Manager & writeTo);
// XP2 declaration 0x2824e50
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Barbarian::Instance & writeTo);
// XP2 declaration 0x2c67d00
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Diplomacy::Deal::Instance & kWriteTo);
// XP2 declaration 0x292a270
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Emergency::EmergencySignal & writeTo);
// XP2 declaration 0x292a320
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Emergency::Manager & writeTo);
// XP2 declaration 0x2929fe0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Emergency::Instance & writeTo);
// XP2 declaration 0x293b560
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Formation::Instance & writeTo);
// XP2 declaration 0x2c9af50
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::PlotCoord & writeTo);
// XP2 declaration 0x2d306c0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Reporting::Notification::PlayerNotifications & writeTo);
// XP2 declaration 0x2d4ef20
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::TechTypes & writeTo);
// XP2 declaration 0x2d4ec80
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::UnitTypes & writeTo);
// XP2 declaration 0x23f61d0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameEffects::ModifierObjectReference & object);
// XP2 declaration 0x23f81d0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameEffects::ModifierDefinitionReference & definition);
// XP2 declaration 0x23f0a40
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, std::shared_ptr<GameEffects::Objects::TradeRoute> & writeTo);
// XP2 declaration 0x23ed290
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, std::shared_ptr<GameEffects::Objects::Improvement> & writeTo);
// XP2 declaration 0x2372a70
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, std::shared_ptr<GameEffects::Objects::ArtifactExtraction> & writeTo);
// XP2 declaration 0x23ef010
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, std::shared_ptr<GameEffects::Objects::PotentialTradeRoute> & writeTo);
// XP2 declaration 0x23eb9e0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, std::shared_ptr<GameEffects::Objects::Game> & writeTo);
// XP2 declaration 0x23efe40
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, std::shared_ptr<GameEffects::Objects::Team> & writeTo);
// XP2 declaration 0x23f1620
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, std::shared_ptr<GameEffects::Objects::Unit> & writeTo);
// XP2 declaration 0x23e8c70
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, std::shared_ptr<GameEffects::Objects::Belief> & writeTo);
// XP2 declaration 0x23edbf0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, std::shared_ptr<GameEffects::Objects::Player> & writeTo);
// XP2 declaration 0x23e8520
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, std::shared_ptr<GameEffects::Objects::Alliance> & writeTo);
// XP2 declaration 0x23e9da0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, std::shared_ptr<GameEffects::Objects::Congress> & writeTo);
// XP2 declaration 0x23eaa30
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, std::shared_ptr<GameEffects::Objects::District> & writeTo);
// XP2 declaration 0x23eb510
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, std::shared_ptr<GameEffects::Objects::Emergency> & writeTo);
// XP2 declaration 0x2373a60
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, std::shared_ptr<GameEffects::Objects::UnitDeath> & writeTo);
// XP2 declaration 0x2d51c40
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, std::string & writeTo);
// XP2 declaration 0x23f8480
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameEffects::ModifierObjectReferenceList & writeTo);

} // namespace Serialization

namespace Serialization {

// Linux XP2 template Serialization.WriteIndexHashArray
template<class T, class Collection>
bool WriteIndexHashArray(OStream& out, const T* values, const Collection& definitions) {
    const uint count = definitions.GetCount();
    out << count;
    for (uint i = 0; i < count; ++i) {
        out << static_cast<uint>(definitions.At(i)->GetTypeHash());
        out << values[i];
    }
    return true;
}

// Linux XP2 template Serialization.ReadIndexHashArray
template<class T, class Collection>
bool ReadIndexHashArray(IStream& in, T* values, const Collection& definitions) {
    uint count;
    in >> count;
    for (uint i = 0; i < count; ++i) {
        uint hash;
        in >> hash;
        const auto index = HashToIndex(hash, definitions);
        if (index >= 0) {
            in >> values[index];
        } else {
            T discarded;
            in >> discarded;
        }
    }
    return true;
}

// Linux XP2 template Serialization.ReadIndexHashArrayVersioned
template<class T, class Default, class Collection>
bool ReadIndexHashArrayVersioned(IStream& in, T* values, const Collection& definitions,
                                 int version, int&& required, Default&& fallback) {
    if (version < required) {
        for (const auto& row : definitions) values[row->GetCollectionIndex()] = fallback;
        return true;
    }
    return ReadIndexHashArray(in, values, definitions);
}

// Linux XP2 template Serialization.ReadArrayVersioned
template<class T, class Default>
int ReadArrayVersioned(IStream& in, T* values, std::size_t capacity,
                       int version, int&& required, Default fallback) {
    uint count;
    if (version < required) {
        for (uint i = 0; i < capacity; ++i) values[i] = fallback;
        count = static_cast<uint>(capacity);
    } else {
        in >> count;
        for (uint i = 0; i < count; ++i) {
            if (i >= capacity) {
                T discarded;
                in >> discarded;
            } else {
                in >> values[i];
            }
        }
    }
    return static_cast<int>(count);
}

} // namespace Serialization
