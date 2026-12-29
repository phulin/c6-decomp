#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Game { class Instance; }
namespace GameCore::Cache::Map { class Instance; }
namespace GameCore::Cache::Map::Player::Visibility { class Instance; }
namespace GameCore::Cache::Map::Player::Visibility { class Manager; }
namespace GameCore::Cache::Player { class Instance; }
namespace GameCore::Context { class Instance; }
namespace GameCore::Player { class ComponentID; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache {
// Game-wide cache copies pass different flags in the two releases.
#ifdef _WIN32
constexpr bool FullCopy = true;
#else
constexpr bool FullCopy = false;
#endif
} // namespace GameCore::Cache

namespace GameCore::Cache::Context {

class Instance {
protected:
    GameCore::Cache::Game::Instance * m_pkGame;
public:
    // XP2 declaration 0x27220b0
    Instance();
    // XP2 declaration 0x27220d0
    // XP2 declaration 0x2722100
    virtual ~Instance();
    // XP2 declaration 0x2722120
    virtual void Initialize(const GameCore::Context::Instance * pkContext);
    // XP2 declaration 0x2722160
    virtual void Uninitialize();
    // XP2 declaration 0x2722190
    virtual bool IsInitialized() const;
    // XP2 declaration 0x27221a0
    virtual void Update(const GameCore::Context::Instance * pkContext, bool bSyncCheck);
    // XP2 declaration 0x27221d0
    virtual const GameCore::Cache::Game::Instance & GetGame() const;
    // XP2 declaration 0x27221e0
    virtual const GameCore::Cache::Map::Instance & GetMap() const;
    // XP2 declaration 0x2722200
    virtual const GameCore::Cache::Player::Instance & GetPlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2722220
    virtual const GameCore::Cache::Player::Instance * GetValidPlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27222a0
    virtual const GameCore::Cache::Map::Player::Visibility::Instance & GetLocalPlayerVisibility() const;
    // XP2 declaration 0x27222e0
    virtual const GameCore::Cache::Map::Player::Visibility::Instance & GetPlayerVisibility(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2722300
    virtual const GameCore::Cache::Map::Player::Visibility::Manager & GetPlayerVisibility() const;
    // XP2 declaration 0x2722260
    virtual const GameCore::Cache::Map::Player::Visibility::Instance & GetLocalObserverVisibility() const;
    // XP2 declaration 0x2722320
    virtual GameCore::PlayerTypes GetLocalPlayer() const;
    // XP2 declaration 0x2722350
    virtual GameCore::PlayerTypes GetLocalObserver() const;
    // XP2 declaration 0x2722380
    virtual bool ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27223c0
    virtual GameCore::Cache::Game::Instance & EditGame();
    // XP2 declaration 0x27223d0
    virtual GameCore::Cache::Map::Instance & EditMap();
    // XP2 declaration 0x27223f0
    virtual GameCore::Cache::Player::Instance & EditPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2722410
    virtual GameCore::Cache::Map::Player::Visibility::Instance & EditPlayerVisibility(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2722430
    virtual GameCore::Cache::Map::Player::Visibility::Manager & EditPlayerVisibility();
    // XP2 declaration 0x2722450
    virtual void UpdateCache(const GameCore::Player::ComponentID & kID, bool bUpdateChildren);
    // XP2 declaration 0x2722670
    virtual void RegisterComponents(uint uiParentComponentType);
protected:
    // XP2 declaration 0x27225f0
    virtual GameCore::Cache::Game::Instance * CreateGame();
};

} // namespace GameCore::Cache::Context

namespace GameCore::Cache::City { class Instance; }
namespace GameCore::Cache::Context { class Instance; }
namespace GameCore::Cache::Game { class Instance; }
namespace GameCore::Cache::Map { class Instance; }
namespace GameCore::Cache::Map::Player::Visibility { class Instance; }
namespace GameCore::Cache::Map::Player::Visibility { class Manager; }
namespace GameCore::Cache::Player { class Instance; }
namespace GameCore::Cache::Unit { class Instance; }
namespace GameCore::Player { class ComponentID; }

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
