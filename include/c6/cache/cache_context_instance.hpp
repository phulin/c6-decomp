#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Context::Instance
namespace GameCore::Cache::Context {
class Instance {
public:
    // XP2 declaration 0x27220b0
    Instance();
    // XP2 declaration 0x27220d0
    // XP2 declaration 0x2722100
    virtual ~Instance();  // virtual slot 0
    // XP2 declaration 0x2722120
    virtual void Initialize(const GameCore::Context::Instance * pkContext);  // virtual slot 2
    // XP2 declaration 0x2722160
    virtual void Uninitialize();  // virtual slot 3
    // XP2 declaration 0x2722190
    virtual bool IsInitialized() const;  // virtual slot 4
    // XP2 declaration 0x27221a0
    virtual void Update(const GameCore::Context::Instance * pkContext, bool bSyncCheck);  // virtual slot 5
    // XP2 declaration 0x27221d0
    virtual const GameCore::Cache::Game::Instance & GetGame() const;  // virtual slot 6
    // XP2 declaration 0x27221e0
    virtual const GameCore::Cache::Map::Instance & GetMap() const;  // virtual slot 7
    // XP2 declaration 0x2722200
    virtual const GameCore::Cache::Player::Instance & GetPlayer(GameCore::PlayerTypes ePlayer) const;  // virtual slot 8
    // XP2 declaration 0x2722220
    virtual const GameCore::Cache::Player::Instance * GetValidPlayer(GameCore::PlayerTypes ePlayer) const;  // virtual slot 9
    // XP2 declaration 0x27222a0
    virtual const GameCore::Cache::Map::Player::Visibility::Instance & GetLocalPlayerVisibility() const;  // virtual slot 10
    // XP2 declaration 0x27222e0
    virtual const GameCore::Cache::Map::Player::Visibility::Instance & GetPlayerVisibility(GameCore::PlayerTypes ePlayer) const;  // virtual slot 11
    // XP2 declaration 0x2722300
    virtual const GameCore::Cache::Map::Player::Visibility::Manager & GetPlayerVisibility() const;  // virtual slot 12
    // XP2 declaration 0x2722260
    virtual const GameCore::Cache::Map::Player::Visibility::Instance & GetLocalObserverVisibility() const;  // virtual slot 13
    // XP2 declaration 0x2722320
    virtual GameCore::PlayerTypes GetLocalPlayer() const;  // virtual slot 14
    // XP2 declaration 0x2722350
    virtual GameCore::PlayerTypes GetLocalObserver() const;  // virtual slot 15
    // XP2 declaration 0x2722380
    virtual bool ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const;  // virtual slot 16
    // XP2 declaration 0x27223c0
    virtual GameCore::Cache::Game::Instance & EditGame();  // virtual slot 17
    // XP2 declaration 0x27223d0
    virtual GameCore::Cache::Map::Instance & EditMap();  // virtual slot 18
    // XP2 declaration 0x27223f0
    virtual GameCore::Cache::Player::Instance & EditPlayer(GameCore::PlayerTypes ePlayer);  // virtual slot 19
    // XP2 declaration 0x2722410
    virtual GameCore::Cache::Map::Player::Visibility::Instance & EditPlayerVisibility(GameCore::PlayerTypes ePlayer);  // virtual slot 20
    // XP2 declaration 0x2722430
    virtual GameCore::Cache::Map::Player::Visibility::Manager & EditPlayerVisibility();  // virtual slot 21
    // XP2 declaration 0x2722450
    virtual void UpdateCache(const GameCore::Player::ComponentID & kID, bool bUpdateChildren);  // virtual slot 22
    // XP2 declaration 0x2722670
    virtual void RegisterComponents(uint uiParentComponentType);  // virtual slot 23
protected:
    // XP2 declaration 0x27225f0
    virtual GameCore::Cache::Game::Instance * CreateGame();  // virtual slot 24
    GameCore::Cache::Game::Instance * m_pkGame;  // offset 0x8
};
}
#endif // XP2 scaffold
