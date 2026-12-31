#pragma once

namespace Database { class IDatabaseConnection1; }
namespace GameCore::Configuration::Game { class Instance; }
namespace GameCore::Context { class Instance; }
namespace GameCore::Definition { class Repository; }
namespace GameCore::Game { class GlobalParameters; }
namespace GameCore::Game { class Instance; }
namespace GameCore::Interfaces { class IEngineUtility1; }
namespace GameCore::Interfaces { class ILogFile1; }
namespace GameCore::Interfaces { class ILoggingManager1; }
namespace GameCore::Interfaces { class IScriptSystem1; }
namespace GameCore::Map { class Instance; }
namespace GameCore::Map::Player::Visibility { class Instance; }
namespace GameCore::Map::Player::Visibility { class Manager; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Player { class Manager; }
namespace GameCore::Tag { class Repository; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Context {

class Globals {
    friend class Instance;
public:
    static GameCore::Context::Instance * ms_pkCurrentContext;
    static GameCore::Game::Instance * ms_pkCurrentGame;
    static GameCore::Map::Instance * ms_pkCurrentMap;
    static const GameCore::Game::GlobalParameters * ms_pkParameters;
protected:
    static GameCore::Configuration::Game::Instance * ms_pkConfiguration;
    static GameCore::Interfaces::IEngineUtility1 * ms_pkEngineUtility;
    static GameCore::Interfaces::IScriptSystem1 * ms_pkScriptSystem;
    static GameCore::Interfaces::ILoggingManager1 * ms_pkLoggingManager;
public:
    // XP2 declaration 0x206d4f0
    static GameCore::Context::Instance * GetContext();
    // XP2 declaration 0x263d880
    static GameCore::Context::Instance * EditContext();
    // XP2 declaration 0x1fcc320
    static GameCore::Game::Instance * GetGame();
    // XP2 declaration 0x21e3ef0
    static GameCore::Game::Instance * EditGame();
    // XP2 declaration 0x290b8a0
    static const GameCore::Map::Instance * GetMap();
    // XP2 declaration 0x290b8b0
    static GameCore::Map::Instance * EditMap();
    // XP2 declaration 0x1fe4cb0
    static const GameCore::Game::GlobalParameters * GetParameters();
    // XP2 declaration 0x2103fb0
    static GameCore::Interfaces::IEngineUtility1 * GetEngineUtility();
    // XP2 declaration 0x2171660
    static GameCore::Interfaces::IScriptSystem1 * GetScriptSystem();
    // XP2 declaration 0x1fe31d0
    static GameCore::Interfaces::ILoggingManager1 * GetLogging();
    // XP2 declaration 0x290b8c0
    static GameCore::Interfaces::ILogFile1 * GetLogFile();
    // XP2 declaration 0x290b8e0
    static ::Database::IDatabaseConnection1 * GetConfigurationDatabase();
    // XP2 declaration 0x290b8f0
    static ::Database::IDatabaseConnection1 * GetGameplayDatabase();
    // XP2 declaration 0x290b900
    static const GameCore::Definition::Repository * GetDefinitions();
    // XP2 declaration 0x290b910
    static const GameCore::Tag::Repository * GetTags();
    // XP2 declaration 0x290b930
    static GameCore::Player::Instance & GetPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x290b950
    static GameCore::Player::Instance & EditPlayer(GameCore::PlayerTypes ePlayer);
#ifdef _MSC_VER
    // The 2024 game returns null when there is no game or no such player.
    static GameCore::Player::Instance * FindPlayer(GameCore::PlayerTypes ePlayer);
#else
    __attribute__((always_inline)) static GameCore::Player::Instance * FindPlayer(GameCore::PlayerTypes ePlayer) {
        return &GetPlayer(ePlayer);
    }
#endif
    // XP2 declaration 0x290b970
    static bool IsPlayerHuman(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x290b990
    static bool IsPlayerAlive(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x290b920
    static GameCore::Player::Manager & GetPlayerManager();
    // XP2 declaration 0x290b9b0
    static const GameCore::Map::Player::Visibility::Instance & GetPlayerVisibility(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x290b9d0
    static const GameCore::Map::Player::Visibility::Manager & GetPlayerVisibility();
    // XP2 declaration 0x290b9e0
    static GameCore::Map::Player::Visibility::Manager & EditPlayerVisibility();
    // XP2 declaration 0x290b9f0
    static const GameCore::Map::Player::Visibility::Instance & GetLocalPlayerVisibility();
    // XP2 declaration 0x290ba20
    static GameCore::PlayerTypes GetLocalPlayer();
    // XP2 declaration 0x290ba30
    static GameCore::PlayerTypes GetLocalObserver();
    // XP2 declaration 0x290ba40
    static const GameCore::Map::Player::Visibility::Instance & GetLocalObserverVisibility();
    // XP2 declaration 0x290ba60
    static bool ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2003e60
    static const GameCore::Configuration::Game::Instance * GetConfiguration();
    // XP2 declaration 0x263d820
    static GameCore::Configuration::Game::Instance * EditConfiguration();
    // XP2 declaration 0x290ba80
    static void SetEngineUtility(GameCore::Interfaces::IEngineUtility1 * pkInterface);
    // XP2 declaration 0x290bb30
    static bool IsUnserializing();
    // XP2 declaration 0x290bb60
    static bool IsGenerating();
    // XP2 declaration 0x290bb80
    static bool IsShuttingDown();
};

// Linux XP2 RVA 0x1fcc320
inline GameCore::Game::Instance * Globals::GetGame() {
    return ms_pkCurrentGame;
}

// Linux XP2 RVA 0x206d4f0
inline GameCore::Context::Instance * Globals::GetContext() {
    return ms_pkCurrentContext;
}

inline GameCore::Configuration::Game::Instance * Globals::EditConfiguration() {
    return ms_pkConfiguration;
}
}
namespace GameCore::Context {
inline GameCore::Context::Instance * Globals::EditContext() {
    return ms_pkCurrentContext;
}
}

namespace GameCore::Context {

// Linux XP2 RVA 0x21e3ef0
inline GameCore::Game::Instance * Globals::EditGame() {
    return ms_pkCurrentGame;
}

// Linux XP2 RVA 0x1fe4cb0
inline const GameCore::Game::GlobalParameters * Globals::GetParameters() {
    return ms_pkParameters;
}

// Linux XP2 RVA 0x2103fb0
inline GameCore::Interfaces::IEngineUtility1 * Globals::GetEngineUtility() {
    return ms_pkEngineUtility;
}

// Linux XP2 RVA 0x2171660
inline GameCore::Interfaces::IScriptSystem1 * Globals::GetScriptSystem() {
    return ms_pkScriptSystem;
}

// Linux XP2 RVA 0x1fe31d0
inline GameCore::Interfaces::ILoggingManager1 * Globals::GetLogging() {
    return ms_pkLoggingManager;
}

// Linux XP2 RVA 0x2003e60
inline const GameCore::Configuration::Game::Instance * Globals::GetConfiguration() {
    return ms_pkConfiguration;
}

} // namespace GameCore::Context
