#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Context/Instance.hpp"
#include "GameCore/Cache/Game/Instance.hpp"
#include "au/GameCore/Cache/Context/Functions.cpp.h"

// Linux XP2 RVA 0x2721f50
GameCore::Cache::Game::Instance& GameCore::Cache::Context::EditGame() {
    return EditInstance().EditGame();
}

namespace GameCore::Cache::Context {

// Linux XP2 RVA 0x2721d00
bool IsInitialized() { return HasInstance() && GetInstance().IsInitialized(); }

// Linux XP2 RVA 0x2721d20
const GameCore::Cache::Game::Instance & GetGame() { return GetInstance().GetGame(); }

// Linux XP2 RVA 0x2721d40
const GameCore::Cache::Map::Instance & GetMap() { return GetInstance().GetMap(); }

// Linux XP2 RVA 0x2721d60
const GameCore::Cache::Player::Instance & GetPlayer(GameCore::PlayerTypes ePlayer) { return GetInstance().GetPlayer(ePlayer); }

// Linux XP2 RVA 0x2721f70
GameCore::Cache::Map::Instance & EditMap() { return EditInstance().EditMap(); }

} // namespace GameCore::Cache::Context
