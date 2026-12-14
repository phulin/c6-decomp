#pragma once

#include "GameCore/game_core_types.hpp"
#include "GameCore/Map/Plot/Reflection/CityAttributes1.hpp"
#include "GameCore/Map/Plot/Reflection/Plot.hpp"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <tuple>
#include <vector>

namespace eastl {
class allocator;
template<class, class> class vector;
template<class, class> class list;
}

namespace Types { struct guid_t; }
namespace Localization { class String; }

namespace Data {
using VariantKey = std::uint32_t;
struct TypedVariant;
class TypedVariantKeyedContainer;
class TypedVariantMap;
class TypedVariantVectorMap;
}

namespace c6::requirements { enum State : std::int32_t; }

namespace xp2 {

// Select a pending overload explicitly when its signature would override a live callback.
struct NativeCall {};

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

} // namespace xp2

namespace c6 {
struct AIControl;
struct AIController;
struct AdjustGoldDispersal;
struct AdjustMultiplyTreasury;
struct AdjustPlayerGoldInterestPercent;
struct AdjustPlayerLeviedUnitUpgradeDiscountPercent;
struct AdjustPlayerUnitUpgradeDiscountPercent;
struct AdjustUnitMaintenanceDiscount;
struct AdjustWMDMaintenanceModifier;
struct Autoplay;
struct BarbarianManager;
struct BarbarianTribe;
struct BuildOperation;
struct BuildQueueNode;
struct CachedTurn;
struct CampLocation;
struct CampSite;
struct CityBuildOperation;
struct CityBuildQueue;
struct CityBuildings;
struct CityCitizens;
struct CityCombat;
struct CityCommandRegistry;
struct CityCulture;
struct CityGold;
struct CityGrowth;
struct CityOperationHandler;
struct CityOperationManager;
struct CityPower;
struct CityRangeAttackNotice;
struct CityTurnManager;
struct Clans;
struct ConsiderGovernmentChange;
struct DatabaseLogger;
struct DiplomacyNotification;
struct DistrictCombat;
struct DistrictProduction;
struct FillCivicSlot;
struct FreeCitiesManager;
struct FreeCity;
struct FreePowerSource;
struct Game;
struct GameTurnComplete;
struct GeneratedPowerSource;
struct GlobalAi;
struct GrantUnitTypeUnlimitedPromotionChoices;
struct GrowthBuilding;
struct ManageCitizen;
struct Map;
struct MissionHistoryRecord;
struct Notification;
struct NotificationManager;
struct NotificationPool;
struct NotificationTarget;
struct ObjectPairing;
struct OffMapSpy;
struct PlayerDistrictProduction;
struct PlayerEspionage;
struct PlayerNotifications;
struct PlayerResources;
struct PlayerTurnComplete;
struct PlayerTurnManager;
struct PlayerTurnUnready;
struct PlayerUnitsGrantRandomBasePromotion;
struct Processor;
struct ProjectAmenities;
struct PromoteUnit;
struct Random;
struct RangeAttack;
struct RequiredPowerSource;
struct ResourceConsumed;
struct ResourceConsumption;
struct SetFocus;
struct Stopwatch;
struct SwapTileOwner;
struct TagRepository;
struct TemporaryPowerSource;
struct Treasury;
struct TurnPhase;
struct TurnSegment;
struct UnitExperience;
}

namespace c6::ai_cities {
struct CityBuild;
struct CityEvaluationJob;
struct CityManager;
struct Contract;
struct EconomicAI;
}

namespace c6::apostle_operations {
struct AdjustInquisitionStartCharges;
struct AdjustUnitConvertsBarbarians;
struct ConvertBarbarians;
struct EvangelizeBelief;
struct LaunchInquisition;
}

namespace c6::appeal {
struct AdjustCityAppeal;
struct AdjustFeatureAppealModifier;
struct Instance;
struct PlotIsAppealBetween;
struct PlotRequirement;
}

namespace c6::archaeology {
struct AdjustUnitExtractSeaArtifacts;
struct ExtractArtifact;
struct Record;
struct World;
}

namespace c6::builder {
struct BuildImprovement;
struct BuildImprovementAdjacent;
struct BuildRoute;
struct Improvement;
struct Parameters;
struct PlantForest;
struct Player;
struct RemoveImprovement;
struct Route;
struct RouteCost;
struct RouteXP2;
struct Routes;
struct World;
}

namespace c6::capabilities {
struct Manager;
struct PlayerAllowances;
}

namespace c6::city_combat {
struct AdjustCitiesUrbanDefenses;
struct AdjustCityAirDefenseBonus;
struct AdjustCityAttacksPerTurn;
struct AdjustCityCombatBonus;
struct AdjustCityFriendlyCombatBonus;
struct AdjustCityHitPoints;
struct AdjustCityInnerDefense;
struct AdjustCityOuterDefense;
struct AdjustCityPreventBypassOuterDefenses;
struct AdjustCityPreventMeleeAttackOuterDefenses;
struct AdjustCityRangedStrike;
struct AdjustCitySiegeProtection;
struct AdjustDistrictAttackRange;
}

namespace c6::city_command_requests {
struct CityCommands;
struct Command;
struct Message;
}

namespace c6::city_operations {
struct CityOperations;
struct Message;
}

namespace c6::city_transfer {
struct AdjustPlayerValidBuilding;
struct Destroy;
struct Diplomacy;
}

namespace c6::civics {
struct AddCultureBombTrigger;
struct AllDistrictsCultureBomb;
struct Civic;
struct CivicNode;
struct GameCulture;
struct GreatWorkObjectTourismModifier;
struct PlayerCulture;
}

namespace c6::civics_commands {
struct Cache;
struct Message;
}

namespace c6::cleanup_orders {
struct ClearContamination;
struct PlotHasFallout;
struct Retrain;
}

namespace c6::climate {
struct AtmosphereModel;
struct ClimateDataHandler;
struct ClimateDataModel;
struct DroughtModel;
struct Manager;
struct ResourceModel;
struct SeaLevelModel;
struct StormModel;
}

namespace c6::coastal_raid {
struct AdjustUnitAdvancedCoastalRaid;
struct AdjustUnitRaiding;
struct CoastalRaid;
}

namespace c6::coastal_raid::xp2 {
struct CoastalRaid;
}

namespace c6::combat {
struct AdjustAdjacentLevyCombatBonus;
struct AdjustAlliancePlayerStrengthModifier;
struct AdjustAttackerStrengthModifier;
struct AdjustCityReligiousHeal;
struct AdjustDefenderStrengthModifier;
struct AdjustDisableHealing;
struct AdjustNumUnitsSupported;
struct AdjustNumberAlliesCombatBonus;
struct AdjustPlayerStrengthModifier;
struct AdjustUnitAdvancedPillaging;
struct AdjustUnitAgainstDistrictCombatBonus;
struct AdjustUnitAntiAirStrength;
struct AdjustUnitAttackRange;
struct AdjustUnitBarbarianCombat;
struct AdjustUnitBypassWalls;
struct AdjustUnitBypassWallsPromotionClass;
struct AdjustUnitCannotAttack;
struct AdjustUnitCombatStrength;
struct AdjustUnitCombatUnitCapture;
struct AdjustUnitDiploVizCombatModifier;
struct AdjustUnitEnableWallAttack;
struct AdjustUnitEnableWallAttackPromotionClass;
struct AdjustUnitEnableWallAttackWholeGamePromotionClass;
struct AdjustUnitFlankingBonusModifier;
struct AdjustUnitForceRetreat;
struct AdjustUnitFriendlyTerritoryCombat;
struct AdjustUnitHeal;
struct AdjustUnitHealingModifiers;
struct AdjustUnitHealingReligionModifiers;
struct AdjustUnitHolyCitiesCombatModifier;
struct AdjustUnitIgnoreRangedVsDistrictPenalty;
struct AdjustUnitMilitaryPoliciesCombatModifier;
struct AdjustUnitNeighborCombatModifier;
struct AdjustUnitNoReductionForDamage;
struct AdjustUnitNumAttacks;
struct AdjustUnitPerLuxuryAttackModifier;
struct AdjustUnitPerUnusedMovementCombatBonus;
struct AdjustUnitPlunderYields;
struct AdjustUnitPostCombatHeal;
struct AdjustUnitPostCombatYield;
struct AdjustUnitStrengthReductionForDamageModifier;
struct AdjustUnitSupportBonusModifier;
struct AdjustUnitWMDProtection;
struct AdjustUnitWaterProtection;
struct CombatModifiers;
struct CombatProposals;
struct GrantHealAfterAction;
struct HealingModifiers;
struct HealthReligionModifiers;
struct OpponentIsWounded;
struct PlayerIsAttacking;
struct ProposalObject;
struct StrengthProposal;
struct UnitDamageMinimum;
}

namespace c6::components {
struct DistrictRules;
struct EconomicRules;
struct ImprovementRules;
struct MapComponent;
struct NameManager;
struct PlacementRules;
struct PlayerComponent;
struct PlayerComponents;
struct RuleManager;
struct UnitRules;
struct XP2Context;
struct XP2Game;
struct XP2Map;
struct YieldRules;
}

namespace c6::congress {
struct AddFavor;
struct AdjustGovernmentSlotTypeGrantFavor;
struct AdjustPlayerAllianceFavorMultiplier;
struct AdjustPlayerBidCostModifier;
struct AdjustPlayerBuildingFavor;
struct AdjustPlayerDiplomaticVP;
struct AdjustPlayerEmergencyFavorModifier;
struct AdjustPlayerExtraFavorPerTurn;
struct AdjustPlayerFavorRefundForSuccessfulResolution;
struct AdjustPlayerPolicyFavor;
struct AdjustPlayerSendInfluenceTokenFavorByBonusType;
struct AdjustPlayerSendTradeRouteFavorByBonusType;
struct AdjustPlayerSuzerainFavorByBonusType;
struct AdjustPlayerSuzerainFavorMultiplier;
struct AdjustPlayerTourismFavor;
struct AdjustPlayerTradeRouteByBonusTypeModifier;
struct Discussion;
struct Emergency;
struct Manager;
struct Player;
struct PlayerSendOutGoldToEmergenciesOfType;
struct Policy;
struct Resolution;
struct ResolutionDefinition;
struct ResolutionTarget;
struct TooltippedTrackedValue;
}

namespace c6::culture_operations {
struct DesignatePark;
struct NationalParks;
struct Park;
struct RockBand;
struct TourismBomb;
}

namespace c6::deal_messages {
struct Cache;
struct DiplomacyDeal;
struct MakeDeal;
struct MakeDemand;
}

namespace c6::deals {
struct Agreements;
struct Captive;
struct Cities;
struct Favor;
struct Gold;
struct GreatWork;
struct Instance;
struct Item;
struct Manager;
struct Resources;
}

namespace c6::deploy_operations {
struct Deploy;
}

namespace c6::diplomacy {
struct Action;
struct AddDiploActionOverride;
struct AddDiploCombatModifier;
struct AddDiploMovementModifier;
struct AddDiploVisibility;
struct AddDiploYieldModifier;
struct AdjustBannedDiplomaticActions;
struct AdjustBannedDiplomaticActionsSpecificCivilization;
struct AdjustBlockEntryUnitType;
struct AdjustGrievanceDecay;
struct AdjustGrievanceGeneration;
struct AdjustPlayerAlliancePointsForCommonEnemyModifier;
struct AdjustPlayerAlliancePointsForModifier;
struct AdjustPlayerAlliancePointsForTradeModifier;
struct AdjustPlayerAlliedWarWarmongerDiscount;
struct AdjustPlayerEnforceBorders;
struct AdjustPlayerJointWarExperience;
struct AdjustPlayerJointWarPlunder;
struct AdjustPlayerMaxWarmongerPercent;
struct AdjustPlayerOtherGovernmentIntolerance;
struct AdjustPlayerWarmongerMultiplier;
struct AdjustWarWeariness;
struct AlliancePlayerCultureSharingWithAlly;
struct AlliancePlayerEnvoyPointsPerAllyTributary;
struct AlliancePlayerFaithIncomeFromAllyReligion;
struct AlliancePlayerReligiousPressure;
struct AlliancePlayerResearchAgreement;
struct AlliancePlayerScienceForAllyTechs;
struct AlliancePlayerTourismSharingWithAlly;
struct DeclareFriend;
struct DeclareWar;
struct Defeat;
struct Delegation;
struct Denounce;
struct DiplomacyArchaeology;
struct DiplomacyBaseEffect;
struct DiplomacyBlackboard;
struct DiplomacyBrokenPledge;
struct DiplomacyBrokenPromise;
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
struct DiplomacyRules;
struct DiplomacySettledCities;
struct DiplomacySimpleEffect;
struct DiplomacyThirdPartyEffects;
struct DiplomacyThirdPartyWarmonger;
struct DiplomacyTradeRelations;
struct DiplomaticModifierTracker;
struct DiplomaticRelations;
struct DisableGrievanceDecay;
struct Embassy;
struct GenericResponse;
struct Greeting;
struct GrievanceLogItem;
struct IncursionData;
struct MakeAlliance;
struct MakePeace;
struct Manager;
struct MeetingStatement;
struct OpenBorders;
struct PlayerAdjustFavorFromDelegations;
struct PlayerAdjustFavorFromEmbassies;
struct PlayerDiplomacy;
struct PromiseData;
struct ProposeAction;
struct RenewAlliance;
struct Session;
struct SetDenounced;
struct SetPromise;
struct SetWarState;
struct Statement;
struct StatementResult;
struct Warning;
}

namespace c6::disaster_damage {
struct Manager;
}

namespace c6::dismissal_commands {
struct CityLevyUnitsInTerritory;
struct Delete;
struct Unlevy;
}

namespace c6::elimination {
struct PlayerRules;
}

namespace c6::emergency {
struct EmergencySignal;
struct Manager;
}

namespace c6::eras {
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
struct GameEras;
struct PlayerEras;
}

namespace c6::formation_commands {
struct EnterFormation;
struct ExitFormation;
struct FormArmy;
struct FormCorps;
struct SingleUnit;
}

namespace c6::found_city {
struct AdjustBorderExpansion;
struct AdjustCityReligionOnCapture;
struct AdjustDisableSettling;
struct AdjustPlotYield;
struct CityPlotYields;
struct CityResources;
struct EventManager;
struct ExpelOptions;
struct FoundCity;
struct GrantPlot;
struct NoCultureBorderExpansion;
struct PlayerPlotYields;
struct Plot;
struct PlotYieldBindings;
struct PlotYieldObject;
struct Record;
struct SinglePlotYields;
struct World;
}

namespace c6::gossip {
struct Manager;
struct TurnVisibility;
}

namespace c6::governors {
struct AdjustCanFaithPurchaseDistricts;
struct AdjustChangeResourcePowerProvidedGovernor;
struct AdjustCityAmenitiesFromGovernors;
struct AdjustCityCanPurchaseDistricts;
struct AdjustCityYieldModifier;
struct AdjustCityYieldModifierPerGovernorTitle;
struct AdjustExtraHealGovernor;
struct AdjustFeatureNoImprovementAppealGovernor;
struct AdjustGovernorAlliancePoints;
struct AdjustGovernorGrievenceScore;
struct AdjustGovernorIdentityPressure;
struct AdjustIgnoreIdentityPressure;
struct AdjustPlayerGovernorPoints;
struct AdjustPreventStructuralDamage;
struct CityHasGovernor;
struct CityHasGovernorWithXTitles;
struct CityHasSpecificGovernorPromotion;
struct Definition;
struct GovernorAdjustCityCopyLuxuriesForImport;
struct GovernorAdjustCityCopyStrategicsForImport;
struct GovernorAdjustCityTokensGranted;
struct GovernorAdjustCityTokensGrantedModifier;
struct GovernorAdjustIdentityPerTitle;
struct GovernorCannotAssign;
struct GovernorObject;
struct Governors;
struct Instance;
}

namespace c6::great_people {
struct ActivateGreatPerson;
struct AddExpendedGreatPersonTiles;
struct AdjustCityGreatPersonPointsModifier;
struct AdjustCityHappinessGreatPerson;
struct AdjustDistrictGreatPersonPoints;
struct AdjustGreatPersonGuarantee;
struct AdjustGreatPersonPatronageDiscountPercent;
struct AdjustGreatPersonPointPercent;
struct AdjustGreatPersonPoints;
struct AdjustGreatPersonPointsRefundPercent;
struct AdjustNoGreatPersonPoints;
struct AdjustPlayerFreeGreatPersonPoints;
struct AdjustPlayerYieldModifierPerEarnedGreatPerson;
struct AdjustUnitGreatPeoplePointsPerKill;
struct AdjustUnitGreatPeoplePointsPerKillStrength;
struct AdjustUnitGreatPersonCharges;
struct BecomeCitySuzerain;
struct GrantFreeEnvoysHere;
struct GrantFreeGreatPersonClassInCity;
struct GrantUnitByClassAndApplyAbility;
struct GrantUnitInEachDistrict;
struct GreatPeople;
struct GreatPeoplePoints;
struct UnitTransferCityAsGiftAndApplyModifier;
}

namespace c6::growth_effects {
struct AdjustAddAmenityPerAdjacentLuxury;
struct AdjustBuildingHousing;
struct AdjustCitiesFreshWaterBonus;
struct AdjustCityAmenitiesFromCityStates;
struct AdjustCityAmenitiesFromGreatPeople;
struct AdjustCityAmenitiesFromReligion;
struct AdjustCityEntertainment;
struct AdjustCityEntertainmentFromWonderAdjacentNextToLake;
struct AdjustCityFreePower;
struct AdjustCityGrowth;
struct AdjustCityHappinessYield;
struct AdjustCityHousingFromGreatPeople;
struct AdjustCityHousingFromGreatWorks;
struct AdjustCityHousingPerDistrict;
struct AdjustCityPopulationCreateUnit;
struct AdjustCityRequiredPower;
struct AdjustCitySettlerConsumePop;
struct AdjustDistrictAmenity;
struct AdjustDistrictExtraEntertainment;
struct AdjustDistrictExtraRegionalEntertainment;
struct AdjustDistrictExtraRegionalRange;
struct AdjustDistrictHousing;
struct AdjustExtraStartingPopulationOffHomeContinent;
struct AdjustImprovementAmenity;
struct AdjustImprovementHousing;
struct AdjustModifiedFreePowerInCity;
struct AdjustNaturalWonderAmenity;
struct AdjustNoFreshWaterHousing;
struct AdjustPolicyAmenity;
struct AdjustPolicyHousing;
struct AdjustPopulationAfterConquest;
struct AdjustPopulationFromPlot;
struct AdjustReligionAmenitiesForMinimumFollowers;
struct AdjustTraitAmenity;
struct AdjustWaterHousing;
}

namespace c6::harvest {
struct HarvestResource;
struct RemoveFeature;
}

namespace c6::heroes {
struct Claim;
struct Manager;
struct Player;
struct RosterHero;
}

namespace c6::history {
struct ArtifactExtracted;
struct BuildingConstructedMomentDispatcher;
struct CityBuiltMomentDispatcher;
struct CityPopulationChangedMomentDispatcher;
struct CityPowerGeneratedFromResource;
struct CityTransferredMomentDispatcher;
struct CoastalFloodMitigated;
struct CombatOccurredMomentDispatcher;
struct CongressDispatchers;
struct DisloyalCityKeptMomentDispatcher;
struct Dispatcher;
struct DistrictConstructedMomentDispatcher;
struct EraDispatchers;
struct ImprovementConstructedMomentDispatcher;
struct Manager;
struct Moment;
struct NationalParkCreatedDispatcher;
struct ProjectCompletedMomentDispatcher;
struct RandomEventSeaLevelDispatcher;
struct ReligionDispatchers;
struct ResourceMonopolyGained;
struct RiverFloodMitigated;
struct RouteChangedDispatched;
struct TradingPostChangedDispatcher;
struct UnitDispatchers;
}

namespace c6::identity {
struct AdjustCityAlwaysLoyal;
struct AdjustCityIdentityPerCitizen;
struct AdjustCityIdentityPerTurn;
struct AdjustCityIdentityPressure;
struct AdjustCityIdentityPressureFromAges;
struct AdjustIdentityPerTurnFromNearbyGreatWorks;
struct AdjustIdentityPerTurnFromNearbyWonders;
struct AdjustLoyaltyFromGreatWorksCitizenModifier;
struct AdjustPlayerAlwaysLoyalCoastalHomeContinent;
struct AdjustPlayerCulturalIdentityPressureRadiusFromCapital;
struct AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin;
struct AdjustPlayerLoyaltyMartialLawModifier;
struct AdjustPlayerPostCombatLoyalty;
struct AdjustPlayerPostPillageLoyalty;
struct AdjustPlayerSkipFreeCityStepModifier;
struct CityIdentityPressure;
struct CulturalIdentity;
struct GrantCityLoyalty;
struct Player;
}

namespace c6::influence {
struct AdjustDisableInfluence;
struct AdjustDuplicateFirstInfluenceToken;
struct AdjustDuplicateInfluenceTokenWhenRivalGovernment;
struct AdjustDuplicateInfluenceTokenWhenSameReligion;
struct AdjustDuplicateInfluenceTokenWhenTradeRouteTo;
struct AdjustInfluencePointsPerTurn;
struct AdjustPlayerLevyDiscount;
struct AdjustPlayerOpenBordersFromInfluence;
struct AdjustPlayerSuzerainBonusDisabled;
struct AdjustPlayerTokenOnFirstMeeting;
struct AdjustPlayerTokenOnTradeRouteStarted;
struct AdjustPlayerYieldChangePerTributary;
struct AdjustPlayerYieldChangePerUsedInfluenceToken;
struct AdjustPlayerYieldModifierPerTributary;
struct AlliancePlayersShareSuzerain;
struct Government;
struct PlayerInfluence;
}

namespace c6::initialization {
struct Configuration;
struct ConfigurationUtility;
struct ContextStream;
struct GameSignals;
struct LayeredPlotCoord;
struct MapConfiguration;
struct NameManager;
struct Player;
struct PlayerSignals;
struct Slot;
struct StartEra;
struct StartPositions;
struct StartRegion;
struct StartRegions;
struct StartingUnit;
struct UnitContainer;
struct UnitLayer;
struct UnitValidation;
}

namespace c6::map {
struct Area;
struct AreaBuilder;
struct Areas;
struct CityManager;
struct CityPlots;
struct FeatureLayout;
struct FeaturePlots;
struct Instance;
struct InstanceValues;
struct Landmass;
struct Landmasses;
struct TerritoryBuilder;
}

namespace c6::map_turn {
struct FeatureManager;
struct RiverDataModel;
struct RiverManager;
}

namespace c6::messages {
struct BaseMessage;
struct Context;
struct DiplomacyAction;
struct DiplomacySession;
struct DiplomacyStatement;
struct GamePaused;
struct GameUpdate;
struct MessageEntry;
struct PlayerConnectionChange;
struct PlayerRetire;
struct PlayerSnapshotStatus;
struct PlayerSwap;
}

namespace c6::modifiers {
struct AddSequesteredCarbon;
struct AdjustPlayerUnitDistrictPercent;
struct AdjustUnitDamage;
struct AdjustUnitIgnoreResourceMaintenance;
struct AllianceEffect;
struct ArgumentDefinition;
struct ArgumentFunction;
struct ArgumentProcessor;
struct AttachModifierEffect;
struct AttachModifierIfPromotionClassMatches;
struct AttachModifierResult;
struct AttachModifierToMinorCivBonusType;
struct AttachModifierToPlayerType;
struct BaseEffect;
struct BeliefEffect;
struct CityEffect;
struct DatabaseUtility;
struct DatabaseWriter;
struct DistrictEffect;
struct DoNothing;
struct DynamicModifier;
struct DynamicModifierComparator;
struct DynamicModifierFactory;
struct ExploreEntireMap;
struct GameEffect;
struct GovernorEffect;
struct GrantTourismPerExcessLuxuries;
struct GrantYieldPerExcessLuxuries;
struct GrantYieldPerFeatureTypeInCity;
struct Instance;
struct MapRemoveCliffsInDirection;
struct MetaDataProvider;
struct ModifierLibrary;
struct ModifierObject;
struct ModifierSystem;
struct ObjectPool;
struct Owner;
struct PlayerAdjustYieldFromDelegations;
struct PlayerAdjustYieldFromEmbassies;
struct PlayerEffect;
struct PurchaseProductionInCity;
struct RequirementLibrary;
struct RequirementSystem;
struct RestoreUnitMovement;
struct SimpleCollection;
struct SimpleModifierDefinition;
struct TextProvider;
struct TradeRouteEffect;
struct TriggerGameMechanic;
struct UnitEffect;
}

namespace c6::modifiers::collections {
struct AllCities;
struct AllDistricts;
struct AllPlayers;
struct AllUnits;
struct AllianceCities;
struct AllianceCombats;
struct AllianceDistricts;
struct AlliancePlayers;
struct AllianceTradeRoutes;
struct AllianceTrainedUnits;
struct AllianceUnits;
struct CityDistricts;
struct CityTrainedUnits;
struct EmergencyCapitalCities;
struct EmergencyCities;
struct EmergencyCombats;
struct EmergencyDistricts;
struct EmergencyPlayers;
struct EmergencyTradeRoutes;
struct EmergencyUnits;
struct MajorOpposingPlayers;
struct MajorPlayers;
struct MajorTeams;
struct OwnerCity;
struct PlayerAlliances;
struct PlayerBuiltCities;
struct PlayerCapitalCity;
struct PlayerCities;
struct PlayerCityStateUnits;
struct PlayerCombat;
struct PlayerDistricts;
struct PlayerGovernors;
struct PlayerTrainedUnits;
struct PlayerUnits;
struct TeamPlayers;
struct UnitCombat;
struct UnitNearestOwnerCity;
}

namespace c6::modifiers::events {
struct AllianceObject;
struct ArtifactExtractionObject;
struct BeliefObject;
struct CityObject;
struct CombatResultsObject;
struct CongressObject;
struct DistrictObject;
struct EmergencyObject;
struct GameObject;
struct IAllianceInterface;
struct IBeliefInterface;
struct ICityInterface;
struct ICombatResultsInterface;
struct IDistrictInterface;
struct IEmergencyInterface;
struct IGameInterface;
struct IGovernorInterface;
struct IPlayerInterface;
struct IPlotInterface;
struct IPlotYieldsInterface;
struct IProposedCombatInterface;
struct IRandomInterface;
struct IReligionInterface;
struct ITeamInterface;
struct ITradeRouteInterface;
struct IUnitDeathInterface;
struct IUnitInterface;
struct ImprovementObject;
struct ImprovementReference;
struct PlayerObject;
struct PotentialTradeRouteObject;
struct TeamObject;
struct TradeRouteObject;
struct UnitDeathObject;
struct UnitObject;
}

namespace c6::monopolies {
struct Business;
struct CityGrantRandomResourceProduct;
struct Manager;
struct PlayerCorporation;
struct ResourceMonopolySummary;
}

