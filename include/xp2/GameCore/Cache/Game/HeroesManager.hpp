#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Game {

class HeroesManager {
public:
    class HeroCacheData;
    class PlayerHeroesCacheData;
    class Values;
    // XP2 declaration 0x275aab0
    HeroesManager();
    // XP2 declaration 0x275aac0
    ~HeroesManager();
    // XP2 declaration 0x275aad0
    void Initialize(const GameCore::Game::HeroesManager * pkGameHeroesManager);
    // XP2 declaration 0x275aae0
    // DWARF: static void Fill(const GameCore::Game::HeroesManager * pkGameHeroesManager, GameCore::Cache::Game::HeroesManager::Values & kValues);
    static void Fill(const GameCore::Game::HeroesManager * pkGameHeroesManager, xp2::Type<"GameCore::Cache::Game::HeroesManager::Values"> & kValues);
    // XP2 declaration 0x275ad20
    void Uninitialize();
    // XP2 declaration 0x275ad30
    void Update(const GameCore::Game::HeroesManager * pkGameHeroesManager, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x275ad60
    // DWARF: static void Check(const GameCore::Game::HeroesManager * pkGameHeroesManager, const GameCore::Cache::Game::HeroesManager::Values & kValues);
    static void Check(const GameCore::Game::HeroesManager * pkGameHeroesManager, const xp2::Type<"GameCore::Cache::Game::HeroesManager::Values"> & kValues);
    // XP2 declaration 0x275adb0
    // DWARF: void Update(const GameCore::Cache::Game::HeroesManager::Values & kValues);
    void Update(const xp2::Type<"GameCore::Cache::Game::HeroesManager::Values"> & kValues);
    // XP2 declaration 0x275adc0
    GameCore::HeroClassTypes GetUnitHeroClass(GameCore::UnitTypes eUnitType) const;
    // XP2 declaration 0x275ae30
    bool IsHeroDiscovered(GameCore::PlayerTypes ePlayer, GameCore::HeroClassTypes eHeroClass);
    // XP2 declaration 0x275ae90
    GameCore::PlayerTypes GetHeroClaimPlayer(GameCore::HeroClassTypes eHeroClass);
    // XP2 declaration 0x275aed0
    GameCore::Player::CityID GetHeroOriginCityID(GameCore::HeroClassTypes eHeroClass) const;
    // XP2 declaration 0x275af20
    GameCore::BuildingTypes GetPlayerHeroOriginBuildingType(GameCore::PlayerTypes ePlayer) const;
private:
    const GameCore::Game::HeroesManager * m_pkParent;  // 0x0
    xp2::Type<"GameCore::Cache::Game::HeroesManager::Values"> m_kValues;  // 0x8
};

class HeroesManager::HeroCacheData {
public:
    // XP2 declaration 0x275b020
    HeroCacheData();
    // XP2 declaration 0x275bb60
    HeroesManager::HeroCacheData & operator=(const HeroesManager::HeroCacheData &);
    // XP2 declaration 0x275bc70
    HeroCacheData(const HeroesManager::HeroCacheData &);
    // XP2 declaration 0x275bdb0
    HeroCacheData(HeroesManager::HeroCacheData &&);
    // XP2 declaration 0x275bed0
    HeroesManager::HeroCacheData & operator=(HeroesManager::HeroCacheData &&);
private:
    GameCore::PlayerTypes eClaimingPlayer;  // 0x0
    xp2::Type<"GameCore::Player::CityID"> kOriginCityID;  // 0x8
};

class HeroesManager::PlayerHeroesCacheData {
public:
    // XP2 declaration 0x275b060
    PlayerHeroesCacheData();
    // XP2 declaration 0x275b180
    ~PlayerHeroesCacheData();
    // XP2 declaration 0x275b6c0
    HeroesManager::PlayerHeroesCacheData & operator=(const HeroesManager::PlayerHeroesCacheData &);
    // XP2 declaration 0x275b7e0
    PlayerHeroesCacheData(const HeroesManager::PlayerHeroesCacheData &);
private:
    GameCore::PlayerTypes ePlayer;  // 0x0
    xp2::Type<"eastl::vector<bool, eastl::allocator>"> abHeroesDiscovered;  // 0x8
    GameCore::BuildingTypes eOriginBuildingType;  // 0x28
};

class HeroesManager::Values {
public:
    // XP2 declaration 0x275ade0
    bool operator==(const HeroesManager::Values & rhs) const;
    // XP2 declaration 0x275af60
    Values();
    // XP2 declaration 0x275af90
    ~Values();
    // XP2 declaration 0x275afb0
    HeroesManager::Values & operator=(const HeroesManager::Values &);
private:
    xp2::Type<"eastl::vector<GameCore::Cache::Game::HeroesManager::PlayerHeroesCacheData, eastl::allocator>"> m_aPlayerHeroesCache;  // 0x0
    xp2::Type<"eastl::vector<GameCore::Cache::Game::HeroesManager::HeroCacheData, eastl::allocator>"> m_aHeroCache;  // 0x20
};

} // namespace xp2::GameCore::Cache::Game
