#pragma once

#if 0 // XP2 scaffold
// GameCore::Context::Achievements
namespace GameCore::Context {
class Achievements {
public:
    // XP2 declaration 0x28ecc00
    Achievements(GameCore::Context::Instance * context);
    // XP2 declaration 0x28edda0
    ~Achievements();
    // XP2 declaration 0x28ee210
    bool StartupGame();
    // XP2 declaration 0x28f1af0
    bool ShutdownGame();
    // XP2 declaration 0x28edbe0
    void Reset();
    // XP2 declaration 0x28f1f60
    void UnlockAchievement(GameCore::PlayerTypes ePlayer, const char * szAchievement);
    // XP2 declaration 0x28f1ff0
    void IncrementStatAchievement(GameCore::PlayerTypes ePlayer, const char * szStatName, const char * szAchievementName, int unlockThreshold, int progressDelta, int delta);
protected:
    // XP2 declaration 0x28f1ec0
    bool CheckIntegrity();
    // XP2 declaration 0x28f1ee0
    bool CanUnlockAchievements();
    // XP2 declaration 0x28f2070
    bool IsRegularGame();
    // XP2 declaration 0x28f20e0
    bool IsRuleset(const char * szRuleset);
    // XP2 declaration 0x28f1f20
    bool IsNotTutorial();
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
    // XP2 declaration 0x2901af0
    void ClansMode_PlayerAllActionsAchievement(GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x28f85b0
    void OnTeamVictorious(GameCore::TeamTypes team, GameCore::VictoryTypes victory);
    // XP2 declaration 0x28f0dc0
    void OnPlayerDefeated(GameCore::PlayerTypes player, GameCore::DefeatTypes defeat);
    // XP2 declaration 0x28f8680
    void OnCivicBoostTriggered(GameCore::Player::Instance * pkPlayer, GameCore::CivicTypes eCivic);
    // XP2 declaration 0x28f8740
    void OnTechBoostTriggered(GameCore::Player::Instance * pkPlayer, GameCore::TechTypes eTech);
    // XP2 declaration 0x28f8900
    void OnInquisitionLaunched(GameCore::PlayerTypes ePlayer, GameCore::ReligionTypes eReligion);
    // XP2 declaration 0x28f8970
    void OnSpyGreatWorkHeist(GameCore::PlayerTypes ePlayer, GameCore::City::Instance * pkCity, bool bDetected);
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
    // XP2 declaration 0x28f0f40
    void OnPlotAcquiredFromCultureBomb(GameCore::PlayerTypes eAcquiringPlayer, const GameCore::PlotCoord & kLocation, const GameCore::PlotCoord & kStealerLocation, GameCore::BuildingTypes eRemovedWonder, GameCore::ImprovementTypes eStolenImprovement, GameCore::PlayerTypes eFormerOwner);
    // XP2 declaration 0x28f1210
    void OnUnitPromotionEarned(const GameCore::Unit::Instance * unit, GameCore::UnitPromotionTypes ePromotion);
    // XP2 declaration 0x28f05b0
    void OnCityChangesReligion(GameCore::City::Instance * pCity, GameCore::ReligionTypes eOldReligion, GameCore::ReligionTypes eNewReligion);
    // XP2 declaration 0x28f1280
    void OnUnitReligiousHeal(const GameCore::Unit::Instance * unit, int numUnitsHealed);
    // XP2 declaration 0x29002d0
    void OnPolicyEnacted(GameCore::Player::Instance * pPlayer, GameCore::PolicyTypes ePolicy);
    // XP2 declaration 0x2900480
    void OnEmergencyStarted(GameCore::PlayerTypes ePlayer, GameCore::EmergencyTypes eEmergency, int iInt);
    // XP2 declaration 0x28f89b0
    void OnSpyNeutralizeGovernor(GameCore::PlayerTypes ePlayer, GameCore::City::Instance * pkCity, bool bDetected);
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
    // XP2 declaration 0x28fb070
    void OnUnitDiscoveredVolcano(const GameCore::Unit::Instance * pkUnit, int iPlotIndex);
    // XP2 declaration 0x28fc3a0
    void OnCapitalCityChanged(const GameCore::City::Instance * pkCity);
    // XP2 declaration 0x28fb140
    void OnUnitKilledInCombat(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Instance * pkKiller);
    // XP2 declaration 0x28fb6a0
    void OnTradeRouteStarted(const GameCore::Player::CityID & pOrigin, const GameCore::Player::CityID & pDestination);
    // XP2 declaration 0x28fba50
    void OnGameTurnStarted(uint uTurn);
    // XP2 declaration 0x29015b0
    void OnUnitTourismBomb(const GameCore::Unit::Instance * pkUnit, const GameCore::PlotCoord & plot, int iTourism, GameCore::RockBandResultTypes eResult);
    // XP2 declaration 0x28fb9a0
    void OnProjectAdvancedInCity(GameCore::City::Instance * pCity, GameCore::ProjectTypes eProj);
    // XP2 declaration 0x28fb8c0
    void OnTechnologyResearched(GameCore::Player::Instance * pPlayer, GameCore::TechTypes eTechType);
    // XP2 declaration 0x28fb7e0
    void OnCityRenamed(const GameCore::City::Instance & City);
    // XP2 declaration 0x2900620
    void OnEmergencyEnded(GameCore::PlayerTypes eTarget, GameCore::EmergencyTypes eEmergency, int iStartingTurn);
    // XP2 declaration 0x2901710
    void OnPlayerHitByRandomEvent(GameCore::RandomEventTypes eEvent, GameCore::PlayerTypes ePlayer, uint iTilesDamaged, uint iPopulationLost, uint iUnitsKilled);
    // XP2 declaration 0x2901900
    void OnWorldCongressResolutionApply(GameCore::Congress::Manager & cmanager, const GameCore::Congress::Resolution & res, GameCore::PlayerTypes eController);
    // XP2 declaration 0x2901a00
    void OnUnitMoved(GameCore::Unit::Instance * pUnit, const GameCore::PlotCoord & before, const GameCore::PlotCoord & after);
    // XP2 declaration 0x2901810
    void OnRandomEventDamage(GameCore::RandomEventTypes eEvent, const GameCore::Game::PlayerRandomDamageArray & damages);
    // XP2 declaration 0x28fc280
    void OnPlotPreSubmergedStateChanged(const GameCore::PlotCoord plot, const bool bIsSubmerging);
    // XP2 declaration 0x28fa150
    void OnUnitSacrificed(const GameCore::Unit::Instance * pUnit, const GameCore::Unit::Instance * pSoothsayer);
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
private:
    GameCore::Context::Instance * m_Context;  // offset 0x0
    bool m_Started;  // offset 0x8
    GameCore::Context::PlayerIntArray m_aiTurnLastCivicBoost;  // offset 0x10
    GameCore::Context::PlayerIntArray m_aiTurnLastTechBoost;  // offset 0x28
    GameCore::Context::PlayerIntArray m_aiNumCivicBoostsThisTurn;  // offset 0x40
    GameCore::Context::PlayerIntArray m_aiNumTechBoostsThisTurn;  // offset 0x58
    GameCore::Context::PlayerIntArray m_aiTurnFormalWar;  // offset 0x70
    GameCore::Context::PlayerIntArray m_aiTurnSurpriseWar;  // offset 0x88
    GameCore::Context::PlayerIntArray m_aiEmergencies;  // offset 0xa0
    GameCore::Context::PlayerIntArray m_aiGoldenAges;  // offset 0xb8
    GameCore::Context::PlayerIntArray m_aiGoldenAgeEra;  // offset 0xd0
    GameCore::Context::PlayerIntArray m_aiUnitsTrained;  // offset 0xe8
    GameCore::Context::PlayerIntArray m_aiCitiesConquered;  // offset 0x100
    GameCore::Context::PlayerIntArray m_aiCarbonRecaptures;  // offset 0x118
    GameCore::Context::PlayerIntArray m_aiNobelBits;  // offset 0x130
    GameCore::Context::PlayerIntArray m_aiPlagueDoctorsTrained;  // offset 0x148
    bool m_bDarwin;  // offset 0x160
    bool m_bNewton;  // offset 0x161
    bool m_bCometStrike;  // offset 0x162
    int m_iPlayerCitiesLostInDarkAge;  // offset 0x164
    int m_iPlayerTechBoostsPastCurrentEra;  // offset 0x168
    static const int NOBELBITS_LITERATURE = 1;
    static const int NOBELBITS_PEACE = 2;
    static const int NOBELBITS_PHYSICS = 4;
    Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > m_DidoMoveContinents;  // offset 0x170
    std::MSVC2012::unordered_set<int, std::MSVC2012::hash<int>, std::__1::equal_to<int>, std::__1::allocator<int> > m_CitiesWithFullHealthPerTurn;  // offset 0x188
    std::__1::map<GameCore::Player::ComponentID, unsigned int, std::__1::less<GameCore::Player::ComponentID>, std::__1::allocator<std::__1::pair<const GameCore::Player::ComponentID, unsigned int> > > m_DistrictsPillagedByRandomEvents;  // offset 0x1d0
    GameCore::Message::Handle m_OnTeamVictoriousHandle;  // offset 0x1e8
    GameCore::Message::Handle m_PlayerDefeatedHandle;  // offset 0x1f8
    GameCore::Message::Handle m_OnCivicBoostTriggeredHandle;  // offset 0x208
    GameCore::Message::Handle m_OnTechnologyBoostTriggeredHandle;  // offset 0x218
    GameCore::Message::Handle m_OnInquisitionLaunchedHandle;  // offset 0x228
    GameCore::Message::Handle m_OnSpyGreatWorkHeistHandle;  // offset 0x238
    GameCore::Message::Handle m_OnGreatPersonActivatedHandle;  // offset 0x248
    GameCore::Message::Handle m_OnPlayerGaveInfluenceTokenHandle;  // offset 0x258
    GameCore::Message::Handle m_OnGovernmentEnactedHandle;  // offset 0x268
    GameCore::Message::Handle m_OnImprovementConstructedHandle;  // offset 0x278
    GameCore::Message::Handle m_OnUnitFormationChangedHandle;  // offset 0x288
    GameCore::Message::Handle m_OnContaminationClearedHandle;  // offset 0x298
    GameCore::Message::Handle m_OnDiplomaticVisibilityChangedHandle;  // offset 0x2a8
    GameCore::Message::Handle m_OnUnitCreatedHandle;  // offset 0x2b8
    GameCore::Message::Handle m_OnUnitCreatedInCityHandle;  // offset 0x2c8
    GameCore::Message::Handle m_OnUnitArmyFormedHandle;  // offset 0x2d8
    GameCore::Message::Handle m_OnCityPopulationChangedHandle;  // offset 0x2e8
    GameCore::Message::Handle m_OnCityLostToDarkAgeHandle;  // offset 0x2f8
    GameCore::Message::Handle m_OnUnitWMDStrikeHandle;  // offset 0x308
    GameCore::Message::Handle m_OnUnitNamedHandle;  // offset 0x318
    GameCore::Message::Handle m_OnImportResourceHandle;  // offset 0x328
    GameCore::Message::Handle m_OnUnitAirLiftedHandle;  // offset 0x338
    GameCore::Message::Handle m_OnWarDeclaredHandle;  // offset 0x348
    GameCore::Message::Handle m_OnPlayerTurnInitializationCompleteHandle;  // offset 0x358
    GameCore::Message::Handle m_OnCityBuiltHandle;  // offset 0x368
    GameCore::Message::Handle m_OnCombatOccurredHandle;  // offset 0x378
    GameCore::Message::Handle m_OnNationalParkConstructedHandle;  // offset 0x388
    GameCore::Message::Handle m_OnPlayerLevyMilitaryHandle;  // offset 0x398
    GameCore::Message::Handle m_OnBuildingConstructedHandle;  // offset 0x3a8
    GameCore::Message::Handle m_OnCityBesiegedHandle;  // offset 0x3b8
    GameCore::Message::Handle m_OnDistrictConstructedHandle;  // offset 0x3c8
    GameCore::Message::Handle m_OnPreCityConqueredHandle;  // offset 0x3d8
    GameCore::Message::Handle m_OnCityConqueredHandle;  // offset 0x3e8
    GameCore::Message::Handle m_OnCapturedUnitCoastalRaidHandle;  // offset 0x3f8
    GameCore::Message::Handle m_OnPlotAcquiredFromCultureBomb;  // offset 0x408
    GameCore::Message::Handle m_OnUnitPromotionEarned;  // offset 0x418
    GameCore::Message::Handle m_OnCityChangesReligion;  // offset 0x428
    GameCore::Message::Handle m_OnUnitReligiousHeal;  // offset 0x438
    GameCore::Message::Handle m_OnPolicyEnactedHandle;  // offset 0x448
    GameCore::Message::Handle m_OnEmergencyStartedHandle;  // offset 0x458
    GameCore::Message::Handle m_OnEmergencyEndedHandle;  // offset 0x468
    GameCore::Message::Handle m_OnSpyNeutralizeGovernorHandle;  // offset 0x478
    GameCore::Message::Handle m_OnGovernorPromotedHandle;  // offset 0x488
    GameCore::Message::Handle m_OnPlayerGoldenAgeChangedHandle;  // offset 0x498
    GameCore::Message::Handle m_OnPlayerDarkAgeChangedHandle;  // offset 0x4a8
    GameCore::Message::Handle m_OnCityReligionChangedHandle;  // offset 0x4b8
    GameCore::Message::Handle m_OnAllianceLeveledHandle;  // offset 0x4c8
    GameCore::Message::Handle m_OnAllianceDeclaredHandle;  // offset 0x4d8
    GameCore::Message::Handle m_OnGovernorEstablishedHandle;  // offset 0x4e8
    GameCore::Message::Handle m_OnMomementRecordedHandle;  // offset 0x4f8
    GameCore::Message::Handle m_OnDealEnactedHandle;  // offset 0x508
    GameCore::Message::Handle m_OnCommemorationBegunHandle;  // offset 0x518
    GameCore::Message::Handle m_OnCityLoyaltyChangedHandle;  // offset 0x528
    GameCore::Message::Handle m_OnDisloyalCityKeptHandle;  // offset 0x538
    GameCore::Message::Handle m_OnUnitDiscoveredVolcanoHandle;  // offset 0x548
    GameCore::Message::Handle m_OnCapitalCityChangedHandle;  // offset 0x558
    GameCore::Message::Handle m_OnUnitKilledInCombatHandle;  // offset 0x568
    GameCore::Message::Handle m_OnTradeRouteStartedHandle;  // offset 0x578
    GameCore::Message::Handle m_OnGameTurnStartedHandle;  // offset 0x588
    GameCore::Message::Handle m_OnUnitTourismBomb;  // offset 0x598
    GameCore::Message::Handle m_OnProjectAdvancedInCityHandle;  // offset 0x5a8
    GameCore::Message::Handle m_OnTechnologyResearchedHandle;  // offset 0x5b8
    GameCore::Message::Handle m_OnCityRenamedHandle;  // offset 0x5c8
    GameCore::Message::Handle m_OnPlayerHitByRandomEventHandle;  // offset 0x5d8
    GameCore::Message::Handle m_OnWorldCongressResolutionApplyHandle;  // offset 0x5e8
    GameCore::Message::Handle m_OnUnitMovedEventHandle;  // offset 0x5f8
    GameCore::Message::Handle m_OnRandomEventDamageEventHandle;  // offset 0x608
    GameCore::Message::Handle m_OnPlotPreSubmergedStateChangedHandle;  // offset 0x618
    GameCore::Message::Handle m_OnUnitSacrificed;  // offset 0x628
    GameCore::Message::Handle m_OnHeroCreated;  // offset 0x638
    GameCore::Message::Handle m_OnBarbarianTribeRaided;  // offset 0x648
    GameCore::Message::Handle m_OnBarbarianTribeHired;  // offset 0x658
    GameCore::Message::Handle m_OnBarbarianTribeBribed;  // offset 0x668
    GameCore::Message::Handle m_OnBarbarianTribeUnitRansomed;  // offset 0x678
    GameCore::Message::Handle m_OnBarbarianTribeIncited;  // offset 0x688
    GameCore::Message::Handle m_OnTradingPostChanged;  // offset 0x698
    GameCore::Message::Handle m_OnUnitTakeDefenseDamage;  // offset 0x6a8
};
}
#endif // XP2 scaffold
