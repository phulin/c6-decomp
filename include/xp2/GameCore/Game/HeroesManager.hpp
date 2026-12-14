#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/Component/IInstance.hpp"

namespace xp2::GameCore::Game {

class HeroesManager : public GameCore::Game::Component::IInstance {
public:
    class HeroTrackingData;
    class PlayerHeroesTrackingData;
    // XP2 declaration 0x2654b60
    static const GameCore::Game::HeroesManager & Get();
    // XP2 declaration 0x2654c20
    static GameCore::Game::HeroesManager * CreateComponent();
    // XP2 declaration 0x2654c90
    HeroesManager();
    // XP2 declaration 0x26550c0
    // XP2 declaration 0x26551e0
    virtual ~HeroesManager();
    // XP2 declaration 0x2655220
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
private:
    // XP2 declaration 0x2655360
    void SubscribeToSignals();
    // XP2 declaration 0x2655c50
    void InitializeLogging();
public:
    // XP2 declaration 0x2655da0
    virtual void Uninitialize();
private:
    // XP2 declaration 0x2655df0
    void UnsubscribeFromSignals();
public:
    // XP2 declaration 0x2656090
    const GameCore::Game::Instance * GetParent() const;
    // XP2 declaration 0x26560a0
    GameCore::Game::Instance * EditParent();
private:
    // XP2 declaration 0x2657370
    void OnArtifactExtracted(GameCore::Unit::Instance * pkUnit, GameCore::Map::Plot::Instance * pkPlot, GameCore::GreatWorkTypes eGreatWork);
    // XP2 declaration 0x2657600
    void OnUnitFindWonder(const GameCore::Unit::Instance * pkViewingUnit, GameCore::FeatureTypes eNaturalWonderFeature, GameCore::PlotCoord kLocation);
    // XP2 declaration 0x2657720
    void OnUnitFindNewContinent(const GameCore::Unit::Instance * pkViewingUnit, GameCore::ContinentTypes eContinent);
    // XP2 declaration 0x2657840
    void OnCheckNewFaithPurchases(GameCore::PlayerTypes ePlayer, GameCore::FixedPoint xNewFaithTotal, GameCore::FixedPoint xOldFaithTotal);
public:
    // XP2 declaration 0x2657a00
    void LogEvent(GameCore::HeroClassTypes eHeroClass, GameCore::PlayerTypes ePlayer, String::Basic sEvent) const;
private:
    // XP2 declaration 0x2657c60
    void SendHeroClaimedByPlayerNotifications(const GameCore::Player::Instance & kClaimingPlayer, const GameCore::Definition::HeroClass & kHeroInfo, const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2658210
    void SendHeroExpiredNotifications(const GameCore::Unit::Instance & pkHeroUnit, const GameCore::PlotCoord & kLocation, const bool bKilled) const;
    // XP2 declaration 0x2658530
    void OnMetPlayer(GameCore::Player::Instance * pkFirstPlayer, GameCore::Player::Instance * pkSecondPlayer);
    // XP2 declaration 0x26585d0
    void OnPlayerGaveInfluenceToken(GameCore::Player::Instance * pkFromPlayer, GameCore::Player::Instance * pkToPlayer, int iTokensReceived);
public:
    // XP2 declaration 0x2658660
    static bool CanResurrectKill(const GameCore::Unit::Instance * pkHeroUnit, const GameCore::Unit::Instance * pkVictimUnit);
    // XP2 declaration 0x26586f0
    static void ResurrectKill(const GameCore::Unit::Instance * pkHeroUnit, const GameCore::Unit::Instance * pkVictimUnit, const GameCore::PlotCoord & kLocation, int iPreCombatDamage);
private:
    // XP2 declaration 0x2658840
    void SendCanFaithPurchaseHeroNotification(const GameCore::City::Instance & kCity, const GameCore::Definition::HeroClass & kHeroInfo) const;
    // XP2 declaration 0x2658930
    void SendHeroRecalledByPlayerNotifications(const GameCore::Player::Instance & kClaimingPlayer, const GameCore::Definition::HeroClass & kHeroInfo, const GameCore::PlotCoord & kLocation) const;
public:
    // XP2 declaration 0x2658c00
    bool IsHeroUnitSpawnAtHolySite(GameCore::UnitTypes eUnitType) const;
    // XP2 declaration 0x2659750
    bool TryAddHeroArtifactToBuilding(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2659c60
    static bool CanStartCommand(const uint32_t uiCommandHash, const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
private:
    unsigned int ms_uiComponentIndex;
    unsigned int ms_uiComponentID;
    xp2::Type<"const int"> GAME_HEROESMANAGER_LOGGING_PLAYERSTATS;
    xp2::Type<"const int"> GAME_HEROESMANAGER_LOGGING_HEROSTATS;
    xp2::Type<"const int"> GAME_HEROESMANAGER_LOGGING_EVENTS;
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Game::HeroesManager>"> m_syncArchive;  // 0x18
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::HeroesManager>"> m_abHeroClaimPlayers;  // 0xb0
    xp2::Type<"FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Game::HeroesManager>"> m_abValidHeroClasses;  // 0xe0
    xp2::Type<"GameCore::Message::Handle"> m_kOnGameStarted;  // 0x110
    xp2::Type<"GameCore::Message::Handle"> m_kOnUnitInitialized;  // 0x120
    xp2::Type<"GameCore::Message::Handle"> m_kOnUnitDestroyed;  // 0x130
    xp2::Type<"GameCore::Message::Handle"> m_kOnUnitPropertyChanged;  // 0x140
    xp2::Type<"GameCore::Message::Handle"> m_kOnCityConquered;  // 0x150
    xp2::Type<"GameCore::Message::Handle"> m_kOnCombatOcurred;  // 0x160
    xp2::Type<"GameCore::Message::Handle"> m_kOnMetPlayerHandle;  // 0x170
    xp2::Type<"GameCore::Message::Handle"> m_kOnEncounterUnit;  // 0x180
    xp2::Type<"GameCore::Message::Handle"> m_kOnPlayerChangedEra;  // 0x190
    xp2::Type<"GameCore::Message::Handle"> m_kOnPlayerGaveInfluenceTokenHandle;  // 0x1a0
    xp2::Type<"GameCore::Message::Handle"> m_kOnTechnologyResearched;  // 0x1b0
    xp2::Type<"GameCore::Message::Handle"> m_kOnDistrictConstructed;  // 0x1c0
    xp2::Type<"GameCore::Message::Handle"> m_kOnUnitTriggerGoodyHutHandle;  // 0x1d0
    xp2::Type<"GameCore::Message::Handle"> m_kOnArtifactExtracted;  // 0x1e0
    xp2::Type<"GameCore::Message::Handle"> m_kOnFindWonder;  // 0x1f0
    xp2::Type<"GameCore::Message::Handle"> m_kOnFindNewContinent;  // 0x200
    xp2::Type<"GameCore::Message::Handle"> m_kOnUnitFindWonder;  // 0x210
    xp2::Type<"GameCore::Message::Handle"> m_kOnUnitFindNewContinent;  // 0x220
    xp2::Type<"GameCore::Message::Handle"> m_kOnCheckNewFaithPurchases;  // 0x230
    int m_iLowLifespanThreshold;  // 0x240
    unsigned int m_uiGoodyHutImprovementHash;  // 0x244
};

class HeroesManager::HeroTrackingData {
public:
    // XP2 declaration 0x265a680
    HeroTrackingData();
    // XP2 declaration 0x265a700
    ~HeroTrackingData();
private:
    GameCore::HeroClassTypes eClass;  // 0x0
    int iNumDiscoveries;  // 0x4
    int iNumAppearances;  // 0x8
    GameCore::PlayerTypes eClaimPlayer;  // 0xc
};

class HeroesManager::PlayerHeroesTrackingData {
public:
    // XP2 declaration 0x265a630
    PlayerHeroesTrackingData();
    // XP2 declaration 0x265a670
    ~PlayerHeroesTrackingData();
private:
    GameCore::PlayerTypes ePlayer;  // 0x0
    int iNumDiscovered;  // 0x4
    int iNumClaimed;  // 0x8
    int iNumRecalled;  // 0xc
};

} // namespace xp2::GameCore::Game
