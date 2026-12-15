#pragma once

#include "FixedPointT.hpp"
#include "GameCore/GameCoreTypes.hpp"
#include "GameCore/Map/Plot/Reflection/CityAttributes1.hpp"
#include "GameCore/Map/Plot/Reflection/Plot.hpp"
#include "GameCore/PlotCoord.hpp"
#include "String/Basic.hpp"
#include "fastdelegate/FastDelegate.hpp"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <tuple>
#include <unordered_map>
#include <vector>

template<class T, unsigned BlockSize, unsigned SlotBits> struct RecycledIDContainer;

namespace eastl {
class allocator;
template<class, class> class vector;
template<class, class> class list;
template<class, std::size_t, bool, class> class fixed_vector;
template<class, class, class, class> class map;
template<class, class, class, class, class, bool> class hash_map;
template<class> struct less;
template<class> struct hash;
template<class> struct equal_to;
}

namespace Types {
struct guid_t;
template<class T, class LINEAR_ALLOCATOR> class Vector;
namespace LinearAlloc {
template<unsigned int, unsigned int> struct Default;
template<class, unsigned int, unsigned int, unsigned int> struct DefaultInline;
}
}
namespace Localization { class String; }

namespace Data {
using VariantKey = std::uint32_t;
struct TypedVariant;
class TypedVariantManager;
class TypedVariantKeyedContainer;
class TypedVariantMap;
class TypedVariantVectorMap;
}

namespace xp2 {

[[noreturn]] void unimplemented(std::uintptr_t rva) noexcept;

} // namespace xp2

namespace GameCore::City { struct BuildQueueNode; }
namespace GameCore::Game { struct GrievanceLogItem; }
namespace GameCore::Game::Climate { struct AtmosphereModel; struct ClimateDataModel; struct DroughtModel; struct OneOff; struct ResourceConsumed; struct ResourceModel; struct SeaLevelModel; struct StormModel; }
namespace GameCore::Game::Fallout {
struct NuclearReactors;
using ReactorList = eastl::vector<NuclearReactors, eastl::allocator>;
}
namespace GameCore::Game::Gossip {
class Occurrence;
class TurnVisibility;
using OccurrenceRef = std::shared_ptr<Occurrence>;
using OccurrenceList = eastl::list<OccurrenceRef, eastl::allocator>;
}
namespace GameCore::Map::Plot { struct CityAttributes; }
namespace GameCore::Unit::Movement {
struct PlotEntry;
using PlotList = ::Types::Vector<PlotEntry, ::Types::LinearAlloc::DefaultInline<PlotEntry, 256, 51, 0>>;
}
namespace GameCore::Diplomacy::Deal::Item { struct Instance; }

// Native records used only through pointers or references stay incomplete.
namespace Database {
class IDatabaseConnection1;
class IDatabaseFunctionContext1;
class IDatabaseQuery1;
enum LogTypes : int;
class QueryCache;
class XMLSerializer;
}

namespace GameCore {
struct DatabaseLogger;
class DroughtID;
struct ImprovementInitializationParameters;
struct LayeredPlotCoord;
class NationalParkID;
class OneOffID;
class Random;
struct Stopwatch;
class StormID;
class UTF8TextReader;
enum class ActionTypes : int;
enum class AdjacencyBonusTypes : int;
enum class AgendaTypes : int;
enum class AllianceTypes : int;
enum class AllowanceTypes : int;
enum class BarbarianNameTypes : int;
enum class BarbarianTribeTypes : int;
enum class BeliefClassTypes : int;
enum class BeliefTypes : int;
enum class BeliefYieldTypes : int;
enum class BoostSource : int;
enum class BuildingTypes : int;
enum class CalendarTypes : int;
enum class CityCommandTypes : int;
enum class CityOperationTypes : int;
enum class CityTransferTypes : int;
enum class CivicTypes : int;
enum class CivilizationLevelTypes : int;
enum class CivilizationTypes : int;
enum class CloudNotifyTypes : int;
enum class CoastalLowlandTypes : int;
enum class CombatSubTypes : int;
enum class CombatTypes : int;
enum class CombatVersusTypes : int;
enum class CommemorationTypes : int;
enum class ContinentTypes : int;
enum class CostProgressionModels : int;
enum class CultureTypes : int;
enum class DefeatTypes : int;
enum class DefenseTypes : int;
enum class DeforestationEffectTypes : int;
enum class DeforestationTypes : int;
enum class DiplomaticSourceTypes : int;
enum class DiplomaticVisibilitySources : int;
enum class DiplomaticVisibilityTypes : int;
enum class DiplomaticYieldSources : int;
enum class DirectionTypes : int;
enum class DiscussionTypes : int;
enum class DistrictTypes : int;
enum class DomainMask : int;
enum class DomainTypes : int;
enum class EmergencyTypes : int;
enum class EndTurnBlockingTypes : int;
enum class EraTypes : int;
enum class FalloutDamages : int;
enum class FavorChangeReason : int;
enum class FeatureTypes : int;
enum class FlowDirectionTypes : int;
enum class FormationClassTypes : int;
enum class FreePowerSourceTypes : int;
enum class GameSpeedTypes : int;
enum class GameSpeed_ScalingTypes : int;
enum class GenderTypes : int;
enum class GoodyHutTypes : int;
enum class GossipTypes : std::uint32_t;
enum class GovernmentBonusTypes : int;
enum class GovernmentSlotTypes : int;
enum class GovernmentTypes : int;
enum class GovernorPromotionTypes : int;
enum class GovernorTypes : int;
enum class GreatPersonActionAttachmentTargetTypes : int;
enum class GreatPersonClassTypes : int;
enum class GreatPersonIndividualTypes : int;
enum class GreatWorkListIndex : int;
enum class GreatWorkObjectTypes : int;
enum class GreatWorkSlotTypes : int;
enum class GreatWorkTypes : int;
enum class HandicapTypes : int;
enum class HappinessTypes : int;
enum class HeroClassTypes : int;
enum class HeroDiscoverySources : int;
enum class HiddenVisibilityTypes : int;
enum class IdentityConversionOutcome : int;
enum class ImprovementTypes : int;
enum class LeaderRandomPoolTypes : int;
enum class LeaderTypes : int;
enum class LoyaltyLevels : int;
enum class MapSizeTypes : int;
enum class MilitaryFormationTypes : int;
enum class MinorCivBonusTypes : int;
enum class MomentDataTypes : int;
enum class MomentTypes : int;
enum class NamedDesertTypes : int;
enum class NamedLakeTypes : int;
enum class NamedMountainTypes : int;
enum class NamedOceanTypes : int;
enum class NamedRiverTypes : int;
enum class NamedSeaTypes : int;
enum class NamedVolcanoTypes : int;
enum class OperationResultsTypes : int;
enum class OrderTypes : int;
enum class PlayerColorTypes : int;
enum class PlayerControlTypes : int;
enum class PlayerIntroductionTypes : int;
enum class PlayerRestoreTypes : int;
enum class PlayerTypes : int;
enum class PlotDynamicPropertyKeys : int;
enum class PlunderTypes : int;
enum class PolicyTypes : int;
enum class ProjectTypes : int;
enum class PromiseTypes : int;
enum class ProposalRestrictionReasons : int;
enum class PseudoYieldTypes : int;
enum class QuestTypes : int;
enum class RandomEventDamageTypes : int;
enum class RandomEventSeverityTypes : int;
enum class RandomEventTypes : int;
enum class RealismSettingTypes : int;
enum class RelicSource : int;
enum class ReligionTypes : int;
enum class ResolutionTypes : int;
enum class ResourceClassTypes : int;
enum class ResourceOwnershipTypes : int;
enum class ResourceTypes : int;
enum class ResourceUsageType : int;
enum class ResultFormat : int;
enum class RevealedState : int;
enum class RockBandResultTypes : int;
enum class RouteTypes : int;
enum class SecretSocietyTypes : int;
enum class SlotStatus : int;
enum class SnapshotTypes : int;
enum class SyncPriority : int;
enum class TeamTypes : int;
enum class TechTypes : int;
enum class TerrainClassTypes : int;
enum class TerrainTypes : int;
enum class TerritoryTypes : int;
enum class TourismSourceTypes : int;
enum class TurnLimitTypes : int;
enum class TurnModeTypes : int;
enum class TurnPhaseTypes : int;
enum class TurnSegmentTypes : int;
enum class TurnTimerTypes : int;
enum class UnitAITypes : int;
enum class UnitAbilityTypes : int;
enum class UnitActivityTypes : int;
enum class UnitAutomateTypes : int;
enum class UnitCommandTypes : int;
enum class UnitOperationDirective : int;
enum class UnitOperationTypes : int;
enum class UnitPromotionTypes : int;
enum class UnitStateTypes : int;
enum class UnitTypes : int;
enum class VictoryTypes : int;
enum class VisibilityLayerTypes : int;
enum class VotingRestrictionReasons : int;
enum class WMDStatus : int;
enum class WMDTypes : int;
enum class WarTypes : int;
enum class YieldTypes : int;
struct ContinentStartInfoList;
using FixedPoint = ::FixedPointT<8>;
struct FixedPointBufferVector;
struct HashID;
using IDType = unsigned int;
static_assert(sizeof(IDType) == 4);
using IdList = std::vector<unsigned int>;
using IntRange = unsigned short;
using LocalizationString = ::String::Basic;
template<class, class> class AutoRegister;
template<class> class CachedValue;
template<class> class InitializeOnUse;
template<class> class Optional;
template<class> class ParentPtr;
template<class> class StaticRegistry;
}

namespace GameCore::AI {
class ActionEvalVector;
class AddReligiousBuildingEffect;
class AddReligiousBuildingMultEffect;
class AddReligiousUnitEffect;
class AdjustAllianceEnvoysEffect;
class AdjustAlliancePlayerStrengthEffect;
class AdjustAllianceResearchAgreementEffect;
class AdjustAllianceScienceEffect;
class AdjustAllianceTourismEffect;
class AdjustAllianceYieldFromReligionEffect;
class AdjustBanCityProductionEffect;
class AdjustBanResourceEffect;
class AdjustBarbarianCombatEffect;
class AdjustBlockUnitEntryEffect;
class AdjustBuildingHousingEffect;
class AdjustBuildingProductionEffect;
class AdjustBuildingPurchaseCostEffect;
class AdjustBuildingYieldEffect;
class AdjustBuildingYieldForDistrictEffect;
class AdjustBuildingYieldModifier;
class AdjustCityAirDefenseEffect;
class AdjustCityAmenetiesEffect;
class AdjustCityAmenetiesGovEffect;
class AdjustCityAttacksEffect;
class AdjustCityBorderEffect;
class AdjustCityCombatBonusEffect;
class AdjustCityCorpsArmyProductionEffect;
class AdjustCityDistrictYieldEffect;
class AdjustCityEntertainmentEffect;
class AdjustCityEraTagUnitProductionEffect;
class AdjustCityExtraAccumulationEffect;
class AdjustCityExtraAmenityForLuxuryDiversityEffect;
class AdjustCityFreePowerEffect;
class AdjustCityGreatPersonEffect;
class AdjustCityGrowthEffect;
class AdjustCityIgnoreStrategicsEffect;
class AdjustCityInnerDefenseEffect;
class AdjustCityOuterDefenseEffect;
class AdjustCityPopulationEffect;
class AdjustCityPopulationGoldEffect;
class AdjustCityPopulationYieldEffect;
class AdjustCityProductionBuilding;
class AdjustCityProductionDistrict;
class AdjustCityProductionUnit;
class AdjustCityPropertyEffect;
class AdjustCityRangeStrikeEffect;
class AdjustCityReligiousPressureEffect;
class AdjustCitySiegeProtectionEffect;
class AdjustCitySpyDefenseEffect;
class AdjustCitySpyYieldEffect;
class AdjustCityTourismEffect;
class AdjustCityTourismImprovementsEffect;
class AdjustCityTourismInEraEffect;
class AdjustCityTourismPerFeatureEffect;
class AdjustCityTradeYieldPerDestLuxuryInternational;
class AdjustCityTradeYieldPerDestStrategicInternational;
class AdjustCityUnitDomainProductionEffect;
class AdjustCityUnitProductionEffect;
class AdjustCityYieldEffect;
class AdjustCityYieldModifierEffect;
class AdjustCityYieldPerTerrainClassEffect;
class AdjustCivicBoostEffect;
class AdjustDiplomacyEffect;
class AdjustDiplomaticBuildingFavorPerTurnEffect;
class AdjustDiplomaticFavorEffect;
class AdjustDiplomaticFavorPerTurnEffect;
class AdjustDiplomaticPointsEffect;
class AdjustDistrictAmenityEffect;
class AdjustDistrictBaseYieldEffect;
class AdjustDistrictCreationEffect;
class AdjustDistrictFeaturesEffect;
class AdjustDistrictGreatPersonEffect;
class AdjustDistrictHousingEffect;
class AdjustDistrictProductionEffect;
class AdjustDistrictPropertyEffect;
class AdjustDistrictYieldAppealEffect;
class AdjustDistrictYieldChangeEffect;
class AdjustDistrictYieldModifierEffect;
class AdjustDuplicateFirstInfluenceTokenEffect;
class AdjustDuplicateInfluenceTokenRivalEffect;
class AdjustEraScoreCivicBoostEffect;
class AdjustEraScoreTechBoostEffect;
class AdjustExtraUnitEffect;
class AdjustFaithDispersalEffect;
class AdjustFullAccessStrategicEffect;
class AdjustGamePropertyEffect;
class AdjustGovernmentSlotsAllPlayersEffect;
class AdjustGovernmentSlotsEffect;
class AdjustGovernorPointsEffect;
class AdjustGreatPersonBonusEffect;
class AdjustGreatPersonPatronageEffect;
class AdjustGreatPersonPtsEffect;
class AdjustGreatPersonPtsPercentEffect;
class AdjustGrievanceGenerationEffect;
class AdjustHappinessEffect;
class AdjustHealingFromDispersalEffect;
class AdjustIgnoreZocEffect;
class AdjustImprovementAmenityEffect;
class AdjustImprovementHousingEffect;
class AdjustImprovementPropertyEffect;
class AdjustInfluencePointsPerTurnEffect;
class AdjustInvalidTerrainEffect;
class AdjustMoveAndAttackEffect;
class AdjustNoCapResourceEffect;
class AdjustNoGreatPersonPtsEffect;
class AdjustNumberStolenTechsEffect;
class AdjustOpenBordersInfluenceEffect;
class AdjustParadropEffect;
class AdjustPillageImprovementModEffect;
class AdjustPlayerBuffUnitProductionYieldEffect;
class AdjustPlayerDistrictPilliageModEffect;
class AdjustPlayerPropertyEffect;
class AdjustPlayerReligiousTourismEffect;
class AdjustPlayerResourceStockpileCapEffect;
class AdjustPlayerTradeRouteDomesticEffect;
class AdjustPlayerTradeRouteFavorEffect;
class AdjustPlayerTradeRouteForeignEffect;
class AdjustPlayerTradeRoutePlunderFavorEffect;
class AdjustPlayerValidBuildingEffect;
class AdjustPlayerWarWearinessModEffect;
class AdjustPlayerYieldEffect;
class AdjustPlayerYieldPerGreatPersonEffect;
class AdjustPlayerYieldPerToken;
class AdjustPlayerYieldPerTributaryEffect;
class AdjustPlayerYieldPerTributaryModEffect;
class AdjustPlotYieldEffect;
class AdjustPolicyAmenityEffect;
class AdjustPolicyHousingEffect;
class AdjustProjectProductionEffect;
class AdjustPurchasePlotEffect;
class AdjustResourceAccumulationEffect;
class AdjustResourcePowerGovernorEffect;
class AdjustRiverDistrictEffect;
class AdjustRiverWonderEffect;
class AdjustScienceVictoryPointsEffect;
class AdjustSeeThroughEffect;
class AdjustSpaceRaceProductionEffect;
class AdjustSpyBonusEffect;
class AdjustTechBoostEffect;
class AdjustTradeRouteCapacityEffect;
class AdjustTradeRouteDestinationAllyEffect;
class AdjustTradeRouteImmunityEffect;
class AdjustTradeRouteOriginAllyEffect;
class AdjustTradeRouteTourismEffect;
class AdjustTradeRouteYieldEffect;
class AdjustTradeRouteYieldOtherEffect;
class AdjustUnitAttackWallEffect;
class AdjustUnitAttackWallWholeGamePromotionClassEffect;
class AdjustUnitBypassWallEffect;
class AdjustUnitCannotAttackEffect;
class AdjustUnitChargesEffect;
class AdjustUnitExtraMovesEffect;
class AdjustUnitGrantExperienceEffect;
class AdjustUnitLoyaltyDamageEffect;
class AdjustUnitMaintenanceDiscount;
class AdjustUnitMovement;
class AdjustUnitNoForeignSpreadEffect;
class AdjustUnitProductionEffect;
class AdjustUnitPropertyEffect;
class AdjustUnitPurchaseCostEffect;
class AdjustUnitRockBandTourismBomValuePeaceEffect;
class AdjustUnitSeaMovesEffect;
class AdjustUnitSightEffect;
class AdjustUnitSpyOperationTimeEffect;
class AdjustUnitStrengthReductionEffect;
class AdjustUnitTerrainEffect;
class AdjustUnitUpgradeDiscountEffect;
class AdjustUnitXpEffect;
class AdjustWmdCountEffect;
class AdjustWonderFeaturesEffect;
class AiMapChange;
class AiTarget;
class AllCapitalCitiesAnalyzer;
class AllCapitalDistrictsAnalyzer;
class AllCitiesAnalyzer;
class AllDistrictsAnalyzer;
class AllPlayersAnalyzer;
class AllUnitsAnalyzer;
class AllianceCitiesAnalyzer;
class AllianceCombatsAnalyzer;
class AlliancePlayersAnalyzer;
class AllianceTradeRouteRequirement;
class AllianceTradeRoutesAnalyzer;
class AllianceTrainedUnitsAnalyzer;
class AllianceUnitsAnalyzer;
class AlwaysMetRequirement;
class ArmyKnowledge;
class AssignCityPropertyEffect;
class AssignDistrictPropertyEffect;
class AssignGamePropertyEffect;
class AssignPlayerPropertyEffect;
class AssignUnitPropertyEffect;
class AttachModifierEffect;
class BarbarianKnowledge;
class BeliefAnalysis;
class BeliefAnalysisJob;
class BoostManager;
class BoostSupport;
class BoostSupportFunctions;
struct CityBuild;
class CityDistrictProductionEffect;
class CityDistrictsAnalyzer;
struct CityEvaluationJob;
class CityHasBuildingRequirement;
class CityHasDistrictRequirement;
class CityHasDistrictsRequirement;
class CityHasGarrisonRequirement;
class CityHasGoodDistrictRequirement;
class CityHasGovernorRequirement;
class CityHasPantheonRequirement;
class CityHasPopulationRequirement;
class CityHasReligionRequirement;
class CityIsOwnerCapitalContinentRequirement;
class CityKnowledge;
struct CityManager;
class CityPlanner;
class CityPlotEvaluation;
class CityPlotInfo;
class CityPlotReservationInfo;
class CityPlotYieldAnalyzer;
class CityReligionAnalysis;
class CitySettleSiteEvaluation;
class CitySiteEvaluation;
class CityTradeInfo;
class CityTrainedUnitsAnalyzer;
class CivKnowledge;
class CivicAnalysis;
class CivicAnalyzer;
class CollectionIndexData;
class CombatOrders;
class CombatTypeMatchesRequirement;
class CongressSupport;
class CultureAi;
class CultureAi_GreatWorks;
class DealItemEval;
class DeclareFriendEvaluator;
class DeclareWarEvaluator;
class DeclaredFriendRequirement;
class DefaultDiplomaticActionEvaluator;
class DefensivePactEvaluator;
class DemandTributeEvaluator;
class DenouncementEvaluator;
struct Diplomatic;
class DiplomaticActionEvaluators;
class DiplomaticActionHandler;
class DiplomaticDelegationEvaluator;
class DiplomaticEmbassyEvaluator;
class DiplomaticState;
class DiplomaticSupport;
class DiplomaticTransition;
class DisableGrievanceDecayEffect;
class DistrictDefenses;
class DistrictMatchesRequirement;
struct Economic;
class EnableUnitFaithPurchaseEffect;
class Espionage;
class EspionageAnalyzer;
class EspionageCityAnalysis;
class EspionageManager;
class ExplorationInfo;
class ExploreMapEffect;
class FeatureAdjacencyEffect;
class FlavorManager;
class GameEffectAnalysis;
class GameEffectAnalyzer;
class GameModifierAnalysis;
class GameRequirementAnalysis;
class GameRequirementSetAnalyzer;
struct GlobalAi;
class GovernorAnalysis;
class GovernorAnalyzer;
class GovernorCopyLuxuriesEffect;
class GovernorCopyStrategicsEffect;
class GovernorGrantEnvoysEffect;
class GovernorIncreaseEnvoysEffect;
class GovernorPromotionAnalysis;
class Governors;
class GrandStrategic;
class GrantAbilityEffect;
class GrantAllTechBoostByEra;
class GrantBuildingEffect;
class GrantCityYieldEffect;
class GrantCombatAdjacencyEffect;
class GrantFaithFromFeature;
class GrantFaithFromHarvest;
class GrantFreeResourceExtractionEffect;
class GrantFreeResourceVisibilityEffect;
class GrantGreatPersonEffect;
class GrantHeroEffect;
class GrantInfluenceEvaluator;
class GrantInfluenceTokenEffect;
class GrantInfluenceWonderEffect;
class GrantRandomCivicBoostEffect;
class GrantRandomTechBoostEffect;
class GrantSpyEffect;
class GrantUnitEffect;
class GrantYieldEffect;
class GrantYieldFromYieldRateEffect;
class GreatWorkAnalyzer;
class GreatWorkBuildingInfo;
class GreatWorkCollectionAnalysis;
class GreatWorkComboInfo;
class HadFriendlyMeetingRequirement;
class HasDelegationRequirement;
class HasDenouncedRequirement;
class Homeland;
class HomelandAiControlCallbacks;
class HomelandAiRecruiter;
class HomelandUnit;
class IDiplomatic;
class IReligious;
class InfluenceMap;
class IsMetRequirement;
class IsNotMetRequirement;
class JointWarEvaluator;
class KeepPromiseDontConvertEvaluator;
class KeepPromiseDontDigArtifactsEvaluator;
class KeepPromiseDontSettleTooNearEvaluator;
class KeepPromiseDontSpyEvaluator;
class MajorMinorPlayersAnalyzer;
class MajorPlayersAnalyzer;
class MakeAllianceEvaluator;
class MayhemTracker;
class Military;
class MilitaryDefense;
class MinorCivWarEvaluator;
class MinorPlayersAnalyzer;
class ModifierAnalyzer;
class MountainTunnelEffect;
class Move;
class MoveList;
class NearCultureBorderRequirement;
class NeverMetRequirement;
class OpenBordersEvaluator;
class OpponentIsBarbarianRequirement;
class OpponentIsDistrictRequirement;
class OpponentIsFortifiedRequirement;
class OpponentPromotionClassRequirement;
class OpponentUnitDomainRequirement;
class OpponentUnitTypeRequirement;
class OwnerAnalyzer;
class PlayerAtPeaceRequirement;
class PlayerAttackingRequirement;
class PlayerCapitalCityAnalyzer;
class PlayerCapitalDistrictsAnalyzer;
class PlayerCitiesAnalyzer;
class PlayerComponent;
class PlayerDistrictsAnalyzer;
class PlayerGaveInfluenceRequirement;
class PlayerGaveMostInfluenceRequirement;
class PlayerHasPantheonRequirement;
class PlayerInGoldenAgeRequirement;
class PlayerIsBarbarianRequirement;
class PlayerIsMinorCivRequirement;
class PlayerIsReligionFounderRequirement;
class PlayerKnowledge;
class PlayerPlotYieldsAnalyzer;
class PlayerSuzerainFavorMultiplierEffect;
class PlayerTokenForTradeRouteEffect;
class PlayerTourismEffect;
class PlayerUnitStrengthEffect;
class PlayerUnitsAnalyzer;
class PlotAdjacentToCoastRequirement;
class PlotAdjacentToDistrictRequirement;
class PlotAdjacentToFeatureRequirement;
class PlotAdjacentToImprovementRequirement;
class PlotAdjacentToLakeRequirement;
class PlotAdjacentToOwnerRequirement;
class PlotAdjacentToResourceRequirement;
class PlotAdjacentToRiverRequirement;
class PlotAdjacentToWonderRequirement;
class PlotAppealBetween;
class PlotDistrictTagRequirement;
class PlotDistrictTypeRequirement;
class PlotEvaluation;
class PlotFeatureRequirement;
class PlotHasDistrict;
class PlotHasImprovement;
class PlotImprovedResourceClassRequirement;
class PlotImprovementTagRequirement;
class PlotImprovementTypeRequirement;
class PlotIsCoastRequirement;
class PlotIsHillsRequirement;
class PlotResourceClassRequirement;
class PlotResourceTagRequirement;
class PlotResourceTypeRequirement;
class PlotResourceVisibleRequirement;
class PlotTerrainMatchRequirement;
class PolicyAnalysis;
class PolicyAnalyzer;
class ProposeAllianceEvaluator;
class ProposeDealEvaluator;
class ProposePeaceEvaluator;
class RecommissionReactorEffect;
struct Religious;
class ReligiousManager;
class RequestAssistanceEvaluator;
class Research;
class ResearchAgreementEvaluator;
class ResolutionAnalysis;
class ResolutionAnalyzer;
class RockBandAnalysis;
class RockBandAnalyzer;
class SetIsMetRequirement;
class SettleScoreInformation;
class SinglePlotYieldsAnalyzer;
class SiteEvaluationJob;
class StateVector;
class SurpriseWarEvaluator;
class Tactical;
class TacticalAiControlCallbacks;
class TacticalAiRecruiter;
class TacticalUnit;
class TargetList;
class Targets;
class TechAnalyzer;
class TechTreeAnalysis;
class TerrainAdjacencyEffect;
class ThirdPartyWarEvaluator;
class TradeItem;
class TradeKnowledge;
class TriggeredTransition;
class TriggeredTreeInfo;
class UnitCombatAnalyzer;
class UnitEfficiencyInfo;
class UnitEfficiencyManager;
class UnitInfluenceJob;
class UnitInfo;
class UnitNearestCityAnalyzer;
class UnitProduction;
class UnitPromotionClassMatchesRequirement;
class UnitTagRequirement;
class UnitTypeRequirement;
struct ValueManager;
class VictoryStrategy;
class VictorySupportFunctions;
class WarKnowledge;
enum class AiEvent : int;
enum class AiScoutUseType : int;
enum class AiTargetType : int;
enum class BuildingPreference : int;
enum class CityDisposition : int;
enum class CityEvent : int;
enum class CitySettlementPreferences : int;
enum class CitySiteConditions : int;
enum class DealDirection : int;
enum class DiplomaticActions : int;
enum class DiplomaticPreference : int;
enum class DiplomaticStates : int;
enum class DiplomaticThreat : int;
enum class DiplomaticTriggers : int;
enum class DiplomaticTrust : int;
enum class EspionageAct : int;
enum class InitializationState : int;
enum class MoveListType : int;
enum class MoveType : int;
enum class OffTurnProcessingStatus : int;
enum class TradeItemDesirability : int;
enum class ValueHorizon : int;
using ActionList = eastl::vector<DiplomaticActions, eastl::allocator>;
using AiMapChanges = ::Types::Vector<AiMapChange, ::Types::LinearAlloc::Default<1, 0>>;
using AiTargetList = ::Types::Vector<AiTarget, ::Types::LinearAlloc::Default<1, 0>>;
struct AvailableUnitsVector;
struct BoostFunction;
using CombatOrderVector = ::Types::Vector<CombatOrders, ::Types::LinearAlloc::Default<1, 0>>;
using EfficiencyInfoList = ::Types::Vector<UnitEfficiencyInfo, ::Types::LinearAlloc::Default<1, 0>>;
class GameCollectionAnalysis;
struct InfluenceVector;
using ShouldContinueFunction = std::function<OffTurnProcessingStatus()>;
using TriggeredTreeVector = ::Types::Vector<TriggeredTreeInfo, ::Types::LinearAlloc::Default<1, 0>>;
struct UnitVector;
}

namespace GameCore::AI::BehaviorTree {
class AddGoalTechNode;
class ArchaeologistDonateNode;
class ArcheologistDigNode;
class BarbarianRaidingScoreNode;
class BarbarianRecruitNode;
class BarbarianRecruiter;
class BarbarianSpawnRateNode;
class BehaviorTree;
class BehaviorTreeControlCallbacks;
class Blackboard;
class BuildFromCityNode;
class BuildImprovementNode;
class BuildMilitaryImprovementNode;
class BuildProductionNode;
class CanAlphaStrikeCityNode;
class CancelContractNode;
class CheckPlotNode;
class ChooseCityForBuildingNode;
class ChooseImprovementNode;
class ChooseRailroadTarget;
class CityAttackUnitsNode;
class ClearPlotNode;
class ConcurrentNode;
class ContractManagerDecorator;
class DataEntry;
class DecodeTriggerNode;
class DifficultyDecorator;
class Factory;
class FindAvailableUnitNode;
class FindTargetsNode;
class FindUnitsEvaluator;
class GatherBuildingsNode;
class HasGreatPersonNode;
class HasInquisitionNode;
class HasPlayerAbilityDecorator;
class HasValidTargetNode;
class IntervalDecorator;
class IsAtWarNode;
class IsCityThreatenedNode;
class IsNearFalloutNode;
class LaunchInquisitionNode;
class LaunchNukesNode;
class LockUnitsNode;
class LuaScriptNode;
class MakeFormationNode;
class Manager;
class MoveUnitNode;
class NavalChooseTargetDecorator;
class NavalEscortEvaluator;
class NavalPatrolNode;
class NavalPillageNode;
class NearestCityJob;
class NodeData;
class NodeDefinition;
class NotNode;
class NotifyOwnerNode;
class OpRecruitEvaluator;
class OperationAirstrikeCityNode;
class OperationAttackCityNode;
class OperationAttackTarget;
class OperationAttackUnits;
class OperationChangeTarget;
class OperationDiplomacy;
class OperationGarrisonCityNode;
class OperationIsReadyNode;
class OperationMakeFormation;
class OperationMoveNode;
class OperationNavalEscort;
class OperationPillageCityNode;
class OperationProtectUnits;
class OperationSiegeCityNode;
class PriorityNode;
class ProtectUnitNode;
class PurchasePlotNode;
class RecruitUnitsNode;
class ReservePlotNode;
class RunBehaviorTreeNode;
class SequenceNode;
class SettleActionNode;
class SpyAtCityEvaluator;
class SpyChooseMissionNode;
class SpyDoOperationNode;
class SpyMoveToCityNode;
class StringTable;
class TurnLimitDecorator;
class UpgradeUnitsNode;
class UseGreatPersonNode;
class UseScriptedCommand;
class WillUseNukesNode;
enum class ACTION_STATE : int;
enum class BEHAVIOR_TREE_PRIORITY : int;
enum class DataTypes : int;
enum class NODE_SHAPE : int;
enum class NODE_TYPE : int;
struct AddGoalTechData;
struct ArcheologistDigData;
struct ArcheologistDonateData;
struct BarbarianRaidingScoreData;
struct BarbarianRecruitData;
struct BarbarianSpawnRateData;
struct BuildFromCityData;
struct BuildImprovementData;
struct BuildMilitaryImprovementData;
struct BuildProductionData;
struct CancelContractData;
struct CheckPlotData;
struct ChooseCityData;
struct ChooseImprovementData;
struct CityAttackUnitsData;
struct CityBuildRailroadData;
struct ClearPlotData;
struct ConcurrentNodeData;
struct ContractData;
struct DecisionState;
struct DecodeTriggerData;
struct DiplomacyData;
struct FindTargetsData;
struct FindUnitsData;
struct GarrisonCityData;
struct GetterData;
struct HasGreatPersonData;
struct HasInquisitionData;
struct HasPlayerAbilityData;
struct InDifficultyData;
struct IntervalData;
struct IsAtWarData;
struct IsCityThreatenedData;
struct IsNearFalloutData;
struct LaunchInquisitionData;
struct LaunchNukesData;
struct LockUnitsData;
struct LuaScriptData;
struct MakeFormationData;
struct MoveUnitData;
struct NavalChooseTargetData;
struct NotifyOwnerData;
struct OperationAirAssaultData;
struct OperationAttackUnitsData;
struct OperationChangeTargetData;
struct OperationIsReadyData;
struct OperationMoveData;
struct OperationNavalEscortData;
struct OperationPillageData;
struct OperationProtectUnitsData;
struct ProtectUnitData;
struct PurchasePlotData;
struct RecruitUnitsData;
struct ReservePlotData;
struct RunBehaviorTreeData;
struct SequenceNodeData;
struct SettleActionData;
struct SpyChooseMissionData;
struct SpyDoOperationData;
struct SpyMoveToCityData;
struct TurnLimitData;
struct UpgradeUnitsData;
struct UseGreatPersonData;
template<class> class BehaviorTreePriority;
template<class> class BlackboardData;
template<class> class BlackboardVector;
template<class> class SharedData;
}

namespace GameCore::AI::Control {
class Callbacks;
class CivicResearchContract;
struct Contract;
class DiplomaticActionContract;
class Factory;
class Handle;
struct Instance;
struct Manager;
class PurchasePlotContract;
class TechResearchContract;
class UnitEvaluator;
class UnitRequestContract;
enum class ContractType : int;
enum class ControlPriority : int;
}

namespace GameCore::AI::DiploActions {
enum class ActionScaling : int;
}

namespace GameCore::AI::Lists {
class Factory;
template<class> class Handler;
}

