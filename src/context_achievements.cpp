
#if 0 // XP2 scaffold
// GameCore::Context::Achievements
// XP2 pending 0x28ecc00
GameCore::Context::Achievements::Achievements(GameCore::Context::Instance * context) {
    throw "TODO: reconstruct 0x28ecc00";
}
// XP2 pending 0x28edda0
GameCore::Context::Achievements::~Achievements() {
    throw "TODO: reconstruct 0x28edda0";
}
// XP2 pending 0x28ee210
bool GameCore::Context::Achievements::StartupGame() {
    throw "TODO: reconstruct 0x28ee210";
}
// XP2 pending 0x28f1af0
bool GameCore::Context::Achievements::ShutdownGame() {
    throw "TODO: reconstruct 0x28f1af0";
}
// XP2 pending 0x28edbe0
void GameCore::Context::Achievements::Reset() {
    throw "TODO: reconstruct 0x28edbe0";
}
// XP2 pending 0x28f1f60
void GameCore::Context::Achievements::UnlockAchievement(GameCore::PlayerTypes ePlayer, const char * szAchievement) {
    throw "TODO: reconstruct 0x28f1f60";
}
// XP2 pending 0x28f1ff0
void GameCore::Context::Achievements::IncrementStatAchievement(GameCore::PlayerTypes ePlayer, const char * szStatName, const char * szAchievementName, int unlockThreshold, int progressDelta, int delta) {
    throw "TODO: reconstruct 0x28f1ff0";
}
// XP2 pending 0x28f1ec0
bool GameCore::Context::Achievements::CheckIntegrity() {
    throw "TODO: reconstruct 0x28f1ec0";
}
// XP2 pending 0x28f1ee0
bool GameCore::Context::Achievements::CanUnlockAchievements() {
    throw "TODO: reconstruct 0x28f1ee0";
}
// XP2 pending 0x28f2070
bool GameCore::Context::Achievements::IsRegularGame() {
    throw "TODO: reconstruct 0x28f2070";
}
// XP2 pending 0x28f20e0
bool GameCore::Context::Achievements::IsRuleset(const char * szRuleset) {
    throw "TODO: reconstruct 0x28f20e0";
}
// XP2 pending 0x28f1f20
bool GameCore::Context::Achievements::IsNotTutorial() {
    throw "TODO: reconstruct 0x28f1f20";
}
// XP2 pending 0x28f2130
void GameCore::Context::Achievements::Check_ExtraLongCanalAchievement(const GameCore::Map::Plot::Instance * pPlot) {
    throw "TODO: reconstruct 0x28f2130";
}
// XP2 pending 0x28f2310
void GameCore::Context::Achievements::Check_VictoryDifficultyAchievements(GameCore::PlayerTypes player) {
    throw "TODO: reconstruct 0x28f2310";
}
// XP2 pending 0x28f3150
void GameCore::Context::Achievements::Check_VictoryLeaderAchievements(GameCore::PlayerTypes player) {
    throw "TODO: reconstruct 0x28f3150";
}
// XP2 pending 0x28f6320
void GameCore::Context::Achievements::Check_VictoryMapSizeAchievements(GameCore::PlayerTypes player) {
    throw "TODO: reconstruct 0x28f6320";
}
// XP2 pending 0x28f6830
void GameCore::Context::Achievements::Check_VictoryMapTypeAchievements(GameCore::PlayerTypes player) {
    throw "TODO: reconstruct 0x28f6830";
}
// XP2 pending 0x28f6eb0
void GameCore::Context::Achievements::Check_VictoryStartEraAchievements(GameCore::PlayerTypes player) {
    throw "TODO: reconstruct 0x28f6eb0";
}
// XP2 pending 0x28f74d0
void GameCore::Context::Achievements::Check_VictoryTypeAchievements(GameCore::PlayerTypes player, GameCore::VictoryTypes victory) {
    throw "TODO: reconstruct 0x28f74d0";
}
// XP2 pending 0x28f7930
void GameCore::Context::Achievements::Check_VictoryUniqueAchievements(GameCore::PlayerTypes player, GameCore::VictoryTypes victory) {
    throw "TODO: reconstruct 0x28f7930";
}
// XP2 pending 0x28f8270
bool GameCore::Context::Achievements::HasWorldWonderAndImprovementInProximity(const GameCore::Map::Plot::Instance * pPlot, const int iProximityRadius, GameCore::PlayerTypes player, const char * worldWonderName, const char * improvementName) const {
    throw "TODO: reconstruct 0x28f8270";
}
// XP2 pending 0x28f8410
bool GameCore::Context::Achievements::HasNaturalWonderAndImprovementInProximity(const GameCore::Map::Plot::Instance * pPlot, const int iProximityRadius, GameCore::PlayerTypes player, const char * naturalWonderName, const char * improvementName) const {
    throw "TODO: reconstruct 0x28f8410";
}
// XP2 pending 0x2901af0
void GameCore::Context::Achievements::ClansMode_PlayerAllActionsAchievement(GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes ePlayer) {
    throw "TODO: reconstruct 0x2901af0";
}
// XP2 pending 0x28f85b0
void GameCore::Context::Achievements::OnTeamVictorious(GameCore::TeamTypes team, GameCore::VictoryTypes victory) {
    throw "TODO: reconstruct 0x28f85b0";
}
// XP2 pending 0x28f0dc0
void GameCore::Context::Achievements::OnPlayerDefeated(GameCore::PlayerTypes player, GameCore::DefeatTypes defeat) {
    throw "TODO: reconstruct 0x28f0dc0";
}
// XP2 pending 0x28f8680
void GameCore::Context::Achievements::OnCivicBoostTriggered(GameCore::Player::Instance * pkPlayer, GameCore::CivicTypes eCivic) {
    throw "TODO: reconstruct 0x28f8680";
}
// XP2 pending 0x28f8740
void GameCore::Context::Achievements::OnTechBoostTriggered(GameCore::Player::Instance * pkPlayer, GameCore::TechTypes eTech) {
    throw "TODO: reconstruct 0x28f8740";
}
// XP2 pending 0x28f8900
void GameCore::Context::Achievements::OnInquisitionLaunched(GameCore::PlayerTypes ePlayer, GameCore::ReligionTypes eReligion) {
    throw "TODO: reconstruct 0x28f8900";
}
// XP2 pending 0x28f8970
void GameCore::Context::Achievements::OnSpyGreatWorkHeist(GameCore::PlayerTypes ePlayer, GameCore::City::Instance * pkCity, bool bDetected) {
    throw "TODO: reconstruct 0x28f8970";
}
// XP2 pending 0x28f89f0
void GameCore::Context::Achievements::OnGreatPersonActivated(GameCore::Unit::Instance * pkUnit, GameCore::GreatPersonIndividualTypes eIndividual) {
    throw "TODO: reconstruct 0x28f89f0";
}
// XP2 pending 0x28f9130
void GameCore::Context::Achievements::OnPlayerGaveInfluenceToken(GameCore::Player::Instance * pPlayer, GameCore::Player::Instance * pPlayerMinor, int iInfluence) {
    throw "TODO: reconstruct 0x28f9130";
}
// XP2 pending 0x28f9190
void GameCore::Context::Achievements::OnGovernmentEnacted(GameCore::Player::Instance * pPlayer, GameCore::GovernmentTypes eGovernment) {
    throw "TODO: reconstruct 0x28f9190";
}
// XP2 pending 0x28f9240
void GameCore::Context::Achievements::OnImprovementConstructed(GameCore::Map::Plot::Instance * pPlot, const GameCore::ImprovementInitializationParameters & kParams) {
    throw "TODO: reconstruct 0x28f9240";
}
// XP2 pending 0x28fa0f0
void GameCore::Context::Achievements::OnUnitFormationChanged(const GameCore::Unit::Instance * pUnit) {
    throw "TODO: reconstruct 0x28fa0f0";
}
// XP2 pending 0x28fa3c0
void GameCore::Context::Achievements::OnContaminationCleared(GameCore::Unit::Instance * pUnit, const GameCore::Map::Plot::Instance * pPlot, GameCore::Player::Instance & pkPlayer) {
    throw "TODO: reconstruct 0x28fa3c0";
}
// XP2 pending 0x28fa470
void GameCore::Context::Achievements::OnDiplomaticVisibilityChanged(const GameCore::Player::Instance * pkViewingPlayer, const GameCore::Player::Instance * pkViewedPlayer) {
    throw "TODO: reconstruct 0x28fa470";
}
// XP2 pending 0x28fa530
void GameCore::Context::Achievements::OnUnitCreated(GameCore::Unit::Instance * pUnit, const GameCore::City::Instance * pkCity) {
    throw "TODO: reconstruct 0x28fa530";
}
// XP2 pending 0x28fa780
void GameCore::Context::Achievements::OnUnitCreatedInCity(GameCore::Unit::Instance * pUnit, const GameCore::City::Instance * pkCity) {
    throw "TODO: reconstruct 0x28fa780";
}
// XP2 pending 0x28fa910
void GameCore::Context::Achievements::OnUnitArmyFormed(const GameCore::Unit::Instance * pkUnit) {
    throw "TODO: reconstruct 0x28fa910";
}
// XP2 pending 0x28fa990
void GameCore::Context::Achievements::OnCityPopulationChanged(const GameCore::City::Instance * pkCity, int change) {
    throw "TODO: reconstruct 0x28fa990";
}
// XP2 pending 0x28faa40
void GameCore::Context::Achievements::OnCityLostToDarkAge(const GameCore::City::Instance * pkCity) {
    throw "TODO: reconstruct 0x28faa40";
}
// XP2 pending 0x28faac0
void GameCore::Context::Achievements::OnUnitWMDStrike(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot, GameCore::WMDTypes eWMD) {
    throw "TODO: reconstruct 0x28faac0";
}
// XP2 pending 0x28fae80
void GameCore::Context::Achievements::OnUnitNamed(GameCore::Unit::Instance * pkUnit) {
    throw "TODO: reconstruct 0x28fae80";
}
// XP2 pending 0x28faed0
void GameCore::Context::Achievements::OnImportResource(const GameCore::Player::Instance & kPlayer, GameCore::ResourceTypes eResource, int iAmount) {
    throw "TODO: reconstruct 0x28faed0";
}
// XP2 pending 0x28fafe0
void GameCore::Context::Achievements::OnUnitAirLifted(GameCore::Unit::Instance * pUnit, const GameCore::PlotCoord & kCoord) {
    throw "TODO: reconstruct 0x28fafe0";
}
// XP2 pending 0x28fc510
void GameCore::Context::Achievements::OnWarDeclared(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, GameCore::WarTypes eWarType) {
    throw "TODO: reconstruct 0x28fc510";
}
// XP2 pending 0x28fc620
void GameCore::Context::Achievements::OnPlayerTurnInitializationComplete(GameCore::Player::Instance * pPlayer) {
    throw "TODO: reconstruct 0x28fc620";
}
// XP2 pending 0x28fd790
void GameCore::Context::Achievements::OnCityBuilt(GameCore::City::Instance * pCity, bool bCopiedCity) {
    throw "TODO: reconstruct 0x28fd790";
}
// XP2 pending 0x28fdc40
void GameCore::Context::Achievements::OnCombatOccurred(const GameCore::Combat::Results & res) {
    throw "TODO: reconstruct 0x28fdc40";
}
// XP2 pending 0x28fdec0
void GameCore::Context::Achievements::OnNationalParkConstructed(GameCore::PlayerTypes ePlayer, GameCore::PlotCoord kLocation) {
    throw "TODO: reconstruct 0x28fdec0";
}
// XP2 pending 0x28fe0c0
void GameCore::Context::Achievements::OnPlayerLevyMilitary(GameCore::PlayerTypes eSuzerain, GameCore::PlayerTypes eCityState) {
    throw "TODO: reconstruct 0x28fe0c0";
}
// XP2 pending 0x28fe130
void GameCore::Context::Achievements::OnBuildingConstructed(GameCore::City::Instance * pCity, GameCore::BuildingTypes eBuilding, int iLocation, bool bFinished) {
    throw "TODO: reconstruct 0x28fe130";
}
// XP2 pending 0x28fe8d0
void GameCore::Context::Achievements::OnCityBesieged(GameCore::City::Instance * pCity) {
    throw "TODO: reconstruct 0x28fe8d0";
}
// XP2 pending 0x28fea40
void GameCore::Context::Achievements::OnDistrictConstructed(GameCore::District::Instance * pDistrict) {
    throw "TODO: reconstruct 0x28fea40";
}
// XP2 pending 0x28ff200
void GameCore::Context::Achievements::OnPreCityConquered(GameCore::PlayerTypes eCapturingPlayer, const GameCore::City::Instance * pkCity, const GameCore::Unit::Instance * pkCapturingUnit) {
    throw "TODO: reconstruct 0x28ff200";
}
// XP2 pending 0x28ff520
void GameCore::Context::Achievements::OnCityConquered(GameCore::PlayerTypes ePreviousOwner, const GameCore::City::Instance * pkCity) {
    throw "TODO: reconstruct 0x28ff520";
}
// XP2 pending 0x29001b0
void GameCore::Context::Achievements::OnCapturedUnitCoastalRaid(const GameCore::Unit::Instance * pkCapturingUnit, const GameCore::Unit::Instance * pkCapturedUnit) {
    throw "TODO: reconstruct 0x29001b0";
}
// XP2 pending 0x28f0f40
void GameCore::Context::Achievements::OnPlotAcquiredFromCultureBomb(GameCore::PlayerTypes eAcquiringPlayer, const GameCore::PlotCoord & kLocation, const GameCore::PlotCoord & kStealerLocation, GameCore::BuildingTypes eRemovedWonder, GameCore::ImprovementTypes eStolenImprovement, GameCore::PlayerTypes eFormerOwner) {
    throw "TODO: reconstruct 0x28f0f40";
}
// XP2 pending 0x28f1210
void GameCore::Context::Achievements::OnUnitPromotionEarned(const GameCore::Unit::Instance * unit, GameCore::UnitPromotionTypes ePromotion) {
    throw "TODO: reconstruct 0x28f1210";
}
// XP2 pending 0x28f05b0
void GameCore::Context::Achievements::OnCityChangesReligion(GameCore::City::Instance * pCity, GameCore::ReligionTypes eOldReligion, GameCore::ReligionTypes eNewReligion) {
    throw "TODO: reconstruct 0x28f05b0";
}
// XP2 pending 0x28f1280
void GameCore::Context::Achievements::OnUnitReligiousHeal(const GameCore::Unit::Instance * unit, int numUnitsHealed) {
    throw "TODO: reconstruct 0x28f1280";
}
// XP2 pending 0x29002d0
void GameCore::Context::Achievements::OnPolicyEnacted(GameCore::Player::Instance * pPlayer, GameCore::PolicyTypes ePolicy) {
    throw "TODO: reconstruct 0x29002d0";
}
// XP2 pending 0x2900480
void GameCore::Context::Achievements::OnEmergencyStarted(GameCore::PlayerTypes ePlayer, GameCore::EmergencyTypes eEmergency, int iInt) {
    throw "TODO: reconstruct 0x2900480";
}
// XP2 pending 0x28f89b0
void GameCore::Context::Achievements::OnSpyNeutralizeGovernor(GameCore::PlayerTypes ePlayer, GameCore::City::Instance * pkCity, bool bDetected) {
    throw "TODO: reconstruct 0x28f89b0";
}
// XP2 pending 0x2900740
void GameCore::Context::Achievements::OnGovernorPromoted(const GameCore::Governor::Instance * pGovernor, GameCore::GovernorPromotionTypes ePromotion) {
    throw "TODO: reconstruct 0x2900740";
}
// XP2 pending 0x2900970
void GameCore::Context::Achievements::OnPlayerGoldenAgeChanged(GameCore::PlayerTypes ePlayer, bool bStarted) {
    throw "TODO: reconstruct 0x2900970";
}
// XP2 pending 0x2900b00
void GameCore::Context::Achievements::OnPlayerDarkAgeChanged(GameCore::PlayerTypes ePlayer, bool bStarted) {
    throw "TODO: reconstruct 0x2900b00";
}
// XP2 pending 0x2900b40
void GameCore::Context::Achievements::OnCityReligionChanged(GameCore::PlayerTypes ePlayer, GameCore::Player::Instance & pPlayer2, GameCore::ReligionTypes eMajority) {
    throw "TODO: reconstruct 0x2900b40";
}
// XP2 pending 0x2900ce0
void GameCore::Context::Achievements::OnAllianceLeveled(GameCore::Player::Instance & pPlayer1, GameCore::Player::Instance & pPlayer2, int iLevel) {
    throw "TODO: reconstruct 0x2900ce0";
}
// XP2 pending 0x2900e20
void GameCore::Context::Achievements::OnAllianceDeclared(const GameCore::Player::Instance * pPlayer1, const GameCore::Player::Instance * pPlayer2, GameCore::AllianceTypes eAlliance) {
    throw "TODO: reconstruct 0x2900e20";
}
// XP2 pending 0x2900fa0
void GameCore::Context::Achievements::OnGovernorEstablished(const GameCore::Governor::Instance * pGovernor, const GameCore::City::Instance * pCity) {
    throw "TODO: reconstruct 0x2900fa0";
}
// XP2 pending 0x29010b0
void GameCore::Context::Achievements::OnMomementRecorded(int iMomentID, GameCore::MomentTypes eMoment, GameCore::PlayerTypes ePlayer) {
    throw "TODO: reconstruct 0x29010b0";
}
// XP2 pending 0x2901160
void GameCore::Context::Achievements::OnDealEnacted(GameCore::PlayerTypes a, GameCore::PlayerTypes b, const GameCore::Diplomacy::Deal::Instance & deal) {
    throw "TODO: reconstruct 0x2901160";
}
// XP2 pending 0x2901290
void GameCore::Context::Achievements::OnCommemorationBegun(GameCore::CommemorationTypes eCommemoration, GameCore::PlayerTypes ePlayer) {
    throw "TODO: reconstruct 0x2901290";
}
// XP2 pending 0x29012f0
void GameCore::Context::Achievements::OnCityLoyaltyChanged(GameCore::PlayerTypes ePlayer, const GameCore::City::Instance * pCity) {
    throw "TODO: reconstruct 0x29012f0";
}
// XP2 pending 0x2901530
void GameCore::Context::Achievements::OnDisloyalCityKept(GameCore::PlayerTypes ePlayer, const GameCore::City::Instance * pCity) {
    throw "TODO: reconstruct 0x2901530";
}
// XP2 pending 0x28fb070
void GameCore::Context::Achievements::OnUnitDiscoveredVolcano(const GameCore::Unit::Instance * pkUnit, int iPlotIndex) {
    throw "TODO: reconstruct 0x28fb070";
}
// XP2 pending 0x28fc3a0
void GameCore::Context::Achievements::OnCapitalCityChanged(const GameCore::City::Instance * pkCity) {
    throw "TODO: reconstruct 0x28fc3a0";
}
// XP2 pending 0x28fb140
void GameCore::Context::Achievements::OnUnitKilledInCombat(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Instance * pkKiller) {
    throw "TODO: reconstruct 0x28fb140";
}
// XP2 pending 0x28fb6a0
void GameCore::Context::Achievements::OnTradeRouteStarted(const GameCore::Player::CityID & pOrigin, const GameCore::Player::CityID & pDestination) {
    throw "TODO: reconstruct 0x28fb6a0";
}
// XP2 pending 0x28fba50
void GameCore::Context::Achievements::OnGameTurnStarted(uint uTurn) {
    throw "TODO: reconstruct 0x28fba50";
}
// XP2 pending 0x29015b0
void GameCore::Context::Achievements::OnUnitTourismBomb(const GameCore::Unit::Instance * pkUnit, const GameCore::PlotCoord & plot, int iTourism, GameCore::RockBandResultTypes eResult) {
    throw "TODO: reconstruct 0x29015b0";
}
// XP2 pending 0x28fb9a0
void GameCore::Context::Achievements::OnProjectAdvancedInCity(GameCore::City::Instance * pCity, GameCore::ProjectTypes eProj) {
    throw "TODO: reconstruct 0x28fb9a0";
}
// XP2 pending 0x28fb8c0
void GameCore::Context::Achievements::OnTechnologyResearched(GameCore::Player::Instance * pPlayer, GameCore::TechTypes eTechType) {
    throw "TODO: reconstruct 0x28fb8c0";
}
// XP2 pending 0x28fb7e0
void GameCore::Context::Achievements::OnCityRenamed(const GameCore::City::Instance & City) {
    throw "TODO: reconstruct 0x28fb7e0";
}
// XP2 pending 0x2900620
void GameCore::Context::Achievements::OnEmergencyEnded(GameCore::PlayerTypes eTarget, GameCore::EmergencyTypes eEmergency, int iStartingTurn) {
    throw "TODO: reconstruct 0x2900620";
}
// XP2 pending 0x2901710
void GameCore::Context::Achievements::OnPlayerHitByRandomEvent(GameCore::RandomEventTypes eEvent, GameCore::PlayerTypes ePlayer, uint iTilesDamaged, uint iPopulationLost, uint iUnitsKilled) {
    throw "TODO: reconstruct 0x2901710";
}
// XP2 pending 0x2901900
void GameCore::Context::Achievements::OnWorldCongressResolutionApply(GameCore::Congress::Manager & cmanager, const GameCore::Congress::Resolution & res, GameCore::PlayerTypes eController) {
    throw "TODO: reconstruct 0x2901900";
}
// XP2 pending 0x2901a00
void GameCore::Context::Achievements::OnUnitMoved(GameCore::Unit::Instance * pUnit, const GameCore::PlotCoord & before, const GameCore::PlotCoord & after) {
    throw "TODO: reconstruct 0x2901a00";
}
// XP2 pending 0x2901810
void GameCore::Context::Achievements::OnRandomEventDamage(GameCore::RandomEventTypes eEvent, const GameCore::Game::PlayerRandomDamageArray & damages) {
    throw "TODO: reconstruct 0x2901810";
}
// XP2 pending 0x28fc280
void GameCore::Context::Achievements::OnPlotPreSubmergedStateChanged(const GameCore::PlotCoord plot, const bool bIsSubmerging) {
    throw "TODO: reconstruct 0x28fc280";
}
// XP2 pending 0x28fa150
void GameCore::Context::Achievements::OnUnitSacrificed(const GameCore::Unit::Instance * pUnit, const GameCore::Unit::Instance * pSoothsayer) {
    throw "TODO: reconstruct 0x28fa150";
}
// XP2 pending 0x28f1500
void GameCore::Context::Achievements::OnHeroCreated(GameCore::Unit::Instance * pkUnit, GameCore::HeroClassTypes eHeroClass) {
    throw "TODO: reconstruct 0x28f1500";
}
// XP2 pending 0x28f17f0
void GameCore::Context::Achievements::OnBarbarianTribeRaided(GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes eByPlayer) {
    throw "TODO: reconstruct 0x28f17f0";
}
// XP2 pending 0x28f1800
void GameCore::Context::Achievements::OnBarbarianTribeHired(GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes eByPlayer, GameCore::UnitTypes eHiredUnit) {
    throw "TODO: reconstruct 0x28f1800";
}
// XP2 pending 0x28f1870
void GameCore::Context::Achievements::OnBarbarianTribeBribed(GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes eByPlayer) {
    throw "TODO: reconstruct 0x28f1870";
}
// XP2 pending 0x28f1880
void GameCore::Context::Achievements::OnBarbarianTribeUnitRansomed(GameCore::Barbarian::Instance * pkTribe, GameCore::Unit::Instance * pkUnit, GameCore::PlayerTypes eByPlayer) {
    throw "TODO: reconstruct 0x28f1880";
}
// XP2 pending 0x28f1930
void GameCore::Context::Achievements::OnBarbarianTribeIncited(GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes eByPlayer, GameCore::PlayerTypes eAgainstPlayer) {
    throw "TODO: reconstruct 0x28f1930";
}
// XP2 pending 0x28f1940
void GameCore::Context::Achievements::OnTradingPostChanged(const GameCore::City::Instance & city, GameCore::PlayerTypes ePlayer, bool bValue) {
    throw "TODO: reconstruct 0x28f1940";
}
// XP2 pending 0x28f1ab0
void GameCore::Context::Achievements::OnUnitTakeDefenseDamage(const GameCore::Unit::Instance * pkUnit, GameCore::PlayerTypes ePlayer, int iDamage) {
    throw "TODO: reconstruct 0x28f1ab0";
}
#endif // XP2 scaffold
