#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::City { class Instance; }
namespace GameCore::Cache::Context { class Instance; }
namespace GameCore::Cache::Game { class Instance; }
namespace GameCore::Cache::Map { class Instance; }
namespace GameCore::Cache::Map::Player::Visibility { class Instance; }
namespace GameCore::Cache::Map::Player::Visibility { class Manager; }
namespace GameCore::Cache::Player { class Instance; }
namespace GameCore::Cache::Unit { class Instance; }
namespace GameCore::Player { class ComponentID; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::Context {

// XP2 declaration 0x2722050
GameCore::Cache::City::Instance * EditCity(const GameCore::Player::ComponentID & kID);
// XP2 declaration 0x2721f50
GameCore::Cache::Game::Instance & EditGame();
// XP2 declaration 0x2722690
GameCore::Cache::Context::Instance & EditInstance();
// XP2 declaration 0x2721f70
GameCore::Cache::Map::Instance & EditMap();
// XP2 declaration 0x2721f90
GameCore::Cache::Player::Instance & EditPlayer(GameCore::PlayerTypes ePlayer);
// XP2 declaration 0x2721fb0
GameCore::Cache::Map::Player::Visibility::Instance & EditPlayerVisibility(GameCore::PlayerTypes ePlayer);
// XP2 declaration 0x2721fd0
GameCore::Cache::Map::Player::Visibility::Manager & EditPlayerVisibility();
// XP2 declaration 0x2721ff0
GameCore::Cache::Unit::Instance * EditUnit(const GameCore::Player::ComponentID & kID);
// XP2 declaration 0x2721ee0
const GameCore::Cache::City::Instance * GetCity(const GameCore::Player::ComponentID & kID);
// XP2 declaration 0x2721d20
const GameCore::Cache::Game::Instance & GetGame();
// XP2 declaration 0x2722680
const GameCore::Cache::Context::Instance & GetInstance();
// XP2 declaration 0x2721e40
GameCore::PlayerTypes GetLocalObserver();
// XP2 declaration 0x2721db0
const GameCore::Cache::Map::Player::Visibility::Instance & GetLocalObserverVisibility();
// XP2 declaration 0x2721e30
GameCore::PlayerTypes GetLocalPlayer();
// XP2 declaration 0x2721dd0
const GameCore::Cache::Map::Player::Visibility::Instance & GetLocalPlayerVisibility();
// XP2 declaration 0x2721d40
const GameCore::Cache::Map::Instance & GetMap();
// XP2 declaration 0x2721d60
const GameCore::Cache::Player::Instance & GetPlayer(GameCore::PlayerTypes ePlayer);
// XP2 declaration 0x2721df0
const GameCore::Cache::Map::Player::Visibility::Instance & GetPlayerVisibility(GameCore::PlayerTypes ePlayer);
// XP2 declaration 0x2721e10
const GameCore::Cache::Map::Player::Visibility::Manager & GetPlayerVisibility();
// XP2 declaration 0x2721e70
const GameCore::Cache::Unit::Instance * GetUnit(const GameCore::Player::ComponentID & kID);
// XP2 declaration 0x2721d80
const GameCore::Cache::Player::Instance * GetValidPlayer(GameCore::PlayerTypes ePlayer);
// XP2 declaration 0x27226a0
bool HasInstance();
// XP2 declaration 0x2721d00
bool IsInitialized();
// XP2 declaration 0x2721e50
bool ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer);

} // namespace GameCore::Cache::Context

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
namespace GameCore::Cache::Context {
inline bool IsInitialized() { return HasInstance() && GetInstance().IsInitialized(); }
}