namespace GameCore::AI::Operation {
class Operation;
class OperationConditionFunctions;
class OperationDef;
class OperationEvaluator;
class OperationTarget;
class OperationTeam;
class OperationsListReader;
class TeamDefinition;
class TeamRequirement;
enum class OPERATION_POINTS : int;
using OperationDefList = ::Types::Vector<OperationDef, ::Types::LinearAlloc::Default<1, 0>>;
}

namespace GameCore::AI::Planning {
class Instance;
class Manager;
struct PlotsOnly;
class UnitPlanningJob;
using InstanceArray = ::Types::Vector<Instance, ::Types::LinearAlloc::Default<1, 0>>;
using PlannerInUseVector = ::Types::Vector<long, ::Types::LinearAlloc::Default<1, 0>>;
}

namespace GameCore::AI::Trade {
class City;
class CityTradeConnection;
class Player;
class TradeAiRecruiter;
}

namespace GameCore::AiCityBuild::Reflection {
class Variants1;
}

namespace GameCore::AiGrandStrategic::Reflection {
class Variants1;
}

namespace GameCore::Analysis {
class Civic;
class Economy;
class Manager;
class Technology;
}

namespace GameCore::Barbarian {
struct CampLocation;
struct CampLocationEvaluation;
struct ClansManager;
struct Instance;
struct Manager;
class UniqueUnitClaimData;
struct UniqueUnitClaimList;
}

namespace GameCore::Barbarian::Properties {
enum class Names : int;
}

namespace GameCore::Boost {
struct Manager;
enum class TriggerType : int;
}

namespace GameCore::Player {
struct ComponentID;
}

namespace GameCore::Cache {
class Dispatcher;
class Entry;
class EventStreamPolicy;
template<class> struct BlockAllocatorEventStreamNodePolicy;
template<class, int> class KeyedBlockContainer;
}

namespace GameCore::Cache::AI {
class CityBuild;
class Diplomatic;
class GrandStrategic;
class InfluenceMap;
}

namespace GameCore::Cache::AiGrandStrategic::EventStream {
class Entry;
class Manager;
enum class Type : int;
}

namespace GameCore::Cache::Barbarian {
class Manager;
}

namespace GameCore::Cache::City {
class BuildQueue;
class Buildings;
class Citizens;
class CulturalIdentity;
class Culture;
class Districts;
class Gold;
class Growth;
class Instance;
class Manager;
class Power;
class Religion;
class Trade;
using BuildQueueNode = GameCore::City::BuildQueueNode;
}

namespace GameCore::Cache::City::EventStream {
class Entry;
class Manager;
enum class Command : int;
enum class Type : int;
}

namespace GameCore::Cache::CityBuildQueue::EventStream {
class Entry;
class Manager;
enum class Type : int;
}

namespace GameCore::Cache::CityBuildings::EventStream {
class Entry;
class Manager;
enum class Type : int;
}

namespace GameCore::Cache::CityCitizens::EventStream {
class Entry;
class Manager;
enum class Type : int;
}

namespace GameCore::Cache::Congress {
class Manager;
}

namespace GameCore::Cache::Context {
class Instance;
}

namespace GameCore::Cache::Diplomacy {
class Manager;
using ParameterMap = ::Data::TypedVariantVectorMap;
}

namespace GameCore::Diplomacy::Deal {
struct Instance;
using DealArray = eastl::vector<Instance*, eastl::allocator>;
using DealRef = std::unique_ptr<Instance>;
using ItemRef = std::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance>;
using ItemArray = eastl::vector<ItemRef, eastl::allocator>;
}

namespace GameCore::Cache::Diplomacy::Deal {
struct Manager;
using DealArray = GameCore::Diplomacy::Deal::DealArray;
using DealRef = GameCore::Diplomacy::Deal::DealRef;
using ItemArray = GameCore::Diplomacy::Deal::ItemArray;
using ItemRef = GameCore::Diplomacy::Deal::ItemRef;
}

namespace GameCore::Cache::District {
class Instance;
}

namespace GameCore::Cache::District::EventStream {
class Entry;
class Manager;
enum class Command : int;
enum class Type : int;
}

namespace GameCore::Cache::Emergency {
class Manager;
}

namespace GameCore::Cache::Emergency::EventStream {
class Manager;
class ManagerEntry;
enum class Type : int;
class InstanceEntry;
}

namespace GameCore::Cache::Game {
class Culture;
class DiplomaticRelations;
class Eras;
class GreatPeople;
class HeroesManager;
class Instance;
class NationalParks;
class Religion;
class Techs;
class VictoryManager;
using CivicList = eastl::vector<GameCore::CivicTypes, eastl::allocator>;
using GameID = GameCore::Player::ComponentID;
using GrievanceLogItem = GameCore::Game::GrievanceLogItem;
using TeamVictoryProgress = std::vector<std::tuple<GameCore::TeamTypes, GameCore::VictoryTypes, int, int>>;
using TechList = eastl::vector<GameCore::TechTypes, eastl::allocator>;
}

namespace GameCore::Cache::Game::Climate {
class ClimateDataHandler;
class DroughtUpdateData;
class Manager;
class StormUpdateData;
using AtmosphereModel = GameCore::Game::Climate::AtmosphereModel;
struct CarbonSequesteredUpdateData;
using ClimateDataModel = GameCore::Game::Climate::ClimateDataModel;
struct ClimateEventUpdateData;
using DroughtModel = GameCore::Game::Climate::DroughtModel;
using OneOffUpdateData = GameCore::Game::Climate::OneOff;
using ResourceConsumedUpdateData = GameCore::Game::Climate::ResourceConsumed;
using ResourceModel = GameCore::Game::Climate::ResourceModel;
using SeaLevelModel = GameCore::Game::Climate::SeaLevelModel;
using StormModel = GameCore::Game::Climate::StormModel;
}

namespace GameCore::Cache::Game::Climate::EventStream {
class DroughtEntry;
class Manager;
class OneOffEntry;
class ResourceConsumedEntry;
class StormEntry;
enum class Command : int;
enum class Type : int;
struct CarbonSequesteredEntry {
    Command m_eCommand;
    std::byte m_kValues[8];  // GameCore::Cache::Game::Climate::CarbonSequesteredUpdateData
};
struct ClimateEventEntry {
    Command m_eCommand;
    std::byte m_kValues[52];  // GameCore::Cache::Game::Climate::ClimateEventUpdateData
};
}

namespace GameCore::Cache::Game::Component {
class IInstance;
}

namespace GameCore::Cache::Game::Economic {
class Manager;
}

namespace GameCore::Cache::Game::Economic::EventStream {
class Manager;
enum class Type : int;
struct Entry {
    int m_iPlotID;
    ImprovementTypes eImprovement;
};
}

namespace GameCore::Cache::Game::EventStream {
class GameEntry;
class Manager;
enum class Type : int;
struct GamePauseEntry {
    bool m_bNewState;
};
}

namespace GameCore::Cache::Game::Fallout {
class Manager;
using NuclearReactors = GameCore::Game::Fallout::NuclearReactors;
using ReactorList = GameCore::Game::Fallout::ReactorList;
}

namespace GameCore::Cache::Game::Fallout::EventStream {
class Manager;
enum class Type : int;
struct FalloutEntry {
    int m_iPlotID;
    int m_iFalloutTurnsRemaining;
    bool m_bPreventWork;
};
struct ReactorEntry {
    int m_iPlotID;
};
}

namespace GameCore::Cache::Game::Gossip {
class Manager;
class OccurenceString;
class OccurrenceStringList;
class VisibleOccurrencEntry;
using OccurrenceRef = GameCore::Game::Gossip::OccurrenceRef;
using OccurrenceList = GameCore::Game::Gossip::OccurrenceList;
using TurnVisibilityRef = std::shared_ptr<GameCore::Game::Gossip::TurnVisibility>;
using TurnVisibilityList = eastl::list<TurnVisibilityRef, eastl::allocator>;
struct VisibleOccurrencList;
}

namespace GameCore::Cache::Game::History {
class Manager;
}

namespace GameCore::Cache::GameEras::EventStream {
class Entry;
class Manager;
enum class Type : int;
}

namespace GameCore::Cache::GameGreatPeople::EventStream {
class Entry;
class Manager;
enum class Type : int;
}

namespace GameCore::Cache::GameHeroesManager::EventStream {
class Entry;
class Manager;
enum class Type : int;
}

namespace GameCore::Cache::GameHistoryManager::EventStream {
class Manager;
class MomentEntry;
class RebuildEntry;
enum class Type : int;
}

namespace GameCore::Cache::GameNationalParks::EventStream {
class Entry;
class Manager;
enum class Type : int;
}

namespace GameCore::Cache::GameReligion::EventStream {
class Entry;
class Manager;
enum class Type : int;
}

namespace GameCore::Cache::GameVictory::EventStream {
class Entry;
class Manager;
enum class Type : int;
}

namespace GameCore::Cache::Governor {
class Instance;
}

namespace GameCore::Cache::Lua {
class IAiCityBuild;
class IAiDiplomacy;
class IAiGrandStrategic;
class IBarbarians;
class ICalendar;
class ICities;
class ICity;
class ICityBuildQueue;
class ICityBuildings;
class ICityCitizens;
class ICityCulturalIdentity;
class ICityCulture;
class ICityDistricts;
class ICityGold;
class ICityGrowth;
class ICityManager;
class ICityPower;
class ICityReligion;
class ICityTrade;
class IDealManager;
class IDefinitions;
class IDiplomacyManager;
class IDistrict;
class IEmergencyManager;
class IGame;
class IGameCulture;
class IGameDiplomacy;
class IGameEconomicManager;
class IGameEras;
class IGameFalloutManager;
class IGameGossipManager;
class IGameGreatPeople;
class IGameHeroesManager;
class IGameHistoryManager;
class IGameNationalParks;
class IGameReligion;
class IGameTechs;
class IGovernor;
class IInfluenceMap;
class IMap;
class IMapCityPlots;
class IMapPlotUnitList;
class IPlayer;
class IPlayerCities;
class IPlayerCulture;
class IPlayerDiplomacy;
class IPlayerDistricts;
class IPlayerGovernors;
class IPlayerGreatPeoplePoints;
class IPlayerImprovements;
class IPlayerInfluence;
class IPlayerManager;
class IPlayerReligion;
class IPlayerResources;
class IPlayerStats;
class IPlayerTechs;
class IPlayerTrade;
class IPlayerTreasury;
class IPlayerUnits;
class IPlayerVisibility;
class IPlayerVisibilityManager;
class IPlayerWMDs;
class IQuestsManager;
class ITradeManager;
class IUnit;
class IUnitAbility;
class IUnitArchaeology;
class IUnitExperience;
class IUnitGreatPerson;
class IUnitManager;
class IUnitRockBand;
class IUnitTrade;
class IUnits;
class IWorldCongress;
}

namespace GameCore::Cache::Lua::XP1 {
class ICity;
class ICityGrowth;
class IGame;
class IGameDiplomacy;
class IMap;
class IPlayer;
class IPlayerCities;
class IPlayerCulture;
class IPlayerDiplomacy;
class IPlayerGreatPeoplePoints;
}

namespace GameCore::Cache::Lua::XP2 {
class ICity;
class ICityBuildQueue;
class ICityCulturalIdentity;
class IGame;
class IGameDiplomacy;
class IGameFalloutManager;
class IGovernor;
class IPlayer;
class IPlayerCulture;
class IPlayerDiplomacy;
class IPlayerInfluence;
class IPlayerResources;
class IPlayerStats;
class IPlayerTrade;
class IUnit;
}

namespace GameCore::Cache::Map {
class CityContainer;
class CityPlots;
class Instance;
class UnitContainer;
enum class UnitLayers : int;
using CityPlotArray = eastl::vector<int, eastl::allocator>;
}

namespace GameCore::Cache::Map::Component {
class IInstance;
}

namespace GameCore::Cache::Map::EventStream {
class Manager;
class PlotAppealEntry;
class PlotAppealEntryValue;
class PlotPropertiesEntry;
enum class Command : int;
enum class Type : int;
struct PlotEntry {
    Command m_eCommand;
    GameCore::Map::Plot::Reflection::Constants1 m_kConstants;
    GameCore::Map::Plot::Reflection::Variants1 m_kVariants;
    GameCore::Map::Plot::Reflection::CacheVariants1 m_kCacheVariants;
    GameCore::Map::Plot::Reflection::CityAttributes1 m_kCityAttributes;
};
static_assert(sizeof(PlotEntry) == 72 && offsetof(PlotEntry, m_kVariants) == 24 &&
              offsetof(PlotEntry, m_kCacheVariants) == 42 && offsetof(PlotEntry, m_kCityAttributes) == 48);
struct VisibilityEntry {
    Command m_eCommand;
    PlayerTypes m_ePlayer;
    unsigned m_uiPlotIndex;
    VisibilityLayerTypes m_eLayerType;
    int m_iLayerValue;
    bool m_bRevealed;
};
}

namespace GameCore::Cache::Map::Feature {
class Manager;
struct IVolcano;
using NamedVolcanoTypesVector = eastl::vector<GameCore::NamedVolcanoTypes, eastl::allocator>;
}

namespace GameCore::Cache::Map::Hexspace {
class Direction;
}

namespace GameCore::Cache::Map::Player::Visibility {
class Instance;
class Manager;
}

namespace GameCore::Cache::Map::Plot {
struct Instance;
using CityAttributes = GameCore::Map::Plot::CityAttributes;
}

namespace GameCore::Cache::Map::River {
class Manager;
class RiverDataModel;
struct FloodInfo;
using NamedRiverTypesVector = eastl::vector<GameCore::NamedRiverTypes, eastl::allocator>;
using PlotIndexPairVectorPtr = const eastl::vector<GameCore::PlotCoord, eastl::allocator>*;
using PlotIndexVectorPtr = const eastl::vector<int, eastl::allocator>*;
using RiverID = int;
struct RiverIDVector;
}

namespace GameCore::Cache::Map::Terrain {
class CoastalLowlandDataHandler;
class Manager;
struct CoastalLowland;
struct CoastalLowlandDataModel;
}

namespace GameCore::Cache::Map::Terrain::EventStream {
class Manager;
enum class Command : int;
enum class Type : int;
struct CoastalLowLandEntry {
    Command m_eCommand;
    std::byte m_kCoastalLowland[32];  // GameCore::Map::Terrain::CoastalLowland
};
}

namespace GameCore::Cache::ObjectPairing {
class Manager;
using IDArray = eastl::vector<GameCore::Player::ComponentID, eastl::allocator>;
using ChildVectorMap = eastl::map<GameCore::Player::ComponentID, IDArray,
                                  eastl::less<GameCore::Player::ComponentID>, eastl::allocator>;
using ParentMap = eastl::map<GameCore::Player::ComponentID, GameCore::Player::ComponentID,
                             eastl::less<GameCore::Player::ComponentID>, eastl::allocator>;
}

namespace GameCore::Cache::ObjectPairing::EventStream {
class Entry;
class Manager;
enum class Type : int;
}

namespace GameCore::Cache::Player {
class Cities;
class Culture;
class Diplomacy;
class Districts;
class Governors;
class GreatPeoplePoints;
class Improvements;
class Influence;
struct Instance;
class InstanceValues;
struct Manager;
class Religion;
class Resources;
class Stats;
class Techs;
class Trade;
class Treasury;
class Units;
class WMDs;
struct IDList;
struct IndexList;
struct List;
using PlayerID = GameCore::Player::ComponentID;
}

namespace GameCore::Cache::Player::EventStream {
class Manager;
class PlayerEntry;
enum class Type : int;
struct PlayerInitializationEntry {
    PlayerTypes m_ePlayer;
    bool m_bState;
};
struct PlayerManagerEntry {
    PlayerTypes m_eLocalPlayer;
    PlayerTypes m_eLocalObserver;
};
}

namespace GameCore::Cache::PlayerAi::EventStream {
class Entry;
class Manager;
enum class Type : int;
}

namespace GameCore::Cache::PlayerCulture::EventStream {
class Entry;
class Manager;
enum class Type : int;
}

namespace GameCore::Cache::PlayerDiplomacy::EventStream {
class Entry;
class Manager;
enum class Type : int;
}

namespace GameCore::Cache::PlayerGovernors::EventStream {
class Entry;
class Manager;
enum class Type : int;
}

namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream {
class Entry;
class Manager;
enum class Type : int;
}

namespace GameCore::Cache::PlayerImprovements::EventStream {
class Entry;
class Manager;
enum class Type : int;
}

namespace GameCore::Cache::PlayerInfluence::EventStream {
class Entry;
class Manager;
enum class Type : int;
}

namespace GameCore::Cache::PlayerInfluenceMap::EventStream {
class Entry;
class Manager;
enum class Type : int;
}

namespace GameCore::Cache::PlayerReligion::EventStream {
class Entry;
class Manager;
enum class Type : int;
}

namespace GameCore::Cache::PlayerResources::EventStream {
class Entry;
class Manager;
enum class Type : int;
}

namespace GameCore::Cache::PlayerStats::EventStream {
class Entry;
class Manager;
enum class Type : int;
}

namespace GameCore::Cache::PlayerTechs::EventStream {
class Entry;
class Manager;
enum class Type : int;
}

namespace GameCore::Cache::PlayerTrade::EventStream {
class Entry;
class Manager;
enum class Type : int;
}

namespace GameCore::Cache::PlayerTreasury::EventStream {
class Entry;
class Manager;
enum class Type : int;
}

namespace GameCore::Cache::PlayerWMDs::EventStream {
class Entry;
class Manager;
enum class Type : int;
}

namespace GameCore::Cache::Quests {
class Manager;
}

namespace GameCore::Cache::System::EventStream {
class EntryStatus;
class IComponentManager;
using EntryStatusList = eastl::list<EntryStatus, eastl::allocator>;
}

namespace GameCore::Cache::Trade {
class Manager;
struct MovementNodeArray;
}

namespace GameCore::Cache::Unit {
class Ability;
class Archaeology;
class Experience;
class GreatPerson;
class Instance;
struct Manager;
class MovementNode;
class MovementNodeArray;
class MovementObstacles;
class RockBand;
class Trade;
struct CombatTypesArray;
using PlotList = GameCore::Unit::Movement::PlotList;
struct PlotListWithTurns;
}

namespace GameCore::Cache::Unit::EventStream {
class Entry;
class Manager;
enum class Command : int;
enum class Type : int;
}

namespace GameCore::Cache::UnitAbility::EventStream {
class Entry;
class Manager;
enum class Type : int;
}

namespace GameCore::Cache::UnitArchaeology::EventStream {
class Manager;
enum class Type : int;
struct Entry;
}

namespace GameCore::Cache::UnitExperience::EventStream {
class Entry;
class Manager;
enum class Type : int;
}

namespace GameCore::Cache::UnitGreatPerson::EventStream {
class Entry;
class Manager;
enum class Type : int;
}

namespace GameCore::Cache::UnitRockBand::EventStream {
class Entry;
class Manager;
enum class Type : int;
}

namespace GameCore::Cache::UnitTrade::EventStream {
class Entry;
class Manager;
enum class Type : int;
}

namespace GameCore::City {
class Advisor;
struct BuildQueue;
struct BuildQueueNode;
class BuildQueueType;
class BuildingName;
class BuildingYieldModifier;
struct Buildings;
class CInstance;
struct CManager;
struct Citizens;
struct CityIdentityPressure;
class CityReligiousPressure;
struct Combat;
struct CulturalIdentity;
struct Culture;
struct Districts;
class DynamicAdjacencyBonus;
struct EventManager;
class ExtraGreatWorkSlots;
class FeatureAppealModifier;
class FeatureOverride;
struct FreePowerSource;
struct GeneratedPowerSource;
struct Gold;
class GovernorIdentityPressure;
struct GreatWorkBuilding;
class GreatWorkIdentityPressure;
struct Growth;
class HappinessModifiers;
class IInitializationParameters;
class IInstance;
class ImprovementValidTerrain;
class InitializationParameters;
struct Instance;
class Manager;
struct Placement;
class PlayerIdentityPresence;
class PlayerTotalIdentityPressure;
struct Power;
struct Religion;
class ReligionInCity;
struct RequiredPowerSource;
struct Resources;
struct TemporaryPowerSource;
class TerrainClassYieldImprovementModifiers;
class TerrainModifiers;
struct Trade;
struct TurnManager;
class WonderIdentityPressure;
class WonderYieldModifier;
class YieldChangeFromFeatures;
class YieldPerTerrainType;
enum class ReligiousFollowerChangeReason : int;
enum class TemplateType : int;
struct BuildingNameArray;
struct BuildingYieldModifierArray;
struct CityReligiousPressureList;
struct DistrictBuildingProductionModifierList;
struct ExtraGreatWorkSlotsArray;
struct FeatureAppealModifierArray;
struct FeatureOverrideList;
struct FreePowerSourceList;
struct GeneratedPowerSourceList;
struct GreatWorkBuildingArray;
struct GreatWorkSlotArray;
struct GreatWorkYieldModifierList;
using ReligionInCityList = ::Types::Vector<ReligionInCity, ::Types::LinearAlloc::DefaultInline<ReligionInCity, 7, 51, 0>>;
struct RequiredPowerSourceList;
struct TemporaryPowerSourceList;
struct TourismModifierList;
struct WonderYieldModifierArray;
struct YieldChangeFromFeaturesArray;
}

namespace GameCore::City::Commands {
class BaseHandler;
struct Command;
class Destroy;
struct ManageCitizen;
struct Manager;
class NameCity;
class Purchase;
struct RangeAttack;
struct SetFocus;
struct SwapTileOwner;
class WMDStrike;
struct Request;
using ResultsType = ::Data::TypedVariantMap;
}

namespace GameCore::City::Commands::Parameters {
enum class ParameterTypes : int;
}

namespace GameCore::City::Commands::Results {
enum class ModifierTypes : int;
enum class ResultsTypes : int;
}

namespace GameCore::City::Commands::Types {
enum class TypeHash : int;
}

namespace GameCore::City::Commands::XP1 {
class Destroy;
class Purchase;
}

namespace GameCore::City::Commands::XP2 {
class Purchase;
}

namespace GameCore::City::Operations {
struct BaseHandler;
class Build;
struct Manager;
struct Operation;
struct Request;
using ResultsType = ::Data::TypedVariantMap;
}

namespace GameCore::City::Operations::Parameters {
enum class ParameterTypes : int;
}

namespace GameCore::City::Operations::Results {
enum class ModifierTypes : int;
enum class ResultsTypes : int;
}

namespace GameCore::City::Operations::Types {
enum class TypeHash : int;
}

namespace GameCore::City::Operations::XP2 {
class Build;
}

namespace GameCore::City::Reflection {
class Constants1;
class Variants1;
}

namespace GameCore::CityCulturalIdentity::Reflection {
class CityIdentityPressure;
class GovernorIdentityPressure;
class GreatWorkIdentityPressure;
class PlayerIdentityPresence;
}

namespace GameCore::CityCulture::Reflection {
class Variants1;
struct Constants1;
}

namespace GameCore::CityGrowth::Reflection {
class Variants1;
struct Constants1;
}

namespace GameCore::CityPower::Reflection {
class FreePowerSource1;
class GeneratedPowerSource1;
class RequiredPowerSource1;
class TemporaryPowerSource1;
class Variants1;
}

namespace GameCore::CityReligion::Reflection {
class CityReligiousPressure;
class ReligionInCity1;
class Variants1;
}

namespace GameCore::CityTrade::Reflection {
class CityRouteInfo1;
struct Variants1;
}

namespace GameCore::Combat {
struct Manager;
struct Member;
struct Results;
enum class CHECK_OPTIONS : int;
enum class CaptureResultTypes : int;
enum class CombatMemberTypes : int;
}

namespace GameCore::Configuration {
class MapParameterID;
struct Utility;
enum class GameModeTypes : int;
enum class MapSourceTypes : int;
}

namespace GameCore::Configuration::Game {
struct Instance;
struct PlayerIDList;
struct PlayerInstanceList;
struct PlayerList;
}

namespace GameCore::Configuration::Map {
struct Instance;
}

namespace GameCore::Configuration::Player {
struct Instance;
}

namespace GameCore::ConfigurationEvents {
enum class EventSubTypes : int;
enum class EventTypes : int;
}

namespace GameCore::Congress {
struct Discussion;
struct Manager;
struct Policy;
struct Resolution;
class ResolutionBuildingTarget;
class ResolutionDistrictTarget;
class ResolutionFeatureTarget;
class ResolutionGovernmentTarget;
class ResolutionGovernorTarget;
class ResolutionGreatPersonClassTarget;
class ResolutionGreatWorkObjectTarget;
class ResolutionMinorCivBonusTarget;
class ResolutionPlayerTarget;
class ResolutionPolicyTarget;
class ResolutionProjectTarget;
class ResolutionReligionTarget;
class ResolutionResourceTarget;
struct ResolutionTarget;
class ResolutionUnitOperationTarget;
class ResolutionUnitPromotionTarget;
class ResolutionYieldTarget;
enum class CongressPolicyTypes : int;
}

namespace GameCore::Congress::Reflection {
class Constants1;
}

namespace GameCore::Context {
class Achievements;
class Globals;
struct Instance;
using PlayerIntArray = ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>;
}

namespace GameCore::Context::Component {
enum class InstanceTypes : int;
}