namespace c6::movement {
struct PackedCoord;
struct AddMountainPortal;
struct AdjustEmbarkedUnitMovement;
struct AdjustUnitAttackAndMove;
struct AdjustUnitClearTerrainStartMovement;
struct AdjustUnitEnemyTerritoryStartMovement;
struct AdjustUnitEnterForeignLands;
struct AdjustUnitEscortMobility;
struct AdjustUnitExertZoc;
struct AdjustUnitFriendlyTerritoryStartMovement;
struct AdjustUnitHiddenVisibility;
struct AdjustUnitIgnoreCliffWalls;
struct AdjustUnitIgnoreRivers;
struct AdjustUnitIgnoreShores;
struct AdjustUnitIgnoreTerrainCost;
struct AdjustUnitIgnoreZoc;
struct AdjustUnitMoveAndAttack;
struct AdjustUnitMovement;
struct AdjustUnitSeaMovement;
struct AdjustUnitSeeHidden;
struct AdjustUnitSeeThroughFeatures;
struct AdjustUnitSeeThroughTerrain;
struct AdjustUnitSight;
struct AdjustUnitTradeRoutePlunderImmunity;
struct AdjustUnitValidTerrain;
struct Formation;
struct Formations;
struct GrantUnitFeatureYield;
struct GrantUnitNaturalWonderYield;
struct GrantUnitTerrainYield;
struct Movement;
struct MovementModifiers;
struct MovementPathFinder;
struct PathNode;
struct Placement;
struct PlotsOnly;
struct Step;
struct TwoLayer;
}

namespace c6::movement_operations {
struct AutomateExplore;
struct Disembark;
struct Embark;
struct MoveToUnit;
struct RouteTo;
struct SwapUnits;
struct WaitFor;
}

namespace c6::notification_pools {
struct ForeignCityBecameFreeCity;
}

namespace c6::player_effects {
struct AddPlayerProjectAvailability;
struct AdjustAdditionalPillaging;
struct AdjustCO2GenerationReduction;
struct AdjustDistrictAddNavalUnit;
struct AdjustDistrictAirSlots;
struct AdjustFeaturePrereq;
struct AdjustFlatBonus;
struct AdjustImprovementGoodyHut;
struct AdjustPlayerAddChopYield;
struct AdjustPlayerBanChop;
struct AdjustPlayerCapital;
struct AdjustPlayerCityTiles;
struct AdjustPlayerEmbarkUnitPass;
struct AdjustPlayerGreatPersonFavorModifier;
struct AdjustPlayerHealingFromDispersal;
struct AdjustPlayerRandomEventsAvoided;
struct AdjustPlayerTerrainWorkImpassableModifier;
struct AdjustPlayerValidImprovement;
struct AdjustRandomEventModifiedDamageOpposingPlayer;
struct AdjustRandomEventNoUnitDamage;
struct AdjustSettledForeignContinentUnitClass;
struct AdjustUnitIgnoreStrategicResourceLevied;
struct AdjustUnitPillageDistrictModifier;
struct AdjustUnitPillageImprovementModifier;
struct BonusComponent;
struct CityRecommissionReactor;
struct FoundForeignContinentCityTradeRouteCapacity;
struct GoldenAgeTradeRouteCapacity;
struct GrantAirSlots;
struct GrantCombatAdjacency;
struct GrantInfluenceTokenLevyMilitary;
struct PlayerAdjustFeatureRequiredForSpecialtyDistricts;
struct PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity;
}

namespace c6::player_operations {
struct Archaeology;
struct BaseHandler;
struct BribeClan;
struct Cache;
struct HireClan;
struct InciteClan;
struct Message;
struct RansomClan;
struct Registry;
struct Request;
struct StartObserverMode;
}

namespace c6::plot_effects {
struct AdjustCityAllowedImprovement;
struct AdjustCityYieldPerFlood;
struct AdjustCityYieldPerTerrainClassCitiesImprovement;
struct AdjustImprovementProperty;
struct AdjustImprovementValidTerrain;
struct AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource;
struct AdjustTerrainYieldFromAdjacentImprovements;
struct DistrictAdjacency;
struct FeatureAdjacency;
struct GrantImprovementAdjacentYields;
struct ImprovementAdjacency;
struct RiverAdjacency;
struct TerrainAdjacency;
}

namespace c6::plot_views {
struct Instance;
}

namespace c6::plot_yield {
struct CachedPlot;
struct Definitions;
struct Feature;
struct ImprovementInstance;
struct PlotYieldData;
struct Resource;
struct ResourceFeature;
struct River;
struct Rules;
struct Terrain;
}

namespace c6::policies {
struct AdjustGovernmentSlotType;
struct AdjustGovernmentSlots;
struct ReplaceGovernmentSlotType;
struct UnlockSpeed;
}

namespace c6::production_commands {
struct BuildingProduction;
struct DistrictProduction;
struct HarvestWonder;
struct ProjectProduction;
struct WonderProduction;
struct XP2DistrictProduction;
}

namespace c6::production_modifiers {
struct AdjustAdjacentCityRiverBuildingProduction;
struct AdjustAdjacentCityRiverDistrictProduction;
struct AdjustAllBuildingProductionModifier;
struct AdjustAllDistrictProductionModifier;
struct AdjustAllDistrictsProduction;
struct AdjustAllProjectsProduction;
struct AdjustAllUnitProductionModifier;
struct AdjustBuildingProduction;
struct AdjustCityAllMilitaryUnitsProduction;
struct AdjustCityCorpsArmyProduction;
struct AdjustCityExtraDistricts;
struct AdjustCityProductionBuilding;
struct AdjustCityProductionDistrict;
struct AdjustCityProductionUnit;
struct AdjustCityStrategicResourceRequirementModifier;
struct AdjustDistrictAdjacentNaturalWonderProduction;
struct AdjustDistrictBuildingProduction;
struct AdjustDistrictPrereq;
struct AdjustDistrictProduction;
struct AdjustExtraUnitCopy;
struct AdjustExtraUnitCopyTag;
struct AdjustPlayerBanCityProduction;
struct AdjustPlayerBuffUnitProductionYield;
struct AdjustPlayerUnitProjectPercent;
struct AdjustPlayerUnitWonderPercent;
struct AdjustProjectProduction;
struct AdjustRiverDistrictProduction;
struct AdjustRiverWonderProduction;
struct AdjustSpaceRaceProjectsProduction;
struct AdjustUnitDomainProduction;
struct AdjustUnitProduction;
struct AdjustUnitTagEraProduction;
struct AdjustValidFeaturesDistricts;
struct AdjustWonderAdjacentNaturalWonderProduction;
struct AdjustWonderEraProduction;
struct AdjustWonderProduction;
struct GrantCityYieldBuildingCreated;
struct GrantCityYieldUnitCreated;
struct GrantFreeBuilding;
struct GrantFreeBuildingIgnore;
struct GrantFreeCheapestBuilding;
struct GrantProductionInCity;
struct PlayerAdjustEnvoysNonSpecialty;
struct PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed;
struct PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept;
struct PlayerAdjustSpecificDistrictGrantEnvoys;
struct PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass;
struct PlayerDistrictCreateUnit;
struct PlayerDistrictCreateYield;
struct PlayerUnitBuildDisabled;
}

namespace c6::purchase_effects {
struct AdjustAllBuildingsPurchaseCost;
struct AdjustAllDistrictsPurchaseCost;
struct AdjustAllUnitsPurchaseCost;
struct AdjustBuildingPurchaseCost;
struct AdjustCityGoldFromCitizens;
struct AdjustPlotPurchaseCost;
struct AdjustPlotPurchaseCostTerrain;
struct AdjustUnitPurchaseCost;
struct EnableBuildingFaithPurchase;
struct EnableSpecificBuildingFaithPurchase;
struct EnableUnitFaithPurchase;
}

namespace c6::quests {
struct AdjustPlayerAlwaysAllowCommemorationQuestCount;
struct CommemorationAvailable;
struct Manager;
struct PlayerQuests;
}

namespace c6::random_events {
struct DamageByPlayer;
struct HistoricalEvent;
}

namespace c6::ranged_operations {
struct AdjustUnitBypassCombatUnit;
struct AdjustUnitFightWhileEmbarked;
struct AirAttack;
struct Member;
struct RangeAttack;
struct Results;
struct World;
}

namespace c6::regions {
struct Analysis;
struct Builder;
struct Chokepoint;
struct Container;
struct Instance;
struct MergeRegion;
struct RegionCell;
struct RegionSplitter;
}

namespace c6::relics {
struct GreatWork;
struct GreatWorkBuilding;
}

namespace c6::religion {
struct CityReligion;
struct GameReligion;
struct PlayerReligion;
struct ReligionData;
struct ReligiousAI;
}

namespace c6::religion_effects {
struct AddPlayerBeliefYield;
struct AddReligiousBeliefYield;
struct AddReligiousBuilding;
struct AddReligiousBuildingMultiplier;
struct AddReligiousUnit;
struct AdjustBuildingSpreadCharges;
struct AdjustCityReligionExtraPromotions;
struct AdjustCityReligionIgnorePressure;
struct AdjustCityReligionPressure;
struct AdjustFaithPeacefulReligionFounders;
struct AdjustGainsAllFollowerBeliefs;
struct AdjustGainsFounderBeliefMajorityReligion;
struct AdjustPlayerFaithFromDispersal;
struct AdjustPlayerTradeRouteReligiousPressure;
struct AdjustReligionAwardsEnvoy;
struct AdjustReligionAwardsEnvoyReligiousPressure;
struct AdjustReligionBuildingDiscount;
struct AdjustReligionEnableAutoSpread;
struct AdjustReligiousSpreadDistance;
struct AdjustReligiousSpreadStrength;
struct AdjustUnitEnableWallAttackWholeGameSameReligion;
struct AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass;
struct AdjustUnitEvictPercent;
struct AdjustUnitFaithOnDistrictPlunder;
struct AdjustUnitFaithOnImprovementPlunder;
struct AdjustUnitForeignSpread;
struct AdjustUnitInitiationYield;
struct AdjustUnitInitiationYieldPopulation;
struct AdjustUnitLandVictorySpread;
struct AdjustUnitNoForeignSpread;
struct AdjustUnitSpreadCharges;
struct AdoptAllyFoundedReligions;
struct GrantPlayerFaithFromHarvest;
struct GrantPlayerFaithFromRemoveFeature;
struct GrantPlayerReligiousPressureGreatPersonActivated;
struct GrantReligiousPressureVersusEmergencyMembers;
struct NaturalWonderRelic;
struct TreatCapitalAsHolyCity;
struct TreatHolySiteAsHolyCity;
}

namespace c6::religious_actions {
struct AdjustAnyoneCondemnsFavor;
struct AdjustCityReligionIgnoreCombat;
struct AdjustCityReligiousCombatBonus;
struct AdjustCondemnProhibited;
struct AdjustReligiousCombatLoss;
struct AdjustUnitDirectLoyaltyDamage;
struct AdjustUnitsReligiousStrengthByReligionType;
struct CondemnHeretic;
struct ReligiousHeal;
struct SpreadDissent;
struct XP2CondemnHeretic;
}

namespace c6::religious_units {
struct FoundReligion;
struct RemoveHeresy;
struct SpreadReligion;
struct UnitReligion;
}

namespace c6::religious_units::xp2 {
struct SpreadReligion;
}

namespace c6::relocation_commands {
struct AdjustUnitJumpAbility;
struct AdjustUnitParadropAbility;
struct Airlift;
struct Jump;
struct Paradrop;
}

namespace c6::reporting {
struct UnitMoved;
struct Value;
}

namespace c6::requirements {
struct AdjacentPlotRequirement;
struct AllianceAtWarWithCombatTarget;
struct AllianceNotCombatTargetReligion;
struct Ally;
struct AlwaysMetRequirement;
struct AttackerPlotImprovementDefenseStrength;
struct AttackerPlotImprovementTypeMatches;
struct AttackerPlotRequirement;
struct CityConverted;
struct CityFollowsPantheon;
struct CityFollowsReligion;
struct CityHasAnyWonder;
struct CityHasBuilding;
struct CityHasBuildingTier;
struct CityHasCounterspy;
struct CityHasDistrict;
struct CityHasFeature;
struct CityHasFullLoyalty;
struct CityHasGarrisonUnit;
struct CityHasHighAdjacencyDistrict;
struct CityHasNationalPark;
struct CityHasResourceTypeImproved;
struct CityHasXFeatureType;
struct CityHasXPopulation;
struct CityHasXSpecialtyDistricts;
struct CityHasXTerrainType;
struct CityIsOwnerCapitalContinent;
struct CityIsPowered;
struct CityIsProducingProject;
struct CityLiberated;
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
struct CollectionRequirement;
struct CombatAttackerIsEmergencyMember;
struct CombatAttackerIsEmergencyMemberWithScore;
struct CombatAttackerIsPlayer;
struct CombatDefenderIsEmergencyMember;
struct CombatDefenderIsEmergencyMemberWithScore;
struct CombatDefenderIsPlayer;
struct CombatResultsUnitDied;
struct CombatTypeMatches;
struct CombatVersusTypeMatches;
struct ConstRequirement;
struct CultureBombed;
struct DeclaredFriend;
struct DefensivePact;
struct Definition;
struct Delegation;
struct DemandReceived;
struct Denounced;
struct DenouncedFriend;
struct DistrictRules;
struct DistrictTypeMatches;
struct EraIs;
struct EspionageIntrusionDetected;
struct FoundedNoReligion;
struct FriendlyCityOccupied;
struct GameClimateLevelAtLeast;
struct GameEraAtLeast;
struct GameEraAtLeastExpansion;
struct GameEraAtMostExpansion;
struct GameEraIs;
struct GameHasCivilizationOrLeaderTrait;
struct GameTurnAtLeast;
struct GreatPersonTypeMatches;
struct HadFriendlyMeeting;
struct MapHasFeature;
struct NearCultureBorder;
struct NeverMetRequirement;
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
struct OpponentUnitDomainMatches;
struct OpponentUnitPromotionClassMatches;
struct OpponentUnitTagMatches;
struct OpponentUnitTypeMatches;
struct OpponentWasKilled;
struct PlayerAllianceLevelWithPlayer;
struct PlayerAlwaysAllowedCommemorationQuest;
struct PlayerAtWarAndHaveMet;
struct PlayerAtWarWithEmergencyPlayer;
struct PlayerAtWarWithNeighbor;
struct PlayerAttackedContinent;
struct PlayerBuiltWonder;
struct PlayerCanEverEarnGreatPersonClass;
struct PlayerCityStateProtector;
struct PlayerCivilized;
struct PlayerCoastalCities;
struct PlayerCompetingMinors;
struct PlayerConqueredXCityStates;
struct PlayerConqueringAllyingMinors;
struct PlayerDealEnacted;
struct PlayerDeclaredWar;
struct PlayerDiploVPLead;
struct PlayerDistrictThreshold;
struct PlayerDominationVictory;
struct PlayerEnvironment;
struct PlayerEraAtLeast;
struct PlayerExploitation;
struct PlayerExplorationLead;
struct PlayerFavorLead;
struct PlayerFinishedResearch;
struct PlayerFoundedNoReligion;
struct PlayerFoundedOurReligion;
struct PlayerFoundedReligionWithBelief;
struct PlayerGotFirstPlaceInEmergency;
struct PlayerGotGreatPerson;
struct PlayerGotHighTierScoreInEmergency;
struct PlayerGotLowTierScoreInEmergency;
struct PlayerHandicapAtOrAbove;
struct PlayerHappinessLead;
struct PlayerHasActiveAllianceOfAtLeastLevel;
struct PlayerHasAtLeastNumBuildings;
struct PlayerHasAtLeastNumCities;
struct PlayerHasAtLeastNumMilitaryUnits;
struct PlayerHasBuilding;
struct PlayerHasCityOnEmergencyPlotContinent;
struct PlayerHasCivic;
struct PlayerHasCivilizationOrLeaderTrait;
struct PlayerHasCompStompVictory;
struct PlayerHasCompletedProject;
struct PlayerHasDarkAge;
struct PlayerHasDesiredLuxury;
struct PlayerHasDistrict;
struct PlayerHasEnvoyWithEmergencyPlayer;
struct PlayerHasFeature;
struct PlayerHasGivenInfluenceTokens;
struct PlayerHasGoldenAge;
struct PlayerHasGoldenHordeVictory;
struct PlayerHasGreatPerson;
struct PlayerHasHighestRankInAnyVictory;
struct PlayerHasHighestScore;
struct PlayerHasImprovement;
struct PlayerHasManyAlliances;
struct PlayerHasMet;
struct PlayerHasMostPromotionClass;
struct PlayerHasMostReligionFollowers;
struct PlayerHasPantheon;
struct PlayerHasResourceImproved;
struct PlayerHasResourceOwned;
struct PlayerHasResourceVisibility;
struct PlayerHasSameGovernment;
struct PlayerHasScienceVP;
struct PlayerHasTechnology;
struct PlayerInJointEmergency;
struct PlayerIncomeLead;
struct PlayerIsAtPeace;
struct PlayerIsAtPeaceWithAllMajors;
struct PlayerIsAtWar;
struct PlayerIsCloseToVictory;
struct PlayerIsEmergencyMemberWithScore;
struct PlayerIsEmergencyTarget;
struct PlayerIsHuman;
struct PlayerIsMinor;
struct PlayerIsNeighbor;
struct PlayerIsNotWarmonger;
struct PlayerIsReligionFounder;
struct PlayerIsSameReligion;
struct PlayerIsSameSex;
struct PlayerIsSharingInfo;
struct PlayerIsSuzerain;
struct PlayerIsSuzerainBonusEnabled;
struct PlayerIsSuzerainOfX;
struct PlayerIsSuzerainXType;
struct PlayerIsTeamMember;
struct PlayerMajorityReligionIsOwner;
struct PlayerMeetsScoreThreshold;
struct PlayerMetXTurnsAgo;
struct PlayerMilitaryStrengthLead;
struct PlayerMountainCities;
struct PlayerNotCompetingMinors;
struct PlayerNotInvolvedMinors;
struct PlayerOnNonHomeContinent;
struct PlayerOwnsObject;
struct PlayerPeacefulOnContinent;
struct PlayerPillageLead;
struct PlayerPopulationLead;
struct PlayerReligionNotReceived;
struct PlayerReligionReceived;
struct PlayerSharesHomeContinent;
struct PlayerStandingArmyLead;
struct PlayerTourismLead;
struct PlayerTurnStarted;
struct PlayerTypeMatches;
struct PlayerWallThreshold;
struct PlayerWithShieldOrOnIt;
struct PlayerYieldLead;
struct PlotAdjacentBuildingTypeMatches;
struct PlotAdjacentDistrictTypeMatches;
struct PlotAdjacentFeatureTypeMatches;
struct PlotAdjacentFriendlyTerritory;
struct PlotAdjacentFriendlyUnitTagMatches;
struct PlotAdjacentFriendlyUnitTypeMatches;
struct PlotAdjacentImprovementTypeMatches;
struct PlotAdjacentResourceClassTypeMatches;
struct PlotAdjacentTerrainTypeMatches;
struct PlotAdjacentToCoast;
struct PlotAdjacentToLake;
struct PlotAdjacentToMountain;
struct PlotAdjacentToNaturalWonder;
struct PlotAdjacentToOwner;
struct PlotAdjacentToOwnerAtWar;
struct PlotAdjacentToRiver;
struct PlotAdjacentToWonder;
struct PlotAdjacentUnitTypeMatches;
struct PlotAnyAdjacentResource;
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
struct PlotImprovedResourceClassTypeMatches;
struct PlotImprovementTagMatches;
struct PlotImprovementTypeMatches;
struct PlotIsCoast;
struct PlotIsCoastalLand;
struct PlotIsFreshWater;
struct PlotIsHills;
struct PlotIsImpassable;
struct PlotIsLake;
struct PlotIsMountain;
struct PlotIsOwnerCapitalContinent;
struct PlotNearCapital;
struct PlotNearbyFriendlyUnitTagMatches;
struct PlotPropertyMatches;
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
struct PlotWonderEra;
struct RequirementSetIsMet;
struct ResidentEmbassy;
struct SetDefinition;
struct SimpleRequirement;
struct SimpleRequirementSet;
struct SpecificLeaderEliminated;
struct TeamConqueredXCityStates;
struct TeamHasAncientRivalsVictory;
struct TeamHasMostPromotionClass;
struct TeamHasMostReligionFollowers;
struct TeamHasMostTerritory;
struct TestAll;
struct TestAny;
struct TouristsExceedStaycationers;
struct UnitAdjacentToOwnerTerritory;
struct UnitDeathXTurnsAgo;
struct UnitDomainMatches;
struct UnitEmbarked;
struct UnitEraTypeMatches;
struct UnitHasAbility;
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
struct UnitPlotHasNationalPark;
struct UnitPromotionClassMatches;
struct UnitTagMatches;
struct UnitTypeMatches;
}

namespace c6::research {
struct Boost;
struct BoostManager;
struct GameTechs;
struct PlayerTechs;
struct TechNode;
struct Technology;
}

namespace c6::research_effects {
struct AdjustCivicBoost;
struct AdjustFreeCivicBoostWonderEra;
struct AdjustFreeTechBoostWonderEra;
struct AdjustTechnologyBoost;
struct GrantAllTechnologyBoostByEra;
struct GrantBoostWithGreatPerson;
struct GrantPlayerRandomCivic;
struct GrantPlayerRandomTechnology;
struct GrantPlayerSpecificTechBoostGreatPerson;
struct GrantPlayerSpecificTechnology;
struct GrantRandomCivicBoostByEra;
struct GrantRandomCivicBoostsOnNewEra;
struct GrantRandomTechnologyBoostByEra;
struct GrantRandomTechnologyBoostsOnNewEra;
}

namespace c6::resource_effects {
struct AdjustCityExtraAccumulate;
struct AdjustCityExtraAccumulateForStrategicDiversity;
struct AdjustCityExtraAccumulateSpecificResource;
struct AdjustCityExtraAmenityForLuxuryDiversity;
struct AdjustCityResourceHarvestBonus;
struct AdjustExtraAccumaltionTerrainModifier;
struct AdjustPlayerBanResource;
struct AdjustPlayerFreeResourceImport;
struct AdjustPlayerFreeResourceImportExtraction;
struct AdjustPlayerFullAccessOneStrategic;
struct AdjustPlayerNoCapResource;
struct AdjustPlayerOwnedBonusResourceAmenities;
struct AdjustPlayerOwnedLuxuryAmenities;
struct AdjustPlayerPreventHarvestResource;
struct AdjustPlayerResourceAccumulationModifier;
struct AdjustPlayerResourceStockpileCap;
struct GrantFreeResourceExtracted;
struct GrantFreeResourceFromUnitPlot;
struct GrantFreeResourceInCity;
struct GrantFreeResourceVisibility;
struct GrantPlayerFreeResourceExtracted;
}

namespace c6::resource_reveal {
struct Builder;
}

namespace c6::rest_repair {
struct Alert;
struct Fortify;
struct Heal;
struct RestRepair;
struct Sleep;
}

namespace c6::rock_band_effects {
struct AdjustPlayerRockBandUnitAlbumSales;
struct AdjustRockBandLevelDistrict;
struct AdjustRockBandLevelImprovement;
struct AdjustRockBandLevelNationalPark;
struct AdjustRockBandLevelNaturalWonder;
struct AdjustRockBandTourismBombValueTargetPeace;
struct AdjustTourismBombConvertCity;
struct AdjustTourismBombDistrict;
struct AdjustTourismBombNationalPark;
struct AdjustTourismBombNaturalWonder;
struct AdjustTourismBombRange;
struct AdjustTourismBombValueImprovement;
struct AdjustUnitPostTourismBombLoyalty;
struct AdjustYieldPerTourismBomb;
}

namespace c6::score {
struct Scoring;
}

namespace c6::secret_societies {
struct Manager;
struct SecretSociety;
}

namespace c6::skip_turn {
struct BaseHandler;
struct Manager;
struct MoveTo;
struct Node;
struct PathCache;
struct PathNode;
struct SkipTurn;
struct UnitOperation;
}

namespace c6::spy_operations {
struct AdjustBoostAllSpies;
struct AdjustCitySpyBonus;
struct AdjustDistrictWithinOneHexEspionageDefenseBonus;
struct AdjustEscapeBoost;
struct AdjustPlayerCounterSpyYieldAwardPerLevel;
struct AdjustPlayerSpyBonus;
struct AdjustPlayerStealTechBoosts;
struct AdjustPlayerTargetCitySpyYieldPercent;
struct AdjustSpyCounterspyAdjacentLevelBoost;
struct AdjustSpyCounterspyEntireCity;
struct AdjustSpyEstablishTime;
struct AdjustSpyOffensiveOperationTime;
struct AdjustSpyOperationChance;
struct AdjustSpyOperationTime;
struct GrantSpy;
struct KillEmergencyTargetSpyInCity;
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
struct UnitEspionage;
struct World;
}

namespace c6::spy_operations::xp1 {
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
}

namespace c6::spy_operations::xp2 {
struct SpyBreachDam;
}

namespace c6::stats {
struct AdjustPlayerScienceVPPerTurn;
struct GameStats;
struct Stats;
}

namespace c6::teleport_operations {
struct ReBase;
struct TeleportTo;
struct TeleportToCity;
struct UnitTeleport;
}

namespace c6::teleport_operations::xp1 {
struct TeleportToCity;
}

namespace c6::terrain {
struct Builder;
struct Continent;
struct Manager;
struct Territories;
}

namespace c6::tourism {
struct AdjustAllGreatWorksTourismModifier;
struct AdjustAllGreatWorksYieldsModifier;
struct AdjustAutoThemedBuildingsWithXSlots;
struct AdjustCityGreatWorkYield;
struct AdjustCityGreenEnergyTourism;
struct AdjustCityImprovementTourism;
struct AdjustCityNationalParkTourism;
struct AdjustCityTourism;
struct AdjustCityTourismLateEras;
struct AdjustCityTourismPerFeature;
struct AdjustDistrictTourismAdjacencyYieldModifier;
struct AdjustDistrictTourismChange;
struct AdjustExtraGreatWorkSlots;
struct AdjustGreatWorkObjectNoTourism;
struct AdjustGreatWorkObjectTourismModifier;
struct AdjustPlayerAlwaysFullReligiousTourism;
struct AdjustPlayerAutoThemedBuilding;
struct AdjustPlayerOverallTourismReduction;
struct AdjustPlayerReligiousTourismReduction;
struct AdjustPlayerTourism;
struct AdjustPlayerTourismFromNationalParks;
struct AdjustPlayerTradeRouteTourismModifier;
struct GrantYieldPerGreatWorkInCity;
}

namespace c6::trade {
struct AllianceCityHasRouteBetweenAllies;
struct CityRouteInfo;
struct CityTrade;
struct Edge;
struct Features;
struct Graph;
struct Manager;
struct Movement;
struct MovementPathFinder;
struct PathfinderCachingJob;
struct Player;
struct Route;
struct TradeRouteBetweenAllianceMembers;
struct TradeRouteBetweenEmergencyMemberAndTarget;
struct TradeRouteBetweenEmergencyMembers;
struct TradeRouteDestinationIsCityState;
struct Unit;
struct Vertex;
}

namespace c6::trade_effects {
struct AdjustCityStateTradeRouteDistrictYield;
struct AdjustCityStateTradeRouteFlatYield;
struct AdjustCityTradeRouteYieldForDomestic;
struct AdjustCityTradeRouteYieldForInternational;
struct AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational;
struct AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic;
struct AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational;
struct AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic;
struct AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational;
struct AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational;
struct AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational;
struct AdjustCityYieldFromForeignTradeRoutesPassingThrough;
struct AdjustCityYieldPerMajorTradePartner;
struct AdjustForbidLandRoute;
struct AdjustFreeCivicBoostFirstTradingPostEachCiv;
struct AdjustFreeTechBoostFirstTradingPostEachCiv;
struct AdjustPlayerInternationalTradeRouteYieldModifier;
struct AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity;
struct AdjustPlayerProgressDiffTradeBonus;
struct AdjustPlayerTradeRouteDestinationYieldForAllyRoute;
struct AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute;
struct AdjustPlayerTradeRouteOriginYieldForAllyRoute;
struct AdjustPlayerTradeRouteOriginYieldForSuzerainRoute;
struct AdjustPlayerTradeRouteYieldModifier;
struct AdjustPlayerTradeRouteYieldPerFollower;
struct AdjustPlayerTradeRouteYieldPerImprovementInTargetCity;
struct AdjustPlayerTradeRouteYieldPerPathTile;
struct AdjustPlayerTradeRouteYieldPerPostInForeignCity;
struct AdjustPlayerTradeRouteYieldPerPostInOwnCity;
struct AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic;
struct AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational;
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
struct GrantCityRoadToCapital;
struct GrantCityTradingPost;
struct GrantRouteInRadius;
struct TradeRouteDisable;
}

