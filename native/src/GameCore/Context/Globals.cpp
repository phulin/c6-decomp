#include "GameCore/Game/Initializer.hpp"
#include "GameCore/Context/Globals.hpp"
#include "Database/IDatabaseConnection1.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"

namespace GameCore::Context {

// Linux XP2 RVA 0x1fcc320
GameCore::Game::Instance * Globals::GetGame() {
    return ms_pkCurrentGame;
}

// Linux XP2 RVA 0x1fe31d0
GameCore::Interfaces::ILoggingManager1 * Globals::GetLogging() {
    return ms_pkLoggingManager;
}

// Linux XP2 RVA 0x1fe4cb0
const GameCore::Game::GlobalParameters * Globals::GetParameters() {
    return ms_pkParameters;
}

// Linux XP2 RVA 0x2003e60
const GameCore::Configuration::Game::Instance * Globals::GetConfiguration() {
    return ms_pkConfiguration;
}

// Linux XP2 RVA 0x206d4f0
GameCore::Context::Instance * Globals::GetContext() {
    return ms_pkCurrentContext;
}

// Linux XP2 RVA 0x2103fb0
GameCore::Interfaces::IEngineUtility1 * Globals::GetEngineUtility() {
    return ms_pkEngineUtility;
}

// Linux XP2 RVA 0x2171660
GameCore::Interfaces::IScriptSystem1 * Globals::GetScriptSystem() {
    return ms_pkScriptSystem;
}

// Linux XP2 RVA 0x21e3ef0
GameCore::Game::Instance * Globals::EditGame() {
    return ms_pkCurrentGame;
}

// Linux XP2 RVA 0x263d820
GameCore::Configuration::Game::Instance * Globals::EditConfiguration() {
    return ms_pkConfiguration;
}

// Linux XP2 RVA 0x263d880
GameCore::Context::Instance * Globals::EditContext() {
    return ms_pkCurrentContext;
}

// Linux XP2 RVA 0x290b8e0
::Database::IDatabaseConnection1 * Globals::GetConfigurationDatabase() {
    return GetContext()->GetConfigurationDatabase();
}

// Linux XP2 RVA 0x290b8f0
::Database::IDatabaseConnection1 * Globals::GetGameplayDatabase() {
    return GetContext()->GetGameplayDatabase();
}

// Linux XP2 RVA 0x290b900
const GameCore::Definition::Repository * Globals::GetDefinitions() {
    return GetContext()->GetDefinitions();
}

// Linux XP2 RVA 0x290b910
const GameCore::Tag::Repository * Globals::GetTags() {
    return GetContext()->GetTags();
}

// Linux XP2 RVA 0x290b9d0
const GameCore::Map::Player::Visibility::Manager & Globals::GetPlayerVisibility() {
    return GetMap()->GetPlayerVisibility();
}

// Linux XP2 RVA 0x290b9e0
GameCore::Map::Player::Visibility::Manager & Globals::EditPlayerVisibility() {
    return EditMap()->GetPlayerVisibility();
}

} // namespace GameCore::Context

GameCore::Game::Instance* GameCore::Context::Globals::ms_pkCurrentGame = nullptr;

// Linux XP2 RVA 0x290b8a0
const GameCore::Map::Instance* GameCore::Context::Globals::GetMap() {
    return &GetGame()->GetMap();
}

namespace GameCore::Context {

// Linux XP2 RVA 0x290b930
GameCore::Player::Instance& Globals::GetPlayer(PlayerTypes ePlayer) {
    return ms_pkCurrentGame->GetPlayer(ePlayer);
}

// Linux XP2 RVA 0x290b950
GameCore::Player::Instance& Globals::EditPlayer(PlayerTypes ePlayer) {
    return ms_pkCurrentGame->GetPlayer(ePlayer);
}

// Linux XP2 RVA 0x290b990
bool Globals::IsPlayerAlive(PlayerTypes ePlayer) {
    return ms_pkCurrentGame->GetPlayer(ePlayer).IsAlive();
}

// Linux XP2 RVA 0x290b9b0
const GameCore::Map::Player::Visibility::Instance& Globals::GetPlayerVisibility(PlayerTypes ePlayer) {
    return GetMap()->GetPlayerVisibility(ePlayer);
}

} // namespace GameCore::Context

namespace GameCore::Context {

// Linux XP2 RVA 0x290b8b0
GameCore::Map::Instance * Globals::EditMap() {
    return &EditGame()->EditMap();
}

// Linux XP2 RVA 0x290b920
GameCore::Player::Manager & Globals::GetPlayerManager() {
    return ms_pkCurrentGame->GetPlayerManager();
}

// Linux XP2 RVA 0x290ba20
GameCore::PlayerTypes Globals::GetLocalPlayer() {
    return ms_pkCurrentGame->GetLocalPlayer();
}

// Linux XP2 RVA 0x290ba30
GameCore::PlayerTypes Globals::GetLocalObserver() {
    return ms_pkCurrentGame->GetLocalObserver();
}

// Linux XP2 RVA 0x290bb60
bool Globals::IsGenerating() {
    const bool generating = WorldBuilder::Manager::GetInstance().IsGenerating();
    return Game::Initializer::IsGenerating() || generating;
}

// Linux XP2 RVA 0x290bb80
bool Globals::IsShuttingDown() {
    const auto* game = GetGame();
    return !game || game->IsUninitializing();
}

} // namespace GameCore::Context