namespace GameCore::Definition {
template<class> struct DefinitionReferenceCollection;
class Adjacency_YieldChange;
class Adjacency_YieldChangeCollectionBuilder;
class Adjacency_YieldChangeDistrictReferencePropertyBuilder;
class Adjacency_YieldChangeFeatureReferencePropertyBuilder;
class Adjacency_YieldChangeImprovementReferencePropertyBuilder;
class Adjacency_YieldChangeObsoleteCivicReferencePropertyBuilder;
class Adjacency_YieldChangeObsoleteTechReferencePropertyBuilder;
class Adjacency_YieldChangePrereqCivicReferencePropertyBuilder;
class Adjacency_YieldChangePrereqTechReferencePropertyBuilder;
class Adjacency_YieldChangeTerrainReferencePropertyBuilder;
class Adjacency_YieldChangeYieldTypeReferencePropertyBuilder;
class Adjacent_AppealYieldChange;
class Adjacent_AppealYieldChangeCollectionBuilder;
class Adjacent_AppealYieldChangeYieldReferencePropertyBuilder;
class Agenda;
class AgendaCollectionBuilder;
class AgendaFirstExclusionsPropertyBuilder;
class AgendaPreferredLeader;
class AgendaPreferredLeaderCollectionBuilder;
class AgendaPreferredLeaderLeaderReferencePropertyBuilder;
class AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder;
class AgendaRandomAgendaCollectionPropertyBuilder;
class AgendaSecondExclusionsPropertyBuilder;
class AgendaTag;
class AgendaTagCollectionBuilder;
class AgendaTagRandomAgendaCollectionPropertyBuilder;
class AgendaTrait;
class AgendaTraitCollectionBuilder;
class AgendaTraitCollectionPropertyBuilder;
class AiBuildSpecialization;
class AiBuildSpecializationCollectionBuilder;
class AiBuildSpecializationPriorityReferencePropertyBuilder;
class AiBuildSpecializationYieldReferencePropertyBuilder;
class AiEvent;
class AiEventCollectionBuilder;
class AiList;
class AiListCollectionBuilder;
class AiListMaxDifficultyReferencePropertyBuilder;
class AiListMinDifficultyReferencePropertyBuilder;
class AiOperationType;
class AiOperationTypeCollectionBuilder;
class AiScoutUse;
class AiScoutUseCollectionBuilder;
class Alliance;
class AllianceActionCollectionPropertyBuilder;
class AllianceCollectionBuilder;
class AllianceEffect;
class AllianceEffectCollectionBuilder;
class AllowedMove;
class AllowedMoveCollectionBuilder;
class AppealHousingChange;
class AppealHousingChangeCollectionBuilder;
class BarbarianAttackForce;
class BarbarianAttackForceCollectionBuilder;
class BarbarianAttackForceMaxDifficultyReferencePropertyBuilder;
class BarbarianAttackForceMinDifficultyReferencePropertyBuilder;
class BarbarianTribe;
class BarbarianTribeAttackCollectionPropertyBuilder;
class BarbarianTribeCollectionBuilder;
class BarbarianTribeForce;
class BarbarianTribeForceCollectionBuilder;
class BarbarianTribeName;
class BarbarianTribeNameAttackCollectionPropertyBuilder;
class BarbarianTribeNameCollectionBuilder;
class BarbarianTribeNameTribeTypeReferencePropertyBuilder;
class BarbarianTribeRequiredResourceReferencePropertyBuilder;
class BarbarianTribeTribeNamesPropertyBuilder;
class BarbarianTribe_ExtraUnit;
class BarbarianTribe_ExtraUnitCollectionBuilder;
class BarbarianTribe_MapCondition;
class BarbarianTribe_MapConditionCollectionBuilder;
class BarbarianTribe_MapConditionMapConditionSetTypeReferencePropertyBuilder;
class BarbarianTribe_MapConditionSet;
class BarbarianTribe_MapConditionSetCollectionBuilder;
class BarbarianTribe_MapConditionSetTribeTypeReferencePropertyBuilder;
class BarbarianTribe_UnitCondition;
class BarbarianTribe_UnitConditionCollectionBuilder;
class BehaviorTree;
class BehaviorTreeCollectionBuilder;
class BehaviorTreeTriggerCollectionPropertyBuilder;
class Belief;
class BeliefBeliefClassTypeReferencePropertyBuilder;
class BeliefClass;
class BeliefClassCollectionBuilder;
class BeliefCollectionBuilder;
class BonusMinorStartingUnit;
class BonusMinorStartingUnitCollectionBuilder;
class BonusMinorStartingUnitDifficultyReferencePropertyBuilder;
class BonusMinorStartingUnitEraReferencePropertyBuilder;
class BonusMinorStartingUnitUnitReferencePropertyBuilder;
struct Boost;
class BoostBoostReferencePropertyBuilder;
class BoostBoostingCivicReferencePropertyBuilder;
class BoostBoostingTechReferencePropertyBuilder;
class BoostBuildingReferencePropertyBuilder;
class BoostCivicReferencePropertyBuilder;
class BoostCollectionBuilder;
class BoostDistrictReferencePropertyBuilder;
class BoostGovernmentTierReferencePropertyBuilder;
class BoostHandler;
class BoostHandlerBoostTypeReferencePropertyBuilder;
class BoostHandlerCollectionBuilder;
class BoostImprovementReferencePropertyBuilder;
class BoostName;
class BoostNameCollectionBuilder;
class BoostResourceReferencePropertyBuilder;
class BoostTechnologyReferencePropertyBuilder;
class BoostUnit1ReferencePropertyBuilder;
class BoostUnit2ReferencePropertyBuilder;
class Building;
class BuildingAdjacentDistrictReferencePropertyBuilder;
class BuildingAdjacentImprovementReferencePropertyBuilder;
class BuildingAdjacentResourceReferencePropertyBuilder;
class BuildingCitizenYieldChangesReferencePropertyBuilder;
class BuildingCityAdjacentTerrainReferencePropertyBuilder;
class BuildingCollectionBuilder;
class BuildingCondition;
class BuildingConditionBuildingReferencePropertyBuilder;
class BuildingConditionCollectionBuilder;
class BuildingDependentBuildingCollectionPropertyBuilder;
class BuildingGreatPersonPointsReferencePropertyBuilder;
class BuildingGreatWorkCollectionPropertyBuilder;
class BuildingMutuallyExclusiveBuildingReferencePropertyBuilder;
class BuildingPrereq;
class BuildingPrereqBuildingCollectionPropertyBuilder;
class BuildingPrereqBuildingReferencePropertyBuilder;
class BuildingPrereqCivicReferencePropertyBuilder;
class BuildingPrereqCollectionBuilder;
class BuildingPrereqDistrictReferencePropertyBuilder;
class BuildingPrereqPrereqBuildingReferencePropertyBuilder;
class BuildingPrereqTechReferencePropertyBuilder;
class BuildingPurchaseYieldReferencePropertyBuilder;
class BuildingReplace;
class BuildingReplaceBaseBuildingReferencePropertyBuilder;
class BuildingReplaceCollectionBuilder;
class BuildingReplaceReplacementBuildingReferencePropertyBuilder;
class BuildingReplacedByCollectionPropertyBuilder;
class BuildingReplacesCollectionPropertyBuilder;
class BuildingRequiredFeaturesPropertyBuilder;
class BuildingStartingBuildingCollectionPropertyBuilder;
class BuildingTraitReferencePropertyBuilder;
class BuildingUnitsPermittedCollectionPropertyBuilder;
class BuildingValidFeaturesPropertyBuilder;
class BuildingValidTerrainsPropertyBuilder;
class BuildingYieldChangesPropertyBuilder;
class BuildingYieldDistrictCopyReferencePropertyBuilder;
class BuildingYieldsPerEraPropertyBuilder;
class Building_BuildChargeProduction;
class Building_BuildChargeProductionCollectionBuilder;
class Building_CitizenYieldChange;
class Building_CitizenYieldChangeCollectionBuilder;
class Building_CitizenYieldChangeYieldReferencePropertyBuilder;
class Building_GreatPersonPoint;
class Building_GreatPersonPointBuildingReferencePropertyBuilder;
class Building_GreatPersonPointCollectionBuilder;
class Building_GreatPersonPointGreatPersonClassReferencePropertyBuilder;
class Building_GreatWork;
class Building_GreatWorkCollectionBuilder;
class Building_GreatWorkValidObjectTypesPropertyBuilder;
class Building_ResourceCost;
class Building_ResourceCostBuildingReferencePropertyBuilder;
class Building_ResourceCostCollectionBuilder;
class Building_ResourceCostResourceReferencePropertyBuilder;
class Building_TourismBomb_XP2;
class Building_TourismBomb_XP2BuildingReferencePropertyBuilder;
class Building_TourismBomb_XP2CollectionBuilder;
struct Building_XP2;
class Building_XP2BuildingReferencePropertyBuilder;
class Building_XP2CollectionBuilder;
class Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder;
class Building_YieldChange;
class Building_YieldChangeBonusWithPower;
class Building_YieldChangeBonusWithPowerCollectionBuilder;
class Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder;
class Building_YieldChangeCollectionBuilder;
class Building_YieldChangeYieldReferencePropertyBuilder;
class Building_YieldDistrictCopy;
class Building_YieldDistrictCopyBuildingReferencePropertyBuilder;
class Building_YieldDistrictCopyCollectionBuilder;
class Building_YieldDistrictCopyNewYieldTypeReferencePropertyBuilder;
class Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder;
class Building_YieldPerEra;
class Building_YieldPerEraCollectionBuilder;
class Calendar;
class CalendarCollectionBuilder;
class CityEvent;
class CityEventCollectionBuilder;
class CityName;
class CityNameCollectionBuilder;
struct Civic;
class CivicBoostCollectionRefPropertyBuilder;
class CivicBuildingCollectionReferencePropertyBuilder;
class CivicCollectionBuilder;
class CivicDistrictCollectionReferencePropertyBuilder;
class CivicEraReferencePropertyBuilder;
class CivicGovernmentCollectionPropertyBuilder;
class CivicImprovementTourismCollectionPropertyBuilder;
class CivicMandatoryObsoleteCivicCollectionPropertyBuilder;
class CivicObsoleteCivicCollectionPropertyBuilder;
class CivicPolicyCollectionPropertyBuilder;
class CivicPrereq;
class CivicPrereqCivicCollectionPropertyBuilder;
class CivicPrereqCivicReferencePropertyBuilder;
class CivicPrereqCollectionBuilder;
class CivicPrereqPrereqCivicReferencePropertyBuilder;
class CivicRandomCost;
class CivicRandomCostCivicReferencePropertyBuilder;
class CivicRandomCostCollectionBuilder;
class CivicStartingCivicCollectionPropertyBuilder;
class CivicUnitCollectionPropertyBuilder;
class Civic_XP2;
class Civic_XP2CollectionBuilder;
class Civilization;
class CivilizationCitizenName;
class CivilizationCitizenNameCollectionBuilder;
class CivilizationCitizenNameCollectionPropertyBuilder;
class CivilizationCityNameCollectionPropertyBuilder;
class CivilizationCollectionBuilder;
class CivilizationLeader;
class CivilizationLeaderCollectionBuilder;
class CivilizationLevel;
class CivilizationLevelCollectionBuilder;
class CivilizationLevelDiplomaticStartCollectionPropertyBuilder;
class CivilizationReligionCollectionPropertyBuilder;
class CivilizationStartBiasFeatureCollectionPropertyBuilder;
class CivilizationStartBiasResourceCollectionPropertyBuilder;
class CivilizationStartBiasRiverCollectionPropertyBuilder;
class CivilizationStartBiasTerrainCollectionPropertyBuilder;
class CivilizationTrait;
class CivilizationTraitCollectionBuilder;
class CivilizationTraitCollectionPropertyBuilder;
class CoastalLowland;
class CoastalLowlandCollectionBuilder;
class CommemorationModifiers;
class CommemorationModifiersCollectionBuilder;
class CommemorationType;
class CommemorationTypeCollectionBuilder;
class CommemorationTypeCommemorationCollectionPropertyBuilder;
class CommemorationTypeComplimentCollectionPropertyBuilder;
class CommemorationTypeMaximumGameEraReferencePropertyBuilder;
class CommemorationTypeMinimumGameEraReferencePropertyBuilder;
class ComplimentModifiers;
class ComplimentModifiersCollectionBuilder;
class CongressAiChange;
class CongressAiChangeCollectionBuilder;
class CongressAiChangeDiscussionReferencePropertyBuilder;
class CongressAiChangePseudoYieldReferencePropertyBuilder;
class CongressAiChangeResolutionReferencePropertyBuilder;
class CongressAiChangeYieldReferencePropertyBuilder;
class Continent;
class ContinentCollectionBuilder;
class CorporationName;
class CorporationNameCollectionBuilder;
class DealItem;
class DealItemCollectionBuilder;
class Defeat;
class DefeatCollectionBuilder;
class DefinitionCollectionBuilder;
class DeforestationEffect;
class DeforestationEffectCollectionBuilder;
class DeforestationLevel;
class DeforestationLevelCollectionBuilder;
class Difficulty;
class DifficultyCollectionBuilder;
class DiplomaticAction;
class DiplomaticActionCollectionBuilder;
class DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder;
class DiplomaticActionInitiatorPrereqCivicReferencePropertyBuilder;
class DiplomaticActionInitiatorPrereqTechReferencePropertyBuilder;
class DiplomaticActionTargetPrereqCivicReferencePropertyBuilder;
class DiplomaticActionTargetPrereqTechReferencePropertyBuilder;
class DiplomaticActionValidStatesPropertyBuilder;
class DiplomaticAction_XP1;
class DiplomaticAction_XP1AllianceReferencePropertyBuilder;
class DiplomaticAction_XP1CollectionBuilder;
class DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReferencePropertyBuilder;
class DiplomaticAction_XP2;
class DiplomaticAction_XP2CollectionBuilder;
class DiplomaticStartState;
class DiplomaticStartStateCollectionBuilder;
class DiplomaticStartStateDiplomaticStateReferencePropertyBuilder;
class DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder;
class DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder;
class DiplomaticState;
class DiplomaticStateAction;
class DiplomaticStateActionCollectionBuilder;
class DiplomaticStateActionDiplomaticActionReferencePropertyBuilder;
class DiplomaticStateActionTransitionStateReferencePropertyBuilder;
class DiplomaticStateCollectionBuilder;
class DiplomaticStateTransition;
class DiplomaticStateTransitionActionCollectionPropertyBuilder;
class DiplomaticStateTransitionBaseStateReferencePropertyBuilder;
class DiplomaticStateTransitionCollectionBuilder;
class DiplomaticStateTransitionTransitionStateReferencePropertyBuilder;
class DiplomaticStateTransitionsOutPropertyBuilder;
class DiplomaticStateValidActionsPropertyBuilder;
class DiplomaticTrigger;
class DiplomaticTriggerCollectionBuilder;
class DiplomaticTriggerRequiredStateCollectionPropertyBuilder;
class DiplomaticTriggeredTransition;
class DiplomaticTriggeredTransitionCivLevelReferencePropertyBuilder;
class DiplomaticTriggeredTransitionCollectionBuilder;
class DiplomaticTriggeredTransitionOpponentCivLevelReferencePropertyBuilder;
class DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder;
class DiplomaticTriggeredTransitionTriggerReferencePropertyBuilder;
class DiplomaticTriggers_RequiredState;
class DiplomaticTriggers_RequiredStateCollectionBuilder;
class DiplomaticTriggers_RequiredStateStateReferencePropertyBuilder;
class DiplomaticVisibilitySource;
class DiplomaticVisibilitySourceCollectionBuilder;
class DiplomaticVisibilitySourceGreatPersonIndividualReferencePropertyBuilder;
class DiplomaticVisibilitySourcePrereqTechReferencePropertyBuilder;
class DiplomaticVisibilitySourceTraitReferencePropertyBuilder;
class DiplomaticVisibilitySource_XP1;
class DiplomaticVisibilitySource_XP1CollectionBuilder;
class DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder;
class Discussion;
class DiscussionAiChangeCollectionReferencePropertyBuilder;
class DiscussionCollectionBuilder;
class DiscussionEmergencyReferencePropertyBuilder;
class District;
class DistrictAdjacencyAppealYieldChangesPropertyBuilder;
class DistrictAdjacencyYieldChangesPropertyBuilder;
class DistrictAppealHousingChangeReferencePropertyBuilder;
class DistrictBuildingCollectionReferencePropertyBuilder;
class DistrictCitizenGreatPersonPointsReferencePropertyBuilder;
class DistrictCitizenYieldChangesReferencePropertyBuilder;
class DistrictCollectionBuilder;
class DistrictExclusionReferencePropertyBuilder;
class DistrictGreatPersonPointsReferencePropertyBuilder;
class DistrictMutuallyExclusiveDistrictReferencePropertyBuilder;
class DistrictPrereqCivicReferencePropertyBuilder;
class DistrictPrereqTechReferencePropertyBuilder;
class DistrictProjectCollectionPropertyBuilder;
class DistrictReplace;
class DistrictReplaceBaseDistrictReferencePropertyBuilder;
class DistrictReplaceCollectionBuilder;
class DistrictReplaceReplacementDistrictReferencePropertyBuilder;
class DistrictReplacedByCollectionPropertyBuilder;
class DistrictReplacesCollectionPropertyBuilder;
class DistrictRequiredFeaturesPropertyBuilder;
class DistrictStartingBuildingCollectionPropertyBuilder;
class DistrictTradeRouteYieldChangesPropertyBuilder;
class DistrictTraitReferencePropertyBuilder;
class DistrictValidTerrainsPropertyBuilder;
class District_Adjacency;
class District_AdjacencyCollectionBuilder;
class District_AdjacencyYieldChangeReferencePropertyBuilder;
class District_BuildChargeProduction;
class District_BuildChargeProductionCollectionBuilder;
class District_CitizenGreatPersonPoint;
class District_CitizenGreatPersonPointCollectionBuilder;
class District_CitizenGreatPersonPointDistrictReferencePropertyBuilder;
class District_CitizenGreatPersonPointGreatPersonClassReferencePropertyBuilder;
class District_CitizenYieldChange;
class District_CitizenYieldChangeCollectionBuilder;
class District_CitizenYieldChangeDistrictReferencePropertyBuilder;
class District_CitizenYieldChangeYieldReferencePropertyBuilder;
class District_GreatPersonPoint;
class District_GreatPersonPointCollectionBuilder;
class District_GreatPersonPointDistrictReferencePropertyBuilder;
class District_GreatPersonPointGreatPersonClassReferencePropertyBuilder;
class District_TradeRouteYield;
class District_TradeRouteYieldCollectionBuilder;
class District_TradeRouteYieldDistrictReferencePropertyBuilder;
class District_TradeRouteYieldYieldReferencePropertyBuilder;
class District_XP2;
class District_XP2CollectionBuilder;
class EmergencyAlliance;
class EmergencyAllianceCollectionBuilder;
class EmergencyAllianceEffectsPropertyBuilder;
class EmergencyAllianceEmergencyTextBlockPropertyBuilder;
class EmergencyAllianceGoalTextBlockPropertyBuilder;
class EmergencyAllianceRewardsPropertyBuilder;
class EmergencyAlliance_XP2;
class EmergencyAlliance_XP2CollectionBuilder;
class EmergencyAlliance_XP2DiscussionCollectionReferencePropertyBuilder;
class EmergencyAlliance_XP2EmergencyReferencePropertyBuilder;
class EmergencyAlliance_XP2ScoreSourcesPropertyBuilder;
class EmergencyBuff;
class EmergencyBuffCollectionBuilder;
class EmergencyBuffEmergencyRefPropertyBuilder;
class EmergencyGoalText;
class EmergencyGoalTextCollectionBuilder;
class EmergencyReward;
class EmergencyRewardCollectionBuilder;
class EmergencyScoreSource;
class EmergencyScoreSourceCollectionBuilder;
class EmergencyText;
class EmergencyTextCollectionBuilder;
class Era;
class EraBonusMinorStartingUnitCollectionPropertyBuilder;
class EraCivicCollectionReferencePropertyBuilder;
class EraCollectionBuilder;
class EraMajorStartingUnitCollectionPropertyBuilder;
class EraStartingBuildingCollectionPropertyBuilder;
class EraStartingCivicBoostedCollectionPropertyBuilder;
class EraStartingCivicCollectionPropertyBuilder;
class EraStartingEraCollectionPropertyBuilder;
class EraStartingGovernmentCollectionPropertyBuilder;
class EraStartingTechnologyBoostedCollectionPropertyBuilder;
class EraTechCollectionReferencePropertyBuilder;
class Era_XP1;
class Era_XP1CollectionBuilder;
class Era_XP2;
class Era_XP2CollectionBuilder;
class ExcludedAdjacency;
class ExcludedAdjacencyCollectionBuilder;
class ExcludedAdjacencyTraitReferencePropertyBuilder;
class ExcludedDistrict;
class ExcludedDistrictCollectionBuilder;
class ExcludedDistrictTraitReferencePropertyBuilder;
class ExcludedGreatPersonClass;
class ExcludedGreatPersonClassCollectionBuilder;
class ExcludedGreatPersonClassTraitReferencePropertyBuilder;
class ExclusiveAgenda;
class ExclusiveAgendaAgendaOneReferencePropertyBuilder;
class ExclusiveAgendaAgendaTwoReferencePropertyBuilder;
class ExclusiveAgendaCollectionBuilder;
class FavoredReligion;
class FavoredReligionCollectionBuilder;
struct Feature;
class FeatureAddCivicReferencePropertyBuilder;
class FeatureAdjacentFeaturesPropertyBuilder;
class FeatureAdjacentTerrainsPropertyBuilder;
class FeatureAdjacentYieldsPropertyBuilder;
class FeatureCollectionBuilder;
class FeatureFeatureRemoveCollectionPropertyBuilder;
class FeatureNotAdjacentTerrainsPropertyBuilder;
class FeatureNotNearFeaturesPropertyBuilder;
class FeatureRemoveTechReferencePropertyBuilder;
class FeatureStartBiasFeatureCollectionPropertyBuilder;
class FeatureUnitMovementsPropertyBuilder;
class FeatureValidTerrainsPropertyBuilder;
class FeatureYieldChangesPropertyBuilder;
class Feature_AdjacentYield;
class Feature_AdjacentYieldCollectionBuilder;
class Feature_AdjacentYieldYieldReferencePropertyBuilder;
class Feature_Floodplain;
class Feature_FloodplainCollectionBuilder;
class Feature_Remove;
class Feature_RemoveCollectionBuilder;
class Feature_RemoveFeatureReferencePropertyBuilder;
class Feature_RemoveYieldReferencePropertyBuilder;
class Feature_UnitMovement;
class Feature_UnitMovementCollectionBuilder;
class Feature_XP2;
class Feature_XP2CollectionBuilder;
class Feature_YieldChange;
class Feature_YieldChangeCollectionBuilder;
class Feature_YieldChangeYieldReferencePropertyBuilder;
class Flavor;
class FlavorCollectionBuilder;
struct GameSpeed;
class GameSpeedCollectionBuilder;
class GameSpeedGameSpeedScalingCollectionPropertyBuilder;
class GameSpeedGameSpeedTurnCollectionPropertyBuilder;
class GameSpeed_Duration;
class GameSpeed_DurationCollectionBuilder;
class GameSpeed_Scaling;
class GameSpeed_ScalingCollectionBuilder;
class GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder;
class GameSpeed_Turn;
class GameSpeed_TurnCollectionBuilder;
class GameSpeed_TurnGameSpeedReferencePropertyBuilder;
class GoodyHut;
class GoodyHutCollectionBuilder;
class GoodyHutImprovementReferencePropertyBuilder;
class GoodyHutSubType;
class GoodyHutSubTypeCollectionBuilder;
class GoodyHutSubTypeGoodyHutCollectionPropertyBuilder;
class GoodyHutSubType_XP2;
class GoodyHutSubType_XP2CollectionBuilder;
class Gossip;
class GossipCollectionBuilder;
struct Government;
class GovernmentBonusName;
class GovernmentBonusNameCollectionBuilder;
class GovernmentCollectionBuilder;
class GovernmentGovernmentSlotsReferencePropertyBuilder;
class GovernmentPolicyToUnlockReferencePropertyBuilder;
class GovernmentPrereqCivicReferencePropertyBuilder;
class GovernmentSlot;
class GovernmentSlotCollectionBuilder;
class GovernmentStartingGovernmentCollectionPropertyBuilder;
class GovernmentTier;
class GovernmentTierCollectionBuilder;
class GovernmentTierGovernmentsOfTierPropertyBuilder;
class Government_SlotCount;
class Government_SlotCountCollectionBuilder;
class Government_SlotCountGovernmentReferencePropertyBuilder;
class Government_SlotCountSlotReferencePropertyBuilder;
class Government_XP2;
class Government_XP2CollectionBuilder;
struct Governor;
struct GovernorCannotAssign;
class GovernorCannotAssignCollectionBuilder;
class GovernorCollectionBuilder;
class GovernorModifiers;
class GovernorModifiersCollectionBuilder;
class GovernorPromotion;
class GovernorPromotionCollectionBuilder;
class GovernorPromotionCollectionPropertyBuilder;
class GovernorPromotionCondition;
class GovernorPromotionConditionCollectionBuilder;
class GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder;
class GovernorPromotionGovernorCollectionPropertyBuilder;
class GovernorPromotionModifier;
class GovernorPromotionModifierCollectionBuilder;
class GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder;
class GovernorPromotionPrereq;
class GovernorPromotionPrereqCollectionBuilder;
class GovernorPromotionPrereqGovernorPromotionsPropertyBuilder;
class GovernorPromotionSet;
class GovernorPromotionSetCollectionBuilder;
class GovernorReplace;
class GovernorReplaceBaseGovernorReferencePropertyBuilder;
class GovernorReplaceCollectionBuilder;
class GovernorReplaceReplacementGovernorReferencePropertyBuilder;
class GovernorSecretSocietyCollectionPropertyBuilder;
class Governor_XP2;
class Governor_XP2CollectionBuilder;
class GreatPersonClass;
class GreatPersonClassCollectionBuilder;
class GreatPersonClassDistrictReferencePropertyBuilder;
class GreatPersonClassExclusionReferencePropertyBuilder;
class GreatPersonClassPseudoYieldReferencePropertyBuilder;
class GreatPersonClassUnitReferencePropertyBuilder;
class GreatPersonIndividual;
class GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReferencePropertyBuilder;
class GreatPersonIndividualActionRequiresCompletedDistrictReferencePropertyBuilder;
class GreatPersonIndividualActionRequiresMissingBuildingTypeReferencePropertyBuilder;
class GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReferencePropertyBuilder;
class GreatPersonIndividualCollectionBuilder;
class GreatPersonIndividualEraReferencePropertyBuilder;
class GreatPersonIndividualGreatPersonClassReferencePropertyBuilder;
class GreatPersonIndividualGreatWorkCollectionPropertyBuilder;
class GreatWork;
class GreatWorkBuildingCollectionPropertyBuilder;
class GreatWorkCollectionBuilder;
class GreatWorkEraReferencePropertyBuilder;
class GreatWorkGreatPersonReferencePropertyBuilder;
class GreatWorkGreatWorkObjectReferencePropertyBuilder;
class GreatWorkModifier;
class GreatWorkModifierCollectionBuilder;
class GreatWorkObjectType;
class GreatWorkObjectTypeBuildingCollectionPropertyBuilder;
class GreatWorkObjectTypeCollectionBuilder;
class GreatWorkObjectTypePseudoYieldReferencePropertyBuilder;
class GreatWorkSlotType;
class GreatWorkSlotTypeCollectionBuilder;
class GreatWorkYieldChangesPropertyBuilder;
class GreatWork_ImprovementType;
class GreatWork_ImprovementTypeCollectionBuilder;
class GreatWork_MODE;
class GreatWork_MODECollectionBuilder;
class GreatWork_ValidSubType;
class GreatWork_ValidSubTypeCollectionBuilder;
class GreatWork_ValidSubTypeObjectReferencePropertyBuilder;
class GreatWork_ValidSubTypeSlotReferencePropertyBuilder;
class GreatWork_YieldChange;
class GreatWork_YieldChangeCollectionBuilder;
class GreatWork_YieldChangeYieldReferencePropertyBuilder;
class Happiness;
class HappinessCollectionBuilder;
class Happiness_XP1;
class Happiness_XP1CollectionBuilder;
class HeroClass;
class HeroClassCollectionBuilder;
class HeroClassDiscoveryMinEraReferencePropertyBuilder;
class HeroClassProgression;
class HeroClassProgressionCollectionBuilder;
class HeroClassProgressionHeroClassReferencePropertyBuilder;
class HeroClassUnitCommand;
class HeroClassUnitCommandCollectionBuilder;
class HeroClassUnitCommandHeroClassReferencePropertyBuilder;
class HeroClassUnitCommandUnitCommandReferencePropertyBuilder;
class HeroClassUnitReferencePropertyBuilder;
class IProperties;
class Improvement;
class ImprovementAdjacencyYieldChangesPropertyBuilder;
class ImprovementBonusYieldChangesPropertyBuilder;
class ImprovementCollectionBuilder;
class ImprovementInvalidAdjacentFeaturePropertyBuilder;
class ImprovementPrereqCivicReferencePropertyBuilder;
class ImprovementPrereqTechReferencePropertyBuilder;
class ImprovementTourismCollectionPropertyBuilder;
class ImprovementTraitReferencePropertyBuilder;
class ImprovementValidAdjacentResourcesPropertyBuilder;
class ImprovementValidAdjacentTerrainsPropertyBuilder;
class ImprovementValidBuildUnitsPropertyBuilder;
class ImprovementValidFeaturesPropertyBuilder;
class ImprovementValidResourcesPropertyBuilder;
class ImprovementValidTerrainsPropertyBuilder;
class ImprovementYieldChangesPropertyBuilder;
class ImprovementYieldFromAppealReferencePropertyBuilder;
class Improvement_Adjacency;
class Improvement_AdjacencyCollectionBuilder;
class Improvement_AdjacencyYieldChangeReferencePropertyBuilder;
class Improvement_BonusYieldChange;
class Improvement_BonusYieldChangeCollectionBuilder;
class Improvement_BonusYieldChangeImprovementReferencePropertyBuilder;
class Improvement_BonusYieldChangePrereqCivicReferencePropertyBuilder;
class Improvement_BonusYieldChangePrereqTechReferencePropertyBuilder;
class Improvement_BonusYieldChangeYieldReferencePropertyBuilder;
class Improvement_InvalidAdjacentFeature;
class Improvement_InvalidAdjacentFeatureCollectionBuilder;
class Improvement_InvalidAdjacentFeatureFeatureReferencePropertyBuilder;
class Improvement_InvalidAdjacentFeatureImprovementReferencePropertyBuilder;
class Improvement_MODE;
class Improvement_MODECollectionBuilder;
class Improvement_Tourism;
class Improvement_TourismCollectionBuilder;
class Improvement_TourismImprovementReferencePropertyBuilder;
class Improvement_TourismPrereqCivicReferencePropertyBuilder;
class Improvement_TourismPrereqTechReferencePropertyBuilder;
class Improvement_ValidAdjacentResource;
class Improvement_ValidAdjacentResourceCollectionBuilder;
class Improvement_ValidAdjacentResourceImprovementReferencePropertyBuilder;
class Improvement_ValidAdjacentResourceResourceReferencePropertyBuilder;
class Improvement_ValidAdjacentTerrain;
class Improvement_ValidAdjacentTerrainCollectionBuilder;
class Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder;
class Improvement_ValidAdjacentTerrainTerrainReferencePropertyBuilder;
class Improvement_ValidBuildUnit;
class Improvement_ValidBuildUnitCollectionBuilder;
class Improvement_ValidBuildUnitUnitReferencePropertyBuilder;
class Improvement_ValidFeature;
class Improvement_ValidFeatureCollectionBuilder;
class Improvement_ValidFeatureFeatureReferencePropertyBuilder;
class Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder;
class Improvement_ValidFeaturePrereqTechReferencePropertyBuilder;
class Improvement_ValidResource;
class Improvement_ValidResourceCollectionBuilder;
class Improvement_ValidResourceImprovementReferencePropertyBuilder;
class Improvement_ValidResourceResourceReferencePropertyBuilder;
class Improvement_ValidTerrain;
class Improvement_ValidTerrainCollectionBuilder;
class Improvement_ValidTerrainImprovementReferencePropertyBuilder;
class Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder;
class Improvement_ValidTerrainPrereqTechReferencePropertyBuilder;
class Improvement_ValidTerrainTerrainReferencePropertyBuilder;
struct Improvement_XP2;
class Improvement_XP2CollectionBuilder;
class Improvement_YieldChange;
class Improvement_YieldChangeCollectionBuilder;
class Improvement_YieldChangeImprovementReferencePropertyBuilder;
class Improvement_YieldChangeYieldReferencePropertyBuilder;
class Improvement_YieldsOutsideTerritory;
class Improvement_YieldsOutsideTerritoryCollectionBuilder;
class Kind;
class KindCollectionBuilder;
class Leader;
class LeaderCivilizationCollectionPropertyBuilder;
class LeaderCollectionBuilder;
class LeaderInheritLeaderReferencePropertyBuilder;
class LeaderPreferredAgendaCollectionPropertyBuilder;
class LeaderReligionCollectionPropertyBuilder;
class LeaderTrait;
class LeaderTraitCollectionBuilder;
class LeaderTraitCollectionPropertyBuilder;
class Leader_XP2;
class Leader_XP2CollectionBuilder;
class LoyaltyLevel;
class LoyaltyLevelCollectionBuilder;
class MajorStartingUnit;
class MajorStartingUnitCollectionBuilder;
class MajorStartingUnitDifficultyReferencePropertyBuilder;
class MajorStartingUnitEraReferencePropertyBuilder;
class MajorStartingUnitUnitReferencePropertyBuilder;
class Map;
class MapCollectionBuilder;
class MapGreatPersonClassesReferencePropertyBuilder;
class MapTemperature;
class MapTemperatureCollectionBuilder;
class Map_GreatPersonClass;
class Map_GreatPersonClassCollectionBuilder;
class Map_GreatPersonClassGreatPersonClassReferencePropertyBuilder;
class Map_GreatPersonClassMapSizeReferencePropertyBuilder;
class Map_XP2;
class Map_XP2CollectionBuilder;
class MinorCivBonus;
class MinorCivBonusCollectionBuilder;
class Moment;
class MomentCollectionBuilder;
class MomentCommemorationReferencePropertyBuilder;
class MomentDataType;
class MomentDataTypeCollectionBuilder;
class MomentIllustration;
class MomentIllustrationCollectionBuilder;
class MomentIllustrationType;
class MomentIllustrationTypeCollectionBuilder;
class MomentMaximumGameEraReferencePropertyBuilder;
class MomentMinimumGameEraReferencePropertyBuilder;
class MomentObsoleteEraReferencePropertyBuilder;
class Month;
class MonthCollectionBuilder;
class MutuallyExclusiveBuilding;
class MutuallyExclusiveBuildingBuildingReferencePropertyBuilder;
class MutuallyExclusiveBuildingCollectionBuilder;
class MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder;
class MutuallyExclusiveDistrict;
class MutuallyExclusiveDistrictCollectionBuilder;
class MutuallyExclusiveDistrictDistrictReferencePropertyBuilder;
class MutuallyExclusiveDistrictMutuallyExclusiveDistrictReferencePropertyBuilder;
class NamedDesert;
class NamedDesertCivilization;
class NamedDesertCivilizationCollectionBuilder;
class NamedDesertCivilizationNamedDesertReferencePropertyBuilder;
class NamedDesertCollectionBuilder;
class NamedDesertDesertCivilizationsPropertyBuilder;
class NamedLake;
class NamedLakeCivilization;
class NamedLakeCivilizationCollectionBuilder;
class NamedLakeCivilizationNamedLakeReferencePropertyBuilder;
class NamedLakeCollectionBuilder;
class NamedLakeLakeCivilizationsPropertyBuilder;
class NamedMountain;
class NamedMountainCivilization;
class NamedMountainCivilizationCollectionBuilder;
class NamedMountainCivilizationNamedMountainReferencePropertyBuilder;
class NamedMountainCollectionBuilder;
class NamedMountainMountainCivilizationsPropertyBuilder;
class NamedOcean;
class NamedOceanCivilization;
class NamedOceanCivilizationCollectionBuilder;
class NamedOceanCivilizationNamedOceanReferencePropertyBuilder;
class NamedOceanCollectionBuilder;
class NamedOceanOceanCivilizationsPropertyBuilder;
class NamedRiver;
class NamedRiverCivilization;
class NamedRiverCivilizationCollectionBuilder;
class NamedRiverCivilizationNamedRiverReferencePropertyBuilder;
class NamedRiverCollectionBuilder;
class NamedRiverRiverCivilizationsPropertyBuilder;
class NamedSea;
class NamedSeaCivilization;
class NamedSeaCivilizationCollectionBuilder;
class NamedSeaCivilizationNamedSeaReferencePropertyBuilder;
class NamedSeaCollectionBuilder;
class NamedSeaSeaCivilizationsPropertyBuilder;
class NamedVolcano;
class NamedVolcanoCivilization;
class NamedVolcanoCivilizationCollectionBuilder;
class NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder;
class NamedVolcanoCollectionBuilder;
class NamedVolcanoVolcanoCivilizationsPropertyBuilder;
class NodeDefinition;
class NodeDefinitionCollectionBuilder;
class Notification;
class NotificationCollectionBuilder;
class ObsoletePolicy;
class ObsoletePolicyCollectionBuilder;
class ObsoletePolicyObsoletePolicyReferencePropertyBuilder;
class ObsoletePolicyPolicyReferencePropertyBuilder;
class ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder;
class PlotEvalCondition;
class PlotEvalConditionCollectionBuilder;
class Policy;
class PolicyCollectionBuilder;
class PolicyModifier;
class PolicyModifierCollectionBuilder;
class PolicyPolicyModifiersPropertyBuilder;
class PolicyPrereqCivicReferencePropertyBuilder;
class PolicyPrereqTechReferencePropertyBuilder;
class PolicySlotReferencePropertyBuilder;
class Policy_GovernmentExclusive_XP2;
class Policy_GovernmentExclusive_XP2CollectionBuilder;
class Policy_XP1;
class Policy_XP1CollectionBuilder;
class Policy_XP1MaximumGameEraReferencePropertyBuilder;
class Policy_XP1MinimumGameEraReferencePropertyBuilder;
class PrevailingWind;
class PrevailingWindCollectionBuilder;
struct Project;
class ProjectAntecedantProjectCollectionReferencePropertyBuilder;
class ProjectCollectionBuilder;
class ProjectGreatPersonPointsReferencePropertyBuilder;
class ProjectPrereq;
class ProjectPrereqCivicReferencePropertyBuilder;
class ProjectPrereqCollectionBuilder;
class ProjectPrereqDistrictReferencePropertyBuilder;
class ProjectPrereqPrereqProjectReferencePropertyBuilder;
class ProjectPrereqProjectCollectionReferencePropertyBuilder;
class ProjectPrereqProjectReferencePropertyBuilder;
class ProjectPrereqResourceReferencePropertyBuilder;
class ProjectPrereqTechReferencePropertyBuilder;
class ProjectRequiredBuildingReferencePropertyBuilder;
class ProjectVisualBuildingReferencePropertyBuilder;
class ProjectYieldConversionsCollectionReferencePropertyBuilder;
class Project_BuildingCost;
class Project_BuildingCostCollectionBuilder;
class Project_BuildingCostConsumedBuildingReferencePropertyBuilder;
class Project_BuildingCostProjectReferencePropertyBuilder;
class Project_GreatPersonPoint;
class Project_GreatPersonPointCollectionBuilder;
class Project_GreatPersonPointGreatPersonClassReferencePropertyBuilder;
class Project_GreatPersonPointProjectReferencePropertyBuilder;
class Project_MODE;
class Project_MODECollectionBuilder;
class Project_ResourceCost;
class Project_ResourceCostCollectionBuilder;
class Project_ResourceCostProjectReferencePropertyBuilder;
class Project_ResourceCostResourceReferencePropertyBuilder;
class Project_XP1;
class Project_XP1CollectionBuilder;
class Project_XP2;
class Project_XP2BuildingCostCollectionReferencePropertyBuilder;
class Project_XP2CollectionBuilder;
class Project_XP2CreateBuildingReferencePropertyBuilder;
class Project_XP2EmergencyScoreCollectionReferencePropertyBuilder;
class Project_XP2RequiredBuildingReferencePropertyBuilder;
class Project_YieldConversion;
class Project_YieldConversionCollectionBuilder;
class Project_YieldConversionProjectReferencePropertyBuilder;
class Project_YieldConversionYieldReferencePropertyBuilder;
class PropertyManagerAccessor;
class ProposalBlocker;
class ProposalBlockerCollectionBuilder;
class ProposalType;
class ProposalTypeCollectionBuilder;
class PseudoYield;
class PseudoYieldCollectionBuilder;
class Quest;
class QuestCollectionBuilder;
class RandomAgenda;
class RandomAgendaAgendaReferencePropertyBuilder;
class RandomAgendaCivicTag;
class RandomAgendaCivicTagCollectionBuilder;
class RandomAgendaCollectionBuilder;
class RandomAgendaEraTag;
class RandomAgendaEraTagCollectionBuilder;
class RandomAgendaForCivic;
class RandomAgendaForCivicAgendaTagCollectionPropertyBuilder;
class RandomAgendaForCivicCivicReferencePropertyBuilder;
class RandomAgendaForCivicCollectionBuilder;
class RandomAgendaForCivicVisibilityReferencePropertyBuilder;
class RandomAgendaInEra;
class RandomAgendaInEraAgendaTagCollectionPropertyBuilder;
class RandomAgendaInEraCollectionBuilder;
class RandomAgendaInEraEraReferencePropertyBuilder;
class RandomAgendaInEraVisibilityReferencePropertyBuilder;
class RandomAgendaLeaderCollectionPropertyBuilder;
class RandomAgenda_XP2;
class RandomAgenda_XP2AgendaReferencePropertyBuilder;
class RandomAgenda_XP2CollectionBuilder;
class RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder;
class RandomEvent;
class RandomEventCollectionBuilder;
class RandomEventDamageCollectionPropertyBuilder;
class RandomEventFrequencyCollectionPropertyBuilder;
class RandomEventNaturalWonderReferencePropertyBuilder;
class RandomEventPillagedImprovementCollectionPropertyBuilder;
class RandomEventTerrainCollectionPropertyBuilder;
class RandomEventYieldCollectionPropertyBuilder;
class RandomEvent_Damage;
class RandomEvent_DamageCollectionBuilder;
class RandomEvent_DamageRandomEventReferencePropertyBuilder;
class RandomEvent_DamagedUnit;
class RandomEvent_DamagedUnitCollectionBuilder;
class RandomEvent_Feature;
class RandomEvent_FeatureCollectionBuilder;
class RandomEvent_Frequency;
class RandomEvent_FrequencyCollectionBuilder;
class RandomEvent_ImprovementPlacement;
class RandomEvent_ImprovementPlacementCollectionBuilder;
class RandomEvent_Notification;
class RandomEvent_NotificationCollectionBuilder;
class RandomEvent_PillagedBuilding;
class RandomEvent_PillagedBuildingCollectionBuilder;
class RandomEvent_PillagedDistrict;
class RandomEvent_PillagedDistrictCollectionBuilder;
class RandomEvent_PillagedImprovement;
class RandomEvent_PillagedImprovementCollectionBuilder;
class RandomEvent_Terrain;
class RandomEvent_TerrainCollectionBuilder;
class RandomEvent_Yield;
class RandomEvent_YieldCollectionBuilder;
class RealismSetting;
class RealismSettingCollectionBuilder;
class Religion;
class ReligionCollectionBuilder;
class Repository;
struct Resolution;
class ResolutionAiChangeCollectionReferencePropertyBuilder;
class ResolutionCollectionBuilder;
class ResolutionEffect;
class ResolutionEffectCollectionBuilder;
class ResolutionEffectsPropertyBuilder;
struct Resource;
class ResourceCollectionBuilder;
class ResourceCorporation;
class ResourceCorporationCollectionBuilder;
class ResourceHarvestsPropertyBuilder;
class ResourceImprovementAdjacentResourceCollectionPropertyBuilder;
class ResourceImprovementCollectionPropertyBuilder;
class ResourceIndustry;
class ResourceIndustryCollectionBuilder;
class ResourcePrereqCivicReferencePropertyBuilder;
class ResourcePrereqTechReferencePropertyBuilder;
class ResourceResourceProjectCollectionPropertyBuilder;
class ResourceStartBiasResourceCollectionPropertyBuilder;
class ResourceStrategicUnitCollectionPropertyBuilder;
class ResourceTradeRouteYieldChangesPropertyBuilder;
class ResourceValidTerrainsPropertyBuilder;
class ResourceYieldChangeCollectionPropertyBuilder;
class Resource_Condition;
class Resource_ConditionCollectionBuilder;
class Resource_ConditionResourceReferencePropertyBuilder;
struct Resource_Consumption;
class Resource_ConsumptionCollectionBuilder;
class Resource_ConsumptionResourceReferencePropertyBuilder;
class Resource_ConsumptionTechnologyReferencePropertyBuilder;
class Resource_Distribution;
class Resource_DistributionCollectionBuilder;
class Resource_Harvest;
class Resource_HarvestCollectionBuilder;
class Resource_HarvestPrereqTechReferencePropertyBuilder;
class Resource_HarvestYieldReferencePropertyBuilder;
class Resource_SeaLuxury;
class Resource_SeaLuxuryCollectionBuilder;
class Resource_SeaStrategic;
class Resource_SeaStrategicCollectionBuilder;
class Resource_TradeRouteYield;
class Resource_TradeRouteYieldCollectionBuilder;
class Resource_TradeRouteYieldYieldReferencePropertyBuilder;
struct Resource_ValidFeature;
class Resource_ValidFeatureCollectionBuilder;
class Resource_YieldChange;
class Resource_YieldChangeCollectionBuilder;
class Resource_YieldChangeYieldReferencePropertyBuilder;
struct Route;
class RouteCollectionBuilder;
class RoutePrereqEraReferencePropertyBuilder;
class RouteValidBuildUnitsPropertyBuilder;
struct Route_ResourceCost;
class Route_ResourceCostCollectionBuilder;
class Route_ResourceCostResourceReferencePropertyBuilder;
class Route_ResourceCostRouteReferencePropertyBuilder;
class Route_ValidBuildUnit;
class Route_ValidBuildUnitCollectionBuilder;
class Route_ValidBuildUnitRouteReferencePropertyBuilder;
class Route_ValidBuildUnitUnitReferencePropertyBuilder;
struct Route_XP2;
class Route_XP2CollectionBuilder;
class Route_XP2PrereqTechReferencePropertyBuilder;
class Route_XP2RouteReferencePropertyBuilder;
class SavingType;
class SavingTypeCollectionBuilder;
class ScenarioSpecificCommand;
class ScenarioSpecificCommandCollectionBuilder;
class ScoringCategory;
class ScoringCategoryCollectionBuilder;
class ScoringCategoryScoringLineItemCollectionPropertyBuilder;
struct ScoringLineItem;
class ScoringLineItemCategoryReferencePropertyBuilder;
class ScoringLineItemCollectionBuilder;
class Season;
class SeasonCollectionBuilder;
class SecretSociety;
class SecretSocietyCollectionBuilder;
class SecretSocietyGovernorReferencePropertyBuilder;
class SettlementPreference;
class SettlementPreferenceCollectionBuilder;
class StartBiasFeature;
class StartBiasFeatureCivilizationReferencePropertyBuilder;
class StartBiasFeatureCollectionBuilder;
class StartBiasFeatureFeatureReferencePropertyBuilder;
class StartBiasResource;
class StartBiasResourceCivilizationReferencePropertyBuilder;
class StartBiasResourceCollectionBuilder;
class StartBiasResourceResourceReferencePropertyBuilder;
class StartBiasRiver;
class StartBiasRiverCivilizationReferencePropertyBuilder;
class StartBiasRiverCollectionBuilder;
class StartBiasTerrain;
class StartBiasTerrainCivilizationReferencePropertyBuilder;
class StartBiasTerrainCollectionBuilder;
class StartBiasTerrainTerrainReferencePropertyBuilder;
struct StartEra;
class StartEraCollectionBuilder;
class StartEraEraReferencePropertyBuilder;
class StartEra_XP2;
class StartEra_XP2CollectionBuilder;
class StartingBoostedCivic;
class StartingBoostedCivicCivicReferencePropertyBuilder;
class StartingBoostedCivicCollectionBuilder;
class StartingBoostedCivicEraReferencePropertyBuilder;
class StartingBoostedTechnology;
class StartingBoostedTechnologyCollectionBuilder;
class StartingBoostedTechnologyEraReferencePropertyBuilder;
class StartingBoostedTechnologyTechnologyReferencePropertyBuilder;
class StartingBuilding;
class StartingBuildingBuildingReferencePropertyBuilder;
class StartingBuildingCollectionBuilder;
class StartingBuildingDifficultyReferencePropertyBuilder;
class StartingBuildingDistrictReferencePropertyBuilder;
class StartingBuildingEraReferencePropertyBuilder;
class StartingCivic;
class StartingCivicCivicReferencePropertyBuilder;
class StartingCivicCollectionBuilder;
class StartingCivicEraReferencePropertyBuilder;
class StartingGovernment;
class StartingGovernmentCollectionBuilder;
class StartingGovernmentEraReferencePropertyBuilder;
class StartingGovernmentGovernmentReferencePropertyBuilder;
class Strategy;
class StrategyCollectionBuilder;
class StrategyCondition;
class StrategyConditionCollectionBuilder;
class StrategyConditionCollectionPropertyBuilder;
class StrategyConditionStrategyReferencePropertyBuilder;
class StrategyPriorityCollectionPropertyBuilder;
class StrategyVictoryReferencePropertyBuilder;
class StrategyYieldCollectionPropertyBuilder;
class Strategy_Priority;
class Strategy_PriorityCollectionBuilder;
class Strategy_YieldPriority;
class Strategy_YieldPriorityCollectionBuilder;
class Strategy_YieldPriorityPseudoYieldReferencePropertyBuilder;
class Strategy_YieldPriorityYieldReferencePropertyBuilder;
class TargetType;
class TargetTypeCollectionBuilder;
struct Technology;
class TechnologyBoostCollectionReferencePropertyBuilder;
class TechnologyBuildingCollectionReferencePropertyBuilder;
class TechnologyCollectionBuilder;
class TechnologyDistrictCollectionReferencePropertyBuilder;
class TechnologyEmbarkUnitReferencePropertyBuilder;
class TechnologyEraReferencePropertyBuilder;
class TechnologyImprovementCollectionPropertyBuilder;
class TechnologyImprovementTourismCollectionPropertyBuilder;
class TechnologyMandatoryObsoleteTechCollectionPropertyBuilder;
class TechnologyObsoleteTechCollectionPropertyBuilder;
class TechnologyPolicyCollectionPropertyBuilder;
class TechnologyPrereq;
class TechnologyPrereqCollectionBuilder;
class TechnologyPrereqPrereqTechReferencePropertyBuilder;
class TechnologyPrereqTechCollectionPropertyBuilder;
class TechnologyPrereqTechnologyReferencePropertyBuilder;
class TechnologyProjectCollectionPropertyBuilder;
class TechnologyRandomCost;
class TechnologyRandomCostCollectionBuilder;
class TechnologyRandomCostTechnologyReferencePropertyBuilder;
class TechnologyUnitCollectionPropertyBuilder;
class Technology_XP2;
class Technology_XP2CollectionBuilder;
struct Terrain;
class TerrainClass;
class TerrainClassCollectionBuilder;
class TerrainClassTerrainsPropertyBuilder;
class TerrainCollectionBuilder;
class TerrainImprovementAdjacentTerrainCollectionPropertyBuilder;
class TerrainImprovementCollectionPropertyBuilder;
class TerrainStartBiasTerrainCollectionPropertyBuilder;
class TerrainTerrainClassesPropertyBuilder;
class TerrainValidResourcesPropertyBuilder;
class Terrain_YieldChange;
class Terrain_YieldChangeCollectionBuilder;
class Terrain_YieldChangeYieldReferencePropertyBuilder;
class Trait;
class TraitCollectionBuilder;
class TraitModifier;
class TraitModifierCollectionBuilder;
class TraitModifierCollectionPropertyBuilder;
class TriggeredBehaviorTree;
class TriggeredBehaviorTreeCollectionBuilder;
class TriggeredBehaviorTreeEventReferencePropertyBuilder;
class TriggeredBehaviorTreeTreeReferencePropertyBuilder;
struct TurnPhase;
class TurnPhaseActiveSegmentPropertyBuilder;
class TurnPhaseCollectionBuilder;
class TurnPhaseInactiveSegmentPropertyBuilder;
struct TurnSegment;
class TurnSegmentCollectionBuilder;
class TurnTimer;
class TurnTimerCollectionBuilder;
class Type;
class TypeCollectionBuilder;
class Unit;
class UnitAbility;
class UnitAbilityCollectionBuilder;
class UnitAbilityModifier;
class UnitAbilityModifierCollectionBuilder;
class UnitAbilityUnitAbilityModifierCollectionPropertyBuilder;
class UnitAiInfo;
class UnitAiInfoCollectionBuilder;
class UnitAiInfoCollectionPropertyBuilder;
class UnitAiInfoUnitAiTypeReferencePropertyBuilder;
class UnitAiType;
class UnitAiTypeCollectionBuilder;
class UnitBaseUnitCollectionPropertyBuilder;
class UnitBonusMinorStartingUnitCollectionPropertyBuilder;
class UnitCapture;
class UnitCaptureBecomeUnitReferencePropertyBuilder;
class UnitCaptureCollectionBuilder;
class UnitCaptureCollectionPropertyBuilder;
class UnitCollectionBuilder;
class UnitCommand;
class UnitCommandCollectionBuilder;
class UnitCommandPrereqCivicReferencePropertyBuilder;
class UnitCommandPrereqTechReferencePropertyBuilder;
class UnitMajorStartingUnitCollectionPropertyBuilder;
class UnitMandatoryObsoleteCivicReferencePropertyBuilder;
class UnitMandatoryObsoleteTechReferencePropertyBuilder;
class UnitObsoleteCivicReferencePropertyBuilder;
class UnitObsoleteTechReferencePropertyBuilder;
struct UnitOperation;
class UnitOperationCollectionBuilder;
class UnitOperationPrereqCivicReferencePropertyBuilder;
class UnitOperationPrereqTechReferencePropertyBuilder;
class UnitOperationTargetDistrictReferencePropertyBuilder;
class UnitOperation_XP2;
class UnitOperation_XP2CollectionBuilder;
class UnitPrereqBuildingCollectionPropertyBuilder;
class UnitPrereqCivicReferencePropertyBuilder;
class UnitPrereqDistrictReferencePropertyBuilder;
class UnitPrereqTechReferencePropertyBuilder;
class UnitPromotion;
class UnitPromotionClass;
class UnitPromotionClassCollectionBuilder;
class UnitPromotionClassPromotionCollectionPropertyBuilder;
class UnitPromotionClassReferencePropertyBuilder;
class UnitPromotionClassUnitCollectionPropertyBuilder;
class UnitPromotionCollectionBuilder;
class UnitPromotionPrereq;
class UnitPromotionPrereqCollectionBuilder;
class UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder;
class UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder;
class UnitPromotionPrereqUnitPromotionReferencePropertyBuilder;
class UnitPromotionPromotionClassReferencePropertyBuilder;
class UnitPseudoYieldReferencePropertyBuilder;
class UnitReplace;
class UnitReplaceBaseUnitReferencePropertyBuilder;
class UnitReplaceCollectionBuilder;
class UnitReplaceReplacementUnitReferencePropertyBuilder;
class UnitReplacedByCollectionPropertyBuilder;
class UnitReplacesCollectionPropertyBuilder;
class UnitRetreat_XP1;
class UnitRetreat_XP1CollectionBuilder;
class UnitStrategicResourceReferencePropertyBuilder;
class UnitTraitReferencePropertyBuilder;
class UnitUpgrade;
class UnitUpgradeCollectionBuilder;
class UnitUpgradeUnitCollectionPropertyBuilder;
class UnitUpgradeUnitReferencePropertyBuilder;
class UnitUpgradeUpgradeUnitReferencePropertyBuilder;
class UnitYieldReferencePropertyBuilder;
class Unit_BuildingPrereq;
class Unit_BuildingPrereqCollectionBuilder;
class Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder;
class Unit_BuildingPrereqUnitReferencePropertyBuilder;
class Unit_MODE;
class Unit_MODECollectionBuilder;
class Unit_RebellionTag;
class Unit_RebellionTagCollectionBuilder;
class Unit_RockbandResult_XP2;
class Unit_RockbandResult_XP2CollectionBuilder;
class Unit_XP2;
class Unit_XP2CollectionBuilder;
class Unit_XP2ResourceReferencePropertyBuilder;
class Victory;
class VictoryCollectionBuilder;
class Visibility;
class VisibilityCollectionBuilder;
class Visibility_XP2;
class Visibility_XP2CollectionBuilder;
class VotingBlocker;
class VotingBlockerCollectionBuilder;
class WMD;
class WMDCollectionBuilder;
class War;
class WarCollectionBuilder;
class Yield;
class YieldCollectionBuilder;
class YieldFeatureChange_RefsPropertyBuilder;
class YieldImprovementChange_RefsPropertyBuilder;
class YieldResourceChange_RefsPropertyBuilder;
class YieldTerrainChange_RefsPropertyBuilder;
template<class> struct DefinitionCollection;
template<class> struct DefinitionCollectionWithTypeIndex;
using Adjacency_YieldChangeCollection = DefinitionCollection<Adjacency_YieldChange>;
using Adjacent_AppealYieldChangeCollection = DefinitionCollection<Adjacent_AppealYieldChange>;
using Adjacent_AppealYieldChangeReferenceCollection = DefinitionReferenceCollection<Adjacent_AppealYieldChange>;
using AgendaCollection = DefinitionCollectionWithTypeIndex<Agenda>;
using AgendaPreferredLeaderCollection = DefinitionCollection<AgendaPreferredLeader>;
using AgendaPreferredLeaderReferenceCollection = DefinitionReferenceCollection<AgendaPreferredLeader>;
using AgendaReferenceCollection = DefinitionReferenceCollection<Agenda>;
using AgendaTagCollection = DefinitionCollectionWithTypeIndex<AgendaTag>;
using AgendaTagReferenceCollection = DefinitionReferenceCollection<AgendaTag>;
using AgendaTraitCollection = DefinitionCollection<AgendaTrait>;
using AiBuildSpecializationCollection = DefinitionCollection<AiBuildSpecialization>;
using AiEventCollection = DefinitionCollectionWithTypeIndex<AiEvent>;
using AiListCollection = DefinitionCollection<AiList>;
using AiOperationTypeCollection = DefinitionCollectionWithTypeIndex<AiOperationType>;
using AiScoutUseCollection = DefinitionCollectionWithTypeIndex<AiScoutUse>;
using AllianceCollection = DefinitionCollectionWithTypeIndex<Alliance>;
using AllianceEffectCollection = DefinitionCollection<AllianceEffect>;
using AllowedMoveCollection = DefinitionCollectionWithTypeIndex<AllowedMove>;
using AppealHousingChangeCollection = DefinitionCollection<AppealHousingChange>;
using AppealHousingChangeReferenceCollection = DefinitionReferenceCollection<AppealHousingChange>;
using BarbarianAttackForceCollection = DefinitionCollectionWithTypeIndex<BarbarianAttackForce>;
using BarbarianAttackForceReference = const BarbarianAttackForce*;
using BarbarianAttackForceReferenceCollection = DefinitionReferenceCollection<BarbarianAttackForce>;
using BarbarianTribeCollection = DefinitionCollectionWithTypeIndex<BarbarianTribe>;
using BarbarianTribeForceCollection = DefinitionCollection<BarbarianTribeForce>;
using BarbarianTribeNameCollection = DefinitionCollectionWithTypeIndex<BarbarianTribeName>;
using BarbarianTribeNameReferenceCollection = DefinitionReferenceCollection<BarbarianTribeName>;
using BarbarianTribe_ExtraUnitCollection = DefinitionCollection<BarbarianTribe_ExtraUnit>;
using BarbarianTribe_MapConditionCollection = DefinitionCollection<BarbarianTribe_MapCondition>;
using BarbarianTribe_MapConditionSetCollection = DefinitionCollectionWithTypeIndex<BarbarianTribe_MapConditionSet>;
using BarbarianTribe_UnitConditionCollection = DefinitionCollection<BarbarianTribe_UnitCondition>;
using BehaviorTreeCollection = DefinitionCollection<BehaviorTree>;
using BeliefClassCollection = DefinitionCollectionWithTypeIndex<BeliefClass>;
using BeliefCollection = DefinitionCollectionWithTypeIndex<Belief>;
using BonusMinorStartingUnitCollection = DefinitionCollection<BonusMinorStartingUnit>;
using BonusMinorStartingUnitReferenceCollection = DefinitionReferenceCollection<BonusMinorStartingUnit>;
using BoostCollection = DefinitionCollection<Boost>;
using BoostHandlerCollection = DefinitionCollection<BoostHandler>;
using BoostNameCollection = DefinitionCollectionWithTypeIndex<BoostName>;
using BoostReference = const Boost*;
using BoostReferenceCollection = DefinitionReferenceCollection<Boost>;
using BuildingCollection = DefinitionCollectionWithTypeIndex<Building>;
using BuildingConditionCollection = DefinitionCollectionWithTypeIndex<BuildingCondition>;
using BuildingPrereqCollection = DefinitionCollection<BuildingPrereq>;
using BuildingReferenceCollection = DefinitionReferenceCollection<Building>;
using BuildingReplaceCollection = DefinitionCollection<BuildingReplace>;
using BuildingReplaceReferenceCollection = DefinitionReferenceCollection<BuildingReplace>;
using Building_BuildChargeProductionCollection = DefinitionCollection<Building_BuildChargeProduction>;
using Building_CitizenYieldChangeCollection = DefinitionCollection<Building_CitizenYieldChange>;
using Building_CitizenYieldChangeReferenceCollection = DefinitionReferenceCollection<Building_CitizenYieldChange>;
using Building_GreatPersonPointCollection = DefinitionCollection<Building_GreatPersonPoint>;
using Building_GreatPersonPointReferenceCollection = DefinitionReferenceCollection<Building_GreatPersonPoint>;
using Building_GreatWorkCollection = DefinitionCollection<Building_GreatWork>;
using Building_GreatWorkReferenceCollection = DefinitionReferenceCollection<Building_GreatWork>;
using Building_ResourceCostCollection = DefinitionCollection<Building_ResourceCost>;
using Building_TourismBomb_XP2Collection = DefinitionCollectionWithTypeIndex<Building_TourismBomb_XP2>;
using Building_XP2Collection = DefinitionCollectionWithTypeIndex<Building_XP2>;
using Building_YieldChangeBonusWithPowerCollection = DefinitionCollection<Building_YieldChangeBonusWithPower>;
using Building_YieldChangeCollection = DefinitionCollection<Building_YieldChange>;
using Building_YieldChangeReferenceCollection = DefinitionReferenceCollection<Building_YieldChange>;
using Building_YieldDistrictCopyCollection = DefinitionCollection<Building_YieldDistrictCopy>;
using Building_YieldDistrictCopyReferenceCollection = DefinitionReferenceCollection<Building_YieldDistrictCopy>;
using Building_YieldPerEraCollection = DefinitionCollection<Building_YieldPerEra>;
using Building_YieldPerEraReferenceCollection = DefinitionReferenceCollection<Building_YieldPerEra>;
using CalendarCollection = DefinitionCollectionWithTypeIndex<Calendar>;
using CityEventCollection = DefinitionCollectionWithTypeIndex<CityEvent>;
using CityNameCollection = DefinitionCollection<CityName>;
using CityNameReferenceCollection = DefinitionReferenceCollection<CityName>;
using CivicCollection = DefinitionCollectionWithTypeIndex<Civic>;
using CivicPrereqCollection = DefinitionCollection<CivicPrereq>;
using CivicPrereqReferenceCollection = DefinitionReferenceCollection<CivicPrereq>;
using CivicRandomCostCollection = DefinitionCollection<CivicRandomCost>;
using CivicReferenceCollection = DefinitionReferenceCollection<Civic>;
using Civic_XP2Collection = DefinitionCollectionWithTypeIndex<Civic_XP2>;
using CivilizationCitizenNameCollection = DefinitionCollection<CivilizationCitizenName>;
using CivilizationCitizenNameReferenceCollection = DefinitionReferenceCollection<CivilizationCitizenName>;
using CivilizationCollection = DefinitionCollectionWithTypeIndex<Civilization>;
using CivilizationLeaderCollection = DefinitionCollection<CivilizationLeader>;
using CivilizationLevelCollection = DefinitionCollectionWithTypeIndex<CivilizationLevel>;
using CivilizationReferenceCollection = DefinitionReferenceCollection<Civilization>;
using CivilizationTraitCollection = DefinitionCollection<CivilizationTrait>;
using CoastalLowlandCollection = DefinitionCollectionWithTypeIndex<CoastalLowland>;
using CommemorationModifiersCollection = DefinitionCollection<CommemorationModifiers>;
using CommemorationModifiersReferenceCollection = DefinitionReferenceCollection<CommemorationModifiers>;
using CommemorationTypeCollection = DefinitionCollectionWithTypeIndex<CommemorationType>;
using ComplimentModifiersCollection = DefinitionCollection<ComplimentModifiers>;
using ComplimentModifiersReferenceCollection = DefinitionReferenceCollection<ComplimentModifiers>;
using CongressAiChangeCollection = DefinitionCollection<CongressAiChange>;
using CongressAiChangeReferenceCollection = DefinitionReferenceCollection<CongressAiChange>;
using ContinentCollection = DefinitionCollectionWithTypeIndex<Continent>;
using CorporationNameCollection = DefinitionCollection<CorporationName>;
using DealItemCollection = DefinitionCollectionWithTypeIndex<DealItem>;
using DefeatCollection = DefinitionCollectionWithTypeIndex<Defeat>;
using DeforestationEffectCollection = DefinitionCollectionWithTypeIndex<DeforestationEffect>;
using DeforestationLevelCollection = DefinitionCollectionWithTypeIndex<DeforestationLevel>;
using DifficultyCollection = DefinitionCollectionWithTypeIndex<Difficulty>;
using DiplomaticActionCollection = DefinitionCollectionWithTypeIndex<DiplomaticAction>;
using DiplomaticActionReferenceCollection = DefinitionReferenceCollection<DiplomaticAction>;
using DiplomaticAction_XP1Collection = DefinitionCollectionWithTypeIndex<DiplomaticAction_XP1>;
using DiplomaticAction_XP2Collection = DefinitionCollectionWithTypeIndex<DiplomaticAction_XP2>;
using DiplomaticStartStateCollection = DefinitionCollection<DiplomaticStartState>;
using DiplomaticStartStateReferenceCollection = DefinitionReferenceCollection<DiplomaticStartState>;
using DiplomaticStateActionCollection = DefinitionCollection<DiplomaticStateAction>;
using DiplomaticStateActionReferenceCollection = DefinitionReferenceCollection<DiplomaticStateAction>;
using DiplomaticStateCollection = DefinitionCollectionWithTypeIndex<DiplomaticState>;
using DiplomaticStateReferenceCollection = DefinitionReferenceCollection<DiplomaticState>;
using DiplomaticStateTransitionCollection = DefinitionCollection<DiplomaticStateTransition>;
using DiplomaticStateTransitionReferenceCollection = DefinitionReferenceCollection<DiplomaticStateTransition>;
using DiplomaticTriggerCollection = DefinitionCollectionWithTypeIndex<DiplomaticTrigger>;
using DiplomaticTriggeredTransitionCollection = DefinitionCollection<DiplomaticTriggeredTransition>;
using DiplomaticTriggers_RequiredStateCollection = DefinitionCollection<DiplomaticTriggers_RequiredState>;
using DiplomaticVisibilitySourceCollection = DefinitionCollectionWithTypeIndex<DiplomaticVisibilitySource>;
using DiplomaticVisibilitySource_XP1Collection = DefinitionCollectionWithTypeIndex<DiplomaticVisibilitySource_XP1>;
using DiscussionCollection = DefinitionCollectionWithTypeIndex<Discussion>;
using DiscussionReferenceCollection = DefinitionReferenceCollection<Discussion>;
using DistrictCollection = DefinitionCollectionWithTypeIndex<District>;
using DistrictReferenceCollection = DefinitionReferenceCollection<District>;
using DistrictReplaceCollection = DefinitionCollectionWithTypeIndex<DistrictReplace>;
using DistrictReplaceReferenceCollection = DefinitionReferenceCollection<DistrictReplace>;
using District_AdjacencyCollection = DefinitionCollection<District_Adjacency>;
using District_AdjacencyReferenceCollection = DefinitionReferenceCollection<District_Adjacency>;
using District_BuildChargeProductionCollection = DefinitionCollection<District_BuildChargeProduction>;
using District_CitizenGreatPersonPointCollection = DefinitionCollection<District_CitizenGreatPersonPoint>;
using District_CitizenGreatPersonPointReferenceCollection = DefinitionReferenceCollection<District_CitizenGreatPersonPoint>;
using District_CitizenYieldChangeCollection = DefinitionCollection<District_CitizenYieldChange>;
using District_CitizenYieldChangeReferenceCollection = DefinitionReferenceCollection<District_CitizenYieldChange>;
using District_GreatPersonPointCollection = DefinitionCollection<District_GreatPersonPoint>;
using District_GreatPersonPointReferenceCollection = DefinitionReferenceCollection<District_GreatPersonPoint>;
using District_TradeRouteYieldCollection = DefinitionCollection<District_TradeRouteYield>;
using District_TradeRouteYieldReferenceCollection = DefinitionReferenceCollection<District_TradeRouteYield>;
using District_XP2Collection = DefinitionCollectionWithTypeIndex<District_XP2>;
using EmergencyAllianceCollection = DefinitionCollectionWithTypeIndex<EmergencyAlliance>;
using EmergencyAllianceReference = const EmergencyAlliance*;
using EmergencyAlliance_XP2Collection = DefinitionCollectionWithTypeIndex<EmergencyAlliance_XP2>;
using EmergencyBuffCollection = DefinitionCollection<EmergencyBuff>;
using EmergencyBuffReferenceCollection = DefinitionReferenceCollection<EmergencyBuff>;
using EmergencyGoalTextCollection = DefinitionCollectionWithTypeIndex<EmergencyGoalText>;
using EmergencyRewardCollection = DefinitionCollection<EmergencyReward>;
using EmergencyRewardReferenceCollection = DefinitionReferenceCollection<EmergencyReward>;
using EmergencyScoreSourceCollection = DefinitionCollectionWithTypeIndex<EmergencyScoreSource>;
using EmergencyScoreSourceReferenceCollection = DefinitionReferenceCollection<EmergencyScoreSource>;
using EmergencyTextCollection = DefinitionCollectionWithTypeIndex<EmergencyText>;
using EraCollection = DefinitionCollectionWithTypeIndex<Era>;
using Era_XP1Collection = DefinitionCollectionWithTypeIndex<Era_XP1>;
using Era_XP2Collection = DefinitionCollectionWithTypeIndex<Era_XP2>;
using ExcludedAdjacencyCollection = DefinitionCollection<ExcludedAdjacency>;
using ExcludedDistrictCollection = DefinitionCollection<ExcludedDistrict>;
using ExcludedDistrictReferenceCollection = DefinitionReferenceCollection<ExcludedDistrict>;
using ExcludedGreatPersonClassCollection = DefinitionCollection<ExcludedGreatPersonClass>;
using ExcludedGreatPersonClassReferenceCollection = DefinitionReferenceCollection<ExcludedGreatPersonClass>;
using ExclusiveAgendaCollection = DefinitionCollection<ExclusiveAgenda>;
using FavoredReligionCollection = DefinitionCollection<FavoredReligion>;
using FeatureReferenceCollection = DefinitionReferenceCollection<Feature>;
using Feature_AdjacentYieldCollection = DefinitionCollection<Feature_AdjacentYield>;
using Feature_AdjacentYieldReferenceCollection = DefinitionReferenceCollection<Feature_AdjacentYield>;
using Feature_FloodplainCollection = DefinitionCollectionWithTypeIndex<Feature_Floodplain>;
using Feature_RemoveCollection = DefinitionCollection<Feature_Remove>;
using Feature_RemoveReferenceCollection = DefinitionReferenceCollection<Feature_Remove>;
using Feature_UnitMovementCollection = DefinitionCollectionWithTypeIndex<Feature_UnitMovement>;
using Feature_UnitMovementReferenceCollection = DefinitionReferenceCollection<Feature_UnitMovement>;
using Feature_XP2Collection = DefinitionCollectionWithTypeIndex<Feature_XP2>;
using Feature_YieldChangeCollection = DefinitionCollection<Feature_YieldChange>;
using Feature_YieldChangeReferenceCollection = DefinitionReferenceCollection<Feature_YieldChange>;
using FlavorCollection = DefinitionCollectionWithTypeIndex<Flavor>;
using GameSpeedCollection = DefinitionCollectionWithTypeIndex<GameSpeed>;
using GameSpeed_DurationCollection = DefinitionCollection<GameSpeed_Duration>;
using GameSpeed_DurationReferenceCollection = DefinitionReferenceCollection<GameSpeed_Duration>;
using GameSpeed_ScalingCollection = DefinitionCollectionWithTypeIndex<GameSpeed_Scaling>;
using GameSpeed_ScalingReferenceCollection = DefinitionReferenceCollection<GameSpeed_Scaling>;
using GameSpeed_TurnCollection = DefinitionCollection<GameSpeed_Turn>;
using GameSpeed_TurnReferenceCollection = DefinitionReferenceCollection<GameSpeed_Turn>;
using GoodyHutCollection = DefinitionCollectionWithTypeIndex<GoodyHut>;
using GoodyHutSubTypeCollection = DefinitionCollectionWithTypeIndex<GoodyHutSubType>;
using GoodyHutSubTypeReferenceCollection = DefinitionReferenceCollection<GoodyHutSubType>;
using GoodyHutSubType_XP2Collection = DefinitionCollectionWithTypeIndex<GoodyHutSubType_XP2>;
using GossipCollection = DefinitionCollectionWithTypeIndex<Gossip>;
using GovernmentBonusNameCollection = DefinitionCollectionWithTypeIndex<GovernmentBonusName>;
using GovernmentCollection = DefinitionCollectionWithTypeIndex<Government>;
using GovernmentReferenceCollection = DefinitionReferenceCollection<Government>;
using GovernmentSlotCollection = DefinitionCollectionWithTypeIndex<GovernmentSlot>;
using GovernmentTierCollection = DefinitionCollectionWithTypeIndex<GovernmentTier>;
using Government_SlotCountCollection = DefinitionCollection<Government_SlotCount>;
using Government_SlotCountReferenceCollection = DefinitionReferenceCollection<Government_SlotCount>;
using Government_XP2Collection = DefinitionCollectionWithTypeIndex<Government_XP2>;
using GovernorCannotAssignCollection = DefinitionCollectionWithTypeIndex<GovernorCannotAssign>;
using GovernorCollection = DefinitionCollectionWithTypeIndex<Governor>;
using GovernorModifiersCollection = DefinitionCollection<GovernorModifiers>;
using GovernorPromotionCollection = DefinitionCollectionWithTypeIndex<GovernorPromotion>;
using GovernorPromotionConditionCollection = DefinitionCollectionWithTypeIndex<GovernorPromotionCondition>;
using GovernorPromotionModifierCollection = DefinitionCollection<GovernorPromotionModifier>;
using GovernorPromotionPrereqCollection = DefinitionCollection<GovernorPromotionPrereq>;
using GovernorPromotionReferenceCollection = DefinitionReferenceCollection<GovernorPromotion>;
using GovernorPromotionSetCollection = DefinitionCollection<GovernorPromotionSet>;
using GovernorReferenceCollection = DefinitionReferenceCollection<Governor>;
using GovernorReplaceCollection = DefinitionCollection<GovernorReplace>;
using Governor_XP2Collection = DefinitionCollectionWithTypeIndex<Governor_XP2>;
using GreatPersonClassCollection = DefinitionCollectionWithTypeIndex<GreatPersonClass>;
using GreatPersonClassReference = const GreatPersonClass*;
using GreatPersonIndividualCollection = DefinitionCollectionWithTypeIndex<GreatPersonIndividual>;
using GreatPersonIndividualReference = const GreatPersonIndividual*;
using GreatWorkCollection = DefinitionCollectionWithTypeIndex<GreatWork>;
using GreatWorkModifierCollection = DefinitionCollection<GreatWorkModifier>;
using GreatWorkObjectTypeCollection = DefinitionCollectionWithTypeIndex<GreatWorkObjectType>;
using GreatWorkObjectTypeReferenceCollection = DefinitionReferenceCollection<GreatWorkObjectType>;
using GreatWorkReferenceCollection = DefinitionReferenceCollection<GreatWork>;
using GreatWorkSlotTypeCollection = DefinitionCollectionWithTypeIndex<GreatWorkSlotType>;
using GreatWork_ImprovementTypeCollection = DefinitionCollectionWithTypeIndex<GreatWork_ImprovementType>;
using GreatWork_MODECollection = DefinitionCollectionWithTypeIndex<GreatWork_MODE>;
using GreatWork_ValidSubTypeCollection = DefinitionCollection<GreatWork_ValidSubType>;
using GreatWork_YieldChangeCollection = DefinitionCollection<GreatWork_YieldChange>;
using GreatWork_YieldChangeReferenceCollection = DefinitionReferenceCollection<GreatWork_YieldChange>;
using HappinessCollection = DefinitionCollectionWithTypeIndex<Happiness>;
using Happiness_XP1Collection = DefinitionCollectionWithTypeIndex<Happiness_XP1>;
using HeroClassCollection = DefinitionCollectionWithTypeIndex<HeroClass>;
using HeroClassProgressionCollection = DefinitionCollection<HeroClassProgression>;
using HeroClassUnitCommandCollection = DefinitionCollection<HeroClassUnitCommand>;
using ImprovementCollection = DefinitionCollectionWithTypeIndex<Improvement>;
using ImprovementReferenceCollection = DefinitionReferenceCollection<Improvement>;
using Improvement_AdjacencyCollection = DefinitionCollection<Improvement_Adjacency>;
using Improvement_AdjacencyReferenceCollection = DefinitionReferenceCollection<Improvement_Adjacency>;
using Improvement_BonusYieldChangeCollection = DefinitionCollection<Improvement_BonusYieldChange>;
using Improvement_BonusYieldChangeReferenceCollection = DefinitionReferenceCollection<Improvement_BonusYieldChange>;
using Improvement_InvalidAdjacentFeatureCollection = DefinitionCollection<Improvement_InvalidAdjacentFeature>;
using Improvement_InvalidAdjacentFeatureReferenceCollection = DefinitionReferenceCollection<Improvement_InvalidAdjacentFeature>;
using Improvement_MODECollection = DefinitionCollectionWithTypeIndex<Improvement_MODE>;
using Improvement_TourismCollection = DefinitionCollectionWithTypeIndex<Improvement_Tourism>;
using Improvement_TourismReferenceCollection = DefinitionReferenceCollection<Improvement_Tourism>;
using Improvement_ValidAdjacentResourceCollection = DefinitionCollection<Improvement_ValidAdjacentResource>;
using Improvement_ValidAdjacentResourceReferenceCollection = DefinitionReferenceCollection<Improvement_ValidAdjacentResource>;
using Improvement_ValidAdjacentTerrainCollection = DefinitionCollection<Improvement_ValidAdjacentTerrain>;
using Improvement_ValidAdjacentTerrainReferenceCollection = DefinitionReferenceCollection<Improvement_ValidAdjacentTerrain>;
using Improvement_ValidBuildUnitCollection = DefinitionCollection<Improvement_ValidBuildUnit>;
using Improvement_ValidBuildUnitReferenceCollection = DefinitionReferenceCollection<Improvement_ValidBuildUnit>;
using Improvement_ValidFeatureCollection = DefinitionCollection<Improvement_ValidFeature>;
using Improvement_ValidResourceCollection = DefinitionCollection<Improvement_ValidResource>;
using Improvement_ValidResourceReferenceCollection = DefinitionReferenceCollection<Improvement_ValidResource>;
using Improvement_ValidTerrainCollection = DefinitionCollection<Improvement_ValidTerrain>;
using Improvement_ValidTerrainReferenceCollection = DefinitionReferenceCollection<Improvement_ValidTerrain>;
using Improvement_XP2Collection = DefinitionCollectionWithTypeIndex<Improvement_XP2>;
using Improvement_YieldChangeCollection = DefinitionCollection<Improvement_YieldChange>;
using Improvement_YieldChangeReferenceCollection = DefinitionReferenceCollection<Improvement_YieldChange>;
using Improvement_YieldsOutsideTerritoryCollection = DefinitionCollectionWithTypeIndex<Improvement_YieldsOutsideTerritory>;
using KindCollection = DefinitionCollection<Kind>;
using LeaderCollection = DefinitionCollectionWithTypeIndex<Leader>;
using LeaderReferenceCollection = DefinitionReferenceCollection<Leader>;
using LeaderTraitCollection = DefinitionCollection<LeaderTrait>;
using Leader_XP2Collection = DefinitionCollectionWithTypeIndex<Leader_XP2>;
using LoyaltyLevelCollection = DefinitionCollectionWithTypeIndex<LoyaltyLevel>;
using MajorStartingUnitCollection = DefinitionCollection<MajorStartingUnit>;
using MajorStartingUnitReferenceCollection = DefinitionReferenceCollection<MajorStartingUnit>;
using MapCollection = DefinitionCollectionWithTypeIndex<Map>;
using MapTemperatureCollection = DefinitionCollectionWithTypeIndex<MapTemperature>;
using Map_GreatPersonClassCollection = DefinitionCollection<Map_GreatPersonClass>;
using Map_GreatPersonClassReferenceCollection = DefinitionReferenceCollection<Map_GreatPersonClass>;
using Map_XP2Collection = DefinitionCollectionWithTypeIndex<Map_XP2>;
using MinorCivBonusCollection = DefinitionCollectionWithTypeIndex<MinorCivBonus>;
using MomentCollection = DefinitionCollectionWithTypeIndex<Moment>;
using MomentDataTypeCollection = DefinitionCollectionWithTypeIndex<MomentDataType>;
using MomentIllustrationCollection = DefinitionCollection<MomentIllustration>;
using MomentIllustrationTypeCollection = DefinitionCollectionWithTypeIndex<MomentIllustrationType>;
using MonthCollection = DefinitionCollectionWithTypeIndex<Month>;
using MutuallyExclusiveBuildingCollection = DefinitionCollection<MutuallyExclusiveBuilding>;
using MutuallyExclusiveBuildingReferenceCollection = DefinitionReferenceCollection<MutuallyExclusiveBuilding>;
using MutuallyExclusiveDistrictCollection = DefinitionCollection<MutuallyExclusiveDistrict>;
using MutuallyExclusiveDistrictReferenceCollection = DefinitionReferenceCollection<MutuallyExclusiveDistrict>;
using NamedDesertCivilizationCollection = DefinitionCollection<NamedDesertCivilization>;
using NamedDesertCollection = DefinitionCollectionWithTypeIndex<NamedDesert>;
using NamedLakeCivilizationCollection = DefinitionCollection<NamedLakeCivilization>;
using NamedLakeCollection = DefinitionCollectionWithTypeIndex<NamedLake>;
using NamedMountainCivilizationCollection = DefinitionCollection<NamedMountainCivilization>;
using NamedMountainCollection = DefinitionCollectionWithTypeIndex<NamedMountain>;
using NamedOceanCivilizationCollection = DefinitionCollection<NamedOceanCivilization>;
using NamedOceanCollection = DefinitionCollectionWithTypeIndex<NamedOcean>;
using NamedRiverCivilizationCollection = DefinitionCollection<NamedRiverCivilization>;
using NamedRiverCollection = DefinitionCollectionWithTypeIndex<NamedRiver>;
using NamedSeaCivilizationCollection = DefinitionCollection<NamedSeaCivilization>;
using NamedSeaCollection = DefinitionCollectionWithTypeIndex<NamedSea>;
using NamedVolcanoCivilizationCollection = DefinitionCollection<NamedVolcanoCivilization>;
using NamedVolcanoCollection = DefinitionCollectionWithTypeIndex<NamedVolcano>;
using NodeDefinitionCollection = DefinitionCollectionWithTypeIndex<NodeDefinition>;
using NotificationCollection = DefinitionCollectionWithTypeIndex<Notification>;
using ObsoletePolicyCollection = DefinitionCollection<ObsoletePolicy>;
using PlotEvalConditionCollection = DefinitionCollectionWithTypeIndex<PlotEvalCondition>;
using PolicyCollection = DefinitionCollectionWithTypeIndex<Policy>;
using PolicyModifierCollection = DefinitionCollection<PolicyModifier>;
using PolicyModifierReferenceCollection = DefinitionReferenceCollection<PolicyModifier>;
using PolicyReferenceCollection = DefinitionReferenceCollection<Policy>;
using Policy_GovernmentExclusive_XP2Collection = DefinitionCollection<Policy_GovernmentExclusive_XP2>;
using Policy_XP1Collection = DefinitionCollectionWithTypeIndex<Policy_XP1>;
using PrevailingWindCollection = DefinitionCollection<PrevailingWind>;
using ProjectCollection = DefinitionCollectionWithTypeIndex<Project>;
using ProjectPrereqCollection = DefinitionCollection<ProjectPrereq>;
using ProjectPrereqReferenceCollection = DefinitionReferenceCollection<ProjectPrereq>;
using ProjectReferenceCollection = DefinitionReferenceCollection<Project>;
using Project_BuildingCostCollection = DefinitionCollection<Project_BuildingCost>;
using Project_BuildingCostReferenceCollection = DefinitionReferenceCollection<Project_BuildingCost>;
using Project_GreatPersonPointCollection = DefinitionCollection<Project_GreatPersonPoint>;
using Project_GreatPersonPointReferenceCollection = DefinitionReferenceCollection<Project_GreatPersonPoint>;
using Project_MODECollection = DefinitionCollectionWithTypeIndex<Project_MODE>;
using Project_ResourceCostCollection = DefinitionCollection<Project_ResourceCost>;
using Project_XP1Collection = DefinitionCollectionWithTypeIndex<Project_XP1>;
using Project_XP2Collection = DefinitionCollectionWithTypeIndex<Project_XP2>;
using Project_YieldConversionCollection = DefinitionCollection<Project_YieldConversion>;
using Project_YieldConversionReferenceCollection = DefinitionReferenceCollection<Project_YieldConversion>;
using PropertyManager = ::Data::TypedVariantManager;
struct PropertyMap;
using ProposalBlockerCollection = DefinitionCollectionWithTypeIndex<ProposalBlocker>;
using ProposalTypeCollection = DefinitionCollectionWithTypeIndex<ProposalType>;
using PseudoYieldCollection = DefinitionCollectionWithTypeIndex<PseudoYield>;
using QuestCollection = DefinitionCollectionWithTypeIndex<Quest>;
using RandomAgendaCivicTagCollection = DefinitionCollection<RandomAgendaCivicTag>;
using RandomAgendaCollection = DefinitionCollectionWithTypeIndex<RandomAgenda>;
using RandomAgendaEraTagCollection = DefinitionCollection<RandomAgendaEraTag>;
using RandomAgendaForCivicCollection = DefinitionCollectionWithTypeIndex<RandomAgendaForCivic>;
using RandomAgendaInEraCollection = DefinitionCollectionWithTypeIndex<RandomAgendaInEra>;
using RandomAgendaReferenceCollection = DefinitionReferenceCollection<RandomAgenda>;
using RandomAgenda_XP2Collection = DefinitionCollectionWithTypeIndex<RandomAgenda_XP2>;
using RandomEventCollection = DefinitionCollectionWithTypeIndex<RandomEvent>;
using RandomEvent_DamageCollection = DefinitionCollection<RandomEvent_Damage>;
using RandomEvent_DamageReferenceCollection = DefinitionReferenceCollection<RandomEvent_Damage>;
using RandomEvent_DamagedUnitCollection = DefinitionCollection<RandomEvent_DamagedUnit>;
using RandomEvent_FeatureCollection = DefinitionCollection<RandomEvent_Feature>;
using RandomEvent_FrequencyCollection = DefinitionCollection<RandomEvent_Frequency>;
using RandomEvent_FrequencyReferenceCollection = DefinitionReferenceCollection<RandomEvent_Frequency>;
using RandomEvent_ImprovementPlacementCollection = DefinitionCollection<RandomEvent_ImprovementPlacement>;
using RandomEvent_NotificationCollection = DefinitionCollection<RandomEvent_Notification>;
using RandomEvent_PillagedBuildingCollection = DefinitionCollection<RandomEvent_PillagedBuilding>;
using RandomEvent_PillagedDistrictCollection = DefinitionCollection<RandomEvent_PillagedDistrict>;
using RandomEvent_PillagedImprovementCollection = DefinitionCollection<RandomEvent_PillagedImprovement>;
using RandomEvent_PillagedImprovementReferenceCollection = DefinitionReferenceCollection<RandomEvent_PillagedImprovement>;
using RandomEvent_TerrainCollection = DefinitionCollection<RandomEvent_Terrain>;
using RandomEvent_TerrainReferenceCollection = DefinitionReferenceCollection<RandomEvent_Terrain>;
using RandomEvent_YieldCollection = DefinitionCollection<RandomEvent_Yield>;
using RandomEvent_YieldReferenceCollection = DefinitionReferenceCollection<RandomEvent_Yield>;
using RealismSettingCollection = DefinitionCollectionWithTypeIndex<RealismSetting>;
using ReligionCollection = DefinitionCollectionWithTypeIndex<Religion>;
using ReligionReferenceCollection = DefinitionReferenceCollection<Religion>;
using ResolutionCollection = DefinitionCollectionWithTypeIndex<Resolution>;
using ResolutionEffectCollection = DefinitionCollection<ResolutionEffect>;
using ResolutionEffectReferenceCollection = DefinitionReferenceCollection<ResolutionEffect>;
using ResourceCorporationCollection = DefinitionCollectionWithTypeIndex<ResourceCorporation>;
using ResourceIndustryCollection = DefinitionCollectionWithTypeIndex<ResourceIndustry>;
using ResourceReferenceCollection = DefinitionReferenceCollection<Resource>;
using Resource_ConditionCollection = DefinitionCollectionWithTypeIndex<Resource_Condition>;
using Resource_ConsumptionCollection = DefinitionCollectionWithTypeIndex<Resource_Consumption>;
using Resource_DistributionCollection = DefinitionCollection<Resource_Distribution>;
using Resource_HarvestCollection = DefinitionCollection<Resource_Harvest>;
using Resource_HarvestReferenceCollection = DefinitionReferenceCollection<Resource_Harvest>;
using Resource_SeaLuxuryCollection = DefinitionCollection<Resource_SeaLuxury>;
using Resource_SeaStrategicCollection = DefinitionCollection<Resource_SeaStrategic>;
using Resource_TradeRouteYieldCollection = DefinitionCollection<Resource_TradeRouteYield>;
using Resource_TradeRouteYieldReferenceCollection = DefinitionReferenceCollection<Resource_TradeRouteYield>;
using Resource_ValidFeatureCollection = DefinitionCollection<Resource_ValidFeature>;
using Resource_YieldChangeCollection = DefinitionCollection<Resource_YieldChange>;
using Resource_YieldChangeReferenceCollection = DefinitionReferenceCollection<Resource_YieldChange>;
using RouteCollection = DefinitionCollectionWithTypeIndex<Route>;
using Route_ResourceCostCollection = DefinitionCollection<Route_ResourceCost>;
using Route_ValidBuildUnitCollection = DefinitionCollection<Route_ValidBuildUnit>;
using Route_ValidBuildUnitReferenceCollection = DefinitionReferenceCollection<Route_ValidBuildUnit>;
using Route_XP2Collection = DefinitionCollectionWithTypeIndex<Route_XP2>;
using SavingTypeCollection = DefinitionCollectionWithTypeIndex<SavingType>;
using ScenarioSpecificCommandCollection = DefinitionCollection<ScenarioSpecificCommand>;
using ScoringCategoryCollection = DefinitionCollectionWithTypeIndex<ScoringCategory>;
using ScoringLineItemCollection = DefinitionCollectionWithTypeIndex<ScoringLineItem>;
using ScoringLineItemReferenceCollection = DefinitionReferenceCollection<ScoringLineItem>;
using SeasonCollection = DefinitionCollectionWithTypeIndex<Season>;
using SecretSocietyCollection = DefinitionCollectionWithTypeIndex<SecretSociety>;
using SecretSocietyReferenceCollection = DefinitionReferenceCollection<SecretSociety>;
using SettlementPreferenceCollection = DefinitionCollectionWithTypeIndex<SettlementPreference>;
using StartBiasFeatureCollection = DefinitionCollection<StartBiasFeature>;
using StartBiasFeatureReferenceCollection = DefinitionReferenceCollection<StartBiasFeature>;
using StartBiasResourceCollection = DefinitionCollection<StartBiasResource>;
using StartBiasResourceReferenceCollection = DefinitionReferenceCollection<StartBiasResource>;
using StartBiasRiverCollection = DefinitionCollectionWithTypeIndex<StartBiasRiver>;
using StartBiasRiverReferenceCollection = DefinitionReferenceCollection<StartBiasRiver>;
using StartBiasTerrainCollection = DefinitionCollection<StartBiasTerrain>;
using StartBiasTerrainReferenceCollection = DefinitionReferenceCollection<StartBiasTerrain>;
using StartEraCollection = DefinitionCollectionWithTypeIndex<StartEra>;
using StartEraReferenceCollection = DefinitionReferenceCollection<StartEra>;
using StartEra_XP2Collection = DefinitionCollectionWithTypeIndex<StartEra_XP2>;
using StartingBoostedCivicCollection = DefinitionCollection<StartingBoostedCivic>;
using StartingBoostedCivicReferenceCollection = DefinitionReferenceCollection<StartingBoostedCivic>;
using StartingBoostedTechnologyCollection = DefinitionCollection<StartingBoostedTechnology>;
using StartingBoostedTechnologyReferenceCollection = DefinitionReferenceCollection<StartingBoostedTechnology>;
using StartingBuildingCollection = DefinitionCollection<StartingBuilding>;
using StartingBuildingReferenceCollection = DefinitionReferenceCollection<StartingBuilding>;
using StartingCivicCollection = DefinitionCollection<StartingCivic>;
using StartingCivicReferenceCollection = DefinitionReferenceCollection<StartingCivic>;
using StartingGovernmentCollection = DefinitionCollection<StartingGovernment>;
using StartingGovernmentReferenceCollection = DefinitionReferenceCollection<StartingGovernment>;
using StrategyCollection = DefinitionCollectionWithTypeIndex<Strategy>;
using StrategyConditionCollection = DefinitionCollection<StrategyCondition>;
using StrategyConditionReferenceCollection = DefinitionReferenceCollection<StrategyCondition>;
using Strategy_PriorityCollection = DefinitionCollection<Strategy_Priority>;
using Strategy_PriorityReferenceCollection = DefinitionReferenceCollection<Strategy_Priority>;
using Strategy_YieldPriorityCollection = DefinitionCollection<Strategy_YieldPriority>;
using Strategy_YieldPriorityReferenceCollection = DefinitionReferenceCollection<Strategy_YieldPriority>;
using TargetTypeCollection = DefinitionCollectionWithTypeIndex<TargetType>;
using TechnologyCollection = DefinitionCollectionWithTypeIndex<Technology>;
using TechnologyPrereqCollection = DefinitionCollection<TechnologyPrereq>;
using TechnologyPrereqReferenceCollection = DefinitionReferenceCollection<TechnologyPrereq>;
using TechnologyRandomCostCollection = DefinitionCollection<TechnologyRandomCost>;
using TechnologyReferenceCollection = DefinitionReferenceCollection<Technology>;
using Technology_XP2Collection = DefinitionCollectionWithTypeIndex<Technology_XP2>;
using TerrainClassCollection = DefinitionCollectionWithTypeIndex<TerrainClass>;
using TerrainClassReferenceCollection = DefinitionReferenceCollection<TerrainClass>;
using TerrainCollection = DefinitionCollectionWithTypeIndex<Terrain>;
using TerrainReferenceCollection = DefinitionReferenceCollection<Terrain>;
using Terrain_YieldChangeCollection = DefinitionCollection<Terrain_YieldChange>;
using Terrain_YieldChangeReferenceCollection = DefinitionReferenceCollection<Terrain_YieldChange>;
using TraitCollection = DefinitionCollectionWithTypeIndex<Trait>;
using TraitModifierCollection = DefinitionCollection<TraitModifier>;
using TraitModifierReferenceCollection = DefinitionReferenceCollection<TraitModifier>;
using TraitReferenceCollection = DefinitionReferenceCollection<Trait>;
using TriggeredBehaviorTreeCollection = DefinitionCollectionWithTypeIndex<TriggeredBehaviorTree>;
using TriggeredBehaviorTreeReferenceCollection = DefinitionReferenceCollection<TriggeredBehaviorTree>;
using TurnPhaseCollection = DefinitionCollection<TurnPhase>;
using TurnSegmentCollection = DefinitionCollectionWithTypeIndex<TurnSegment>;
using TurnTimerCollection = DefinitionCollectionWithTypeIndex<TurnTimer>;
using TypeCollection = DefinitionCollectionWithTypeIndex<Type>;
using UnitAbilityCollection = DefinitionCollectionWithTypeIndex<UnitAbility>;
using UnitAbilityModifierCollection = DefinitionCollection<UnitAbilityModifier>;
using UnitAbilityModifierReferenceCollection = DefinitionReferenceCollection<UnitAbilityModifier>;
using UnitAiInfoCollection = DefinitionCollection<UnitAiInfo>;
using UnitAiInfoReferenceCollection = DefinitionReferenceCollection<UnitAiInfo>;
using UnitAiTypeCollection = DefinitionCollectionWithTypeIndex<UnitAiType>;
using UnitCaptureCollection = DefinitionCollection<UnitCapture>;
using UnitCaptureReferenceCollection = DefinitionReferenceCollection<UnitCapture>;
using UnitCollection = DefinitionCollectionWithTypeIndex<Unit>;
using UnitCommandCollection = DefinitionCollectionWithTypeIndex<UnitCommand>;
using UnitOperationCollection = DefinitionCollectionWithTypeIndex<UnitOperation>;
using UnitOperation_XP2Collection = DefinitionCollectionWithTypeIndex<UnitOperation_XP2>;
using UnitPromotionClassCollection = DefinitionCollectionWithTypeIndex<UnitPromotionClass>;
using UnitPromotionCollection = DefinitionCollectionWithTypeIndex<UnitPromotion>;
using UnitPromotionPrereqCollection = DefinitionCollection<UnitPromotionPrereq>;
using UnitPromotionPrereqReferenceCollection = DefinitionReferenceCollection<UnitPromotionPrereq>;
using UnitPromotionReferenceCollection = DefinitionReferenceCollection<UnitPromotion>;
using UnitReference = const Unit*;
using UnitReferenceCollection = DefinitionReferenceCollection<Unit>;
using UnitReplaceCollection = DefinitionCollectionWithTypeIndex<UnitReplace>;
using UnitReplaceReferenceCollection = DefinitionReferenceCollection<UnitReplace>;
using UnitRetreat_XP1Collection = DefinitionCollection<UnitRetreat_XP1>;
using UnitUpgradeCollection = DefinitionCollection<UnitUpgrade>;
using UnitUpgradeReferenceCollection = DefinitionReferenceCollection<UnitUpgrade>;
using Unit_BuildingPrereqCollection = DefinitionCollection<Unit_BuildingPrereq>;
using Unit_MODECollection = DefinitionCollectionWithTypeIndex<Unit_MODE>;
using Unit_RebellionTagCollection = DefinitionCollection<Unit_RebellionTag>;
using Unit_RockbandResult_XP2Collection = DefinitionCollectionWithTypeIndex<Unit_RockbandResult_XP2>;
using Unit_XP2Collection = DefinitionCollectionWithTypeIndex<Unit_XP2>;
using VictoryCollection = DefinitionCollectionWithTypeIndex<Victory>;
using VisibilityCollection = DefinitionCollectionWithTypeIndex<Visibility>;
using Visibility_XP2Collection = DefinitionCollectionWithTypeIndex<Visibility_XP2>;
using VotingBlockerCollection = DefinitionCollectionWithTypeIndex<VotingBlocker>;
using WMDCollection = DefinitionCollectionWithTypeIndex<WMD>;
using WarCollection = DefinitionCollectionWithTypeIndex<War>;
using FeatureCollection = DefinitionCollectionWithTypeIndex<Feature>;
using ResourceCollection = DefinitionCollectionWithTypeIndex<Resource>;
using YieldCollection = DefinitionCollectionWithTypeIndex<Yield>;
}

