#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game { class HeroesManager; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

namespace GameCore::Cache::Game {

class HeroesManager {
    class PlayerHeroesCacheData;
    class HeroCacheData;
public:
    struct Values;
private:
    class PlayerHeroesCacheData {
    public:
        GameCore::PlayerTypes ePlayer;
        eastl::vector<bool, eastl::allocator> abHeroesDiscovered;
        GameCore::BuildingTypes eOriginBuildingType;
        // XP2 declaration 0x275b060
        PlayerHeroesCacheData();
        // XP2 declaration 0x275b180
        ~PlayerHeroesCacheData() = default;
    };
    class HeroCacheData {
    public:
        GameCore::PlayerTypes eClaimingPlayer;
        GameCore::Player::CityID kOriginCityID;
    };
public:
    struct Values {
        eastl::vector<GameCore::Cache::Game::HeroesManager::PlayerHeroesCacheData, eastl::allocator> m_aPlayerHeroesCache;
        eastl::vector<GameCore::Cache::Game::HeroesManager::HeroCacheData, eastl::allocator> m_aHeroCache;
        // XP2 declaration 0x275ade0
        bool operator==(const GameCore::Cache::Game::HeroesManager::Values & rhs) const;
    };
private:
    const GameCore::Game::HeroesManager * m_pkParent;
    GameCore::Cache::Game::HeroesManager::Values m_kValues;
public:
    // XP2 declaration 0x275aab0
    HeroesManager() = default;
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
};

} // namespace GameCore::Cache::Game

#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"

namespace GameCore::Cache::Game {
#ifdef _MSC_VER
__declspec(noinline)
#endif

}

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x275b060
inline HeroesManager::PlayerHeroesCacheData::PlayerHeroesCacheData() : eOriginBuildingType(static_cast<BuildingTypes>(-1)) {}

} // namespace GameCore::Cache::Game
