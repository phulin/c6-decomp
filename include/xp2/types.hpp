#pragma once

#include <cstddef>
#include <cstdint>

namespace xp2 {

// Unavailable native dependencies keep their full DWARF spelling as type identity.
template<std::size_t N>
struct Name {
    char text[N];
    constexpr Name(const char (&s)[N]) {
        for (std::size_t i = 0; i < N; ++i) text[i] = s[i];
    }
};

template<Name> struct Type {};
template<Name> struct Specialization {};

[[noreturn]] void unimplemented(std::uintptr_t rva) noexcept;

namespace Database {
struct IDatabaseConnection1 {};
struct IDatabaseFunctionContext1 {};
struct IDatabaseQuery1 {};
struct LogTypes {};
struct QueryCache {};
struct XMLSerializer {};
}

namespace GameCore {
class DatabaseLogger;
class DroughtID;
class ImprovementInitializationParameters;
class LayeredPlotCoord;
class NationalParkID;
class OneOffID;
class Random;
class Stopwatch;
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
enum class GossipTypes : int;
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
enum class UnitPromotionClassTypes : int;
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
struct ContinentStartInfoList {};
struct FixedPoint {};
struct FixedPointBufferVector {};
struct HashID {};
struct IDType {};
struct IdList {};
struct IntRange {};
struct LocalizationString {};
struct PlotCoord {};
template<class> class AutoRegister;
template<class> class CachedValue;
template<class> class IndexList;
template<class> class InitializeOnUse;
template<class> class Optional;
template<class> class ParentPtr;
template<class> class StaticRegistry;
template<class> class TPlotCoord2;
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
class CityBuild;
class CityDistrictProductionEffect;
class CityDistrictsAnalyzer;
class CityEvaluationJob;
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
class CityManager;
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
class Diplomatic;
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
class Economic;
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
class GlobalAi;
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
class Religious;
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
class ValueManager;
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
struct ActionList {};
struct AiMapChanges {};
struct AiTargetList {};
struct AvailableUnitsVector {};
struct BoostFunction {};
struct CombatOrderVector {};
struct EfficiencyInfoList {};
struct GameCollectionAnalysis {};
struct InfluenceVector {};
struct ShouldContinueFunction {};
struct TriggeredTreeVector {};
struct UnitVector {};
template<class> class RegionEvaluator;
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
struct AddGoalTechData {};
struct ArcheologistDigData {};
struct ArcheologistDonateData {};
struct BarbarianRaidingScoreData {};
struct BarbarianRecruitData {};
struct BarbarianSpawnRateData {};
struct BuildFromCityData {};
struct BuildImprovementData {};
struct BuildMilitaryImprovementData {};
struct BuildProductionData {};
struct CancelContractData {};
struct CheckPlotData {};
struct ChooseCityData {};
struct ChooseImprovementData {};
struct CityAttackUnitsData {};
struct CityBuildRailroadData {};
struct ClearPlotData {};
struct ConcurrentNodeData {};
struct ContractData {};
struct DecisionState {};
struct DecodeTriggerData {};
struct DiplomacyData {};
struct FindTargetsData {};
struct FindUnitsData {};
struct GarrisonCityData {};
struct GetterData {};
struct HasGreatPersonData {};
struct HasInquisitionData {};
struct HasPlayerAbilityData {};
struct InDifficultyData {};
struct IntervalData {};
struct IsAtWarData {};
struct IsCityThreatenedData {};
struct IsNearFalloutData {};
struct LaunchInquisitionData {};
struct LaunchNukesData {};
struct LockUnitsData {};
struct LuaScriptData {};
struct MakeFormationData {};
struct MoveUnitData {};
struct NavalChooseTargetData {};
struct NotifyOwnerData {};
struct OperationAirAssaultData {};
struct OperationAttackUnitsData {};
struct OperationChangeTargetData {};
struct OperationIsReadyData {};
struct OperationMoveData {};
struct OperationNavalEscortData {};
struct OperationPillageData {};
struct OperationProtectUnitsData {};
struct ProtectUnitData {};
struct PurchasePlotData {};
struct RecruitUnitsData {};
struct ReservePlotData {};
struct RunBehaviorTreeData {};
struct SequenceNodeData {};
struct SettleActionData {};
struct SpyChooseMissionData {};
struct SpyDoOperationData {};
struct SpyMoveToCityData {};
struct TurnLimitData {};
struct UnitPriorityList {};
struct UpgradeUnitsData {};
struct UseGreatPersonData {};
template<class> class BehaviorTreePriority;
template<class> class BlackboardData;
template<class> class BlackboardVector;
template<class> class SharedData;
}

namespace GameCore::AI::Control {
class Callbacks;
class CivicResearchContract;
class Contract;
class DiplomaticActionContract;
class Factory;
class Handle;
class Instance;
class Manager;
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
struct OperationDefList {};
}

namespace GameCore::AI::Planning {
class Instance;
class Manager;
class PlotsOnly;
class UnitPlanningJob;
struct InstanceArray {};
struct PlannerInUseVector {};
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
class CampLocation;
class CampLocationEvaluation;
class ClansManager;
class Instance;
class Manager;
class UniqueUnitClaimData;
struct UniqueUnitClaimList {};
}

namespace GameCore::Barbarian::Properties {
enum class Names : int;
}

namespace GameCore::Boost {
class Manager;
enum class TriggerType : int;
}

namespace GameCore::Cache {
class Dispatcher;
class Entry;
class EventStreamPolicy;
template<class> class BlockAllocatorEventStreamNodePolicy;
template<class> class KeyedBlockContainer;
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
struct BuildQueueNode {};
struct BuildQueueType {};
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
struct ParameterMap {};
}

namespace GameCore::Cache::Diplomacy::Deal {
class Manager;
struct DealArray {};
struct DealRef {};
struct ItemArray {};
struct ItemRef {};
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
struct InstanceEntry {};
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
struct CivicList {};
struct GameID {};
struct GrievanceLogItem {};
struct TeamVictoryProgress {};
struct TechList {};
}

namespace GameCore::Cache::Game::Climate {
class ClimateDataHandler;
class DroughtUpdateData;
class Manager;
class StormUpdateData;
struct AtmosphereModel {};
struct CarbonSequesteredUpdateData {};
struct ClimateDataModel {};
struct ClimateEventUpdateData {};
struct DroughtModel {};
struct OneOffUpdateData {};
struct ResourceConsumedUpdateData {};
struct ResourceModel {};
struct SeaLevelModel {};
struct StormModel {};
}

namespace GameCore::Cache::Game::Climate::EventStream {
class DroughtEntry;
class Manager;
class OneOffEntry;
class ResourceConsumedEntry;
class StormEntry;
enum class Command : int;
enum class Type : int;
struct CarbonSequesteredEntry {};
struct ClimateEventEntry {};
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
struct Entry {};
}

namespace GameCore::Cache::Game::EventStream {
class GameEntry;
class Manager;
enum class Type : int;
struct GamePauseEntry {};
}

namespace GameCore::Cache::Game::Fallout {
class Manager;
struct NuclearReactors {};
struct ReactorList {};
}

namespace GameCore::Cache::Game::Fallout::EventStream {
class Manager;
enum class Type : int;
struct FalloutEntry {};
struct ReactorEntry {};
}

namespace GameCore::Cache::Game::Gossip {
class Manager;
class OccurenceString;
class OccurrenceStringList;
class VisibleOccurrencEntry;
struct OccurrenceList {};
struct OccurrenceRef {};
struct TurnVisibilityList {};
struct TurnVisibilityRef {};
struct VisibleOccurrencList {};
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
struct CityPlotArray {};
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
struct PlotEntry {};
struct VisibilityEntry {};
}

namespace GameCore::Cache::Map::Feature {
class Manager;
struct IVolcano {};
struct NamedVolcanoTypesVector {};
}

namespace GameCore::Cache::Map::Hexspace {
class Direction;
}

namespace GameCore::Cache::Map::Player::Visibility {
class Instance;
class Manager;
}

namespace GameCore::Cache::Map::Plot {
class Instance;
struct CityAttributes {};
}

namespace GameCore::Cache::Map::River {
class Manager;
class RiverDataModel;
struct FloodInfo {};
struct NamedRiverTypesVector {};
struct PlotIndexPairVectorPtr {};
struct PlotIndexVectorPtr {};
struct RiverID {};
struct RiverIDVector {};
}

namespace GameCore::Cache::Map::Terrain {
class CoastalLowlandDataHandler;
class Manager;
struct CoastalLowland {};
struct CoastalLowlandDataModel {};
}

namespace GameCore::Cache::Map::Terrain::EventStream {
class Manager;
enum class Command : int;
enum class Type : int;
struct CoastalLowLandEntry {};
}

namespace GameCore::Cache::ObjectPairing {
class Manager;
struct ChildVectorMap {};
struct IDArray {};
struct ParentMap {};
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
class Instance;
class InstanceValues;
class Manager;
class Religion;
class Resources;
class Stats;
class Techs;
class Trade;
class Treasury;
class Units;
class WMDs;
struct IDList {};
struct IndexList {};
struct List {};
struct PlayerID {};
}

namespace GameCore::Cache::Player::EventStream {
class Manager;
class PlayerEntry;
enum class Type : int;
struct PlayerInitializationEntry {};
struct PlayerManagerEntry {};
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
struct EntryStatusList {};
}

namespace GameCore::Cache::Trade {
class Manager;
struct MovementNodeArray {};
}

namespace GameCore::Cache::Unit {
class Ability;
class Archaeology;
class Experience;
class GreatPerson;
class Instance;
class Manager;
class MovementNode;
class MovementNodeArray;
class MovementObstacles;
class RockBand;
class Trade;
struct CombatTypesArray {};
struct PlotList {};
struct PlotListWithTurns {};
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
struct Entry {};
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
class BuildQueue;
class BuildQueueNode;
class BuildQueueType;
class BuildingName;
class BuildingYieldModifier;
class Buildings;
class CInstance;
class CManager;
class Citizens;
class CityIdentityPressure;
class CityReligiousPressure;
class Combat;
class CulturalIdentity;
class Culture;
class Districts;
class DynamicAdjacencyBonus;
class EventManager;
class ExtraGreatWorkSlots;
class FeatureAppealModifier;
class FeatureOverride;
class FreePowerSource;
class GeneratedPowerSource;
class Gold;
class GovernorIdentityPressure;
class GreatWorkBuilding;
class GreatWorkIdentityPressure;
class Growth;
class HappinessModifiers;
class IInitializationParameters;
class IInstance;
class ImprovementValidTerrain;
class InitializationParameters;
class Instance;
class Manager;
class Placement;
class PlayerIdentityPresence;
class PlayerTotalIdentityPressure;
class Power;
class Religion;
class ReligionInCity;
class RequiredPowerSource;
class Resources;
class TemporaryPowerSource;
class TerrainClassYieldImprovementModifiers;
class TerrainModifiers;
class Trade;
class TurnManager;
class WonderIdentityPressure;
class WonderYieldModifier;
class YieldChangeFromFeatures;
class YieldPerTerrainType;
enum class ReligiousFollowerChangeReason : int;
enum class TemplateType : int;
struct BuildingNameArray {};
struct BuildingYieldModifierArray {};
struct CityReligiousPressureList {};
struct DistrictBuildingProductionModifierList {};
struct ExtraGreatWorkSlotsArray {};
struct FeatureAppealModifierArray {};
struct FeatureOverrideList {};
struct FreePowerSourceList {};
struct GeneratedPowerSourceList {};
struct GreatWorkBuildingArray {};
struct GreatWorkSlotArray {};
struct GreatWorkYieldModifierList {};
struct ReligionInCityList {};
struct RequiredPowerSourceList {};
struct TemporaryPowerSourceList {};
struct TourismModifierList {};
struct WonderYieldModifierArray {};
struct YieldChangeFromFeaturesArray {};
}

namespace GameCore::City::Commands {
class BaseHandler;
class Command;
class Destroy;
class ManageCitizen;
class Manager;
class NameCity;
class Purchase;
class RangeAttack;
class SetFocus;
class SwapTileOwner;
class WMDStrike;
struct Request {};
struct ResultsType {};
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
class BaseHandler;
class Build;
class Manager;
class Operation;
struct Request {};
struct ResultsType {};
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
struct Constants1 {};
}

namespace GameCore::CityGrowth::Reflection {
class Variants1;
struct Constants1 {};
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
struct Variants1 {};
}

namespace GameCore::Combat {
class Manager;
class Member;
class Results;
enum class CHECK_OPTIONS : int;
enum class CaptureResultTypes : int;
enum class CombatMemberTypes : int;
}

namespace GameCore::Configuration {
class MapParameterID;
class Utility;
enum class GameModeTypes : int;
enum class MapSourceTypes : int;
}

namespace GameCore::Configuration::Game {
class Instance;
struct PlayerIDList {};
struct PlayerInstanceList {};
struct PlayerList {};
}

namespace GameCore::Configuration::Map {
class Instance;
}

namespace GameCore::Configuration::Player {
class Instance;
}

namespace GameCore::ConfigurationEvents {
enum class EventSubTypes : int;
enum class EventTypes : int;
}

namespace GameCore::Congress {
class Discussion;
class Manager;
class Policy;
class Resolution;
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
class ResolutionTarget;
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
class Instance;
struct PlayerIntArray {};
}

namespace GameCore::Context::Component {
enum class InstanceTypes : int;
}

namespace GameCore::Definition {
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
class Boost;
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
class Building_XP2;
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
class Civic;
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
class Feature;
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
class GameSpeed;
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
class Government;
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
class Governor;
class GovernorCannotAssign;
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
class Improvement_XP2;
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
class Project;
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
class Resolution;
class ResolutionAiChangeCollectionReferencePropertyBuilder;
class ResolutionCollectionBuilder;
class ResolutionEffect;
class ResolutionEffectCollectionBuilder;
class ResolutionEffectsPropertyBuilder;
class Resource;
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
class Resource_Consumption;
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
class Resource_ValidFeature;
class Resource_ValidFeatureCollectionBuilder;
class Resource_YieldChange;
class Resource_YieldChangeCollectionBuilder;
class Resource_YieldChangeYieldReferencePropertyBuilder;
class Route;
class RouteCollectionBuilder;
class RoutePrereqEraReferencePropertyBuilder;
class RouteValidBuildUnitsPropertyBuilder;
class Route_ResourceCost;
class Route_ResourceCostCollectionBuilder;
class Route_ResourceCostResourceReferencePropertyBuilder;
class Route_ResourceCostRouteReferencePropertyBuilder;
class Route_ValidBuildUnit;
class Route_ValidBuildUnitCollectionBuilder;
class Route_ValidBuildUnitRouteReferencePropertyBuilder;
class Route_ValidBuildUnitUnitReferencePropertyBuilder;
class Route_XP2;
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
class ScoringLineItem;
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
class StartEra;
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
class Technology;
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
class Terrain;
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
class TurnPhase;
class TurnPhaseActiveSegmentPropertyBuilder;
class TurnPhaseCollectionBuilder;
class TurnPhaseInactiveSegmentPropertyBuilder;
class TurnSegment;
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
class UnitOperation;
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
struct Adjacency_YieldChangeCollection {};
struct Adjacent_AppealYieldChangeCollection {};
struct Adjacent_AppealYieldChangeReferenceCollection {};
struct AgendaCollection {};
struct AgendaPreferredLeaderCollection {};
struct AgendaPreferredLeaderReferenceCollection {};
struct AgendaReferenceCollection {};
struct AgendaTagCollection {};
struct AgendaTagReferenceCollection {};
struct AgendaTraitCollection {};
struct AiBuildSpecializationCollection {};
struct AiEventCollection {};
struct AiListCollection {};
struct AiOperationTypeCollection {};
struct AiScoutUseCollection {};
struct AllianceCollection {};
struct AllianceEffectCollection {};
struct AllowedMoveCollection {};
struct AppealHousingChangeCollection {};
struct AppealHousingChangeReferenceCollection {};
struct BarbarianAttackForceCollection {};
struct BarbarianAttackForceReference {};
struct BarbarianAttackForceReferenceCollection {};
struct BarbarianTribeCollection {};
struct BarbarianTribeForceCollection {};
struct BarbarianTribeNameCollection {};
struct BarbarianTribeNameReferenceCollection {};
struct BarbarianTribe_ExtraUnitCollection {};
struct BarbarianTribe_MapConditionCollection {};
struct BarbarianTribe_MapConditionSetCollection {};
struct BarbarianTribe_UnitConditionCollection {};
struct BehaviorTreeCollection {};
struct BeliefClassCollection {};
struct BeliefCollection {};
struct BonusMinorStartingUnitCollection {};
struct BonusMinorStartingUnitReferenceCollection {};
struct BoostCollection {};
struct BoostHandlerCollection {};
struct BoostNameCollection {};
struct BoostReference {};
struct BoostReferenceCollection {};
struct BuildingCollection {};
struct BuildingConditionCollection {};
struct BuildingPrereqCollection {};
struct BuildingReferenceCollection {};
struct BuildingReplaceCollection {};
struct BuildingReplaceReferenceCollection {};
struct Building_BuildChargeProductionCollection {};
struct Building_CitizenYieldChangeCollection {};
struct Building_CitizenYieldChangeReferenceCollection {};
struct Building_GreatPersonPointCollection {};
struct Building_GreatPersonPointReferenceCollection {};
struct Building_GreatWorkCollection {};
struct Building_GreatWorkReferenceCollection {};
struct Building_ResourceCostCollection {};
struct Building_TourismBomb_XP2Collection {};
struct Building_XP2Collection {};
struct Building_YieldChangeBonusWithPowerCollection {};
struct Building_YieldChangeCollection {};
struct Building_YieldChangeReferenceCollection {};
struct Building_YieldDistrictCopyCollection {};
struct Building_YieldDistrictCopyReferenceCollection {};
struct Building_YieldPerEraCollection {};
struct Building_YieldPerEraReferenceCollection {};
struct CalendarCollection {};
struct CityEventCollection {};
struct CityNameCollection {};
struct CityNameReferenceCollection {};
struct CivicCollection {};
struct CivicPrereqCollection {};
struct CivicPrereqReferenceCollection {};
struct CivicRandomCostCollection {};
struct CivicReferenceCollection {};
struct Civic_XP2Collection {};
struct CivilizationCitizenNameCollection {};
struct CivilizationCitizenNameReferenceCollection {};
struct CivilizationCollection {};
struct CivilizationLeaderCollection {};
struct CivilizationLevelCollection {};
struct CivilizationReferenceCollection {};
struct CivilizationTraitCollection {};
struct CoastalLowlandCollection {};
struct CommemorationModifiersCollection {};
struct CommemorationModifiersReferenceCollection {};
struct CommemorationTypeCollection {};
struct ComplimentModifiersCollection {};
struct ComplimentModifiersReferenceCollection {};
struct CongressAiChangeCollection {};
struct CongressAiChangeReferenceCollection {};
struct ContinentCollection {};
struct CorporationNameCollection {};
struct DealItemCollection {};
struct DefeatCollection {};
struct DeforestationEffectCollection {};
struct DeforestationLevelCollection {};
struct DifficultyCollection {};
struct DiplomaticActionCollection {};
struct DiplomaticActionReferenceCollection {};
struct DiplomaticAction_XP1Collection {};
struct DiplomaticAction_XP2Collection {};
struct DiplomaticStartStateCollection {};
struct DiplomaticStartStateReferenceCollection {};
struct DiplomaticStateActionCollection {};
struct DiplomaticStateActionReferenceCollection {};
struct DiplomaticStateCollection {};
struct DiplomaticStateReferenceCollection {};
struct DiplomaticStateTransitionCollection {};
struct DiplomaticStateTransitionReferenceCollection {};
struct DiplomaticTriggerCollection {};
struct DiplomaticTriggeredTransitionCollection {};
struct DiplomaticTriggers_RequiredStateCollection {};
struct DiplomaticVisibilitySourceCollection {};
struct DiplomaticVisibilitySource_XP1Collection {};
struct DiscussionCollection {};
struct DiscussionReferenceCollection {};
struct DistrictCollection {};
struct DistrictReferenceCollection {};
struct DistrictReplaceCollection {};
struct DistrictReplaceReferenceCollection {};
struct District_AdjacencyCollection {};
struct District_AdjacencyReferenceCollection {};
struct District_BuildChargeProductionCollection {};
struct District_CitizenGreatPersonPointCollection {};
struct District_CitizenGreatPersonPointReferenceCollection {};
struct District_CitizenYieldChangeCollection {};
struct District_CitizenYieldChangeReferenceCollection {};
struct District_GreatPersonPointCollection {};
struct District_GreatPersonPointReferenceCollection {};
struct District_TradeRouteYieldCollection {};
struct District_TradeRouteYieldReferenceCollection {};
struct District_XP2Collection {};
struct EmergencyAllianceCollection {};
struct EmergencyAllianceReference {};
struct EmergencyAlliance_XP2Collection {};
struct EmergencyBuffCollection {};
struct EmergencyBuffReferenceCollection {};
struct EmergencyGoalTextCollection {};
struct EmergencyRewardCollection {};
struct EmergencyRewardReferenceCollection {};
struct EmergencyScoreSourceCollection {};
struct EmergencyScoreSourceReferenceCollection {};
struct EmergencyTextCollection {};
struct EraCollection {};
struct Era_XP1Collection {};
struct Era_XP2Collection {};
struct ExcludedAdjacencyCollection {};
struct ExcludedDistrictCollection {};
struct ExcludedDistrictReferenceCollection {};
struct ExcludedGreatPersonClassCollection {};
struct ExcludedGreatPersonClassReferenceCollection {};
struct ExclusiveAgendaCollection {};
struct FavoredReligionCollection {};
struct FeatureCollection {};
struct FeatureReferenceCollection {};
struct Feature_AdjacentYieldCollection {};
struct Feature_AdjacentYieldReferenceCollection {};
struct Feature_FloodplainCollection {};
struct Feature_RemoveCollection {};
struct Feature_RemoveReferenceCollection {};
struct Feature_UnitMovementCollection {};
struct Feature_UnitMovementReferenceCollection {};
struct Feature_XP2Collection {};
struct Feature_YieldChangeCollection {};
struct Feature_YieldChangeReferenceCollection {};
struct FlavorCollection {};
struct GameSpeedCollection {};
struct GameSpeed_DurationCollection {};
struct GameSpeed_DurationReferenceCollection {};
struct GameSpeed_ScalingCollection {};
struct GameSpeed_ScalingReferenceCollection {};
struct GameSpeed_TurnCollection {};
struct GameSpeed_TurnReferenceCollection {};
struct GoodyHutCollection {};
struct GoodyHutSubTypeCollection {};
struct GoodyHutSubTypeReferenceCollection {};
struct GoodyHutSubType_XP2Collection {};
struct GossipCollection {};
struct GovernmentBonusNameCollection {};
struct GovernmentCollection {};
struct GovernmentReferenceCollection {};
struct GovernmentSlotCollection {};
struct GovernmentTierCollection {};
struct Government_SlotCountCollection {};
struct Government_SlotCountReferenceCollection {};
struct Government_XP2Collection {};
struct GovernorCannotAssignCollection {};
struct GovernorCollection {};
struct GovernorModifiersCollection {};
struct GovernorPromotionCollection {};
struct GovernorPromotionConditionCollection {};
struct GovernorPromotionModifierCollection {};
struct GovernorPromotionPrereqCollection {};
struct GovernorPromotionReferenceCollection {};
struct GovernorPromotionSetCollection {};
struct GovernorReferenceCollection {};
struct GovernorReplaceCollection {};
struct Governor_XP2Collection {};
struct GreatPersonClassCollection {};
struct GreatPersonClassReference {};
struct GreatPersonIndividualCollection {};
struct GreatPersonIndividualReference {};
struct GreatWorkCollection {};
struct GreatWorkModifierCollection {};
struct GreatWorkObjectTypeCollection {};
struct GreatWorkObjectTypeReferenceCollection {};
struct GreatWorkReferenceCollection {};
struct GreatWorkSlotTypeCollection {};
struct GreatWork_ImprovementTypeCollection {};
struct GreatWork_MODECollection {};
struct GreatWork_ValidSubTypeCollection {};
struct GreatWork_YieldChangeCollection {};
struct GreatWork_YieldChangeReferenceCollection {};
struct HappinessCollection {};
struct Happiness_XP1Collection {};
struct HeroClassCollection {};
struct HeroClassProgressionCollection {};
struct HeroClassUnitCommandCollection {};
struct ImprovementCollection {};
struct ImprovementReferenceCollection {};
struct Improvement_AdjacencyCollection {};
struct Improvement_AdjacencyReferenceCollection {};
struct Improvement_BonusYieldChangeCollection {};
struct Improvement_BonusYieldChangeReferenceCollection {};
struct Improvement_InvalidAdjacentFeatureCollection {};
struct Improvement_InvalidAdjacentFeatureReferenceCollection {};
struct Improvement_MODECollection {};
struct Improvement_TourismCollection {};
struct Improvement_TourismReferenceCollection {};
struct Improvement_ValidAdjacentResourceCollection {};
struct Improvement_ValidAdjacentResourceReferenceCollection {};
struct Improvement_ValidAdjacentTerrainCollection {};
struct Improvement_ValidAdjacentTerrainReferenceCollection {};
struct Improvement_ValidBuildUnitCollection {};
struct Improvement_ValidBuildUnitReferenceCollection {};
struct Improvement_ValidFeatureCollection {};
struct Improvement_ValidResourceCollection {};
struct Improvement_ValidResourceReferenceCollection {};
struct Improvement_ValidTerrainCollection {};
struct Improvement_ValidTerrainReferenceCollection {};
struct Improvement_XP2Collection {};
struct Improvement_YieldChangeCollection {};
struct Improvement_YieldChangeReferenceCollection {};
struct Improvement_YieldsOutsideTerritoryCollection {};
struct KindCollection {};
struct LeaderCollection {};
struct LeaderReferenceCollection {};
struct LeaderTraitCollection {};
struct Leader_XP2Collection {};
struct LoyaltyLevelCollection {};
struct MajorStartingUnitCollection {};
struct MajorStartingUnitReferenceCollection {};
struct MapCollection {};
struct MapTemperatureCollection {};
struct Map_GreatPersonClassCollection {};
struct Map_GreatPersonClassReferenceCollection {};
struct Map_XP2Collection {};
struct MinorCivBonusCollection {};
struct MomentCollection {};
struct MomentDataTypeCollection {};
struct MomentIllustrationCollection {};
struct MomentIllustrationTypeCollection {};
struct MonthCollection {};
struct MutuallyExclusiveBuildingCollection {};
struct MutuallyExclusiveBuildingReferenceCollection {};
struct MutuallyExclusiveDistrictCollection {};
struct MutuallyExclusiveDistrictReferenceCollection {};
struct NamedDesertCivilizationCollection {};
struct NamedDesertCollection {};
struct NamedLakeCivilizationCollection {};
struct NamedLakeCollection {};
struct NamedMountainCivilizationCollection {};
struct NamedMountainCollection {};
struct NamedOceanCivilizationCollection {};
struct NamedOceanCollection {};
struct NamedRiverCivilizationCollection {};
struct NamedRiverCollection {};
struct NamedSeaCivilizationCollection {};
struct NamedSeaCollection {};
struct NamedVolcanoCivilizationCollection {};
struct NamedVolcanoCollection {};
struct NodeDefinitionCollection {};
struct NotificationCollection {};
struct ObsoletePolicyCollection {};
struct PlotEvalConditionCollection {};
struct PolicyCollection {};
struct PolicyModifierCollection {};
struct PolicyModifierReferenceCollection {};
struct PolicyReferenceCollection {};
struct Policy_GovernmentExclusive_XP2Collection {};
struct Policy_XP1Collection {};
struct PrevailingWindCollection {};
struct ProjectCollection {};
struct ProjectPrereqCollection {};
struct ProjectPrereqReferenceCollection {};
struct ProjectReferenceCollection {};
struct Project_BuildingCostCollection {};
struct Project_BuildingCostReferenceCollection {};
struct Project_GreatPersonPointCollection {};
struct Project_GreatPersonPointReferenceCollection {};
struct Project_MODECollection {};
struct Project_ResourceCostCollection {};
struct Project_XP1Collection {};
struct Project_XP2Collection {};
struct Project_YieldConversionCollection {};
struct Project_YieldConversionReferenceCollection {};
struct PropertyManager {};
struct PropertyMap {};
struct ProposalBlockerCollection {};
struct ProposalTypeCollection {};
struct PseudoYieldCollection {};
struct QuestCollection {};
struct RandomAgendaCivicTagCollection {};
struct RandomAgendaCollection {};
struct RandomAgendaEraTagCollection {};
struct RandomAgendaForCivicCollection {};
struct RandomAgendaInEraCollection {};
struct RandomAgendaReferenceCollection {};
struct RandomAgenda_XP2Collection {};
struct RandomEventCollection {};
struct RandomEvent_DamageCollection {};
struct RandomEvent_DamageReferenceCollection {};
struct RandomEvent_DamagedUnitCollection {};
struct RandomEvent_FeatureCollection {};
struct RandomEvent_FrequencyCollection {};
struct RandomEvent_FrequencyReferenceCollection {};
struct RandomEvent_ImprovementPlacementCollection {};
struct RandomEvent_NotificationCollection {};
struct RandomEvent_PillagedBuildingCollection {};
struct RandomEvent_PillagedDistrictCollection {};
struct RandomEvent_PillagedImprovementCollection {};
struct RandomEvent_PillagedImprovementReferenceCollection {};
struct RandomEvent_TerrainCollection {};
struct RandomEvent_TerrainReferenceCollection {};
struct RandomEvent_YieldCollection {};
struct RandomEvent_YieldReferenceCollection {};
struct RealismSettingCollection {};
struct ReligionCollection {};
struct ReligionReferenceCollection {};
struct ResolutionCollection {};
struct ResolutionEffectCollection {};
struct ResolutionEffectReferenceCollection {};
struct ResourceCollection {};
struct ResourceCorporationCollection {};
struct ResourceIndustryCollection {};
struct ResourceReferenceCollection {};
struct Resource_ConditionCollection {};
struct Resource_ConsumptionCollection {};
struct Resource_DistributionCollection {};
struct Resource_HarvestCollection {};
struct Resource_HarvestReferenceCollection {};
struct Resource_SeaLuxuryCollection {};
struct Resource_SeaStrategicCollection {};
struct Resource_TradeRouteYieldCollection {};
struct Resource_TradeRouteYieldReferenceCollection {};
struct Resource_ValidFeatureCollection {};
struct Resource_YieldChangeCollection {};
struct Resource_YieldChangeReferenceCollection {};
struct RouteCollection {};
struct Route_ResourceCostCollection {};
struct Route_ValidBuildUnitCollection {};
struct Route_ValidBuildUnitReferenceCollection {};
struct Route_XP2Collection {};
struct SavingTypeCollection {};
struct ScenarioSpecificCommandCollection {};
struct ScoringCategoryCollection {};
struct ScoringLineItemCollection {};
struct ScoringLineItemReferenceCollection {};
struct SeasonCollection {};
struct SecretSocietyCollection {};
struct SecretSocietyReferenceCollection {};
struct SettlementPreferenceCollection {};
struct StartBiasFeatureCollection {};
struct StartBiasFeatureReferenceCollection {};
struct StartBiasResourceCollection {};
struct StartBiasResourceReferenceCollection {};
struct StartBiasRiverCollection {};
struct StartBiasRiverReferenceCollection {};
struct StartBiasTerrainCollection {};
struct StartBiasTerrainReferenceCollection {};
struct StartEraCollection {};
struct StartEraReferenceCollection {};
struct StartEra_XP2Collection {};
struct StartingBoostedCivicCollection {};
struct StartingBoostedCivicReferenceCollection {};
struct StartingBoostedTechnologyCollection {};
struct StartingBoostedTechnologyReferenceCollection {};
struct StartingBuildingCollection {};
struct StartingBuildingReferenceCollection {};
struct StartingCivicCollection {};
struct StartingCivicReferenceCollection {};
struct StartingGovernmentCollection {};
struct StartingGovernmentReferenceCollection {};
struct StrategyCollection {};
struct StrategyConditionCollection {};
struct StrategyConditionReferenceCollection {};
struct Strategy_PriorityCollection {};
struct Strategy_PriorityReferenceCollection {};
struct Strategy_YieldPriorityCollection {};
struct Strategy_YieldPriorityReferenceCollection {};
struct TargetTypeCollection {};
struct TechnologyCollection {};
struct TechnologyPrereqCollection {};
struct TechnologyPrereqReferenceCollection {};
struct TechnologyRandomCostCollection {};
struct TechnologyReferenceCollection {};
struct Technology_XP2Collection {};
struct TerrainClassCollection {};
struct TerrainClassReferenceCollection {};
struct TerrainCollection {};
struct TerrainReferenceCollection {};
struct Terrain_YieldChangeCollection {};
struct Terrain_YieldChangeReferenceCollection {};
struct TraitCollection {};
struct TraitModifierCollection {};
struct TraitModifierReferenceCollection {};
struct TraitReferenceCollection {};
struct TriggeredBehaviorTreeCollection {};
struct TriggeredBehaviorTreeReferenceCollection {};
struct TurnPhaseCollection {};
struct TurnSegmentCollection {};
struct TurnTimerCollection {};
struct TypeCollection {};
struct UnitAbilityCollection {};
struct UnitAbilityModifierCollection {};
struct UnitAbilityModifierReferenceCollection {};
struct UnitAiInfoCollection {};
struct UnitAiInfoReferenceCollection {};
struct UnitAiTypeCollection {};
struct UnitCaptureCollection {};
struct UnitCaptureReferenceCollection {};
struct UnitCollection {};
struct UnitCommandCollection {};
struct UnitOperationCollection {};
struct UnitOperation_XP2Collection {};
struct UnitPromotionClassCollection {};
struct UnitPromotionCollection {};
struct UnitPromotionPrereqCollection {};
struct UnitPromotionPrereqReferenceCollection {};
struct UnitPromotionReferenceCollection {};
struct UnitReference {};
struct UnitReferenceCollection {};
struct UnitReplaceCollection {};
struct UnitReplaceReferenceCollection {};
struct UnitRetreat_XP1Collection {};
struct UnitUpgradeCollection {};
struct UnitUpgradeReferenceCollection {};
struct Unit_BuildingPrereqCollection {};
struct Unit_MODECollection {};
struct Unit_RebellionTagCollection {};
struct Unit_RockbandResult_XP2Collection {};
struct Unit_XP2Collection {};
struct VictoryCollection {};
struct VisibilityCollection {};
struct Visibility_XP2Collection {};
struct VotingBlockerCollection {};
struct WMDCollection {};
struct WarCollection {};
struct YieldCollection {};
template<class> class CollectionPropertyBuilder;
template<class> class DefinitionCollection;
template<class> class DefinitionCollectionWithTypeIndex;
template<class> class DefinitionReferenceCollection;
template<class> class ScalerPropertyBuilder;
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
class Manager;
enum class DiplomacyDirection : int;
struct SessionID {};
}

namespace GameCore::Diplomacy::AI {
struct AiStateInformation {};
}

namespace GameCore::Diplomacy::AI::AiReasonTypes {
enum class Type : int;
}

namespace GameCore::Diplomacy::Action {
class Instance;
class RenewAlliance;
class SetAllied;
class SetDelegation;
class SetDenounced;
class SetEmbassy;
class SetFriend;
class SetOpenBorders;
class SetPromise;
class SetWarState;
class StatementResult;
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
struct Instance {};
struct ItemArray {};
}

namespace GameCore::Diplomacy::Deal::Item {
class Agreements;
class Captive;
class Cities;
class Favor;
class Gold;
class GreatWork;
class Instance;
class Resources;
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
class Instance;
}

namespace GameCore::Diplomacy::Session::CommandTypes {
enum class Type : int;
}

namespace GameCore::Diplomacy::Session::MemberTypes {
enum class Type : int;
}

namespace GameCore::Diplomacy::Statement {
class DeclareFriend;
class DeclareWar;
class Defeat;
class Delegation;
class Denounce;
class Embassy;
class FirstMeeting;
class Greeting;
class Instance;
class MakeAlliance;
class MakeDeal;
class MakeDemand;
class MakePeace;
class OpenBorders;
class ProposeAction;
class RenewAlliance;
class Response;
class Warning;
struct List {};
struct ParameterMap {};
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
class Combat;
class Instance;
}

namespace GameCore::District::Reflection {
class Constants1;
class Variants1;
struct ComponentIDArray {};
}

namespace GameCore::Emergency {
class EmergencySignal;
class Instance;
class Manager;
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
struct CacheEventData {};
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
class CityCommands;
class CityCulture;
class CityDistricts;
class CityGold;
class CityGrowth;
class CityOperations;
class CityPower;
class CityReligion;
class Context;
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
class UnitCommands;
class UnitExperience;
class UnitGreatPerson;
class UnitOperations;
class UnitRockBand;
class WorldBuilder;
class YieldManager;
enum class CloudNotificationVariantKeys : int;
}

namespace GameCore::Formation {
class Instance;
class Movement;
class MovementPathFinder;
}

namespace GameCore::Fractal {
enum class FracVals : int;
struct Instance {};
}

namespace GameCore::FreeCities {
class Instance;
class Manager;
}

namespace GameCore::Game {
class ArchaeologicalRecord;
class Archaeology;
class Calendar;
class CivicNode;
class Culture;
class DiplomaticRelations;
class Eras;
class GlobalParameters;
class GreatPeople;
class GreatWork;
class GrievanceLogItem;
class HeroesManager;
class HistoricalEvent;
class IInstance;
class Instance;
class NameManager;
class NationalParks;
class ParkData;
class PlayerRandomDamageArray;
class PossibleEvent;
class RandomEvents;
class Religion;
class ReligionData;
class SecretSociety;
class SecretSocietyManager;
class Signals;
class Stats;
class TechNode;
class Techs;
class TempArchaeologicalRecord;
class VictoryManager;
enum class ArtifactType : int;
enum class RelicCreatedtNotificationTypes : int;
struct BeliefList {};
struct CivicList {};
struct CreateComponentFunc {};
struct GameID {};
struct HistoricalEventList {};
struct PossibleEventList {};
struct ReligiousBuildingList {};
struct ReligiousUnitList {};
struct TechList {};
struct TempArchaeologicalMap {};
struct VictoryProgressVector {};
template<class> class DiplomaticRelationship;
}

namespace GameCore::Game::Autoplay {
class Manager;
}

namespace GameCore::Game::Capabilities {
class Manager;
class PlayerAllowances;
}

namespace GameCore::Game::CapabilityTypes {
enum class Types : int;
}

namespace GameCore::Game::Climate {
class AtmosphereModel;
class CarbonSequestered;
class ClimateData;
class ClimateDataHandler;
class ClimateDataModel;
class Drought;
class DroughtModel;
class Manager;
class NotificationData;
class OneOff;
class OneOffModel;
class ResourceConsumed;
class ResourceModel;
class SeaLevelModel;
class Storm;
class StormModel;
struct DroughtIDList {};
struct OneOffIDList {};
struct PlotIndexVector {};
struct StormIDList {};
}

namespace GameCore::Game::Component {
class IInstance;
enum class InstanceTypes : int;
enum class VisualStateSequence : int;
}

namespace GameCore::Game::Economic {
class Manager;
class PlayerCorporation;
class PlayerIndustry;
class ResourceMonopolySummary;
}

namespace GameCore::Game::Fallout {
class Instance;
class Manager;
struct ReactorList {};
}

namespace GameCore::Game::Gossip {
class Manager;
class Occurrence;
class PlotData;
class RegistrationEntry;
class RockConcertData;
class TurnVisibility;
struct CreateFunc {};
struct OccurrenceList {};
struct OccurrenceRef {};
struct RegistrationMap {};
struct SubscribeToSignalsFunc {};
struct UnsubscribeFromSignalsFunc {};
template<class> class OccurrenceInstance;
}

namespace GameCore::Game::History {
class ArtifactExtracted;
class BeliefAddedToReligionMomentDispatcher;
class BuildingConstructedMomentDispatcher;
class CityBuiltMomentDispatcher;
class CityChangesReligionMomentDispatcher;
class CityPopulationChangedMomentDispatcher;
class CityPowerGeneratedFromResource;
class CityTransferredMomentDispatcher;
class CivicCompletedMomentDispatcher;
class CoastalFloodMitigated;
class CombatOccurredMomentDispatcher;
class DiplomaticVPChanged;
class DisloyalCityKeptMomentDispatcher;
class DistrictConstructedMomentDispatcher;
class EmergencyEndedMomentDispatcher;
class GameEraChangedMomentDispatcher;
class GovernmentEnactedMomentDispatcher;
class GovernorAppointedMomentDispatcher;
class GovernorPromotedMomentDispatcher;
class HeroCreated;
class HeroExpired;
class IHistoricMomentDispatcher;
class ImprovementConstructedMomentDispatcher;
class InquisitionLaunchedMomentDispatcher;
class Manager;
class Moment;
class NationalParkCreatedDispatcher;
class ProjectCompletedMomentDispatcher;
class RandomEventSeaLevelDispatcher;
class ReligionFoundedMomentDispatcher;
class ResourceMonopolyGained;
class RiverFloodMitigated;
class RouteChangedDispatched;
class TechCompletedMomentDispatcher;
class TradingPostChangedDispatcher;
class UnitArmyFormedMomentDispatcher;
class UnitCorpsFormedMomentDispatcher;
class UnitCreatedMomentDispatcher;
class UnitPromotedMomentDispatcher;
class UnitTourismBombMomentDispatcher;
class WorldCongressResolutionBidSuccessful;
class WorldCongressResolutionVoteSuccessful;
enum class MomentNotificationTypes : int;
struct MomentList {};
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
struct BeliefList {};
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
struct DataSetType {};
template<class> class AutoRegister;
template<class> class Registry;
}

namespace GameCore::GameTechs::Reflection {
class TechNode1;
}

namespace GameCore::Governor {
class Instance;
struct EstablishedCityMap {};
struct GrievenceScoreModifierList {};
}

namespace GameCore::Governor::Reflection {
class Variants1;
struct Constants1 {};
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
struct CivicList {};
class IEngineUtility1;
struct IErrorResults1 {};
struct IFeatureDefinition1 {};
struct ILogFile1 {};
struct ILoggingManager1 {};
struct IScriptSystem1 {};
struct IScriptSystemArgs1 {};
struct NamedRiverTypesVector {};
struct StormData1 {};
struct TechList {};
struct VariantParameters {};
}

namespace GameCore::Interfaces::YieldContributions {
enum class Keys : int;
struct Container {};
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
struct PlayerReference {};
template<class> class MethodWrapper;
template<class> class ScopedInstance;
template<class> class ScopedVirtualInstance;
template<class> class StaticInstance;
template<class> class StaticVirtualInstance;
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

namespace GameCore::Map {
class CityContainer;
class CityPlots;
class ComponentIDFixedVector;
class FeatureLayout;
class FeaturePlots;
class IInstance;
class Instance;
class InstanceValues;
class MapAnalysis;
class MergeRegion;
class RegionCell;
class SparseComponentIDGrid;
class SparseComponentIDGridEntry;
class StartPosInfo;
class StartPositioner;
class UnitContainer;
enum class EdgeNeighborDir : int;
enum class StartPosType : int;
enum class UnitLayers : int;
struct CityPlotArray {};
struct ComponentIDFixedVectorAllocator {};
struct CreateComponentFunc {};
struct FeaturePlotArray {};
struct FloatCoord {};
struct PlotList {};
struct RegionGraph {};
struct SparseComponentIDGridVector {};
template<class> class SparsePlotData;
}

namespace GameCore::Map::Area {
class Builder;
class Container;
class Instance;
struct AreaArray {};
struct Boundaries {};
}

namespace GameCore::Map::Component {
class IInstance;
enum class VisualStateSequence : int;
}

namespace GameCore::Map::Continent {
class Instance;
struct ContVector {};
}

namespace GameCore::Map::Feature {
class Eruption;
class FeatureYields;
class IManager;
class IVolcano;
class Ice;
class Manager;
class NaturalWonderVolcano;
class Volcano;
struct EruptionList {};
struct ExtraYieldList {};
struct Instance {};
struct PlotIndexVector {};
}

namespace GameCore::Map::Feature::Properties {
enum class Types : int;
}

namespace GameCore::Map::Improvement {
class Builder;
class Instance;
class Manager;
class Yields;
struct IDType {};
}

namespace GameCore::Map::Improvement::Properties {
enum class Types : int;
}

namespace GameCore::Map::Landmass {
class Container;
class Instance;
struct Builder {};
struct LandmassArray {};
}

namespace GameCore::Map::Player::Visibility {
class Instance;
class Manager;
enum class VisibilityChangeResult : int;
enum class VisibilityGroup : int;
enum class VisibilityMask : int;
}

namespace GameCore::Map::Plot {
class CityAttributes;
class ICityAttributes;
class IInstance;
class Instance;
struct PackedBuildingType {};
struct PackedPlayerType {};
struct PlotID {};
struct ValidDomainsType {};
}

namespace GameCore::Map::Plot::Reflection {
class CityAttributes1;
struct CacheVariants1 {};
struct Constants1 {};
struct TerrainVis1 {};
struct Variants1 {};
}

namespace GameCore::Map::Properties {
enum class Types : int;
}

namespace GameCore::Map::Reflection {
class Resources1;
struct CoastalLowLand1 {};
struct CoastalLowLandProtection1 {};
struct Constants1 {};
struct Counts1 {};
struct RiverFlood1 {};
}

namespace GameCore::Map::Region {
class AreaContinentPair;
class Builder;
class Chokepoint;
class Container;
class ContinentMarking;
class Instance;
class RegionSplitter;
struct ChokepointArray {};
struct RegionArray {};
}

namespace GameCore::Map::Resource {
class Builder;
class Manager;
}

namespace GameCore::Map::River {
class IRiverDataModel;
class Instance;
class Manager;
class RiverDataModel;
struct FloodChanceVector {};
struct FloodList {};
struct FloodPeriodVector {};
struct PlotIndexPairVector {};
struct PlotIndexVector {};
struct RiverList {};
}

namespace GameCore::Map::Route {
class Builder;
class Instance;
struct Connections {};
struct Manager {};
}

namespace GameCore::Map::Route::Properties {
enum class Types : int;
}

namespace GameCore::Map::StartRegion {
class Instance;
struct StartRegionVector {};
}

namespace GameCore::Map::Team {
class Attributes;
}

namespace GameCore::Map::Terrain {
class Builder;
class CoastalLowland;
class CoastalLowlandDataHandler;
class CoastalLowlandDataModel;
class Desert;
class Manager;
class MountainRange;
class NamedTerritory;
struct PlotIndexArray {};
struct TerrainTypesArray {};
}

namespace GameCore::Map::Territory {
class Builder;
class Container;
struct Instance {};
struct TerritoryArray {};
struct TerritoryPlotArray {};
}

namespace GameCore::MemoryTags {
enum class Tags : int;
}

namespace GameCore::Message {
class Handle;
class ISignal;
template<class> class CollectorOr;
template<class> class Signal;
}

namespace GameCore::Message::SignalBase {
template<class> class CollectorDefault;
template<class> class CollectorInvocation;
template<class> class ProtoSignal;
}

namespace GameCore::Messages {
class BaseMessage;
class CityCommand;
class CityOperation;
class CivicsCommand;
class DiplomacyAction;
class DiplomacyDeal;
class DiplomacySession;
class DiplomacyStatement;
class GamePaused;
class GameTurnComplete;
class GameUpdate;
class GenericUnitMessage;
class MessageEntry;
class PlayerConnectionChange;
class PlayerOperation;
class PlayerRetire;
class PlayerSnapshotStatus;
class PlayerSwap;
class PlayerTurnComplete;
class PlayerTurnUnready;
class UnitCommand;
class UnitOperation;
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
class Manager;
}

namespace GameCore::Operations {
class CustomParameters;
class Node;
class Operation;
}

namespace GameCore::Pathfinder {
class Instance;
class ResultNode;
class ResultNodeArray;
class TwoLayer;
class WorkingNode;
enum class ListType : int;
struct ABeginDelegate {};
struct ACostDelegate {};
struct AEndDelegate {};
struct AGetExtraChildDelegate {};
struct AHeuristicDelegate {};
struct ANotifyChildDelegate {};
struct ANotifyListDelegate {};
struct ANumExtraChildrenDelegate {};
struct APointDelegate {};
struct AValidDelegate {};
struct PackedCoord {};
struct WorkingNodeCacheData {};
template<class> class NodeVector;
}

namespace GameCore::Phase {
class Processor;
}

namespace GameCore::Player {
class AdditionalPillaging;
class BannedDiploActionsSpecificCivilizations;
class BasePromotion;
class BeliefYield;
class Bonuses;
class BuildingFavor;
class CapturedSpy;
class CasusBelliData;
class ChopFeatureBehavior;
class Cities;
class CityID;
class CityResource;
class CityWarWeariness;
class CityWithSources;
class ComponentID;
class Congress;
class CounterSpyYieldAward;
class CulturalIdentity;
class Culture;
class CultureBombTrigger;
class DiploActionPrereqOverride;
class DiploVisibilityAddition;
class Diplomacy;
class DiplomacyBlackboard;
class DiplomaticCombatModifier;
class DiplomaticModifierTracker;
class DiplomaticMovementModifier;
class DiplomaticYieldModifier;
class DistrictAndBuildingsCreateUnitWithAbilityByClass;
class DistrictCreateUnit;
class DistrictCreateYield;
class DistrictID;
class DistrictUnlockCivic;
class DistrictUnlockTech;
class Districts;
class Eras;
class Espionage;
class FeatureUnlock;
class Formations;
class Goody_Hut;
class GovernmentSlot;
class GovernmentSlotReplacement;
class GovernmentTypeSlotModifier;
class GovernorID;
class Governors;
class GreatPeoplePoints;
class GreatPersonEarnedBoost;
class GreatWorkObjectTourismModifier;
class HeroClaimData;
class HeroDiscoverySourceData;
class HeroDiscoveryWeightData;
class Heroes;
class IInstance;
class Improvements;
class IncursionData;
class Influence;
class Instance;
class Manager;
class MessageData;
class MissionHistoryRecord;
class NameManager;
class NotificationID;
class OffMapSpy;
class OldPromiseData_Do_Not_Use;
class PolicyFavor;
class PromiseData;
class ProposedPromotion;
class Quests;
class RandomPromotionSelection;
class Religion;
class ReligionBuildingYieldModifier;
class ResolutionEffectRefund;
class ResourceSource;
class ResourceSourceSummary;
class Resources;
class Scoring;
class Signals;
class Stats;
class TargetCitySpyYieldPercent;
class Techs;
class TourismIntoFavor;
class TourismLocation;
class TouristCount;
class Trade;
class Treasury;
class TreeManagement;
class TurnManager;
class UnitID;
class Units;
class WMDs;
class YieldChangePerEarnedGreatPersonClassOnResourceType;
enum class CivicBoostNotificationTypes : int;
enum class TechBoostNotificationTypes : int;
struct CreateAIComponentFunc {};
struct CreateComponentFunc {};
struct EventManager {};
struct GovernorList {};
struct HeroDiscoveryWeightArray {};
struct IDList {};
struct IndexList {};
struct List {};
struct PlayerID {};
struct PropertyKey {};
struct PropertyValue {};
struct ResourceSourceArray {};
struct ResourceSourceSummaryArray {};
struct StartingValues {};
struct TeamMap {};
}

namespace GameCore::Player::Component {
class IInstance;
}

namespace GameCore::Player::Operations {
class BaseHandler;
class BribeClan;
class ExecuteScript;
class HandlerEntry;
class HireClan;
class InciteClan;
class Manager;
class RansomClan;
class Request;
class StartObserverMode;
enum class InciteClanDirectives : int;
struct CreateHandlerFunc {};
struct ParameterMap {};
struct ResultsType {};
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
class Manager;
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
struct ReflectionEntryList {};
struct ReflectionGroupList {};
struct ReflectionWriterType {};
}

namespace GameCore::Reporting {
class Value;
}

namespace GameCore::Reporting::ConfigurationEvent {
class Type;
}

namespace GameCore::Reporting::Event {
class Type;
class UnitMoved;
struct ParameterMap {};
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
class CityRangeAttack;
class CivicDiscovered;
class ClaimGreatPerson;
class CommandUnits;
class CommemorationAvailable;
class CongressInSession;
class CongressResults;
class ConsiderCongress;
class ConsiderDisloyalCity;
class ConsiderGovernmentChange;
class ConsiderRazeCity;
class DedicationQuest;
class DiplomacySession;
class EmergencyHappenings;
class FillCivicSlot;
class ForeignCityBecameFreeCity;
class GiveInfluenceToken;
class GovernorAppointment;
class GovernorIdleNotification;
class GovernorOpportunity;
class GovernorPromotionNotification;
class Instance;
class Manager;
class PlayerDefeated;
class PlayerNotifications;
class PoolType;
class PrideMomentRecorded;
class PromoteUnit;
class ReciprocalPlayer;
class TechDiscovered;
class Type;
struct ParameterMap {};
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
class Manager;
enum class EspionageCityDisplacementReasonTypes : int;
enum class EspionageResultTypes : int;
struct CreateRuleFunc {};
}

namespace GameCore::Rules::Appeal {
class Instance;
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
class Instance;
enum class DiplomacyConfigurationKeys : int;
enum class InstanceKind : int;
}

namespace GameCore::Rules::Diplomacy::Shared {
class Instance;
}

namespace GameCore::Rules::Districts {
class Instance;
enum class InstanceKind : int;
}

namespace GameCore::Rules::Districts::Shared {
class Instance;
}

namespace GameCore::Rules::Economic {
class Instance;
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
class Instance;
}

namespace GameCore::Rules::Governments {
enum class InstanceKind : int;
}

namespace GameCore::Rules::Improvements {
class Instance;
enum class InstanceKind : int;
}

namespace GameCore::Rules::Improvements::Shared {
class Instance;
}

namespace GameCore::Rules::Movement {
class Instance;
enum class InstanceKind : int;
}

namespace GameCore::Rules::Movement::Shared {
class Instance;
}

namespace GameCore::Rules::Placement {
class ExpelOptions;
class Instance;
enum class InstanceKind : int;
enum class MapLayers : int;
}

namespace GameCore::Rules::Placement::Shared {
class Instance;
}

namespace GameCore::Rules::Players {
class Instance;
enum class InstanceKind : int;
}

namespace GameCore::Rules::Players::Shared {
class Instance;
}

namespace GameCore::Rules::Religions {
enum class InstanceKind : int;
}

namespace GameCore::Rules::Techs {
enum class InstanceKind : int;
}

namespace GameCore::Rules::Units {
class Instance;
enum class InstanceKind : int;
}

namespace GameCore::Rules::Units::Shared {
class Instance;
}

namespace GameCore::Rules::Yields {
class Instance;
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
class SingleLocation;
class SingleUnit;
enum class ParameterTypes : int;
struct InstanceRef {};
}

namespace GameCore::Tag {
class Repository;
}

namespace GameCore::Trade {
class CityRouteInfo;
class Edge;
class Graph;
class Manager;
class Movement;
class MovementPathFinder;
class PathTransportationFeatures;
class PathfinderCachingJob;
class Route;
class Vertex;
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
class Archaeology;
class AttackRangeModifiers;
class CInstance;
class CManager;
class CombatModifiers;
class Espionage;
class Experience;
class GreatPerson;
class HealthModifiers;
class HealthReligionModifiers;
class Hero;
class IInstance;
class IManager;
class InitializationParameters;
class Instance;
class Manager;
class MovementModifiers;
class MovementNode;
class MovementNodeArray;
class MovementObstacles;
class Religion;
class RockBand;
class SightModifiers;
class Trade;
enum class DynamicParameters : int;
enum class TemplateType : int;
struct EspionageBonusList {};
struct EspionageTimeReductionList {};
struct InitiationYieldPopulationList {};
}

namespace GameCore::Unit::Commands {
class ActivateGreatPerson;
class Airlift;
class BaseHandler;
class BuildingProduction;
class Cancel;
class Command;
class CondemnHeretic;
class Delete;
class DisperseClan;
class DistrictProduction;
class EnterFormation;
class ExecuteScript;
class ExitFormation;
class FormArmy;
class FormCorps;
class HarvestWonder;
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
class Jump;
class Manager;
class NameUnit;
class Paradrop;
class PetTheDog;
class PlunderTradeRoute;
class PriorityTarget;
class ProjectProduction;
class Promote;
class RaidClan;
class Request;
class SpreadDissent;
class Unlevy;
class Upgrade;
class Wake;
class WonderProduction;
struct ResultsType {};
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
class CondemnHeretic;
class DistrictProduction;
class NameUnit;
class PlunderTradeRoute;
class Upgrade;
}

namespace GameCore::Unit::Movement {
class PlotEntryWithTurns;
struct PlotList {};
}

namespace GameCore::Unit::Operations {
class AirAttack;
class Alert;
class AutomateExplore;
class BaseHandler;
class BuildDistrict;
class BuildImprovement;
class BuildRoute;
class ClearContamination;
class CoastalRaid;
class ConvertBarbarians;
class Deploy;
class DesignatePark;
class Disembark;
class Embark;
class EvangelizeBelief;
class ExecuteScript;
class ExtractArtifact;
class Fortify;
class FoundCity;
class FoundReligion;
class HarvestResource;
class Heal;
class LaunchInquisition;
class MakeTradeRoute;
class Manager;
class MoveTo;
class MoveToUnit;
class Node;
class Operation;
class OperationQueue;
class Pillage;
class PillageRoute;
class PlantForest;
class PreOperationState;
class RangeAttack;
class ReBase;
class ReligiousHeal;
class RemoveFeature;
class RemoveHeresy;
class RemoveImprovement;
class Repair;
class RepairRoute;
class Request;
class RestRepair;
class Retrain;
class RouteTo;
class SkipTurn;
class Sleep;
class SpreadReligion;
class SpyBaseHandler;
class SpyCounterspy;
class SpyDisruptRocketry;
class SpyGainSources;
class SpyGreatWorkHeist;
class SpyListeningPost;
class SpyRecruitPartisans;
class SpySabotageProduction;
class SpySiphonFunds;
class SpyStealTechBoost;
class SpyTravelNewCity;
class SpyZombify;
class SwapUnits;
class TeleportTo;
class TeleportToCity;
class Upgrade;
class WMDStrike;
class WaitFor;
enum class InsertMode : int;
struct ProcessingData {};
struct ResultsType {};
struct StartData {};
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
class SpyCounterspy;
class SpyDisruptRocketry;
class SpyFabricateScandal;
class SpyFomentUnrest;
class SpyGainSources;
class SpyGreatWorkHeist;
class SpyListeningPost;
class SpyNeutralizeGovernor;
class SpyRecruitPartisans;
class SpySabotageProduction;
class SpySiphonFunds;
class SpyStealTechBoost;
class SpyTravelNewCity;
class TeleportToCity;
}

namespace GameCore::Unit::Operations::XP2 {
class BuildImprovement;
class BuildImprovementAdjacent;
class BuildRoute;
class CoastalRaid;
class MakeTradeRoute;
class Pillage;
class RemoveFeature;
class RemoveImprovement;
class Repair;
class RestRepair;
class SpreadReligion;
class SpyBreachDam;
class TourismBomb;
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
struct Constants1 {};
}

namespace GameCore::Unit::Sight {
class Manager;
class PlotEntry;
}

namespace GameCore::Unit::Upgrade {
class Manager;
}

namespace GameCore::UnitAbility::Reflection {
class Variants1;
}

namespace GameCore::UnitExperience::Reflection {
class Variants1;
struct Constants1 {};
struct NameString {};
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

namespace GameCore::Utilities {
template<class> class Queue;
template<class> class WeightedVector;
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
struct ChangedObjectMap {};
struct IDatabasePtr {};
struct ValueChangedList {};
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
struct InstanceList {};
struct InstancePtr {};
}

namespace GameCore::WorldBuilder::Configuration {
class Manager;
class MapScriptHandler;
class RulesetHandler;
struct ConfigurationValueHandler {};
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
struct EdgeIndices {};
struct PlotIndicies {};
struct PlotValueHandler {};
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
class Instance;
}

namespace GameCore::XP2::Game {
class Instance;
}

namespace GameCore::XP2::Map {
class Instance;
}

namespace GameCore::XP2::Reporting::Notification {
class Manager;
}

namespace GameCore::XP2::Unit::Commands {
class Manager;
}

namespace GameCore::YieldMonitor {
class Instance;
}

namespace GameEffects {
class ArgumentDefinition;
class ArgumentFunction;
class ArgumentProcessor;
class AttachModifierResult;
class CollectionParameters;
class CombatProposals;
class CreateRequirementResult;
class DatabaseUtility;
class DatabaseWriter;
class EffectParameters;
class IAllianceInterface;
class IBeliefInterface;
class ICityInterface;
class ICombatResultsInterface;
class IDistrictInterface;
class IEmergencyInterface;
class IGameInterface;
class IGovernorInterface;
class IImprovementInterface;
class IModifier;
class IModifierCollection;
class IModifierCollectionFactory;
class IModifierDefinition;
class IModifierEffect;
class IModifierEffectFactory;
class IModifierFactory;
class IModifierObject;
class IPlayerInterface;
class IPlotInterface;
class IPlotYieldsInterface;
class IProposedCombatInterface;
class IRandomInterface;
class IReligionInterface;
class IRequirement;
class IRequirementDefinition;
class IRequirementFactory;
class IRequirementSet;
class IRequirementSetDefinition;
class IRequirementSetFactory;
class ITeamInterface;
class ITradeRouteInterface;
class IUnitDeathInterface;
class IUnitInterface;
class ImprovementReference;
class Instance;
class MetaDataProvider;
class ModifierLibrary;
class ModifierSystem;
class ObjectPool;
class PlotGoodyHutReference;
class PlotYieldData;
class PlotYields;
class ProposedCombat;
class RequirementLibrary;
class RequirementParameters;
class RequirementSetParameters;
class RequirementSystem;
class SimpleModifierDefinition;
class SimpleRequirementDefinition;
class SimpleRequirementSetDefinition;
class TextProvider;
class UnitGoodyHutReference;
class Validation;
enum class AttachModifierResultCode : int;
enum class CitySubType : int;
enum class CreateRequirementResultCode : int;
enum class DistrictSubType : int;
enum class GameSubType : int;
enum class GovernorSubType : int;
enum class PlayerSubType : int;
enum class RequirementState : int;
enum class SubRequirementState : int;
enum class UnitSubType : int;
enum class ValidateDefinitionResult : int;
struct AllianceReference {};
struct ArgumentList {};
struct ArgumentNumeric {};
struct ArgumentString {};
struct Arguments {};
struct BeliefReference {};
struct CityReference {};
struct CollectionTypeId {};
struct DistrictReference {};
struct EffectTypeId {};
struct EmergencyReference {};
struct GameEventHandler {};
struct GameReference {};
struct LocalizedString {};
struct ModifierCollectionReference {};
struct ModifierDefinitionReference {};
struct ModifierDefinitionReferenceList {};
struct ModifierEffectReference {};
struct ModifierFlags {};
struct ModifierId {};
struct ModifierObjectReference {};
struct ModifierObjectReferenceList {};
struct ModifierObjectTypeId {};
struct ModifierReference {};
struct ModifierReferenceList {};
struct ModifierTypeId {};
struct PlayerReference {};
struct PlotIndex {};
struct PlotReference {};
struct RequirementDefinitionReference {};
struct RequirementId {};
struct RequirementReference {};
struct RequirementReferenceList {};
struct RequirementSetDefinitionReference {};
struct RequirementSetId {};
struct RequirementSetReference {};
struct RequirementSetTypeId {};
struct RequirementTypeId {};
struct Signal {};
struct SignalWithObject {};
struct TypeInfo {};
struct TypeInfoArgument {};
struct UnitReference {};
template<class> class AutoRegister;
template<class> class FactoryRepository;
template<class> class Registry;
}

namespace GameEffects::Collections {
class AllArtifactExtractions;
class AllCapitalCities;
class AllCapturedCities;
class AllCities;
class AllDistricts;
class AllPlayers;
class AllPlotYields;
class AllTeams;
class AllUnitDeaths;
class AllUnits;
class AllianceCities;
class AllianceCombats;
class AllianceDistricts;
class AlliancePlayers;
class AllianceTradeRoutes;
class AllianceTrainedUnits;
class AllianceUnits;
class CityDistricts;
class CityPlotYields;
class CityTrainedUnits;
class CombatResults;
class EmergencyCapitalCities;
class EmergencyCities;
class EmergencyCombats;
class EmergencyDistricts;
class EmergencyPlayers;
class EmergencyTradeRoutes;
class EmergencyUnits;
class MajorOpposingPlayers;
class MajorOpposingTeams;
class MajorPlayers;
class MajorTeams;
class Owner;
class OwnerCity;
class OwnerPlayer;
class OwnerUnit;
class PlayerAlliances;
class PlayerBuiltCities;
class PlayerCapitalCity;
class PlayerCapturedCities;
class PlayerCities;
class PlayerCityStateUnits;
class PlayerCombat;
class PlayerDistricts;
class PlayerGovernors;
class PlayerImprovements;
class PlayerPlotYields;
class PlayerTrainedUnits;
class PlayerUnitCombatResults;
class PlayerUnits;
class SimpleCollection;
class SinglePlotYields;
class TeamCapitalCities;
class TeamCapturedCities;
class TeamCities;
class TeamDistricts;
class TeamPlayers;
class TeamUnits;
class UnitCombat;
class UnitNearestOwnerCity;
}

namespace GameEffects::Effects {
class ActivateVolcanoes;
class AddBelief;
class AddCultureBombTrigger;
class AddDiploActionOverride;
class AddDiploCombatModifier;
class AddDiploMovementModifier;
class AddDiploVisibility;
class AddDiploYieldModifier;
class AddExpendedGreatPersonTiles;
class AddFavor;
class AddMountainPortal;
class AddPlayerBeliefYield;
class AddPlayerProjectAvailability;
class AddReligiousBeliefYield;
class AddReligiousBuilding;
class AddReligiousBuildingMultiplier;
class AddReligiousUnit;
class AddSequesteredCarbon;
class AddUpgradeMilitaryFormationOnCityConquest;
class AdjustAccumulatingBonus;
class AdjustActiveBuildingProduction;
class AdjustAddAmenityPerAdjacentLuxury;
class AdjustAdditionalPillaging;
class AdjustAdjacentCityRiverBuildingProduction;
class AdjustAdjacentCityRiverDistrictProduction;
class AdjustAdjacentLevyCombatBonus;
class AdjustAllBuildingProductionModifier;
class AdjustAllBuildingsPurchaseCost;
class AdjustAllDistrictProductionModifier;
class AdjustAllDistrictsProduction;
class AdjustAllDistrictsPurchaseCost;
class AdjustAllGreatWorksTourismModifier;
class AdjustAllGreatWorksYieldsModifier;
class AdjustAllProjectsProduction;
class AdjustAllUnitProductionModifier;
class AdjustAllUnitsPurchaseCost;
class AdjustAlliancePlayerStrengthModifier;
class AdjustAnyoneCondemnsFavor;
class AdjustAnyonePlunderFavor;
class AdjustAnyoneTradeToFavor;
class AdjustAttackerStrengthModifier;
class AdjustAutoThemedBuildingsWithXSlots;
class AdjustBannedDiplomaticActions;
class AdjustBannedDiplomaticActionsSpecificCivilization;
class AdjustBlockEntryUnitType;
class AdjustBonusRate;
class AdjustBoostAllSpies;
class AdjustBorderExpansion;
class AdjustBuildingHousing;
class AdjustBuildingProduction;
class AdjustBuildingPurchaseCost;
class AdjustBuildingSpreadCharges;
class AdjustBuildingYieldChange;
class AdjustBuildingYieldModifier;
class AdjustBuildingYieldModifiersForDistrict;
class AdjustCO2GenerationReduction;
class AdjustCanFaithPurchaseDistricts;
class AdjustChangeResourcePowerProvidedGovernor;
class AdjustCitiesFreshWaterBonus;
class AdjustCitiesUrbanDefenses;
class AdjustCityAirDefenseBonus;
class AdjustCityAllMilitaryUnitsProduction;
class AdjustCityAllYieldsChange;
class AdjustCityAllowedImprovement;
class AdjustCityAllowedIncomingRegionalStacking;
class AdjustCityAlwaysLoyal;
class AdjustCityAmenitiesFromCityStates;
class AdjustCityAmenitiesFromGovernors;
class AdjustCityAmenitiesFromGreatPeople;
class AdjustCityAmenitiesFromReligion;
class AdjustCityAppeal;
class AdjustCityAttacksPerTurn;
class AdjustCityCanPurchaseDistricts;
class AdjustCityCombatBonus;
class AdjustCityCorpsArmyProduction;
class AdjustCityEntertainment;
class AdjustCityEntertainmentFromWonderAdjacentNextToLake;
class AdjustCityExtraAccumulate;
class AdjustCityExtraAccumulateForStrategicDiversity;
class AdjustCityExtraAccumulateSpecificResource;
class AdjustCityExtraAmenityForLuxuryDiversity;
class AdjustCityExtraDistricts;
class AdjustCityFreePower;
class AdjustCityFriendlyCombatBonus;
class AdjustCityGoldFromCitizens;
class AdjustCityGreatPersonPointsModifier;
class AdjustCityGreatWorkYield;
class AdjustCityGreenEnergyTourism;
class AdjustCityGrowth;
class AdjustCityHappinessGreatPerson;
class AdjustCityHappinessYield;
class AdjustCityHitPoints;
class AdjustCityHousingFromGreatPeople;
class AdjustCityHousingFromGreatWorks;
class AdjustCityHousingPerDistrict;
class AdjustCityIdentityPerCitizen;
class AdjustCityIdentityPerTurn;
class AdjustCityIdentityPressure;
class AdjustCityIdentityPressureFromAges;
class AdjustCityIgnoreStrategicResourceRequirements;
class AdjustCityImprovementTourism;
class AdjustCityInnerDefense;
class AdjustCityNationalParkTourism;
class AdjustCityOuterDefense;
class AdjustCityPopulation;
class AdjustCityPopulationCreateUnit;
class AdjustCityPreventBypassOuterDefenses;
class AdjustCityPreventMeleeAttackOuterDefenses;
class AdjustCityProductionBuilding;
class AdjustCityProductionDistrict;
class AdjustCityProductionUnit;
class AdjustCityProperty;
class AdjustCityRangedStrike;
class AdjustCityReligionExtraPromotions;
class AdjustCityReligionIgnoreCombat;
class AdjustCityReligionIgnorePressure;
class AdjustCityReligionOnCapture;
class AdjustCityReligionPressure;
class AdjustCityReligiousCombatBonus;
class AdjustCityReligiousHeal;
class AdjustCityRequiredPower;
class AdjustCityResourceHarvestBonus;
class AdjustCitySettlerConsumePop;
class AdjustCitySiegeProtection;
class AdjustCitySpyBonus;
class AdjustCityStateTradeRouteDistrictYield;
class AdjustCityStateTradeRouteFlatYield;
class AdjustCityStrategicResourceRequirementModifier;
class AdjustCityTourism;
class AdjustCityTourismLateEras;
class AdjustCityTourismPerFeature;
class AdjustCityTradeRouteYieldForDomestic;
class AdjustCityTradeRouteYieldForInternational;
class AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational;
class AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic;
class AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational;
class AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic;
class AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational;
class AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational;
class AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational;
class AdjustCityYieldChange;
class AdjustCityYieldFromForeignTradeRoutesPassingThrough;
class AdjustCityYieldFromPoweredBuilding;
class AdjustCityYieldModifier;
class AdjustCityYieldModifierFromFaith;
class AdjustCityYieldModifierPerGovernorTitle;
class AdjustCityYieldPerDistrict;
class AdjustCityYieldPerFlood;
class AdjustCityYieldPerMajorTradePartner;
class AdjustCityYieldPerPopulation;
class AdjustCityYieldPerTerrainClassCities;
class AdjustCityYieldPerTerrainClassCitiesImprovement;
class AdjustCityYieldPerTerrainType;
class AdjustCivicBoost;
class AdjustCondemnProhibited;
class AdjustCorpsArmyModifiedStrength;
class AdjustCorpsArmyPrereq;
class AdjustCultureBombConvertsCity;
class AdjustDefenderStrengthModifier;
class AdjustDiplomaticActionPreference;
class AdjustDisableHealing;
class AdjustDisableInfluence;
class AdjustDisablePatronage;
class AdjustDisableSettling;
class AdjustDistrictAddNavalUnit;
class AdjustDistrictAdjacentNaturalWonderProduction;
class AdjustDistrictAirSlots;
class AdjustDistrictAmenity;
class AdjustDistrictAttackRange;
class AdjustDistrictBaseYieldChange;
class AdjustDistrictBuildingProduction;
class AdjustDistrictExtraEntertainment;
class AdjustDistrictExtraRegionalEntertainment;
class AdjustDistrictExtraRegionalRange;
class AdjustDistrictExtraRegionalYield;
class AdjustDistrictGreatPersonPoints;
class AdjustDistrictHousing;
class AdjustDistrictPrereq;
class AdjustDistrictProduction;
class AdjustDistrictProperty;
class AdjustDistrictTourismAdjacencyYieldModifier;
class AdjustDistrictTourismChange;
class AdjustDistrictWithinOneHexEspionageDefenseBonus;
class AdjustDistrictYieldBasedOnAdjacencyBonus;
class AdjustDistrictYieldBasedOnAppeal;
class AdjustDistrictYieldChange;
class AdjustDistrictYieldModifier;
class AdjustDuplicateFirstInfluenceToken;
class AdjustDuplicateInfluenceTokenWhenRivalGovernment;
class AdjustDuplicateInfluenceTokenWhenSameReligion;
class AdjustDuplicateInfluenceTokenWhenTradeRouteTo;
class AdjustEmbarkedUnitMovement;
class AdjustEscapeBoost;
class AdjustExtraAccumaltionTerrainModifier;
class AdjustExtraGreatWorkSlots;
class AdjustExtraHealGovernor;
class AdjustExtraStartingPopulationOffHomeContinent;
class AdjustExtraUnitCopy;
class AdjustExtraUnitCopyTag;
class AdjustFaithPeacefulReligionFounders;
class AdjustFeatureAppealModifier;
class AdjustFeatureNoImprovementAppealGovernor;
class AdjustFeaturePrereq;
class AdjustFlatBonus;
class AdjustFollowerYieldModifier;
class AdjustForbidLandRoute;
class AdjustFreeCivicBoostFirstTradingPostEachCiv;
class AdjustFreeCivicBoostWonderEra;
class AdjustFreeTechBoostFirstTradingPostEachCiv;
class AdjustFreeTechBoostWonderEra;
class AdjustGainsAllFollowerBeliefs;
class AdjustGainsFounderBeliefMajorityReligion;
class AdjustGameProperty;
class AdjustGameRealismSetting;
class AdjustGlobalWMDStockpile;
class AdjustGoldDispersal;
class AdjustGovernmentSlotType;
class AdjustGovernmentSlotTypeGrantFavor;
class AdjustGovernmentSlots;
class AdjustGovernorAlliancePoints;
class AdjustGovernorGrievenceScore;
class AdjustGovernorIdentityPressure;
class AdjustGovernorUseFavor;
class AdjustGreatPersonGuarantee;
class AdjustGreatPersonPatronageDiscountPercent;
class AdjustGreatPersonPointPercent;
class AdjustGreatPersonPoints;
class AdjustGreatPersonPointsRefundPercent;
class AdjustGreatWorkObjectNoTourism;
class AdjustGreatWorkObjectTourismModifier;
class AdjustGrievanceDecay;
class AdjustGrievanceGeneration;
class AdjustHealCharges;
class AdjustIdentityPerTurnFromNearbyGreatWorks;
class AdjustIdentityPerTurnFromNearbyWonders;
class AdjustIgnoreIdentityPressure;
class AdjustImprovementAmenity;
class AdjustImprovementGoodyHut;
class AdjustImprovementHousing;
class AdjustImprovementProperty;
class AdjustImprovementValidTerrain;
class AdjustInfluencePointsPerTurn;
class AdjustInquisitionStartCharges;
class AdjustLoyaltyFromGreatWorksCitizenModifier;
class AdjustModifiedFreePowerInCity;
class AdjustMostAdvancedStrategicResourceCount;
class AdjustMultiplyTreasury;
class AdjustNaturalWonderAmenity;
class AdjustNeutralizeIndefinitely;
class AdjustNoFreshWaterHousing;
class AdjustNoGreatPersonPoints;
class AdjustNumUnitsSupported;
class AdjustNumberAlliesCombatBonus;
class AdjustPlayerAddChopYield;
class AdjustPlayerAllAlliancesProvideSharedVis;
class AdjustPlayerAllianceFavorMultiplier;
class AdjustPlayerAlliancePointsForCommonEnemyModifier;
class AdjustPlayerAlliancePointsForModifier;
class AdjustPlayerAlliancePointsForTradeModifier;
class AdjustPlayerAlliedWarWarmongerDiscount;
class AdjustPlayerAlwaysAllowCommemorationQuestCount;
class AdjustPlayerAlwaysFullReligiousTourism;
class AdjustPlayerAlwaysLoyalCoastalHomeContinent;
class AdjustPlayerAutoThemedBuilding;
class AdjustPlayerBanChop;
class AdjustPlayerBanCityProduction;
class AdjustPlayerBanPolicy;
class AdjustPlayerBanResource;
class AdjustPlayerBanUnitProductionYield;
class AdjustPlayerBidCostModifier;
class AdjustPlayerBuffUnitProductionYield;
class AdjustPlayerBuildingFavor;
class AdjustPlayerCapital;
class AdjustPlayerCityTiles;
class AdjustPlayerCounterSpyYieldAwardPerLevel;
class AdjustPlayerCulturalIdentityPressureRadiusFromCapital;
class AdjustPlayerDiplomaticVP;
class AdjustPlayerEmbarkUnitPass;
class AdjustPlayerEmergencyFavorModifier;
class AdjustPlayerEnforceBorders;
class AdjustPlayerEraScore;
class AdjustPlayerEraScorePerAerodromeBuildingConstructed;
class AdjustPlayerEraScorePerArmyKilled;
class AdjustPlayerEraScorePerArtifactExtracted;
class AdjustPlayerEraScorePerCityReligionConversion;
class AdjustPlayerEraScorePerCivicBoost;
class AdjustPlayerEraScorePerContinentDiscovered;
class AdjustPlayerEraScorePerCorpsKilled;
class AdjustPlayerEraScorePerCultureBuildingConstructed;
class AdjustPlayerEraScorePerCurrentCivic;
class AdjustPlayerEraScorePerCurrentTech;
class AdjustPlayerEraScorePerDistrictConstructed;
class AdjustPlayerEraScorePerGreatPersonEarned;
class AdjustPlayerEraScorePerIndustrialBuildingConstructed;
class AdjustPlayerEraScorePerNaturalWonderDiscovered;
class AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR;
class AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled;
class AdjustPlayerEraScorePerScienceBuildingConstructed;
class AdjustPlayerEraScorePerSpySuccessfulMission;
class AdjustPlayerEraScorePerTechBoost;
class AdjustPlayerEraScorePerTradeRouteCompleted;
class AdjustPlayerEraScorePerUnitPromotionEarned;
class AdjustPlayerExtraFavorPerTurn;
class AdjustPlayerFaithFromDispersal;
class AdjustPlayerFavorRefundForSuccessfulResolution;
class AdjustPlayerFreeGreatPersonPoints;
class AdjustPlayerFreeResourceImport;
class AdjustPlayerFreeResourceImportExtraction;
class AdjustPlayerFullAccessOneStrategic;
class AdjustPlayerGainTilesEnRoute;
class AdjustPlayerGoldInterestPercent;
class AdjustPlayerGovernorPoints;
class AdjustPlayerGreatPersonFavorModifier;
class AdjustPlayerHealingFromDispersal;
class AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin;
class AdjustPlayerImmediateTradingPost;
class AdjustPlayerImprovedRouteLevel;
class AdjustPlayerInternationalTradeRouteYieldModifier;
class AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity;
class AdjustPlayerJointWarExperience;
class AdjustPlayerJointWarPlunder;
class AdjustPlayerLeviedUnitUpgradeDiscountPercent;
class AdjustPlayerLevyDiscount;
class AdjustPlayerLoyaltyMartialLawModifier;
class AdjustPlayerMaxWarmongerPercent;
class AdjustPlayerNoCapResource;
class AdjustPlayerNoOccupationPenalties;
class AdjustPlayerOpenBordersFromInfluence;
class AdjustPlayerOtherGovernmentIntolerance;
class AdjustPlayerOverallTourismReduction;
class AdjustPlayerOwnedBonusResourceAmenities;
class AdjustPlayerOwnedLuxuryAmenities;
class AdjustPlayerPolicyFavor;
class AdjustPlayerPostCombatLoyalty;
class AdjustPlayerPostPillageLoyalty;
class AdjustPlayerPreventHarvestResource;
class AdjustPlayerProgressDiffTradeBonus;
class AdjustPlayerProperty;
class AdjustPlayerRandomCivicBoostGoodyHut;
class AdjustPlayerRandomEventsAvoided;
class AdjustPlayerRandomTechnologyBoostGoodyHut;
class AdjustPlayerReligiousTourismReduction;
class AdjustPlayerResourceAccumulationModifier;
class AdjustPlayerResourceStockpileCap;
class AdjustPlayerRockBandUnitAlbumSales;
class AdjustPlayerScienceVP;
class AdjustPlayerScienceVPPerTurn;
class AdjustPlayerSendInfluenceTokenFavorByBonusType;
class AdjustPlayerSendTradeRouteFavorByBonusType;
class AdjustPlayerSkipFreeCityStepModifier;
class AdjustPlayerSpyBonus;
class AdjustPlayerStealTechBoosts;
class AdjustPlayerStrengthModifier;
class AdjustPlayerSuzerainBonusDisabled;
class AdjustPlayerSuzerainFavorByBonusType;
class AdjustPlayerSuzerainFavorMultiplier;
class AdjustPlayerTargetCitySpyYieldPercent;
class AdjustPlayerTerrainWorkImpassableModifier;
class AdjustPlayerTokenOnFirstMeeting;
class AdjustPlayerTokenOnTradeRouteStarted;
class AdjustPlayerTourism;
class AdjustPlayerTourismFavor;
class AdjustPlayerTourismFromNationalParks;
class AdjustPlayerTradeRouteByBonusTypeModifier;
class AdjustPlayerTradeRouteDestinationYieldForAllyRoute;
class AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute;
class AdjustPlayerTradeRouteOriginYieldForAllyRoute;
class AdjustPlayerTradeRouteOriginYieldForSuzerainRoute;
class AdjustPlayerTradeRouteReligiousPressure;
class AdjustPlayerTradeRouteTourismModifier;
class AdjustPlayerTradeRouteYieldModifier;
class AdjustPlayerTradeRouteYieldPerFollower;
class AdjustPlayerTradeRouteYieldPerImprovementInTargetCity;
class AdjustPlayerTradeRouteYieldPerPathTile;
class AdjustPlayerTradeRouteYieldPerPostInForeignCity;
class AdjustPlayerTradeRouteYieldPerPostInOwnCity;
class AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic;
class AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational;
class AdjustPlayerUnitDistrictPercent;
class AdjustPlayerUnitProjectPercent;
class AdjustPlayerUnitUpgradeDiscountPercent;
class AdjustPlayerUnitUpgradeResourceCostDiscount;
class AdjustPlayerUnitWonderPercent;
class AdjustPlayerValidBuilding;
class AdjustPlayerValidImprovement;
class AdjustPlayerValidUnitBuild;
class AdjustPlayerWMDCount;
class AdjustPlayerWarmongerMultiplier;
class AdjustPlayerYieldChange;
class AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource;
class AdjustPlayerYieldChangePerTributary;
class AdjustPlayerYieldChangePerUsedInfluenceToken;
class AdjustPlayerYieldModifierPerEarnedGreatPerson;
class AdjustPlayerYieldModifierPerTributary;
class AdjustPlotPurchaseCost;
class AdjustPlotPurchaseCostTerrain;
class AdjustPlotYield;
class AdjustPolicyAmenity;
class AdjustPolicyHousing;
class AdjustPopulationAfterConquest;
class AdjustPopulationFromPlot;
class AdjustPreventStructuralDamage;
class AdjustProjectProduction;
class AdjustRandomEventModifiedDamageOpposingPlayer;
class AdjustRandomEventNoUnitDamage;
class AdjustReligionAmenitiesForMinimumFollowers;
class AdjustReligionAwardsEnvoy;
class AdjustReligionAwardsEnvoyReligiousPressure;
class AdjustReligionBuildingDiscount;
class AdjustReligionEnableAutoSpread;
class AdjustReligiousCombatLoss;
class AdjustReligiousSpreadDistance;
class AdjustReligiousSpreadStrength;
class AdjustResourceYieldByCount;
class AdjustRiverDistrictProduction;
class AdjustRiverWonderProduction;
class AdjustRockBandLevelDistrict;
class AdjustRockBandLevelImprovement;
class AdjustRockBandLevelNationalPark;
class AdjustRockBandLevelNaturalWonder;
class AdjustRockBandTourismBombValueTargetPeace;
class AdjustSettledForeignContinentUnitClass;
class AdjustSpaceRaceProjectsProduction;
class AdjustSpyCounterspyAdjacentLevelBoost;
class AdjustSpyCounterspyEntireCity;
class AdjustSpyEstablishTime;
class AdjustSpyOffensiveOperationTime;
class AdjustSpyOperationChance;
class AdjustSpyOperationTime;
class AdjustTechnologyBoost;
class AdjustTerrainYieldFromAdjacentImprovements;
class AdjustTourismBombConvertCity;
class AdjustTourismBombDistrict;
class AdjustTourismBombNationalPark;
class AdjustTourismBombNaturalWonder;
class AdjustTourismBombRange;
class AdjustTourismBombValueImprovement;
class AdjustTradeRouteCapacity;
class AdjustTradeRouteCapacityOnMeeting;
class AdjustTradeRouteWaterRange;
class AdjustTradeRouteYield;
class AdjustTradeRouteYieldChange;
class AdjustTradeRouteYieldForDomestic;
class AdjustTradeRouteYieldForInternational;
class AdjustTradeRouteYieldFromOthers;
class AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic;
class AdjustTradeRouteYieldPerSpecialtyDistrictForInternational;
class AdjustTradeRouteYieldToOthers;
class AdjustTraitAmenity;
class AdjustUnitAdvancedCoastalRaid;
class AdjustUnitAdvancedPillaging;
class AdjustUnitAgainstDistrictCombatBonus;
class AdjustUnitAntiAirStrength;
class AdjustUnitAttackAndMove;
class AdjustUnitAttackExperienceModifier;
class AdjustUnitAttackRange;
class AdjustUnitBarbarianCombat;
class AdjustUnitBuildCharges;
class AdjustUnitBypassCombatUnit;
class AdjustUnitBypassWalls;
class AdjustUnitBypassWallsPromotionClass;
class AdjustUnitCannotAttack;
class AdjustUnitClearTerrainStartMovement;
class AdjustUnitCombatCapture;
class AdjustUnitCombatStrength;
class AdjustUnitCombatStrengthForEra;
class AdjustUnitCombatUnitCapture;
class AdjustUnitConvertsBarbarians;
class AdjustUnitDamage;
class AdjustUnitDiploVizCombatModifier;
class AdjustUnitDirectLoyaltyDamage;
class AdjustUnitDisasterCharges;
class AdjustUnitDomainProduction;
class AdjustUnitEnableWallAttack;
class AdjustUnitEnableWallAttackPromotionClass;
class AdjustUnitEnableWallAttackWholeGame;
class AdjustUnitEnableWallAttackWholeGamePromotionClass;
class AdjustUnitEnableWallAttackWholeGameSameReligion;
class AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass;
class AdjustUnitEnemyTerritoryStartMovement;
class AdjustUnitEnterForeignLands;
class AdjustUnitEraStrengthModifier;
class AdjustUnitEscortMobility;
class AdjustUnitEvictPercent;
class AdjustUnitExertZoc;
class AdjustUnitExperienceLevel;
class AdjustUnitExperienceModifier;
class AdjustUnitExtractSeaArtifacts;
class AdjustUnitFaithOnDistrictPlunder;
class AdjustUnitFaithOnImprovementPlunder;
class AdjustUnitFightWhileEmbarked;
class AdjustUnitFlankingBonusModifier;
class AdjustUnitForceRetreat;
class AdjustUnitForeignSpread;
class AdjustUnitFriendlyTerritoryCombat;
class AdjustUnitFriendlyTerritoryStartMovement;
class AdjustUnitGrantExperience;
class AdjustUnitGreatPeoplePointsPerKill;
class AdjustUnitGreatPeoplePointsPerKillStrength;
class AdjustUnitGreatPersonCharges;
class AdjustUnitHeal;
class AdjustUnitHealingModifiers;
class AdjustUnitHealingReligionModifiers;
class AdjustUnitHiddenVisibility;
class AdjustUnitHolyCitiesCombatModifier;
class AdjustUnitIgnoreCliffWalls;
class AdjustUnitIgnoreRangedVsDistrictPenalty;
class AdjustUnitIgnoreResourceMaintenance;
class AdjustUnitIgnoreRivers;
class AdjustUnitIgnoreShores;
class AdjustUnitIgnoreStrategicResourceLevied;
class AdjustUnitIgnoreTerrainCost;
class AdjustUnitIgnoreZoc;
class AdjustUnitInitiationYield;
class AdjustUnitInitiationYieldPopulation;
class AdjustUnitJumpAbility;
class AdjustUnitLandVictorySpread;
class AdjustUnitMaintenanceDiscount;
class AdjustUnitMaxLevel;
class AdjustUnitMilitaryFormation;
class AdjustUnitMilitaryPoliciesCombatModifier;
class AdjustUnitMoveAndAttack;
class AdjustUnitMovement;
class AdjustUnitNWDeferredCharges;
class AdjustUnitNeighborCombatModifier;
class AdjustUnitNoForeignSpread;
class AdjustUnitNoReductionForDamage;
class AdjustUnitNumAttacks;
class AdjustUnitOwner;
class AdjustUnitParadropAbility;
class AdjustUnitPerLuxuryAttackModifier;
class AdjustUnitPerUnusedMovementCombatBonus;
class AdjustUnitPillageDistrictModifier;
class AdjustUnitPillageImprovementModifier;
class AdjustUnitPlunderYields;
class AdjustUnitPostCombatHeal;
class AdjustUnitPostCombatYield;
class AdjustUnitPostTourismBombLoyalty;
class AdjustUnitProduction;
class AdjustUnitPromoteNoFinishMoves;
class AdjustUnitProperty;
class AdjustUnitPurchaseCost;
class AdjustUnitRaiding;
class AdjustUnitRelicUponDeath;
class AdjustUnitSeaMovement;
class AdjustUnitSeeHidden;
class AdjustUnitSeeThroughFeatures;
class AdjustUnitSeeThroughTerrain;
class AdjustUnitSight;
class AdjustUnitSpreadCharges;
class AdjustUnitStrengthFromCulturalIdentity;
class AdjustUnitStrengthReductionForDamageModifier;
class AdjustUnitSupportBonusModifier;
class AdjustUnitTagEraProduction;
class AdjustUnitTradeRoutePlunderImmunity;
class AdjustUnitUpgradeGoodyHut;
class AdjustUnitValidTerrain;
class AdjustUnitWMDProtection;
class AdjustUnitWaterProtection;
class AdjustUnitsReligiousStrengthByRelionType;
class AdjustValidFeaturesDistricts;
class AdjustValidFeaturesWonders;
class AdjustWMDMaintenanceModifier;
class AdjustWarWeariness;
class AdjustWaterHousing;
class AdjustWonderAdjacentNaturalWonderProduction;
class AdjustWonderEraProduction;
class AdjustWonderProduction;
class AdjustWonderYieldChange;
class AdjustYieldByNumberOfResources;
class AdjustYieldPerTourismBomb;
class AdoptAllyFoundedReligions;
class AllDistrictsCultureBomb;
class AllianceEffect;
class AllianceGrantSharedVis;
class AlliancePlayerCultureSharingWithAlly;
class AlliancePlayerEnvoyPointsPerAllyTributary;
class AlliancePlayerFaithIncomeFromAllyReligion;
class AlliancePlayerReligiousPressure;
class AlliancePlayerResearchAgreement;
class AlliancePlayerScienceForAllyTechs;
class AlliancePlayerTourismSharingWithAlly;
class AlliancePlayersShareSuzerain;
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
class BaseEffect;
class BecomeCitySuzerain;
class BeliefEffect;
class ChangeUnitOperationAvailable;
class CityAdjustBuildingFeatureYieldChange;
class CityEffect;
class CityGrantHero;
class CityGrantRandomResourceProduct;
class CityLevyUnitsInTerritory;
class CityRecommissionReactor;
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
class DiplomacyArchaeology;
class DiplomacyBaseEffect;
class DiplomacyBrokenPledge;
class DiplomacyBrokenPromise;
class DiplomacyConvertCity;
class DiplomacyCulturalId;
class DiplomacyEspionage;
class DiplomacyForceIncursion;
class DiplomacyGovernments;
class DiplomacyKeptPledge;
class DiplomacyKeptPromise;
class DiplomacyNewWarmonger;
class DiplomacyNoPledge;
class DiplomacyNoPromise;
class DiplomacyOneSidedTrades;
class DiplomacyRandomEffect;
class DiplomacySettledCities;
class DiplomacySimpleEffect;
class DiplomacyTension;
class DiplomacyThirdPartyEffects;
class DiplomacyThirdPartyWarmonger;
class DiplomacyTradeRelations;
class DisableGrievanceDecay;
class DistrictAdjacency;
class DistrictEffect;
class DoNothing;
class EnableBuildingFaithPurchase;
class EnableSpecificBuildingFaithPurchase;
class EnableUnitFaithPurchase;
class ExploreEntireMap;
class FeatureAdjacency;
class FoundForeignContinentCityTradeRouteCapacity;
class GameEffect;
class GoldenAgeTradeRouteCapacity;
class GovernorAdjustCityCopyLuxuriesForImport;
class GovernorAdjustCityCopyStrategicsForImport;
class GovernorAdjustCityTokensGranted;
class GovernorAdjustCityTokensGrantedModifier;
class GovernorAdjustIdentityPerTitle;
class GovernorEffect;
class GrantAbility;
class GrantAirSlots;
class GrantAllTechnologyBoostByEra;
class GrantBoostWithGreatPerson;
class GrantCityLoyalty;
class GrantCityOwnerInfluenceTokenWonder;
class GrantCityRoadToCapital;
class GrantCityTradingPost;
class GrantCityYieldBuildingCreated;
class GrantCityYieldUnitCreated;
class GrantCombatAdjacency;
class GrantFreeBuilding;
class GrantFreeBuildingIgnore;
class GrantFreeCheapestBuilding;
class GrantFreeEnvoysHere;
class GrantFreeGreatPersonClassInCity;
class GrantFreeResourceExtracted;
class GrantFreeResourceFromUnitPlot;
class GrantFreeResourceInCity;
class GrantFreeResourceVisibility;
class GrantFreeUnitByClass;
class GrantFreeUnitByDomain;
class GrantFreeUnitInCity;
class GrantFreeUnitOnPlot;
class GrantHealAfterAction;
class GrantImprovementAdjacentYields;
class GrantInfluenceToken;
class GrantInfluenceTokenLevyMilitary;
class GrantPlayerFaithFromHarvest;
class GrantPlayerFaithFromRemoveFeature;
class GrantPlayerFreeResourceExtracted;
class GrantPlayerRandomCivic;
class GrantPlayerRandomTechnology;
class GrantPlayerReligiousPressureGreatPersonActivated;
class GrantPlayerSpecificTechBoostGreatPerson;
class GrantPlayerSpecificTechnology;
class GrantPlayerYieldUnitCost;
class GrantPlot;
class GrantProductionInCity;
class GrantPromotion;
class GrantRandomCivicBoostByEra;
class GrantRandomCivicBoostsOnNewEra;
class GrantRandomTechnologyBoostByEra;
class GrantRandomTechnologyBoostsOnNewEra;
class GrantRelic;
class GrantReligiousPressureVersusEmergencyMembers;
class GrantRouteInRadius;
class GrantSpy;
class GrantStrengthPerAdjacentUnitType;
class GrantTourismPerExcessLuxuries;
class GrantUnitByClassAndApplyAbility;
class GrantUnitFeatureYield;
class GrantUnitInEachDistrict;
class GrantUnitNaturalWonderYield;
class GrantUnitTerrainYield;
class GrantUnitTypeUnlimitedPromotionChoices;
class GrantUnitWithExperience;
class GrantYield;
class GrantYieldBasedOnCurrentYieldRate;
class GrantYieldPerExcessLuxuries;
class GrantYieldPerFeatureTypeInCity;
class GrantYieldPerGreatWorkInCity;
class GrantYieldPerResourceTypeInCity;
class ImprovementAdjacency;
class KillEmergencyTargetSpyInCity;
class MapRemoveCliffsInDirection;
class NaturalWonderRelic;
class NoCultureBorderExpansion;
class PlayerAdjustEnvoysNonSpecialty;
class PlayerAdjustFavorFromDelegations;
class PlayerAdjustFavorFromEmbassies;
class PlayerAdjustFeatureRequiredForSpecialtyDistricts;
class PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed;
class PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept;
class PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity;
class PlayerAdjustSpecificDistrictGrantEnvoys;
class PlayerAdjustYieldFromDelegations;
class PlayerAdjustYieldFromEmbassies;
class PlayerDiscoverHero;
class PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass;
class PlayerDistrictCreateUnit;
class PlayerDistrictCreateYield;
class PlayerEffect;
class PlayerSendOutGoldToEmergenciesOfType;
class PlayerUnitBuildDisabled;
class PlayerUnitsGrantRandomBasePromotion;
class PurchaseProductionInCity;
class ReplaceGovernmentSlotType;
class RestoreUnitMovement;
class RiverAdjacency;
class StealPopOnPlotToCreateUnit;
class TerrainAdjacency;
class TooltippedTrackedValue;
class TradeRouteCancel;
class TradeRouteDisable;
class TradeRouteEffect;
class TreatCapitalAsHolyCity;
class TreatHolySiteAsHolyCity;
class TriggerGameMechanic;
class UnitEffect;
class UnitTeleport;
class UnitTransferCityAsGiftAndApplyModifier;
enum class IgnoreTypes : int;
enum class StrengthTypes : int;
}

namespace GameEffects::Factories {
class DynamicModifierFactory;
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

namespace GameEffects::Memory {
template<class> class Allocator;
}

namespace GameEffects::Modifiers {
class DynamicModifier;
class DynamicModifierComparator;
struct DynamicModifierDummy_t {};
struct TrackedSubject {};
}

namespace GameEffects::Objects {
class Alliance;
class ArtifactExtraction;
class Belief;
class City;
class CombatResults;
class Congress;
class District;
class Emergency;
class Game;
class Governor;
class Improvement;
class ModifierObject;
class Player;
class PlotYields;
class PotentialTradeRoute;
class ProposedCombat;
class Team;
class TradeRoute;
class Unit;
class UnitDeath;
}

namespace GameEffects::RequirementSets {
class SimpleRequirementSet;
class TestAll;
class TestAny;
}

namespace GameEffects::Requirements {
class AdjacentPlotRequirement;
class AllianceAtWarWithCombatTarget;
class AllianceCityHasRouteBetweenAllies;
class AllianceNotCombatTargetReligion;
class AllianceSharesSecretSociety;
class Ally;
class AlwaysMet;
class AttackerPlotImprovementDefenseStrength;
class AttackerPlotImprovementTypeMatches;
class AttackerPlotRequirement;
class CityConverted;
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
class CityLiberated;
class CityLocationMatches;
class CityOccupied;
class CityOriginalOwner;
class CityOwnerAllyIsAtWar;
class CityRazed;
class CityTransferTypeMatches;
class CivilizationLevel;
class CollectionAllMet;
class CollectionAnyMet;
class CollectionCountAtLeast;
class CollectionCountEquals;
class CollectionCountGreaterThan;
class CollectionRequirement;
class CombatAttackerIsEmergencyMember;
class CombatAttackerIsEmergencyMemberWithScore;
class CombatAttackerIsPlayer;
class CombatDefenderIsEmergencyMember;
class CombatDefenderIsEmergencyMemberWithScore;
class CombatDefenderIsPlayer;
class CombatOtherPlayerIsHuman;
class CombatResultsAttackingUnitHasTag;
class CombatResultsDefenderIsDistrict;
class CombatResultsUnitDied;
class CombatTypeMatches;
class CombatVersusTypeMatches;
class ConstRequirement;
class CultureBombed;
class DeclaredFriend;
class DefensivePact;
class Delegation;
class DemandReceived;
class Denounced;
class DenouncedFriend;
class DistrictTypeMatches;
class EraIs;
class EspionageIntrusionDetected;
class FoundedNoReligion;
class FriendlyCityOccupied;
class GameClimateLevelAtLeast;
class GameEraAtLeast;
class GameEraAtLeastExpansion;
class GameEraAtMostExpansion;
class GameEraIs;
class GameHasCivilizationOrLeaderTrait;
class GameIsMultiplayer;
class GameTurnAtLeast;
class GameTurnMaxReached;
class GameVictoryEnabled;
class GreatPersonTypeMatches;
class HadFriendlyMeeting;
class MapHasFeature;
class Met;
class NearCultureBorder;
class NeverMet;
class NotMet;
class OpenBorders;
class OpponentEraAgeMatches;
class OpponentEraAtLeast;
class OpponentIsBarbarian;
class OpponentIsDistrict;
class OpponentIsFortified;
class OpponentIsFreeCity;
class OpponentIsMinorCiv;
class OpponentIsOtherReligion;
class OpponentIsStronger;
class OpponentIsWounded;
class OpponentUnitDomainMatches;
class OpponentUnitPromotionClassMatches;
class OpponentUnitTagMatches;
class OpponentUnitTypeMatches;
class OpponentWasKilled;
class PlayerAllianceLevelWithPlayer;
class PlayerAlwaysAllowedCommemorationQuest;
class PlayerAtWarAndHaveMet;
class PlayerAtWarWithEmergencyPlayer;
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
class PlayerGotFirstPlaceInEmergency;
class PlayerGotGreatPerson;
class PlayerGotHighTierScoreInEmergency;
class PlayerGotLowTierScoreInEmergency;
class PlayerHandicapAtOrAbove;
class PlayerHappinessLead;
class PlayerHasActiveAllianceOfAtLeastLevel;
class PlayerHasAtLeastNumBuildings;
class PlayerHasAtLeastNumCities;
class PlayerHasAtLeastNumMilitaryUnits;
class PlayerHasBuilding;
class PlayerHasCityOnEmergencyPlotContinent;
class PlayerHasCivic;
class PlayerHasCivilizationOrLeaderTrait;
class PlayerHasCompStompVictory;
class PlayerHasCompletedProject;
class PlayerHasDarkAge;
class PlayerHasDesiredLuxury;
class PlayerHasDistrict;
class PlayerHasEnvoyWithEmergencyPlayer;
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
class PlayerIsAttacking;
class PlayerIsBarbarian;
class PlayerIsCloseToVictory;
class PlayerIsDifferentSecretSociety;
class PlayerIsEmergencyMemberWithScore;
class PlayerIsEmergencyTarget;
class PlayerIsHuman;
class PlayerIsMajor;
class PlayerIsMinor;
class PlayerIsNeighbor;
class PlayerIsNotWarmonger;
class PlayerIsReligionFounder;
class PlayerIsSameReligion;
class PlayerIsSameSecretSociety;
class PlayerIsSameSex;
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
class PlotAdjacentBuildingTypeMatches;
class PlotAdjacentDistrictTypeMatches;
class PlotAdjacentFeatureTypeMatches;
class PlotAdjacentFriendlyTerritory;
class PlotAdjacentFriendlyUnitTagMatches;
class PlotAdjacentFriendlyUnitTypeMatches;
class PlotAdjacentImprovementTypeMatches;
class PlotAdjacentResourceClassTypeMatches;
class PlotAdjacentTerrainTypeMatches;
class PlotAdjacentToCoast;
class PlotAdjacentToLake;
class PlotAdjacentToMountain;
class PlotAdjacentToNaturalWonder;
class PlotAdjacentToOwner;
class PlotAdjacentToOwnerAtWar;
class PlotAdjacentToRiver;
class PlotAdjacentToWonder;
class PlotAdjacentUnitTypeMatches;
class PlotAnyAdjacentResource;
class PlotDistrictIsDefended;
class PlotDistrictIsFunctioning;
class PlotDistrictTagMatches;
class PlotDistrictTypeMatches;
class PlotFeatureTagMatches;
class PlotFeatureTypeMatches;
class PlotHasAnyDistrict;
class PlotHasAnyFeature;
class PlotHasAnyImprovement;
class PlotHasAnyResource;
class PlotHasFallout;
class PlotImprovedResourceClassTypeMatches;
class PlotImprovementTagMatches;
class PlotImprovementTypeMatches;
class PlotIsAppealBetween;
class PlotIsCoast;
class PlotIsCoastalLand;
class PlotIsFreshWater;
class PlotIsHills;
class PlotIsImpassable;
class PlotIsLake;
class PlotIsMountain;
class PlotIsOwnerCapitalContinent;
class PlotNearCapital;
class PlotNearbyFriendlyUnitTagMatches;
class PlotPropertyMatches;
class PlotRequirement;
class PlotResourceClassTypeMatches;
class PlotResourceTagMatches;
class PlotResourceTypeMatches;
class PlotResourceVisible;
class PlotTerrainClassMatches;
class PlotTerrainTypeMatches;
class PlotUnitCityHasAnyDistrict;
class PlotUnitCityHasDistrictSameOwner;
class PlotUnitEmbarked;
class PlotUnitFlanked;
class PlotUnitTypeMatches;
class PlotWonderEra;
class RandomValueLessThan;
class RequirementSetIsMet;
class ResidentEmbassy;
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
class UnitAdjacentToOwnerTerritory;
class UnitDamageMinimum;
class UnitDeathKilledBySpecificUnitType;
class UnitDeathKilledByUnit;
class UnitDeathSpecificUnitType;
class UnitDeathXTurnsAgo;
class UnitDomainMatches;
class UnitEmbarked;
class UnitEraTypeMatches;
class UnitFormationClassMatches;
class UnitHasAbility;
class UnitHasPromotion;
class UnitInEmergencyTargetTerritory;
class UnitInEnemyTerritory;
class UnitInFormation;
class UnitInOwnerTerritory;
class UnitIsBarbarian;
class UnitIsCombat;
class UnitIsLevied;
class UnitNearReligiousCity;
class UnitOnCoast;
class UnitOnHomeContinent;
class UnitPlotHasNationalPark;
class UnitPromotionClassMatches;
class UnitTagMatches;
class UnitTypeMatches;
enum class EraAgeTypes : int;
struct GetCompStompScoreFunction {};
struct GetHordeScoreFunction {};
struct PlayerInstancePtrVec {};
struct PlayerScoreVec {};
struct TeamListPtrVec {};
}

namespace Hex {
class GridPolicy_Base;
class SquareGridPolicyX_OptionalWrapX;
template<class> class DynamicHexGrid;
template<class> class HexGridData;
}

namespace Platform {
struct Allocator {};
struct CriticalSection {};
struct Job {};
struct JobListHandle {};
struct JobSet {};
struct MemoryBuffer {};
}

namespace Serialization {
struct IStream {};
struct OStream {};
}

namespace String {
struct Basic {};
struct BasicA {};
struct BasicU8 {};
}

namespace Types {
struct GUID {};
struct IOPath {};
}

} // namespace xp2

// Namespace functions
namespace xp2 {
namespace GameCore::Definition {
struct CivilizationReference {};
struct ImprovementReference {};
}
namespace GameCore::LocalOptions {
struct MapType {};
}
namespace GameCore::Lua {
struct TempUnitArray {};
}
namespace GameCore::Lua::Utility {
struct NumberOrHashArray {};
struct PropertyMap {};
}
namespace GameCore::Rules::Cities {
struct Instance {};
}
namespace GameCore::Rules::Civics {
struct Instance {};
}
namespace GameCore::Rules::Civilizations {
struct Instance {};
}
namespace GameCore::Rules::Governments {
struct Instance {};
}
namespace GameCore::Rules::Religions {
struct Instance {};
}
namespace GameCore::Rules::Techs {
struct Instance {};
}
} // namespace xp2
