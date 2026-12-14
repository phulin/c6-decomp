#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game {

class Signals {
public:
    // XP2 declaration 0x2695140
    ~Signals();
private:
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnAnarchyBegins;  // 0x0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnArtifactExtracted;  // 0x18
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnBarbarianTribeCreated;  // 0x30
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnBarbarianTribeDestroyed;  // 0x48
    xp2::Type<"GameCore::Message::Signal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnBarbarianSpottedCity;  // 0x60
    xp2::Type<"GameCore::Message::Signal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnBarbarianRaidStarted;  // 0x78
    xp2::Type<"GameCore::Message::Signal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnBarbarianInvasionStarted;  // 0x90
    xp2::Type<"GameCore::Message::Signal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnBarbarianAttackAtCity;  // 0xa8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnUnitEnterBarbarianCamp;  // 0xc0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnBarbarianTribeConversionPointsChanged;  // 0xd8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnBarbarianTribeConvertedToCiv;  // 0xf0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnBarbarianTribeClaimedUniqueUnit;  // 0x108
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnBarbarianTribeStoleTech;  // 0x120
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnBarbarianTribeRaided;  // 0x138
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnBarbarianTribeHired;  // 0x150
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnBarbarianTribeBribed;  // 0x168
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnBarbarianTribeBribeExpired;  // 0x180
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnBarbarianTribeUnitRansomed;  // 0x198
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnBarbarianTribeIncited;  // 0x1b0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnBeliefAddedToReligion;  // 0x1c8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnBeliefAddedToPantheon;  // 0x1e0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnBuildingConstructed;  // 0x1f8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnBuildingDestroyed;  // 0x210
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnBuildingPillageChanged;  // 0x228
    xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnBuildingThemed;  // 0x240
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnCapturedUnitCoastalRaid;  // 0x258
    xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnCityBesieged;  // 0x270
    xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnCityBuilt;  // 0x288
    xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnCityFoundedNewContinent;  // 0x2a0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPreCityConquered;  // 0x2b8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnCityConquered;  // 0x2d0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnCityDestroyed;  // 0x2e8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnCityLiberated;  // 0x300
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnCityLoyaltyChanged;  // 0x318
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnCityLoyaltyChangedPreTransfer;  // 0x330
    xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnCityLoyaltyScoreChanged;  // 0x348
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnCityOccupied;  // 0x360
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnLastCityOccupied;  // 0x378
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnCityPopulationChanged;  // 0x390
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnCityRazed;  // 0x3a8
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnCityTransferred;  // 0x3c0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnCityCeded;  // 0x3d8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnCityReturned;  // 0x3f0
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnCapitalCityChanged;  // 0x408
    xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnCityChangesPantheon;  // 0x420
    xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnCityChangesReligion;  // 0x438
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnCityPowerChanged;  // 0x450
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnCityPowerGeneratedFromResource;  // 0x468
    xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnCityLostToDarkAge;  // 0x480
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnCivicCulturevated;  // 0x498
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnCivicBoostTriggered;  // 0x4b0
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnCombatOccurred;  // 0x4c8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnContaminationCleared;  // 0x4e0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnDiplomaticVPChanged;  // 0x4f8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnDisloyalCityKept;  // 0x510
    xp2::Type<"GameCore::Message::Signal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnDistrictConstructed;  // 0x528
    xp2::Type<"GameCore::Message::Signal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnDistrictPillaged;  // 0x540
    xp2::Type<"GameCore::Message::Signal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnDistrictRepaired;  // 0x558
    xp2::Type<"GameCore::Message::Signal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnDistrictDestroyed;  // 0x570
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnDealOffered;  // 0x588
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnDealEnacted;  // 0x5a0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnDealItemExpired;  // 0x5b8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnDealItemReneged;  // 0x5d0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnEncounterUnit;  // 0x5e8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnFaithEarned;  // 0x600
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnCheckNewFaithPurchases;  // 0x618
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnFeaturePlaced;  // 0x630
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnFeatureRemoved;  // 0x648
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnFindNewContinent;  // 0x660
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnFindWonder;  // 0x678
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnUnitFindNewContinent;  // 0x690
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnUnitFindWonder;  // 0x6a8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnGameEraChanged;  // 0x6c0
    xp2::Type<"GameCore::Message::Signal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnGameResumed;  // 0x6d8
    xp2::Type<"GameCore::Message::Signal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnGameStarted;  // 0x6f0
    xp2::Type<"GameCore::Message::Signal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnGameTurnStarted;  // 0x708
    xp2::Type<"GameCore::Message::Signal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnTurnPhaseStarted;  // 0x720
    xp2::Type<"GameCore::Message::Signal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnTurnPhaseEnded;  // 0x738
    xp2::Type<"GameCore::Message::Signal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnGameTurnEnded;  // 0x750
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnGovernmentEnacted;  // 0x768
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnGovernmentRetracted;  // 0x780
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnGreatPersonPointsChanged;  // 0x798
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnGreatPersonCreated;  // 0x7b0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnGreatPersonActivated;  // 0x7c8
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnImportResource;  // 0x7e0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnImprovementConstructed;  // 0x7f8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnImprovementPillaged;  // 0x810
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnImprovementRepaired;  // 0x828
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnImprovementDestroyed;  // 0x840
    xp2::Type<"GameCore::Message::Signal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnImprovementDestroyedByUnit;  // 0x858
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnInquisitionLaunched;  // 0x870
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnNationalParkConstructed;  // 0x888
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnNationalParkDestroyed;  // 0x8a0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnNewMajorityReligion;  // 0x8b8
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPillage;  // 0x8d0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlayerInitialized;  // 0x8e8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlayerDestroyed;  // 0x900
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlayerRevived;  // 0x918
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlayerIntroduced;  // 0x930
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlayerAgendaAdded;  // 0x948
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlayerPropertyChanged;  // 0x960
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlayerChangeEra;  // 0x978
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlayerTurnStarted;  // 0x990
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlayerTurnEnded;  // 0x9a8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlayerNewTurnPhaseStarted;  // 0x9c0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlayerTurnInitializationComplete;  // 0x9d8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlayerTreasuryChanged;  // 0x9f0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlayerDarkAgeChanged;  // 0xa08
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlayerGoldenAgeChanged;  // 0xa20
    xp2::Type<"GameCore::Message::Signal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnCommemorationBegun;  // 0xa38
    xp2::Type<"GameCore::Message::Signal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnCommemorationEnded;  // 0xa50
    xp2::Type<"GameCore::Message::Signal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPrideMomentComplimented;  // 0xa68
    xp2::Type<"GameCore::Message::Signal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnMomentRecorded;  // 0xa80
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnEmergencyAvailable;  // 0xa98
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnEmergencyStarted;  // 0xab0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnEmergencyEnded;  // 0xac8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnEmergencyRejected;  // 0xae0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnEmergencyMemberKilled;  // 0xaf8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnWorldCongressNormalStageThisPhase;  // 0xb10
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnWorldCongressSpecialStageThisPhase;  // 0xb28
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnWorldCongressReadyForStage1;  // 0xb40
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnWorldCongressReadyForStage2;  // 0xb58
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnWorldCongressReadyForStage3;  // 0xb70
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnWorldCongressResolutionBidSuccessful;  // 0xb88
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnWorldCongressResolutionVoteSuccessful;  // 0xba0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnWorldCongressResolutionApply;  // 0xbb8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnRiverFloodMitigated;  // 0xbd0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnCoastalFloodMitigated;  // 0xbe8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> TeamVictorious;  // 0xc00
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> PlayerDefeated;  // 0xc18
    xp2::Type<"GameCore::Message::Signal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnRandomEventDamage;  // 0xc30
    xp2::Type<"GameCore::Message::Signal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlayerHitByRandomEvent;  // 0xc48
    xp2::Type<"GameCore::Message::Signal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnRandomEventSeaLevel;  // 0xc60
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlayersMet;  // 0xc78
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlayerGaveInfluenceToken;  // 0xc90
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlayerSuzerainUniqueBonusDisableChanged;  // 0xca8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnWarDeclared;  // 0xcc0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPeaceDeclared;  // 0xcd8
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlayerDenounced;  // 0xcf0
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnDenounceEnded;  // 0xd08
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnFriendshipDeclared;  // 0xd20
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnFriendshipEnded;  // 0xd38
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnAllianceDeclared;  // 0xd50
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnAllianceEnded;  // 0xd68
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnAllianceLeveled;  // 0xd80
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnDefensivePactDeclared;  // 0xd98
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnDefensivePactEnded;  // 0xdb0
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnOpenBordersDeclared;  // 0xdc8
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnOpenBordersEnded;  // 0xde0
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnResearchAgreementDeclared;  // 0xdf8
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnResearchAgreementEnded;  // 0xe10
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnDemandReceived;  // 0xe28
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnDelegationEstablished;  // 0xe40
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnDelegationEnded;  // 0xe58
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnEmbassyEstablished;  // 0xe70
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnEmbassyEnded;  // 0xe88
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnDiplomaticVisibilityChanged;  // 0xea0
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnKudoSent;  // 0xeb8
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnWarningSent;  // 0xed0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnSpyCaptured;  // 0xee8
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnSpyDetected;  // 0xf00
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnNuclearWeaponDetonated;  // 0xf18
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnWMDCountChanged;  // 0xf30
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnSpyDisruptRocketry;  // 0xf48
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnSpyGreatWorkHeist;  // 0xf60
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnSpyRecruitPartisans;  // 0xf78
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnSpySabotageProduction;  // 0xf90
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnSpySiphonFunds;  // 0xfa8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnSpyStealTechBoost;  // 0xfc0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnSpyFabricateScandal;  // 0xfd8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnSpyFomentUnrest;  // 0xff0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnSpyNeutralizeGovernor;  // 0x1008
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnSpyBreachDam;  // 0x1020
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPromiseBroken;  // 0x1038
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPromiseKept;  // 0x1050
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnAiBeginWarPreparation;  // 0x1068
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnAiBeginMilitaryOperation;  // 0x1080
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnAiStrategyChange;  // 0x1098
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlotAppealChanged;  // 0x10b0
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlotRevealed;  // 0x10c8
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlotPurchased;  // 0x10e0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlotAnnexed;  // 0x10f8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlotAcquiredFromCultureBomb;  // 0x1110
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlotCityOwnershipChanged;  // 0x1128
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlotPropertyChanged;  // 0x1140
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >"> FalloutChanged;  // 0x1158
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlotPreSubmergedStateChanged;  // 0x1170
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlotSubmergedStateChanged;  // 0x1188
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPolicyEnacted;  // 0x11a0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPolicyRetracted;  // 0x11b8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPolicyObsoleted;  // 0x11d0
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnProjectStartedInCity;  // 0x11e8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnProjectAdvancedInCity;  // 0x1200
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlayerLevyMilitary;  // 0x1218
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlayerResourcesChanged;  // 0x1230
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnResourceHarvested;  // 0x1248
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnRelicReceived;  // 0x1260
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnRouteChanged;  // 0x1278
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlayerResourceVisibilityChanged;  // 0x1290
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlayerResourcesPlotVisibilityChanged;  // 0x12a8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnTileResourceVisibilityChanged;  // 0x12c0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnScienceVPChanged;  // 0x12d8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnTechnologyResearched;  // 0x12f0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnTechnologyBoostTriggered;  // 0x1308
    xp2::Type<"GameCore::Message::Signal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnResourceTraded;  // 0x1320
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnTradeRouteStarted;  // 0x1338
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnTradeRouteEnded;  // 0x1350
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >"> TradeRoutePlundered;  // 0x1368
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPotentialTradeRouteStarted;  // 0x1380
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPotentialTradeRouteEnded;  // 0x1398
    xp2::Type<"GameCore::Message::Signal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPotentialTradeRoutesCleared;  // 0x13b0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >"> TradePostToBeCreated;  // 0x13c8
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnTradingPostChanged;  // 0x13e0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnUnitAirLifted;  // 0x13f8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnUnitParadropped;  // 0x1410
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnUnitCreated;  // 0x1428
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnUnitInitialized;  // 0x1440
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnUnitCreatedInCity;  // 0x1458
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnUnitDestroyed;  // 0x1470
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnUnitDiscoveredVolcano;  // 0x1488
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnUnitKilledInCombat;  // 0x14a0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnUnitRetreated;  // 0x14b8
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnUnitReligiousHeal;  // 0x14d0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnUnitTriggerGoodyHut;  // 0x14e8
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlotTriggerGoodyHut;  // 0x1500
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >"> UnitHealed;  // 0x1518
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnUnitSacrificed;  // 0x1530
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnUnitTakeDefenseDamage;  // 0x1548
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnUnitAbilityEarned;  // 0x1560
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnUnitAbilityRevoked;  // 0x1578
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnUnitPromoted;  // 0x1590
    xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnCityWMDStrike;  // 0x15a8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnUnitWMDStrike;  // 0x15c0
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnWMDCityHitsChanged;  // 0x15d8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnWMDBuilt;  // 0x15f0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnUnitNamed;  // 0x1608
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnUnitPropertyChanged;  // 0x1620
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnUnitPromotionEarned;  // 0x1638
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> PostUnitPromotionEarned;  // 0x1650
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnUnitPromotionRevoked;  // 0x1668
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnUnitFormationChanged;  // 0x1680
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnUnitArmyFormed;  // 0x1698
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnUnitCorpsFormed;  // 0x16b0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnUnitLevied;  // 0x16c8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnUnitMoved;  // 0x16e0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnUnitTourismBomb;  // 0x16f8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnWonderStarted;  // 0x1710
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnWorldCircumnavigated;  // 0x1728
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPantheonFounded;  // 0x1740
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnReligionFounded;  // 0x1758
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnCityConverted;  // 0x1770
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnCityReligionChanged;  // 0x1788
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnGovernorEstablished;  // 0x17a0
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnGovernorAssignedToCity;  // 0x17b8
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnGovernorRemovedFromCity;  // 0x17d0
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnGovernorPromoted;  // 0x17e8
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnGovernorAppointed;  // 0x1800
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlayerDiscoveredSecretSociety;  // 0x1818
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlayerJoinedSecretSociety;  // 0x1830
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlayerLeftSecretSociety;  // 0x1848
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnMapInitialized;  // 0x1860
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlayerConnected;  // 0x1878
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlayerDisconnected;  // 0x1890
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnInitializeVisualState;  // 0x18a8
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnRestoreVisualState;  // 0x18c0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnMapGenerationComplete;  // 0x18d8
    xp2::Type<"GameCore::Message::Signal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnGameStateLocked;  // 0x18f0
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnCityRenamed;  // 0x1908
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnCityPropertyChanged;  // 0x1920
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnHeroCreated;  // 0x1938
    xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnHeroExpired;  // 0x1950
    xp2::Type<"GameCore::Message::Signal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnPlayerDiscoveredHero;  // 0x1968
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnResourceMonopolyGained;  // 0x1980
    xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnResourceMonopolyLost;  // 0x1998
    xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnGreatWorkAdded;  // 0x19b0
    xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> OnGreatWorkRemoved;  // 0x19c8
};

} // namespace xp2::GameCore::Game
