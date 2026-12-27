#pragma once

#include "Libraries.hpp"
#include "MSVC2012.hpp"

namespace GameCore::Barbarian { class Instance; }
namespace GameCore::City { class Instance; }
namespace GameCore::Combat { class Results; }
namespace GameCore::Congress { class Manager; }
namespace GameCore::Congress { class Resolution; }
namespace GameCore::Context { class Instance; }
namespace GameCore::Diplomacy::Deal { class Instance; }
namespace GameCore::District { class Instance; }
namespace GameCore::Game { struct PlayerRandomDamageArray; }
namespace GameCore::Governor { class Instance; }
namespace GameCore { struct ImprovementInitializationParameters; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/AllianceTypes.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/CivicTypes.hpp"
#include "GameCore/CommemorationTypes.hpp"
#include "GameCore/Context/PlayerIntArray.hpp"
#include "GameCore/DefeatTypes.hpp"
#include "GameCore/EmergencyTypes.hpp"
#include "GameCore/GovernmentTypes.hpp"
#include "GameCore/GovernorPromotionTypes.hpp"
#include "GameCore/GreatPersonIndividualTypes.hpp"
#include "GameCore/HeroClassTypes.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/MomentTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PolicyTypes.hpp"
#include "GameCore/ProjectTypes.hpp"
#include "GameCore/RandomEventTypes.hpp"
#include "GameCore/ReligionTypes.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "GameCore/RockBandResultTypes.hpp"
#include "GameCore/TeamTypes.hpp"
#include "GameCore/TechTypes.hpp"
#include "GameCore/UnitPromotionTypes.hpp"
#include "GameCore/UnitTypes.hpp"
#include "GameCore/VictoryTypes.hpp"
#include "GameCore/WMDTypes.hpp"
#include "GameCore/WarTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::Context { class Achievements; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Context::Achievements &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Context::Achievements &);
}

