#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Context/Achievements.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Interfaces/IAchievements1.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "Types/Vector.inl"

namespace Platform {
int strcmp(const char*, const char*);
}

namespace GameCore::Context {

// Linux XP2 RVA 0x28ecc00
Achievements::Achievements(Context::Instance* context)
    : m_Context(context),
      m_Started(false),
      m_aiTurnLastCivicBoost(64, -1),
      m_aiTurnLastTechBoost(64, -1),
      m_aiNumCivicBoostsThisTurn(64, 0),
      m_aiNumTechBoostsThisTurn(64, 0),
      m_aiTurnFormalWar(64, -1),
      m_aiTurnSurpriseWar(64, -1),
      m_aiEmergencies(64, 0),
      m_aiGoldenAges(64, 0),
      m_aiGoldenAgeEra(64, -1),
      m_aiUnitsTrained(64, 0),
      m_aiCitiesConquered(64, 0),
      m_aiCarbonRecaptures(64, 0),
      m_aiNobelBits(64, 0),
      m_aiPlagueDoctorsTrained(64, 0),
      m_bDarwin(false),
      m_bNewton(false),
      m_bCometStrike(false),
      m_iPlayerCitiesLostInDarkAge(0),
      m_iPlayerTechBoostsPastCurrentEra(0),
      m_DidoMoveContinents(5, static_cast<uint>(-1)),
      m_CitiesWithFullHealthPerTurn(),
      m_DistrictsPillagedByRandomEvents(),
      m_OnTeamVictoriousHandle(),
      m_PlayerDefeatedHandle(),
      m_OnCivicBoostTriggeredHandle(),
      m_OnTechnologyBoostTriggeredHandle(),
      m_OnInquisitionLaunchedHandle(),
      m_OnSpyGreatWorkHeistHandle(),
      m_OnGreatPersonActivatedHandle(),
      m_OnPlayerGaveInfluenceTokenHandle(),
      m_OnGovernmentEnactedHandle(),
      m_OnImprovementConstructedHandle(),
      m_OnUnitFormationChangedHandle(),
      m_OnContaminationClearedHandle(),
      m_OnDiplomaticVisibilityChangedHandle(),
      m_OnUnitCreatedHandle(),
      m_OnUnitCreatedInCityHandle(),
      m_OnUnitArmyFormedHandle(),
      m_OnCityPopulationChangedHandle(),
      m_OnCityLostToDarkAgeHandle(),
      m_OnUnitWMDStrikeHandle(),
      m_OnUnitNamedHandle(),
      m_OnImportResourceHandle(),
      m_OnUnitAirLiftedHandle(),
      m_OnWarDeclaredHandle(),
      m_OnPlayerTurnInitializationCompleteHandle(),
      m_OnCityBuiltHandle(),
      m_OnCombatOccurredHandle(),
      m_OnNationalParkConstructedHandle(),
      m_OnPlayerLevyMilitaryHandle(),
      m_OnBuildingConstructedHandle(),
      m_OnCityBesiegedHandle(),
      m_OnDistrictConstructedHandle(),
      m_OnPreCityConqueredHandle(),
      m_OnCityConqueredHandle(),
      m_OnCapturedUnitCoastalRaidHandle(),
      m_OnPlotAcquiredFromCultureBomb(),
      m_OnUnitPromotionEarned(),
      m_OnCityChangesReligion(),
      m_OnUnitReligiousHeal(),
      m_OnPolicyEnactedHandle(),
      m_OnEmergencyStartedHandle(),
      m_OnEmergencyEndedHandle(),
      m_OnSpyNeutralizeGovernorHandle(),
      m_OnGovernorPromotedHandle(),
      m_OnPlayerGoldenAgeChangedHandle(),
      m_OnPlayerDarkAgeChangedHandle(),
      m_OnCityReligionChangedHandle(),
      m_OnAllianceLeveledHandle(),
      m_OnAllianceDeclaredHandle(),
      m_OnGovernorEstablishedHandle(),
      m_OnMomementRecordedHandle(),
      m_OnDealEnactedHandle(),
      m_OnCommemorationBegunHandle(),
      m_OnCityLoyaltyChangedHandle(),
      m_OnDisloyalCityKeptHandle(),
      m_OnUnitDiscoveredVolcanoHandle(),
      m_OnCapitalCityChangedHandle(),
      m_OnUnitKilledInCombatHandle(),
      m_OnTradeRouteStartedHandle(),
      m_OnGameTurnStartedHandle(),
      m_OnUnitTourismBomb(),
      m_OnProjectAdvancedInCityHandle(),
      m_OnTechnologyResearchedHandle(),
      m_OnCityRenamedHandle(),
      m_OnPlayerHitByRandomEventHandle(),
      m_OnWorldCongressResolutionApplyHandle(),
      m_OnUnitMovedEventHandle(),
      m_OnRandomEventDamageEventHandle(),
      m_OnPlotPreSubmergedStateChangedHandle(),
      m_OnUnitSacrificed(),
      m_OnHeroCreated(),
      m_OnBarbarianTribeRaided(),
      m_OnBarbarianTribeHired(),
      m_OnBarbarianTribeBribed(),
      m_OnBarbarianTribeUnitRansomed(),
      m_OnBarbarianTribeIncited(),
      m_OnTradingPostChanged(),
      m_OnUnitTakeDefenseDamage() {}

// Linux XP2 RVA 0x28edbe0
void Achievements::Reset() {
    m_aiTurnLastCivicBoost.assign(64, -1);
    m_aiTurnLastTechBoost.assign(64, -1);
    m_aiTurnFormalWar.assign(64, -1);
    m_aiTurnSurpriseWar.assign(64, -1);
    m_aiNumCivicBoostsThisTurn.assign(64, 0);
    m_aiNumTechBoostsThisTurn.assign(64, 0);
    m_aiGoldenAges.assign(64, 0);
    m_aiGoldenAgeEra.assign(64, -1);
    m_bDarwin = false;
    m_bNewton = false;
    m_bCometStrike = false;
    m_DidoMoveContinents.assign(5, static_cast<uint>(-1));
    m_aiUnitsTrained.assign(64, 0);
    m_aiCitiesConquered.assign(64, 0);
    m_aiCarbonRecaptures.assign(64, 0);
    m_aiNobelBits.assign(64, 0);
    m_aiPlagueDoctorsTrained.assign(64, 0);
    m_iPlayerCitiesLostInDarkAge = 0;
    m_iPlayerTechBoostsPastCurrentEra = 0;
}

// Linux XP2 RVA 0x28edda0
Achievements::~Achievements() {}

// Linux XP2 RVA 0x28ee210
bool Achievements::StartupGame() {
#ifndef C6_HEADLESS  // The harness records no achievements
    if (m_Context) {
        if (auto* game = m_Context->GetGame()) {
            auto& signals = game->GetSignals();
            m_OnAllianceDeclaredHandle = signals.OnAllianceDeclared.Subscribe(
                [this](const Player::Instance* pPlayer1, const Player::Instance* pPlayer2, AllianceTypes eAlliance) {
                    OnAllianceDeclared(pPlayer1, pPlayer2, eAlliance);
                });
            m_OnAllianceLeveledHandle = signals.OnAllianceLeveled.Subscribe(
                [this](Player::Instance& pPlayer1, Player::Instance& pPlayer2, int iLevel) {
                    OnAllianceLeveled(pPlayer1, pPlayer2, iLevel);
                });
            m_OnBuildingConstructedHandle = signals.OnBuildingConstructed.Subscribe(
                [this](City::Instance* pCity, BuildingTypes eBuilding, int iLocation, bool bFinished) {
                    OnBuildingConstructed(pCity, eBuilding, iLocation, bFinished);
                });
            m_OnCapturedUnitCoastalRaidHandle = signals.OnCapturedUnitCoastalRaid.Subscribe(
                [this](const Unit::Instance* pkCapturingUnit, const Unit::Instance* pkCapturedUnit) {
                    OnCapturedUnitCoastalRaid(pkCapturingUnit, pkCapturedUnit);
                });
            m_OnCityBesiegedHandle = signals.OnCityBesieged.Subscribe(
                [this](City::Instance* pCity) { OnCityBesieged(pCity); });
            m_OnCityBuiltHandle = signals.OnCityBuilt.Subscribe(
                [this](City::Instance* pCity, bool bCopiedCity) { OnCityBuilt(pCity, bCopiedCity); });
            m_OnCityChangesReligion = signals.OnCityChangesReligion.Subscribe(
                Message::Slot(this, &Achievements::OnCityChangesReligion));
            m_OnPreCityConqueredHandle = signals.OnPreCityConquered.Subscribe(
                [this](PlayerTypes eCapturingPlayer, const City::Instance* pkCity, const Unit::Instance* pkCapturingUnit) {
                    OnPreCityConquered(eCapturingPlayer, pkCity, pkCapturingUnit);
                });
            m_OnCityConqueredHandle = signals.OnCityConquered.Subscribe(
                [this](PlayerTypes ePreviousOwner, const City::Instance* pkCity) {
                    OnCityConquered(ePreviousOwner, pkCity);
                });
            m_OnCityLoyaltyChangedHandle = signals.OnCityLoyaltyChangedPreTransfer.Subscribe(
                [this](PlayerTypes ePlayer, const City::Instance* pCity) { OnCityLoyaltyChanged(ePlayer, pCity); });
            m_OnCityReligionChangedHandle = signals.OnCityReligionChanged.Subscribe(
                [this](PlayerTypes ePlayer, Player::Instance& pPlayer2, ReligionTypes eMajority) {
                    OnCityReligionChanged(ePlayer, pPlayer2, eMajority);
                });
            m_OnCityPopulationChangedHandle = signals.OnCityPopulationChanged.Subscribe(
                [this](const City::Instance* pkCity, int change) { OnCityPopulationChanged(pkCity, change); });
            m_OnCityLostToDarkAgeHandle = signals.OnCityLostToDarkAge.Subscribe(
                [this](City::Instance* pkCity) { OnCityLostToDarkAge(pkCity); });
            m_OnCivicBoostTriggeredHandle = signals.OnCivicBoostTriggered.Subscribe(
                [this](Player::Instance* pkPlayer, CivicTypes eCivic) { OnCivicBoostTriggered(pkPlayer, eCivic); });
            m_OnCombatOccurredHandle = signals.OnCombatOccurred.Subscribe(
                [this](const Combat::Results& res) { OnCombatOccurred(res); });
            m_OnCommemorationBegunHandle = signals.OnCommemorationBegun.Subscribe(
                [this](CommemorationTypes eCommemoration, PlayerTypes ePlayer) {
                    OnCommemorationBegun(eCommemoration, ePlayer);
                });
            m_OnContaminationClearedHandle = signals.OnContaminationCleared.Subscribe(
                [this](Unit::Instance* pUnit, const Map::Plot::Instance* pPlot, Player::Instance& pkPlayer) {
                    OnContaminationCleared(pUnit, pPlot, pkPlayer);
                });
            m_OnDealEnactedHandle = signals.OnDealEnacted.Subscribe(
                [this](PlayerTypes a, PlayerTypes b, const Diplomacy::Deal::Instance& deal) { OnDealEnacted(a, b, deal); });
            m_OnDiplomaticVisibilityChangedHandle = signals.OnDiplomaticVisibilityChanged.Subscribe(
                [this](const Player::Instance* pkViewingPlayer, const Player::Instance* pkViewedPlayer) {
                    OnDiplomaticVisibilityChanged(pkViewingPlayer, pkViewedPlayer);
                });
            m_OnDisloyalCityKeptHandle = signals.OnDisloyalCityKept.Subscribe(
                [this](PlayerTypes ePlayer, const City::Instance* pCity) { OnDisloyalCityKept(ePlayer, pCity); });
            m_OnDistrictConstructedHandle = signals.OnDistrictConstructed.Subscribe(
                [this](District::Instance* pDistrict, bool) { OnDistrictConstructed(pDistrict); });
            m_OnEmergencyStartedHandle = signals.OnEmergencyStarted.Subscribe(
                [this](PlayerTypes ePlayer, EmergencyTypes eEmergency, int iInt) {
                    OnEmergencyStarted(ePlayer, eEmergency, iInt);
                });
            m_OnEmergencyEndedHandle = signals.OnEmergencyEnded.Subscribe(
                [this](PlayerTypes eTarget, EmergencyTypes eEmergency, int iStartingTurn) {
                    OnEmergencyEnded(eTarget, eEmergency, iStartingTurn);
                });
            m_OnGovernmentEnactedHandle = signals.OnGovernmentEnacted.Subscribe(
                [this](Player::Instance* pPlayer, GovernmentTypes eGovernment) {
                    OnGovernmentEnacted(pPlayer, eGovernment);
                });
            m_OnGovernorEstablishedHandle = signals.OnGovernorEstablished.Subscribe(
                [this](const Governor::Instance* pGovernor, const City::Instance* pCity) {
                    OnGovernorEstablished(pGovernor, pCity);
                });
            m_OnGovernorPromotedHandle = signals.OnGovernorPromoted.Subscribe(
                [this](const Governor::Instance* pGovernor, GovernorPromotionTypes ePromotion) {
                    OnGovernorPromoted(pGovernor, ePromotion);
                });
            m_OnGreatPersonActivatedHandle = signals.OnGreatPersonActivated.Subscribe(
                [this](Unit::Instance* pkUnit, GreatPersonIndividualTypes eIndividual) {
                    OnGreatPersonActivated(pkUnit, eIndividual);
                });
            m_OnImportResourceHandle = signals.OnImportResource.Subscribe(
                [this](const Player::Instance& kPlayer, ResourceTypes eResource, int iAmount) {
                    OnImportResource(kPlayer, eResource, iAmount);
                });
            m_OnImprovementConstructedHandle = signals.OnImprovementConstructed.Subscribe(
                [this](Map::Plot::Instance* pPlot, const ImprovementInitializationParameters& kParams) {
                    OnImprovementConstructed(pPlot, kParams);
                });
            m_OnInquisitionLaunchedHandle = signals.OnInquisitionLaunched.Subscribe(
                [this](PlayerTypes ePlayer, ReligionTypes eReligion) { OnInquisitionLaunched(ePlayer, eReligion); });
            m_OnMomementRecordedHandle = signals.OnMomentRecorded.Subscribe(
                [this](int iMomentID, MomentTypes eMoment, PlayerTypes ePlayer) {
                    OnMomementRecorded(iMomentID, eMoment, ePlayer);
                });
            m_OnNationalParkConstructedHandle = signals.OnNationalParkConstructed.Subscribe(
                [this](PlayerTypes ePlayer, PlotCoord kLocation) { OnNationalParkConstructed(ePlayer, kLocation); });
            m_PlayerDefeatedHandle = signals.PlayerDefeated.Subscribe(Message::Slot(this, &Achievements::OnPlayerDefeated));
            m_OnPlayerGaveInfluenceTokenHandle = signals.OnPlayerGaveInfluenceToken.Subscribe(
                [this](Player::Instance* pPlayer, Player::Instance* pPlayerMinor, int iInfluence, PlayerTypes, bool) {
                    OnPlayerGaveInfluenceToken(pPlayer, pPlayerMinor, iInfluence);
                });
            m_OnPlayerGoldenAgeChangedHandle = signals.OnPlayerGoldenAgeChanged.Subscribe(
                [this](PlayerTypes ePlayer, bool bStarted) { OnPlayerGoldenAgeChanged(ePlayer, bStarted); });
            m_OnPlayerDarkAgeChangedHandle = signals.OnPlayerDarkAgeChanged.Subscribe(
                [this](PlayerTypes ePlayer, bool bStarted) { OnPlayerDarkAgeChanged(ePlayer, bStarted); });
            m_OnPlayerLevyMilitaryHandle = signals.OnPlayerLevyMilitary.Subscribe(
                [this](PlayerTypes eSuzerain, PlayerTypes eCityState) { OnPlayerLevyMilitary(eSuzerain, eCityState); });
            m_OnPlayerTurnInitializationCompleteHandle = signals.OnPlayerTurnInitializationComplete.Subscribe(
                [this](Player::Instance* pPlayer) { OnPlayerTurnInitializationComplete(pPlayer); });
            m_OnPlotAcquiredFromCultureBomb = signals.OnPlotAcquiredFromCultureBomb.Subscribe(
                Message::Slot(this, &Achievements::OnPlotAcquiredFromCultureBomb));
            m_OnPolicyEnactedHandle = signals.OnPolicyEnacted.Subscribe(
                [this](Player::Instance* pPlayer, PolicyTypes ePolicy) { OnPolicyEnacted(pPlayer, ePolicy); });
            m_OnSpyGreatWorkHeistHandle = signals.OnSpyGreatWorkHeist.Subscribe(
                [this](PlayerTypes ePlayer, City::Instance* pkCity, bool bDetected) {
                    OnSpyGreatWorkHeist(ePlayer, pkCity, bDetected);
                });
            m_OnSpyNeutralizeGovernorHandle = signals.OnSpyNeutralizeGovernor.Subscribe(
                [this](PlayerTypes ePlayer, City::Instance* pkCity, bool bDetected) {
                    OnSpyNeutralizeGovernor(ePlayer, pkCity, bDetected);
                });
            m_OnTeamVictoriousHandle = signals.TeamVictorious.Subscribe(
                [this](TeamTypes team, VictoryTypes victory) { OnTeamVictorious(team, victory); });
            m_OnTechnologyBoostTriggeredHandle = signals.OnTechnologyBoostTriggered.Subscribe(
                [this](Player::Instance* pkPlayer, TechTypes eTech) { OnTechBoostTriggered(pkPlayer, eTech); });
            m_OnUnitAirLiftedHandle = signals.OnUnitAirLifted.Subscribe(
                [this](Unit::Instance* pUnit, const PlotCoord& kCoord) { OnUnitAirLifted(pUnit, kCoord); });
            m_OnUnitArmyFormedHandle = signals.OnUnitArmyFormed.Subscribe(
                [this](const Unit::Instance* pkUnit) { OnUnitArmyFormed(pkUnit); });
            m_OnUnitCreatedHandle = signals.OnUnitCreated.Subscribe(
                [this](Unit::Instance* pUnit, const City::Instance* pkCity) { OnUnitCreated(pUnit, pkCity); });
            m_OnUnitCreatedInCityHandle = signals.OnUnitCreatedInCity.Subscribe(
                [this](Unit::Instance* pUnit, const City::Instance* pkCity) { OnUnitCreatedInCity(pUnit, pkCity); });
            m_OnUnitFormationChangedHandle = signals.OnUnitFormationChanged.Subscribe(
                [this](const Unit::Instance* pUnit) { OnUnitFormationChanged(pUnit); });
            m_OnUnitNamedHandle = signals.OnUnitNamed.Subscribe([this](Unit::Instance* pkUnit) { OnUnitNamed(pkUnit); });
            m_OnUnitPromotionEarned = signals.OnUnitPromotionEarned.Subscribe(
                Message::Slot(this, &Achievements::OnUnitPromotionEarned));
            m_OnUnitReligiousHeal = signals.OnUnitReligiousHeal.Subscribe(
                Message::Slot(this, &Achievements::OnUnitReligiousHeal));
            m_OnUnitWMDStrikeHandle = signals.OnUnitWMDStrike.Subscribe(
                [this](Unit::Instance* pkUnit, const Map::Plot::Instance* pkPlot, WMDTypes eWMD) {
                    OnUnitWMDStrike(pkUnit, pkPlot, eWMD);
                });
            m_OnWarDeclaredHandle = signals.OnWarDeclared.Subscribe(
                [this](Player::Instance* player1, Player::Instance* player2, WarTypes eWarType, bool) {
                    OnWarDeclared(player1, player2, eWarType);
                });
            m_OnUnitDiscoveredVolcanoHandle = signals.OnUnitDiscoveredVolcano.Subscribe(
                [this](Unit::Instance* pkUnit, int iPlotIndex) { OnUnitDiscoveredVolcano(pkUnit, iPlotIndex); });
            m_OnCapitalCityChangedHandle = signals.OnCapitalCityChanged.Subscribe(
                [this](const City::Instance* pkCity) { OnCapitalCityChanged(pkCity); });
            m_OnUnitKilledInCombatHandle = signals.OnUnitKilledInCombat.Subscribe(
                [this](const Unit::Instance* pkUnit, const Unit::Instance* pkKiller) {
                    OnUnitKilledInCombat(pkUnit, pkKiller);
                });
            m_OnTradeRouteStartedHandle = signals.OnTradeRouteStarted.Subscribe(
                [this](Player::CityID pOrigin, Player::CityID pDestination) {
                    OnTradeRouteStarted(pOrigin, pDestination);
                });
            m_OnGameTurnStartedHandle = signals.OnGameTurnStarted.Subscribe(
                [this](uint uTurn) { OnGameTurnStarted(uTurn); });
            m_OnUnitTourismBomb = signals.OnUnitTourismBomb.Subscribe(
                [this](Unit::Instance* pkUnit, const PlotCoord& plot, int iTourism, RockBandResultTypes eResult) {
                    OnUnitTourismBomb(pkUnit, plot, iTourism, eResult);
                });
            m_OnProjectAdvancedInCityHandle = signals.OnProjectAdvancedInCity.Subscribe(
                [this](City::Instance* pCity, ProjectTypes eProj) { OnProjectAdvancedInCity(pCity, eProj); });
            m_OnTechnologyResearchedHandle = signals.OnTechnologyResearched.Subscribe(
                [this](Player::Instance* pPlayer, TechTypes eTechType) { OnTechnologyResearched(pPlayer, eTechType); });
            m_OnCityRenamedHandle = signals.OnCityRenamed.Subscribe(
                [this](const City::Instance& city) { OnCityRenamed(city); });
            m_OnPlayerHitByRandomEventHandle = signals.OnPlayerHitByRandomEvent.Subscribe(
                [this](RandomEventTypes eEvent, PlayerTypes ePlayer, uint iTilesDamaged, uint iPopulationLost,
                       uint iUnitsKilled) {
                    OnPlayerHitByRandomEvent(eEvent, ePlayer, iTilesDamaged, iPopulationLost, iUnitsKilled);
                });
            m_OnWorldCongressResolutionApplyHandle = signals.OnWorldCongressResolutionApply.Subscribe(
                [this](Congress::Manager& cmanager, const Congress::Resolution& res, PlayerTypes eController) {
                    OnWorldCongressResolutionApply(cmanager, res, eController);
                });
            m_OnUnitMovedEventHandle = signals.OnUnitMoved.Subscribe(
                [this](Unit::Instance* pUnit, const PlotCoord& before, const PlotCoord& after) {
                    OnUnitMoved(pUnit, before, after);
                });
            m_OnRandomEventDamageEventHandle = signals.OnRandomEventDamage.Subscribe(
                [this](RandomEventTypes eEvent, const Game::PlayerRandomDamageArray& damages) {
                    OnRandomEventDamage(eEvent, damages);
                });
            m_OnPlotPreSubmergedStateChangedHandle = signals.OnPlotPreSubmergedStateChanged.Subscribe(
                [this](PlotCoord plot, bool bIsSubmerging) { OnPlotPreSubmergedStateChanged(plot, bIsSubmerging); });
            m_OnUnitSacrificed = signals.OnUnitSacrificed.Subscribe(
                [this](const Unit::Instance* pUnit, const Unit::Instance* pSoothsayer) {
                    OnUnitSacrificed(pUnit, pSoothsayer);
                });
            m_OnHeroCreated = signals.OnHeroCreated.Subscribe(Message::Slot(this, &Achievements::OnHeroCreated));
            m_OnBarbarianTribeRaided = signals.OnBarbarianTribeRaided.Subscribe(
                Message::Slot(this, &Achievements::OnBarbarianTribeRaided));
            m_OnBarbarianTribeHired = signals.OnBarbarianTribeHired.Subscribe(
                Message::Slot(this, &Achievements::OnBarbarianTribeHired));
            m_OnBarbarianTribeBribed = signals.OnBarbarianTribeBribed.Subscribe(
                Message::Slot(this, &Achievements::OnBarbarianTribeBribed));
            m_OnBarbarianTribeUnitRansomed = signals.OnBarbarianTribeUnitRansomed.Subscribe(
                Message::Slot(this, &Achievements::OnBarbarianTribeUnitRansomed));
            m_OnBarbarianTribeIncited = signals.OnBarbarianTribeIncited.Subscribe(
                Message::Slot(this, &Achievements::OnBarbarianTribeIncited));
            m_OnTradingPostChanged = signals.OnTradingPostChanged.Subscribe(
                Message::Slot(this, &Achievements::OnTradingPostChanged));
            m_OnUnitTakeDefenseDamage = signals.OnUnitTakeDefenseDamage.Subscribe(
                Message::Slot(this, &Achievements::OnUnitTakeDefenseDamage));
        }
    }
    m_Started = true;
#endif
    return true;
}

// Linux XP2 RVA 0x28f1af0
bool Achievements::ShutdownGame() {
    if (m_Context && m_Started) {
        m_OnAllianceDeclaredHandle.Unsubscribe();
        m_OnAllianceLeveledHandle.Unsubscribe();
        m_OnBuildingConstructedHandle.Unsubscribe();
        m_OnCapturedUnitCoastalRaidHandle.Unsubscribe();
        m_OnCityBesiegedHandle.Unsubscribe();
        m_OnCityBuiltHandle.Unsubscribe();
        m_OnCityChangesReligion.Unsubscribe();
        m_OnPreCityConqueredHandle.Unsubscribe();
        m_OnCityConqueredHandle.Unsubscribe();
        m_OnCityLoyaltyChangedHandle.Unsubscribe();
        m_OnCityReligionChangedHandle.Unsubscribe();
        m_OnCityPopulationChangedHandle.Unsubscribe();
        m_OnCityLostToDarkAgeHandle.Unsubscribe();
        m_OnCivicBoostTriggeredHandle.Unsubscribe();
        m_OnCombatOccurredHandle.Unsubscribe();
        m_OnCommemorationBegunHandle.Unsubscribe();
        m_OnContaminationClearedHandle.Unsubscribe();
        m_OnDealEnactedHandle.Unsubscribe();
        m_OnDiplomaticVisibilityChangedHandle.Unsubscribe();
        m_OnDisloyalCityKeptHandle.Unsubscribe();
        m_OnDistrictConstructedHandle.Unsubscribe();
        m_OnEmergencyStartedHandle.Unsubscribe();
        m_OnEmergencyEndedHandle.Unsubscribe();
        m_OnGovernmentEnactedHandle.Unsubscribe();
        m_OnGovernorEstablishedHandle.Unsubscribe();
        m_OnGovernorPromotedHandle.Unsubscribe();
        m_OnGreatPersonActivatedHandle.Unsubscribe();
        m_OnImportResourceHandle.Unsubscribe();
        m_OnImprovementConstructedHandle.Unsubscribe();
        m_OnInquisitionLaunchedHandle.Unsubscribe();
        m_OnMomementRecordedHandle.Unsubscribe();
        m_OnNationalParkConstructedHandle.Unsubscribe();
        m_PlayerDefeatedHandle.Unsubscribe();
        m_OnPlayerGaveInfluenceTokenHandle.Unsubscribe();
        m_OnPlayerGoldenAgeChangedHandle.Unsubscribe();
        m_OnPlayerDarkAgeChangedHandle.Unsubscribe();
        m_OnPlayerLevyMilitaryHandle.Unsubscribe();
        m_OnPlayerTurnInitializationCompleteHandle.Unsubscribe();
        m_OnPlotAcquiredFromCultureBomb.Unsubscribe();
        m_OnPolicyEnactedHandle.Unsubscribe();
        m_OnSpyGreatWorkHeistHandle.Unsubscribe();
        m_OnSpyNeutralizeGovernorHandle.Unsubscribe();
        m_OnTeamVictoriousHandle.Unsubscribe();
        m_OnTechnologyBoostTriggeredHandle.Unsubscribe();
        m_OnUnitAirLiftedHandle.Unsubscribe();
        m_OnUnitArmyFormedHandle.Unsubscribe();
        m_OnUnitCreatedHandle.Unsubscribe();
        m_OnUnitCreatedInCityHandle.Unsubscribe();
        m_OnUnitFormationChangedHandle.Unsubscribe();
        m_OnUnitNamedHandle.Unsubscribe();
        m_OnUnitPromotionEarned.Unsubscribe();
        m_OnUnitReligiousHeal.Unsubscribe();
        m_OnUnitWMDStrikeHandle.Unsubscribe();
        m_OnWarDeclaredHandle.Unsubscribe();
        m_OnUnitDiscoveredVolcanoHandle.Unsubscribe();
        m_OnCapitalCityChangedHandle.Unsubscribe();
        m_OnUnitKilledInCombatHandle.Unsubscribe();
        m_OnTradeRouteStartedHandle.Unsubscribe();
        m_OnGameTurnStartedHandle.Unsubscribe();
        m_OnUnitTourismBomb.Unsubscribe();
        m_OnProjectAdvancedInCityHandle.Unsubscribe();
        m_OnTechnologyResearchedHandle.Unsubscribe();
        m_OnCityRenamedHandle.Unsubscribe();
        m_OnPlayerHitByRandomEventHandle.Unsubscribe();
        m_OnWorldCongressResolutionApplyHandle.Unsubscribe();
        m_OnUnitMovedEventHandle.Unsubscribe();
        m_OnRandomEventDamageEventHandle.Unsubscribe();
        m_OnPlotPreSubmergedStateChangedHandle.Unsubscribe();
        m_OnUnitSacrificed.Unsubscribe();
        m_OnHeroCreated.Unsubscribe();
        m_OnBarbarianTribeRaided.Unsubscribe();
        m_OnBarbarianTribeHired.Unsubscribe();
        m_OnBarbarianTribeBribed.Unsubscribe();
        m_OnBarbarianTribeUnitRansomed.Unsubscribe();
        m_OnBarbarianTribeIncited.Unsubscribe();
        m_OnTradingPostChanged.Unsubscribe();
        m_OnUnitTakeDefenseDamage.Unsubscribe();
    }
    m_Started = false;
    Reset();
    return true;
}

// Linux XP2 RVA 0x28f1ec0
bool Achievements::CheckIntegrity() {
    return m_Context && m_Started;
}

// Linux XP2 RVA 0x28f1ee0
bool Achievements::CanUnlockAchievements() {
    bool allowed = CheckIntegrity();
    const bool editing = WorldBuilder::Manager::GetInstance().IsActive();
    allowed &= IsNotTutorial();
    allowed &= !editing;
    return allowed;
}

// Linux XP2 RVA 0x28f1f20
bool Achievements::IsNotTutorial() {
    if (CheckIntegrity()) {
        const char* ruleset = m_Context->GetConfiguration().GetRuleSet();
        if (ruleset && Platform::strcmp(ruleset, "RULESET_TUTORIAL") != 0) return true;
    }
    return false;
}

// Linux XP2 RVA 0x28f1f60
void Achievements::UnlockAchievement(PlayerTypes player, const char* achievement) {
    if (!CanUnlockAchievements()) return;
    auto* utility = Globals::GetEngineUtility();
    if (!utility) return;
    auto* achievements = utility->GetAchievements();
    if (!achievements) return;
    if (Globals::GetLocalPlayer() == player
        || (Globals::GetConfiguration()->IsHotseat()
            && m_Context->GetConfiguration().GetPlayerConfiguration(static_cast<uint>(player)).IsHuman())) {
        achievements->Unlock(achievement);
    }
}

// Linux XP2 RVA 0x28f1ff0
void Achievements::IncrementStatAchievement(PlayerTypes player, const char* stat, const char* achievement,
                                            int unlockThreshold, int progressDelta, int delta) {
    if (Globals::GetLocalPlayer() != player || !CanUnlockAchievements()) return;
    auto* utility = Globals::GetEngineUtility();
    if (!utility) return;
    auto* achievements = utility->GetAchievements();
    if (achievements) achievements->IncrementStat(stat, achievement, unlockThreshold, progressDelta, delta);
}

// Linux XP2 RVA 0x28f2070
bool Achievements::IsRegularGame() {
    if (CheckIntegrity()) {
        const char* ruleset = m_Context->GetConfiguration().GetRuleSet();
        if (ruleset
            && (Platform::strcmp(ruleset, "RULESET_STANDARD") == 0
                || Platform::strcmp(ruleset, "RULESET_EXPANSION_1") == 0
                || Platform::strcmp(ruleset, "RULESET_EXPANSION_2") == 0)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x28f20e0
bool Achievements::IsRuleset(const char* name) {
    if (CheckIntegrity()) {
        const char* ruleset = m_Context->GetConfiguration().GetRuleSet();
        if (ruleset && Platform::strcmp(ruleset, name) == 0) return true;
    }
    return false;
}

} // namespace GameCore::Context