namespace GameCore::Definition::Properties {
enum class Types : int;
}

namespace GameCore::DefinitionTypes {
enum class TypeHash : int;
}

namespace GameCore::Definitions::Kinds {
enum class KindTypes : int;
}

namespace GameCore::Diplomacy {
struct Manager;
enum class DiplomacyDirection : int;
using SessionID = std::uint32_t;
}

namespace GameCore::Diplomacy::AI {
struct AiStateInformation;
}

namespace GameCore::Diplomacy::AI::AiReasonTypes {
enum class Type : int;
}

namespace GameCore::Diplomacy::Action {
struct Instance;
struct RenewAlliance;
struct SetAllied;
struct SetDelegation;
struct SetDenounced;
struct SetEmbassy;
struct SetFriend;
struct SetOpenBorders;
struct SetPromise;
struct SetWarState;
struct StatementResult;
}

namespace GameCore::Diplomacy::Action::Options {
enum class Option : int;
}

namespace GameCore::Diplomacy::Action::Parameters {
enum class ParameterTypes : int;
enum class SetFriendParameterTypes : int;
enum class SetPromiseParameterTypes : int;
enum class SetWarParameterTypes : int;
enum class StatementResultParameterTypes : int;
}

namespace GameCore::Diplomacy::Action::Results {
enum class ResultTypes : int;
}