namespace c6::trade_operations {
struct MakeTradeRoute;
struct PlunderTradeRoute;
struct XP2MakeTradeRoute;
struct XP2PlunderTradeRoute;
}

namespace c6::unit_commands {
struct AdjustUnitPromoteNoFinishMoves;
struct BaseHandler;
struct Cache;
struct Cancel;
struct Command;
struct DisperseClan;
struct Manager;
struct PriorityTarget;
struct Promote;
struct RaidClan;
struct Request;
struct UnitCommand;
struct UnitCommands;
struct Upgrade;
struct Wake;
struct XP2Upgrade;
}

namespace c6::unit_lifetime {
struct Manager;
struct MovementNode;
}

namespace c6::unit_operations {
struct Definition;
struct SingleLocation;
struct UnitOperations;
}

namespace c6::unit_pillage {
struct Pillage;
struct PillageRoute;
struct Repair;
struct RepairRoute;
}

namespace c6::unit_progression {
struct AdjustCorpsArmyModifiedStrength;
struct AdjustCorpsArmyPrereq;
struct AdjustUnitAttackExperienceModifier;
struct AdjustUnitBuildCharges;
struct AdjustUnitExperienceLevel;
struct AdjustUnitExperienceModifier;
struct AdjustUnitMilitaryFormation;
struct AdjustUnitNWDeferredCharges;
struct AdjustUnitOwner;
struct AdjustUnitRelicUponDeath;
struct ChangeUnitOperationAvailable;
struct GrantAbility;
struct GrantPromotion;
struct GrantUnitWithExperience;
}

namespace c6::unit_sight {
struct Manager;
struct PlotEntry;
struct SightModifiers;
}

namespace c6::unit_state {
struct AttackRangeModifiers;
}

namespace c6::unit_upgrade {
struct AdjustPlayerUnitUpgradeResourceCostDiscount;
struct Manager;
struct Operation;
}

namespace c6::victory {
struct GameTurnMaxReached;
struct GameVictoryEnabled;
struct PlayerDefaultDefeat;
struct TeamDiplomaticVictory;
struct TeamDominationVictory;
struct TeamHasHighestScore;
struct TieBreaker;
struct VictoryManager;
}

namespace c6::village {
struct AdjustCityPopulation;
struct AdjustMostAdvancedStrategicResourceCount;
struct AdjustPlayerRandomCivicBoostGoodyHut;
struct AdjustPlayerRandomTechnologyBoostGoodyHut;
struct AdjustUnitGrantExperience;
struct AdjustUnitUpgradeGoodyHut;
struct GoodyHut;
struct GrantFreeUnitByClass;
struct GrantFreeUnitInCity;
struct GrantInfluenceToken;
struct GrantRelic;
struct GrantYield;
struct GrantYieldBasedOnCurrentYieldRate;
}

namespace c6::visibility {
struct AdjustPlayerAllAlliancesProvideSharedVis;
struct AllianceGrantSharedVis;
struct Instance;
struct Manager;
}

namespace c6::weather {
struct Drought;
struct Manager;
struct OneOff;
struct Storm;
}

namespace c6::world {
struct Fallout;
struct FalloutPlot;
struct NaturalWonderVolcano;
struct Volcano;
}

namespace c6::yield_effects {
struct AdjustBuildingYieldChange;
struct AdjustBuildingYieldModifier;
struct AdjustBuildingYieldModifiersForDistrict;
struct AdjustCityAllYieldsChange;
struct AdjustCityAllowedIncomingRegionalStacking;
struct AdjustCityYieldChange;
struct AdjustCityYieldFromPoweredBuilding;
struct AdjustCityYieldModifierFromFaith;
struct AdjustCityYieldPerDistrict;
struct AdjustCityYieldPerPopulation;
struct AdjustCityYieldPerTerrainClassCities;
struct AdjustCityYieldPerTerrainType;
struct AdjustDistrictBaseYieldChange;
struct AdjustDistrictExtraRegionalYield;
struct AdjustDistrictYieldBasedOnAdjacencyBonus;
struct AdjustDistrictYieldBasedOnAppeal;
struct AdjustDistrictYieldChange;
struct AdjustDistrictYieldModifier;
struct AdjustFollowerYieldModifier;
struct AdjustPlayerYieldChange;
struct AdjustResourceYieldByCount;
struct AdjustWonderYieldChange;
struct AdjustYieldByNumberOfResources;
struct CityAdjustBuildingFeatureYieldChange;
}

namespace c6::yield_monitor {
struct Instance;
}

// Native records used only through pointers or references stay incomplete.
// Empty stand-ins remain where a field or pending definition needs a complete
// type and the native representation has not been implemented.
namespace Database {
class IDatabaseConnection1;
class IDatabaseFunctionContext1;
class IDatabaseQuery1;
enum LogTypes : int;
struct QueryCache {};
struct XMLSerializer {};
}

namespace GameCore {
using DatabaseLogger = c6::DatabaseLogger;
class DroughtID;
using ImprovementInitializationParameters = c6::builder::Parameters;
using LayeredPlotCoord = c6::initialization::LayeredPlotCoord;
class NationalParkID;
class OneOffID;
using Random = c6::Random;
using Stopwatch = c6::Stopwatch;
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
struct ContinentStartInfoList;
struct FixedPoint {};
struct FixedPointBufferVector;
struct HashID;
struct IDType {};
using IdList = std::vector<unsigned int>;
using IntRange = unsigned short;
struct LocalizationString {};
struct PlotCoord {};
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
using CityBuild = c6::ai_cities::CityBuild;
class CityDistrictProductionEffect;
class CityDistrictsAnalyzer;
using CityEvaluationJob = c6::ai_cities::CityEvaluationJob;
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
using CityManager = c6::ai_cities::CityManager;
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
using Diplomatic = c6::city_transfer::Diplomacy;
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
using Economic = c6::ai_cities::EconomicAI;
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
using GlobalAi = c6::GlobalAi;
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
using Religious = c6::religion::ReligiousAI;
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
using ValueManager = c6::plot_yield::Definitions;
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
struct AiMapChanges;
struct AiTargetList {};
struct AvailableUnitsVector;
struct BoostFunction;
struct CombatOrderVector;
struct EfficiencyInfoList {};
class GameCollectionAnalysis;
struct InfluenceVector;
using ShouldContinueFunction = std::function<OffTurnProcessingStatus()>;
struct TriggeredTreeVector {};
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
struct UnitPriorityList;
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
using Contract = c6::ai_cities::Contract;
class DiplomaticActionContract;
class Factory;
class Handle;
using Instance = c6::AIController;
using Manager = c6::AIControl;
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
using PlotsOnly = c6::movement::PlotsOnly;
class UnitPlanningJob;
struct InstanceArray;
struct PlannerInUseVector;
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
using CampLocation = c6::CampLocation;
using CampLocationEvaluation = c6::CampSite;
using ClansManager = c6::Clans;
using Instance = c6::BarbarianTribe;
using Manager = c6::BarbarianManager;
class UniqueUnitClaimData;
struct UniqueUnitClaimList;
}

namespace GameCore::Barbarian::Properties {
enum class Names : int;
}

namespace GameCore::Boost {
using Manager = c6::research::BoostManager;
enum class TriggerType : int;
}

namespace GameCore::Player {
using ComponentID = c6::NotificationTarget;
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
using BuildQueueNode = c6::BuildQueueNode;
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
using Instance = c6::deals::Instance;
using DealArray = eastl::vector<Instance*, eastl::allocator>;
using DealRef = std::unique_ptr<Instance>;
using ItemRef = std::unique_ptr<c6::deals::Item>;
using ItemArray = eastl::vector<ItemRef, eastl::allocator>;
}

namespace GameCore::Cache::Diplomacy::Deal {
using Manager = c6::deal_messages::Cache;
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
using GrievanceLogItem = c6::diplomacy::GrievanceLogItem;
struct TeamVictoryProgress {};
using TechList = eastl::vector<GameCore::TechTypes, eastl::allocator>;
}

namespace GameCore::Cache::Game::Climate {
class ClimateDataHandler;
class DroughtUpdateData;
class Manager;
class StormUpdateData;
using AtmosphereModel = c6::climate::AtmosphereModel;
struct CarbonSequesteredUpdateData;
using ClimateDataModel = c6::climate::ClimateDataModel;
struct ClimateEventUpdateData;
using DroughtModel = c6::climate::DroughtModel;
struct OneOffUpdateData {};
struct ResourceConsumedUpdateData {};
using ResourceModel = c6::climate::ResourceModel;
using SeaLevelModel = c6::climate::SeaLevelModel;
using StormModel = c6::climate::StormModel;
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
struct NuclearReactors;
struct ReactorList {};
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
struct OccurrenceList {};
struct OccurrenceRef {};
struct TurnVisibilityList {};
struct TurnVisibilityRef {};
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
using Instance = c6::plot_yield::CachedPlot;
using CityAttributes = c6::found_city::Plot;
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
struct ChildVectorMap {};
using IDArray = eastl::vector<GameCore::Player::ComponentID, eastl::allocator>;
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
using Instance = c6::CachedTurn;
class InstanceValues;
using Manager = c6::player_operations::Cache;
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
using Manager = c6::unit_commands::Cache;
class MovementNode;
class MovementNodeArray;
class MovementObstacles;
class RockBand;
class Trade;
struct CombatTypesArray;
struct PlotList {};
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
using BuildQueue = c6::CityBuildQueue;
using BuildQueueNode = c6::BuildQueueNode;
class BuildQueueType;
class BuildingName;
class BuildingYieldModifier;
using Buildings = c6::CityBuildings;
class CInstance;
using CManager = c6::map::CityManager;
using Citizens = c6::CityCitizens;
using CityIdentityPressure = c6::identity::CityIdentityPressure;
class CityReligiousPressure;
using Combat = c6::CityCombat;
using CulturalIdentity = c6::identity::CulturalIdentity;
using Culture = c6::CityCulture;
using Districts = c6::DistrictProduction;
class DynamicAdjacencyBonus;
using EventManager = c6::found_city::EventManager;
class ExtraGreatWorkSlots;
class FeatureAppealModifier;
class FeatureOverride;
using FreePowerSource = c6::FreePowerSource;
using GeneratedPowerSource = c6::GeneratedPowerSource;
using Gold = c6::CityGold;
class GovernorIdentityPressure;
using GreatWorkBuilding = c6::relics::GreatWorkBuilding;
class GreatWorkIdentityPressure;
using Growth = c6::CityGrowth;
class HappinessModifiers;
class IInitializationParameters;
class IInstance;
class ImprovementValidTerrain;
class InitializationParameters;
using Instance = c6::found_city::Record;
class Manager;
using Placement = c6::found_city::World;
class PlayerIdentityPresence;
class PlayerTotalIdentityPressure;
using Power = c6::CityPower;
using Religion = c6::religion::CityReligion;
class ReligionInCity;
using RequiredPowerSource = c6::RequiredPowerSource;
using Resources = c6::found_city::CityResources;
using TemporaryPowerSource = c6::TemporaryPowerSource;
class TerrainClassYieldImprovementModifiers;
class TerrainModifiers;
using Trade = c6::trade::CityTrade;
using TurnManager = c6::CityTurnManager;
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
struct ReligionInCityList;
struct RequiredPowerSourceList;
struct TemporaryPowerSourceList;
struct TourismModifierList;
struct WonderYieldModifierArray;
struct YieldChangeFromFeaturesArray;
}

namespace GameCore::City::Commands {
class BaseHandler;
using Command = c6::city_command_requests::Command;
class Destroy;
using ManageCitizen = c6::ManageCitizen;
using Manager = c6::CityCommandRegistry;
class NameCity;
class Purchase;
using RangeAttack = c6::RangeAttack;
using SetFocus = c6::SetFocus;
using SwapTileOwner = c6::SwapTileOwner;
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
using Destroy = c6::city_transfer::Destroy;
class Purchase;
}

namespace GameCore::City::Commands::XP2 {
class Purchase;
}

namespace GameCore::City::Operations {
using BaseHandler = c6::CityOperationHandler;
using Build = c6::CityBuildOperation;
using Manager = c6::CityOperationManager;
using Operation = c6::BuildOperation;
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
using Manager = c6::ranged_operations::World;
using Member = c6::ranged_operations::Member;
using Results = c6::ranged_operations::Results;
enum class CHECK_OPTIONS : int;
enum class CaptureResultTypes : int;
enum class CombatMemberTypes : int;
}

namespace GameCore::Configuration {
class MapParameterID;
using Utility = c6::initialization::ConfigurationUtility;
enum class GameModeTypes : int;
enum class MapSourceTypes : int;
}

namespace GameCore::Configuration::Game {
using Instance = c6::initialization::Configuration;
struct PlayerIDList;
struct PlayerInstanceList;
struct PlayerList;
}

namespace GameCore::Configuration::Map {
using Instance = c6::initialization::MapConfiguration;
}

namespace GameCore::Configuration::Player {
using Instance = c6::initialization::Slot;
}

namespace GameCore::ConfigurationEvents {
enum class EventSubTypes : int;
enum class EventTypes : int;
}

namespace GameCore::Congress {
using Discussion = c6::congress::Discussion;
using Manager = c6::congress::Manager;
using Policy = c6::congress::Policy;
using Resolution = c6::congress::Resolution;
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
using ResolutionTarget = c6::congress::ResolutionTarget;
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
using Instance = c6::initialization::ContextStream;
struct PlayerIntArray {};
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
using Boost = c6::research::Boost;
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
using Building_XP2 = c6::GrowthBuilding;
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
using Civic = c6::civics::Civic;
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
using Feature = c6::plot_yield::Feature;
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
using GameSpeed = c6::policies::UnlockSpeed;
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
using Government = c6::influence::Government;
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
using Governor = c6::governors::Definition;
using GovernorCannotAssign = c6::governors::GovernorCannotAssign;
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
using Improvement_XP2 = c6::builder::Improvement;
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
using Project = c6::ProjectAmenities;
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
using Resolution = c6::congress::ResolutionDefinition;
class ResolutionAiChangeCollectionReferencePropertyBuilder;
class ResolutionCollectionBuilder;
class ResolutionEffect;
class ResolutionEffectCollectionBuilder;
class ResolutionEffectsPropertyBuilder;
using Resource = c6::plot_yield::Resource;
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
using Resource_Consumption = c6::ResourceConsumption;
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
using Resource_ValidFeature = c6::plot_yield::ResourceFeature;
class Resource_ValidFeatureCollectionBuilder;
class Resource_YieldChange;
class Resource_YieldChangeCollectionBuilder;
class Resource_YieldChangeYieldReferencePropertyBuilder;
using Route = c6::builder::Route;
class RouteCollectionBuilder;
class RoutePrereqEraReferencePropertyBuilder;
class RouteValidBuildUnitsPropertyBuilder;
using Route_ResourceCost = c6::builder::RouteCost;
class Route_ResourceCostCollectionBuilder;
class Route_ResourceCostResourceReferencePropertyBuilder;
class Route_ResourceCostRouteReferencePropertyBuilder;
class Route_ValidBuildUnit;
class Route_ValidBuildUnitCollectionBuilder;
class Route_ValidBuildUnitRouteReferencePropertyBuilder;
class Route_ValidBuildUnitUnitReferencePropertyBuilder;
using Route_XP2 = c6::builder::RouteXP2;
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
using ScoringLineItem = c6::victory::TieBreaker;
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
using StartEra = c6::initialization::StartEra;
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
using Technology = c6::research::Technology;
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
using Terrain = c6::plot_yield::Terrain;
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
using TurnPhase = c6::TurnPhase;
class TurnPhaseActiveSegmentPropertyBuilder;
class TurnPhaseCollectionBuilder;
class TurnPhaseInactiveSegmentPropertyBuilder;
using TurnSegment = c6::TurnSegment;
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
using UnitOperation = c6::unit_operations::Definition;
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
struct BarbarianAttackForceReference {};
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
struct PropertyManager;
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
struct UnitReference {};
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
using Manager = c6::diplomacy::Manager;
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
using Instance = c6::diplomacy::Action;
using RenewAlliance = c6::diplomacy::RenewAlliance;
using SetAllied = c6::diplomacy::MakeAlliance;
using SetDelegation = c6::diplomacy::Delegation;
using SetDenounced = c6::diplomacy::SetDenounced;
using SetEmbassy = c6::diplomacy::Embassy;
using SetFriend = c6::diplomacy::DeclareFriend;
using SetOpenBorders = c6::diplomacy::OpenBorders;
using SetPromise = c6::diplomacy::SetPromise;
using SetWarState = c6::diplomacy::SetWarState;
using StatementResult = c6::diplomacy::StatementResult;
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
using Manager = c6::deals::Manager;
enum class Direction : int;
enum class ProposalAction : int;
enum class ValidationResult : int;
}

namespace GameCore::Diplomacy::Deal::Item {
using Agreements = c6::deals::Agreements;
using Captive = c6::deals::Captive;
using Cities = c6::deals::Cities;
using Favor = c6::deals::Favor;
using Gold = c6::deals::Gold;
using GreatWork = c6::deals::GreatWork;
using Instance = c6::deals::Item;
using Resources = c6::deals::Resources;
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
using Instance = c6::diplomacy::Session;
}

namespace GameCore::Diplomacy::Session::CommandTypes {
enum class Type : int;
}

namespace GameCore::Diplomacy::Session::MemberTypes {
enum class Type : int;
}

namespace GameCore::Diplomacy::Statement {
class DeclareFriend;
using DeclareWar = c6::diplomacy::DeclareWar;
using Defeat = c6::diplomacy::Defeat;
class Delegation;
using Denounce = c6::diplomacy::Denounce;
class Embassy;
using FirstMeeting = c6::diplomacy::MeetingStatement;
using Greeting = c6::diplomacy::Greeting;
using Instance = c6::diplomacy::Statement;
class MakeAlliance;
using MakeDeal = c6::deal_messages::MakeDeal;
using MakeDemand = c6::deal_messages::MakeDemand;
using MakePeace = c6::diplomacy::MakePeace;
class OpenBorders;
using ProposeAction = c6::diplomacy::ProposeAction;
class RenewAlliance;
using Response = c6::diplomacy::GenericResponse;
using Warning = c6::diplomacy::Warning;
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
using Combat = c6::DistrictCombat;
class Instance;
}

namespace GameCore::District::Reflection {
class Constants1;
class Variants1;
struct ComponentIDArray {};
}

namespace GameCore::Emergency {
using EmergencySignal = c6::emergency::EmergencySignal;
using Instance = c6::congress::Emergency;
using Manager = c6::emergency::Manager;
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
using CityCommands = c6::city_command_requests::CityCommands;
class CityCulture;
class CityDistricts;
class CityGold;
class CityGrowth;
using CityOperations = c6::city_operations::CityOperations;
class CityPower;
class CityReligion;
using Context = c6::messages::Context;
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
using UnitCommands = c6::unit_commands::UnitCommands;
class UnitExperience;
class UnitGreatPerson;
using UnitOperations = c6::unit_operations::UnitOperations;
class UnitRockBand;
class WorldBuilder;
class YieldManager;
enum class CloudNotificationVariantKeys : int;
}

namespace GameCore::Formation {
using Instance = c6::movement::Formation;
using Movement = c6::movement::Movement;
using MovementPathFinder = c6::movement::MovementPathFinder;
}

namespace GameCore::Fractal {
enum class FracVals : int;
class Instance;
}

namespace GameCore::FreeCities {
using Instance = c6::FreeCity;
using Manager = c6::FreeCitiesManager;
}

namespace GameCore::Game {
using ArchaeologicalRecord = c6::archaeology::Record;
using Archaeology = c6::archaeology::World;
class Calendar;
using CivicNode = c6::civics::CivicNode;
using Culture = c6::civics::GameCulture;
using DiplomaticRelations = c6::diplomacy::DiplomaticRelations;
using Eras = c6::eras::GameEras;
class GlobalParameters;
using GreatPeople = c6::great_people::GreatPeople;
using GreatWork = c6::relics::GreatWork;
using GrievanceLogItem = c6::diplomacy::GrievanceLogItem;
using HeroesManager = c6::heroes::Manager;
using HistoricalEvent = c6::random_events::HistoricalEvent;
class IInstance;
using Instance = c6::Game;
using NameManager = c6::components::NameManager;
using NationalParks = c6::culture_operations::NationalParks;
using ParkData = c6::culture_operations::Park;
using PlayerRandomDamageArray = c6::random_events::DamageByPlayer;
class PossibleEvent;
using RandomEvents = c6::disaster_damage::Manager;
using Religion = c6::religion::GameReligion;
using ReligionData = c6::religion::ReligionData;
using SecretSociety = c6::secret_societies::SecretSociety;
using SecretSocietyManager = c6::secret_societies::Manager;
using Signals = c6::initialization::GameSignals;
using Stats = c6::stats::GameStats;
using TechNode = c6::research::TechNode;
using Techs = c6::research::GameTechs;
class TempArchaeologicalRecord;
using VictoryManager = c6::victory::VictoryManager;
enum class ArtifactType : int;
enum class RelicCreatedtNotificationTypes : int;
using BeliefList = eastl::vector<GameCore::BeliefTypes, eastl::allocator>;
using CivicList = eastl::vector<GameCore::CivicTypes, eastl::allocator>;
struct CreateComponentFunc {};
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
using Manager = c6::Autoplay;
}

namespace GameCore::Game::Capabilities {
using Manager = c6::capabilities::Manager;
using PlayerAllowances = c6::capabilities::PlayerAllowances;
}

namespace GameCore::Game::CapabilityTypes {
enum class Types : int;
}

namespace GameCore::Game::Climate {
using AtmosphereModel = c6::climate::AtmosphereModel;
class CarbonSequestered;
using ClimateData = c6::weather::Manager;
using ClimateDataHandler = c6::climate::ClimateDataHandler;
using ClimateDataModel = c6::climate::ClimateDataModel;
using Drought = c6::weather::Drought;
using DroughtModel = c6::climate::DroughtModel;
using Manager = c6::climate::Manager;
class NotificationData;
using OneOff = c6::weather::OneOff;
class OneOffModel;
using ResourceConsumed = c6::ResourceConsumed;
using ResourceModel = c6::climate::ResourceModel;
using SeaLevelModel = c6::climate::SeaLevelModel;
using Storm = c6::weather::Storm;
using StormModel = c6::climate::StormModel;
struct DroughtIDList;
struct OneOffIDList;
using PlotIndexVector = eastl::vector<int, eastl::allocator>;
struct StormIDList;
}

namespace GameCore::Game::Component {
class IInstance;
enum class InstanceTypes : int;
enum class VisualStateSequence : int;
}

namespace GameCore::Game::Economic {
using Manager = c6::monopolies::Manager;
using PlayerCorporation = c6::monopolies::PlayerCorporation;
using PlayerIndustry = c6::monopolies::Business;
using ResourceMonopolySummary = c6::monopolies::ResourceMonopolySummary;
}

namespace GameCore::Game::Fallout {
using Instance = c6::world::FalloutPlot;
using Manager = c6::world::Fallout;
struct ReactorList;
}

namespace GameCore::Game::Gossip {
using Manager = c6::gossip::Manager;
class Occurrence;
class PlotData;
class RegistrationEntry;
class RockConcertData;
using TurnVisibility = c6::gossip::TurnVisibility;
using CreateFunc = Occurrence*();
struct OccurrenceList;
using OccurrenceRef = std::shared_ptr<Occurrence>;
struct RegistrationMap;
using SubscribeToSignalsFunc = void();
using UnsubscribeFromSignalsFunc = void();
template<class T, GossipTypes idTypeT> class OccurrenceInstance;
}

namespace GameCore::Game::History {
using ArtifactExtracted = c6::history::ArtifactExtracted;
using BeliefAddedToReligionMomentDispatcher = c6::history::ReligionDispatchers;
using BuildingConstructedMomentDispatcher = c6::history::BuildingConstructedMomentDispatcher;
using CityBuiltMomentDispatcher = c6::history::CityBuiltMomentDispatcher;
class CityChangesReligionMomentDispatcher;
using CityPopulationChangedMomentDispatcher = c6::history::CityPopulationChangedMomentDispatcher;
using CityPowerGeneratedFromResource = c6::history::CityPowerGeneratedFromResource;
using CityTransferredMomentDispatcher = c6::history::CityTransferredMomentDispatcher;
class CivicCompletedMomentDispatcher;
using CoastalFloodMitigated = c6::history::CoastalFloodMitigated;
using CombatOccurredMomentDispatcher = c6::history::CombatOccurredMomentDispatcher;
class DiplomaticVPChanged;
using DisloyalCityKeptMomentDispatcher = c6::history::DisloyalCityKeptMomentDispatcher;
using DistrictConstructedMomentDispatcher = c6::history::DistrictConstructedMomentDispatcher;
class EmergencyEndedMomentDispatcher;
class GameEraChangedMomentDispatcher;
using GovernmentEnactedMomentDispatcher = c6::history::EraDispatchers;
class GovernorAppointedMomentDispatcher;
class GovernorPromotedMomentDispatcher;
class HeroCreated;
class HeroExpired;
using IHistoricMomentDispatcher = c6::history::Dispatcher;
using ImprovementConstructedMomentDispatcher = c6::history::ImprovementConstructedMomentDispatcher;
class InquisitionLaunchedMomentDispatcher;
using Manager = c6::history::Manager;
using Moment = c6::history::Moment;
using NationalParkCreatedDispatcher = c6::history::NationalParkCreatedDispatcher;
using ProjectCompletedMomentDispatcher = c6::history::ProjectCompletedMomentDispatcher;
using RandomEventSeaLevelDispatcher = c6::history::RandomEventSeaLevelDispatcher;
class ReligionFoundedMomentDispatcher;
using ResourceMonopolyGained = c6::history::ResourceMonopolyGained;
using RiverFloodMitigated = c6::history::RiverFloodMitigated;
using RouteChangedDispatched = c6::history::RouteChangedDispatched;
class TechCompletedMomentDispatcher;
using TradingPostChangedDispatcher = c6::history::TradingPostChangedDispatcher;
class UnitArmyFormedMomentDispatcher;
using UnitCorpsFormedMomentDispatcher = c6::history::UnitDispatchers;
class UnitCreatedMomentDispatcher;
class UnitPromotedMomentDispatcher;
class UnitTourismBombMomentDispatcher;
class WorldCongressResolutionBidSuccessful;
using WorldCongressResolutionVoteSuccessful = c6::history::CongressDispatchers;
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
template<class, class> class AutoRegister;
template<class> class Registry;
}

namespace GameCore::GameTechs::Reflection {
class TechNode1;
}

