#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Barbarian { class Instance; }
namespace GameCore::City { class Instance; }
namespace GameCore::Combat { class Results; }
namespace GameCore::Congress { class Manager; }
namespace GameCore::Congress { class Resolution; }
namespace GameCore::Diplomacy::Deal { class Instance; }
namespace GameCore::Diplomacy::Deal::Item { class Instance; }
namespace GameCore::District { class Instance; }
namespace GameCore::Game { struct PlayerRandomDamageArray; }
namespace GameCore::Governor { class Instance; }
namespace GameCore { struct ImprovementInitializationParameters; }
namespace GameCore::Map { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Component_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game {

class Signals {
public:
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnAnarchyBegins;
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnArtifactExtracted;
    GameCore::Message::Signal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnBarbarianTribeCreated;
    GameCore::Message::Signal<void (GameCore::Barbarian::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnBarbarianTribeDestroyed;
    GameCore::Message::Signal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnBarbarianSpottedCity;
    GameCore::Message::Signal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnBarbarianRaidStarted;
    GameCore::Message::Signal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnBarbarianInvasionStarted;
    GameCore::Message::Signal<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnBarbarianAttackAtCity;
    GameCore::Message::Signal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitEnterBarbarianCamp;
    GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnBarbarianTribeConversionPointsChanged;
    GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnBarbarianTribeConvertedToCiv;
    GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnBarbarianTribeClaimedUniqueUnit;
    GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnBarbarianTribeStoleTech;
    GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnBarbarianTribeRaided;
    GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnBarbarianTribeHired;
    GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnBarbarianTribeBribed;
    GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnBarbarianTribeBribeExpired;
    GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnBarbarianTribeUnitRansomed;
    GameCore::Message::Signal<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnBarbarianTribeIncited;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnBeliefAddedToReligion;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnBeliefAddedToPantheon;
    GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnBuildingConstructed;
    GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnBuildingDestroyed;
    GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnBuildingPillageChanged;
    GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnBuildingThemed;
    GameCore::Message::Signal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnCapturedUnitCoastalRaid;
    GameCore::Message::Signal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityBesieged;
    GameCore::Message::Signal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityBuilt;
    GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityFoundedNewContinent;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnPreCityConquered;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityConquered;
    GameCore::Message::Signal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityDestroyed;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityLiberated;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityLoyaltyChanged;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityLoyaltyChangedPreTransfer;
    GameCore::Message::Signal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityLoyaltyScoreChanged;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityOccupied;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnLastCityOccupied;
    GameCore::Message::Signal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityPopulationChanged;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityRazed;
    GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityTransferred;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityCeded;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityReturned;
    GameCore::Message::Signal<void (const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnCapitalCityChanged;
    GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityChangesPantheon;
    GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityChangesReligion;
    GameCore::Message::Signal<void (const GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityPowerChanged;
    GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityPowerGeneratedFromResource;
    GameCore::Message::Signal<void (GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityLostToDarkAge;
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnCivicCulturevated;
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnCivicBoostTriggered;
    GameCore::Message::Signal<void (const GameCore::Combat::Results &), GameCore::Message::SignalBase::CollectorDefault<void> > OnCombatOccurred;
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > OnContaminationCleared;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnDiplomaticVPChanged;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnDisloyalCityKept;
    GameCore::Message::Signal<void (GameCore::District::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnDistrictConstructed;
    GameCore::Message::Signal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnDistrictPillaged;
    GameCore::Message::Signal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnDistrictRepaired;
    GameCore::Message::Signal<void (GameCore::District::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnDistrictDestroyed;
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > OnDealOffered;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > OnDealEnacted;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > OnDealItemExpired;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > OnDealItemReneged;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnEncounterUnit;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> > OnFaithEarned;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> > OnCheckNewFaithPurchases;
    GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnFeaturePlaced;
    GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnFeatureRemoved;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnFindNewContinent;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > OnFindWonder;
    GameCore::Message::Signal<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitFindNewContinent;
    GameCore::Message::Signal<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitFindWonder;
    GameCore::Message::Signal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnGameEraChanged;
    GameCore::Message::Signal<void (), GameCore::Message::SignalBase::CollectorDefault<void> > OnGameResumed;
    GameCore::Message::Signal<void (), GameCore::Message::SignalBase::CollectorDefault<void> > OnGameStarted;
    GameCore::Message::Signal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > OnGameTurnStarted;
    GameCore::Message::Signal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > OnTurnPhaseStarted;
    GameCore::Message::Signal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > OnTurnPhaseEnded;
    GameCore::Message::Signal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > OnGameTurnEnded;
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnGovernmentEnacted;
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnGovernmentRetracted;
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>), GameCore::Message::SignalBase::CollectorDefault<void> > OnGreatPersonPointsChanged;
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnGreatPersonCreated;
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnGreatPersonActivated;
    GameCore::Message::Signal<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnImportResource;
    GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &), GameCore::Message::SignalBase::CollectorDefault<void> > OnImprovementConstructed;
    GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnImprovementPillaged;
    GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnImprovementRepaired;
    GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnImprovementDestroyed;
    GameCore::Message::Signal<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnImprovementDestroyedByUnit;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnInquisitionLaunched;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > OnNationalParkConstructed;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > OnNationalParkDestroyed;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnNewMajorityReligion;
    GameCore::Message::Signal<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnPillage;
    GameCore::Message::Signal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerInitialized;
    GameCore::Message::Signal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerDestroyed;
    GameCore::Message::Signal<void (const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerRevived;
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerIntroduced;
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerAgendaAdded;
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerPropertyChanged;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerChangeEra;
    GameCore::Message::Signal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerTurnStarted;
    GameCore::Message::Signal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerTurnEnded;
    GameCore::Message::Signal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerNewTurnPhaseStarted;
    GameCore::Message::Signal<void (GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerTurnInitializationComplete;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerTreasuryChanged;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerDarkAgeChanged;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerGoldenAgeChanged;
    GameCore::Message::Signal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnCommemorationBegun;
    GameCore::Message::Signal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnCommemorationEnded;
    GameCore::Message::Signal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPrideMomentComplimented;
    GameCore::Message::Signal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnMomentRecorded;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnEmergencyAvailable;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnEmergencyStarted;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnEmergencyEnded;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnEmergencyRejected;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnEmergencyMemberKilled;
    GameCore::Message::Signal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> > OnWorldCongressNormalStageThisPhase;
    GameCore::Message::Signal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> > OnWorldCongressSpecialStageThisPhase;
    GameCore::Message::Signal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> > OnWorldCongressReadyForStage1;
    GameCore::Message::Signal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> > OnWorldCongressReadyForStage2;
    GameCore::Message::Signal<void (GameCore::Congress::Manager &), GameCore::Message::SignalBase::CollectorDefault<void> > OnWorldCongressReadyForStage3;
    GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnWorldCongressResolutionBidSuccessful;
    GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> > OnWorldCongressResolutionVoteSuccessful;
    GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnWorldCongressResolutionApply;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnRiverFloodMitigated;
    GameCore::Message::Signal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnCoastalFloodMitigated;
    GameCore::Message::Signal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> > TeamVictorious;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> > PlayerDefeated;
    GameCore::Message::Signal<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &), GameCore::Message::SignalBase::CollectorDefault<void> > OnRandomEventDamage;
    GameCore::Message::Signal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerHitByRandomEvent;
    GameCore::Message::Signal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnRandomEventSeaLevel;
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayersMet;
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerGaveInfluenceToken;
    GameCore::Message::Signal<void (GameCore::Player::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerSuzerainUniqueBonusDisableChanged;
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnWarDeclared;
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnPeaceDeclared;
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerDenounced;
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnDenounceEnded;
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnFriendshipDeclared;
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnFriendshipEnded;
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnAllianceDeclared;
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnAllianceEnded;
    GameCore::Message::Signal<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnAllianceLeveled;
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnDefensivePactDeclared;
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnDefensivePactEnded;
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnOpenBordersDeclared;
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnOpenBordersEnded;
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnResearchAgreementDeclared;
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnResearchAgreementEnded;
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnDemandReceived;
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnDelegationEstablished;
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnDelegationEnded;
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnEmbassyEstablished;
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnEmbassyEnded;
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnDiplomaticVisibilityChanged;
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > OnKudoSent;
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > OnWarningSent;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnSpyCaptured;
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnSpyDetected;
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnNuclearWeaponDetonated;
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnWMDCountChanged;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnSpyDisruptRocketry;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnSpyGreatWorkHeist;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnSpyRecruitPartisans;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnSpySabotageProduction;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnSpySiphonFunds;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnSpyStealTechBoost;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnSpyFabricateScandal;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnSpyFomentUnrest;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnSpyNeutralizeGovernor;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnSpyBreachDam;
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPromiseBroken;
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPromiseKept;
    GameCore::Message::Signal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnAiBeginWarPreparation;
    GameCore::Message::Signal<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *), GameCore::Message::SignalBase::CollectorDefault<void> > OnAiBeginMilitaryOperation;
    GameCore::Message::Signal<void (const GameCore::Player::Instance &, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnAiStrategyChange;
    GameCore::Message::Signal<void (const GameCore::Map::Plot::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlotAppealChanged;
    GameCore::Message::Signal<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlotRevealed;
    GameCore::Message::Signal<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlotPurchased;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlotAnnexed;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlotAcquiredFromCultureBomb;
    GameCore::Message::Signal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlotCityOwnershipChanged;
    GameCore::Message::Signal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlotPropertyChanged;
    GameCore::Message::Signal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > FalloutChanged;
    GameCore::Message::Signal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlotPreSubmergedStateChanged;
    GameCore::Message::Signal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlotSubmergedStateChanged;
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPolicyEnacted;
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPolicyRetracted;
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPolicyObsoleted;
    GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnProjectStartedInCity;
    GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnProjectAdvancedInCity;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerLevyMilitary;
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerResourcesChanged;
    GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnResourceHarvested;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnRelicReceived;
    GameCore::Message::Signal<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnRouteChanged;
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerResourceVisibilityChanged;
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerResourcesPlotVisibilityChanged;
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnTileResourceVisibilityChanged;
    GameCore::Message::Signal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnScienceVPChanged;
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnTechnologyResearched;
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnTechnologyBoostTriggered;
    GameCore::Message::Signal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > OnResourceTraded;
    GameCore::Message::Signal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > OnTradeRouteStarted;
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnTradeRouteEnded;
    GameCore::Message::Signal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > TradeRoutePlundered;
    GameCore::Message::Signal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > OnPotentialTradeRouteStarted;
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> > OnPotentialTradeRouteEnded;
    GameCore::Message::Signal<void (), GameCore::Message::SignalBase::CollectorDefault<void> > OnPotentialTradeRoutesCleared;
    GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::Player::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > TradePostToBeCreated;
    GameCore::Message::Signal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnTradingPostChanged;
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitAirLifted;
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitParadropped;
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitCreated;
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitInitialized;
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitCreatedInCity;
    GameCore::Message::Signal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitDestroyed;
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitDiscoveredVolcano;
    GameCore::Message::Signal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitKilledInCombat;
    GameCore::Message::Signal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitRetreated;
    GameCore::Message::Signal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitReligiousHeal;
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitTriggerGoodyHut;
    GameCore::Message::Signal<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlotTriggerGoodyHut;
    GameCore::Message::Signal<void (const GameCore::Unit::Instance *, int, int), GameCore::Message::SignalBase::CollectorDefault<void> > UnitHealed;
    GameCore::Message::Signal<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitSacrificed;
    GameCore::Message::Signal<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitTakeDefenseDamage;
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitAbilityEarned;
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitAbilityRevoked;
    GameCore::Message::Signal<void (const GameCore::Unit::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitPromoted;
    GameCore::Message::Signal<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityWMDStrike;
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitWMDStrike;
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnWMDCityHitsChanged;
    GameCore::Message::Signal<void (GameCore::Player::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnWMDBuilt;
    GameCore::Message::Signal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitNamed;
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitPropertyChanged;
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitPromotionEarned;
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > PostUnitPromotionEarned;
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitPromotionRevoked;
    GameCore::Message::Signal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitFormationChanged;
    GameCore::Message::Signal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitArmyFormed;
    GameCore::Message::Signal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitCorpsFormed;
    GameCore::Message::Signal<void (GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitLevied;
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitMoved;
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnUnitTourismBomb;
    GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnWonderStarted;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > OnWorldCircumnavigated;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPantheonFounded;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnReligionFounded;
    GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityConverted;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityReligionChanged;
    GameCore::Message::Signal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnGovernorEstablished;
    GameCore::Message::Signal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnGovernorAssignedToCity;
    GameCore::Message::Signal<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnGovernorRemovedFromCity;
    GameCore::Message::Signal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnGovernorPromoted;
    GameCore::Message::Signal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnGovernorAppointed;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerDiscoveredSecretSociety;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerJoinedSecretSociety;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerLeftSecretSociety;
    GameCore::Message::Signal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > OnMapInitialized;
    GameCore::Message::Signal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerConnected;
    GameCore::Message::Signal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerDisconnected;
    GameCore::Message::Signal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> > OnInitializeVisualState;
    GameCore::Message::Signal<void (GameCore::Game::Component::VisualStateSequence, bool &), GameCore::Message::SignalBase::CollectorDefault<void> > OnRestoreVisualState;
    GameCore::Message::Signal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnMapGenerationComplete;
    GameCore::Message::Signal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> > OnGameStateLocked;
    GameCore::Message::Signal<void (const GameCore::City::Instance &), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityRenamed;
    GameCore::Message::Signal<void (const GameCore::City::Instance *, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> > OnCityPropertyChanged;
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnHeroCreated;
    GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnHeroExpired;
    GameCore::Message::Signal<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnPlayerDiscoveredHero;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnResourceMonopolyGained;
    GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnResourceMonopolyLost;
    GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnGreatWorkAdded;
    GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > OnGreatWorkRemoved;
};

} // namespace GameCore::Game