namespace GameCore::Context {

class Achievements {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Context::Achievements &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Context::Achievements &);
    GameCore::Context::Instance * m_Context;
    bool m_Started;
    GameCore::Context::PlayerIntArray m_aiTurnLastCivicBoost;
    GameCore::Context::PlayerIntArray m_aiTurnLastTechBoost;
    GameCore::Context::PlayerIntArray m_aiNumCivicBoostsThisTurn;
    GameCore::Context::PlayerIntArray m_aiNumTechBoostsThisTurn;
    GameCore::Context::PlayerIntArray m_aiTurnFormalWar;
    GameCore::Context::PlayerIntArray m_aiTurnSurpriseWar;
    GameCore::Context::PlayerIntArray m_aiEmergencies;
    GameCore::Context::PlayerIntArray m_aiGoldenAges;
    GameCore::Context::PlayerIntArray m_aiGoldenAgeEra;
    GameCore::Context::PlayerIntArray m_aiUnitsTrained;
    GameCore::Context::PlayerIntArray m_aiCitiesConquered;
    GameCore::Context::PlayerIntArray m_aiCarbonRecaptures;
    GameCore::Context::PlayerIntArray m_aiNobelBits;
    GameCore::Context::PlayerIntArray m_aiPlagueDoctorsTrained;
    bool m_bDarwin;
    bool m_bNewton;
    bool m_bCometStrike;
    int m_iPlayerCitiesLostInDarkAge;
    int m_iPlayerTechBoostsPastCurrentEra;
    static const int NOBELBITS_LITERATURE = 1;
    static const int NOBELBITS_PEACE = 2;
    static const int NOBELBITS_PHYSICS = 4;
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > m_DidoMoveContinents;
    std::MSVC2012::unordered_set<int, std::MSVC2012::hash<int>, std::equal_to<int>, std::allocator<int> > m_CitiesWithFullHealthPerTurn;
    std::map<GameCore::Player::ComponentID, unsigned int, std::less<GameCore::Player::ComponentID>, std::allocator<std::pair<const GameCore::Player::ComponentID, unsigned int> > > m_DistrictsPillagedByRandomEvents;
    GameCore::Message::Handle m_OnTeamVictoriousHandle;
    GameCore::Message::Handle m_PlayerDefeatedHandle;
    GameCore::Message::Handle m_OnCivicBoostTriggeredHandle;
    GameCore::Message::Handle m_OnTechnologyBoostTriggeredHandle;
    GameCore::Message::Handle m_OnInquisitionLaunchedHandle;
    GameCore::Message::Handle m_OnSpyGreatWorkHeistHandle;
    GameCore::Message::Handle m_OnGreatPersonActivatedHandle;
    GameCore::Message::Handle m_OnPlayerGaveInfluenceTokenHandle;
    GameCore::Message::Handle m_OnGovernmentEnactedHandle;
    GameCore::Message::Handle m_OnImprovementConstructedHandle;
    GameCore::Message::Handle m_OnUnitFormationChangedHandle;
    GameCore::Message::Handle m_OnContaminationClearedHandle;
    GameCore::Message::Handle m_OnDiplomaticVisibilityChangedHandle;
    GameCore::Message::Handle m_OnUnitCreatedHandle;
    GameCore::Message::Handle m_OnUnitCreatedInCityHandle;
    GameCore::Message::Handle m_OnUnitArmyFormedHandle;
    GameCore::Message::Handle m_OnCityPopulationChangedHandle;
    GameCore::Message::Handle m_OnCityLostToDarkAgeHandle;
    GameCore::Message::Handle m_OnUnitWMDStrikeHandle;
    GameCore::Message::Handle m_OnUnitNamedHandle;
    GameCore::Message::Handle m_OnImportResourceHandle;
    GameCore::Message::Handle m_OnUnitAirLiftedHandle;
    GameCore::Message::Handle m_OnWarDeclaredHandle;
    GameCore::Message::Handle m_OnPlayerTurnInitializationCompleteHandle;
    GameCore::Message::Handle m_OnCityBuiltHandle;
    GameCore::Message::Handle m_OnCombatOccurredHandle;
    GameCore::Message::Handle m_OnNationalParkConstructedHandle;
    GameCore::Message::Handle m_OnPlayerLevyMilitaryHandle;
    GameCore::Message::Handle m_OnBuildingConstructedHandle;
    GameCore::Message::Handle m_OnCityBesiegedHandle;
    GameCore::Message::Handle m_OnDistrictConstructedHandle;
    GameCore::Message::Handle m_OnPreCityConqueredHandle;
    GameCore::Message::Handle m_OnCityConqueredHandle;
    GameCore::Message::Handle m_OnCapturedUnitCoastalRaidHandle;
    GameCore::Message::Handle m_OnPlotAcquiredFromCultureBomb;
    GameCore::Message::Handle m_OnUnitPromotionEarned;
    GameCore::Message::Handle m_OnCityChangesReligion;
    GameCore::Message::Handle m_OnUnitReligiousHeal;
    GameCore::Message::Handle m_OnPolicyEnactedHandle;
    GameCore::Message::Handle m_OnEmergencyStartedHandle;
    GameCore::Message::Handle m_OnEmergencyEndedHandle;
    GameCore::Message::Handle m_OnSpyNeutralizeGovernorHandle;
    GameCore::Message::Handle m_OnGovernorPromotedHandle;
    GameCore::Message::Handle m_OnPlayerGoldenAgeChangedHandle;
    GameCore::Message::Handle m_OnPlayerDarkAgeChangedHandle;
    GameCore::Message::Handle m_OnCityReligionChangedHandle;
    GameCore::Message::Handle m_OnAllianceLeveledHandle;
    GameCore::Message::Handle m_OnAllianceDeclaredHandle;
    GameCore::Message::Handle m_OnGovernorEstablishedHandle;
    GameCore::Message::Handle m_OnMomementRecordedHandle;
    GameCore::Message::Handle m_OnDealEnactedHandle;
    GameCore::Message::Handle m_OnCommemorationBegunHandle;
    GameCore::Message::Handle m_OnCityLoyaltyChangedHandle;
    GameCore::Message::Handle m_OnDisloyalCityKeptHandle;
    GameCore::Message::Handle m_OnUnitDiscoveredVolcanoHandle;
    GameCore::Message::Handle m_OnCapitalCityChangedHandle;
    GameCore::Message::Handle m_OnUnitKilledInCombatHandle;
    GameCore::Message::Handle m_OnTradeRouteStartedHandle;
    GameCore::Message::Handle m_OnGameTurnStartedHandle;
    GameCore::Message::Handle m_OnUnitTourismBomb;
    GameCore::Message::Handle m_OnProjectAdvancedInCityHandle;
    GameCore::Message::Handle m_OnTechnologyResearchedHandle;
    GameCore::Message::Handle m_OnCityRenamedHandle;
    GameCore::Message::Handle m_OnPlayerHitByRandomEventHandle;
    GameCore::Message::Handle m_OnWorldCongressResolutionApplyHandle;
    GameCore::Message::Handle m_OnUnitMovedEventHandle;
    GameCore::Message::Handle m_OnRandomEventDamageEventHandle;
    GameCore::Message::Handle m_OnPlotPreSubmergedStateChangedHandle;
    GameCore::Message::Handle m_OnUnitSacrificed;
    GameCore::Message::Handle m_OnHeroCreated;
    GameCore::Message::Handle m_OnBarbarianTribeRaided;
    GameCore::Message::Handle m_OnBarbarianTribeHired;
    GameCore::Message::Handle m_OnBarbarianTribeBribed;
    GameCore::Message::Handle m_OnBarbarianTribeUnitRansomed;
    GameCore::Message::Handle m_OnBarbarianTribeIncited;
    GameCore::Message::Handle m_OnTradingPostChanged;
    GameCore::Message::Handle m_OnUnitTakeDefenseDamage;
public:
    // XP2 declaration 0x28ecc00
    Achievements(GameCore::Context::Instance * context);
    // XP2 declaration 0x28edda0
    ~Achievements() = default;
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
};

} // namespace GameCore::Context