namespace GameCore::Diplomacy::Action::Types {
enum class Type : int;
}

namespace GameCore::Diplomacy::Deal {
class Manager;
enum class Direction : int;
enum class ProposalAction : int;
enum class ValidationResult : int;
}

namespace GameCore::Diplomacy::Deal::Item {
struct Agreements;
struct Captive;
struct Cities;
struct Favor;
struct Gold;
struct GreatWork;
struct Instance;
struct Resources;
enum class ActionTypes : int;
enum class Types : int;
}

namespace GameCore::Diplomacy::Deal::Item::CitySubTypes {
enum class Type : int;
}

namespace GameCore::Diplomacy::Deal::Item::Parameters {
enum class ParameterTypes : int;
}

namespace GameCore::Diplomacy::Deal::Item::SubTypes {
enum class Type : int;
}

namespace GameCore::Diplomacy::Deal::Parameters {
enum class ParameterTypes : int;
}

namespace GameCore::Diplomacy::Deal::Results {
enum class ResultsTypes : int;
}

namespace GameCore::Diplomacy::MoodTypes {
enum class Type : int;
}

namespace GameCore::Diplomacy::Session {
struct Instance;
}

namespace GameCore::Diplomacy::Session::CommandTypes {
enum class Type : int;
}

namespace GameCore::Diplomacy::Session::MemberTypes {
enum class Type : int;
}

namespace GameCore::Diplomacy::Statement {
class DeclareFriend;
struct DeclareWar;
struct Defeat;
class Delegation;
struct Denounce;
class Embassy;
struct FirstMeeting;
struct Greeting;
struct Instance;
class MakeAlliance;
struct MakeDeal;
struct MakeDemand;
struct MakePeace;
class OpenBorders;
struct ProposeAction;
class RenewAlliance;
struct Response;
struct Warning;
struct List;
using ParameterMap = ::Data::TypedVariantVectorMap;
}

namespace GameCore::Diplomacy::Statement::Groups {
enum class Group : int;
}

namespace GameCore::Diplomacy::Statement::InitiatorTypes {
enum class Type : int;
}

namespace GameCore::Diplomacy::Statement::Parameters {
enum class FirstMeetingParameterTypes : int;
enum class MakeDealParameterTypes : int;
enum class ParameterTypes : int;
enum class ProposeActionParameterTypes : int;
}

namespace GameCore::Diplomacy::Statement::ResponseTypes {
enum class Type : int;
}

namespace GameCore::Diplomacy::Statement::SubTypes {
enum class Type : int;
}

namespace GameCore::Diplomacy::Statement::Types {
enum class Type : int;
}

namespace GameCore::DiplomaticRelations::Reflection {
class Constants1;
}

namespace GameCore::District {
class AdjacencyBonusMirror;
class AppealYieldChange;
struct Combat;
class Instance;
}

namespace GameCore::District::Reflection {
class Constants1;
class Variants1;
using ComponentIDArray = ::Types::Vector<GameCore::Player::ComponentID, ::Types::LinearAlloc::Default<1, 0>>;
}

namespace GameCore::Emergency {
struct EmergencySignal;
struct Instance;
struct Manager;
enum class FailureTypes : int;
}

namespace GameCore::Emergency::Reflection {
class Constants1;
class DynamicData1;
class Status1;
}

namespace GameCore::Error {
enum class Cause : int;
enum class EntryHandle : int;
enum class Level : int;
enum class Param : int;
}

namespace GameCore::Events {
class CacheEventStreamID;
class EventData1;
class EventData;
enum class EventTypes : int;
struct CacheEventData;
}

namespace GameCore::Events::BuildingEffectEvent {
enum class EventSubTypes : int;
}

namespace GameCore::Events::BuildingEvent {
enum class EventSubTypes : int;
}

namespace GameCore::Events::Combat::Parameters {
enum class ParameterTypes : int;
}

namespace GameCore::Events::CombatEvent {
enum class EventSubTypes : int;
}

namespace GameCore::Events::DiplomacyEvent {
enum class EventSubTypes : int;
}

namespace GameCore::Events::ImprovementEvent {
enum class EventSubTypes : int;
}

namespace GameCore::Events::PlotEvent {
enum class EventSubTypes : int;
}

namespace GameCore::Events::ReligionEvent {
enum class EventSubTypes : int;
}

namespace GameCore::Events::SubType {
enum class EventSubTypes : int;
}

namespace GameCore::Events::TerrainEvent {
enum class StateTypes : int;
}

namespace GameCore::Events::TurnEvent {
enum class EventSubTypes : int;
}

namespace GameCore::Events::TurnRequest {
enum class RequestSubTypes : int;
}

namespace GameCore::Events::UnitActivateEvent {
enum class EventSubTypes : int;
}

namespace GameCore::Exports {
class Calendar;
class City;
class CityBuildQueue;
class CityBuildings;
class CityCitizens;
struct CityCommands;
class CityCulture;
class CityDistricts;
class CityGold;
class CityGrowth;
struct CityOperations;
class CityPower;
class CityReligion;
struct Context;
class Definitions;
class DiplomacyManager;
class District;
class FeatureLayout;
class Game;
class GameAsynch;
class GameCapabilities;
class GameClimateManager;
class GameCulture;
class GameEras;
class GameGreatPeople;
class GameHistoryManager;
class GameNationalParks;
class GameReligion;
class GameStats;
class GameSummary;
class GameTechs;
class InfluenceMap;
class Map;
class MapCities;
class MapCityPlots;
class MapFeature;
class MapFeatureManager;
class MapImprovement;
class MapRiverManager;
class MapTerrainManager;
class MapUnits;
class Player;
class PlayerCities;
class PlayerCulturalIdentity;
class PlayerCulture;
class PlayerDiplomacy;
class PlayerDistricts;
class PlayerGovernors;
class PlayerGreatPeoplePoints;
class PlayerInfluence;
class PlayerReligion;
class PlayerStats;
class PlayerTechs;
class PlayerTrade;
class PlayerTreasury;
class PlayerUnits;
class PlayerVisibility;
class PlayerVisibilityManager;
class Plot;
class QuestsManager;
class ScriptSystemUtility;
class TradeManager;
class Unit;
struct UnitCommands;
class UnitExperience;
class UnitGreatPerson;
struct UnitOperations;
class UnitRockBand;
class WorldBuilder;
class YieldManager;
enum class CloudNotificationVariantKeys : int;
}

namespace GameCore::Formation {
struct Instance;
struct Movement;
struct MovementPathFinder;
}

namespace GameCore::Fractal {
enum class FracVals : int;
class Instance;
}

namespace GameCore::FreeCities {
struct Instance;
struct Manager;
}

namespace GameCore::Game::Component {
class IInstance;
enum class InstanceTypes : int;
enum class VisualStateSequence : int;
}

namespace GameCore::Game {
struct ArchaeologicalRecord;
struct Archaeology;
class Calendar;
struct CivicNode;
struct Culture;
struct DiplomaticRelations;
struct Eras;
class GlobalParameters;
struct GreatPeople;
struct GreatWork;
struct GrievanceLogItem;
struct HeroesManager;
struct HistoricalEvent;
class IInstance;
struct Instance;
struct NameManager;
struct NationalParks;
struct ParkData;
struct PlayerRandomDamageArray;
class PossibleEvent;
struct RandomEvents;
struct Religion;
struct ReligionData;
struct SecretSociety;
struct SecretSocietyManager;
struct Signals;
struct Stats;
struct TechNode;
struct Techs;
class TempArchaeologicalRecord;
class VictoryManager;
enum class ArtifactType : int;
enum class RelicCreatedtNotificationTypes : int;
using BeliefList = eastl::vector<GameCore::BeliefTypes, eastl::allocator>;
using CivicList = eastl::vector<GameCore::CivicTypes, eastl::allocator>;
using CreateComponentFunc = std::function<Component::IInstance*()>;
using GameID = GameCore::Player::ComponentID;
struct HistoricalEventList;
struct PossibleEventList;
using ReligiousBuildingList = eastl::vector<GameCore::BuildingTypes, eastl::allocator>;
using ReligiousUnitList = eastl::vector<GameCore::UnitTypes, eastl::allocator>;
using TechList = eastl::vector<GameCore::TechTypes, eastl::allocator>;
struct TempArchaeologicalMap;
struct VictoryProgressVector;
}

