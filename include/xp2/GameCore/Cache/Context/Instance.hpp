#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Context {

class Instance {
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
    // XP2 declaration 0x2722260
    virtual const GameCore::Cache::Map::Player::Visibility::Instance & GetLocalObserverVisibility() const;
    // XP2 declaration 0x27222a0
    virtual const GameCore::Cache::Map::Player::Visibility::Instance & GetLocalPlayerVisibility() const;
    // XP2 declaration 0x27222e0
    virtual const GameCore::Cache::Map::Player::Visibility::Instance & GetPlayerVisibility(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2722300
    virtual const GameCore::Cache::Map::Player::Visibility::Manager & GetPlayerVisibility() const;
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
protected:
    // XP2 declaration 0x27225f0
    virtual GameCore::Cache::Game::Instance * CreateGame();
public:
    // XP2 declaration 0x2722670
    virtual void RegisterComponents(unsigned int uiParentComponentType);
private:
    GameCore::Cache::Game::Instance * m_pkGame;  // 0x8
};

} // namespace xp2::GameCore::Cache::Context
