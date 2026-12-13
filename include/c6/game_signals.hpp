#pragma once

#if 0 // XP2 scaffold
// GameCore::Game::Signals
namespace GameCore::Game {
class Signals {
public:
    // XP2 declaration 0x2662470  stock constructor
    Signals();
    // XP2 declaration 0x2695140
    ~Signals();
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnAnarchyBegins;  // offset 0x0
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnArtifactExtracted;  // offset 0x18
    GameCore::Message::Signal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnBarbarianTribeCreated;  // offset 0x30
    GameCore::Message::Signal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnBarbarianTribeDestroyed;  // offset 0x48
    GameCore::Message::Signal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnBarbarianSpottedCity;  // offset 0x60
    GameCore::Message::Signal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnBarbarianRaidStarted;  // offset 0x78
    GameCore::Message::Signal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnBarbarianInvasionStarted;  // offset 0x90
    GameCore::Message::Signal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnBarbarianAttackAtCity;  // offset 0xa8
    GameCore::Message::Signal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitEnterBarbarianCamp;  // offset 0xc0
    GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnBarbarianTribeConversionPointsChanged;  // offset 0xd8
    GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnBarbarianTribeConvertedToCiv;  // offset 0xf0
    GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnBarbarianTribeClaimedUniqueUnit;  // offset 0x108
    GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnBarbarianTribeStoleTech;  // offset 0x120
    GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnBarbarianTribeRaided;  // offset 0x138
    GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnBarbarianTribeHired;  // offset 0x150
    GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnBarbarianTribeBribed;  // offset 0x168
    GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnBarbarianTribeBribeExpired;  // offset 0x180
    GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnBarbarianTribeUnitRansomed;  // offset 0x198
    GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnBarbarianTribeIncited;  // offset 0x1b0
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnBeliefAddedToReligion;  // offset 0x1c8
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnBeliefAddedToPantheon;  // offset 0x1e0
    GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnBuildingConstructed;  // offset 0x1f8
    GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnBuildingDestroyed;  // offset 0x210
    GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnBuildingPillageChanged;  // offset 0x228
    GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnBuildingThemed;  // offset 0x240
    GameCore::Message::Signal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnCapturedUnitCoastalRaid;  // offset 0x258
    GameCore::Message::Signal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityBesieged;  // offset 0x270
    GameCore::Message::Signal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityBuilt;  // offset 0x288
    GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityFoundedNewContinent;  // offset 0x2a0
    GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnPreCityConquered;  // offset 0x2b8
    GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityConquered;  // offset 0x2d0
    GameCore::Message::Signal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityDestroyed;  // offset 0x2e8
    GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityLiberated;  // offset 0x300
    GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityLoyaltyChanged;  // offset 0x318
    GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityLoyaltyChangedPreTransfer;  // offset 0x330
    GameCore::Message::Signal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityLoyaltyScoreChanged;  // offset 0x348
    GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityOccupied;  // offset 0x360
    GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnLastCityOccupied;  // offset 0x378
    GameCore::Message::Signal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityPopulationChanged;  // offset 0x390
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityRazed;  // offset 0x3a8
    GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityTransferred;  // offset 0x3c0
    GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityCeded;  // offset 0x3d8
    GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityReturned;  // offset 0x3f0
    GameCore::Message::Signal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnCapitalCityChanged;  // offset 0x408
    GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityChangesPantheon;  // offset 0x420
    GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityChangesReligion;  // offset 0x438
    GameCore::Message::Signal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityPowerChanged;  // offset 0x450
    GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityPowerGeneratedFromResource;  // offset 0x468
    GameCore::Message::Signal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityLostToDarkAge;  // offset 0x480
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnCivicCulturevated;  // offset 0x498
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnCivicBoostTriggered;  // offset 0x4b0
    GameCore::Message::Signal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> > OnCombatOccurred;  // offset 0x4c8
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > OnContaminationCleared;  // offset 0x4e0
    GameCore::Message::Signal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnDiplomaticVPChanged;  // offset 0x4f8
    GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnDisloyalCityKept;  // offset 0x510
    GameCore::Message::Signal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnDistrictConstructed;  // offset 0x528
    GameCore::Message::Signal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnDistrictPillaged;  // offset 0x540
    GameCore::Message::Signal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnDistrictRepaired;  // offset 0x558
    GameCore::Message::Signal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnDistrictDestroyed;  // offset 0x570
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > OnDealOffered;  // offset 0x588
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > OnDealEnacted;  // offset 0x5a0
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > OnDealItemExpired;  // offset 0x5b8
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > OnDealItemReneged;  // offset 0x5d0
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnEncounterUnit;  // offset 0x5e8
    GameCore::Message::Signal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> > OnFaithEarned;  // offset 0x600
    GameCore::Message::Signal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> > OnCheckNewFaithPurchases;  // offset 0x618
    GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnFeaturePlaced;  // offset 0x630
    GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnFeatureRemoved;  // offset 0x648
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnFindNewContinent;  // offset 0x660
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > OnFindWonder;  // offset 0x678
    GameCore::Message::Signal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitFindNewContinent;  // offset 0x690
    GameCore::Message::Signal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitFindWonder;  // offset 0x6a8
    GameCore::Message::Signal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnGameEraChanged;  // offset 0x6c0
    GameCore::Message::Signal<void (), GameCore::Message::SignalBase::CollectorDefault<void> > OnGameResumed;  // offset 0x6d8
    GameCore::Message::Signal<void (), GameCore::Message::SignalBase::CollectorDefault<void> > OnGameStarted;  // offset 0x6f0
    GameCore::Message::Signal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > OnGameTurnStarted;  // offset 0x708
    GameCore::Message::Signal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > OnTurnPhaseStarted;  // offset 0x720
    GameCore::Message::Signal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > OnTurnPhaseEnded;  // offset 0x738
    GameCore::Message::Signal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > OnGameTurnEnded;  // offset 0x750
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnGovernmentEnacted;  // offset 0x768
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnGovernmentRetracted;  // offset 0x780
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> > OnGreatPersonPointsChanged;  // offset 0x798
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnGreatPersonCreated;  // offset 0x7b0
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnGreatPersonActivated;  // offset 0x7c8
    GameCore::Message::Signal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnImportResource;  // offset 0x7e0
    GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> > OnImprovementConstructed;  // offset 0x7f8
    GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnImprovementPillaged;  // offset 0x810
    GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnImprovementRepaired;  // offset 0x828
    GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnImprovementDestroyed;  // offset 0x840
    GameCore::Message::Signal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnImprovementDestroyedByUnit;  // offset 0x858
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnInquisitionLaunched;  // offset 0x870
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > OnNationalParkConstructed;  // offset 0x888
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > OnNationalParkDestroyed;  // offset 0x8a0
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnNewMajorityReligion;  // offset 0x8b8
    GameCore::Message::Signal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnPillage;  // offset 0x8d0
    GameCore::Message::Signal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerInitialized;  // offset 0x8e8
    GameCore::Message::Signal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerDestroyed;  // offset 0x900
    GameCore::Message::Signal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerRevived;  // offset 0x918
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerIntroduced;  // offset 0x930
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerAgendaAdded;  // offset 0x948
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerPropertyChanged;  // offset 0x960
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerChangeEra;  // offset 0x978
    GameCore::Message::Signal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerTurnStarted;  // offset 0x990
    GameCore::Message::Signal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerTurnEnded;  // offset 0x9a8
    GameCore::Message::Signal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerNewTurnPhaseStarted;  // offset 0x9c0
    GameCore::Message::Signal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerTurnInitializationComplete;  // offset 0x9d8
    GameCore::Message::Signal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerTreasuryChanged;  // offset 0x9f0
    GameCore::Message::Signal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerDarkAgeChanged;  // offset 0xa08
    GameCore::Message::Signal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerGoldenAgeChanged;  // offset 0xa20
    GameCore::Message::Signal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnCommemorationBegun;  // offset 0xa38
    GameCore::Message::Signal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnCommemorationEnded;  // offset 0xa50
    GameCore::Message::Signal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPrideMomentComplimented;  // offset 0xa68
    GameCore::Message::Signal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnMomentRecorded;  // offset 0xa80
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnEmergencyAvailable;  // offset 0xa98
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnEmergencyStarted;  // offset 0xab0
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnEmergencyEnded;  // offset 0xac8
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnEmergencyRejected;  // offset 0xae0
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnEmergencyMemberKilled;  // offset 0xaf8
    GameCore::Message::Signal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> > OnWorldCongressNormalStageThisPhase;  // offset 0xb10
    GameCore::Message::Signal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> > OnWorldCongressSpecialStageThisPhase;  // offset 0xb28
    GameCore::Message::Signal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> > OnWorldCongressReadyForStage1;  // offset 0xb40
    GameCore::Message::Signal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> > OnWorldCongressReadyForStage2;  // offset 0xb58
    GameCore::Message::Signal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> > OnWorldCongressReadyForStage3;  // offset 0xb70
    GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnWorldCongressResolutionBidSuccessful;  // offset 0xb88
    GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> > OnWorldCongressResolutionVoteSuccessful;  // offset 0xba0
    GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnWorldCongressResolutionApply;  // offset 0xbb8
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnRiverFloodMitigated;  // offset 0xbd0
    GameCore::Message::Signal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnCoastalFloodMitigated;  // offset 0xbe8
    GameCore::Message::Signal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> > TeamVictorious;  // offset 0xc00
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> > PlayerDefeated;  // offset 0xc18
    GameCore::Message::Signal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> > OnRandomEventDamage;  // offset 0xc30
    GameCore::Message::Signal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerHitByRandomEvent;  // offset 0xc48
    GameCore::Message::Signal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnRandomEventSeaLevel;  // offset 0xc60
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayersMet;  // offset 0xc78
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerGaveInfluenceToken;  // offset 0xc90
    GameCore::Message::Signal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerSuzerainUniqueBonusDisableChanged;  // offset 0xca8
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnWarDeclared;  // offset 0xcc0
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnPeaceDeclared;  // offset 0xcd8
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerDenounced;  // offset 0xcf0
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnDenounceEnded;  // offset 0xd08
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnFriendshipDeclared;  // offset 0xd20
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnFriendshipEnded;  // offset 0xd38
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnAllianceDeclared;  // offset 0xd50
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnAllianceEnded;  // offset 0xd68
    GameCore::Message::Signal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnAllianceLeveled;  // offset 0xd80
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnDefensivePactDeclared;  // offset 0xd98
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnDefensivePactEnded;  // offset 0xdb0
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnOpenBordersDeclared;  // offset 0xdc8
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnOpenBordersEnded;  // offset 0xde0
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnResearchAgreementDeclared;  // offset 0xdf8
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnResearchAgreementEnded;  // offset 0xe10
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnDemandReceived;  // offset 0xe28
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnDelegationEstablished;  // offset 0xe40
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnDelegationEnded;  // offset 0xe58
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnEmbassyEstablished;  // offset 0xe70
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnEmbassyEnded;  // offset 0xe88
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnDiplomaticVisibilityChanged;  // offset 0xea0
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > OnKudoSent;  // offset 0xeb8
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > OnWarningSent;  // offset 0xed0
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnSpyCaptured;  // offset 0xee8
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnSpyDetected;  // offset 0xf00
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnNuclearWeaponDetonated;  // offset 0xf18
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnWMDCountChanged;  // offset 0xf30
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnSpyDisruptRocketry;  // offset 0xf48
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnSpyGreatWorkHeist;  // offset 0xf60
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnSpyRecruitPartisans;  // offset 0xf78
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnSpySabotageProduction;  // offset 0xf90
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnSpySiphonFunds;  // offset 0xfa8
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnSpyStealTechBoost;  // offset 0xfc0
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnSpyFabricateScandal;  // offset 0xfd8
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnSpyFomentUnrest;  // offset 0xff0
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnSpyNeutralizeGovernor;  // offset 0x1008
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnSpyBreachDam;  // offset 0x1020
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPromiseBroken;  // offset 0x1038
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPromiseKept;  // offset 0x1050
    GameCore::Message::Signal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnAiBeginWarPreparation;  // offset 0x1068
    GameCore::Message::Signal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> > OnAiBeginMilitaryOperation;  // offset 0x1080
    GameCore::Message::Signal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnAiStrategyChange;  // offset 0x1098
    GameCore::Message::Signal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlotAppealChanged;  // offset 0x10b0
    GameCore::Message::Signal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlotRevealed;  // offset 0x10c8
    GameCore::Message::Signal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlotPurchased;  // offset 0x10e0
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlotAnnexed;  // offset 0x10f8
    GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlotAcquiredFromCultureBomb;  // offset 0x1110
    GameCore::Message::Signal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlotCityOwnershipChanged;  // offset 0x1128
    GameCore::Message::Signal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlotPropertyChanged;  // offset 0x1140
    GameCore::Message::Signal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > FalloutChanged;  // offset 0x1158
    GameCore::Message::Signal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlotPreSubmergedStateChanged;  // offset 0x1170
    GameCore::Message::Signal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlotSubmergedStateChanged;  // offset 0x1188
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPolicyEnacted;  // offset 0x11a0
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPolicyRetracted;  // offset 0x11b8
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPolicyObsoleted;  // offset 0x11d0
    GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnProjectStartedInCity;  // offset 0x11e8
    GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnProjectAdvancedInCity;  // offset 0x1200
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerLevyMilitary;  // offset 0x1218
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerResourcesChanged;  // offset 0x1230
    GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnResourceHarvested;  // offset 0x1248
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnRelicReceived;  // offset 0x1260
    GameCore::Message::Signal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnRouteChanged;  // offset 0x1278
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerResourceVisibilityChanged;  // offset 0x1290
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerResourcesPlotVisibilityChanged;  // offset 0x12a8
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnTileResourceVisibilityChanged;  // offset 0x12c0
    GameCore::Message::Signal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnScienceVPChanged;  // offset 0x12d8
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnTechnologyResearched;  // offset 0x12f0
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnTechnologyBoostTriggered;  // offset 0x1308
    GameCore::Message::Signal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > OnResourceTraded;  // offset 0x1320
    GameCore::Message::Signal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > OnTradeRouteStarted;  // offset 0x1338
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnTradeRouteEnded;  // offset 0x1350
    GameCore::Message::Signal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > TradeRoutePlundered;  // offset 0x1368
    GameCore::Message::Signal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > OnPotentialTradeRouteStarted;  // offset 0x1380
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > OnPotentialTradeRouteEnded;  // offset 0x1398
    GameCore::Message::Signal<void (), GameCore::Message::SignalBase::CollectorDefault<void> > OnPotentialTradeRoutesCleared;  // offset 0x13b0
    GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > TradePostToBeCreated;  // offset 0x13c8
    GameCore::Message::Signal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnTradingPostChanged;  // offset 0x13e0
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitAirLifted;  // offset 0x13f8
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitParadropped;  // offset 0x1410
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitCreated;  // offset 0x1428
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitInitialized;  // offset 0x1440
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitCreatedInCity;  // offset 0x1458
    GameCore::Message::Signal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitDestroyed;  // offset 0x1470
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitDiscoveredVolcano;  // offset 0x1488
    GameCore::Message::Signal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitKilledInCombat;  // offset 0x14a0
    GameCore::Message::Signal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitRetreated;  // offset 0x14b8
    GameCore::Message::Signal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitReligiousHeal;  // offset 0x14d0
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitTriggerGoodyHut;  // offset 0x14e8
    GameCore::Message::Signal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlotTriggerGoodyHut;  // offset 0x1500
    GameCore::Message::Signal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > UnitHealed;  // offset 0x1518
    GameCore::Message::Signal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitSacrificed;  // offset 0x1530
    GameCore::Message::Signal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitTakeDefenseDamage;  // offset 0x1548
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitAbilityEarned;  // offset 0x1560
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitAbilityRevoked;  // offset 0x1578
    GameCore::Message::Signal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitPromoted;  // offset 0x1590
    GameCore::Message::Signal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityWMDStrike;  // offset 0x15a8
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitWMDStrike;  // offset 0x15c0
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnWMDCityHitsChanged;  // offset 0x15d8
    GameCore::Message::Signal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnWMDBuilt;  // offset 0x15f0
    GameCore::Message::Signal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitNamed;  // offset 0x1608
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitPropertyChanged;  // offset 0x1620
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitPromotionEarned;  // offset 0x1638
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > PostUnitPromotionEarned;  // offset 0x1650
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitPromotionRevoked;  // offset 0x1668
    GameCore::Message::Signal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitFormationChanged;  // offset 0x1680
    GameCore::Message::Signal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitArmyFormed;  // offset 0x1698
    GameCore::Message::Signal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitCorpsFormed;  // offset 0x16b0
    GameCore::Message::Signal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitLevied;  // offset 0x16c8
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitMoved;  // offset 0x16e0
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitTourismBomb;  // offset 0x16f8
    GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnWonderStarted;  // offset 0x1710
    GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > OnWorldCircumnavigated;  // offset 0x1728
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPantheonFounded;  // offset 0x1740
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnReligionFounded;  // offset 0x1758
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityConverted;  // offset 0x1770
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityReligionChanged;  // offset 0x1788
    GameCore::Message::Signal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnGovernorEstablished;  // offset 0x17a0
    GameCore::Message::Signal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnGovernorAssignedToCity;  // offset 0x17b8
    GameCore::Message::Signal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnGovernorRemovedFromCity;  // offset 0x17d0
    GameCore::Message::Signal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnGovernorPromoted;  // offset 0x17e8
    GameCore::Message::Signal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnGovernorAppointed;  // offset 0x1800
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerDiscoveredSecretSociety;  // offset 0x1818
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerJoinedSecretSociety;  // offset 0x1830
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerLeftSecretSociety;  // offset 0x1848
    GameCore::Message::Signal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnMapInitialized;  // offset 0x1860
    GameCore::Message::Signal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerConnected;  // offset 0x1878
    GameCore::Message::Signal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerDisconnected;  // offset 0x1890
    GameCore::Message::Signal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> > OnInitializeVisualState;  // offset 0x18a8
    GameCore::Message::Signal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> > OnRestoreVisualState;  // offset 0x18c0
    GameCore::Message::Signal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnMapGenerationComplete;  // offset 0x18d8
    GameCore::Message::Signal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnGameStateLocked;  // offset 0x18f0
    GameCore::Message::Signal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityRenamed;  // offset 0x1908
    GameCore::Message::Signal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityPropertyChanged;  // offset 0x1920
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnHeroCreated;  // offset 0x1938
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnHeroExpired;  // offset 0x1950
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerDiscoveredHero;  // offset 0x1968
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnResourceMonopolyGained;  // offset 0x1980
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnResourceMonopolyLost;  // offset 0x1998
    GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnGreatWorkAdded;  // offset 0x19b0
    GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnGreatWorkRemoved;  // offset 0x19c8
};
}
#endif // XP2 scaffold