namespace GameCore::Game::Autoplay {
struct Manager;
}

namespace GameCore::Game::Capabilities {
class Manager;
class PlayerAllowances;
}

namespace GameCore::Game::CapabilityTypes {
enum class Types : int;
}

namespace GameCore::Game::Climate {
struct AtmosphereModel;
class CarbonSequestered;
struct ClimateData;
struct ClimateDataHandler;
struct ClimateDataModel;
struct Drought;
struct DroughtModel;
struct Manager;
class NotificationData;
struct OneOff;
class OneOffModel;
struct ResourceConsumed;
struct ResourceModel;
struct SeaLevelModel;
struct Storm;
struct StormModel;
struct DroughtIDList;
struct OneOffIDList;
using PlotIndexVector = eastl::vector<int, eastl::allocator>;
struct StormIDList;
}

namespace GameCore::Game::Economic {
struct Manager;
struct PlayerCorporation;
struct PlayerIndustry;
struct ResourceMonopolySummary;
}

namespace GameCore::Game::Fallout {
struct Instance;
struct Manager;
}

namespace GameCore::Game::Gossip {
struct Manager;
class Occurrence;
class PlotData;
class RegistrationEntry;
class RockConcertData;
class TurnVisibility;
using CreateFunc = Occurrence*();
struct RegistrationMap;
using SubscribeToSignalsFunc = void();
using UnsubscribeFromSignalsFunc = void();
template<class T, GossipTypes idTypeT> class OccurrenceInstance;
}

namespace GameCore::Game::History {
struct ArtifactExtracted;
struct BeliefAddedToReligionMomentDispatcher;
struct BuildingConstructedMomentDispatcher;
struct CityBuiltMomentDispatcher;
class CityChangesReligionMomentDispatcher;
struct CityPopulationChangedMomentDispatcher;
struct CityPowerGeneratedFromResource;
struct CityTransferredMomentDispatcher;
class CivicCompletedMomentDispatcher;
struct CoastalFloodMitigated;
struct CombatOccurredMomentDispatcher;
class DiplomaticVPChanged;
struct DisloyalCityKeptMomentDispatcher;
struct DistrictConstructedMomentDispatcher;
class EmergencyEndedMomentDispatcher;
class GameEraChangedMomentDispatcher;
struct GovernmentEnactedMomentDispatcher;
class GovernorAppointedMomentDispatcher;
class GovernorPromotedMomentDispatcher;
class HeroCreated;
class HeroExpired;
struct IHistoricMomentDispatcher;
struct ImprovementConstructedMomentDispatcher;
class InquisitionLaunchedMomentDispatcher;
struct Manager;
struct Moment;
struct NationalParkCreatedDispatcher;
struct ProjectCompletedMomentDispatcher;
struct RandomEventSeaLevelDispatcher;
class ReligionFoundedMomentDispatcher;
struct ResourceMonopolyGained;
struct RiverFloodMitigated;
struct RouteChangedDispatched;
class TechCompletedMomentDispatcher;
struct TradingPostChangedDispatcher;
class UnitArmyFormedMomentDispatcher;
struct UnitCorpsFormedMomentDispatcher;
class UnitCreatedMomentDispatcher;
class UnitPromotedMomentDispatcher;
class UnitTourismBombMomentDispatcher;
class WorldCongressResolutionBidSuccessful;
struct WorldCongressResolutionVoteSuccessful;
enum class MomentNotificationTypes : int;
struct MomentList;
}

namespace GameCore::GameCulture::Reflection {
class CivicNode1;
}

namespace GameCore::GameEras::Reflection {
class PlayerChoices1;
class PlayerScores1;
class PlayerThresholds1;
class Variants1;
}

namespace GameCore::GameGreatPeople::Reflection {
class TimelineEntry1;
}

namespace GameCore::GameHistoryManager::Reflection {
class Moment1;
}

namespace GameCore::GameNationalParks::Reflection {
class ParkData1;
}

namespace GameCore::GameReligion {
using BeliefList = eastl::vector<GameCore::BeliefTypes, eastl::allocator>;
}

namespace GameCore::GameReligion::Reflection {
class ReligionEntry1;
}

namespace GameCore::GameSummary {
class DataPoint;
class DataProvider;
class DataSet;
class GeneralPlayerDataProvider;
class IDataProvider;
class Instance;
class InternedString;
class Object;
class Repository;
class RulesetType;
class TurnDataProvider;
class XP1PlayerDataProvider;
class XP2PlayerDataProvider;
using DataSetType = unsigned int;
template<class, class> class AutoRegister;
template<class> class Registry;
}

namespace GameCore::GameTechs::Reflection {
class TechNode1;
}

namespace GameCore::Governor {
struct Instance;
struct EstablishedCityMap;
struct GrievenceScoreModifierList;
}

namespace GameCore::Governor::Reflection {
class Variants1;
struct Constants1;
}

namespace GameCore::Heroes {
enum class HeroParameterTypes : int;
}

namespace GameCore::Heroes::Properties {
enum class Names : int;
}

namespace GameCore::Interfaces {
class ICalendar1;
class ICity1;
class ICityBuildQueue1;
class ICityBuildings1;
class ICityCitizens1;
class ICityCommands1;
class ICityCulture1;
class ICityDistricts1;
class ICityGold1;
class ICityGrowth1;
class ICityOperations1;
class ICityPower1;
class ICityReligion1;
class IContext1;
class ICore;
class ICvUnknown;
class IDefinitions1;
class IDefinitions2;
class IDiplomacyManager1;
class IDistrict1;
class IFeatureLayout1;
class IGame1;
class IGameAsynch1;
class IGameCapabilities1;
class IGameClimateManager1;
class IGameCulture1;
class IGameEras1;
class IGameGreatPeople1;
class IGameHistoryManager1;
class IGameNationalParks1;
class IGameReligion1;
class IGameStats1;
class IGameSummary1;
class IGameTechs1;
class IInfluenceMap1;
class IMap1;
class IMapCities1;
class IMapCityPlots1;
class IMapFeature1;
class IMapFeatureManager1;
class IMapImprovement1;
class IMapRiverManager1;
class IMapTerrainManager1;
class IMapUnits1;
class IPlayer1;
class IPlayerCities1;
class IPlayerCulturalIdentity1;
class IPlayerCulture1;
class IPlayerDiplomacy1;
class IPlayerDiplomacy2;
class IPlayerDistricts1;
class IPlayerGovernors1;
class IPlayerGreatPeoplePoints1;
class IPlayerInfluence1;
class IPlayerReligion1;
class IPlayerStats1;
class IPlayerTechs1;
class IPlayerTrade1;
class IPlayerTreasury1;
class IPlayerUnits1;
class IPlayerVisibility1;
class IPlayerVisibilityManager1;
class IPlot1;
class IQuestsManager1;
class IScriptSystemUtility1;
class ITradeManager1;
class IUnit1;
class IUnit2;
class IUnitCommands1;
class IUnitExperience1;
class IUnitGreatPerson1;
class IUnitOperations1;
class IUnitRockBand1;
class IWorldBuilder1;
class IYieldManager1;
enum class ContextUpdateResult : int;
enum class LoggingType : int;
using CivicList = eastl::vector<GameCore::CivicTypes, eastl::allocator>;
class IEngineUtility1;
class IErrorResults1;
class IFeatureDefinition1;
class ILogFile1;
struct ILoggingManager1;
struct IScriptSystem1;
struct IScriptSystemArgs1;
using NamedRiverTypesVector = eastl::vector<GameCore::NamedRiverTypes, eastl::allocator>;
struct StormData1;
using TechList = eastl::vector<GameCore::TechTypes, eastl::allocator>;
using VariantParameters = ::Data::TypedVariantVectorMap;
}

namespace GameCore::Interfaces::YieldContributions {
enum class Keys : int;
using Container = ::Data::TypedVariantMap;
}

namespace GameCore::LocalOptions {
enum class Names : int;
}

namespace GameCore::LocalOptions::Category {
enum class Type : int;
}

namespace GameCore::Lua {
class GameSignals;
class IAiDiplomacy;
class IAiMilitary;
class IAiReligious;
class IAutoplayManager;
class IBarbarianTribes;
class ICities;
class ICity;
class ICityBuildQueue;
class ICityBuildings;
class ICityCitizens;
class ICityDistricts;
class ICityGrowth;
class ICityManager;
class ICityReligion;
class ICombatManager;
class IDeal;
class IDealItem;
class IDealManager;
class IDistrict;
class IEnums;
class IFractal;
class IFreeCities;
class IGame;
class IGameCapabilities;
class IGameClimate;
class IGameConfiguration;
class IGameDiplomacy;
class IGameEffects;
class IGameEras;
class IGameFalloutManager;
class IGameGreatPeople;
class IGameHeroesManager;
class IGameRandomEvents;
class IGameReligion;
class IGameSummary;
class IHallofFame;
class IMap;
class IMapArea;
class IMapAreaBuilder;
class IMapAreaPortal;
class IMapAreas;
class IMapConfiguration;
class IMapFeature;
class IMapFeatureManager;
class IMapImprovementBuilder;
class IMapPlot;
class IMapPlotUnitList;
class IMapResourceBuilder;
class IMapRiverManager;
class IMapRouteBuilder;
class IMapRoutes;
class IMapStartPositioner;
class IMapTerrainBuilder;
class IMapTerrainManager;
class IMapTerritories;
class IMapTerritory;
class INotificationInstance;
class INotificationManager;
class IPlayer;
class IPlayerCities;
class IPlayerConfiguration;
class IPlayerCulture;
class IPlayerDiplomacy;
class IPlayerDistricts;
class IPlayerEras;
class IPlayerGovernors;
class IPlayerGreatPeoplePoints;
class IPlayerInfluence;
class IPlayerManager;
class IPlayerReligion;
class IPlayerResources;
class IPlayerStats;
class IPlayerTechs;
class IPlayerTrade;
class IPlayerTreasury;
class IPlayerUnits;
class IPlayerVisibility;
class IPlayerVisibilityManager;
class IPlayerWMDs;
class IQuestsManager;
class IReportingEvents;
class ITradeManager;
class ITunerManager;
class IUnit;
class IUnitAbility;
class IUnitExperience;
class IUnitGreatPerson;
class IUnitManager;
class IUnitReligion;
class IUnitRockBand;
class IUnits;
class IWorldBuilderCityManager;
class IWorldBuilderConfigurationManager;
class IWorldBuilderManager;
class IWorldBuilderManager_Inactive;
class IWorldBuilderMapManager;
class IWorldBuilderModManager;
class IWorldBuilderPlayerManager;
class IWorldBuilderUnitManager;
enum class WorldTextParameters : int;
struct PlayerReference {
    GameCore::PlayerTypes m_id = GameCore::PlayerTypes(-1);
};
static_assert(sizeof(PlayerReference) == 4);
template<class, class> class MethodWrapper;
template<class, class> class ScopedInstance;
template<class, class> class ScopedVirtualInstance;
template<class, class> class StaticInstance;
template<class, class> class StaticVirtualInstance;
}

namespace GameCore::Lua::Args {
class Handle;
}

namespace GameCore::Lua::Utility {
enum class PropertyResult : int;
}

namespace GameCore::Lua::XP1 {
class ICity;
class ICityManager;
class IGame;
class IPlayer;
class IPlayerCulture;
class IPlayerManager;
}

namespace GameCore::Lua::XP2 {
class IGameDiplomacy;
class IGameFalloutManager;
class IPlayerDiplomacy;
class IPlayerResources;
class IPlayerStats;
class IPlayerTrade;
}

namespace GameCore::Map::Component {
struct IInstance;
enum class VisualStateSequence : int;
}

namespace GameCore::Map {
class CityContainer;
struct CityPlots;
class ComponentIDFixedVector;
struct FeatureLayout;
struct FeaturePlots;
struct IInstance;
struct Instance;
struct InstanceValues;
struct MapAnalysis;
struct MergeRegion;
struct RegionCell;
class SparseComponentIDGrid;
struct SparseComponentIDGridEntry;
struct StartPosInfo;
struct StartPositioner;
class UnitContainer;
enum class EdgeNeighborDir : int;
enum class StartPosType : int;
enum class UnitLayers : int;
using CityPlotArray = eastl::vector<int, eastl::allocator>;
using CreateComponentFunc = std::function<Component::IInstance*(IInstance*)>;
using FeaturePlotArray = eastl::vector<unsigned short, eastl::allocator>;
struct FloatCoord;
using PlotList = eastl::vector<GameCore::PlotCoord, eastl::allocator>;
struct RegionGraph;
template<class> class SparsePlotData;
}

namespace GameCore::Map::Area {
struct Builder;
struct Container;
struct Instance;
struct AreaArray;
struct Boundaries;
}

namespace GameCore::Map::Continent {
struct Instance;
using ContVector = std::vector<GameCore::Map::Continent::Instance>;
}

namespace GameCore::Map::Feature {
class Eruption;
class FeatureYields;
class IManager;
class IVolcano;
class Ice;
struct Manager;
struct NaturalWonderVolcano;
struct Volcano;
struct EruptionList;
struct ExtraYield;
using ExtraYieldList = eastl::vector<ExtraYield, eastl::allocator>;
class Instance;
using PlotIndexVector = eastl::vector<int, eastl::allocator>;
}

namespace GameCore::Map::Feature::Properties {
enum class Types : int;
}

namespace GameCore::Map::Improvement {
struct Builder;
struct Instance;
class Manager;
struct Yields;
using IDType = GameCore::Player::ComponentID;
}

namespace GameCore::Map::Improvement::Properties {
enum class Types : int;
}

namespace GameCore::Map::Landmass {
struct Container;
struct Instance;
class Builder;
struct LandmassArray;
}

namespace GameCore::Map::Player::Visibility {
struct Instance;
struct Manager;
enum class VisibilityChangeResult : int;
enum class VisibilityGroup : int;
enum class VisibilityMask : int;
}

namespace GameCore::Map::Plot {
struct CityAttributes;
class ICityAttributes;
class IInstance;
struct Instance;
using PackedBuildingType = short;
using PackedPlayerType = char;
using PlotID = GameCore::Player::ComponentID;
using ValidDomainsType = short;
}

namespace GameCore::Map::Plot::Reflection {
class CityAttributes1;
struct CacheVariants1;
struct Constants1;
struct TerrainVis1;
struct Variants1;
}

namespace GameCore::Map::Properties {
enum class Types : int;
}

namespace GameCore::Map::Reflection {
class Resources1;
struct CoastalLowLand1;
struct CoastalLowLandProtection1;
struct Constants1;
struct Counts1;
struct RiverFlood1;
}

namespace GameCore::Map::Region {
class AreaContinentPair;
struct Builder;
struct Chokepoint;
struct Container;
class ContinentMarking;
struct Instance;
struct RegionSplitter;
struct ChokepointArray;
struct RegionArray;
}

namespace GameCore::Map::Resource {
struct Builder;
class Manager;
}

namespace GameCore::Map::River {
class IRiverDataModel;
struct Instance;
struct Manager;
struct RiverDataModel;
struct FloodChanceVector;
struct FloodList;
struct FloodPeriodVector;
using PlotIndexPairVector = eastl::vector<GameCore::PlotCoord, eastl::allocator>;
using PlotIndexVector = eastl::vector<int, eastl::allocator>;
struct RiverList;
}

namespace GameCore::Map::Route {
struct Builder;
class Instance;
class Connections;
class Manager;
}

namespace GameCore::Map::Route::Properties {
enum class Types : int;
}

namespace GameCore::Map::StartRegion {
struct Instance;
struct StartRegionVector;
}

namespace GameCore::Map::Team {
class Attributes;
}

namespace GameCore::Map::Terrain {
struct Builder;
class CoastalLowland;
class CoastalLowlandDataHandler;
class CoastalLowlandDataModel;
class Desert;
struct Manager;
class MountainRange;
class NamedTerritory;
using PlotIndexArray = eastl::vector<int, eastl::allocator>;
using TerrainTypesArray = eastl::vector<GameCore::TerrainTypes, eastl::allocator>;
}

namespace GameCore::Map::Territory {
struct Builder;
struct Container;
class Instance;
struct TerritoryArray;
using TerritoryPlotArray = eastl::vector<unsigned int, eastl::allocator>;
}

namespace GameCore::MemoryTags {
enum class Tags : int;
}

namespace GameCore::Message {
class Handle;
class ISignal;
template<class> class CollectorOr;
template<class, class> class Signal;
}

namespace GameCore::Message::SignalBase {
template<class> class CollectorDefault;
template<class, class> class CollectorInvocation;
}

namespace GameCore::Messages {
struct BaseMessage;
struct CityCommand;
struct CityOperation;
struct CivicsCommand;
struct DiplomacyAction;
struct DiplomacyDeal;
struct DiplomacySession;
struct DiplomacyStatement;
struct GamePaused;
struct GameTurnComplete;
struct GameUpdate;
class GenericUnitMessage;
struct MessageEntry;
struct PlayerConnectionChange;
struct PlayerOperation;
struct PlayerRetire;
struct PlayerSnapshotStatus;
struct PlayerSwap;
struct PlayerTurnComplete;
struct PlayerTurnUnready;
struct UnitCommand;
struct UnitOperation;
enum class MessageTypes : int;
}

namespace GameCore::Messages::Parameters {
enum class Types : int;
}

namespace GameCore::Notifications {
enum class Types : int;
}

namespace GameCore::Notifications::Group {
enum class Types : int;
}

namespace GameCore::Notifications::Parameters {
enum class Types : int;
}

namespace GameCore::Notifications::Severity {
enum class Types : int;
}

namespace GameCore::ObjectPairing {
struct Manager;
}

namespace GameCore::Operations {
class CustomParameters;
class Node;
class Operation;
}

namespace GameCore::Pathfinder {
class Instance;
struct ResultNode;
struct ResultNodeArray;
struct TwoLayer;
struct WorkingNode;
enum class ListType : int;
using ABeginDelegate = fastdelegate::FastDelegate2<const void*, Instance*, void>;
using ACostDelegate = fastdelegate::FastDelegate5<WorkingNode*, WorkingNode*, int, const void*, Instance*, FixedPoint>;
using AEndDelegate = fastdelegate::FastDelegate2<const void*, Instance*, void>;
using AGetExtraChildDelegate = fastdelegate::FastDelegate5<WorkingNode*, int, int&, int&, Instance*, int>;
using AHeuristicDelegate = fastdelegate::FastDelegate5<int, int, int, int, FixedPoint, int>;
using ANotifyChildDelegate = fastdelegate::FastDelegate5<WorkingNode*, WorkingNode*, int, const void*, Instance*, int>;
using ANotifyListDelegate = fastdelegate::FastDelegate5<WorkingNode*, WorkingNode*, int, const void*, Instance*, int>;
using ANumExtraChildrenDelegate = fastdelegate::FastDelegate2<WorkingNode*, Instance*, int>;
using APointDelegate = fastdelegate::FastDelegate4<int, int, const void*, Instance*, int>;
using AValidDelegate = fastdelegate::FastDelegate5<WorkingNode*, WorkingNode*, int, const void*, Instance*, int>;
struct PackedCoord;
struct WorkingNodeCacheData;
template<class, unsigned, class> class NodeVector;
}

namespace GameCore::Phase {
class Processor;
}

namespace GameCore::Player::Component {
struct IInstance;
}

namespace GameCore::Player {
class AdditionalPillaging;
class BannedDiploActionsSpecificCivilizations;
class BasePromotion;
class BeliefYield;
struct Bonuses;
class BuildingFavor;
class CapturedSpy;
class CasusBelliData;
class ChopFeatureBehavior;
class Cities;
class CityID;
class CityResource;
class CityWarWeariness;
class CityWithSources;
struct Congress;
class CounterSpyYieldAward;
struct CulturalIdentity;
struct Culture;
class CultureBombTrigger;
class DiploActionPrereqOverride;
class DiploVisibilityAddition;
struct Diplomacy;
struct DiplomacyBlackboard;
class DiplomaticCombatModifier;
struct DiplomaticModifierTracker;
class DiplomaticMovementModifier;
class DiplomaticYieldModifier;
class DistrictAndBuildingsCreateUnitWithAbilityByClass;
class DistrictCreateUnit;
class DistrictCreateYield;
class DistrictID;
class DistrictUnlockCivic;
class DistrictUnlockTech;
struct Districts;
struct Eras;
struct Espionage;
class FeatureUnlock;
class Formations;
struct Goody_Hut;
class GovernmentSlot;
class GovernmentSlotReplacement;
class GovernmentTypeSlotModifier;
class GovernorID;
struct Governors;
class GreatPeoplePoints;
class GreatPersonEarnedBoost;
struct GreatWorkObjectTourismModifier;
struct HeroClaimData;
class HeroDiscoverySourceData;
class HeroDiscoveryWeightData;
struct Heroes;
struct IInstance;
struct Improvements;
struct IncursionData;
struct Influence;
struct Instance;
class Manager;
class MessageData;
struct MissionHistoryRecord;
struct NameManager;
class NotificationID;
struct OffMapSpy;
class OldPromiseData_Do_Not_Use;
class PolicyFavor;
struct PromiseData;
class ProposedPromotion;
struct Quests;
class RandomPromotionSelection;
struct Religion;
class ReligionBuildingYieldModifier;
class ResolutionEffectRefund;
class ResourceSource;
class ResourceSourceSummary;
class Resources;
struct Scoring;
struct Signals;
struct Stats;
class TargetCitySpyYieldPercent;
struct Techs;
class TourismIntoFavor;
class TourismLocation;
class TouristCount;
struct Trade;
class Treasury;
class TreeManagement;
struct TurnManager;
class UnitID;
class Units;
class WMDs;
class YieldChangePerEarnedGreatPersonClassOnResourceType;
enum class CivicBoostNotificationTypes : int;
enum class TechBoostNotificationTypes : int;
using CreateAIComponentFunc = std::function<GameCore::AI::PlayerComponent*()>;
using CreateComponentFunc = std::function<Component::IInstance*()>;
class EventManager;
using GovernorList = RecycledIDContainer<GameCore::Governor::Instance, 8, 16>;
using HeroDiscoveryWeightArray = eastl::vector<HeroDiscoveryWeightData, eastl::allocator>;
using IDList = eastl::fixed_vector<GameCore::PlayerTypes, 65, true, eastl::allocator>;
using IndexList = eastl::fixed_vector<int, 65, true, eastl::allocator>;
using List = eastl::fixed_vector<Instance*, 64, true, eastl::allocator>;
using PlayerID = GameCore::Player::ComponentID;
using PropertyKey = ::Data::VariantKey;
using PropertyValue = ::Data::TypedVariant;
struct ResourceSourceArray;
struct ResourceSourceSummaryArray;
class StartingValues;
using TeamMap = eastl::hash_map<GameCore::TeamTypes, List, eastl::hash<GameCore::TeamTypes>,
                                eastl::equal_to<GameCore::TeamTypes>, eastl::allocator, false>;
}

namespace GameCore::Player::Operations {
struct BaseHandler;
struct BribeClan;
class ExecuteScript;
class HandlerEntry;
struct HireClan;
struct InciteClan;
struct Manager;
struct RansomClan;
struct Request;
struct StartObserverMode;
enum class InciteClanDirectives : int;
using CreateHandlerFunc = std::function<BaseHandler*()>;
using ParameterMap = ::Data::TypedVariantVectorMap;
using ResultsType = ::Data::TypedVariantMap;
}

namespace GameCore::Player::Operations::Parameters {
enum class ParameterTypes : int;
}

namespace GameCore::Player::Operations::Results {
enum class ModifierTypes : int;
enum class ResultsTypes : int;
}

namespace GameCore::Player::Operations::Types {
enum class TypeHash : int;
}

namespace GameCore::Player::Properties {
enum class Names : int;
}

namespace GameCore::Player::Reflection {
class Constants1;
class Variants1;
}

namespace GameCore::PlayerCulture::Reflection {
class Variants1;
}

namespace GameCore::PlayerDiplomacy::Reflection {
class Variants1;
}

namespace GameCore::PlayerGreatPeoplePoints::Reflection {
class Variants1;
}

namespace GameCore::PlayerInfluence::Reflection {
class Variants1;
}

namespace GameCore::PlayerReligion::Reflection {
class Variants1;
}

namespace GameCore::PlayerStats::Reflection {
class Variants1;
}

namespace GameCore::PlayerTechs::Reflection {
class Variants1;
}

namespace GameCore::PlayerTrade::Reflection {
class Variants1;
}

namespace GameCore::PlayerTreasury::Reflection {
class Variants1;
}

namespace GameCore::Profile::Parameters {
enum class ParameterTypes : int;
}

namespace GameCore::Profile::PointIDs {
enum class PointIDValues : int;
}

namespace GameCore::Quests {
struct Manager;
class QuestData;
enum class QuestStates : int;
}

namespace GameCore::Quests::Logic {
class BaseQuest;
class ClearBarbarianCamp;
class ConvertCapitalToReligion;
class RecruitGreatPersonClass;
class SendTradeRoute;
class TrainUnitType;
class TriggerCivicBoost;
class TriggerTechBoost;
class ZoneDistrictType;
}

namespace GameCore::RandomEventEffectOperatorTypes {
enum class TypeHash : int;
}

namespace GameCore::Reflection {
class ReflectionEntry;
class ReflectionGroup;
class ReflectionWriterManager;
enum class GroupTypes : int;
using ReflectionEntryList = eastl::vector<ReflectionEntry, eastl::allocator>;
struct ReflectionGroupList;
class ReflectionWriterType;
}

namespace GameCore::Reporting {
struct Value;
}

namespace GameCore::Reporting::ConfigurationEvent {
class Type;
}

namespace GameCore::Reporting::Event {
class Type;
class UnitMoved;
using ParameterMap = ::Data::TypedVariantMap;
}

namespace GameCore::Reporting::Notification {
class AcknowledgeEmergency;
class BoostCivic;
class BoostTech;
class ChooseArtifactPlayer;
class ChooseBelief;
class ChooseCityProduction;
class ChooseCivic;
class ChooseDragnetPriority;
class ChooseEscapeRoute;
class ChoosePantheon;
class ChooseReligion;
class ChooseTech;
struct CityRangeAttack;
class CivicDiscovered;
class ClaimGreatPerson;
class CommandUnits;
struct CommemorationAvailable;
class CongressInSession;
class CongressResults;
class ConsiderCongress;
class ConsiderDisloyalCity;
struct ConsiderGovernmentChange;
class ConsiderRazeCity;
class DedicationQuest;
struct DiplomacySession;
class EmergencyHappenings;
struct FillCivicSlot;
struct ForeignCityBecameFreeCity;
class GiveInfluenceToken;
class GovernorAppointment;
class GovernorIdleNotification;
class GovernorOpportunity;
class GovernorPromotionNotification;
struct Instance;
struct Manager;
class PlayerDefeated;
struct PlayerNotifications;
struct PoolType;
class PrideMomentRecorded;
struct PromoteUnit;
class ReciprocalPlayer;
class TechDiscovered;
class Type;
using ParameterMap = ::Data::TypedVariantVectorMap;
}

namespace GameCore::Reporting::Parameters {
enum class DiplomacyParameterTypes : int;
enum class ParameterTypes : int;
}

namespace GameCore::Reporting::Parameters::Usage {
enum class UsageTypes : int;
}

namespace GameCore::Reporting::Status {
enum class StatusTypes : int;
}

namespace GameCore::Rules {
class IInstance;
struct Manager;
enum class EspionageCityDisplacementReasonTypes : int;
enum class EspionageResultTypes : int;
using CreateRuleFunc = std::function<IInstance*()>;
}

namespace GameCore::Rules::Appeal {
struct Instance;
enum class InstanceKind : int;
}

namespace GameCore::Rules::Appeal::Shared {
class Instance;
}

namespace GameCore::Rules::Buildings {
enum class InstanceKind : int;
}

namespace GameCore::Rules::Cities {
enum class InstanceKind : int;
}

namespace GameCore::Rules::Civics {
enum class InstanceKind : int;
}

namespace GameCore::Rules::Civilizations {
enum class InstanceKind : int;
}

namespace GameCore::Rules::Combat {
class Instance;
enum class InstanceKind : int;
}

namespace GameCore::Rules::Combat::Shared {
class Instance;
}

namespace GameCore::Rules::Diplomacy {
struct Instance;
enum class DiplomacyConfigurationKeys : int;
enum class InstanceKind : int;
}

namespace GameCore::Rules::Diplomacy::Shared {
class Instance;
}

namespace GameCore::Rules::Districts {
struct Instance;
enum class InstanceKind : int;
}

namespace GameCore::Rules::Districts::Shared {
struct Instance;
}

namespace GameCore::Rules::Economic {
struct Instance;
enum class InstanceKind : int;
}

namespace GameCore::Rules::Economic::Shared {
class Instance;
}

namespace GameCore::Rules::Era {
enum class InstanceKind : int;
}

namespace GameCore::Rules::Espionage {
class Instance;
enum class InstanceKind : int;
}

namespace GameCore::Rules::Espionage::Shared {
struct Instance;
}

namespace GameCore::Rules::Governments {
enum class InstanceKind : int;
}

namespace GameCore::Rules::Improvements {
struct Instance;
enum class InstanceKind : int;
}

namespace GameCore::Rules::Improvements::Shared {
class Instance;
}

namespace GameCore::Rules::Movement {
struct Instance;
enum class InstanceKind : int;
}

namespace GameCore::Rules::Movement::Shared {
class Instance;
}

namespace GameCore::Rules::Placement {
struct ExpelOptions;
struct Instance;
enum class InstanceKind : int;
enum class MapLayers : int;
}

namespace GameCore::Rules::Placement::Shared {
class Instance;
}

namespace GameCore::Rules::Players {
struct Instance;
enum class InstanceKind : int;
}

namespace GameCore::Rules::Players::Shared {
struct Instance;
}

namespace GameCore::Rules::Religions {
enum class InstanceKind : int;
}

namespace GameCore::Rules::Techs {
enum class InstanceKind : int;
}

namespace GameCore::Rules::Units {
struct Instance;
enum class InstanceKind : int;
}

namespace GameCore::Rules::Units::Shared {
class Instance;
}

namespace GameCore::Rules::Yields {
struct Instance;
enum class InstanceKind : int;
}

namespace GameCore::Rules::Yields::Shared {
class Instance;
}

namespace GameCore::Scripting {
class Manager;
}

namespace GameCore::Serializer {
class DatabaseHashFunction;
class DatabaseLoader;
enum class Result : int;
}

namespace GameCore::Shared {
class GameSummaryRepository;
}

namespace GameCore::SharedParameters {
class Instance;
class Location0;
class Location1;
struct SingleLocation;
struct SingleUnit;
enum class ParameterTypes : int;
using InstanceRef = std::shared_ptr<Instance>;
}

namespace GameCore::Tag {
struct Repository;
}

namespace GameCore::Trade {
struct CityRouteInfo;
struct Edge;
struct Graph;
struct Manager;
struct Movement;
struct MovementPathFinder;
struct PathTransportationFeatures;
struct PathfinderCachingJob;
struct Route;
struct Vertex;
enum class RouteEndedReason : int;
}

namespace GameCore::Tuner {
class Manager;
}

namespace GameCore::Tutorial {
class Instance;
enum class TutorialResults : int;
}

namespace GameCore::Unit {
struct Archaeology;
struct AttackRangeModifiers;
class CInstance;
class CManager;
struct CombatModifiers;
struct Espionage;
struct Experience;
class GreatPerson;
struct HealthModifiers;
struct HealthReligionModifiers;
struct Hero;
class IInstance;
class IManager;
class InitializationParameters;
struct Instance;
struct Manager;
struct MovementModifiers;
struct MovementNode;
class MovementNodeArray;
class MovementObstacles;
struct Religion;
struct RockBand;
struct SightModifiers;
struct Trade;
enum class DynamicParameters : int;
enum class TemplateType : int;
struct EspionageBonusList;
struct EspionageTimeReductionList;
struct InitiationYieldPopulationList;
}

namespace GameCore::Unit::Commands {
struct ActivateGreatPerson;
struct Airlift;
struct BaseHandler;
struct BuildingProduction;
struct Cancel;
struct Command;
struct CondemnHeretic;
struct Delete;
struct DisperseClan;
struct DistrictProduction;
struct EnterFormation;
class ExecuteScript;
struct ExitFormation;
struct FormArmy;
struct FormCorps;
struct HarvestWonder;
class HeroAreaDamageHeal;
class HeroBaseHandler;
class HeroCompleteDistrict;
class HeroCreateRandomResource;
class HeroDestroyDevelopment;
class HeroForceLevyMilitary;
class HeroGrantEnvoy;
class HeroGrantRandomTechBoost;
class HeroKillWeakerUnit;
class HeroNavalGoldRaid;
class HeroResourceInspire;
class HeroRestoreUnitMoves;
class HeroTransformUnit;
struct Jump;
class Manager;
class NameUnit;
struct Paradrop;
class PetTheDog;
struct PlunderTradeRoute;
struct PriorityTarget;
struct ProjectProduction;
struct Promote;
struct RaidClan;
struct Request;
struct SpreadDissent;
struct Unlevy;
struct Upgrade;
struct Wake;
struct WonderProduction;
using ResultsType = ::Data::TypedVariantMap;
}

namespace GameCore::Unit::Commands::Parameters {
enum class ParameterTypes : int;
}

namespace GameCore::Unit::Commands::Results {
enum class ResultsTypes : int;
}