namespace GameCore::Governor {
using Instance = c6::governors::Instance;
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

namespace GameCore::Map {
class CityContainer;
using CityPlots = c6::map::CityPlots;
class ComponentIDFixedVector;
using FeatureLayout = c6::map::FeatureLayout;
using FeaturePlots = c6::map::FeaturePlots;
using IInstance = c6::Map;
using Instance = c6::map::Instance;
using InstanceValues = c6::map::InstanceValues;
using MapAnalysis = c6::regions::Analysis;
using MergeRegion = c6::regions::MergeRegion;
using RegionCell = c6::regions::RegionCell;
class SparseComponentIDGrid;
using SparseComponentIDGridEntry = c6::initialization::UnitLayer;
using StartPosInfo = c6::initialization::StartPositions;
using StartPositioner = c6::initialization::StartRegions;
using UnitContainer = c6::initialization::UnitContainer;
enum class EdgeNeighborDir : int;
enum class StartPosType : int;
enum class UnitLayers : int;
using CityPlotArray = eastl::vector<int, eastl::allocator>;
struct ComponentIDFixedVectorAllocator;
struct CreateComponentFunc {};
using FeaturePlotArray = eastl::vector<unsigned short, eastl::allocator>;
struct FloatCoord;
using PlotList = eastl::vector<GameCore::PlotCoord, eastl::allocator>;
struct RegionGraph;
struct SparseComponentIDGridVector;
template<class> class SparsePlotData;
}

namespace GameCore::Map::Area {
using Builder = c6::map::AreaBuilder;
using Container = c6::map::Areas;
using Instance = c6::map::Area;
struct AreaArray;
struct Boundaries;
}

namespace GameCore::Map::Component {
using IInstance = c6::components::MapComponent;
enum class VisualStateSequence : int;
}

namespace GameCore::Map::Continent {
using Instance = c6::terrain::Continent;
using ContVector = std::vector<c6::terrain::Continent>;
}

namespace GameCore::Map::Feature {
class Eruption;
class FeatureYields;
class IManager;
class IVolcano;
class Ice;
using Manager = c6::map_turn::FeatureManager;
using NaturalWonderVolcano = c6::world::NaturalWonderVolcano;
using Volcano = c6::world::Volcano;
struct EruptionList;
struct ExtraYieldList {};
struct Instance {};
using PlotIndexVector = eastl::vector<int, eastl::allocator>;
}

namespace GameCore::Map::Feature::Properties {
enum class Types : int;
}

namespace GameCore::Map::Improvement {
using Builder = c6::builder::World;
using Instance = c6::plot_yield::ImprovementInstance;
class Manager;
using Yields = c6::plot_yield::Rules;
using IDType = GameCore::Player::ComponentID;
}

namespace GameCore::Map::Improvement::Properties {
enum class Types : int;
}

namespace GameCore::Map::Landmass {
using Container = c6::map::Landmasses;
using Instance = c6::map::Landmass;
class Builder;
struct LandmassArray;
}

namespace GameCore::Map::Player::Visibility {
using Instance = c6::visibility::Instance;
using Manager = c6::visibility::Manager;
enum class VisibilityChangeResult : int;
enum class VisibilityGroup : int;
enum class VisibilityMask : int;
}

namespace GameCore::Map::Plot {
using CityAttributes = c6::found_city::Plot;
class ICityAttributes;
class IInstance;
using Instance = c6::plot_views::Instance;
struct PackedBuildingType {};
using PackedPlayerType = char;
using PlotID = GameCore::Player::ComponentID;
struct ValidDomainsType {};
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
using Builder = c6::regions::Builder;
using Chokepoint = c6::regions::Chokepoint;
using Container = c6::regions::Container;
class ContinentMarking;
using Instance = c6::regions::Instance;
using RegionSplitter = c6::regions::RegionSplitter;
struct ChokepointArray;
struct RegionArray;
}

namespace GameCore::Map::Resource {
using Builder = c6::resource_reveal::Builder;
class Manager;
}

namespace GameCore::Map::River {
class IRiverDataModel;
using Instance = c6::plot_yield::River;
using Manager = c6::map_turn::RiverManager;
using RiverDataModel = c6::map_turn::RiverDataModel;
struct FloodChanceVector;
struct FloodList;
struct FloodPeriodVector;
using PlotIndexPairVector = eastl::vector<GameCore::PlotCoord, eastl::allocator>;
using PlotIndexVector = eastl::vector<int, eastl::allocator>;
struct RiverList;
}

namespace GameCore::Map::Route {
using Builder = c6::builder::Routes;
class Instance;
struct Connections {};
class Manager;
}

namespace GameCore::Map::Route::Properties {
enum class Types : int;
}

namespace GameCore::Map::StartRegion {
using Instance = c6::initialization::StartRegion;
struct StartRegionVector;
}

namespace GameCore::Map::Team {
class Attributes;
}

namespace GameCore::Map::Terrain {
using Builder = c6::terrain::Builder;
class CoastalLowland;
class CoastalLowlandDataHandler;
class CoastalLowlandDataModel;
class Desert;
using Manager = c6::terrain::Manager;
class MountainRange;
class NamedTerritory;
struct PlotIndexArray {};
struct TerrainTypesArray {};
}

namespace GameCore::Map::Territory {
using Builder = c6::map::TerritoryBuilder;
using Container = c6::terrain::Territories;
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
using BaseMessage = c6::messages::BaseMessage;
using CityCommand = c6::city_command_requests::Message;
using CityOperation = c6::city_operations::Message;
using CivicsCommand = c6::civics_commands::Message;
using DiplomacyAction = c6::messages::DiplomacyAction;
using DiplomacyDeal = c6::deal_messages::DiplomacyDeal;
using DiplomacySession = c6::messages::DiplomacySession;
using DiplomacyStatement = c6::messages::DiplomacyStatement;
using GamePaused = c6::messages::GamePaused;
using GameTurnComplete = c6::GameTurnComplete;
using GameUpdate = c6::messages::GameUpdate;
class GenericUnitMessage;
using MessageEntry = c6::messages::MessageEntry;
using PlayerConnectionChange = c6::messages::PlayerConnectionChange;
using PlayerOperation = c6::player_operations::Message;
using PlayerRetire = c6::messages::PlayerRetire;
using PlayerSnapshotStatus = c6::messages::PlayerSnapshotStatus;
using PlayerSwap = c6::messages::PlayerSwap;
using PlayerTurnComplete = c6::PlayerTurnComplete;
using PlayerTurnUnready = c6::PlayerTurnUnready;
using UnitCommand = c6::unit_commands::UnitCommand;
using UnitOperation = c6::skip_turn::UnitOperation;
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
using Manager = c6::ObjectPairing;
}

namespace GameCore::Operations {
class CustomParameters;
class Node;
class Operation;
}

namespace GameCore::Pathfinder {
class Instance;
using ResultNode = c6::skip_turn::PathNode;
using ResultNodeArray = c6::skip_turn::PathCache;
using TwoLayer = c6::movement::TwoLayer;
using WorkingNode = c6::movement::PathNode;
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
using PackedCoord = c6::movement::PackedCoord;
struct WorkingNodeCacheData;
template<class, unsigned, class> class NodeVector;
}

namespace GameCore::Phase {
using Processor = c6::Processor;
}

namespace GameCore::Player {
class AdditionalPillaging;
class BannedDiploActionsSpecificCivilizations;
class BasePromotion;
class BeliefYield;
using Bonuses = c6::player_effects::BonusComponent;
class BuildingFavor;
class CapturedSpy;
class CasusBelliData;
class ChopFeatureBehavior;
class Cities;
class CityID;
class CityResource;
class CityWarWeariness;
class CityWithSources;
using Congress = c6::congress::Player;
class CounterSpyYieldAward;
using CulturalIdentity = c6::identity::Player;
using Culture = c6::civics::PlayerCulture;
class CultureBombTrigger;
class DiploActionPrereqOverride;
class DiploVisibilityAddition;
using Diplomacy = c6::diplomacy::PlayerDiplomacy;
using DiplomacyBlackboard = c6::diplomacy::DiplomacyBlackboard;
class DiplomaticCombatModifier;
using DiplomaticModifierTracker = c6::diplomacy::DiplomaticModifierTracker;
class DiplomaticMovementModifier;
class DiplomaticYieldModifier;
class DistrictAndBuildingsCreateUnitWithAbilityByClass;
class DistrictCreateUnit;
class DistrictCreateYield;
class DistrictID;
class DistrictUnlockCivic;
class DistrictUnlockTech;
using Districts = c6::PlayerDistrictProduction;
using Eras = c6::eras::PlayerEras;
using Espionage = c6::PlayerEspionage;
class FeatureUnlock;
using Formations = c6::movement::Formations;
using Goody_Hut = c6::village::GoodyHut;
class GovernmentSlot;
class GovernmentSlotReplacement;
class GovernmentTypeSlotModifier;
class GovernorID;
using Governors = c6::governors::Governors;
using GreatPeoplePoints = c6::great_people::GreatPeoplePoints;
class GreatPersonEarnedBoost;
using GreatWorkObjectTourismModifier = c6::civics::GreatWorkObjectTourismModifier;
using HeroClaimData = c6::heroes::Claim;
class HeroDiscoverySourceData;
class HeroDiscoveryWeightData;
using Heroes = c6::heroes::Player;
using IInstance = c6::components::PlayerComponents;
using Improvements = c6::builder::Player;
using IncursionData = c6::diplomacy::IncursionData;
using Influence = c6::influence::PlayerInfluence;
using Instance = c6::initialization::Player;
class Manager;
class MessageData;
using MissionHistoryRecord = c6::MissionHistoryRecord;
using NameManager = c6::initialization::NameManager;
class NotificationID;
using OffMapSpy = c6::OffMapSpy;
class OldPromiseData_Do_Not_Use;
class PolicyFavor;
using PromiseData = c6::diplomacy::PromiseData;
class ProposedPromotion;
using Quests = c6::quests::PlayerQuests;
class RandomPromotionSelection;
using Religion = c6::religion::PlayerReligion;
class ReligionBuildingYieldModifier;
class ResolutionEffectRefund;
class ResourceSource;
class ResourceSourceSummary;
using Resources = c6::PlayerResources;
using Scoring = c6::score::Scoring;
using Signals = c6::initialization::PlayerSignals;
using Stats = c6::stats::Stats;
class TargetCitySpyYieldPercent;
using Techs = c6::research::PlayerTechs;
class TourismIntoFavor;
class TourismLocation;
class TouristCount;
using Trade = c6::trade::Player;
using Treasury = c6::Treasury;
class TreeManagement;
using TurnManager = c6::PlayerTurnManager;
class UnitID;
class Units;
class WMDs;
class YieldChangePerEarnedGreatPersonClassOnResourceType;
enum class CivicBoostNotificationTypes : int;
enum class TechBoostNotificationTypes : int;
struct CreateAIComponentFunc {};
struct CreateComponentFunc {};
class EventManager;
struct GovernorList;
using HeroDiscoveryWeightArray = eastl::vector<HeroDiscoveryWeightData, eastl::allocator>;
struct IDList {};
struct IndexList {};
struct List {};
using PlayerID = GameCore::Player::ComponentID;
using PropertyKey = ::Data::VariantKey;
using PropertyValue = ::Data::TypedVariant;
struct ResourceSourceArray;
struct ResourceSourceSummaryArray;
class StartingValues;
struct TeamMap {};
}

namespace GameCore::Player::Component {
using IInstance = c6::components::PlayerComponent;
}

namespace GameCore::Player::Operations {
using BaseHandler = c6::player_operations::BaseHandler;
using BribeClan = c6::player_operations::BribeClan;
class ExecuteScript;
class HandlerEntry;
using HireClan = c6::player_operations::HireClan;
using InciteClan = c6::player_operations::InciteClan;
using Manager = c6::player_operations::Registry;
using RansomClan = c6::player_operations::RansomClan;
using Request = c6::player_operations::Request;
using StartObserverMode = c6::player_operations::StartObserverMode;
enum class InciteClanDirectives : int;
struct CreateHandlerFunc {};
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
using Manager = c6::quests::Manager;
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
struct ReflectionGroupList;
class ReflectionWriterType;
}

namespace GameCore::Reporting {
using Value = c6::reporting::Value;
}

namespace GameCore::Reporting::ConfigurationEvent {
class Type;
}

namespace GameCore::Reporting::Event {
class Type;
using UnitMoved = c6::reporting::UnitMoved;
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
using CityRangeAttack = c6::CityRangeAttackNotice;
class CivicDiscovered;
class ClaimGreatPerson;
class CommandUnits;
using CommemorationAvailable = c6::quests::CommemorationAvailable;
class CongressInSession;
class CongressResults;
class ConsiderCongress;
class ConsiderDisloyalCity;
using ConsiderGovernmentChange = c6::ConsiderGovernmentChange;
class ConsiderRazeCity;
class DedicationQuest;
using DiplomacySession = c6::DiplomacyNotification;
class EmergencyHappenings;
using FillCivicSlot = c6::FillCivicSlot;
using ForeignCityBecameFreeCity = c6::notification_pools::ForeignCityBecameFreeCity;
class GiveInfluenceToken;
class GovernorAppointment;
class GovernorIdleNotification;
class GovernorOpportunity;
class GovernorPromotionNotification;
using Instance = c6::Notification;
using Manager = c6::NotificationManager;
class PlayerDefeated;
using PlayerNotifications = c6::PlayerNotifications;
using PoolType = c6::NotificationPool;
class PrideMomentRecorded;
using PromoteUnit = c6::PromoteUnit;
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
using Manager = c6::components::RuleManager;
enum class EspionageCityDisplacementReasonTypes : int;
enum class EspionageResultTypes : int;
struct CreateRuleFunc {};
}

namespace GameCore::Rules::Appeal {
using Instance = c6::appeal::Instance;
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
using Instance = c6::diplomacy::DiplomacyRules;
enum class DiplomacyConfigurationKeys : int;
enum class InstanceKind : int;
}

namespace GameCore::Rules::Diplomacy::Shared {
class Instance;
}

namespace GameCore::Rules::Districts {
using Instance = c6::components::DistrictRules;
enum class InstanceKind : int;
}

namespace GameCore::Rules::Districts::Shared {
using Instance = c6::requirements::DistrictRules;
}

namespace GameCore::Rules::Economic {
using Instance = c6::components::EconomicRules;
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
using Instance = c6::spy_operations::World;
}

namespace GameCore::Rules::Governments {
enum class InstanceKind : int;
}

namespace GameCore::Rules::Improvements {
using Instance = c6::components::ImprovementRules;
enum class InstanceKind : int;
}

namespace GameCore::Rules::Improvements::Shared {
class Instance;
}

namespace GameCore::Rules::Movement {
using Instance = c6::movement::Step;
enum class InstanceKind : int;
}

namespace GameCore::Rules::Movement::Shared {
class Instance;
}

namespace GameCore::Rules::Placement {
using ExpelOptions = c6::found_city::ExpelOptions;
using Instance = c6::components::PlacementRules;
enum class InstanceKind : int;
enum class MapLayers : int;
}

namespace GameCore::Rules::Placement::Shared {
class Instance;
}

namespace GameCore::Rules::Players {
using Instance = c6::elimination::PlayerRules;
enum class InstanceKind : int;
}

namespace GameCore::Rules::Players::Shared {
using Instance = c6::movement::Placement;
}

namespace GameCore::Rules::Religions {
enum class InstanceKind : int;
}

namespace GameCore::Rules::Techs {
enum class InstanceKind : int;
}

namespace GameCore::Rules::Units {
using Instance = c6::components::UnitRules;
enum class InstanceKind : int;
}

namespace GameCore::Rules::Units::Shared {
class Instance;
}

namespace GameCore::Rules::Yields {
using Instance = c6::components::YieldRules;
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
using SingleLocation = c6::unit_operations::SingleLocation;
using SingleUnit = c6::formation_commands::SingleUnit;
enum class ParameterTypes : int;
struct InstanceRef {};
}

namespace GameCore::Tag {
using Repository = c6::TagRepository;
}

namespace GameCore::Trade {
using CityRouteInfo = c6::trade::CityRouteInfo;
using Edge = c6::trade::Edge;
using Graph = c6::trade::Graph;
using Manager = c6::trade::Manager;
using Movement = c6::trade::Movement;
using MovementPathFinder = c6::trade::MovementPathFinder;
using PathTransportationFeatures = c6::trade::Features;
using PathfinderCachingJob = c6::trade::PathfinderCachingJob;
using Route = c6::trade::Route;
using Vertex = c6::trade::Vertex;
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
using Archaeology = c6::player_operations::Archaeology;
using AttackRangeModifiers = c6::unit_state::AttackRangeModifiers;
class CInstance;
class CManager;
using CombatModifiers = c6::combat::CombatModifiers;
using Espionage = c6::spy_operations::UnitEspionage;
using Experience = c6::UnitExperience;
class GreatPerson;
using HealthModifiers = c6::combat::HealingModifiers;
using HealthReligionModifiers = c6::combat::HealthReligionModifiers;
using Hero = c6::heroes::RosterHero;
class IInstance;
class IManager;
class InitializationParameters;
using Instance = c6::initialization::StartingUnit;
using Manager = c6::unit_lifetime::Manager;
using MovementModifiers = c6::movement::MovementModifiers;
using MovementNode = c6::unit_lifetime::MovementNode;
class MovementNodeArray;
class MovementObstacles;
using Religion = c6::religious_units::UnitReligion;
using RockBand = c6::culture_operations::RockBand;
using SightModifiers = c6::unit_sight::SightModifiers;
using Trade = c6::trade::Unit;
enum class DynamicParameters : int;
enum class TemplateType : int;
struct EspionageBonusList;
struct EspionageTimeReductionList;
struct InitiationYieldPopulationList;
}

namespace GameCore::Unit::Commands {
using ActivateGreatPerson = c6::great_people::ActivateGreatPerson;
using Airlift = c6::relocation_commands::Airlift;
using BaseHandler = c6::unit_commands::BaseHandler;
using BuildingProduction = c6::production_commands::BuildingProduction;
using Cancel = c6::unit_commands::Cancel;
using Command = c6::unit_commands::Command;
using CondemnHeretic = c6::religious_actions::CondemnHeretic;
using Delete = c6::dismissal_commands::Delete;
using DisperseClan = c6::unit_commands::DisperseClan;
using DistrictProduction = c6::production_commands::DistrictProduction;
using EnterFormation = c6::formation_commands::EnterFormation;
class ExecuteScript;
using ExitFormation = c6::formation_commands::ExitFormation;
using FormArmy = c6::formation_commands::FormArmy;
using FormCorps = c6::formation_commands::FormCorps;
using HarvestWonder = c6::production_commands::HarvestWonder;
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
using Jump = c6::relocation_commands::Jump;
class Manager;
class NameUnit;
using Paradrop = c6::relocation_commands::Paradrop;
class PetTheDog;
using PlunderTradeRoute = c6::trade_operations::PlunderTradeRoute;
using PriorityTarget = c6::unit_commands::PriorityTarget;
using ProjectProduction = c6::production_commands::ProjectProduction;
using Promote = c6::unit_commands::Promote;
using RaidClan = c6::unit_commands::RaidClan;
using Request = c6::unit_commands::Request;
using SpreadDissent = c6::religious_actions::SpreadDissent;
using Unlevy = c6::dismissal_commands::Unlevy;
using Upgrade = c6::unit_commands::Upgrade;
using Wake = c6::unit_commands::Wake;
using WonderProduction = c6::production_commands::WonderProduction;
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
using CondemnHeretic = c6::religious_actions::XP2CondemnHeretic;
using DistrictProduction = c6::production_commands::XP2DistrictProduction;
class NameUnit;
using PlunderTradeRoute = c6::trade_operations::XP2PlunderTradeRoute;
using Upgrade = c6::unit_commands::XP2Upgrade;
}

namespace GameCore::Unit::Movement {
class PlotEntryWithTurns;
struct PlotList {};
}

namespace GameCore::Unit::Operations {
using AirAttack = c6::ranged_operations::AirAttack;
using Alert = c6::rest_repair::Alert;
using AutomateExplore = c6::movement_operations::AutomateExplore;
using BaseHandler = c6::skip_turn::BaseHandler;
class BuildDistrict;
class BuildImprovement;
class BuildRoute;
using ClearContamination = c6::cleanup_orders::ClearContamination;
using CoastalRaid = c6::coastal_raid::CoastalRaid;
using ConvertBarbarians = c6::apostle_operations::ConvertBarbarians;
using Deploy = c6::deploy_operations::Deploy;
using DesignatePark = c6::culture_operations::DesignatePark;
using Disembark = c6::movement_operations::Disembark;
using Embark = c6::movement_operations::Embark;
using EvangelizeBelief = c6::apostle_operations::EvangelizeBelief;
class ExecuteScript;
using ExtractArtifact = c6::archaeology::ExtractArtifact;
using Fortify = c6::rest_repair::Fortify;
using FoundCity = c6::found_city::FoundCity;
using FoundReligion = c6::religious_units::FoundReligion;
using HarvestResource = c6::harvest::HarvestResource;
using Heal = c6::rest_repair::Heal;
using LaunchInquisition = c6::apostle_operations::LaunchInquisition;
using MakeTradeRoute = c6::trade_operations::MakeTradeRoute;
using Manager = c6::skip_turn::Manager;
using MoveTo = c6::skip_turn::MoveTo;
using MoveToUnit = c6::movement_operations::MoveToUnit;
using Node = c6::skip_turn::Node;
class Operation;
class OperationQueue;
using Pillage = c6::unit_pillage::Pillage;
using PillageRoute = c6::unit_pillage::PillageRoute;
using PlantForest = c6::builder::PlantForest;
class PreOperationState;
using RangeAttack = c6::ranged_operations::RangeAttack;
using ReBase = c6::teleport_operations::ReBase;
using ReligiousHeal = c6::religious_actions::ReligiousHeal;
class RemoveFeature;
using RemoveHeresy = c6::religious_units::RemoveHeresy;
class RemoveImprovement;
using Repair = c6::unit_pillage::Repair;
using RepairRoute = c6::unit_pillage::RepairRoute;
class Request;
using RestRepair = c6::rest_repair::RestRepair;
using Retrain = c6::cleanup_orders::Retrain;
using RouteTo = c6::movement_operations::RouteTo;
using SkipTurn = c6::skip_turn::SkipTurn;
using Sleep = c6::rest_repair::Sleep;
using SpreadReligion = c6::religious_units::SpreadReligion;
using SpyBaseHandler = c6::spy_operations::SpyBaseHandler;
using SpyCounterspy = c6::spy_operations::SpyCounterspy;
using SpyDisruptRocketry = c6::spy_operations::SpyDisruptRocketry;
using SpyGainSources = c6::spy_operations::SpyGainSources;
using SpyGreatWorkHeist = c6::spy_operations::SpyGreatWorkHeist;
using SpyListeningPost = c6::spy_operations::SpyListeningPost;
using SpyRecruitPartisans = c6::spy_operations::SpyRecruitPartisans;
using SpySabotageProduction = c6::spy_operations::SpySabotageProduction;
using SpySiphonFunds = c6::spy_operations::SpySiphonFunds;
using SpyStealTechBoost = c6::spy_operations::SpyStealTechBoost;
using SpyTravelNewCity = c6::spy_operations::SpyTravelNewCity;
class SpyZombify;
using SwapUnits = c6::movement_operations::SwapUnits;
using TeleportTo = c6::teleport_operations::TeleportTo;
using TeleportToCity = c6::teleport_operations::TeleportToCity;
using Upgrade = c6::unit_upgrade::Operation;
class WMDStrike;
using WaitFor = c6::movement_operations::WaitFor;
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
using SpyCounterspy = c6::spy_operations::xp1::SpyCounterspy;
using SpyDisruptRocketry = c6::spy_operations::xp1::SpyDisruptRocketry;
using SpyFabricateScandal = c6::spy_operations::xp1::SpyFabricateScandal;
using SpyFomentUnrest = c6::spy_operations::xp1::SpyFomentUnrest;
using SpyGainSources = c6::spy_operations::xp1::SpyGainSources;
using SpyGreatWorkHeist = c6::spy_operations::xp1::SpyGreatWorkHeist;
using SpyListeningPost = c6::spy_operations::xp1::SpyListeningPost;
using SpyNeutralizeGovernor = c6::spy_operations::xp1::SpyNeutralizeGovernor;
using SpyRecruitPartisans = c6::spy_operations::xp1::SpyRecruitPartisans;
using SpySabotageProduction = c6::spy_operations::xp1::SpySabotageProduction;
using SpySiphonFunds = c6::spy_operations::xp1::SpySiphonFunds;
using SpyStealTechBoost = c6::spy_operations::xp1::SpyStealTechBoost;
using SpyTravelNewCity = c6::spy_operations::xp1::SpyTravelNewCity;
using TeleportToCity = c6::teleport_operations::xp1::TeleportToCity;
}

namespace GameCore::Unit::Operations::XP2 {
using BuildImprovement = c6::builder::BuildImprovement;
using BuildImprovementAdjacent = c6::builder::BuildImprovementAdjacent;
using BuildRoute = c6::builder::BuildRoute;
using CoastalRaid = c6::coastal_raid::xp2::CoastalRaid;
using MakeTradeRoute = c6::trade_operations::XP2MakeTradeRoute;
class Pillage;
using RemoveFeature = c6::harvest::RemoveFeature;
using RemoveImprovement = c6::builder::RemoveImprovement;
class Repair;
class RestRepair;
using SpreadReligion = c6::religious_units::xp2::SpreadReligion;
using SpyBreachDam = c6::spy_operations::xp2::SpyBreachDam;
using TourismBomb = c6::culture_operations::TourismBomb;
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
using Manager = c6::unit_sight::Manager;
using PlotEntry = c6::unit_sight::PlotEntry;
}

namespace GameCore::Unit::Upgrade {
using Manager = c6::unit_upgrade::Manager;
}

namespace GameCore::UnitAbility::Reflection {
class Variants1;
}

namespace GameCore::UnitExperience::Reflection {
class Variants1;
struct Constants1;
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
using IDatabasePtr = Database::IDatabaseConnection1*;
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
using InstancePtr = std::shared_ptr<Instance>;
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
using Instance = c6::components::XP2Context;
}

namespace GameCore::XP2::Game {
using Instance = c6::components::XP2Game;
}

namespace GameCore::XP2::Map {
using Instance = c6::components::XP2Map;
}

namespace GameCore::XP2::Reporting::Notification {
class Manager;
}

namespace GameCore::XP2::Unit::Commands {
using Manager = c6::unit_commands::Manager;
}

namespace GameCore::YieldMonitor {
using Instance = c6::yield_monitor::Instance;
}

namespace GameEffects::Memory {
template<class> class Allocator;
}

namespace GameEffects {
using ArgumentDefinition = c6::modifiers::ArgumentDefinition;
using ArgumentFunction = c6::modifiers::ArgumentFunction;
using ArgumentProcessor = c6::modifiers::ArgumentProcessor;
using AttachModifierResult = c6::modifiers::AttachModifierResult;
class CollectionParameters;
using CombatProposals = c6::combat::CombatProposals;
class CreateRequirementResult;
using DatabaseUtility = c6::modifiers::DatabaseUtility;
using DatabaseWriter = c6::modifiers::DatabaseWriter;
class EffectParameters;
using IAllianceInterface = c6::modifiers::events::IAllianceInterface;
using IBeliefInterface = c6::modifiers::events::IBeliefInterface;
using ICityInterface = c6::modifiers::events::ICityInterface;
using ICombatResultsInterface = c6::modifiers::events::ICombatResultsInterface;
using IDistrictInterface = c6::modifiers::events::IDistrictInterface;
using IEmergencyInterface = c6::modifiers::events::IEmergencyInterface;
using IGameInterface = c6::modifiers::events::IGameInterface;
using IGovernorInterface = c6::modifiers::events::IGovernorInterface;
class IImprovementInterface;
class IModifier;
class IModifierCollection;
class IModifierCollectionFactory;
class IModifierDefinition;
class IModifierEffect;
class IModifierEffectFactory;
class IModifierFactory;
class IModifierObject;
using IPlayerInterface = c6::modifiers::events::IPlayerInterface;
using IPlotInterface = c6::modifiers::events::IPlotInterface;
using IPlotYieldsInterface = c6::modifiers::events::IPlotYieldsInterface;
using IProposedCombatInterface = c6::modifiers::events::IProposedCombatInterface;
using IRandomInterface = c6::modifiers::events::IRandomInterface;
using IReligionInterface = c6::modifiers::events::IReligionInterface;
class IRequirement;
class IRequirementDefinition;
class IRequirementFactory;
class IRequirementSet;
class IRequirementSetDefinition;
class IRequirementSetFactory;
using ITeamInterface = c6::modifiers::events::ITeamInterface;
using ITradeRouteInterface = c6::modifiers::events::ITradeRouteInterface;
using IUnitDeathInterface = c6::modifiers::events::IUnitDeathInterface;
using IUnitInterface = c6::modifiers::events::IUnitInterface;
using ImprovementReference = c6::modifiers::events::ImprovementReference;
using Instance = c6::modifiers::Instance;
using MetaDataProvider = c6::modifiers::MetaDataProvider;
using ModifierLibrary = c6::modifiers::ModifierLibrary;
using ModifierSystem = c6::modifiers::ModifierSystem;
using ObjectPool = c6::modifiers::ObjectPool;
class PlotGoodyHutReference;
using PlotYieldData = c6::plot_yield::PlotYieldData;
using PlotYields = c6::found_city::PlotYieldBindings;
using ProposedCombat = c6::combat::StrengthProposal;
using RequirementLibrary = c6::modifiers::RequirementLibrary;
class RequirementParameters;
class RequirementSetParameters;
using RequirementSystem = c6::modifiers::RequirementSystem;
using SimpleModifierDefinition = c6::modifiers::SimpleModifierDefinition;
using SimpleRequirementDefinition = c6::requirements::Definition;
using SimpleRequirementSetDefinition = c6::requirements::SetDefinition;
using TextProvider = c6::modifiers::TextProvider;
class UnitGoodyHutReference;
using Validation = c6::initialization::UnitValidation;
enum class AttachModifierResultCode : int;
enum class CitySubType : int;
enum class CreateRequirementResultCode : int;
enum class DistrictSubType : int;
enum class GameSubType : int;
enum class GovernorSubType : int;
enum class PlayerSubType : int;
using RequirementState = c6::requirements::State;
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
struct ArgumentNumeric {};
using ArgumentString = std::string;
struct Arguments;
using BeliefReference = std::tuple<GameCore::BeliefTypes, std::tuple<GameCore::PlayerTypes, GameCore::ReligionTypes>>;
using CityReference = GameCore::City::Instance*;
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
struct PlayerReference {};
using PlotIndex = int;
struct PlotReference {};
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
struct UnitReference {};
template<class, class> class AutoRegister;
template<class> class Registry;
}

namespace GameEffects::Collections {
class AllArtifactExtractions;
class AllCapitalCities;
class AllCapturedCities;
using AllCities = c6::modifiers::collections::AllCities;
using AllDistricts = c6::modifiers::collections::AllDistricts;
using AllPlayers = c6::modifiers::collections::AllPlayers;
class AllPlotYields;
class AllTeams;
class AllUnitDeaths;
using AllUnits = c6::modifiers::collections::AllUnits;
using AllianceCities = c6::modifiers::collections::AllianceCities;
using AllianceCombats = c6::modifiers::collections::AllianceCombats;
using AllianceDistricts = c6::modifiers::collections::AllianceDistricts;
using AlliancePlayers = c6::modifiers::collections::AlliancePlayers;
using AllianceTradeRoutes = c6::modifiers::collections::AllianceTradeRoutes;
using AllianceTrainedUnits = c6::modifiers::collections::AllianceTrainedUnits;
using AllianceUnits = c6::modifiers::collections::AllianceUnits;
using CityDistricts = c6::modifiers::collections::CityDistricts;
using CityPlotYields = c6::found_city::CityPlotYields;
using CityTrainedUnits = c6::modifiers::collections::CityTrainedUnits;
class CombatResults;
using EmergencyCapitalCities = c6::modifiers::collections::EmergencyCapitalCities;
using EmergencyCities = c6::modifiers::collections::EmergencyCities;
using EmergencyCombats = c6::modifiers::collections::EmergencyCombats;
using EmergencyDistricts = c6::modifiers::collections::EmergencyDistricts;
using EmergencyPlayers = c6::modifiers::collections::EmergencyPlayers;
using EmergencyTradeRoutes = c6::modifiers::collections::EmergencyTradeRoutes;
using EmergencyUnits = c6::modifiers::collections::EmergencyUnits;
using MajorOpposingPlayers = c6::modifiers::collections::MajorOpposingPlayers;
class MajorOpposingTeams;
using MajorPlayers = c6::modifiers::collections::MajorPlayers;
using MajorTeams = c6::modifiers::collections::MajorTeams;
using Owner = c6::modifiers::Owner;
using OwnerCity = c6::modifiers::collections::OwnerCity;
class OwnerPlayer;
class OwnerUnit;
using PlayerAlliances = c6::modifiers::collections::PlayerAlliances;
using PlayerBuiltCities = c6::modifiers::collections::PlayerBuiltCities;
using PlayerCapitalCity = c6::modifiers::collections::PlayerCapitalCity;
class PlayerCapturedCities;
using PlayerCities = c6::modifiers::collections::PlayerCities;
using PlayerCityStateUnits = c6::modifiers::collections::PlayerCityStateUnits;
using PlayerCombat = c6::modifiers::collections::PlayerCombat;
using PlayerDistricts = c6::modifiers::collections::PlayerDistricts;
using PlayerGovernors = c6::modifiers::collections::PlayerGovernors;
class PlayerImprovements;
using PlayerPlotYields = c6::found_city::PlayerPlotYields;
using PlayerTrainedUnits = c6::modifiers::collections::PlayerTrainedUnits;
class PlayerUnitCombatResults;
using PlayerUnits = c6::modifiers::collections::PlayerUnits;
using SimpleCollection = c6::modifiers::SimpleCollection;
using SinglePlotYields = c6::found_city::SinglePlotYields;
class TeamCapitalCities;
class TeamCapturedCities;
class TeamCities;
class TeamDistricts;
using TeamPlayers = c6::modifiers::collections::TeamPlayers;
class TeamUnits;
using UnitCombat = c6::modifiers::collections::UnitCombat;
using UnitNearestOwnerCity = c6::modifiers::collections::UnitNearestOwnerCity;
}

namespace GameEffects::Effects {
class ActivateVolcanoes;
class AddBelief;
using AddCultureBombTrigger = c6::civics::AddCultureBombTrigger;
using AddDiploActionOverride = c6::diplomacy::AddDiploActionOverride;
using AddDiploCombatModifier = c6::diplomacy::AddDiploCombatModifier;
using AddDiploMovementModifier = c6::diplomacy::AddDiploMovementModifier;
using AddDiploVisibility = c6::diplomacy::AddDiploVisibility;
using AddDiploYieldModifier = c6::diplomacy::AddDiploYieldModifier;
using AddExpendedGreatPersonTiles = c6::great_people::AddExpendedGreatPersonTiles;
using AddFavor = c6::congress::AddFavor;
using AddMountainPortal = c6::movement::AddMountainPortal;
using AddPlayerBeliefYield = c6::religion_effects::AddPlayerBeliefYield;
using AddPlayerProjectAvailability = c6::player_effects::AddPlayerProjectAvailability;
using AddReligiousBeliefYield = c6::religion_effects::AddReligiousBeliefYield;
using AddReligiousBuilding = c6::religion_effects::AddReligiousBuilding;
using AddReligiousBuildingMultiplier = c6::religion_effects::AddReligiousBuildingMultiplier;
using AddReligiousUnit = c6::religion_effects::AddReligiousUnit;
using AddSequesteredCarbon = c6::modifiers::AddSequesteredCarbon;
class AddUpgradeMilitaryFormationOnCityConquest;
class AdjustAccumulatingBonus;
class AdjustActiveBuildingProduction;
using AdjustAddAmenityPerAdjacentLuxury = c6::growth_effects::AdjustAddAmenityPerAdjacentLuxury;
using AdjustAdditionalPillaging = c6::player_effects::AdjustAdditionalPillaging;
using AdjustAdjacentCityRiverBuildingProduction = c6::production_modifiers::AdjustAdjacentCityRiverBuildingProduction;
using AdjustAdjacentCityRiverDistrictProduction = c6::production_modifiers::AdjustAdjacentCityRiverDistrictProduction;
using AdjustAdjacentLevyCombatBonus = c6::combat::AdjustAdjacentLevyCombatBonus;
using AdjustAllBuildingProductionModifier = c6::production_modifiers::AdjustAllBuildingProductionModifier;
using AdjustAllBuildingsPurchaseCost = c6::purchase_effects::AdjustAllBuildingsPurchaseCost;
using AdjustAllDistrictProductionModifier = c6::production_modifiers::AdjustAllDistrictProductionModifier;
using AdjustAllDistrictsProduction = c6::production_modifiers::AdjustAllDistrictsProduction;
using AdjustAllDistrictsPurchaseCost = c6::purchase_effects::AdjustAllDistrictsPurchaseCost;
using AdjustAllGreatWorksTourismModifier = c6::tourism::AdjustAllGreatWorksTourismModifier;
using AdjustAllGreatWorksYieldsModifier = c6::tourism::AdjustAllGreatWorksYieldsModifier;
using AdjustAllProjectsProduction = c6::production_modifiers::AdjustAllProjectsProduction;
using AdjustAllUnitProductionModifier = c6::production_modifiers::AdjustAllUnitProductionModifier;
using AdjustAllUnitsPurchaseCost = c6::purchase_effects::AdjustAllUnitsPurchaseCost;
using AdjustAlliancePlayerStrengthModifier = c6::combat::AdjustAlliancePlayerStrengthModifier;
using AdjustAnyoneCondemnsFavor = c6::religious_actions::AdjustAnyoneCondemnsFavor;
class AdjustAnyonePlunderFavor;
class AdjustAnyoneTradeToFavor;
using AdjustAttackerStrengthModifier = c6::combat::AdjustAttackerStrengthModifier;
using AdjustAutoThemedBuildingsWithXSlots = c6::tourism::AdjustAutoThemedBuildingsWithXSlots;
using AdjustBannedDiplomaticActions = c6::diplomacy::AdjustBannedDiplomaticActions;
using AdjustBannedDiplomaticActionsSpecificCivilization = c6::diplomacy::AdjustBannedDiplomaticActionsSpecificCivilization;
using AdjustBlockEntryUnitType = c6::diplomacy::AdjustBlockEntryUnitType;
class AdjustBonusRate;
using AdjustBoostAllSpies = c6::spy_operations::AdjustBoostAllSpies;
using AdjustBorderExpansion = c6::found_city::AdjustBorderExpansion;
using AdjustBuildingHousing = c6::growth_effects::AdjustBuildingHousing;
using AdjustBuildingProduction = c6::production_modifiers::AdjustBuildingProduction;
using AdjustBuildingPurchaseCost = c6::purchase_effects::AdjustBuildingPurchaseCost;
using AdjustBuildingSpreadCharges = c6::religion_effects::AdjustBuildingSpreadCharges;
using AdjustBuildingYieldChange = c6::yield_effects::AdjustBuildingYieldChange;
using AdjustBuildingYieldModifier = c6::yield_effects::AdjustBuildingYieldModifier;
using AdjustBuildingYieldModifiersForDistrict = c6::yield_effects::AdjustBuildingYieldModifiersForDistrict;
using AdjustCO2GenerationReduction = c6::player_effects::AdjustCO2GenerationReduction;
using AdjustCanFaithPurchaseDistricts = c6::governors::AdjustCanFaithPurchaseDistricts;
using AdjustChangeResourcePowerProvidedGovernor = c6::governors::AdjustChangeResourcePowerProvidedGovernor;
using AdjustCitiesFreshWaterBonus = c6::growth_effects::AdjustCitiesFreshWaterBonus;
using AdjustCitiesUrbanDefenses = c6::city_combat::AdjustCitiesUrbanDefenses;
using AdjustCityAirDefenseBonus = c6::city_combat::AdjustCityAirDefenseBonus;
using AdjustCityAllMilitaryUnitsProduction = c6::production_modifiers::AdjustCityAllMilitaryUnitsProduction;
using AdjustCityAllYieldsChange = c6::yield_effects::AdjustCityAllYieldsChange;
using AdjustCityAllowedImprovement = c6::plot_effects::AdjustCityAllowedImprovement;
using AdjustCityAllowedIncomingRegionalStacking = c6::yield_effects::AdjustCityAllowedIncomingRegionalStacking;
using AdjustCityAlwaysLoyal = c6::identity::AdjustCityAlwaysLoyal;
using AdjustCityAmenitiesFromCityStates = c6::growth_effects::AdjustCityAmenitiesFromCityStates;
using AdjustCityAmenitiesFromGovernors = c6::governors::AdjustCityAmenitiesFromGovernors;
using AdjustCityAmenitiesFromGreatPeople = c6::growth_effects::AdjustCityAmenitiesFromGreatPeople;
using AdjustCityAmenitiesFromReligion = c6::growth_effects::AdjustCityAmenitiesFromReligion;
using AdjustCityAppeal = c6::appeal::AdjustCityAppeal;
using AdjustCityAttacksPerTurn = c6::city_combat::AdjustCityAttacksPerTurn;
using AdjustCityCanPurchaseDistricts = c6::governors::AdjustCityCanPurchaseDistricts;
using AdjustCityCombatBonus = c6::city_combat::AdjustCityCombatBonus;
using AdjustCityCorpsArmyProduction = c6::production_modifiers::AdjustCityCorpsArmyProduction;
using AdjustCityEntertainment = c6::growth_effects::AdjustCityEntertainment;
using AdjustCityEntertainmentFromWonderAdjacentNextToLake = c6::growth_effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake;
using AdjustCityExtraAccumulate = c6::resource_effects::AdjustCityExtraAccumulate;
using AdjustCityExtraAccumulateForStrategicDiversity = c6::resource_effects::AdjustCityExtraAccumulateForStrategicDiversity;
using AdjustCityExtraAccumulateSpecificResource = c6::resource_effects::AdjustCityExtraAccumulateSpecificResource;
using AdjustCityExtraAmenityForLuxuryDiversity = c6::resource_effects::AdjustCityExtraAmenityForLuxuryDiversity;
using AdjustCityExtraDistricts = c6::production_modifiers::AdjustCityExtraDistricts;
using AdjustCityFreePower = c6::growth_effects::AdjustCityFreePower;
using AdjustCityFriendlyCombatBonus = c6::city_combat::AdjustCityFriendlyCombatBonus;
using AdjustCityGoldFromCitizens = c6::purchase_effects::AdjustCityGoldFromCitizens;
using AdjustCityGreatPersonPointsModifier = c6::great_people::AdjustCityGreatPersonPointsModifier;
using AdjustCityGreatWorkYield = c6::tourism::AdjustCityGreatWorkYield;
using AdjustCityGreenEnergyTourism = c6::tourism::AdjustCityGreenEnergyTourism;
using AdjustCityGrowth = c6::growth_effects::AdjustCityGrowth;
using AdjustCityHappinessGreatPerson = c6::great_people::AdjustCityHappinessGreatPerson;
using AdjustCityHappinessYield = c6::growth_effects::AdjustCityHappinessYield;
using AdjustCityHitPoints = c6::city_combat::AdjustCityHitPoints;
using AdjustCityHousingFromGreatPeople = c6::growth_effects::AdjustCityHousingFromGreatPeople;
using AdjustCityHousingFromGreatWorks = c6::growth_effects::AdjustCityHousingFromGreatWorks;
using AdjustCityHousingPerDistrict = c6::growth_effects::AdjustCityHousingPerDistrict;
using AdjustCityIdentityPerCitizen = c6::identity::AdjustCityIdentityPerCitizen;
using AdjustCityIdentityPerTurn = c6::identity::AdjustCityIdentityPerTurn;
using AdjustCityIdentityPressure = c6::identity::AdjustCityIdentityPressure;
using AdjustCityIdentityPressureFromAges = c6::identity::AdjustCityIdentityPressureFromAges;
class AdjustCityIgnoreStrategicResourceRequirements;
using AdjustCityImprovementTourism = c6::tourism::AdjustCityImprovementTourism;
using AdjustCityInnerDefense = c6::city_combat::AdjustCityInnerDefense;
using AdjustCityNationalParkTourism = c6::tourism::AdjustCityNationalParkTourism;
using AdjustCityOuterDefense = c6::city_combat::AdjustCityOuterDefense;
using AdjustCityPopulation = c6::village::AdjustCityPopulation;
using AdjustCityPopulationCreateUnit = c6::growth_effects::AdjustCityPopulationCreateUnit;
using AdjustCityPreventBypassOuterDefenses = c6::city_combat::AdjustCityPreventBypassOuterDefenses;
using AdjustCityPreventMeleeAttackOuterDefenses = c6::city_combat::AdjustCityPreventMeleeAttackOuterDefenses;
using AdjustCityProductionBuilding = c6::production_modifiers::AdjustCityProductionBuilding;
using AdjustCityProductionDistrict = c6::production_modifiers::AdjustCityProductionDistrict;
using AdjustCityProductionUnit = c6::production_modifiers::AdjustCityProductionUnit;
class AdjustCityProperty;
using AdjustCityRangedStrike = c6::city_combat::AdjustCityRangedStrike;
using AdjustCityReligionExtraPromotions = c6::religion_effects::AdjustCityReligionExtraPromotions;
using AdjustCityReligionIgnoreCombat = c6::religious_actions::AdjustCityReligionIgnoreCombat;
using AdjustCityReligionIgnorePressure = c6::religion_effects::AdjustCityReligionIgnorePressure;
using AdjustCityReligionOnCapture = c6::found_city::AdjustCityReligionOnCapture;
using AdjustCityReligionPressure = c6::religion_effects::AdjustCityReligionPressure;
using AdjustCityReligiousCombatBonus = c6::religious_actions::AdjustCityReligiousCombatBonus;
using AdjustCityReligiousHeal = c6::combat::AdjustCityReligiousHeal;
using AdjustCityRequiredPower = c6::growth_effects::AdjustCityRequiredPower;
using AdjustCityResourceHarvestBonus = c6::resource_effects::AdjustCityResourceHarvestBonus;
using AdjustCitySettlerConsumePop = c6::growth_effects::AdjustCitySettlerConsumePop;
using AdjustCitySiegeProtection = c6::city_combat::AdjustCitySiegeProtection;
using AdjustCitySpyBonus = c6::spy_operations::AdjustCitySpyBonus;
using AdjustCityStateTradeRouteDistrictYield = c6::trade_effects::AdjustCityStateTradeRouteDistrictYield;
using AdjustCityStateTradeRouteFlatYield = c6::trade_effects::AdjustCityStateTradeRouteFlatYield;
using AdjustCityStrategicResourceRequirementModifier = c6::production_modifiers::AdjustCityStrategicResourceRequirementModifier;
using AdjustCityTourism = c6::tourism::AdjustCityTourism;
using AdjustCityTourismLateEras = c6::tourism::AdjustCityTourismLateEras;
using AdjustCityTourismPerFeature = c6::tourism::AdjustCityTourismPerFeature;
using AdjustCityTradeRouteYieldForDomestic = c6::trade_effects::AdjustCityTradeRouteYieldForDomestic;
using AdjustCityTradeRouteYieldForInternational = c6::trade_effects::AdjustCityTradeRouteYieldForInternational;
using AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational = c6::trade_effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational;
using AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic = c6::trade_effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic;
using AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational = c6::trade_effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational;
using AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic = c6::trade_effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic;
using AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational = c6::trade_effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational;
using AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational = c6::trade_effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational;
using AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational = c6::trade_effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational;
using AdjustCityYieldChange = c6::yield_effects::AdjustCityYieldChange;
using AdjustCityYieldFromForeignTradeRoutesPassingThrough = c6::trade_effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough;
using AdjustCityYieldFromPoweredBuilding = c6::yield_effects::AdjustCityYieldFromPoweredBuilding;
using AdjustCityYieldModifier = c6::governors::AdjustCityYieldModifier;
using AdjustCityYieldModifierFromFaith = c6::yield_effects::AdjustCityYieldModifierFromFaith;
using AdjustCityYieldModifierPerGovernorTitle = c6::governors::AdjustCityYieldModifierPerGovernorTitle;
using AdjustCityYieldPerDistrict = c6::yield_effects::AdjustCityYieldPerDistrict;
using AdjustCityYieldPerFlood = c6::plot_effects::AdjustCityYieldPerFlood;
using AdjustCityYieldPerMajorTradePartner = c6::trade_effects::AdjustCityYieldPerMajorTradePartner;
using AdjustCityYieldPerPopulation = c6::yield_effects::AdjustCityYieldPerPopulation;
using AdjustCityYieldPerTerrainClassCities = c6::yield_effects::AdjustCityYieldPerTerrainClassCities;
using AdjustCityYieldPerTerrainClassCitiesImprovement = c6::plot_effects::AdjustCityYieldPerTerrainClassCitiesImprovement;
using AdjustCityYieldPerTerrainType = c6::yield_effects::AdjustCityYieldPerTerrainType;
using AdjustCivicBoost = c6::research_effects::AdjustCivicBoost;
using AdjustCondemnProhibited = c6::religious_actions::AdjustCondemnProhibited;
using AdjustCorpsArmyModifiedStrength = c6::unit_progression::AdjustCorpsArmyModifiedStrength;
using AdjustCorpsArmyPrereq = c6::unit_progression::AdjustCorpsArmyPrereq;
class AdjustCultureBombConvertsCity;
using AdjustDefenderStrengthModifier = c6::combat::AdjustDefenderStrengthModifier;
class AdjustDiplomaticActionPreference;
using AdjustDisableHealing = c6::combat::AdjustDisableHealing;
using AdjustDisableInfluence = c6::influence::AdjustDisableInfluence;
class AdjustDisablePatronage;
using AdjustDisableSettling = c6::found_city::AdjustDisableSettling;
using AdjustDistrictAddNavalUnit = c6::player_effects::AdjustDistrictAddNavalUnit;
using AdjustDistrictAdjacentNaturalWonderProduction = c6::production_modifiers::AdjustDistrictAdjacentNaturalWonderProduction;
using AdjustDistrictAirSlots = c6::player_effects::AdjustDistrictAirSlots;
using AdjustDistrictAmenity = c6::growth_effects::AdjustDistrictAmenity;
using AdjustDistrictAttackRange = c6::city_combat::AdjustDistrictAttackRange;
using AdjustDistrictBaseYieldChange = c6::yield_effects::AdjustDistrictBaseYieldChange;
using AdjustDistrictBuildingProduction = c6::production_modifiers::AdjustDistrictBuildingProduction;
using AdjustDistrictExtraEntertainment = c6::growth_effects::AdjustDistrictExtraEntertainment;
using AdjustDistrictExtraRegionalEntertainment = c6::growth_effects::AdjustDistrictExtraRegionalEntertainment;
using AdjustDistrictExtraRegionalRange = c6::growth_effects::AdjustDistrictExtraRegionalRange;
using AdjustDistrictExtraRegionalYield = c6::yield_effects::AdjustDistrictExtraRegionalYield;
using AdjustDistrictGreatPersonPoints = c6::great_people::AdjustDistrictGreatPersonPoints;
using AdjustDistrictHousing = c6::growth_effects::AdjustDistrictHousing;
using AdjustDistrictPrereq = c6::production_modifiers::AdjustDistrictPrereq;
using AdjustDistrictProduction = c6::production_modifiers::AdjustDistrictProduction;
class AdjustDistrictProperty;
using AdjustDistrictTourismAdjacencyYieldModifier = c6::tourism::AdjustDistrictTourismAdjacencyYieldModifier;
using AdjustDistrictTourismChange = c6::tourism::AdjustDistrictTourismChange;
using AdjustDistrictWithinOneHexEspionageDefenseBonus = c6::spy_operations::AdjustDistrictWithinOneHexEspionageDefenseBonus;
using AdjustDistrictYieldBasedOnAdjacencyBonus = c6::yield_effects::AdjustDistrictYieldBasedOnAdjacencyBonus;
using AdjustDistrictYieldBasedOnAppeal = c6::yield_effects::AdjustDistrictYieldBasedOnAppeal;
using AdjustDistrictYieldChange = c6::yield_effects::AdjustDistrictYieldChange;
using AdjustDistrictYieldModifier = c6::yield_effects::AdjustDistrictYieldModifier;
using AdjustDuplicateFirstInfluenceToken = c6::influence::AdjustDuplicateFirstInfluenceToken;
using AdjustDuplicateInfluenceTokenWhenRivalGovernment = c6::influence::AdjustDuplicateInfluenceTokenWhenRivalGovernment;
using AdjustDuplicateInfluenceTokenWhenSameReligion = c6::influence::AdjustDuplicateInfluenceTokenWhenSameReligion;
using AdjustDuplicateInfluenceTokenWhenTradeRouteTo = c6::influence::AdjustDuplicateInfluenceTokenWhenTradeRouteTo;
using AdjustEmbarkedUnitMovement = c6::movement::AdjustEmbarkedUnitMovement;
using AdjustEscapeBoost = c6::spy_operations::AdjustEscapeBoost;
using AdjustExtraAccumaltionTerrainModifier = c6::resource_effects::AdjustExtraAccumaltionTerrainModifier;
using AdjustExtraGreatWorkSlots = c6::tourism::AdjustExtraGreatWorkSlots;
using AdjustExtraHealGovernor = c6::governors::AdjustExtraHealGovernor;
using AdjustExtraStartingPopulationOffHomeContinent = c6::growth_effects::AdjustExtraStartingPopulationOffHomeContinent;
using AdjustExtraUnitCopy = c6::production_modifiers::AdjustExtraUnitCopy;
using AdjustExtraUnitCopyTag = c6::production_modifiers::AdjustExtraUnitCopyTag;
using AdjustFaithPeacefulReligionFounders = c6::religion_effects::AdjustFaithPeacefulReligionFounders;
using AdjustFeatureAppealModifier = c6::appeal::AdjustFeatureAppealModifier;
using AdjustFeatureNoImprovementAppealGovernor = c6::governors::AdjustFeatureNoImprovementAppealGovernor;
using AdjustFeaturePrereq = c6::player_effects::AdjustFeaturePrereq;
using AdjustFlatBonus = c6::player_effects::AdjustFlatBonus;
using AdjustFollowerYieldModifier = c6::yield_effects::AdjustFollowerYieldModifier;
using AdjustForbidLandRoute = c6::trade_effects::AdjustForbidLandRoute;
using AdjustFreeCivicBoostFirstTradingPostEachCiv = c6::trade_effects::AdjustFreeCivicBoostFirstTradingPostEachCiv;
using AdjustFreeCivicBoostWonderEra = c6::research_effects::AdjustFreeCivicBoostWonderEra;
using AdjustFreeTechBoostFirstTradingPostEachCiv = c6::trade_effects::AdjustFreeTechBoostFirstTradingPostEachCiv;
using AdjustFreeTechBoostWonderEra = c6::research_effects::AdjustFreeTechBoostWonderEra;
using AdjustGainsAllFollowerBeliefs = c6::religion_effects::AdjustGainsAllFollowerBeliefs;
using AdjustGainsFounderBeliefMajorityReligion = c6::religion_effects::AdjustGainsFounderBeliefMajorityReligion;
class AdjustGameProperty;
class AdjustGameRealismSetting;
class AdjustGlobalWMDStockpile;
using AdjustGoldDispersal = c6::AdjustGoldDispersal;
using AdjustGovernmentSlotType = c6::policies::AdjustGovernmentSlotType;
using AdjustGovernmentSlotTypeGrantFavor = c6::congress::AdjustGovernmentSlotTypeGrantFavor;
using AdjustGovernmentSlots = c6::policies::AdjustGovernmentSlots;
using AdjustGovernorAlliancePoints = c6::governors::AdjustGovernorAlliancePoints;
using AdjustGovernorGrievenceScore = c6::governors::AdjustGovernorGrievenceScore;
using AdjustGovernorIdentityPressure = c6::governors::AdjustGovernorIdentityPressure;
class AdjustGovernorUseFavor;
using AdjustGreatPersonGuarantee = c6::great_people::AdjustGreatPersonGuarantee;
using AdjustGreatPersonPatronageDiscountPercent = c6::great_people::AdjustGreatPersonPatronageDiscountPercent;
using AdjustGreatPersonPointPercent = c6::great_people::AdjustGreatPersonPointPercent;
using AdjustGreatPersonPoints = c6::great_people::AdjustGreatPersonPoints;
using AdjustGreatPersonPointsRefundPercent = c6::great_people::AdjustGreatPersonPointsRefundPercent;
using AdjustGreatWorkObjectNoTourism = c6::tourism::AdjustGreatWorkObjectNoTourism;
using AdjustGreatWorkObjectTourismModifier = c6::tourism::AdjustGreatWorkObjectTourismModifier;
using AdjustGrievanceDecay = c6::diplomacy::AdjustGrievanceDecay;
using AdjustGrievanceGeneration = c6::diplomacy::AdjustGrievanceGeneration;
class AdjustHealCharges;
using AdjustIdentityPerTurnFromNearbyGreatWorks = c6::identity::AdjustIdentityPerTurnFromNearbyGreatWorks;
using AdjustIdentityPerTurnFromNearbyWonders = c6::identity::AdjustIdentityPerTurnFromNearbyWonders;
using AdjustIgnoreIdentityPressure = c6::governors::AdjustIgnoreIdentityPressure;
using AdjustImprovementAmenity = c6::growth_effects::AdjustImprovementAmenity;
using AdjustImprovementGoodyHut = c6::player_effects::AdjustImprovementGoodyHut;
using AdjustImprovementHousing = c6::growth_effects::AdjustImprovementHousing;
using AdjustImprovementProperty = c6::plot_effects::AdjustImprovementProperty;
using AdjustImprovementValidTerrain = c6::plot_effects::AdjustImprovementValidTerrain;
using AdjustInfluencePointsPerTurn = c6::influence::AdjustInfluencePointsPerTurn;
using AdjustInquisitionStartCharges = c6::apostle_operations::AdjustInquisitionStartCharges;
using AdjustLoyaltyFromGreatWorksCitizenModifier = c6::identity::AdjustLoyaltyFromGreatWorksCitizenModifier;
using AdjustModifiedFreePowerInCity = c6::growth_effects::AdjustModifiedFreePowerInCity;
using AdjustMostAdvancedStrategicResourceCount = c6::village::AdjustMostAdvancedStrategicResourceCount;
using AdjustMultiplyTreasury = c6::AdjustMultiplyTreasury;
using AdjustNaturalWonderAmenity = c6::growth_effects::AdjustNaturalWonderAmenity;
class AdjustNeutralizeIndefinitely;
using AdjustNoFreshWaterHousing = c6::growth_effects::AdjustNoFreshWaterHousing;
using AdjustNoGreatPersonPoints = c6::great_people::AdjustNoGreatPersonPoints;
using AdjustNumUnitsSupported = c6::combat::AdjustNumUnitsSupported;
using AdjustNumberAlliesCombatBonus = c6::combat::AdjustNumberAlliesCombatBonus;
using AdjustPlayerAddChopYield = c6::player_effects::AdjustPlayerAddChopYield;
using AdjustPlayerAllAlliancesProvideSharedVis = c6::visibility::AdjustPlayerAllAlliancesProvideSharedVis;
using AdjustPlayerAllianceFavorMultiplier = c6::congress::AdjustPlayerAllianceFavorMultiplier;
using AdjustPlayerAlliancePointsForCommonEnemyModifier = c6::diplomacy::AdjustPlayerAlliancePointsForCommonEnemyModifier;
using AdjustPlayerAlliancePointsForModifier = c6::diplomacy::AdjustPlayerAlliancePointsForModifier;
using AdjustPlayerAlliancePointsForTradeModifier = c6::diplomacy::AdjustPlayerAlliancePointsForTradeModifier;
using AdjustPlayerAlliedWarWarmongerDiscount = c6::diplomacy::AdjustPlayerAlliedWarWarmongerDiscount;
using AdjustPlayerAlwaysAllowCommemorationQuestCount = c6::quests::AdjustPlayerAlwaysAllowCommemorationQuestCount;
using AdjustPlayerAlwaysFullReligiousTourism = c6::tourism::AdjustPlayerAlwaysFullReligiousTourism;
using AdjustPlayerAlwaysLoyalCoastalHomeContinent = c6::identity::AdjustPlayerAlwaysLoyalCoastalHomeContinent;
using AdjustPlayerAutoThemedBuilding = c6::tourism::AdjustPlayerAutoThemedBuilding;
using AdjustPlayerBanChop = c6::player_effects::AdjustPlayerBanChop;
using AdjustPlayerBanCityProduction = c6::production_modifiers::AdjustPlayerBanCityProduction;
class AdjustPlayerBanPolicy;
using AdjustPlayerBanResource = c6::resource_effects::AdjustPlayerBanResource;
class AdjustPlayerBanUnitProductionYield;
using AdjustPlayerBidCostModifier = c6::congress::AdjustPlayerBidCostModifier;
using AdjustPlayerBuffUnitProductionYield = c6::production_modifiers::AdjustPlayerBuffUnitProductionYield;
using AdjustPlayerBuildingFavor = c6::congress::AdjustPlayerBuildingFavor;
using AdjustPlayerCapital = c6::player_effects::AdjustPlayerCapital;
using AdjustPlayerCityTiles = c6::player_effects::AdjustPlayerCityTiles;
using AdjustPlayerCounterSpyYieldAwardPerLevel = c6::spy_operations::AdjustPlayerCounterSpyYieldAwardPerLevel;
using AdjustPlayerCulturalIdentityPressureRadiusFromCapital = c6::identity::AdjustPlayerCulturalIdentityPressureRadiusFromCapital;
using AdjustPlayerDiplomaticVP = c6::congress::AdjustPlayerDiplomaticVP;
using AdjustPlayerEmbarkUnitPass = c6::player_effects::AdjustPlayerEmbarkUnitPass;
using AdjustPlayerEmergencyFavorModifier = c6::congress::AdjustPlayerEmergencyFavorModifier;
using AdjustPlayerEnforceBorders = c6::diplomacy::AdjustPlayerEnforceBorders;
class AdjustPlayerEraScore;
using AdjustPlayerEraScorePerAerodromeBuildingConstructed = c6::eras::AdjustPlayerEraScorePerAerodromeBuildingConstructed;
using AdjustPlayerEraScorePerArmyKilled = c6::eras::AdjustPlayerEraScorePerArmyKilled;
using AdjustPlayerEraScorePerArtifactExtracted = c6::eras::AdjustPlayerEraScorePerArtifactExtracted;
using AdjustPlayerEraScorePerCityReligionConversion = c6::eras::AdjustPlayerEraScorePerCityReligionConversion;
using AdjustPlayerEraScorePerCivicBoost = c6::eras::AdjustPlayerEraScorePerCivicBoost;
using AdjustPlayerEraScorePerContinentDiscovered = c6::eras::AdjustPlayerEraScorePerContinentDiscovered;
using AdjustPlayerEraScorePerCorpsKilled = c6::eras::AdjustPlayerEraScorePerCorpsKilled;
using AdjustPlayerEraScorePerCultureBuildingConstructed = c6::eras::AdjustPlayerEraScorePerCultureBuildingConstructed;
using AdjustPlayerEraScorePerCurrentCivic = c6::eras::AdjustPlayerEraScorePerCurrentCivic;
using AdjustPlayerEraScorePerCurrentTech = c6::eras::AdjustPlayerEraScorePerCurrentTech;
using AdjustPlayerEraScorePerDistrictConstructed = c6::eras::AdjustPlayerEraScorePerDistrictConstructed;
using AdjustPlayerEraScorePerGreatPersonEarned = c6::eras::AdjustPlayerEraScorePerGreatPersonEarned;
using AdjustPlayerEraScorePerIndustrialBuildingConstructed = c6::eras::AdjustPlayerEraScorePerIndustrialBuildingConstructed;
using AdjustPlayerEraScorePerNaturalWonderDiscovered = c6::eras::AdjustPlayerEraScorePerNaturalWonderDiscovered;
using AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR = c6::eras::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR;
using AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled = c6::eras::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled;
using AdjustPlayerEraScorePerScienceBuildingConstructed = c6::eras::AdjustPlayerEraScorePerScienceBuildingConstructed;
using AdjustPlayerEraScorePerSpySuccessfulMission = c6::eras::AdjustPlayerEraScorePerSpySuccessfulMission;
using AdjustPlayerEraScorePerTechBoost = c6::eras::AdjustPlayerEraScorePerTechBoost;
using AdjustPlayerEraScorePerTradeRouteCompleted = c6::eras::AdjustPlayerEraScorePerTradeRouteCompleted;
using AdjustPlayerEraScorePerUnitPromotionEarned = c6::eras::AdjustPlayerEraScorePerUnitPromotionEarned;
using AdjustPlayerExtraFavorPerTurn = c6::congress::AdjustPlayerExtraFavorPerTurn;
using AdjustPlayerFaithFromDispersal = c6::religion_effects::AdjustPlayerFaithFromDispersal;
using AdjustPlayerFavorRefundForSuccessfulResolution = c6::congress::AdjustPlayerFavorRefundForSuccessfulResolution;
using AdjustPlayerFreeGreatPersonPoints = c6::great_people::AdjustPlayerFreeGreatPersonPoints;
using AdjustPlayerFreeResourceImport = c6::resource_effects::AdjustPlayerFreeResourceImport;
using AdjustPlayerFreeResourceImportExtraction = c6::resource_effects::AdjustPlayerFreeResourceImportExtraction;
using AdjustPlayerFullAccessOneStrategic = c6::resource_effects::AdjustPlayerFullAccessOneStrategic;
class AdjustPlayerGainTilesEnRoute;
using AdjustPlayerGoldInterestPercent = c6::AdjustPlayerGoldInterestPercent;
using AdjustPlayerGovernorPoints = c6::governors::AdjustPlayerGovernorPoints;
using AdjustPlayerGreatPersonFavorModifier = c6::player_effects::AdjustPlayerGreatPersonFavorModifier;
using AdjustPlayerHealingFromDispersal = c6::player_effects::AdjustPlayerHealingFromDispersal;
using AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin = c6::identity::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin;
class AdjustPlayerImmediateTradingPost;
class AdjustPlayerImprovedRouteLevel;
using AdjustPlayerInternationalTradeRouteYieldModifier = c6::trade_effects::AdjustPlayerInternationalTradeRouteYieldModifier;
using AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity = c6::trade_effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity;
using AdjustPlayerJointWarExperience = c6::diplomacy::AdjustPlayerJointWarExperience;
using AdjustPlayerJointWarPlunder = c6::diplomacy::AdjustPlayerJointWarPlunder;
using AdjustPlayerLeviedUnitUpgradeDiscountPercent = c6::AdjustPlayerLeviedUnitUpgradeDiscountPercent;
using AdjustPlayerLevyDiscount = c6::influence::AdjustPlayerLevyDiscount;
using AdjustPlayerLoyaltyMartialLawModifier = c6::identity::AdjustPlayerLoyaltyMartialLawModifier;
using AdjustPlayerMaxWarmongerPercent = c6::diplomacy::AdjustPlayerMaxWarmongerPercent;
using AdjustPlayerNoCapResource = c6::resource_effects::AdjustPlayerNoCapResource;
class AdjustPlayerNoOccupationPenalties;
using AdjustPlayerOpenBordersFromInfluence = c6::influence::AdjustPlayerOpenBordersFromInfluence;
using AdjustPlayerOtherGovernmentIntolerance = c6::diplomacy::AdjustPlayerOtherGovernmentIntolerance;
using AdjustPlayerOverallTourismReduction = c6::tourism::AdjustPlayerOverallTourismReduction;
using AdjustPlayerOwnedBonusResourceAmenities = c6::resource_effects::AdjustPlayerOwnedBonusResourceAmenities;
using AdjustPlayerOwnedLuxuryAmenities = c6::resource_effects::AdjustPlayerOwnedLuxuryAmenities;
using AdjustPlayerPolicyFavor = c6::congress::AdjustPlayerPolicyFavor;
using AdjustPlayerPostCombatLoyalty = c6::identity::AdjustPlayerPostCombatLoyalty;
using AdjustPlayerPostPillageLoyalty = c6::identity::AdjustPlayerPostPillageLoyalty;
using AdjustPlayerPreventHarvestResource = c6::resource_effects::AdjustPlayerPreventHarvestResource;
using AdjustPlayerProgressDiffTradeBonus = c6::trade_effects::AdjustPlayerProgressDiffTradeBonus;
class AdjustPlayerProperty;
using AdjustPlayerRandomCivicBoostGoodyHut = c6::village::AdjustPlayerRandomCivicBoostGoodyHut;
using AdjustPlayerRandomEventsAvoided = c6::player_effects::AdjustPlayerRandomEventsAvoided;
using AdjustPlayerRandomTechnologyBoostGoodyHut = c6::village::AdjustPlayerRandomTechnologyBoostGoodyHut;
using AdjustPlayerReligiousTourismReduction = c6::tourism::AdjustPlayerReligiousTourismReduction;
using AdjustPlayerResourceAccumulationModifier = c6::resource_effects::AdjustPlayerResourceAccumulationModifier;
using AdjustPlayerResourceStockpileCap = c6::resource_effects::AdjustPlayerResourceStockpileCap;
using AdjustPlayerRockBandUnitAlbumSales = c6::rock_band_effects::AdjustPlayerRockBandUnitAlbumSales;
class AdjustPlayerScienceVP;
using AdjustPlayerScienceVPPerTurn = c6::stats::AdjustPlayerScienceVPPerTurn;
using AdjustPlayerSendInfluenceTokenFavorByBonusType = c6::congress::AdjustPlayerSendInfluenceTokenFavorByBonusType;
using AdjustPlayerSendTradeRouteFavorByBonusType = c6::congress::AdjustPlayerSendTradeRouteFavorByBonusType;
using AdjustPlayerSkipFreeCityStepModifier = c6::identity::AdjustPlayerSkipFreeCityStepModifier;
using AdjustPlayerSpyBonus = c6::spy_operations::AdjustPlayerSpyBonus;
using AdjustPlayerStealTechBoosts = c6::spy_operations::AdjustPlayerStealTechBoosts;
using AdjustPlayerStrengthModifier = c6::combat::AdjustPlayerStrengthModifier;
using AdjustPlayerSuzerainBonusDisabled = c6::influence::AdjustPlayerSuzerainBonusDisabled;
using AdjustPlayerSuzerainFavorByBonusType = c6::congress::AdjustPlayerSuzerainFavorByBonusType;
using AdjustPlayerSuzerainFavorMultiplier = c6::congress::AdjustPlayerSuzerainFavorMultiplier;
using AdjustPlayerTargetCitySpyYieldPercent = c6::spy_operations::AdjustPlayerTargetCitySpyYieldPercent;
using AdjustPlayerTerrainWorkImpassableModifier = c6::player_effects::AdjustPlayerTerrainWorkImpassableModifier;
using AdjustPlayerTokenOnFirstMeeting = c6::influence::AdjustPlayerTokenOnFirstMeeting;
using AdjustPlayerTokenOnTradeRouteStarted = c6::influence::AdjustPlayerTokenOnTradeRouteStarted;
using AdjustPlayerTourism = c6::tourism::AdjustPlayerTourism;
using AdjustPlayerTourismFavor = c6::congress::AdjustPlayerTourismFavor;
using AdjustPlayerTourismFromNationalParks = c6::tourism::AdjustPlayerTourismFromNationalParks;
using AdjustPlayerTradeRouteByBonusTypeModifier = c6::congress::AdjustPlayerTradeRouteByBonusTypeModifier;
using AdjustPlayerTradeRouteDestinationYieldForAllyRoute = c6::trade_effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute;
using AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute = c6::trade_effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute;
using AdjustPlayerTradeRouteOriginYieldForAllyRoute = c6::trade_effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute;
using AdjustPlayerTradeRouteOriginYieldForSuzerainRoute = c6::trade_effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute;
using AdjustPlayerTradeRouteReligiousPressure = c6::religion_effects::AdjustPlayerTradeRouteReligiousPressure;
using AdjustPlayerTradeRouteTourismModifier = c6::tourism::AdjustPlayerTradeRouteTourismModifier;
using AdjustPlayerTradeRouteYieldModifier = c6::trade_effects::AdjustPlayerTradeRouteYieldModifier;
using AdjustPlayerTradeRouteYieldPerFollower = c6::trade_effects::AdjustPlayerTradeRouteYieldPerFollower;
using AdjustPlayerTradeRouteYieldPerImprovementInTargetCity = c6::trade_effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity;
using AdjustPlayerTradeRouteYieldPerPathTile = c6::trade_effects::AdjustPlayerTradeRouteYieldPerPathTile;
using AdjustPlayerTradeRouteYieldPerPostInForeignCity = c6::trade_effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity;
using AdjustPlayerTradeRouteYieldPerPostInOwnCity = c6::trade_effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity;
using AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic = c6::trade_effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic;
using AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational = c6::trade_effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational;
using AdjustPlayerUnitDistrictPercent = c6::modifiers::AdjustPlayerUnitDistrictPercent;
using AdjustPlayerUnitProjectPercent = c6::production_modifiers::AdjustPlayerUnitProjectPercent;
using AdjustPlayerUnitUpgradeDiscountPercent = c6::AdjustPlayerUnitUpgradeDiscountPercent;
using AdjustPlayerUnitUpgradeResourceCostDiscount = c6::unit_upgrade::AdjustPlayerUnitUpgradeResourceCostDiscount;
using AdjustPlayerUnitWonderPercent = c6::production_modifiers::AdjustPlayerUnitWonderPercent;
using AdjustPlayerValidBuilding = c6::city_transfer::AdjustPlayerValidBuilding;
using AdjustPlayerValidImprovement = c6::player_effects::AdjustPlayerValidImprovement;
class AdjustPlayerValidUnitBuild;
class AdjustPlayerWMDCount;
using AdjustPlayerWarmongerMultiplier = c6::diplomacy::AdjustPlayerWarmongerMultiplier;
using AdjustPlayerYieldChange = c6::yield_effects::AdjustPlayerYieldChange;
using AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource = c6::plot_effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource;
using AdjustPlayerYieldChangePerTributary = c6::influence::AdjustPlayerYieldChangePerTributary;
using AdjustPlayerYieldChangePerUsedInfluenceToken = c6::influence::AdjustPlayerYieldChangePerUsedInfluenceToken;
using AdjustPlayerYieldModifierPerEarnedGreatPerson = c6::great_people::AdjustPlayerYieldModifierPerEarnedGreatPerson;
using AdjustPlayerYieldModifierPerTributary = c6::influence::AdjustPlayerYieldModifierPerTributary;
using AdjustPlotPurchaseCost = c6::purchase_effects::AdjustPlotPurchaseCost;
using AdjustPlotPurchaseCostTerrain = c6::purchase_effects::AdjustPlotPurchaseCostTerrain;
using AdjustPlotYield = c6::found_city::AdjustPlotYield;
using AdjustPolicyAmenity = c6::growth_effects::AdjustPolicyAmenity;
using AdjustPolicyHousing = c6::growth_effects::AdjustPolicyHousing;
using AdjustPopulationAfterConquest = c6::growth_effects::AdjustPopulationAfterConquest;
using AdjustPopulationFromPlot = c6::growth_effects::AdjustPopulationFromPlot;
using AdjustPreventStructuralDamage = c6::governors::AdjustPreventStructuralDamage;
using AdjustProjectProduction = c6::production_modifiers::AdjustProjectProduction;
using AdjustRandomEventModifiedDamageOpposingPlayer = c6::player_effects::AdjustRandomEventModifiedDamageOpposingPlayer;
using AdjustRandomEventNoUnitDamage = c6::player_effects::AdjustRandomEventNoUnitDamage;
using AdjustReligionAmenitiesForMinimumFollowers = c6::growth_effects::AdjustReligionAmenitiesForMinimumFollowers;
using AdjustReligionAwardsEnvoy = c6::religion_effects::AdjustReligionAwardsEnvoy;
using AdjustReligionAwardsEnvoyReligiousPressure = c6::religion_effects::AdjustReligionAwardsEnvoyReligiousPressure;
using AdjustReligionBuildingDiscount = c6::religion_effects::AdjustReligionBuildingDiscount;
using AdjustReligionEnableAutoSpread = c6::religion_effects::AdjustReligionEnableAutoSpread;
using AdjustReligiousCombatLoss = c6::religious_actions::AdjustReligiousCombatLoss;
using AdjustReligiousSpreadDistance = c6::religion_effects::AdjustReligiousSpreadDistance;
using AdjustReligiousSpreadStrength = c6::religion_effects::AdjustReligiousSpreadStrength;
using AdjustResourceYieldByCount = c6::yield_effects::AdjustResourceYieldByCount;
using AdjustRiverDistrictProduction = c6::production_modifiers::AdjustRiverDistrictProduction;
using AdjustRiverWonderProduction = c6::production_modifiers::AdjustRiverWonderProduction;
using AdjustRockBandLevelDistrict = c6::rock_band_effects::AdjustRockBandLevelDistrict;
using AdjustRockBandLevelImprovement = c6::rock_band_effects::AdjustRockBandLevelImprovement;
using AdjustRockBandLevelNationalPark = c6::rock_band_effects::AdjustRockBandLevelNationalPark;
using AdjustRockBandLevelNaturalWonder = c6::rock_band_effects::AdjustRockBandLevelNaturalWonder;
using AdjustRockBandTourismBombValueTargetPeace = c6::rock_band_effects::AdjustRockBandTourismBombValueTargetPeace;
using AdjustSettledForeignContinentUnitClass = c6::player_effects::AdjustSettledForeignContinentUnitClass;
using AdjustSpaceRaceProjectsProduction = c6::production_modifiers::AdjustSpaceRaceProjectsProduction;
using AdjustSpyCounterspyAdjacentLevelBoost = c6::spy_operations::AdjustSpyCounterspyAdjacentLevelBoost;
using AdjustSpyCounterspyEntireCity = c6::spy_operations::AdjustSpyCounterspyEntireCity;
using AdjustSpyEstablishTime = c6::spy_operations::AdjustSpyEstablishTime;
using AdjustSpyOffensiveOperationTime = c6::spy_operations::AdjustSpyOffensiveOperationTime;
using AdjustSpyOperationChance = c6::spy_operations::AdjustSpyOperationChance;
using AdjustSpyOperationTime = c6::spy_operations::AdjustSpyOperationTime;
using AdjustTechnologyBoost = c6::research_effects::AdjustTechnologyBoost;
using AdjustTerrainYieldFromAdjacentImprovements = c6::plot_effects::AdjustTerrainYieldFromAdjacentImprovements;
using AdjustTourismBombConvertCity = c6::rock_band_effects::AdjustTourismBombConvertCity;
using AdjustTourismBombDistrict = c6::rock_band_effects::AdjustTourismBombDistrict;
using AdjustTourismBombNationalPark = c6::rock_band_effects::AdjustTourismBombNationalPark;
using AdjustTourismBombNaturalWonder = c6::rock_band_effects::AdjustTourismBombNaturalWonder;
using AdjustTourismBombRange = c6::rock_band_effects::AdjustTourismBombRange;
using AdjustTourismBombValueImprovement = c6::rock_band_effects::AdjustTourismBombValueImprovement;
using AdjustTradeRouteCapacity = c6::trade_effects::AdjustTradeRouteCapacity;
using AdjustTradeRouteCapacityOnMeeting = c6::trade_effects::AdjustTradeRouteCapacityOnMeeting;
using AdjustTradeRouteWaterRange = c6::trade_effects::AdjustTradeRouteWaterRange;
using AdjustTradeRouteYield = c6::trade_effects::AdjustTradeRouteYield;
using AdjustTradeRouteYieldChange = c6::trade_effects::AdjustTradeRouteYieldChange;
using AdjustTradeRouteYieldForDomestic = c6::trade_effects::AdjustTradeRouteYieldForDomestic;
using AdjustTradeRouteYieldForInternational = c6::trade_effects::AdjustTradeRouteYieldForInternational;
using AdjustTradeRouteYieldFromOthers = c6::trade_effects::AdjustTradeRouteYieldFromOthers;
using AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic = c6::trade_effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic;
using AdjustTradeRouteYieldPerSpecialtyDistrictForInternational = c6::trade_effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational;
using AdjustTradeRouteYieldToOthers = c6::trade_effects::AdjustTradeRouteYieldToOthers;
using AdjustTraitAmenity = c6::growth_effects::AdjustTraitAmenity;
using AdjustUnitAdvancedCoastalRaid = c6::coastal_raid::AdjustUnitAdvancedCoastalRaid;
using AdjustUnitAdvancedPillaging = c6::combat::AdjustUnitAdvancedPillaging;
using AdjustUnitAgainstDistrictCombatBonus = c6::combat::AdjustUnitAgainstDistrictCombatBonus;
using AdjustUnitAntiAirStrength = c6::combat::AdjustUnitAntiAirStrength;
using AdjustUnitAttackAndMove = c6::movement::AdjustUnitAttackAndMove;
using AdjustUnitAttackExperienceModifier = c6::unit_progression::AdjustUnitAttackExperienceModifier;
using AdjustUnitAttackRange = c6::combat::AdjustUnitAttackRange;
using AdjustUnitBarbarianCombat = c6::combat::AdjustUnitBarbarianCombat;
using AdjustUnitBuildCharges = c6::unit_progression::AdjustUnitBuildCharges;
using AdjustUnitBypassCombatUnit = c6::ranged_operations::AdjustUnitBypassCombatUnit;
using AdjustUnitBypassWalls = c6::combat::AdjustUnitBypassWalls;
using AdjustUnitBypassWallsPromotionClass = c6::combat::AdjustUnitBypassWallsPromotionClass;
using AdjustUnitCannotAttack = c6::combat::AdjustUnitCannotAttack;
using AdjustUnitClearTerrainStartMovement = c6::movement::AdjustUnitClearTerrainStartMovement;
class AdjustUnitCombatCapture;
using AdjustUnitCombatStrength = c6::combat::AdjustUnitCombatStrength;
class AdjustUnitCombatStrengthForEra;
using AdjustUnitCombatUnitCapture = c6::combat::AdjustUnitCombatUnitCapture;
using AdjustUnitConvertsBarbarians = c6::apostle_operations::AdjustUnitConvertsBarbarians;
using AdjustUnitDamage = c6::modifiers::AdjustUnitDamage;
using AdjustUnitDiploVizCombatModifier = c6::combat::AdjustUnitDiploVizCombatModifier;
using AdjustUnitDirectLoyaltyDamage = c6::religious_actions::AdjustUnitDirectLoyaltyDamage;
class AdjustUnitDisasterCharges;
using AdjustUnitDomainProduction = c6::production_modifiers::AdjustUnitDomainProduction;
using AdjustUnitEnableWallAttack = c6::combat::AdjustUnitEnableWallAttack;
using AdjustUnitEnableWallAttackPromotionClass = c6::combat::AdjustUnitEnableWallAttackPromotionClass;
class AdjustUnitEnableWallAttackWholeGame;
using AdjustUnitEnableWallAttackWholeGamePromotionClass = c6::combat::AdjustUnitEnableWallAttackWholeGamePromotionClass;
using AdjustUnitEnableWallAttackWholeGameSameReligion = c6::religion_effects::AdjustUnitEnableWallAttackWholeGameSameReligion;
using AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass = c6::religion_effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass;
using AdjustUnitEnemyTerritoryStartMovement = c6::movement::AdjustUnitEnemyTerritoryStartMovement;
using AdjustUnitEnterForeignLands = c6::movement::AdjustUnitEnterForeignLands;
class AdjustUnitEraStrengthModifier;
using AdjustUnitEscortMobility = c6::movement::AdjustUnitEscortMobility;
using AdjustUnitEvictPercent = c6::religion_effects::AdjustUnitEvictPercent;
using AdjustUnitExertZoc = c6::movement::AdjustUnitExertZoc;
using AdjustUnitExperienceLevel = c6::unit_progression::AdjustUnitExperienceLevel;
using AdjustUnitExperienceModifier = c6::unit_progression::AdjustUnitExperienceModifier;
using AdjustUnitExtractSeaArtifacts = c6::archaeology::AdjustUnitExtractSeaArtifacts;
using AdjustUnitFaithOnDistrictPlunder = c6::religion_effects::AdjustUnitFaithOnDistrictPlunder;
using AdjustUnitFaithOnImprovementPlunder = c6::religion_effects::AdjustUnitFaithOnImprovementPlunder;
using AdjustUnitFightWhileEmbarked = c6::ranged_operations::AdjustUnitFightWhileEmbarked;
using AdjustUnitFlankingBonusModifier = c6::combat::AdjustUnitFlankingBonusModifier;
using AdjustUnitForceRetreat = c6::combat::AdjustUnitForceRetreat;
using AdjustUnitForeignSpread = c6::religion_effects::AdjustUnitForeignSpread;
using AdjustUnitFriendlyTerritoryCombat = c6::combat::AdjustUnitFriendlyTerritoryCombat;
using AdjustUnitFriendlyTerritoryStartMovement = c6::movement::AdjustUnitFriendlyTerritoryStartMovement;
using AdjustUnitGrantExperience = c6::village::AdjustUnitGrantExperience;
using AdjustUnitGreatPeoplePointsPerKill = c6::great_people::AdjustUnitGreatPeoplePointsPerKill;
using AdjustUnitGreatPeoplePointsPerKillStrength = c6::great_people::AdjustUnitGreatPeoplePointsPerKillStrength;
using AdjustUnitGreatPersonCharges = c6::great_people::AdjustUnitGreatPersonCharges;
using AdjustUnitHeal = c6::combat::AdjustUnitHeal;
using AdjustUnitHealingModifiers = c6::combat::AdjustUnitHealingModifiers;
using AdjustUnitHealingReligionModifiers = c6::combat::AdjustUnitHealingReligionModifiers;
using AdjustUnitHiddenVisibility = c6::movement::AdjustUnitHiddenVisibility;
using AdjustUnitHolyCitiesCombatModifier = c6::combat::AdjustUnitHolyCitiesCombatModifier;
using AdjustUnitIgnoreCliffWalls = c6::movement::AdjustUnitIgnoreCliffWalls;
using AdjustUnitIgnoreRangedVsDistrictPenalty = c6::combat::AdjustUnitIgnoreRangedVsDistrictPenalty;
using AdjustUnitIgnoreResourceMaintenance = c6::modifiers::AdjustUnitIgnoreResourceMaintenance;
using AdjustUnitIgnoreRivers = c6::movement::AdjustUnitIgnoreRivers;
using AdjustUnitIgnoreShores = c6::movement::AdjustUnitIgnoreShores;
using AdjustUnitIgnoreStrategicResourceLevied = c6::player_effects::AdjustUnitIgnoreStrategicResourceLevied;
using AdjustUnitIgnoreTerrainCost = c6::movement::AdjustUnitIgnoreTerrainCost;
using AdjustUnitIgnoreZoc = c6::movement::AdjustUnitIgnoreZoc;
using AdjustUnitInitiationYield = c6::religion_effects::AdjustUnitInitiationYield;
using AdjustUnitInitiationYieldPopulation = c6::religion_effects::AdjustUnitInitiationYieldPopulation;
using AdjustUnitJumpAbility = c6::relocation_commands::AdjustUnitJumpAbility;
using AdjustUnitLandVictorySpread = c6::religion_effects::AdjustUnitLandVictorySpread;
using AdjustUnitMaintenanceDiscount = c6::AdjustUnitMaintenanceDiscount;
class AdjustUnitMaxLevel;
using AdjustUnitMilitaryFormation = c6::unit_progression::AdjustUnitMilitaryFormation;
using AdjustUnitMilitaryPoliciesCombatModifier = c6::combat::AdjustUnitMilitaryPoliciesCombatModifier;
using AdjustUnitMoveAndAttack = c6::movement::AdjustUnitMoveAndAttack;
using AdjustUnitMovement = c6::movement::AdjustUnitMovement;
using AdjustUnitNWDeferredCharges = c6::unit_progression::AdjustUnitNWDeferredCharges;
using AdjustUnitNeighborCombatModifier = c6::combat::AdjustUnitNeighborCombatModifier;
using AdjustUnitNoForeignSpread = c6::religion_effects::AdjustUnitNoForeignSpread;
using AdjustUnitNoReductionForDamage = c6::combat::AdjustUnitNoReductionForDamage;
using AdjustUnitNumAttacks = c6::combat::AdjustUnitNumAttacks;
using AdjustUnitOwner = c6::unit_progression::AdjustUnitOwner;
using AdjustUnitParadropAbility = c6::relocation_commands::AdjustUnitParadropAbility;
using AdjustUnitPerLuxuryAttackModifier = c6::combat::AdjustUnitPerLuxuryAttackModifier;
using AdjustUnitPerUnusedMovementCombatBonus = c6::combat::AdjustUnitPerUnusedMovementCombatBonus;
using AdjustUnitPillageDistrictModifier = c6::player_effects::AdjustUnitPillageDistrictModifier;
using AdjustUnitPillageImprovementModifier = c6::player_effects::AdjustUnitPillageImprovementModifier;
using AdjustUnitPlunderYields = c6::combat::AdjustUnitPlunderYields;
using AdjustUnitPostCombatHeal = c6::combat::AdjustUnitPostCombatHeal;
using AdjustUnitPostCombatYield = c6::combat::AdjustUnitPostCombatYield;
using AdjustUnitPostTourismBombLoyalty = c6::rock_band_effects::AdjustUnitPostTourismBombLoyalty;
using AdjustUnitProduction = c6::production_modifiers::AdjustUnitProduction;
using AdjustUnitPromoteNoFinishMoves = c6::unit_commands::AdjustUnitPromoteNoFinishMoves;
class AdjustUnitProperty;
using AdjustUnitPurchaseCost = c6::purchase_effects::AdjustUnitPurchaseCost;
using AdjustUnitRaiding = c6::coastal_raid::AdjustUnitRaiding;
using AdjustUnitRelicUponDeath = c6::unit_progression::AdjustUnitRelicUponDeath;
using AdjustUnitSeaMovement = c6::movement::AdjustUnitSeaMovement;
using AdjustUnitSeeHidden = c6::movement::AdjustUnitSeeHidden;
using AdjustUnitSeeThroughFeatures = c6::movement::AdjustUnitSeeThroughFeatures;
using AdjustUnitSeeThroughTerrain = c6::movement::AdjustUnitSeeThroughTerrain;
using AdjustUnitSight = c6::movement::AdjustUnitSight;
using AdjustUnitSpreadCharges = c6::religion_effects::AdjustUnitSpreadCharges;
class AdjustUnitStrengthFromCulturalIdentity;
using AdjustUnitStrengthReductionForDamageModifier = c6::combat::AdjustUnitStrengthReductionForDamageModifier;
using AdjustUnitSupportBonusModifier = c6::combat::AdjustUnitSupportBonusModifier;
using AdjustUnitTagEraProduction = c6::production_modifiers::AdjustUnitTagEraProduction;
using AdjustUnitTradeRoutePlunderImmunity = c6::movement::AdjustUnitTradeRoutePlunderImmunity;
using AdjustUnitUpgradeGoodyHut = c6::village::AdjustUnitUpgradeGoodyHut;
using AdjustUnitValidTerrain = c6::movement::AdjustUnitValidTerrain;
using AdjustUnitWMDProtection = c6::combat::AdjustUnitWMDProtection;
using AdjustUnitWaterProtection = c6::combat::AdjustUnitWaterProtection;
using AdjustUnitsReligiousStrengthByRelionType = c6::religious_actions::AdjustUnitsReligiousStrengthByReligionType;
using AdjustValidFeaturesDistricts = c6::production_modifiers::AdjustValidFeaturesDistricts;
class AdjustValidFeaturesWonders;
using AdjustWMDMaintenanceModifier = c6::AdjustWMDMaintenanceModifier;
using AdjustWarWeariness = c6::diplomacy::AdjustWarWeariness;
using AdjustWaterHousing = c6::growth_effects::AdjustWaterHousing;
using AdjustWonderAdjacentNaturalWonderProduction = c6::production_modifiers::AdjustWonderAdjacentNaturalWonderProduction;
using AdjustWonderEraProduction = c6::production_modifiers::AdjustWonderEraProduction;
using AdjustWonderProduction = c6::production_modifiers::AdjustWonderProduction;
using AdjustWonderYieldChange = c6::yield_effects::AdjustWonderYieldChange;
using AdjustYieldByNumberOfResources = c6::yield_effects::AdjustYieldByNumberOfResources;
using AdjustYieldPerTourismBomb = c6::rock_band_effects::AdjustYieldPerTourismBomb;
using AdoptAllyFoundedReligions = c6::religion_effects::AdoptAllyFoundedReligions;
using AllDistrictsCultureBomb = c6::civics::AllDistrictsCultureBomb;
using AllianceEffect = c6::modifiers::AllianceEffect;
using AllianceGrantSharedVis = c6::visibility::AllianceGrantSharedVis;
using AlliancePlayerCultureSharingWithAlly = c6::diplomacy::AlliancePlayerCultureSharingWithAlly;
using AlliancePlayerEnvoyPointsPerAllyTributary = c6::diplomacy::AlliancePlayerEnvoyPointsPerAllyTributary;
using AlliancePlayerFaithIncomeFromAllyReligion = c6::diplomacy::AlliancePlayerFaithIncomeFromAllyReligion;
using AlliancePlayerReligiousPressure = c6::diplomacy::AlliancePlayerReligiousPressure;
using AlliancePlayerResearchAgreement = c6::diplomacy::AlliancePlayerResearchAgreement;
using AlliancePlayerScienceForAllyTechs = c6::diplomacy::AlliancePlayerScienceForAllyTechs;
using AlliancePlayerTourismSharingWithAlly = c6::diplomacy::AlliancePlayerTourismSharingWithAlly;
using AlliancePlayersShareSuzerain = c6::influence::AlliancePlayersShareSuzerain;
class AssignCityProperty;
class AssignDistrictProperty;
class AssignGameProperty;
class AssignPlayerProperty;
class AssignUnitProperty;
using AttachModifierEffect = c6::modifiers::AttachModifierEffect;
using AttachModifierIfPromotionClassMatches = c6::modifiers::AttachModifierIfPromotionClassMatches;
class AttachModifierPlotUnitsEffect;
class AttachModifierToAdjacentPlotUnits;
using AttachModifierToMinorCivBonusType = c6::modifiers::AttachModifierToMinorCivBonusType;
using AttachModifierToPlayerType = c6::modifiers::AttachModifierToPlayerType;
class AttachUnitModifier;
using BaseEffect = c6::modifiers::BaseEffect;
using BecomeCitySuzerain = c6::great_people::BecomeCitySuzerain;
using BeliefEffect = c6::modifiers::BeliefEffect;
using ChangeUnitOperationAvailable = c6::unit_progression::ChangeUnitOperationAvailable;
using CityAdjustBuildingFeatureYieldChange = c6::yield_effects::CityAdjustBuildingFeatureYieldChange;
using CityEffect = c6::modifiers::CityEffect;
class CityGrantHero;
using CityGrantRandomResourceProduct = c6::monopolies::CityGrantRandomResourceProduct;
using CityLevyUnitsInTerritory = c6::dismissal_commands::CityLevyUnitsInTerritory;
using CityRecommissionReactor = c6::player_effects::CityRecommissionReactor;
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
using DiplomacyArchaeology = c6::diplomacy::DiplomacyArchaeology;
using DiplomacyBaseEffect = c6::diplomacy::DiplomacyBaseEffect;
using DiplomacyBrokenPledge = c6::diplomacy::DiplomacyBrokenPledge;
using DiplomacyBrokenPromise = c6::diplomacy::DiplomacyBrokenPromise;
class DiplomacyConvertCity;
class DiplomacyCulturalId;
using DiplomacyEspionage = c6::diplomacy::DiplomacyEspionage;
using DiplomacyForceIncursion = c6::diplomacy::DiplomacyForceIncursion;
using DiplomacyGovernments = c6::diplomacy::DiplomacyGovernments;
using DiplomacyKeptPledge = c6::diplomacy::DiplomacyKeptPledge;
using DiplomacyKeptPromise = c6::diplomacy::DiplomacyKeptPromise;
using DiplomacyNewWarmonger = c6::diplomacy::DiplomacyNewWarmonger;
using DiplomacyNoPledge = c6::diplomacy::DiplomacyNoPledge;
using DiplomacyNoPromise = c6::diplomacy::DiplomacyNoPromise;
using DiplomacyOneSidedTrades = c6::diplomacy::DiplomacyOneSidedTrades;
using DiplomacyRandomEffect = c6::diplomacy::DiplomacyRandomEffect;
using DiplomacySettledCities = c6::diplomacy::DiplomacySettledCities;
using DiplomacySimpleEffect = c6::diplomacy::DiplomacySimpleEffect;
class DiplomacyTension;
using DiplomacyThirdPartyEffects = c6::diplomacy::DiplomacyThirdPartyEffects;
using DiplomacyThirdPartyWarmonger = c6::diplomacy::DiplomacyThirdPartyWarmonger;
using DiplomacyTradeRelations = c6::diplomacy::DiplomacyTradeRelations;
using DisableGrievanceDecay = c6::diplomacy::DisableGrievanceDecay;
using DistrictAdjacency = c6::plot_effects::DistrictAdjacency;
using DistrictEffect = c6::modifiers::DistrictEffect;
using DoNothing = c6::modifiers::DoNothing;
using EnableBuildingFaithPurchase = c6::purchase_effects::EnableBuildingFaithPurchase;
using EnableSpecificBuildingFaithPurchase = c6::purchase_effects::EnableSpecificBuildingFaithPurchase;
using EnableUnitFaithPurchase = c6::purchase_effects::EnableUnitFaithPurchase;
using ExploreEntireMap = c6::modifiers::ExploreEntireMap;
using FeatureAdjacency = c6::plot_effects::FeatureAdjacency;
using FoundForeignContinentCityTradeRouteCapacity = c6::player_effects::FoundForeignContinentCityTradeRouteCapacity;
using GameEffect = c6::modifiers::GameEffect;
using GoldenAgeTradeRouteCapacity = c6::player_effects::GoldenAgeTradeRouteCapacity;
using GovernorAdjustCityCopyLuxuriesForImport = c6::governors::GovernorAdjustCityCopyLuxuriesForImport;
using GovernorAdjustCityCopyStrategicsForImport = c6::governors::GovernorAdjustCityCopyStrategicsForImport;
using GovernorAdjustCityTokensGranted = c6::governors::GovernorAdjustCityTokensGranted;
using GovernorAdjustCityTokensGrantedModifier = c6::governors::GovernorAdjustCityTokensGrantedModifier;
using GovernorAdjustIdentityPerTitle = c6::governors::GovernorAdjustIdentityPerTitle;
using GovernorEffect = c6::modifiers::GovernorEffect;
using GrantAbility = c6::unit_progression::GrantAbility;
using GrantAirSlots = c6::player_effects::GrantAirSlots;
using GrantAllTechnologyBoostByEra = c6::research_effects::GrantAllTechnologyBoostByEra;
using GrantBoostWithGreatPerson = c6::research_effects::GrantBoostWithGreatPerson;
using GrantCityLoyalty = c6::identity::GrantCityLoyalty;
class GrantCityOwnerInfluenceTokenWonder;
using GrantCityRoadToCapital = c6::trade_effects::GrantCityRoadToCapital;
using GrantCityTradingPost = c6::trade_effects::GrantCityTradingPost;
using GrantCityYieldBuildingCreated = c6::production_modifiers::GrantCityYieldBuildingCreated;
using GrantCityYieldUnitCreated = c6::production_modifiers::GrantCityYieldUnitCreated;
using GrantCombatAdjacency = c6::player_effects::GrantCombatAdjacency;
using GrantFreeBuilding = c6::production_modifiers::GrantFreeBuilding;
using GrantFreeBuildingIgnore = c6::production_modifiers::GrantFreeBuildingIgnore;
using GrantFreeCheapestBuilding = c6::production_modifiers::GrantFreeCheapestBuilding;
using GrantFreeEnvoysHere = c6::great_people::GrantFreeEnvoysHere;
using GrantFreeGreatPersonClassInCity = c6::great_people::GrantFreeGreatPersonClassInCity;
using GrantFreeResourceExtracted = c6::resource_effects::GrantFreeResourceExtracted;
using GrantFreeResourceFromUnitPlot = c6::resource_effects::GrantFreeResourceFromUnitPlot;
using GrantFreeResourceInCity = c6::resource_effects::GrantFreeResourceInCity;
using GrantFreeResourceVisibility = c6::resource_effects::GrantFreeResourceVisibility;
using GrantFreeUnitByClass = c6::village::GrantFreeUnitByClass;
class GrantFreeUnitByDomain;
using GrantFreeUnitInCity = c6::village::GrantFreeUnitInCity;
class GrantFreeUnitOnPlot;
using GrantHealAfterAction = c6::combat::GrantHealAfterAction;
using GrantImprovementAdjacentYields = c6::plot_effects::GrantImprovementAdjacentYields;
using GrantInfluenceToken = c6::village::GrantInfluenceToken;
using GrantInfluenceTokenLevyMilitary = c6::player_effects::GrantInfluenceTokenLevyMilitary;
using GrantPlayerFaithFromHarvest = c6::religion_effects::GrantPlayerFaithFromHarvest;
using GrantPlayerFaithFromRemoveFeature = c6::religion_effects::GrantPlayerFaithFromRemoveFeature;
using GrantPlayerFreeResourceExtracted = c6::resource_effects::GrantPlayerFreeResourceExtracted;
using GrantPlayerRandomCivic = c6::research_effects::GrantPlayerRandomCivic;
using GrantPlayerRandomTechnology = c6::research_effects::GrantPlayerRandomTechnology;
using GrantPlayerReligiousPressureGreatPersonActivated = c6::religion_effects::GrantPlayerReligiousPressureGreatPersonActivated;
using GrantPlayerSpecificTechBoostGreatPerson = c6::research_effects::GrantPlayerSpecificTechBoostGreatPerson;
using GrantPlayerSpecificTechnology = c6::research_effects::GrantPlayerSpecificTechnology;
class GrantPlayerYieldUnitCost;
using GrantPlot = c6::found_city::GrantPlot;
using GrantProductionInCity = c6::production_modifiers::GrantProductionInCity;
using GrantPromotion = c6::unit_progression::GrantPromotion;
using GrantRandomCivicBoostByEra = c6::research_effects::GrantRandomCivicBoostByEra;
using GrantRandomCivicBoostsOnNewEra = c6::research_effects::GrantRandomCivicBoostsOnNewEra;
using GrantRandomTechnologyBoostByEra = c6::research_effects::GrantRandomTechnologyBoostByEra;
using GrantRandomTechnologyBoostsOnNewEra = c6::research_effects::GrantRandomTechnologyBoostsOnNewEra;
using GrantRelic = c6::village::GrantRelic;
using GrantReligiousPressureVersusEmergencyMembers = c6::religion_effects::GrantReligiousPressureVersusEmergencyMembers;
using GrantRouteInRadius = c6::trade_effects::GrantRouteInRadius;
using GrantSpy = c6::spy_operations::GrantSpy;
class GrantStrengthPerAdjacentUnitType;
using GrantTourismPerExcessLuxuries = c6::modifiers::GrantTourismPerExcessLuxuries;
using GrantUnitByClassAndApplyAbility = c6::great_people::GrantUnitByClassAndApplyAbility;
using GrantUnitFeatureYield = c6::movement::GrantUnitFeatureYield;
using GrantUnitInEachDistrict = c6::great_people::GrantUnitInEachDistrict;
using GrantUnitNaturalWonderYield = c6::movement::GrantUnitNaturalWonderYield;
using GrantUnitTerrainYield = c6::movement::GrantUnitTerrainYield;
using GrantUnitTypeUnlimitedPromotionChoices = c6::GrantUnitTypeUnlimitedPromotionChoices;
using GrantUnitWithExperience = c6::unit_progression::GrantUnitWithExperience;
using GrantYield = c6::village::GrantYield;
using GrantYieldBasedOnCurrentYieldRate = c6::village::GrantYieldBasedOnCurrentYieldRate;
using GrantYieldPerExcessLuxuries = c6::modifiers::GrantYieldPerExcessLuxuries;
using GrantYieldPerFeatureTypeInCity = c6::modifiers::GrantYieldPerFeatureTypeInCity;
using GrantYieldPerGreatWorkInCity = c6::tourism::GrantYieldPerGreatWorkInCity;
class GrantYieldPerResourceTypeInCity;
using ImprovementAdjacency = c6::plot_effects::ImprovementAdjacency;
using KillEmergencyTargetSpyInCity = c6::spy_operations::KillEmergencyTargetSpyInCity;
using MapRemoveCliffsInDirection = c6::modifiers::MapRemoveCliffsInDirection;
using NaturalWonderRelic = c6::religion_effects::NaturalWonderRelic;
using NoCultureBorderExpansion = c6::found_city::NoCultureBorderExpansion;
using PlayerAdjustEnvoysNonSpecialty = c6::production_modifiers::PlayerAdjustEnvoysNonSpecialty;
using PlayerAdjustFavorFromDelegations = c6::diplomacy::PlayerAdjustFavorFromDelegations;
using PlayerAdjustFavorFromEmbassies = c6::diplomacy::PlayerAdjustFavorFromEmbassies;
using PlayerAdjustFeatureRequiredForSpecialtyDistricts = c6::player_effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts;
using PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed = c6::production_modifiers::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed;
using PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept = c6::production_modifiers::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept;
using PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity = c6::player_effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity;
using PlayerAdjustSpecificDistrictGrantEnvoys = c6::production_modifiers::PlayerAdjustSpecificDistrictGrantEnvoys;
using PlayerAdjustYieldFromDelegations = c6::modifiers::PlayerAdjustYieldFromDelegations;
using PlayerAdjustYieldFromEmbassies = c6::modifiers::PlayerAdjustYieldFromEmbassies;
class PlayerDiscoverHero;
using PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass = c6::production_modifiers::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass;
using PlayerDistrictCreateUnit = c6::production_modifiers::PlayerDistrictCreateUnit;
using PlayerDistrictCreateYield = c6::production_modifiers::PlayerDistrictCreateYield;
using PlayerEffect = c6::modifiers::PlayerEffect;
using PlayerSendOutGoldToEmergenciesOfType = c6::congress::PlayerSendOutGoldToEmergenciesOfType;
using PlayerUnitBuildDisabled = c6::production_modifiers::PlayerUnitBuildDisabled;
using PlayerUnitsGrantRandomBasePromotion = c6::PlayerUnitsGrantRandomBasePromotion;
using PurchaseProductionInCity = c6::modifiers::PurchaseProductionInCity;
using ReplaceGovernmentSlotType = c6::policies::ReplaceGovernmentSlotType;
using RestoreUnitMovement = c6::modifiers::RestoreUnitMovement;
using RiverAdjacency = c6::plot_effects::RiverAdjacency;
class StealPopOnPlotToCreateUnit;
using TerrainAdjacency = c6::plot_effects::TerrainAdjacency;
using TooltippedTrackedValue = c6::congress::TooltippedTrackedValue;
class TradeRouteCancel;
using TradeRouteDisable = c6::trade_effects::TradeRouteDisable;
using TradeRouteEffect = c6::modifiers::TradeRouteEffect;
using TreatCapitalAsHolyCity = c6::religion_effects::TreatCapitalAsHolyCity;
using TreatHolySiteAsHolyCity = c6::religion_effects::TreatHolySiteAsHolyCity;
using TriggerGameMechanic = c6::modifiers::TriggerGameMechanic;
using UnitEffect = c6::modifiers::UnitEffect;
using UnitTeleport = c6::teleport_operations::UnitTeleport;
using UnitTransferCityAsGiftAndApplyModifier = c6::great_people::UnitTransferCityAsGiftAndApplyModifier;
enum class IgnoreTypes : int;
enum class StrengthTypes : int;
}

namespace GameEffects::Factories {
using DynamicModifierFactory = c6::modifiers::DynamicModifierFactory;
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
using DynamicModifier = c6::modifiers::DynamicModifier;
using DynamicModifierComparator = c6::modifiers::DynamicModifierComparator;
struct DynamicModifierDummy_t {};
class TrackedSubject;
}

namespace GameEffects::Objects {
using Alliance = c6::modifiers::events::AllianceObject;
using ArtifactExtraction = c6::modifiers::events::ArtifactExtractionObject;
using Belief = c6::modifiers::events::BeliefObject;
using City = c6::modifiers::events::CityObject;
using CombatResults = c6::modifiers::events::CombatResultsObject;
using Congress = c6::modifiers::events::CongressObject;
using District = c6::modifiers::events::DistrictObject;
using Emergency = c6::modifiers::events::EmergencyObject;
using Game = c6::modifiers::events::GameObject;
using Governor = c6::governors::GovernorObject;
using Improvement = c6::modifiers::events::ImprovementObject;
using ModifierObject = c6::modifiers::ModifierObject;
using Player = c6::modifiers::events::PlayerObject;
using PlotYields = c6::found_city::PlotYieldObject;
using PotentialTradeRoute = c6::modifiers::events::PotentialTradeRouteObject;
using ProposedCombat = c6::combat::ProposalObject;
using Team = c6::modifiers::events::TeamObject;
using TradeRoute = c6::modifiers::events::TradeRouteObject;
using Unit = c6::modifiers::events::UnitObject;
using UnitDeath = c6::modifiers::events::UnitDeathObject;
}

namespace GameEffects::RequirementSets {
using SimpleRequirementSet = c6::requirements::SimpleRequirementSet;
using TestAll = c6::requirements::TestAll;
using TestAny = c6::requirements::TestAny;
}

namespace GameEffects::Requirements {
using AdjacentPlotRequirement = c6::requirements::AdjacentPlotRequirement;
using AllianceAtWarWithCombatTarget = c6::requirements::AllianceAtWarWithCombatTarget;
using AllianceCityHasRouteBetweenAllies = c6::trade::AllianceCityHasRouteBetweenAllies;
using AllianceNotCombatTargetReligion = c6::requirements::AllianceNotCombatTargetReligion;
class AllianceSharesSecretSociety;
using Ally = c6::requirements::Ally;
using AlwaysMet = c6::requirements::AlwaysMetRequirement;
using AttackerPlotImprovementDefenseStrength = c6::requirements::AttackerPlotImprovementDefenseStrength;
using AttackerPlotImprovementTypeMatches = c6::requirements::AttackerPlotImprovementTypeMatches;
using AttackerPlotRequirement = c6::requirements::AttackerPlotRequirement;
using CityConverted = c6::requirements::CityConverted;
using CityFollowsPantheon = c6::requirements::CityFollowsPantheon;
using CityFollowsReligion = c6::requirements::CityFollowsReligion;
using CityHasAnyWonder = c6::requirements::CityHasAnyWonder;
using CityHasBuilding = c6::requirements::CityHasBuilding;
using CityHasBuildingTier = c6::requirements::CityHasBuildingTier;
using CityHasCounterspy = c6::requirements::CityHasCounterspy;
using CityHasDistrict = c6::requirements::CityHasDistrict;
using CityHasFeature = c6::requirements::CityHasFeature;
using CityHasFullLoyalty = c6::requirements::CityHasFullLoyalty;
using CityHasGarrisonUnit = c6::requirements::CityHasGarrisonUnit;
using CityHasGovernor = c6::governors::CityHasGovernor;
using CityHasGovernorWithXTitles = c6::governors::CityHasGovernorWithXTitles;
using CityHasHighAdjacencyDistrict = c6::requirements::CityHasHighAdjacencyDistrict;
using CityHasNationalPark = c6::requirements::CityHasNationalPark;
using CityHasResourceTypeImproved = c6::requirements::CityHasResourceTypeImproved;
using CityHasSpecificGovernorPromotion = c6::governors::CityHasSpecificGovernorPromotion;
using CityHasXFeatureType = c6::requirements::CityHasXFeatureType;
using CityHasXPopulation = c6::requirements::CityHasXPopulation;
using CityHasXSpecialtyDistricts = c6::requirements::CityHasXSpecialtyDistricts;
using CityHasXTerrainType = c6::requirements::CityHasXTerrainType;
class CityIsOriginalCapital;
using CityIsOwnerCapitalContinent = c6::requirements::CityIsOwnerCapitalContinent;
using CityIsPowered = c6::requirements::CityIsPowered;
using CityIsProducingProject = c6::requirements::CityIsProducingProject;
using CityLiberated = c6::requirements::CityLiberated;
class CityLocationMatches;
using CityOccupied = c6::requirements::CityOccupied;
using CityOriginalOwner = c6::requirements::CityOriginalOwner;
using CityOwnerAllyIsAtWar = c6::requirements::CityOwnerAllyIsAtWar;
using CityRazed = c6::requirements::CityRazed;
using CityTransferTypeMatches = c6::requirements::CityTransferTypeMatches;
using CivilizationLevel = c6::requirements::CivilizationLevel;
using CollectionAllMet = c6::requirements::CollectionAllMet;
using CollectionAnyMet = c6::requirements::CollectionAnyMet;
using CollectionCountAtLeast = c6::requirements::CollectionCountAtLeast;
using CollectionCountEquals = c6::requirements::CollectionCountEquals;
using CollectionCountGreaterThan = c6::requirements::CollectionCountGreaterThan;
using CollectionRequirement = c6::requirements::CollectionRequirement;
using CombatAttackerIsEmergencyMember = c6::requirements::CombatAttackerIsEmergencyMember;
using CombatAttackerIsEmergencyMemberWithScore = c6::requirements::CombatAttackerIsEmergencyMemberWithScore;
using CombatAttackerIsPlayer = c6::requirements::CombatAttackerIsPlayer;
using CombatDefenderIsEmergencyMember = c6::requirements::CombatDefenderIsEmergencyMember;
using CombatDefenderIsEmergencyMemberWithScore = c6::requirements::CombatDefenderIsEmergencyMemberWithScore;
using CombatDefenderIsPlayer = c6::requirements::CombatDefenderIsPlayer;
class CombatOtherPlayerIsHuman;
class CombatResultsAttackingUnitHasTag;
class CombatResultsDefenderIsDistrict;
using CombatResultsUnitDied = c6::requirements::CombatResultsUnitDied;
using CombatTypeMatches = c6::requirements::CombatTypeMatches;
using CombatVersusTypeMatches = c6::requirements::CombatVersusTypeMatches;
using ConstRequirement = c6::requirements::ConstRequirement;
using CultureBombed = c6::requirements::CultureBombed;
using DeclaredFriend = c6::requirements::DeclaredFriend;
using DefensivePact = c6::requirements::DefensivePact;
using Delegation = c6::requirements::Delegation;
using DemandReceived = c6::requirements::DemandReceived;
using Denounced = c6::requirements::Denounced;
using DenouncedFriend = c6::requirements::DenouncedFriend;
using DistrictTypeMatches = c6::requirements::DistrictTypeMatches;
using EraIs = c6::requirements::EraIs;
using EspionageIntrusionDetected = c6::requirements::EspionageIntrusionDetected;
using FoundedNoReligion = c6::requirements::FoundedNoReligion;
using FriendlyCityOccupied = c6::requirements::FriendlyCityOccupied;
using GameClimateLevelAtLeast = c6::requirements::GameClimateLevelAtLeast;
using GameEraAtLeast = c6::requirements::GameEraAtLeast;
using GameEraAtLeastExpansion = c6::requirements::GameEraAtLeastExpansion;
using GameEraAtMostExpansion = c6::requirements::GameEraAtMostExpansion;
using GameEraIs = c6::requirements::GameEraIs;
using GameHasCivilizationOrLeaderTrait = c6::requirements::GameHasCivilizationOrLeaderTrait;
class GameIsMultiplayer;
using GameTurnAtLeast = c6::requirements::GameTurnAtLeast;
using GameTurnMaxReached = c6::victory::GameTurnMaxReached;
using GameVictoryEnabled = c6::victory::GameVictoryEnabled;
using GreatPersonTypeMatches = c6::requirements::GreatPersonTypeMatches;
using HadFriendlyMeeting = c6::requirements::HadFriendlyMeeting;
using MapHasFeature = c6::requirements::MapHasFeature;
class Met;
using NearCultureBorder = c6::requirements::NearCultureBorder;
using NeverMet = c6::requirements::NeverMetRequirement;
class NotMet;
using OpenBorders = c6::requirements::OpenBorders;
using OpponentEraAgeMatches = c6::requirements::OpponentEraAgeMatches;
using OpponentEraAtLeast = c6::requirements::OpponentEraAtLeast;
using OpponentIsBarbarian = c6::requirements::OpponentIsBarbarian;
using OpponentIsDistrict = c6::requirements::OpponentIsDistrict;
using OpponentIsFortified = c6::requirements::OpponentIsFortified;
using OpponentIsFreeCity = c6::requirements::OpponentIsFreeCity;
using OpponentIsMinorCiv = c6::requirements::OpponentIsMinorCiv;
using OpponentIsOtherReligion = c6::requirements::OpponentIsOtherReligion;
using OpponentIsStronger = c6::requirements::OpponentIsStronger;
using OpponentIsWounded = c6::combat::OpponentIsWounded;
using OpponentUnitDomainMatches = c6::requirements::OpponentUnitDomainMatches;
using OpponentUnitPromotionClassMatches = c6::requirements::OpponentUnitPromotionClassMatches;
using OpponentUnitTagMatches = c6::requirements::OpponentUnitTagMatches;
using OpponentUnitTypeMatches = c6::requirements::OpponentUnitTypeMatches;
using OpponentWasKilled = c6::requirements::OpponentWasKilled;
using PlayerAllianceLevelWithPlayer = c6::requirements::PlayerAllianceLevelWithPlayer;
using PlayerAlwaysAllowedCommemorationQuest = c6::requirements::PlayerAlwaysAllowedCommemorationQuest;
using PlayerAtWarAndHaveMet = c6::requirements::PlayerAtWarAndHaveMet;
using PlayerAtWarWithEmergencyPlayer = c6::requirements::PlayerAtWarWithEmergencyPlayer;
using PlayerAtWarWithNeighbor = c6::requirements::PlayerAtWarWithNeighbor;
using PlayerAttackedContinent = c6::requirements::PlayerAttackedContinent;
using PlayerBuiltWonder = c6::requirements::PlayerBuiltWonder;
using PlayerCanEverEarnGreatPersonClass = c6::requirements::PlayerCanEverEarnGreatPersonClass;
using PlayerCityStateProtector = c6::requirements::PlayerCityStateProtector;
using PlayerCivilized = c6::requirements::PlayerCivilized;
using PlayerCoastalCities = c6::requirements::PlayerCoastalCities;
using PlayerCompetingMinors = c6::requirements::PlayerCompetingMinors;
using PlayerConqueredXCityStates = c6::requirements::PlayerConqueredXCityStates;
using PlayerConqueringAllyingMinors = c6::requirements::PlayerConqueringAllyingMinors;
using PlayerDealEnacted = c6::requirements::PlayerDealEnacted;
using PlayerDeclaredWar = c6::requirements::PlayerDeclaredWar;
using PlayerDefaultDefeat = c6::victory::PlayerDefaultDefeat;
using PlayerDiploVPLead = c6::requirements::PlayerDiploVPLead;
using PlayerDistrictThreshold = c6::requirements::PlayerDistrictThreshold;
using PlayerDominationVictory = c6::requirements::PlayerDominationVictory;
using PlayerEnvironment = c6::requirements::PlayerEnvironment;
using PlayerEraAtLeast = c6::requirements::PlayerEraAtLeast;
using PlayerExploitation = c6::requirements::PlayerExploitation;
using PlayerExplorationLead = c6::requirements::PlayerExplorationLead;
using PlayerFavorLead = c6::requirements::PlayerFavorLead;
using PlayerFinishedResearch = c6::requirements::PlayerFinishedResearch;
using PlayerFoundedNoReligion = c6::requirements::PlayerFoundedNoReligion;
using PlayerFoundedOurReligion = c6::requirements::PlayerFoundedOurReligion;
using PlayerFoundedReligionWithBelief = c6::requirements::PlayerFoundedReligionWithBelief;
using PlayerGotFirstPlaceInEmergency = c6::requirements::PlayerGotFirstPlaceInEmergency;
using PlayerGotGreatPerson = c6::requirements::PlayerGotGreatPerson;
using PlayerGotHighTierScoreInEmergency = c6::requirements::PlayerGotHighTierScoreInEmergency;
using PlayerGotLowTierScoreInEmergency = c6::requirements::PlayerGotLowTierScoreInEmergency;
using PlayerHandicapAtOrAbove = c6::requirements::PlayerHandicapAtOrAbove;
using PlayerHappinessLead = c6::requirements::PlayerHappinessLead;
using PlayerHasActiveAllianceOfAtLeastLevel = c6::requirements::PlayerHasActiveAllianceOfAtLeastLevel;
using PlayerHasAtLeastNumBuildings = c6::requirements::PlayerHasAtLeastNumBuildings;
using PlayerHasAtLeastNumCities = c6::requirements::PlayerHasAtLeastNumCities;
using PlayerHasAtLeastNumMilitaryUnits = c6::requirements::PlayerHasAtLeastNumMilitaryUnits;
using PlayerHasBuilding = c6::requirements::PlayerHasBuilding;
using PlayerHasCityOnEmergencyPlotContinent = c6::requirements::PlayerHasCityOnEmergencyPlotContinent;
using PlayerHasCivic = c6::requirements::PlayerHasCivic;
using PlayerHasCivilizationOrLeaderTrait = c6::requirements::PlayerHasCivilizationOrLeaderTrait;
using PlayerHasCompStompVictory = c6::requirements::PlayerHasCompStompVictory;
using PlayerHasCompletedProject = c6::requirements::PlayerHasCompletedProject;
using PlayerHasDarkAge = c6::requirements::PlayerHasDarkAge;
using PlayerHasDesiredLuxury = c6::requirements::PlayerHasDesiredLuxury;
using PlayerHasDistrict = c6::requirements::PlayerHasDistrict;
using PlayerHasEnvoyWithEmergencyPlayer = c6::requirements::PlayerHasEnvoyWithEmergencyPlayer;
using PlayerHasFeature = c6::requirements::PlayerHasFeature;
using PlayerHasGivenInfluenceTokens = c6::requirements::PlayerHasGivenInfluenceTokens;
using PlayerHasGoldenAge = c6::requirements::PlayerHasGoldenAge;
using PlayerHasGoldenHordeVictory = c6::requirements::PlayerHasGoldenHordeVictory;
using PlayerHasGreatPerson = c6::requirements::PlayerHasGreatPerson;
using PlayerHasHighestRankInAnyVictory = c6::requirements::PlayerHasHighestRankInAnyVictory;
using PlayerHasHighestScore = c6::requirements::PlayerHasHighestScore;
using PlayerHasImprovement = c6::requirements::PlayerHasImprovement;
using PlayerHasManyAlliances = c6::requirements::PlayerHasManyAlliances;
using PlayerHasMet = c6::requirements::PlayerHasMet;
using PlayerHasMostPromotionClass = c6::requirements::PlayerHasMostPromotionClass;
using PlayerHasMostReligionFollowers = c6::requirements::PlayerHasMostReligionFollowers;
class PlayerHasMostWMDCityHits;
using PlayerHasPantheon = c6::requirements::PlayerHasPantheon;
using PlayerHasResourceImproved = c6::requirements::PlayerHasResourceImproved;
using PlayerHasResourceOwned = c6::requirements::PlayerHasResourceOwned;
using PlayerHasResourceVisibility = c6::requirements::PlayerHasResourceVisibility;
using PlayerHasSameGovernment = c6::requirements::PlayerHasSameGovernment;
using PlayerHasScienceVP = c6::requirements::PlayerHasScienceVP;
using PlayerHasTechnology = c6::requirements::PlayerHasTechnology;
using PlayerInJointEmergency = c6::requirements::PlayerInJointEmergency;
using PlayerIncomeLead = c6::requirements::PlayerIncomeLead;
using PlayerIsAtPeace = c6::requirements::PlayerIsAtPeace;
using PlayerIsAtPeaceWithAllMajors = c6::requirements::PlayerIsAtPeaceWithAllMajors;
using PlayerIsAtWar = c6::requirements::PlayerIsAtWar;
using PlayerIsAttacking = c6::combat::PlayerIsAttacking;
class PlayerIsBarbarian;
using PlayerIsCloseToVictory = c6::requirements::PlayerIsCloseToVictory;
class PlayerIsDifferentSecretSociety;
using PlayerIsEmergencyMemberWithScore = c6::requirements::PlayerIsEmergencyMemberWithScore;
using PlayerIsEmergencyTarget = c6::requirements::PlayerIsEmergencyTarget;
using PlayerIsHuman = c6::requirements::PlayerIsHuman;
class PlayerIsMajor;
using PlayerIsMinor = c6::requirements::PlayerIsMinor;
using PlayerIsNeighbor = c6::requirements::PlayerIsNeighbor;
using PlayerIsNotWarmonger = c6::requirements::PlayerIsNotWarmonger;
using PlayerIsReligionFounder = c6::requirements::PlayerIsReligionFounder;
using PlayerIsSameReligion = c6::requirements::PlayerIsSameReligion;
class PlayerIsSameSecretSociety;
using PlayerIsSameSex = c6::requirements::PlayerIsSameSex;
using PlayerIsSharingInfo = c6::requirements::PlayerIsSharingInfo;
using PlayerIsSuzerain = c6::requirements::PlayerIsSuzerain;
using PlayerIsSuzerainBonusEnabled = c6::requirements::PlayerIsSuzerainBonusEnabled;
using PlayerIsSuzerainOfX = c6::requirements::PlayerIsSuzerainOfX;
using PlayerIsSuzerainXType = c6::requirements::PlayerIsSuzerainXType;
using PlayerIsTeamMember = c6::requirements::PlayerIsTeamMember;
class PlayerLeaderTagMatches;
class PlayerLeaderTypeMatches;
using PlayerMajorityReligionIsOwner = c6::requirements::PlayerMajorityReligionIsOwner;
using PlayerMeetsScoreThreshold = c6::requirements::PlayerMeetsScoreThreshold;
using PlayerMetXTurnsAgo = c6::requirements::PlayerMetXTurnsAgo;
using PlayerMilitaryStrengthLead = c6::requirements::PlayerMilitaryStrengthLead;
using PlayerMountainCities = c6::requirements::PlayerMountainCities;
using PlayerNotCompetingMinors = c6::requirements::PlayerNotCompetingMinors;
using PlayerNotInvolvedMinors = c6::requirements::PlayerNotInvolvedMinors;
class PlayerNukeLover;
using PlayerOnNonHomeContinent = c6::requirements::PlayerOnNonHomeContinent;
using PlayerOwnsObject = c6::requirements::PlayerOwnsObject;
using PlayerPeacefulOnContinent = c6::requirements::PlayerPeacefulOnContinent;
using PlayerPillageLead = c6::requirements::PlayerPillageLead;
using PlayerPopulationLead = c6::requirements::PlayerPopulationLead;
using PlayerReligionNotReceived = c6::requirements::PlayerReligionNotReceived;
using PlayerReligionReceived = c6::requirements::PlayerReligionReceived;
using PlayerSharesHomeContinent = c6::requirements::PlayerSharesHomeContinent;
using PlayerStandingArmyLead = c6::requirements::PlayerStandingArmyLead;
using PlayerTourismLead = c6::requirements::PlayerTourismLead;
using PlayerTurnStarted = c6::requirements::PlayerTurnStarted;
using PlayerTypeMatches = c6::requirements::PlayerTypeMatches;
using PlayerWallThreshold = c6::requirements::PlayerWallThreshold;
using PlayerWithShieldOrOnIt = c6::requirements::PlayerWithShieldOrOnIt;
using PlayerYieldLead = c6::requirements::PlayerYieldLead;
using PlotAdjacentBuildingTypeMatches = c6::requirements::PlotAdjacentBuildingTypeMatches;
using PlotAdjacentDistrictTypeMatches = c6::requirements::PlotAdjacentDistrictTypeMatches;
using PlotAdjacentFeatureTypeMatches = c6::requirements::PlotAdjacentFeatureTypeMatches;
using PlotAdjacentFriendlyTerritory = c6::requirements::PlotAdjacentFriendlyTerritory;
using PlotAdjacentFriendlyUnitTagMatches = c6::requirements::PlotAdjacentFriendlyUnitTagMatches;
using PlotAdjacentFriendlyUnitTypeMatches = c6::requirements::PlotAdjacentFriendlyUnitTypeMatches;
using PlotAdjacentImprovementTypeMatches = c6::requirements::PlotAdjacentImprovementTypeMatches;
using PlotAdjacentResourceClassTypeMatches = c6::requirements::PlotAdjacentResourceClassTypeMatches;
using PlotAdjacentTerrainTypeMatches = c6::requirements::PlotAdjacentTerrainTypeMatches;
using PlotAdjacentToCoast = c6::requirements::PlotAdjacentToCoast;
using PlotAdjacentToLake = c6::requirements::PlotAdjacentToLake;
using PlotAdjacentToMountain = c6::requirements::PlotAdjacentToMountain;
using PlotAdjacentToNaturalWonder = c6::requirements::PlotAdjacentToNaturalWonder;
using PlotAdjacentToOwner = c6::requirements::PlotAdjacentToOwner;
using PlotAdjacentToOwnerAtWar = c6::requirements::PlotAdjacentToOwnerAtWar;
using PlotAdjacentToRiver = c6::requirements::PlotAdjacentToRiver;
using PlotAdjacentToWonder = c6::requirements::PlotAdjacentToWonder;
using PlotAdjacentUnitTypeMatches = c6::requirements::PlotAdjacentUnitTypeMatches;
using PlotAnyAdjacentResource = c6::requirements::PlotAnyAdjacentResource;
using PlotDistrictIsDefended = c6::requirements::PlotDistrictIsDefended;
using PlotDistrictIsFunctioning = c6::requirements::PlotDistrictIsFunctioning;
using PlotDistrictTagMatches = c6::requirements::PlotDistrictTagMatches;
using PlotDistrictTypeMatches = c6::requirements::PlotDistrictTypeMatches;
using PlotFeatureTagMatches = c6::requirements::PlotFeatureTagMatches;
using PlotFeatureTypeMatches = c6::requirements::PlotFeatureTypeMatches;
using PlotHasAnyDistrict = c6::requirements::PlotHasAnyDistrict;
using PlotHasAnyFeature = c6::requirements::PlotHasAnyFeature;
using PlotHasAnyImprovement = c6::requirements::PlotHasAnyImprovement;
using PlotHasAnyResource = c6::requirements::PlotHasAnyResource;
using PlotHasFallout = c6::cleanup_orders::PlotHasFallout;
using PlotImprovedResourceClassTypeMatches = c6::requirements::PlotImprovedResourceClassTypeMatches;
using PlotImprovementTagMatches = c6::requirements::PlotImprovementTagMatches;
using PlotImprovementTypeMatches = c6::requirements::PlotImprovementTypeMatches;
using PlotIsAppealBetween = c6::appeal::PlotIsAppealBetween;
using PlotIsCoast = c6::requirements::PlotIsCoast;
using PlotIsCoastalLand = c6::requirements::PlotIsCoastalLand;
using PlotIsFreshWater = c6::requirements::PlotIsFreshWater;
using PlotIsHills = c6::requirements::PlotIsHills;
using PlotIsImpassable = c6::requirements::PlotIsImpassable;
using PlotIsLake = c6::requirements::PlotIsLake;
using PlotIsMountain = c6::requirements::PlotIsMountain;
using PlotIsOwnerCapitalContinent = c6::requirements::PlotIsOwnerCapitalContinent;
using PlotNearCapital = c6::requirements::PlotNearCapital;
using PlotNearbyFriendlyUnitTagMatches = c6::requirements::PlotNearbyFriendlyUnitTagMatches;
using PlotPropertyMatches = c6::requirements::PlotPropertyMatches;
using PlotRequirement = c6::appeal::PlotRequirement;
using PlotResourceClassTypeMatches = c6::requirements::PlotResourceClassTypeMatches;
using PlotResourceTagMatches = c6::requirements::PlotResourceTagMatches;
using PlotResourceTypeMatches = c6::requirements::PlotResourceTypeMatches;
using PlotResourceVisible = c6::requirements::PlotResourceVisible;
using PlotTerrainClassMatches = c6::requirements::PlotTerrainClassMatches;
using PlotTerrainTypeMatches = c6::requirements::PlotTerrainTypeMatches;
using PlotUnitCityHasAnyDistrict = c6::requirements::PlotUnitCityHasAnyDistrict;
using PlotUnitCityHasDistrictSameOwner = c6::requirements::PlotUnitCityHasDistrictSameOwner;
using PlotUnitEmbarked = c6::requirements::PlotUnitEmbarked;
using PlotUnitFlanked = c6::requirements::PlotUnitFlanked;
using PlotUnitTypeMatches = c6::requirements::PlotUnitTypeMatches;
using PlotWonderEra = c6::requirements::PlotWonderEra;
class RandomValueLessThan;
using RequirementSetIsMet = c6::requirements::RequirementSetIsMet;
using ResidentEmbassy = c6::requirements::ResidentEmbassy;
using SimpleRequirement = c6::requirements::SimpleRequirement;
using SpecificLeaderEliminated = c6::requirements::SpecificLeaderEliminated;
using TeamConqueredXCityStates = c6::requirements::TeamConqueredXCityStates;
using TeamDiplomaticVictory = c6::victory::TeamDiplomaticVictory;
using TeamDominationVictory = c6::victory::TeamDominationVictory;
using TeamHasAncientRivalsVictory = c6::requirements::TeamHasAncientRivalsVictory;
using TeamHasHighestScore = c6::victory::TeamHasHighestScore;
using TeamHasMostPromotionClass = c6::requirements::TeamHasMostPromotionClass;
using TeamHasMostReligionFollowers = c6::requirements::TeamHasMostReligionFollowers;
using TeamHasMostTerritory = c6::requirements::TeamHasMostTerritory;
class TeamHasMostWMDCityHits;
using TouristsExceedStaycationers = c6::requirements::TouristsExceedStaycationers;
using TradeRouteBetweenAllianceMembers = c6::trade::TradeRouteBetweenAllianceMembers;
using TradeRouteBetweenEmergencyMemberAndTarget = c6::trade::TradeRouteBetweenEmergencyMemberAndTarget;
using TradeRouteBetweenEmergencyMembers = c6::trade::TradeRouteBetweenEmergencyMembers;
using TradeRouteDestinationIsCityState = c6::trade::TradeRouteDestinationIsCityState;
using UnitAdjacentToOwnerTerritory = c6::requirements::UnitAdjacentToOwnerTerritory;
using UnitDamageMinimum = c6::combat::UnitDamageMinimum;
class UnitDeathKilledBySpecificUnitType;
class UnitDeathKilledByUnit;
class UnitDeathSpecificUnitType;
using UnitDeathXTurnsAgo = c6::requirements::UnitDeathXTurnsAgo;
using UnitDomainMatches = c6::requirements::UnitDomainMatches;
using UnitEmbarked = c6::requirements::UnitEmbarked;
using UnitEraTypeMatches = c6::requirements::UnitEraTypeMatches;
class UnitFormationClassMatches;
using UnitHasAbility = c6::requirements::UnitHasAbility;
class UnitHasPromotion;
using UnitInEmergencyTargetTerritory = c6::requirements::UnitInEmergencyTargetTerritory;
using UnitInEnemyTerritory = c6::requirements::UnitInEnemyTerritory;
using UnitInFormation = c6::requirements::UnitInFormation;
using UnitInOwnerTerritory = c6::requirements::UnitInOwnerTerritory;
using UnitIsBarbarian = c6::requirements::UnitIsBarbarian;
using UnitIsCombat = c6::requirements::UnitIsCombat;
using UnitIsLevied = c6::requirements::UnitIsLevied;
using UnitNearReligiousCity = c6::requirements::UnitNearReligiousCity;
using UnitOnCoast = c6::requirements::UnitOnCoast;
using UnitOnHomeContinent = c6::requirements::UnitOnHomeContinent;
using UnitPlotHasNationalPark = c6::requirements::UnitPlotHasNationalPark;
using UnitPromotionClassMatches = c6::requirements::UnitPromotionClassMatches;
using UnitTagMatches = c6::requirements::UnitTagMatches;
using UnitTypeMatches = c6::requirements::UnitTypeMatches;
enum class EraAgeTypes : int;
struct GetCompStompScoreFunction {};
struct GetHordeScoreFunction {};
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
struct CriticalSection {};
class Job;
using JobListHandle = std::uintptr_t;
class JobSet;
struct MemoryBuffer {};
}

namespace Serialization {
class IStream;
class OStream;
}

namespace String {
struct Basic {};
struct BasicA {};
struct BasicU8 {};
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
