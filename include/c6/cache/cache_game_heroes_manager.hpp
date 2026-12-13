#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Game::HeroesManager
namespace GameCore::Cache::Game {
class HeroesManager {
private:
    class PlayerHeroesCacheData;
    class HeroCacheData;
    struct Values;
public:
    // XP2 declaration 0x275aab0
    HeroesManager();
    // XP2 declaration 0x275aac0
    ~HeroesManager();
    // XP2 declaration 0x275aad0
    void Initialize(const GameCore::Game::HeroesManager * pkGameHeroesManager);
    // XP2 declaration 0x275ad20
    void Uninitialize();
    // XP2 declaration 0x275ad30
    void Update(const GameCore::Game::HeroesManager * pkGameHeroesManager, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x275adb0
    void Update(const GameCore::Cache::Game::HeroesManager::Values & kValues);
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
    // XP2 declaration 0x275aae0
    static void Fill(const GameCore::Game::HeroesManager * pkGameHeroesManager, GameCore::Cache::Game::HeroesManager::Values & kValues);
    // XP2 declaration 0x275ad60
    static void Check(const GameCore::Game::HeroesManager * pkGameHeroesManager, const GameCore::Cache::Game::HeroesManager::Values & kValues);
private:
    const GameCore::Game::HeroesManager * m_pkParent;  // offset 0x0
    GameCore::Cache::Game::HeroesManager::Values m_kValues;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::HeroesManager::HeroCacheData
namespace GameCore::Cache::Game {
class HeroesManager::HeroCacheData {
public:
    // XP2 declaration 0x275b020
    HeroCacheData();
    // XP2 declaration 0x275bb60
    GameCore::Cache::Game::HeroesManager::HeroCacheData & operator=(const GameCore::Cache::Game::HeroesManager::HeroCacheData &);
    // XP2 declaration 0x275bc70
    HeroCacheData(const GameCore::Cache::Game::HeroesManager::HeroCacheData &);
    // XP2 declaration 0x275bdb0
    HeroCacheData(GameCore::Cache::Game::HeroesManager::HeroCacheData &&);
    // XP2 declaration 0x275bed0
    GameCore::Cache::Game::HeroesManager::HeroCacheData & operator=(GameCore::Cache::Game::HeroesManager::HeroCacheData &&);
    GameCore::PlayerTypes eClaimingPlayer;  // offset 0x0
    GameCore::Player::CityID kOriginCityID;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::HeroesManager::PlayerHeroesCacheData
namespace GameCore::Cache::Game {
class HeroesManager::PlayerHeroesCacheData {
public:
    // XP2 declaration 0x275b6c0
    GameCore::Cache::Game::HeroesManager::PlayerHeroesCacheData & operator=(const GameCore::Cache::Game::HeroesManager::PlayerHeroesCacheData &);
    // XP2 declaration 0x275b7e0
    PlayerHeroesCacheData(const GameCore::Cache::Game::HeroesManager::PlayerHeroesCacheData &);
    // XP2 declaration 0x275b060
    PlayerHeroesCacheData();
    // XP2 declaration 0x275b180
    ~PlayerHeroesCacheData();
    GameCore::PlayerTypes ePlayer;  // offset 0x0
    eastl::vector<bool, eastl::allocator> abHeroesDiscovered;  // offset 0x8
    GameCore::BuildingTypes eOriginBuildingType;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::HeroesManager::Values
namespace GameCore::Cache::Game {
struct HeroesManager::Values {
public:
    // XP2 declaration 0x275af60
    Values();
    // XP2 declaration 0x275af90
    ~Values();
    // XP2 declaration 0x275afb0
    GameCore::Cache::Game::HeroesManager::Values & operator=(const GameCore::Cache::Game::HeroesManager::Values &);
    eastl::vector<GameCore::Cache::Game::HeroesManager::PlayerHeroesCacheData, eastl::allocator> m_aPlayerHeroesCache;  // offset 0x0
    eastl::vector<GameCore::Cache::Game::HeroesManager::HeroCacheData, eastl::allocator> m_aHeroCache;  // offset 0x20
    // XP2 declaration 0x275ade0
    bool operator==(const GameCore::Cache::Game::HeroesManager::Values & rhs) const;
};
}
#endif // XP2 scaffold
