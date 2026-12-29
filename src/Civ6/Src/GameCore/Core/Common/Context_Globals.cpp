#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Repository.h"
#include "Reconstruction/inc/GameCore/Events/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "au/GameCore/Context/Globals.cpp.h"

// Linux XP2 RVA 0x290b920
GameCore::Player::Manager & GameCore::Context::Globals::GetPlayerManager() {
    return ms_pkCurrentGame->GetPlayerManager();
}

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "CivTech/Libs/Types/Types_GUID.h"

namespace GameCore::Context {

// Linux XP2 RVA 0x290b8c0
GameCore::Interfaces::ILogFile1 * Globals::GetLogFile() {
    auto* loggingManager = ms_pkLoggingManager;
    if (loggingManager) return loggingManager->GetLogFile(0x2a318542);
    return nullptr;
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

// XP2 .bss 0x3c051a0
GameCore::Context::Instance* GameCore::Context::Globals::ms_pkCurrentContext = nullptr;
GameCore::Game::Instance* GameCore::Context::Globals::ms_pkCurrentGame = nullptr;

// Linux XP2 RVA 0x290b8a0
const GameCore::Map::Instance* GameCore::Context::Globals::GetMap() {
#ifdef _WIN32
    if (GetGame()) return &GetGame()->GetMap();
    return nullptr;
#else
    return &GetGame()->GetMap();
#endif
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

// Linux XP2 RVA 0x290b9b0
const GameCore::Map::Player::Visibility::Instance& Globals::GetPlayerVisibility(PlayerTypes ePlayer) {
    return GetMap()->GetPlayerVisibility(ePlayer);
}

} // namespace GameCore::Context

namespace GameCore::Context {

// Linux XP2 RVA 0x290b8b0
GameCore::Map::Instance * Globals::EditMap() {
#ifdef _WIN32
    if (EditGame()) return &EditGame()->EditMap();
    return nullptr;
#else
    return &EditGame()->EditMap();
#endif
}

// Linux XP2 RVA 0x290ba20
GameCore::PlayerTypes Globals::GetLocalPlayer() {
#ifdef _WIN32
    if (ms_pkCurrentGame) return ms_pkCurrentGame->GetLocalPlayer();
    return PlayerTypes::NO_PLAYER;
#else
    return ms_pkCurrentGame->GetLocalPlayer();
#endif
}

// Linux XP2 RVA 0x290ba30
GameCore::PlayerTypes Globals::GetLocalObserver() {
#ifdef _WIN32
    if (ms_pkCurrentGame) return ms_pkCurrentGame->GetLocalObserver();
    return PlayerTypes::NO_PLAYER;
#else
    return ms_pkCurrentGame->GetLocalObserver();
#endif
}

// Linux XP2 RVA 0x290b9f0
const GameCore::Map::Player::Visibility::Instance& Globals::GetLocalPlayerVisibility() {
    auto player = GetLocalPlayer();
    if (player == PlayerTypes::NO_PLAYER) player = GetLocalObserver();
    return GetMap()->GetPlayerVisibility(player);
}

// Linux XP2 RVA 0x290ba40
const GameCore::Map::Player::Visibility::Instance& Globals::GetLocalObserverVisibility() {
    return GetMap()->GetPlayerVisibility(GetLocalObserver());
}

// Linux XP2 RVA 0x290ba60
bool Globals::ObserverCanSeePlayer(PlayerTypes ePlayer) {
    return GetLocalObserver() == ePlayer || GetLocalObserver() == PlayerTypes::OBSERVER_ID;
}

// Linux XP2 RVA 0x290ba80
void Globals::SetEngineUtility(GameCore::Interfaces::IEngineUtility1 * pkInterface) {
    if (ms_pkEngineUtility) {
        GameCore::Interfaces::ICvUnknown::operator delete(ms_pkEngineUtility);
    }

    ms_pkEngineUtility = pkInterface
        ? static_cast<GameCore::Interfaces::IEngineUtility1 *>(
              pkInterface->QueryInterface(GameCore::Interfaces::IEngineUtility1::GetInterfaceId()))
        : nullptr;
    if (ms_pkEngineUtility) {
        if (ms_pkEngineUtility) {
            ms_pkScriptSystem = ms_pkEngineUtility->GetScriptSystem();
            ms_pkLoggingManager = ms_pkEngineUtility->GetLoggingManager();
        } else {
            ms_pkScriptSystem = ms_pkEngineUtility->GetScriptSystem();
            ms_pkLoggingManager = nullptr;
        }
    } else {
        ms_pkScriptSystem = nullptr;
        ms_pkLoggingManager = nullptr;
    }

    if (ms_pkEngineUtility) GameCore::Events::Register();
}

// Linux XP2 RVA 0x290bb30
bool Globals::IsUnserializing() {
    bool isUnserializing = WorldBuilder::Manager::GetInstance().IsUnserializing();
    if (GetContext()) isUnserializing |= GetContext()->IsLoading();
    return isUnserializing;
}

// Linux XP2 RVA 0x290bb60
bool Globals::IsGenerating() {
    const bool generating = WorldBuilder::Manager::GetInstance().IsGenerating();
    return Game::Initializer::IsGenerating() | generating;
}

// Linux XP2 RVA 0x290bb80
bool Globals::IsShuttingDown() {
    const auto* game = GetGame();
    if (game) return game->IsUninitializing();
    return true;
}

} // namespace GameCore::Context

namespace GameCore::Context {

const Game::GlobalParameters* Globals::ms_pkParameters = nullptr;
Configuration::Game::Instance* Globals::ms_pkConfiguration = nullptr;
Interfaces::IScriptSystem1* Globals::ms_pkScriptSystem = nullptr;
Interfaces::ILoggingManager1* Globals::ms_pkLoggingManager = nullptr;

} // namespace GameCore::Context

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "au/GameCore/ExecuteGameCore.cpp.h"

namespace GameCore::Context {

Interfaces::IEngineUtility1* Globals::ms_pkEngineUtility = nullptr;

} // namespace GameCore::Context