namespace GameCore::Unit::Commands::Types {
enum class TypeHash : int;
}

namespace GameCore::Unit::Commands::XP2 {
struct CondemnHeretic;
struct DistrictProduction;
class NameUnit;
struct PlunderTradeRoute;
struct Upgrade;
}

namespace GameCore::Unit::Movement {
class PlotEntryWithTurns;
}

namespace GameCore::Unit::Operations {
struct AirAttack;
struct Alert;
struct AutomateExplore;
struct BaseHandler;
class BuildDistrict;
class BuildImprovement;
class BuildRoute;
struct ClearContamination;
struct CoastalRaid;
struct ConvertBarbarians;
struct Deploy;
struct DesignatePark;
struct Disembark;
struct Embark;
struct EvangelizeBelief;
class ExecuteScript;
struct ExtractArtifact;
struct Fortify;
struct FoundCity;
struct FoundReligion;
struct HarvestResource;
struct Heal;
struct LaunchInquisition;
struct MakeTradeRoute;
struct Manager;
struct MoveTo;
struct MoveToUnit;
struct Node;
class Operation;
class OperationQueue;
struct Pillage;
struct PillageRoute;
struct PlantForest;
class PreOperationState;
struct RangeAttack;
struct ReBase;
struct ReligiousHeal;
class RemoveFeature;
struct RemoveHeresy;
class RemoveImprovement;
struct Repair;
struct RepairRoute;
class Request;
struct RestRepair;
struct Retrain;
struct RouteTo;
struct SkipTurn;
struct Sleep;
struct SpreadReligion;
struct SpyBaseHandler;
struct SpyCounterspy;
struct SpyDisruptRocketry;
struct SpyGainSources;
struct SpyGreatWorkHeist;
struct SpyListeningPost;
struct SpyRecruitPartisans;
struct SpySabotageProduction;
struct SpySiphonFunds;
struct SpyStealTechBoost;
struct SpyTravelNewCity;
class SpyZombify;
struct SwapUnits;
struct TeleportTo;
struct TeleportToCity;
struct Upgrade;
class WMDStrike;
struct WaitFor;
enum class InsertMode : int;
struct ProcessingData;
using ResultsType = ::Data::TypedVariantMap;
struct StartData;
}

namespace GameCore::Unit::Operations::Parameters {
enum class ParameterTypes : int;
}

namespace GameCore::Unit::Operations::Results {
enum class ModifierTypes : int;
enum class ResultsTypes : int;
}

namespace GameCore::Unit::Operations::Types {
enum class TypeHash : int;
}

namespace GameCore::Unit::Operations::XP1 {
struct SpyCounterspy;
struct SpyDisruptRocketry;
struct SpyFabricateScandal;
struct SpyFomentUnrest;
struct SpyGainSources;
struct SpyGreatWorkHeist;
struct SpyListeningPost;
struct SpyNeutralizeGovernor;
struct SpyRecruitPartisans;
struct SpySabotageProduction;
struct SpySiphonFunds;
struct SpyStealTechBoost;
struct SpyTravelNewCity;
struct TeleportToCity;
}

namespace GameCore::Unit::Operations::XP2 {
struct BuildImprovement;
struct BuildImprovementAdjacent;
struct BuildRoute;
struct CoastalRaid;
struct MakeTradeRoute;
class Pillage;
struct RemoveFeature;
struct RemoveImprovement;
class Repair;
class RestRepair;
struct SpreadReligion;
struct SpyBreachDam;
struct TourismBomb;
}

namespace GameCore::Unit::Operations::XP3 {
class CauseDisaster;
class SacrificeUnit;
}

namespace GameCore::Unit::Properties {
enum class Names : int;
}

namespace GameCore::Unit::Reflection {
class Variants1;
struct Constants1;
}

namespace GameCore::Unit::Sight {
struct Manager;
struct PlotEntry;
}

namespace GameCore::Unit::Upgrade {
struct Manager;
}

namespace GameCore::UnitAbility::Reflection {
class Variants1;
}

namespace GameCore::UnitExperience::Reflection {
class Variants1;
struct Constants1;
using NameString = ::String::BasicU8;
}

namespace GameCore::UnitGreatPerson::Reflection {
class Variants1;
}

namespace GameCore::UnitRockBand::Reflection {
class Variants1;
}

namespace GameCore::UnitTest {
class Game;
class TestUnitMessage;
class Utility;
}

namespace GameCore::UnitTrade::Reflection {
class Variants1;
}

namespace GameCore::VariantDataTypes {
enum class VariantTypes : int;
}

namespace GameCore::WorldBuilder {
class ChangedObjectEntry;
class ChangedObjects;
class Manager;
class SerializationDatabase;
class ValueChangeHandler;
class ValueChangedEntry;
class ValueEntry;
using IDatabasePtr = Database::IDatabaseConnection1*;
}

namespace GameCore::WorldBuilder::City {
class BaseCommand;
class CommandCreate;
class CommandCreateBuilding;
class CommandCreateDistrict;
class CommandRemove;
class CommandRemoveBuilding;
class CommandRemoveDistrict;
class CommandSetPlotOwner;
class Manager;
class PopulationHandler;
class Serializer;
}

namespace GameCore::WorldBuilder::City::CityValueTypes {
enum class Types : int;
}

namespace GameCore::WorldBuilder::Command {
class BlockCommand;
class Instance;
class Manager;
enum class ApplyTypes : int;
enum class IResultCode : int;
using InstancePtr = std::shared_ptr<Instance>;
using InstanceList = eastl::list<InstancePtr, eastl::allocator>;
}

namespace GameCore::WorldBuilder::Configuration {
class Manager;
class MapScriptHandler;
class RulesetHandler;
using ConfigurationValueHandler = GameCore::WorldBuilder::ValueChangeHandler;
}

namespace GameCore::WorldBuilder::Configuration::ConfigurationValueTypes {
enum class Types : int;
}

namespace GameCore::WorldBuilder::District {
class PillagedHandler;
}

namespace GameCore::WorldBuilder::District::DistrictValueTypes {
enum class Types : int;
}

namespace GameCore::WorldBuilder::Map {
class BaseCommand;
class CommandEditCliff;
class CommandEditRiver;
class CommandSetFeature;
class CommandSetImprovement;
class CommandSetResource;
class CommandSetRevealed;
class CommandSetRoute;
class CommandSetTerrain;
class Manager;
class PlotFeatureHandler;
class Serializer;
struct EdgeIndices;
using PlotIndicies = std::vector<int>;
using PlotValueHandler = GameCore::WorldBuilder::ValueChangeHandler;
}

namespace GameCore::WorldBuilder::Map::PlotValueTypes {
enum class Types : int;
}

namespace GameCore::WorldBuilder::Mod {
class CommonData;
class LocalizationLanguageTable;
class LocalizationPair;
class LocalizationPairs;
class LocalizationStringTable;
class Manager;
class MapSettings;
class MetaData;
class Serializer;
class WorldBuilderSettings;
}

namespace GameCore::WorldBuilder::ModeTypes {
enum class Type : int;
}

namespace GameCore::WorldBuilder::Player {
class BaseCommand;
class CommandInitialize;
class CommandInitializeBase;
class CommandSetCivic;
class CommandSetEra;
class CommandSetFaith;
class CommandSetGold;
class CommandSetLeader;
class CommandSetStartPos;
class CommandSetTech;
class CommandUninitialize;
class Manager;
class Serializer;
}

namespace GameCore::WorldBuilder::Player::Remapping {
class Entry;
class Manager;
class RemapList;
}

namespace GameCore::WorldBuilder::Rivers {
class RiverExitEntry;
class RiverID;
class RiverLocation;
class RiverVisitedFlags;
}

namespace GameCore::WorldBuilder::SignalTypes {
enum class Type : int;
}

namespace GameCore::WorldBuilder::Terrain {
enum class PlacementResult : int;
}

namespace GameCore::WorldBuilder::Unit {
class BaseCommand;
class CommandCreate;
class CommandRemove;
class Manager;
class Serializer;
}

namespace GameCore::XP2::Cache::Context {
class Instance;
}

namespace GameCore::XP2::Context {
struct Instance;
}

namespace GameCore::XP2::Game {
struct Instance;
}

namespace GameCore::XP2::Map {
struct Instance;
}

namespace GameCore::XP2::Reporting::Notification {
class Manager;
}

namespace GameCore::XP2::Unit::Commands {
struct Manager;
}

namespace GameCore::YieldMonitor {
struct Instance;
}

namespace GameEffects::Memory {
template<class> class Allocator;
}

namespace GameEffects {
struct ArgumentDefinition;
struct ArgumentFunction;
class ArgumentProcessor;
struct AttachModifierResult;
class CollectionParameters;
struct CombatProposals;
class CreateRequirementResult;
struct DatabaseUtility;
struct DatabaseWriter;
class EffectParameters;
struct IAllianceInterface;
struct IBeliefInterface;
struct ICityInterface;
struct ICombatResultsInterface;
struct IDistrictInterface;
struct IEmergencyInterface;
struct IGameInterface;
struct IGovernorInterface;
class IImprovementInterface;
class IModifier;
class IModifierCollection;
class IModifierCollectionFactory;
class IModifierDefinition;
class IModifierEffect;
class IModifierEffectFactory;
class IModifierFactory;
class IModifierObject;
struct IPlayerInterface;
struct IPlotInterface;
struct IPlotYieldsInterface;
struct IProposedCombatInterface;
struct IRandomInterface;
struct IReligionInterface;
class IRequirement;
class IRequirementDefinition;
class IRequirementFactory;
class IRequirementSet;
class IRequirementSetDefinition;
class IRequirementSetFactory;
struct ITeamInterface;
struct ITradeRouteInterface;
struct IUnitDeathInterface;
struct IUnitInterface;
struct ImprovementReference;
class Instance;
struct MetaDataProvider;
struct ModifierLibrary;
class ModifierSystem;
class ObjectPool;
class PlotGoodyHutReference;
struct PlotYieldData;
struct PlotYields;
struct ProposedCombat;
class RequirementLibrary;
class RequirementParameters;
class RequirementSetParameters;
class RequirementSystem;
struct SimpleModifierDefinition;
struct SimpleRequirementDefinition;
struct SimpleRequirementSetDefinition;
struct TextProvider;
class UnitGoodyHutReference;
struct Validation;
enum class AttachModifierResultCode : int;
enum class CitySubType : int;
enum class CreateRequirementResultCode : int;
enum class DistrictSubType : int;
enum class GameSubType : int;
enum class GovernorSubType : int;
enum class PlayerSubType : int;
enum RequirementState : std::int32_t;
enum class SubRequirementState : int;
enum class UnitSubType : int;
enum class ValidateDefinitionResult : int {
    Valid = 0,
    NotSupported = 1,
    InvalidArguments = 2,
    InvalidRequirements = 3,
    UnknownError = 4,
    MissingDefinition = 5,
};
using AllianceReference = std::tuple<GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::AllianceTypes>;
using ArgumentList = std::vector<ArgumentDefinition, Memory::Allocator<ArgumentDefinition>>;
using ArgumentNumeric = ::FixedPointT<8>;
using ArgumentString = std::string;
using Arguments = std::unordered_map<std::string, std::string>;
using BeliefReference = std::tuple<GameCore::BeliefTypes, std::tuple<GameCore::PlayerTypes, GameCore::ReligionTypes>>;
using CityReference = GameCore::City::Instance*;
using GovernorReference = GameCore::Governor::Instance*;
using CollectionTypeId = std::uint32_t;
using DistrictReference = GameCore::District::Instance*;
using EffectTypeId = std::uint32_t;
using EmergencyReference = std::tuple<GameCore::PlayerTypes, GameCore::EmergencyTypes, int>;
class GameEventHandler;
using GameReference = GameCore::Game::Instance*;
using LocalizedString = Localization::String;
using ModifierCollectionReference = std::shared_ptr<IModifierCollection>;
using ModifierDefinitionReference = std::shared_ptr<IModifierDefinition>;
using ModifierDefinitionReferenceList = std::vector<ModifierDefinitionReference, Memory::Allocator<ModifierDefinitionReference>>;
using ModifierEffectReference = std::shared_ptr<IModifierEffect>;
struct ModifierFlags;
using ModifierId = std::string;
using ModifierObjectReference = std::shared_ptr<IModifierObject>;
using ModifierObjectReferenceList = std::vector<ModifierObjectReference, Memory::Allocator<ModifierObjectReference>>;
using ModifierObjectTypeId = Types::guid_t;
using ModifierReference = std::shared_ptr<IModifier>;
using ModifierReferenceList = std::vector<ModifierReference, Memory::Allocator<ModifierReference>>;
using ModifierTypeId = std::uint32_t;
using PlayerReference = GameCore::Player::Instance*;
using PlotIndex = int;
using PlotReference = GameCore::Map::Plot::Instance*;
using RequirementDefinitionReference = std::shared_ptr<IRequirementDefinition>;
using RequirementId = std::string;
using RequirementReference = std::shared_ptr<IRequirement>;
using RequirementReferenceList = std::vector<RequirementReference, Memory::Allocator<RequirementReference>>;
using RequirementSetDefinitionReference = std::shared_ptr<IRequirementSetDefinition>;
using RequirementSetId = std::string;
using RequirementSetReference = std::shared_ptr<IRequirementSet>;
using RequirementSetTypeId = std::uint32_t;
using RequirementTypeId = std::uint32_t;
struct Signal;
struct SignalWithObject;
struct TypeInfo;
struct TypeInfoArgument;
using UnitReference = GameCore::Unit::Instance*;
template<class, class> class AutoRegister;
template<class> class Registry;
}

namespace GameEffects::Collections {
class AllArtifactExtractions;
class AllCapitalCities;
class AllCapturedCities;
struct AllCities;
struct AllDistricts;
struct AllPlayers;
class AllPlotYields;
class AllTeams;
class AllUnitDeaths;
struct AllUnits;
struct AllianceCities;
struct AllianceCombats;
struct AllianceDistricts;
struct AlliancePlayers;
struct AllianceTradeRoutes;
struct AllianceTrainedUnits;
struct AllianceUnits;
struct CityDistricts;
struct CityPlotYields;
struct CityTrainedUnits;
class CombatResults;
struct EmergencyCapitalCities;
struct EmergencyCities;
struct EmergencyCombats;
struct EmergencyDistricts;
struct EmergencyPlayers;
struct EmergencyTradeRoutes;
struct EmergencyUnits;
struct MajorOpposingPlayers;
class MajorOpposingTeams;
struct MajorPlayers;
struct MajorTeams;
struct Owner;
struct OwnerCity;
class OwnerPlayer;
class OwnerUnit;
struct PlayerAlliances;
struct PlayerBuiltCities;
struct PlayerCapitalCity;
class PlayerCapturedCities;
struct PlayerCities;
struct PlayerCityStateUnits;
struct PlayerCombat;
struct PlayerDistricts;
struct PlayerGovernors;
class PlayerImprovements;
struct PlayerPlotYields;
struct PlayerTrainedUnits;
class PlayerUnitCombatResults;
struct PlayerUnits;
class SimpleCollection;
struct SinglePlotYields;
class TeamCapitalCities;
class TeamCapturedCities;
class TeamCities;
class TeamDistricts;
struct TeamPlayers;
class TeamUnits;
struct UnitCombat;
struct UnitNearestOwnerCity;
}

namespace GameEffects::Effects {
class ActivateVolcanoes;
class AddBelief;
struct AddCultureBombTrigger;
struct AddDiploActionOverride;
struct AddDiploCombatModifier;
struct AddDiploMovementModifier;
struct AddDiploVisibility;
struct AddDiploYieldModifier;
struct AddExpendedGreatPersonTiles;
struct AddFavor;
struct AddMountainPortal;
struct AddPlayerBeliefYield;
struct AddPlayerProjectAvailability;
struct AddReligiousBeliefYield;
struct AddReligiousBuilding;
struct AddReligiousBuildingMultiplier;
struct AddReligiousUnit;
class AddSequesteredCarbon;
class AddUpgradeMilitaryFormationOnCityConquest;
class AdjustAccumulatingBonus;
class AdjustActiveBuildingProduction;
struct AdjustAddAmenityPerAdjacentLuxury;
struct AdjustAdditionalPillaging;
struct AdjustAdjacentCityRiverBuildingProduction;
struct AdjustAdjacentCityRiverDistrictProduction;
struct AdjustAdjacentLevyCombatBonus;
struct AdjustAllBuildingProductionModifier;
struct AdjustAllBuildingsPurchaseCost;
struct AdjustAllDistrictProductionModifier;
struct AdjustAllDistrictsProduction;
struct AdjustAllDistrictsPurchaseCost;
struct AdjustAllGreatWorksTourismModifier;
struct AdjustAllGreatWorksYieldsModifier;
struct AdjustAllProjectsProduction;
struct AdjustAllUnitProductionModifier;
struct AdjustAllUnitsPurchaseCost;
class AdjustAlliancePlayerStrengthModifier;
struct AdjustAnyoneCondemnsFavor;
class AdjustAnyonePlunderFavor;
class AdjustAnyoneTradeToFavor;
class AdjustAttackerStrengthModifier;
struct AdjustAutoThemedBuildingsWithXSlots;
struct AdjustBannedDiplomaticActions;
struct AdjustBannedDiplomaticActionsSpecificCivilization;
struct AdjustBlockEntryUnitType;
class AdjustBonusRate;
struct AdjustBoostAllSpies;
struct AdjustBorderExpansion;
struct AdjustBuildingHousing;
struct AdjustBuildingProduction;
struct AdjustBuildingPurchaseCost;
struct AdjustBuildingSpreadCharges;
struct AdjustBuildingYieldChange;
struct AdjustBuildingYieldModifier;
struct AdjustBuildingYieldModifiersForDistrict;
struct AdjustCO2GenerationReduction;
struct AdjustCanFaithPurchaseDistricts;
struct AdjustChangeResourcePowerProvidedGovernor;
struct AdjustCitiesFreshWaterBonus;
struct AdjustCitiesUrbanDefenses;
struct AdjustCityAirDefenseBonus;
struct AdjustCityAllMilitaryUnitsProduction;
struct AdjustCityAllYieldsChange;
struct AdjustCityAllowedImprovement;
struct AdjustCityAllowedIncomingRegionalStacking;
struct AdjustCityAlwaysLoyal;
struct AdjustCityAmenitiesFromCityStates;
struct AdjustCityAmenitiesFromGovernors;
struct AdjustCityAmenitiesFromGreatPeople;
struct AdjustCityAmenitiesFromReligion;
struct AdjustCityAppeal;
struct AdjustCityAttacksPerTurn;
struct AdjustCityCanPurchaseDistricts;
struct AdjustCityCombatBonus;
struct AdjustCityCorpsArmyProduction;
struct AdjustCityEntertainment;
struct AdjustCityEntertainmentFromWonderAdjacentNextToLake;
struct AdjustCityExtraAccumulate;
struct AdjustCityExtraAccumulateForStrategicDiversity;
struct AdjustCityExtraAccumulateSpecificResource;
struct AdjustCityExtraAmenityForLuxuryDiversity;
struct AdjustCityExtraDistricts;
struct AdjustCityFreePower;
struct AdjustCityFriendlyCombatBonus;
struct AdjustCityGoldFromCitizens;
struct AdjustCityGreatPersonPointsModifier;
struct AdjustCityGreatWorkYield;
struct AdjustCityGreenEnergyTourism;
struct AdjustCityGrowth;
struct AdjustCityHappinessGreatPerson;
struct AdjustCityHappinessYield;
struct AdjustCityHitPoints;
struct AdjustCityHousingFromGreatPeople;
struct AdjustCityHousingFromGreatWorks;
struct AdjustCityHousingPerDistrict;
struct AdjustCityIdentityPerCitizen;
struct AdjustCityIdentityPerTurn;
struct AdjustCityIdentityPressure;
struct AdjustCityIdentityPressureFromAges;
class AdjustCityIgnoreStrategicResourceRequirements;
struct AdjustCityImprovementTourism;
struct AdjustCityInnerDefense;
struct AdjustCityNationalParkTourism;
struct AdjustCityOuterDefense;
struct AdjustCityPopulation;
struct AdjustCityPopulationCreateUnit;
struct AdjustCityPreventBypassOuterDefenses;
struct AdjustCityPreventMeleeAttackOuterDefenses;
struct AdjustCityProductionBuilding;
struct AdjustCityProductionDistrict;
struct AdjustCityProductionUnit;
class AdjustCityProperty;
struct AdjustCityRangedStrike;
struct AdjustCityReligionExtraPromotions;
struct AdjustCityReligionIgnoreCombat;
struct AdjustCityReligionIgnorePressure;
struct AdjustCityReligionOnCapture;
struct AdjustCityReligionPressure;
struct AdjustCityReligiousCombatBonus;
struct AdjustCityReligiousHeal;
struct AdjustCityRequiredPower;
struct AdjustCityResourceHarvestBonus;
struct AdjustCitySettlerConsumePop;
struct AdjustCitySiegeProtection;
struct AdjustCitySpyBonus;
struct AdjustCityStateTradeRouteDistrictYield;
struct AdjustCityStateTradeRouteFlatYield;
struct AdjustCityStrategicResourceRequirementModifier;
struct AdjustCityTourism;
struct AdjustCityTourismLateEras;
struct AdjustCityTourismPerFeature;
struct AdjustCityTradeRouteYieldForDomestic;
struct AdjustCityTradeRouteYieldForInternational;
struct AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational;
struct AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic;
struct AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational;
struct AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic;
struct AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational;
struct AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational;
struct AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational;
struct AdjustCityYieldChange;
struct AdjustCityYieldFromForeignTradeRoutesPassingThrough;
struct AdjustCityYieldFromPoweredBuilding;
struct AdjustCityYieldModifier;
struct AdjustCityYieldModifierFromFaith;
struct AdjustCityYieldModifierPerGovernorTitle;
struct AdjustCityYieldPerDistrict;
struct AdjustCityYieldPerFlood;
struct AdjustCityYieldPerMajorTradePartner;
struct AdjustCityYieldPerPopulation;
struct AdjustCityYieldPerTerrainClassCities;
struct AdjustCityYieldPerTerrainClassCitiesImprovement;
struct AdjustCityYieldPerTerrainType;
struct AdjustCivicBoost;
struct AdjustCondemnProhibited;
struct AdjustCorpsArmyModifiedStrength;
struct AdjustCorpsArmyPrereq;
class AdjustCultureBombConvertsCity;
class AdjustDefenderStrengthModifier;
class AdjustDiplomaticActionPreference;
struct AdjustDisableHealing;
struct AdjustDisableInfluence;
class AdjustDisablePatronage;
struct AdjustDisableSettling;
struct AdjustDistrictAddNavalUnit;
struct AdjustDistrictAdjacentNaturalWonderProduction;
struct AdjustDistrictAirSlots;
struct AdjustDistrictAmenity;
struct AdjustDistrictAttackRange;
struct AdjustDistrictBaseYieldChange;
struct AdjustDistrictBuildingProduction;
struct AdjustDistrictExtraEntertainment;
struct AdjustDistrictExtraRegionalEntertainment;
struct AdjustDistrictExtraRegionalRange;
struct AdjustDistrictExtraRegionalYield;
struct AdjustDistrictGreatPersonPoints;
struct AdjustDistrictHousing;
struct AdjustDistrictPrereq;
struct AdjustDistrictProduction;
class AdjustDistrictProperty;
struct AdjustDistrictTourismAdjacencyYieldModifier;
struct AdjustDistrictTourismChange;
struct AdjustDistrictWithinOneHexEspionageDefenseBonus;
struct AdjustDistrictYieldBasedOnAdjacencyBonus;
struct AdjustDistrictYieldBasedOnAppeal;
struct AdjustDistrictYieldChange;
struct AdjustDistrictYieldModifier;
struct AdjustDuplicateFirstInfluenceToken;
struct AdjustDuplicateInfluenceTokenWhenRivalGovernment;
struct AdjustDuplicateInfluenceTokenWhenSameReligion;
struct AdjustDuplicateInfluenceTokenWhenTradeRouteTo;
struct AdjustEmbarkedUnitMovement;
struct AdjustEscapeBoost;
struct AdjustExtraAccumaltionTerrainModifier;
struct AdjustExtraGreatWorkSlots;
struct AdjustExtraHealGovernor;
struct AdjustExtraStartingPopulationOffHomeContinent;
struct AdjustExtraUnitCopy;
struct AdjustExtraUnitCopyTag;
struct AdjustFaithPeacefulReligionFounders;
struct AdjustFeatureAppealModifier;
struct AdjustFeatureNoImprovementAppealGovernor;
struct AdjustFeaturePrereq;
struct AdjustFlatBonus;
struct AdjustFollowerYieldModifier;
struct AdjustForbidLandRoute;
struct AdjustFreeCivicBoostFirstTradingPostEachCiv;
struct AdjustFreeCivicBoostWonderEra;
struct AdjustFreeTechBoostFirstTradingPostEachCiv;
struct AdjustFreeTechBoostWonderEra;
struct AdjustGainsAllFollowerBeliefs;
struct AdjustGainsFounderBeliefMajorityReligion;
class AdjustGameProperty;
class AdjustGameRealismSetting;
class AdjustGlobalWMDStockpile;
struct AdjustGoldDispersal;
struct AdjustGovernmentSlotType;
struct AdjustGovernmentSlotTypeGrantFavor;
struct AdjustGovernmentSlots;
struct AdjustGovernorAlliancePoints;
struct AdjustGovernorGrievenceScore;
struct AdjustGovernorIdentityPressure;
class AdjustGovernorUseFavor;
struct AdjustGreatPersonGuarantee;
struct AdjustGreatPersonPatronageDiscountPercent;
struct AdjustGreatPersonPointPercent;
struct AdjustGreatPersonPoints;
struct AdjustGreatPersonPointsRefundPercent;
struct AdjustGreatWorkObjectNoTourism;
struct AdjustGreatWorkObjectTourismModifier;
struct AdjustGrievanceDecay;
struct AdjustGrievanceGeneration;
class AdjustHealCharges;
struct AdjustIdentityPerTurnFromNearbyGreatWorks;
struct AdjustIdentityPerTurnFromNearbyWonders;
struct AdjustIgnoreIdentityPressure;
struct AdjustImprovementAmenity;
struct AdjustImprovementGoodyHut;
struct AdjustImprovementHousing;
struct AdjustImprovementProperty;
struct AdjustImprovementValidTerrain;
struct AdjustInfluencePointsPerTurn;
struct AdjustInquisitionStartCharges;
struct AdjustLoyaltyFromGreatWorksCitizenModifier;
struct AdjustModifiedFreePowerInCity;
struct AdjustMostAdvancedStrategicResourceCount;
struct AdjustMultiplyTreasury;
struct AdjustNaturalWonderAmenity;
class AdjustNeutralizeIndefinitely;
struct AdjustNoFreshWaterHousing;
struct AdjustNoGreatPersonPoints;
struct AdjustNumUnitsSupported;
struct AdjustNumberAlliesCombatBonus;
struct AdjustPlayerAddChopYield;
struct AdjustPlayerAllAlliancesProvideSharedVis;
struct AdjustPlayerAllianceFavorMultiplier;
struct AdjustPlayerAlliancePointsForCommonEnemyModifier;
struct AdjustPlayerAlliancePointsForModifier;
struct AdjustPlayerAlliancePointsForTradeModifier;
struct AdjustPlayerAlliedWarWarmongerDiscount;
struct AdjustPlayerAlwaysAllowCommemorationQuestCount;
struct AdjustPlayerAlwaysFullReligiousTourism;
struct AdjustPlayerAlwaysLoyalCoastalHomeContinent;
struct AdjustPlayerAutoThemedBuilding;
struct AdjustPlayerBanChop;
struct AdjustPlayerBanCityProduction;
class AdjustPlayerBanPolicy;
struct AdjustPlayerBanResource;
class AdjustPlayerBanUnitProductionYield;
struct AdjustPlayerBidCostModifier;
struct AdjustPlayerBuffUnitProductionYield;
struct AdjustPlayerBuildingFavor;
struct AdjustPlayerCapital;
struct AdjustPlayerCityTiles;
struct AdjustPlayerCounterSpyYieldAwardPerLevel;
struct AdjustPlayerCulturalIdentityPressureRadiusFromCapital;
struct AdjustPlayerDiplomaticVP;
struct AdjustPlayerEmbarkUnitPass;
struct AdjustPlayerEmergencyFavorModifier;
struct AdjustPlayerEnforceBorders;
class AdjustPlayerEraScore;
struct AdjustPlayerEraScorePerAerodromeBuildingConstructed;
struct AdjustPlayerEraScorePerArmyKilled;
struct AdjustPlayerEraScorePerArtifactExtracted;
struct AdjustPlayerEraScorePerCityReligionConversion;
struct AdjustPlayerEraScorePerCivicBoost;
struct AdjustPlayerEraScorePerContinentDiscovered;
struct AdjustPlayerEraScorePerCorpsKilled;
struct AdjustPlayerEraScorePerCultureBuildingConstructed;
struct AdjustPlayerEraScorePerCurrentCivic;
struct AdjustPlayerEraScorePerCurrentTech;
struct AdjustPlayerEraScorePerDistrictConstructed;
struct AdjustPlayerEraScorePerGreatPersonEarned;
struct AdjustPlayerEraScorePerIndustrialBuildingConstructed;
struct AdjustPlayerEraScorePerNaturalWonderDiscovered;
struct AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR;
struct AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled;
struct AdjustPlayerEraScorePerScienceBuildingConstructed;
struct AdjustPlayerEraScorePerSpySuccessfulMission;
struct AdjustPlayerEraScorePerTechBoost;
struct AdjustPlayerEraScorePerTradeRouteCompleted;
struct AdjustPlayerEraScorePerUnitPromotionEarned;
struct AdjustPlayerExtraFavorPerTurn;
struct AdjustPlayerFaithFromDispersal;
struct AdjustPlayerFavorRefundForSuccessfulResolution;
struct AdjustPlayerFreeGreatPersonPoints;
struct AdjustPlayerFreeResourceImport;
struct AdjustPlayerFreeResourceImportExtraction;
struct AdjustPlayerFullAccessOneStrategic;
class AdjustPlayerGainTilesEnRoute;
struct AdjustPlayerGoldInterestPercent;
struct AdjustPlayerGovernorPoints;
struct AdjustPlayerGreatPersonFavorModifier;
struct AdjustPlayerHealingFromDispersal;
struct AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin;
class AdjustPlayerImmediateTradingPost;
class AdjustPlayerImprovedRouteLevel;
struct AdjustPlayerInternationalTradeRouteYieldModifier;
struct AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity;
struct AdjustPlayerJointWarExperience;
struct AdjustPlayerJointWarPlunder;
struct AdjustPlayerLeviedUnitUpgradeDiscountPercent;
struct AdjustPlayerLevyDiscount;
struct AdjustPlayerLoyaltyMartialLawModifier;
struct AdjustPlayerMaxWarmongerPercent;
struct AdjustPlayerNoCapResource;
class AdjustPlayerNoOccupationPenalties;
struct AdjustPlayerOpenBordersFromInfluence;
struct AdjustPlayerOtherGovernmentIntolerance;
struct AdjustPlayerOverallTourismReduction;
struct AdjustPlayerOwnedBonusResourceAmenities;
struct AdjustPlayerOwnedLuxuryAmenities;
struct AdjustPlayerPolicyFavor;
struct AdjustPlayerPostCombatLoyalty;
struct AdjustPlayerPostPillageLoyalty;
struct AdjustPlayerPreventHarvestResource;
struct AdjustPlayerProgressDiffTradeBonus;
class AdjustPlayerProperty;
struct AdjustPlayerRandomCivicBoostGoodyHut;
struct AdjustPlayerRandomEventsAvoided;
struct AdjustPlayerRandomTechnologyBoostGoodyHut;
struct AdjustPlayerReligiousTourismReduction;
struct AdjustPlayerResourceAccumulationModifier;
struct AdjustPlayerResourceStockpileCap;
struct AdjustPlayerRockBandUnitAlbumSales;
class AdjustPlayerScienceVP;
struct AdjustPlayerScienceVPPerTurn;
struct AdjustPlayerSendInfluenceTokenFavorByBonusType;
struct AdjustPlayerSendTradeRouteFavorByBonusType;
struct AdjustPlayerSkipFreeCityStepModifier;
struct AdjustPlayerSpyBonus;
struct AdjustPlayerStealTechBoosts;
class AdjustPlayerStrengthModifier;
struct AdjustPlayerSuzerainBonusDisabled;
struct AdjustPlayerSuzerainFavorByBonusType;
struct AdjustPlayerSuzerainFavorMultiplier;
struct AdjustPlayerTargetCitySpyYieldPercent;
struct AdjustPlayerTerrainWorkImpassableModifier;
struct AdjustPlayerTokenOnFirstMeeting;
struct AdjustPlayerTokenOnTradeRouteStarted;
struct AdjustPlayerTourism;
struct AdjustPlayerTourismFavor;
struct AdjustPlayerTourismFromNationalParks;
struct AdjustPlayerTradeRouteByBonusTypeModifier;
struct AdjustPlayerTradeRouteDestinationYieldForAllyRoute;
struct AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute;
struct AdjustPlayerTradeRouteOriginYieldForAllyRoute;
struct AdjustPlayerTradeRouteOriginYieldForSuzerainRoute;
struct AdjustPlayerTradeRouteReligiousPressure;
struct AdjustPlayerTradeRouteTourismModifier;
struct AdjustPlayerTradeRouteYieldModifier;
struct AdjustPlayerTradeRouteYieldPerFollower;
struct AdjustPlayerTradeRouteYieldPerImprovementInTargetCity;
struct AdjustPlayerTradeRouteYieldPerPathTile;
struct AdjustPlayerTradeRouteYieldPerPostInForeignCity;
struct AdjustPlayerTradeRouteYieldPerPostInOwnCity;
struct AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic;
struct AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational;
struct AdjustPlayerUnitDistrictPercent;
struct AdjustPlayerUnitProjectPercent;
struct AdjustPlayerUnitUpgradeDiscountPercent;
struct AdjustPlayerUnitUpgradeResourceCostDiscount;
struct AdjustPlayerUnitWonderPercent;
struct AdjustPlayerValidBuilding;
struct AdjustPlayerValidImprovement;
class AdjustPlayerValidUnitBuild;
class AdjustPlayerWMDCount;
struct AdjustPlayerWarmongerMultiplier;
struct AdjustPlayerYieldChange;
struct AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource;
struct AdjustPlayerYieldChangePerTributary;
struct AdjustPlayerYieldChangePerUsedInfluenceToken;
struct AdjustPlayerYieldModifierPerEarnedGreatPerson;
struct AdjustPlayerYieldModifierPerTributary;
struct AdjustPlotPurchaseCost;
struct AdjustPlotPurchaseCostTerrain;
struct AdjustPlotYield;
struct AdjustPolicyAmenity;
struct AdjustPolicyHousing;
struct AdjustPopulationAfterConquest;
struct AdjustPopulationFromPlot;
struct AdjustPreventStructuralDamage;
struct AdjustProjectProduction;
struct AdjustRandomEventModifiedDamageOpposingPlayer;
struct AdjustRandomEventNoUnitDamage;
struct AdjustReligionAmenitiesForMinimumFollowers;
struct AdjustReligionAwardsEnvoy;
struct AdjustReligionAwardsEnvoyReligiousPressure;
struct AdjustReligionBuildingDiscount;
struct AdjustReligionEnableAutoSpread;
struct AdjustReligiousCombatLoss;
struct AdjustReligiousSpreadDistance;
struct AdjustReligiousSpreadStrength;
struct AdjustResourceYieldByCount;
struct AdjustRiverDistrictProduction;
struct AdjustRiverWonderProduction;
struct AdjustRockBandLevelDistrict;
struct AdjustRockBandLevelImprovement;
struct AdjustRockBandLevelNationalPark;
struct AdjustRockBandLevelNaturalWonder;
struct AdjustRockBandTourismBombValueTargetPeace;
struct AdjustSettledForeignContinentUnitClass;
struct AdjustSpaceRaceProjectsProduction;
struct AdjustSpyCounterspyAdjacentLevelBoost;
struct AdjustSpyCounterspyEntireCity;
struct AdjustSpyEstablishTime;
struct AdjustSpyOffensiveOperationTime;
struct AdjustSpyOperationChance;
struct AdjustSpyOperationTime;
struct AdjustTechnologyBoost;
struct AdjustTerrainYieldFromAdjacentImprovements;
struct AdjustTourismBombConvertCity;
struct AdjustTourismBombDistrict;
struct AdjustTourismBombNationalPark;
struct AdjustTourismBombNaturalWonder;
struct AdjustTourismBombRange;
struct AdjustTourismBombValueImprovement;
struct AdjustTradeRouteCapacity;
struct AdjustTradeRouteCapacityOnMeeting;
struct AdjustTradeRouteWaterRange;
struct AdjustTradeRouteYield;
struct AdjustTradeRouteYieldChange;
struct AdjustTradeRouteYieldForDomestic;
struct AdjustTradeRouteYieldForInternational;
struct AdjustTradeRouteYieldFromOthers;
struct AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic;
struct AdjustTradeRouteYieldPerSpecialtyDistrictForInternational;
struct AdjustTradeRouteYieldToOthers;
struct AdjustTraitAmenity;
struct AdjustUnitAdvancedCoastalRaid;
struct AdjustUnitAdvancedPillaging;
struct AdjustUnitAgainstDistrictCombatBonus;
struct AdjustUnitAntiAirStrength;
struct AdjustUnitAttackAndMove;
struct AdjustUnitAttackExperienceModifier;
struct AdjustUnitAttackRange;
struct AdjustUnitBarbarianCombat;
struct AdjustUnitBuildCharges;
struct AdjustUnitBypassCombatUnit;
struct AdjustUnitBypassWalls;
struct AdjustUnitBypassWallsPromotionClass;
struct AdjustUnitCannotAttack;
struct AdjustUnitClearTerrainStartMovement;
class AdjustUnitCombatCapture;
struct AdjustUnitCombatStrength;
class AdjustUnitCombatStrengthForEra;
class AdjustUnitCombatUnitCapture;
struct AdjustUnitConvertsBarbarians;
class AdjustUnitDamage;
struct AdjustUnitDiploVizCombatModifier;
struct AdjustUnitDirectLoyaltyDamage;
class AdjustUnitDisasterCharges;
struct AdjustUnitDomainProduction;
struct AdjustUnitEnableWallAttack;
struct AdjustUnitEnableWallAttackPromotionClass;
class AdjustUnitEnableWallAttackWholeGame;
struct AdjustUnitEnableWallAttackWholeGamePromotionClass;
struct AdjustUnitEnableWallAttackWholeGameSameReligion;
struct AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass;
struct AdjustUnitEnemyTerritoryStartMovement;
struct AdjustUnitEnterForeignLands;
class AdjustUnitEraStrengthModifier;
struct AdjustUnitEscortMobility;
struct AdjustUnitEvictPercent;
struct AdjustUnitExertZoc;
struct AdjustUnitExperienceLevel;
struct AdjustUnitExperienceModifier;
struct AdjustUnitExtractSeaArtifacts;
struct AdjustUnitFaithOnDistrictPlunder;
struct AdjustUnitFaithOnImprovementPlunder;
struct AdjustUnitFightWhileEmbarked;
struct AdjustUnitFlankingBonusModifier;
struct AdjustUnitForceRetreat;
struct AdjustUnitForeignSpread;
struct AdjustUnitFriendlyTerritoryCombat;
struct AdjustUnitFriendlyTerritoryStartMovement;
struct AdjustUnitGrantExperience;
struct AdjustUnitGreatPeoplePointsPerKill;
struct AdjustUnitGreatPeoplePointsPerKillStrength;
struct AdjustUnitGreatPersonCharges;
struct AdjustUnitHeal;
struct AdjustUnitHealingModifiers;
struct AdjustUnitHealingReligionModifiers;
struct AdjustUnitHiddenVisibility;
struct AdjustUnitHolyCitiesCombatModifier;
struct AdjustUnitIgnoreCliffWalls;
struct AdjustUnitIgnoreRangedVsDistrictPenalty;
class AdjustUnitIgnoreResourceMaintenance;
struct AdjustUnitIgnoreRivers;
struct AdjustUnitIgnoreShores;
struct AdjustUnitIgnoreStrategicResourceLevied;
struct AdjustUnitIgnoreTerrainCost;
struct AdjustUnitIgnoreZoc;
struct AdjustUnitInitiationYield;
struct AdjustUnitInitiationYieldPopulation;
struct AdjustUnitJumpAbility;
struct AdjustUnitLandVictorySpread;
struct AdjustUnitMaintenanceDiscount;
class AdjustUnitMaxLevel;
struct AdjustUnitMilitaryFormation;
struct AdjustUnitMilitaryPoliciesCombatModifier;
struct AdjustUnitMoveAndAttack;
struct AdjustUnitMovement;
struct AdjustUnitNWDeferredCharges;
struct AdjustUnitNeighborCombatModifier;
struct AdjustUnitNoForeignSpread;
struct AdjustUnitNoReductionForDamage;
struct AdjustUnitNumAttacks;
struct AdjustUnitOwner;
struct AdjustUnitParadropAbility;
struct AdjustUnitPerLuxuryAttackModifier;
struct AdjustUnitPerUnusedMovementCombatBonus;
struct AdjustUnitPillageDistrictModifier;
struct AdjustUnitPillageImprovementModifier;
struct AdjustUnitPlunderYields;
struct AdjustUnitPostCombatHeal;
class AdjustUnitPostCombatYield;
struct AdjustUnitPostTourismBombLoyalty;
struct AdjustUnitProduction;
struct AdjustUnitPromoteNoFinishMoves;
class AdjustUnitProperty;
struct AdjustUnitPurchaseCost;
struct AdjustUnitRaiding;
struct AdjustUnitRelicUponDeath;
struct AdjustUnitSeaMovement;
struct AdjustUnitSeeHidden;
struct AdjustUnitSeeThroughFeatures;
struct AdjustUnitSeeThroughTerrain;
struct AdjustUnitSight;
struct AdjustUnitSpreadCharges;
class AdjustUnitStrengthFromCulturalIdentity;
struct AdjustUnitStrengthReductionForDamageModifier;
struct AdjustUnitSupportBonusModifier;
struct AdjustUnitTagEraProduction;
struct AdjustUnitTradeRoutePlunderImmunity;
struct AdjustUnitUpgradeGoodyHut;
struct AdjustUnitValidTerrain;
struct AdjustUnitWMDProtection;
struct AdjustUnitWaterProtection;
struct AdjustUnitsReligiousStrengthByRelionType;
struct AdjustValidFeaturesDistricts;
class AdjustValidFeaturesWonders;
struct AdjustWMDMaintenanceModifier;
struct AdjustWarWeariness;
struct AdjustWaterHousing;
struct AdjustWonderAdjacentNaturalWonderProduction;
struct AdjustWonderEraProduction;
struct AdjustWonderProduction;
struct AdjustWonderYieldChange;
struct AdjustYieldByNumberOfResources;
struct AdjustYieldPerTourismBomb;
struct AdoptAllyFoundedReligions;
struct AllDistrictsCultureBomb;
struct AllianceEffect;
struct AllianceGrantSharedVis;
struct AlliancePlayerCultureSharingWithAlly;
struct AlliancePlayerEnvoyPointsPerAllyTributary;
struct AlliancePlayerFaithIncomeFromAllyReligion;
struct AlliancePlayerReligiousPressure;
struct AlliancePlayerResearchAgreement;
struct AlliancePlayerScienceForAllyTechs;
struct AlliancePlayerTourismSharingWithAlly;
struct AlliancePlayersShareSuzerain;
class AssignCityProperty;
class AssignDistrictProperty;
class AssignGameProperty;
class AssignPlayerProperty;
class AssignUnitProperty;
class AttachModifierEffect;
class AttachModifierIfPromotionClassMatches;
class AttachModifierPlotUnitsEffect;
class AttachModifierToAdjacentPlotUnits;
class AttachModifierToMinorCivBonusType;
class AttachModifierToPlayerType;
class AttachUnitModifier;
struct BaseEffect;
struct BecomeCitySuzerain;
struct BeliefEffect;
struct ChangeUnitOperationAvailable;
struct CityAdjustBuildingFeatureYieldChange;
struct CityEffect;
class CityGrantHero;
struct CityGrantRandomResourceProduct;
struct CityLevyUnitsInTerritory;
struct CityRecommissionReactor;
class CityRemoveOtherReligions;
class DiplomacyAgendaAmbiorixArmy;
class DiplomacyAgendaAngevinEmpire;
class DiplomacyAgendaArchipelagicState;
class DiplomacyAgendaAyyubidDynasty;
class DiplomacyAgendaBlackQueen;
class DiplomacyAgendaBullMoose;
class DiplomacyAgendaBushido;
class DiplomacyAgendaCanadianExpeditionary;
class DiplomacyAgendaEndToSuffering;
class DiplomacyAgendaEnvironment;
class DiplomacyAgendaEthiopianHighlands;
class DiplomacyAgendaExploitative;
class DiplomacyAgendaFlatEarther;
class DiplomacyAgendaHammurabiDistricts;
class DiplomacyAgendaHornChestLoins;
class DiplomacyAgendaHorseLord;
class DiplomacyAgendaKaitiakitanga;
class DiplomacyAgendaKublaiPax;
class DiplomacyAgendaLastVikingKing;
class DiplomacyAgendaLawgiver;
class DiplomacyAgendaLordMines;
class DiplomacyAgendaMagnificences;
class DiplomacyAgendaOpportunist;
class DiplomacyAgendaOptimusPrinceps;
class DiplomacyAgendaParanoid;
class DiplomacyAgendaPatronArts;
class DiplomacyAgendaPerpetuallyOnGuard;
class DiplomacyAgendaQueenNile;
class DiplomacyAgendaRavenBanner;
class DiplomacyAgendaShortLifeGlory;
class DiplomacyAgendaSimonBolivar;
class DiplomacyAgendaTrieuDefender;
class DiplomacyAgendaTurtler;
class DiplomacyAgendaWithShieldOrOnIt;
class DiplomacyAgendaZealot;
struct DiplomacyArchaeology;
struct DiplomacyBaseEffect;
struct DiplomacyBrokenPledge;
struct DiplomacyBrokenPromise;
class DiplomacyConvertCity;
class DiplomacyCulturalId;
struct DiplomacyEspionage;
struct DiplomacyForceIncursion;
struct DiplomacyGovernments;
struct DiplomacyKeptPledge;
struct DiplomacyKeptPromise;
struct DiplomacyNewWarmonger;
struct DiplomacyNoPledge;
struct DiplomacyNoPromise;
struct DiplomacyOneSidedTrades;
struct DiplomacyRandomEffect;
struct DiplomacySettledCities;
struct DiplomacySimpleEffect;
class DiplomacyTension;
struct DiplomacyThirdPartyEffects;
struct DiplomacyThirdPartyWarmonger;
struct DiplomacyTradeRelations;
struct DisableGrievanceDecay;
struct DistrictAdjacency;
struct DistrictEffect;
struct DoNothing;
struct EnableBuildingFaithPurchase;
struct EnableSpecificBuildingFaithPurchase;
struct EnableUnitFaithPurchase;
struct ExploreEntireMap;
struct FeatureAdjacency;
struct FoundForeignContinentCityTradeRouteCapacity;
struct GameEffect;
struct GoldenAgeTradeRouteCapacity;
struct GovernorAdjustCityCopyLuxuriesForImport;
struct GovernorAdjustCityCopyStrategicsForImport;
struct GovernorAdjustCityTokensGranted;
struct GovernorAdjustCityTokensGrantedModifier;
struct GovernorAdjustIdentityPerTitle;
struct GovernorEffect;
struct GrantAbility;
struct GrantAirSlots;
struct GrantAllTechnologyBoostByEra;
struct GrantBoostWithGreatPerson;
struct GrantCityLoyalty;
class GrantCityOwnerInfluenceTokenWonder;
struct GrantCityRoadToCapital;
struct GrantCityTradingPost;
struct GrantCityYieldBuildingCreated;
struct GrantCityYieldUnitCreated;
struct GrantCombatAdjacency;
struct GrantFreeBuilding;
struct GrantFreeBuildingIgnore;
struct GrantFreeCheapestBuilding;
struct GrantFreeEnvoysHere;
struct GrantFreeGreatPersonClassInCity;
struct GrantFreeResourceExtracted;
struct GrantFreeResourceFromUnitPlot;
struct GrantFreeResourceInCity;
struct GrantFreeResourceVisibility;
struct GrantFreeUnitByClass;
class GrantFreeUnitByDomain;
struct GrantFreeUnitInCity;
class GrantFreeUnitOnPlot;
struct GrantHealAfterAction;
struct GrantImprovementAdjacentYields;
struct GrantInfluenceToken;
struct GrantInfluenceTokenLevyMilitary;
struct GrantPlayerFaithFromHarvest;
struct GrantPlayerFaithFromRemoveFeature;
struct GrantPlayerFreeResourceExtracted;
struct GrantPlayerRandomCivic;
struct GrantPlayerRandomTechnology;
struct GrantPlayerReligiousPressureGreatPersonActivated;
struct GrantPlayerSpecificTechBoostGreatPerson;
struct GrantPlayerSpecificTechnology;
class GrantPlayerYieldUnitCost;
struct GrantPlot;
struct GrantProductionInCity;
struct GrantPromotion;
struct GrantRandomCivicBoostByEra;
struct GrantRandomCivicBoostsOnNewEra;
struct GrantRandomTechnologyBoostByEra;
struct GrantRandomTechnologyBoostsOnNewEra;
struct GrantRelic;
struct GrantReligiousPressureVersusEmergencyMembers;
struct GrantRouteInRadius;
struct GrantSpy;
class GrantStrengthPerAdjacentUnitType;
struct GrantTourismPerExcessLuxuries;
struct GrantUnitByClassAndApplyAbility;
struct GrantUnitFeatureYield;
struct GrantUnitInEachDistrict;
struct GrantUnitNaturalWonderYield;
struct GrantUnitTerrainYield;
struct GrantUnitTypeUnlimitedPromotionChoices;
struct GrantUnitWithExperience;
struct GrantYield;
struct GrantYieldBasedOnCurrentYieldRate;
struct GrantYieldPerExcessLuxuries;
struct GrantYieldPerFeatureTypeInCity;
struct GrantYieldPerGreatWorkInCity;
class GrantYieldPerResourceTypeInCity;
struct ImprovementAdjacency;
struct KillEmergencyTargetSpyInCity;
class MapRemoveCliffsInDirection;
struct NaturalWonderRelic;
struct NoCultureBorderExpansion;
struct PlayerAdjustEnvoysNonSpecialty;
struct PlayerAdjustFavorFromDelegations;
struct PlayerAdjustFavorFromEmbassies;
struct PlayerAdjustFeatureRequiredForSpecialtyDistricts;
struct PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed;
struct PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept;
struct PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity;
struct PlayerAdjustSpecificDistrictGrantEnvoys;
struct PlayerAdjustYieldFromDelegations;
struct PlayerAdjustYieldFromEmbassies;
class PlayerDiscoverHero;
struct PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass;
struct PlayerDistrictCreateUnit;
struct PlayerDistrictCreateYield;
struct PlayerEffect;
struct PlayerSendOutGoldToEmergenciesOfType;
struct PlayerUnitBuildDisabled;
struct PlayerUnitsGrantRandomBasePromotion;
struct PurchaseProductionInCity;
struct ReplaceGovernmentSlotType;
class RestoreUnitMovement;
struct RiverAdjacency;
class StealPopOnPlotToCreateUnit;
struct TerrainAdjacency;
struct TooltippedTrackedValue;
class TradeRouteCancel;
struct TradeRouteDisable;
struct TradeRouteEffect;
struct TreatCapitalAsHolyCity;
struct TreatHolySiteAsHolyCity;
class TriggerGameMechanic;
struct UnitEffect;
struct UnitTeleport;
struct UnitTransferCityAsGiftAndApplyModifier;
enum class IgnoreTypes : int;
enum class StrengthTypes : int;
}

