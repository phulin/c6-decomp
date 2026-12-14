#pragma once

#include "xp2/types.hpp"

namespace GameCore::Context {

class Globals {
public:
    // XP2 declaration 0x1fcc320
    static GameCore::Game::Instance * GetGame();
    // XP2 declaration 0x1fe31d0
    static GameCore::Interfaces::ILoggingManager1 * GetLogging();
    // XP2 declaration 0x1fe4cb0
    static const GameCore::Game::GlobalParameters * GetParameters();
    // XP2 declaration 0x2003e60
    static const GameCore::Configuration::Game::Instance * GetConfiguration();
    static GameCore::Context::Instance * GetContext();
    // XP2 declaration 0x2103fb0
    static GameCore::Interfaces::IEngineUtility1 * GetEngineUtility();
    // XP2 declaration 0x2171660
    static GameCore::Interfaces::IScriptSystem1 * GetScriptSystem();
    // XP2 declaration 0x21e3ef0
    static GameCore::Game::Instance * EditGame();
    // XP2 declaration 0x263d820
    static GameCore::Configuration::Game::Instance * EditConfiguration();
    static GameCore::Context::Instance * EditContext();
    // XP2 declaration 0x290b8a0
    static const GameCore::Map::Instance * GetMap();
    // XP2 declaration 0x290b8b0
    static GameCore::Map::Instance * EditMap();
    // XP2 declaration 0x290b8c0
    static GameCore::Interfaces::ILogFile1 * GetLogFile();
    // XP2 declaration 0x290b8e0
    static Database::IDatabaseConnection1 * GetConfigurationDatabase();
    // XP2 declaration 0x290b8f0
    static Database::IDatabaseConnection1 * GetGameplayDatabase();
    static const GameCore::Definition::Repository * GetDefinitions();
    // XP2 declaration 0x290b910
    static const GameCore::Tag::Repository * GetTags();
    // XP2 declaration 0x290b920
    static GameCore::Player::Manager & GetPlayerManager();
    // XP2 declaration 0x290b950
    static GameCore::Player::Instance & EditPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x290b970
    static bool IsPlayerHuman(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x290b9b0
    static const GameCore::Map::Player::Visibility::Instance & GetPlayerVisibility(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x290b9d0
    static const GameCore::Map::Player::Visibility::Manager & GetPlayerVisibility();
    // XP2 declaration 0x290b9e0
    static GameCore::Map::Player::Visibility::Manager & EditPlayerVisibility();
    // XP2 declaration 0x290ba20
    static GameCore::PlayerTypes GetLocalPlayer();
    // XP2 declaration 0x290ba30
    static GameCore::PlayerTypes GetLocalObserver();
    // XP2 declaration 0x290ba40
    static const GameCore::Map::Player::Visibility::Instance & GetLocalObserverVisibility();
    // XP2 declaration 0x290ba80
    static void SetEngineUtility(GameCore::Interfaces::IEngineUtility1 * pkInterface);
    // XP2 declaration 0x290bb30
    static bool IsUnserializing();
    // XP2 declaration 0x290bb60
    static bool IsGenerating();
    // XP2 declaration 0x290bb80
    static bool IsShuttingDown();

    inline static GameCore::Context::Instance* ms_pkCurrentContext = nullptr;
    inline static GameCore::Game::Instance* ms_pkCurrentGame = nullptr;
    inline static GameCore::Map::Instance* ms_pkCurrentMap = nullptr;
    inline static const GameCore::Game::GlobalParameters* ms_pkParameters = nullptr;

protected:
    inline static GameCore::Configuration::Game::Instance* ms_pkConfiguration = nullptr;
    inline static GameCore::Interfaces::IEngineUtility1* ms_pkEngineUtility = nullptr;
    inline static GameCore::Interfaces::IScriptSystem1* ms_pkScriptSystem = nullptr;
    inline static GameCore::Interfaces::ILoggingManager1* ms_pkLoggingManager = nullptr;
};

} // namespace GameCore::Context
