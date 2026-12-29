#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore {

using LocalizationString = ::String::Basic;

} // namespace GameCore

#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"

class AutoVariableString;
class GameAttribute;
namespace GameCore::AI { class ActionEvalVector; }
namespace GameCore::AI { struct AiTarget; }
namespace GameCore::AI { class ArmyKnowledge; }
namespace GameCore::AI { class BarbarianKnowledge; }
namespace GameCore::AI::BehaviorTree { class Blackboard; }
namespace GameCore::AI::BehaviorTree { struct DecisionState; }
namespace GameCore::AI::BehaviorTree { struct NodeDefinition; }
namespace GameCore::AI { class BeliefAnalysis; }
namespace GameCore::AI { class BoostManager; }
namespace GameCore::AI { class CityKnowledge; }
namespace GameCore::AI { class CityPlanner; }
namespace GameCore::AI { struct CityPlotReservationInfo; }
namespace GameCore::AI { struct CityReligionAnalysis; }
namespace GameCore::AI { struct CitySettleSiteEvaluation; }
namespace GameCore::AI { struct CitySiteEvaluation; }
namespace GameCore::AI { class CivKnowledge; }
namespace GameCore::AI { class CivicAnalysis; }
namespace GameCore::AI::Control { class Factory; }
namespace GameCore::AI::Control { class Handle; }
namespace GameCore::AI { class CultureAi_GreatWorks; }
namespace GameCore::AI { class DiplomaticActionHandler; }
namespace GameCore::AI { class DiplomaticState; }
namespace GameCore::AI { class EspionageCityAnalysis; }
namespace GameCore::AI { class EspionageManager; }
namespace GameCore::AI { struct GameModifierAnalysis; }
namespace GameCore::AI { class GovernorAnalysis; }
namespace GameCore::AI { class GovernorPromotionAnalysis; }
namespace GameCore::AI { class GreatWorkCollectionAnalysis; }
namespace GameCore::AI { class MayhemTracker; }
namespace GameCore::AI { class MoveList; }
namespace GameCore::AI::Operation { class Operation; }
namespace GameCore::AI::Operation { struct OperationDef; }
namespace GameCore::AI::Operation { struct OperationTarget; }
namespace GameCore::AI::Operation { class OperationTeam; }
namespace GameCore::AI::Planning { class Instance; }
namespace GameCore::AI { struct PlotEvaluation; }
namespace GameCore::AI { class PolicyAnalysis; }
namespace GameCore::AI { class ReligiousManager; }
namespace GameCore::AI { class ResolutionAnalysis; }
namespace GameCore::AI { class RockBandAnalysis; }
namespace GameCore::AI { class SiteEvaluationJob; }
namespace GameCore::AI { class StateVector; }
namespace GameCore::AI { class TargetList; }
namespace GameCore::AI { class TechTreeAnalysis; }
namespace GameCore::AI::Trade { class City; }
namespace GameCore::AI::Trade { class Player; }
namespace GameCore::AI { struct TradeItem; }
namespace GameCore::AI { class VictoryStrategy; }
namespace GameCore::AI { class WarKnowledge; }
namespace GameCore::Barbarian { class CampLocation; }
namespace GameCore::Barbarian { struct CampLocationEvaluation; }
namespace GameCore::Barbarian { class ClansManager; }
namespace GameCore::City { class BuildQueue; }
namespace GameCore::City { struct BuildingYieldModifier; }
namespace GameCore::City { class Buildings; }
namespace GameCore::City { class Citizens; }
namespace GameCore::City { class Combat; }
namespace GameCore::City::Commands { struct Request; }
namespace GameCore::City { class CulturalIdentity; }
namespace GameCore::City { class Culture; }
namespace GameCore::City { class Districts; }
namespace GameCore::City { struct DynamicAdjacencyBonus; }
namespace GameCore::City { struct FeatureAppealModifier; }
namespace GameCore::City { struct FeatureOverride; }
namespace GameCore::City { struct FreePowerSource; }
namespace GameCore::City { struct GeneratedPowerSource; }
namespace GameCore::City { class Gold; }
namespace GameCore::City { class Growth; }
namespace GameCore::City { struct HappinessModifiers; }
namespace GameCore::City { struct ImprovementValidTerrain; }
namespace GameCore::City::Operations { struct Operation; }
namespace GameCore::City::Operations { struct Request; }
namespace GameCore::City { struct PlayerIdentityPresence; }
namespace GameCore::City { class Power; }
namespace GameCore::City { class Religion; }
namespace GameCore::City { struct RequiredPowerSource; }
namespace GameCore::City { class Resources; }
namespace GameCore::City { struct TemporaryPowerSource; }
namespace GameCore::City { struct TerrainClassYieldImprovementModifiers; }
namespace GameCore::City { struct TerrainModifiers; }
namespace GameCore::City { class Trade; }
namespace GameCore::City { struct YieldChangeFromFeatures; }
namespace GameCore::City { struct YieldPerTerrainType; }
namespace GameCore::Congress { class Discussion; }
namespace GameCore::Congress { class Resolution; }
namespace GameCore::District { class AdjacencyBonusMirror; }
namespace GameCore::District { class AppealYieldChange; }
namespace GameCore::FreeCities { class Instance; }
namespace GameCore::Game { class ArchaeologicalRecord; }
namespace GameCore::Game { class CivicNode; }
namespace GameCore::Game::Climate { class CarbonSequestered; }
namespace GameCore::Game::Climate { class Drought; }
namespace GameCore::Game::Climate { class OneOff; }
namespace GameCore::Game::Climate { class ResourceConsumed; }
namespace GameCore::Game::Climate { class Storm; }
namespace GameCore::Game::Economic { struct PlayerCorporation; }
namespace GameCore::Game::Economic { struct PlayerIndustry; }
namespace GameCore::Game::Economic { struct ResourceMonopolySummary; }
namespace GameCore::Game::Fallout { class Instance; }
namespace GameCore::Game::Fallout { class Manager; }
namespace GameCore::Game::Gossip { struct Occurrence; }
namespace GameCore::Game::Gossip { class TurnVisibility; }
namespace GameCore::Game { class GreatWork; }
namespace GameCore::Game { struct GrievanceLogItem; }
namespace GameCore::Game::History { class Moment; }
namespace GameCore::Game { class ParkData; }
namespace GameCore::Game { class ReligionData; }
namespace GameCore::Game { class SecretSociety; }
namespace GameCore::Game { class TechNode; }
namespace GameCore::Governor { class Instance; }
namespace GameCore::Map::Feature { class FeatureYields; }
namespace GameCore::Map::Feature { struct Ice; }
namespace GameCore::Map::Feature { class NaturalWonderVolcano; }
namespace GameCore::Map::Feature { class Volcano; }
namespace GameCore::Map::Player::Visibility { class Manager; }
namespace GameCore::Map::Player::Visibility { struct PlayerTypeCount; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Map::River { class Instance; }
namespace GameCore::Map::Terrain { class CoastalLowland; }
namespace GameCore::Map::Terrain { class Desert; }
namespace GameCore::Map::Terrain { class MountainRange; }
namespace GameCore::Map::Terrain { class NamedTerritory; }
namespace GameCore::Map { class UnitContainer; }
namespace GameCore::ObjectPairing { class Manager; }
namespace GameCore::Operations { struct Node; }
namespace GameCore::Operations { struct Operation; }
namespace GameCore::Pathfinder { class ResultNode; }
namespace GameCore::Pathfinder { class ResultNodeArray; }
namespace GameCore::Player { struct AdditionalPillaging; }
namespace GameCore::Player { struct BannedDiploActionsSpecificCivilizations; }
namespace GameCore::Player { class BasePromotion; }
namespace GameCore::Player { struct BeliefYield; }
namespace GameCore::Player { class BuildingFavor; }
namespace GameCore::Player { struct CapturedSpy; }
namespace GameCore::Player { struct CasusBelliData; }
namespace GameCore::Player { struct ChopFeatureBehavior; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class CityResource; }
namespace GameCore::Player { struct CityWarWeariness; }
namespace GameCore::Player { struct CityWithSources; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::Player { class Congress; }
namespace GameCore::Player { struct CounterSpyYieldAward; }
namespace GameCore::Player { class CultureBombTrigger; }
namespace GameCore::Player { struct DiploActionPrereqOverride; }
namespace GameCore::Player { struct DiploVisibilityAddition; }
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
namespace GameCore::Player { struct FeatureUnlock; }
namespace GameCore::Player { class GovernmentSlot; }
namespace GameCore::Player { class GovernmentSlotReplacement; }
namespace GameCore::Player { class GovernmentTypeSlotModifier; }
namespace GameCore::Player { class Governors; }
namespace GameCore::Player { struct GreatPersonEarnedBoost; }
namespace GameCore::Player { class GreatWorkObjectTourismModifier; }
namespace GameCore::Player { class HeroClaimData; }
namespace GameCore::Player { class HeroDiscoveryWeightData; }
namespace GameCore::Player { struct IncursionData; }
namespace GameCore::Player { struct MessageData; }
namespace GameCore::Player { struct MissionHistoryRecord; }
namespace GameCore::Player { struct OffMapSpy; }
namespace GameCore::Player { struct OldPromiseData_Do_Not_Use; }
namespace GameCore::Player::Operations { struct Request; }
namespace GameCore::Player { class PolicyFavor; }
namespace GameCore::Player { struct PromiseData; }
namespace GameCore::Player { class ProposedPromotion; }
namespace GameCore::Player { class RandomPromotionSelection; }
namespace GameCore::Player { struct ReligionBuildingYieldModifier; }
namespace GameCore::Player { struct ResolutionEffectRefund; }
namespace GameCore::Player { struct TargetCitySpyYieldPercent; }
namespace GameCore::Player { class TourismIntoFavor; }
namespace GameCore::Player { class TourismLocation; }
namespace GameCore::Player { class TouristCount; }
namespace GameCore::Player { class TreeManagement; }
namespace GameCore::Player { struct YieldChangePerEarnedGreatPersonClassOnResourceType; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Quests { class QuestData; }
namespace GameCore { class Random; }
namespace GameCore::Trade { class Route; }
namespace GameCore::Trade { struct Vertex; }
namespace GameCore::Unit { class Archaeology; }
namespace GameCore::Unit { class AttackRangeModifiers; }
namespace GameCore::Unit { class CombatModifiers; }
namespace GameCore::Unit::Commands { struct Request; }
namespace GameCore::Unit { class Espionage; }
namespace GameCore::Unit { class Experience; }
namespace GameCore::Unit { class GreatPerson; }
namespace GameCore::Unit { class HealthModifiers; }
namespace GameCore::Unit { class HealthReligionModifiers; }
namespace GameCore::Unit { class Hero; }
namespace GameCore::Unit { class MovementModifiers; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { class OperationQueue; }
namespace GameCore::Unit::Operations { struct Request; }
namespace GameCore::Unit { class Religion; }
namespace GameCore::Unit { class RockBand; }
namespace GameCore::Unit::Sight { class PlotEntry; }
namespace GameCore::Unit { class SightModifiers; }
namespace GameCore::Unit { class Trade; }
namespace GameEffects { class IModifierObject; }
struct HksObject;
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }
class TrackedValue;
struct lua_State;

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"
#include "Reconstruction/inc/DWORD.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Reconstruction/inc/HANDLE.hpp"
#include "Reconstruction/inc/LPVOID.hpp"
#include "CivTech/Libs/Types/Types_GUID.h"

// XP2 declaration 0x2dcb9a0
BOOL DllMain(HANDLE hModule, DWORD ul_reason_for_call, LPVOID);

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Censorship {

// XP2 declaration 0x2d32200
bool IsCivilizationAllowed(GameCore::Definition::CivilizationReference hCiv);
// XP2 declaration 0x2d32210
bool IsTargetedGUID(const ::Types::GUID & kGUID);

} // namespace GameCore::Censorship
