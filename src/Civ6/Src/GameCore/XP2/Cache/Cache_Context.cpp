#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
#include "au/GameCore/Cache/Context/Functions.cpp.h"

// Linux XP2 RVA 0x2721f50
GameCore::Cache::Game::Instance& GameCore::Cache::Context::EditGame() {
    return EditInstance().EditGame();
}

namespace GameCore::Cache::Context {

// Linux XP2 RVA 0x2721d20
const GameCore::Cache::Game::Instance & GetGame() { return GetInstance().GetGame(); }

// Linux XP2 RVA 0x2721d40
const GameCore::Cache::Map::Instance & GetMap() { return GetInstance().GetMap(); }

// Linux XP2 RVA 0x2721d60
const GameCore::Cache::Player::Instance & GetPlayer(GameCore::PlayerTypes ePlayer) { return GetInstance().GetPlayer(ePlayer); }

// Linux XP2 RVA 0x2721f70
GameCore::Cache::Map::Instance & EditMap() { return EditInstance().EditMap(); }

} // namespace GameCore::Cache::Context

namespace GameCore::Cache::Context {

// Linux XP2 RVA 0x2721f90
GameCore::Cache::Player::Instance & EditPlayer(GameCore::PlayerTypes ePlayer) { return EditInstance().EditPlayer(ePlayer); }

// Linux XP2 RVA 0x2721fb0
GameCore::Cache::Map::Player::Visibility::Instance & EditPlayerVisibility(GameCore::PlayerTypes ePlayer) { return EditInstance().EditPlayerVisibility(ePlayer); }

// Linux XP2 RVA 0x2721e40
GameCore::PlayerTypes GetLocalObserver() { return GetInstance().GetLocalObserver(); }

// Linux XP2 RVA 0x2721e30
GameCore::PlayerTypes GetLocalPlayer() { return GetInstance().GetLocalPlayer(); }

// Linux XP2 RVA 0x2721df0
const GameCore::Cache::Map::Player::Visibility::Instance & GetPlayerVisibility(GameCore::PlayerTypes ePlayer) { return GetInstance().GetPlayerVisibility(ePlayer); }

// Linux XP2 RVA 0x2721d80
const GameCore::Cache::Player::Instance * GetValidPlayer(GameCore::PlayerTypes ePlayer) {
    if (IsInitialized()) return GetInstance().GetValidPlayer(ePlayer);
    return nullptr;
}

} // namespace GameCore::Cache::Context