namespace GameEffects::Factories {
struct DynamicModifierFactory;
template<class> class CollectionFactory;
template<class> class EffectFactory;
template<class> class RequirementFactory;
template<class> class RequirementSetFactory;
}

namespace GameEffects::LexicalConversion {
enum class LexicalType : int;
}

namespace GameEffects::Logging {
enum class LogPriority : int;
}

namespace GameEffects::Modifiers {
class DynamicModifier;
struct DynamicModifierComparator;
// Native one-byte class in GameEffects_Modifiers_DynamicModifier.h:57.
struct DynamicModifierDummy_t {};
class TrackedSubject;
}

namespace GameEffects::Objects {
struct Alliance;
struct ArtifactExtraction;
struct Belief;
struct City;
struct CombatResults;
struct Congress;
struct District;
struct Emergency;
struct Game;
class Governor;
struct Improvement;
struct ModifierObject;
struct Player;
struct PlotYields;
struct PotentialTradeRoute;
struct ProposedCombat;
struct Team;
struct TradeRoute;
struct Unit;
struct UnitDeath;
}

namespace GameEffects::RequirementSets {
class SimpleRequirementSet;
class TestAll;
class TestAny;
}

namespace GameEffects::Requirements {
class AdjacentPlotRequirement;
struct AllianceAtWarWithCombatTarget;
class AllianceCityHasRouteBetweenAllies;
struct AllianceNotCombatTargetReligion;
class AllianceSharesSecretSociety;
struct Ally;
struct AlwaysMet;
struct AttackerPlotImprovementDefenseStrength;
struct AttackerPlotImprovementTypeMatches;
class AttackerPlotRequirement;
struct CityConverted;
class CityFollowsPantheon;
class CityFollowsReligion;
class CityHasAnyWonder;
class CityHasBuilding;
class CityHasBuildingTier;
class CityHasCounterspy;
class CityHasDistrict;
class CityHasFeature;
class CityHasFullLoyalty;
class CityHasGarrisonUnit;
class CityHasGovernor;
class CityHasGovernorWithXTitles;
class CityHasHighAdjacencyDistrict;
class CityHasNationalPark;
class CityHasResourceTypeImproved;
class CityHasSpecificGovernorPromotion;
class CityHasXFeatureType;
class CityHasXPopulation;
class CityHasXSpecialtyDistricts;
class CityHasXTerrainType;
class CityIsOriginalCapital;
class CityIsOwnerCapitalContinent;
class CityIsPowered;
class CityIsProducingProject;
struct CityLiberated;
class CityLocationMatches;
struct CityOccupied;
struct CityOriginalOwner;
struct CityOwnerAllyIsAtWar;
struct CityRazed;
struct CityTransferTypeMatches;
struct CivilizationLevel;
struct CollectionAllMet;
struct CollectionAnyMet;
struct CollectionCountAtLeast;
struct CollectionCountEquals;
struct CollectionCountGreaterThan;
class CollectionRequirement;
struct CombatAttackerIsEmergencyMember;
struct CombatAttackerIsEmergencyMemberWithScore;
struct CombatAttackerIsPlayer;
struct CombatDefenderIsEmergencyMember;
struct CombatDefenderIsEmergencyMemberWithScore;
struct CombatDefenderIsPlayer;
class CombatOtherPlayerIsHuman;
class CombatResultsAttackingUnitHasTag;
class CombatResultsDefenderIsDistrict;
struct CombatResultsUnitDied;
struct CombatTypeMatches;
struct CombatVersusTypeMatches;
class ConstRequirement;
class CultureBombed;
struct DeclaredFriend;
struct DefensivePact;
struct Delegation;
struct DemandReceived;
struct Denounced;
struct DenouncedFriend;
struct DistrictTypeMatches;
class EraIs;
struct EspionageIntrusionDetected;
class FoundedNoReligion;
struct FriendlyCityOccupied;
class GameClimateLevelAtLeast;
class GameEraAtLeast;
struct GameEraAtLeastExpansion;
struct GameEraAtMostExpansion;
struct GameEraIs;
struct GameHasCivilizationOrLeaderTrait;
class GameIsMultiplayer;
class GameTurnAtLeast;
class GameTurnMaxReached;
class GameVictoryEnabled;
struct GreatPersonTypeMatches;
struct HadFriendlyMeeting;
struct MapHasFeature;
class Met;
class NearCultureBorder;
struct NeverMet;
class NotMet;
struct OpenBorders;
struct OpponentEraAgeMatches;
struct OpponentEraAtLeast;
struct OpponentIsBarbarian;
struct OpponentIsDistrict;
struct OpponentIsFortified;
struct OpponentIsFreeCity;
struct OpponentIsMinorCiv;
struct OpponentIsOtherReligion;
struct OpponentIsStronger;
struct OpponentIsWounded;
struct OpponentUnitDomainMatches;
struct OpponentUnitPromotionClassMatches;
struct OpponentUnitTagMatches;
struct OpponentUnitTypeMatches;
struct OpponentWasKilled;
class PlayerAllianceLevelWithPlayer;
class PlayerAlwaysAllowedCommemorationQuest;
class PlayerAtWarAndHaveMet;
struct PlayerAtWarWithEmergencyPlayer;
class PlayerAtWarWithNeighbor;
class PlayerAttackedContinent;
class PlayerBuiltWonder;
class PlayerCanEverEarnGreatPersonClass;
class PlayerCityStateProtector;
class PlayerCivilized;
class PlayerCoastalCities;
class PlayerCompetingMinors;
class PlayerConqueredXCityStates;
class PlayerConqueringAllyingMinors;
class PlayerDealEnacted;
class PlayerDeclaredWar;
class PlayerDefaultDefeat;
class PlayerDiploVPLead;
class PlayerDistrictThreshold;
class PlayerDominationVictory;
class PlayerEnvironment;
class PlayerEraAtLeast;
class PlayerExploitation;
class PlayerExplorationLead;
class PlayerFavorLead;
class PlayerFinishedResearch;
class PlayerFoundedNoReligion;
class PlayerFoundedOurReligion;
class PlayerFoundedReligionWithBelief;
struct PlayerGotFirstPlaceInEmergency;
class PlayerGotGreatPerson;
struct PlayerGotHighTierScoreInEmergency;
struct PlayerGotLowTierScoreInEmergency;
class PlayerHandicapAtOrAbove;
class PlayerHappinessLead;
class PlayerHasActiveAllianceOfAtLeastLevel;
class PlayerHasAtLeastNumBuildings;
class PlayerHasAtLeastNumCities;
class PlayerHasAtLeastNumMilitaryUnits;
class PlayerHasBuilding;
class PlayerHasCityOnEmergencyPlotContinent;
class PlayerHasCivic;
struct PlayerHasCivilizationOrLeaderTrait;
class PlayerHasCompStompVictory;
class PlayerHasCompletedProject;
class PlayerHasDarkAge;
class PlayerHasDesiredLuxury;
class PlayerHasDistrict;
struct PlayerHasEnvoyWithEmergencyPlayer;
class PlayerHasFeature;
class PlayerHasGivenInfluenceTokens;
class PlayerHasGoldenAge;
class PlayerHasGoldenHordeVictory;
class PlayerHasGreatPerson;
class PlayerHasHighestRankInAnyVictory;
class PlayerHasHighestScore;
class PlayerHasImprovement;
class PlayerHasManyAlliances;
class PlayerHasMet;
class PlayerHasMostPromotionClass;
class PlayerHasMostReligionFollowers;
class PlayerHasMostWMDCityHits;
class PlayerHasPantheon;
class PlayerHasResourceImproved;
class PlayerHasResourceOwned;
class PlayerHasResourceVisibility;
class PlayerHasSameGovernment;
class PlayerHasScienceVP;
class PlayerHasTechnology;
class PlayerInJointEmergency;
class PlayerIncomeLead;
class PlayerIsAtPeace;
class PlayerIsAtPeaceWithAllMajors;
class PlayerIsAtWar;
struct PlayerIsAttacking;
class PlayerIsBarbarian;
class PlayerIsCloseToVictory;
class PlayerIsDifferentSecretSociety;
struct PlayerIsEmergencyMemberWithScore;
class PlayerIsEmergencyTarget;
class PlayerIsHuman;
class PlayerIsMajor;
class PlayerIsMinor;
class PlayerIsNeighbor;
class PlayerIsNotWarmonger;
class PlayerIsReligionFounder;
class PlayerIsSameReligion;
class PlayerIsSameSecretSociety;
struct PlayerIsSameSex;
class PlayerIsSharingInfo;
class PlayerIsSuzerain;
class PlayerIsSuzerainBonusEnabled;
class PlayerIsSuzerainOfX;
class PlayerIsSuzerainXType;
class PlayerIsTeamMember;
class PlayerLeaderTagMatches;
class PlayerLeaderTypeMatches;
class PlayerMajorityReligionIsOwner;
class PlayerMeetsScoreThreshold;
class PlayerMetXTurnsAgo;
class PlayerMilitaryStrengthLead;
class PlayerMountainCities;
class PlayerNotCompetingMinors;
class PlayerNotInvolvedMinors;
class PlayerNukeLover;
class PlayerOnNonHomeContinent;
class PlayerOwnsObject;
class PlayerPeacefulOnContinent;
class PlayerPillageLead;
class PlayerPopulationLead;
class PlayerReligionNotReceived;
class PlayerReligionReceived;
class PlayerSharesHomeContinent;
class PlayerStandingArmyLead;
class PlayerTourismLead;
class PlayerTurnStarted;
class PlayerTypeMatches;
class PlayerWallThreshold;
class PlayerWithShieldOrOnIt;
class PlayerYieldLead;
struct PlotAdjacentBuildingTypeMatches;
struct PlotAdjacentDistrictTypeMatches;
struct PlotAdjacentFeatureTypeMatches;
struct PlotAdjacentFriendlyTerritory;
struct PlotAdjacentFriendlyUnitTagMatches;
struct PlotAdjacentFriendlyUnitTypeMatches;
struct PlotAdjacentImprovementTypeMatches;
struct PlotAdjacentResourceClassTypeMatches;
class PlotAdjacentTerrainTypeMatches;
struct PlotAdjacentToCoast;
struct PlotAdjacentToLake;
struct PlotAdjacentToMountain;
struct PlotAdjacentToNaturalWonder;
struct PlotAdjacentToOwner;
struct PlotAdjacentToOwnerAtWar;
struct PlotAdjacentToRiver;
struct PlotAdjacentToWonder;
struct PlotAdjacentUnitTypeMatches;
class PlotAnyAdjacentResource;
struct PlotDistrictIsDefended;
struct PlotDistrictIsFunctioning;
struct PlotDistrictTagMatches;
struct PlotDistrictTypeMatches;
struct PlotFeatureTagMatches;
struct PlotFeatureTypeMatches;
struct PlotHasAnyDistrict;
struct PlotHasAnyFeature;
struct PlotHasAnyImprovement;
struct PlotHasAnyResource;
struct PlotHasFallout;
struct PlotImprovedResourceClassTypeMatches;
class PlotImprovementTagMatches;
struct PlotImprovementTypeMatches;
class PlotIsAppealBetween;
struct PlotIsCoast;
struct PlotIsCoastalLand;
struct PlotIsFreshWater;
struct PlotIsHills;
struct PlotIsImpassable;
struct PlotIsLake;
struct PlotIsMountain;
struct PlotIsOwnerCapitalContinent;
class PlotNearCapital;
struct PlotNearbyFriendlyUnitTagMatches;
class PlotPropertyMatches;
class PlotRequirement;
struct PlotResourceClassTypeMatches;
struct PlotResourceTagMatches;
struct PlotResourceTypeMatches;
struct PlotResourceVisible;
struct PlotTerrainClassMatches;
struct PlotTerrainTypeMatches;
struct PlotUnitCityHasAnyDistrict;
struct PlotUnitCityHasDistrictSameOwner;
struct PlotUnitEmbarked;
struct PlotUnitFlanked;
struct PlotUnitTypeMatches;
class PlotWonderEra;
class RandomValueLessThan;
struct RequirementSetIsMet;
struct ResidentEmbassy;
class SimpleRequirement;
class SpecificLeaderEliminated;
class TeamConqueredXCityStates;
class TeamDiplomaticVictory;
class TeamDominationVictory;
class TeamHasAncientRivalsVictory;
class TeamHasHighestScore;
class TeamHasMostPromotionClass;
class TeamHasMostReligionFollowers;
class TeamHasMostTerritory;
class TeamHasMostWMDCityHits;
class TouristsExceedStaycationers;
class TradeRouteBetweenAllianceMembers;
class TradeRouteBetweenEmergencyMemberAndTarget;
class TradeRouteBetweenEmergencyMembers;
class TradeRouteDestinationIsCityState;
struct UnitAdjacentToOwnerTerritory;
struct UnitDamageMinimum;
class UnitDeathKilledBySpecificUnitType;
class UnitDeathKilledByUnit;
class UnitDeathSpecificUnitType;
class UnitDeathXTurnsAgo;
struct UnitDomainMatches;
struct UnitEmbarked;
struct UnitEraTypeMatches;
class UnitFormationClassMatches;
class UnitHasAbility;
class UnitHasPromotion;
struct UnitInEmergencyTargetTerritory;
struct UnitInEnemyTerritory;
struct UnitInFormation;
struct UnitInOwnerTerritory;
struct UnitIsBarbarian;
struct UnitIsCombat;
struct UnitIsLevied;
struct UnitNearReligiousCity;
struct UnitOnCoast;
struct UnitOnHomeContinent;
class UnitPlotHasNationalPark;
struct UnitPromotionClassMatches;
struct UnitTagMatches;
struct UnitTypeMatches;
enum class EraAgeTypes : int;
using GetCompStompScoreFunction = fastdelegate::FastDelegate1<const GameCore::Player::Instance*, int>;
using GetHordeScoreFunction = fastdelegate::FastDelegate1<const GameCore::Player::Instance*, int>;
using PlayerInstancePtrVec = eastl::vector<const GameCore::Player::Instance*, eastl::allocator>;
using PlayerScoreVec = std::vector<std::tuple<GameCore::Player::Instance*, int>>;
struct TeamListPtrVec;
}

namespace Hex {
class GridPolicy_Base;
class SquareGridPolicyX_OptionalWrapX;
template<class, class> class DynamicHexGrid;
template<class, class> class HexGridData;
}

namespace Platform {
class Allocator;
class CriticalSection;
class Job;
using JobListHandle = std::uintptr_t;
class JobSet;
class MemoryBuffer;
}

namespace Serialization {
class IStream;
class OStream;
}

namespace Types {
struct guid_t {
    std::uint32_t data1;
    std::uint16_t data2, data3;
    std::uint8_t data4[8];
    bool operator==(const guid_t&) const = default;
};
using GUID = guid_t;
static_assert(sizeof(GUID) == 16 && offsetof(GUID, data4) == 8);
struct IOPath;
}

namespace GameCore::Definition {
using CivilizationReference = const Civilization*;
using ImprovementReference = const Improvement*;
}

namespace GameCore::LocalOptions {
using MapType = ::Data::TypedVariantKeyedContainer;
}

namespace GameCore::Lua {
struct TempUnitArray;
}

namespace GameCore::Lua::Utility {
using NumberOrHashArray = std::vector<int>;
using PropertyMap = ::Data::TypedVariantKeyedContainer;
}

namespace GameCore::Rules::Cities {
class Instance;
}

namespace GameCore::Rules::Civics {
class Instance;
}

namespace GameCore::Rules::Civilizations {
class Instance;
}

namespace GameCore::Rules::Governments {
class Instance;
}

namespace GameCore::Rules::Religions {
class Instance;
}

namespace GameCore::Rules::Techs {
class Instance;
}
