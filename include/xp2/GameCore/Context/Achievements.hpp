#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Context {

class Achievements {
public:
    // XP2 declaration 0x28ecc00
    Achievements(GameCore::Context::Instance * context);
    // XP2 declaration 0x28edbe0
    void Reset();
    // XP2 declaration 0x28edda0
    ~Achievements();
    // XP2 declaration 0x28ee210
    bool StartupGame();
protected:
    // XP2 declaration 0x28f05b0
    void OnCityChangesReligion(GameCore::City::Instance * pCity, GameCore::ReligionTypes eOldReligion, GameCore::ReligionTypes eNewReligion);
    // XP2 declaration 0x28f0dc0
    void OnPlayerDefeated(GameCore::PlayerTypes player, GameCore::DefeatTypes defeat);
    // XP2 declaration 0x28f0f40
    void OnPlotAcquiredFromCultureBomb(GameCore::PlayerTypes eAcquiringPlayer, const GameCore::PlotCoord & kLocation, const GameCore::PlotCoord & kStealerLocation, GameCore::BuildingTypes eRemovedWonder, GameCore::ImprovementTypes eStolenImprovement, GameCore::PlayerTypes eFormerOwner);
    // XP2 declaration 0x28f1210
    void OnUnitPromotionEarned(const GameCore::Unit::Instance * unit, GameCore::UnitPromotionTypes ePromotion);
    // XP2 declaration 0x28f1280
    void OnUnitReligiousHeal(const GameCore::Unit::Instance * unit, int numUnitsHealed);
    // XP2 declaration 0x28f1500
    void OnHeroCreated(GameCore::Unit::Instance * pkUnit, GameCore::HeroClassTypes eHeroClass);
    // XP2 declaration 0x28f17f0
    void OnBarbarianTribeRaided(GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes eByPlayer);
    // XP2 declaration 0x28f1800
    void OnBarbarianTribeHired(GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes eByPlayer, GameCore::UnitTypes eHiredUnit);
    // XP2 declaration 0x28f1870
    void OnBarbarianTribeBribed(GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes eByPlayer);
    // XP2 declaration 0x28f1880
    void OnBarbarianTribeUnitRansomed(GameCore::Barbarian::Instance * pkTribe, GameCore::Unit::Instance * pkUnit, GameCore::PlayerTypes eByPlayer);
    // XP2 declaration 0x28f1930
    void OnBarbarianTribeIncited(GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes eByPlayer, GameCore::PlayerTypes eAgainstPlayer);
    // XP2 declaration 0x28f1940
    void OnTradingPostChanged(const GameCore::City::Instance & city, GameCore::PlayerTypes ePlayer, bool bValue);
    // XP2 declaration 0x28f1ab0
    void OnUnitTakeDefenseDamage(const GameCore::Unit::Instance * pkUnit, GameCore::PlayerTypes ePlayer, int iDamage);
public:
    // XP2 declaration 0x28f1af0
    bool ShutdownGame();
protected:
    // XP2 declaration 0x28f1ec0
    bool CheckIntegrity();
    // XP2 declaration 0x28f1ee0
    bool CanUnlockAchievements();
    // XP2 declaration 0x28f1f20
    bool IsNotTutorial();
public:
    // XP2 declaration 0x28f1f60
    void UnlockAchievement(GameCore::PlayerTypes ePlayer, const char * szAchievement);
    // XP2 declaration 0x28f1ff0
    void IncrementStatAchievement(GameCore::PlayerTypes ePlayer, const char * szStatName, const char * szAchievementName, int unlockThreshold, int progressDelta, int delta);
protected:
    // XP2 declaration 0x28f2070
    bool IsRegularGame();
    // XP2 declaration 0x28f20e0
    bool IsRuleset(const char * szRuleset);
    // XP2 declaration 0x28f2130
    void Check_ExtraLongCanalAchievement(const GameCore::Map::Plot::Instance * pPlot);
    // XP2 declaration 0x28f2310
    void Check_VictoryDifficultyAchievements(GameCore::PlayerTypes player);
    // XP2 declaration 0x28f3150
    void Check_VictoryLeaderAchievements(GameCore::PlayerTypes player);
    // XP2 declaration 0x28f6320
    void Check_VictoryMapSizeAchievements(GameCore::PlayerTypes player);
    // XP2 declaration 0x28f6830
    void Check_VictoryMapTypeAchievements(GameCore::PlayerTypes player);
    // XP2 declaration 0x28f6eb0
    void Check_VictoryStartEraAchievements(GameCore::PlayerTypes player);
    // XP2 declaration 0x28f74d0
    void Check_VictoryTypeAchievements(GameCore::PlayerTypes player, GameCore::VictoryTypes victory);
    // XP2 declaration 0x28f7930
    void Check_VictoryUniqueAchievements(GameCore::PlayerTypes player, GameCore::VictoryTypes victory);
    // XP2 declaration 0x28f8270
    bool HasWorldWonderAndImprovementInProximity(const GameCore::Map::Plot::Instance * pPlot, const int iProximityRadius, GameCore::PlayerTypes player, const char * worldWonderName, const char * improvementName) const;
    // XP2 declaration 0x28f8410
    bool HasNaturalWonderAndImprovementInProximity(const GameCore::Map::Plot::Instance * pPlot, const int iProximityRadius, GameCore::PlayerTypes player, const char * naturalWonderName, const char * improvementName) const;
    // XP2 declaration 0x28f85b0
    void OnTeamVictorious(GameCore::TeamTypes team, GameCore::VictoryTypes victory);
    // XP2 declaration 0x28f8680
    void OnCivicBoostTriggered(GameCore::Player::Instance * pkPlayer, GameCore::CivicTypes eCivic);
    // XP2 declaration 0x28f8740
    void OnTechBoostTriggered(GameCore::Player::Instance * pkPlayer, GameCore::TechTypes eTech);
    // XP2 declaration 0x28f8900
    void OnInquisitionLaunched(GameCore::PlayerTypes ePlayer, GameCore::ReligionTypes eReligion);
    // XP2 declaration 0x28f8970
    void OnSpyGreatWorkHeist(GameCore::PlayerTypes ePlayer, GameCore::City::Instance * pkCity, bool bDetected);
    // XP2 declaration 0x28f89b0
    void OnSpyNeutralizeGovernor(GameCore::PlayerTypes ePlayer, GameCore::City::Instance * pkCity, bool bDetected);
    // XP2 declaration 0x28f89f0
    void OnGreatPersonActivated(GameCore::Unit::Instance * pkUnit, GameCore::GreatPersonIndividualTypes eIndividual);
    // XP2 declaration 0x28f9130
    void OnPlayerGaveInfluenceToken(GameCore::Player::Instance * pPlayer, GameCore::Player::Instance * pPlayerMinor, int iInfluence);
    // XP2 declaration 0x28f9190
    void OnGovernmentEnacted(GameCore::Player::Instance * pPlayer, GameCore::GovernmentTypes eGovernment);
    // XP2 declaration 0x28f9240
    void OnImprovementConstructed(GameCore::Map::Plot::Instance * pPlot, const GameCore::ImprovementInitializationParameters & kParams);
    // XP2 declaration 0x28fa0f0
    void OnUnitFormationChanged(const GameCore::Unit::Instance * pUnit);
    // XP2 declaration 0x28fa150
    void OnUnitSacrificed(const GameCore::Unit::Instance * pUnit, const GameCore::Unit::Instance * pSoothsayer);
    // XP2 declaration 0x28fa3c0
    void OnContaminationCleared(GameCore::Unit::Instance * pUnit, const GameCore::Map::Plot::Instance * pPlot, GameCore::Player::Instance & pkPlayer);
    // XP2 declaration 0x28fa470
    void OnDiplomaticVisibilityChanged(const GameCore::Player::Instance * pkViewingPlayer, const GameCore::Player::Instance * pkViewedPlayer);
    // XP2 declaration 0x28fa530
    void OnUnitCreated(GameCore::Unit::Instance * pUnit, const GameCore::City::Instance * pkCity);
    // XP2 declaration 0x28fa780
    void OnUnitCreatedInCity(GameCore::Unit::Instance * pUnit, const GameCore::City::Instance * pkCity);
    // XP2 declaration 0x28fa910
    void OnUnitArmyFormed(const GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x28fa990
    void OnCityPopulationChanged(const GameCore::City::Instance * pkCity, int change);
    // XP2 declaration 0x28faa40
    void OnCityLostToDarkAge(const GameCore::City::Instance * pkCity);
    // XP2 declaration 0x28faac0
    void OnUnitWMDStrike(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot, GameCore::WMDTypes eWMD);
    // XP2 declaration 0x28fae80
    void OnUnitNamed(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x28faed0
    void OnImportResource(const GameCore::Player::Instance & kPlayer, GameCore::ResourceTypes eResource, int iAmount);
    // XP2 declaration 0x28fafe0
    void OnUnitAirLifted(GameCore::Unit::Instance * pUnit, const GameCore::PlotCoord & kCoord);
    // XP2 declaration 0x28fb070
    void OnUnitDiscoveredVolcano(const GameCore::Unit::Instance * pkUnit, int iPlotIndex);
    // XP2 declaration 0x28fb140
    void OnUnitKilledInCombat(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Instance * pkKiller);
    // XP2 declaration 0x28fb6a0
    void OnTradeRouteStarted(const GameCore::Player::CityID & pOrigin, const GameCore::Player::CityID & pDestination);
    // XP2 declaration 0x28fb7e0
    void OnCityRenamed(const GameCore::City::Instance & City);
    // XP2 declaration 0x28fb8c0
    void OnTechnologyResearched(GameCore::Player::Instance * pPlayer, GameCore::TechTypes eTechType);
    // XP2 declaration 0x28fb9a0
    void OnProjectAdvancedInCity(GameCore::City::Instance * pCity, GameCore::ProjectTypes eProj);
    // XP2 declaration 0x28fba50
    void OnGameTurnStarted(unsigned int uTurn);
    // XP2 declaration 0x28fc280
    void OnPlotPreSubmergedStateChanged(const GameCore::PlotCoord plot, const bool bIsSubmerging);
    // XP2 declaration 0x28fc3a0
    void OnCapitalCityChanged(const GameCore::City::Instance * pkCity);
    // XP2 declaration 0x28fc510
    void OnWarDeclared(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, GameCore::WarTypes eWarType);
    // XP2 declaration 0x28fc620
    void OnPlayerTurnInitializationComplete(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x28fd790
    void OnCityBuilt(GameCore::City::Instance * pCity, bool bCopiedCity);
    // XP2 declaration 0x28fdc40
    void OnCombatOccurred(const GameCore::Combat::Results & res);
    // XP2 declaration 0x28fdec0
    void OnNationalParkConstructed(GameCore::PlayerTypes ePlayer, GameCore::PlotCoord kLocation);
    // XP2 declaration 0x28fe0c0
    void OnPlayerLevyMilitary(GameCore::PlayerTypes eSuzerain, GameCore::PlayerTypes eCityState);
    // XP2 declaration 0x28fe130
    void OnBuildingConstructed(GameCore::City::Instance * pCity, GameCore::BuildingTypes eBuilding, int iLocation, bool bFinished);
    // XP2 declaration 0x28fe8d0
    void OnCityBesieged(GameCore::City::Instance * pCity);
    // XP2 declaration 0x28fea40
    void OnDistrictConstructed(GameCore::District::Instance * pDistrict);
    // XP2 declaration 0x28ff200
    void OnPreCityConquered(GameCore::PlayerTypes eCapturingPlayer, const GameCore::City::Instance * pkCity, const GameCore::Unit::Instance * pkCapturingUnit);
    // XP2 declaration 0x28ff520
    void OnCityConquered(GameCore::PlayerTypes ePreviousOwner, const GameCore::City::Instance * pkCity);
    // XP2 declaration 0x29001b0
    void OnCapturedUnitCoastalRaid(const GameCore::Unit::Instance * pkCapturingUnit, const GameCore::Unit::Instance * pkCapturedUnit);
    // XP2 declaration 0x29002d0
    void OnPolicyEnacted(GameCore::Player::Instance * pPlayer, GameCore::PolicyTypes ePolicy);
    // XP2 declaration 0x2900480
    void OnEmergencyStarted(GameCore::PlayerTypes ePlayer, GameCore::EmergencyTypes eEmergency, int iInt);
    // XP2 declaration 0x2900620
    void OnEmergencyEnded(GameCore::PlayerTypes eTarget, GameCore::EmergencyTypes eEmergency, int iStartingTurn);
    // XP2 declaration 0x2900740
    void OnGovernorPromoted(const GameCore::Governor::Instance * pGovernor, GameCore::GovernorPromotionTypes ePromotion);
    // XP2 declaration 0x2900970
    void OnPlayerGoldenAgeChanged(GameCore::PlayerTypes ePlayer, bool bStarted);
    // XP2 declaration 0x2900b00
    void OnPlayerDarkAgeChanged(GameCore::PlayerTypes ePlayer, bool bStarted);
    // XP2 declaration 0x2900b40
    void OnCityReligionChanged(GameCore::PlayerTypes ePlayer, GameCore::Player::Instance & pPlayer2, GameCore::ReligionTypes eMajority);
    // XP2 declaration 0x2900ce0
    void OnAllianceLeveled(GameCore::Player::Instance & pPlayer1, GameCore::Player::Instance & pPlayer2, int iLevel);
    // XP2 declaration 0x2900e20
    void OnAllianceDeclared(const GameCore::Player::Instance * pPlayer1, const GameCore::Player::Instance * pPlayer2, GameCore::AllianceTypes eAlliance);
    // XP2 declaration 0x2900fa0
    void OnGovernorEstablished(const GameCore::Governor::Instance * pGovernor, const GameCore::City::Instance * pCity);
    // XP2 declaration 0x29010b0
    void OnMomementRecorded(int iMomentID, GameCore::MomentTypes eMoment, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2901160
    void OnDealEnacted(GameCore::PlayerTypes a, GameCore::PlayerTypes b, const GameCore::Diplomacy::Deal::Instance & deal);
    // XP2 declaration 0x2901290
    void OnCommemorationBegun(GameCore::CommemorationTypes eCommemoration, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29012f0
    void OnCityLoyaltyChanged(GameCore::PlayerTypes ePlayer, const GameCore::City::Instance * pCity);
    // XP2 declaration 0x2901530
    void OnDisloyalCityKept(GameCore::PlayerTypes ePlayer, const GameCore::City::Instance * pCity);
    // XP2 declaration 0x29015b0
    void OnUnitTourismBomb(const GameCore::Unit::Instance * pkUnit, const GameCore::PlotCoord & plot, int iTourism, GameCore::RockBandResultTypes eResult);
    // XP2 declaration 0x2901710
    void OnPlayerHitByRandomEvent(GameCore::RandomEventTypes eEvent, GameCore::PlayerTypes ePlayer, unsigned int iTilesDamaged, unsigned int iPopulationLost, unsigned int iUnitsKilled);
    // XP2 declaration 0x2901810
    void OnRandomEventDamage(GameCore::RandomEventTypes eEvent, const GameCore::Game::PlayerRandomDamageArray & damages);
    // XP2 declaration 0x2901900
    void OnWorldCongressResolutionApply(GameCore::Congress::Manager & cmanager, const GameCore::Congress::Resolution & res, GameCore::PlayerTypes eController);
    // XP2 declaration 0x2901a00
    void OnUnitMoved(GameCore::Unit::Instance * pUnit, const GameCore::PlotCoord & before, const GameCore::PlotCoord & after);
    // XP2 declaration 0x2901af0
    void ClansMode_PlayerAllActionsAchievement(GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes ePlayer);
private:
    GameCore::Context::Instance * m_Context;  // 0x0
    bool m_Started;  // 0x8
    GameCore::Context::PlayerIntArray m_aiTurnLastCivicBoost;  // 0x10
    GameCore::Context::PlayerIntArray m_aiTurnLastTechBoost;  // 0x28
    GameCore::Context::PlayerIntArray m_aiNumCivicBoostsThisTurn;  // 0x40
    GameCore::Context::PlayerIntArray m_aiNumTechBoostsThisTurn;  // 0x58
    GameCore::Context::PlayerIntArray m_aiTurnFormalWar;  // 0x70
    GameCore::Context::PlayerIntArray m_aiTurnSurpriseWar;  // 0x88
    GameCore::Context::PlayerIntArray m_aiEmergencies;  // 0xa0
    GameCore::Context::PlayerIntArray m_aiGoldenAges;  // 0xb8
    GameCore::Context::PlayerIntArray m_aiGoldenAgeEra;  // 0xd0
    GameCore::Context::PlayerIntArray m_aiUnitsTrained;  // 0xe8
    GameCore::Context::PlayerIntArray m_aiCitiesConquered;  // 0x100
    GameCore::Context::PlayerIntArray m_aiCarbonRecaptures;  // 0x118
    GameCore::Context::PlayerIntArray m_aiNobelBits;  // 0x130
    GameCore::Context::PlayerIntArray m_aiPlagueDoctorsTrained;  // 0x148
    bool m_bDarwin;  // 0x160
    bool m_bNewton;  // 0x161
    bool m_bCometStrike;  // 0x162
    int m_iPlayerCitiesLostInDarkAge;  // 0x164
    int m_iPlayerTechBoostsPastCurrentEra;  // 0x168
    xp2::Type<"const int"> NOBELBITS_LITERATURE;
    xp2::Type<"const int"> NOBELBITS_PEACE;
    xp2::Type<"const int"> NOBELBITS_PHYSICS;
    xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >"> m_DidoMoveContinents;  // 0x170
    xp2::Type<"std::MSVC2012::unordered_set<int, std::MSVC2012::hash<int>, std::__1::equal_to<int>, std::__1::allocator<int> >"> m_CitiesWithFullHealthPerTurn;  // 0x188
    xp2::Type<"std::__1::map<GameCore::Player::ComponentID, unsigned int, std::__1::less<GameCore::Player::ComponentID>, std::__1::allocator<std::__1::pair<const GameCore::Player::ComponentID, unsigned int> > >"> m_DistrictsPillagedByRandomEvents;  // 0x1d0
    xp2::Type<"GameCore::Message::Handle"> m_OnTeamVictoriousHandle;  // 0x1e8
    xp2::Type<"GameCore::Message::Handle"> m_PlayerDefeatedHandle;  // 0x1f8
    xp2::Type<"GameCore::Message::Handle"> m_OnCivicBoostTriggeredHandle;  // 0x208
    xp2::Type<"GameCore::Message::Handle"> m_OnTechnologyBoostTriggeredHandle;  // 0x218
    xp2::Type<"GameCore::Message::Handle"> m_OnInquisitionLaunchedHandle;  // 0x228
    xp2::Type<"GameCore::Message::Handle"> m_OnSpyGreatWorkHeistHandle;  // 0x238
    xp2::Type<"GameCore::Message::Handle"> m_OnGreatPersonActivatedHandle;  // 0x248
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerGaveInfluenceTokenHandle;  // 0x258
    xp2::Type<"GameCore::Message::Handle"> m_OnGovernmentEnactedHandle;  // 0x268
    xp2::Type<"GameCore::Message::Handle"> m_OnImprovementConstructedHandle;  // 0x278
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitFormationChangedHandle;  // 0x288
    xp2::Type<"GameCore::Message::Handle"> m_OnContaminationClearedHandle;  // 0x298
    xp2::Type<"GameCore::Message::Handle"> m_OnDiplomaticVisibilityChangedHandle;  // 0x2a8
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitCreatedHandle;  // 0x2b8
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitCreatedInCityHandle;  // 0x2c8
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitArmyFormedHandle;  // 0x2d8
    xp2::Type<"GameCore::Message::Handle"> m_OnCityPopulationChangedHandle;  // 0x2e8
    xp2::Type<"GameCore::Message::Handle"> m_OnCityLostToDarkAgeHandle;  // 0x2f8
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitWMDStrikeHandle;  // 0x308
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitNamedHandle;  // 0x318
    xp2::Type<"GameCore::Message::Handle"> m_OnImportResourceHandle;  // 0x328
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitAirLiftedHandle;  // 0x338
    xp2::Type<"GameCore::Message::Handle"> m_OnWarDeclaredHandle;  // 0x348
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerTurnInitializationCompleteHandle;  // 0x358
    xp2::Type<"GameCore::Message::Handle"> m_OnCityBuiltHandle;  // 0x368
    xp2::Type<"GameCore::Message::Handle"> m_OnCombatOccurredHandle;  // 0x378
    xp2::Type<"GameCore::Message::Handle"> m_OnNationalParkConstructedHandle;  // 0x388
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerLevyMilitaryHandle;  // 0x398
    xp2::Type<"GameCore::Message::Handle"> m_OnBuildingConstructedHandle;  // 0x3a8
    xp2::Type<"GameCore::Message::Handle"> m_OnCityBesiegedHandle;  // 0x3b8
    xp2::Type<"GameCore::Message::Handle"> m_OnDistrictConstructedHandle;  // 0x3c8
    xp2::Type<"GameCore::Message::Handle"> m_OnPreCityConqueredHandle;  // 0x3d8
    xp2::Type<"GameCore::Message::Handle"> m_OnCityConqueredHandle;  // 0x3e8
    xp2::Type<"GameCore::Message::Handle"> m_OnCapturedUnitCoastalRaidHandle;  // 0x3f8
    xp2::Type<"GameCore::Message::Handle"> m_OnPlotAcquiredFromCultureBomb;  // 0x408
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitPromotionEarned;  // 0x418
    xp2::Type<"GameCore::Message::Handle"> m_OnCityChangesReligion;  // 0x428
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitReligiousHeal;  // 0x438
    xp2::Type<"GameCore::Message::Handle"> m_OnPolicyEnactedHandle;  // 0x448
    xp2::Type<"GameCore::Message::Handle"> m_OnEmergencyStartedHandle;  // 0x458
    xp2::Type<"GameCore::Message::Handle"> m_OnEmergencyEndedHandle;  // 0x468
    xp2::Type<"GameCore::Message::Handle"> m_OnSpyNeutralizeGovernorHandle;  // 0x478
    xp2::Type<"GameCore::Message::Handle"> m_OnGovernorPromotedHandle;  // 0x488
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerGoldenAgeChangedHandle;  // 0x498
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerDarkAgeChangedHandle;  // 0x4a8
    xp2::Type<"GameCore::Message::Handle"> m_OnCityReligionChangedHandle;  // 0x4b8
    xp2::Type<"GameCore::Message::Handle"> m_OnAllianceLeveledHandle;  // 0x4c8
    xp2::Type<"GameCore::Message::Handle"> m_OnAllianceDeclaredHandle;  // 0x4d8
    xp2::Type<"GameCore::Message::Handle"> m_OnGovernorEstablishedHandle;  // 0x4e8
    xp2::Type<"GameCore::Message::Handle"> m_OnMomementRecordedHandle;  // 0x4f8
    xp2::Type<"GameCore::Message::Handle"> m_OnDealEnactedHandle;  // 0x508
    xp2::Type<"GameCore::Message::Handle"> m_OnCommemorationBegunHandle;  // 0x518
    xp2::Type<"GameCore::Message::Handle"> m_OnCityLoyaltyChangedHandle;  // 0x528
    xp2::Type<"GameCore::Message::Handle"> m_OnDisloyalCityKeptHandle;  // 0x538
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitDiscoveredVolcanoHandle;  // 0x548
    xp2::Type<"GameCore::Message::Handle"> m_OnCapitalCityChangedHandle;  // 0x558
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitKilledInCombatHandle;  // 0x568
    xp2::Type<"GameCore::Message::Handle"> m_OnTradeRouteStartedHandle;  // 0x578
    xp2::Type<"GameCore::Message::Handle"> m_OnGameTurnStartedHandle;  // 0x588
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitTourismBomb;  // 0x598
    xp2::Type<"GameCore::Message::Handle"> m_OnProjectAdvancedInCityHandle;  // 0x5a8
    xp2::Type<"GameCore::Message::Handle"> m_OnTechnologyResearchedHandle;  // 0x5b8
    xp2::Type<"GameCore::Message::Handle"> m_OnCityRenamedHandle;  // 0x5c8
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerHitByRandomEventHandle;  // 0x5d8
    xp2::Type<"GameCore::Message::Handle"> m_OnWorldCongressResolutionApplyHandle;  // 0x5e8
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitMovedEventHandle;  // 0x5f8
    xp2::Type<"GameCore::Message::Handle"> m_OnRandomEventDamageEventHandle;  // 0x608
    xp2::Type<"GameCore::Message::Handle"> m_OnPlotPreSubmergedStateChangedHandle;  // 0x618
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitSacrificed;  // 0x628
    xp2::Type<"GameCore::Message::Handle"> m_OnHeroCreated;  // 0x638
    xp2::Type<"GameCore::Message::Handle"> m_OnBarbarianTribeRaided;  // 0x648
    xp2::Type<"GameCore::Message::Handle"> m_OnBarbarianTribeHired;  // 0x658
    xp2::Type<"GameCore::Message::Handle"> m_OnBarbarianTribeBribed;  // 0x668
    xp2::Type<"GameCore::Message::Handle"> m_OnBarbarianTribeUnitRansomed;  // 0x678
    xp2::Type<"GameCore::Message::Handle"> m_OnBarbarianTribeIncited;  // 0x688
    xp2::Type<"GameCore::Message::Handle"> m_OnTradingPostChanged;  // 0x698
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitTakeDefenseDamage;  // 0x6a8
};

} // namespace xp2::GameCore::Context
