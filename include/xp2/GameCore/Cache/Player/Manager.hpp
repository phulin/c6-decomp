#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Player {

class Manager {
public:
    // XP2 declaration 0x2715c90
    const GameCore::Cache::Player::Instance * GetValidPlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2715d10
    bool IsValid(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2717a60
    const GameCore::Cache::Player::IDList & GetAliveIDs() const;
    // XP2 declaration 0x2722890
    GameCore::PlayerTypes GetLocalPlayer() const;
    // XP2 declaration 0x27228a0
    GameCore::PlayerTypes GetLocalObserver() const;
    // XP2 declaration 0x27228b0
    bool ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27228e0
    GameCore::Cache::Player::Instance & EditPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2763c20
    ~Manager();
    // XP2 declaration 0x278a3d0
    const GameCore::Cache::Player::List & GetWasEverAlive() const;
    // XP2 declaration 0x278a430
    const GameCore::Cache::Player::List & GetAlive() const;
    // XP2 declaration 0x279b5c0
    const GameCore::PlayerTypes * GetPlayerToID() const;
    // XP2 declaration 0x27a3090
    const GameCore::Cache::Player::IDList & GetWasEverAliveIDs() const;
    // XP2 declaration 0x27a6480
    const GameCore::Cache::Player::List & GetAliveMajors() const;
    // XP2 declaration 0x27a6490
    const GameCore::Cache::Player::IDList & GetAliveMajorIDs() const;
    // XP2 declaration 0x27a64a0
    const GameCore::Cache::Player::List & GetWasEverAliveMajors() const;
    // XP2 declaration 0x27a64b0
    const GameCore::Cache::Player::IDList & GetWasEverAliveMajorIDs() const;
    // XP2 declaration 0x27a64c0
    const GameCore::Cache::Player::List & GetAliveMinors() const;
    // XP2 declaration 0x27a64d0
    const GameCore::Cache::Player::IDList & GetAliveMinorIDs() const;
    // XP2 declaration 0x27a64e0
    const GameCore::Cache::Player::List & GetAliveBarbarians() const;
    // XP2 declaration 0x27a64f0
    const GameCore::Cache::Player::IDList & GetAliveBarbarianIDs() const;
    // XP2 declaration 0x27a6560
    int GetWasEverAliveCount() const;
    // XP2 declaration 0x27a6570
    int GetAliveMajorsCount() const;
    // XP2 declaration 0x27a6580
    int GetWasEverAliveMajorsCount() const;
    // XP2 declaration 0x27a6590
    int GetAliveMinorsCount() const;
    // XP2 declaration 0x27a65a0
    int GetAliveBarbariansCount() const;
    // XP2 declaration 0x27d3390
    bool IsInitialized() const;
    // XP2 declaration 0x27e36e0
    Manager();
protected:
    // XP2 declaration 0x27e3910
    void ClearLists();
public:
    // XP2 declaration 0x27e39b0
    void Initialize(const GameCore::Player::Manager * pkManager, bool bInitializeChildObjects);
protected:
    // XP2 declaration 0x27e3b10
    GameCore::Cache::Player::Instance * AllocateInstance(GameCore::PlayerTypes eID);
public:
    // XP2 declaration 0x27e3cd0
    void InitializeLists();
    // XP2 declaration 0x27e3ce0
    void Uninitialize();
protected:
    // XP2 declaration 0x27e3d80
    void DeallocateInstance(GameCore::PlayerTypes eID, GameCore::Cache::Player::Instance * pkInstance);
public:
    // XP2 declaration 0x27e3e30
    void Update(const GameCore::Player::Manager * pkManager, bool bUpdateChildObjects, bool bSyncCheck);
protected:
    // XP2 declaration 0x27e3f00
    void UpdateLists();
public:
    // XP2 declaration 0x27e4100
    void Update(const GameCore::Cache::Player::EventStream::PlayerManagerEntry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27e4120
    void Update(const GameCore::Cache::Player::EventStream::PlayerInitializationEntry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27e41e0
    bool IsAlive(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27e4220
    bool IsBarbarian(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27e4260
    bool IsMajor(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27e42a0
    bool IsMinor(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27e42e0
    static GameCore::Cache::Player::Manager & GetInstance();
    // XP2 declaration 0x27e44f0
    GameCore::Cache::Player::Instance * EditValidPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27f5e50
    const int * GetPlayerToIndex() const;
private:
    bool m_bIsInitialized;  // 0x0
    xp2::Type<"GameCore::Cache::Player::Manager::PlayerReferenceVector"> m_aIndexToPlayer;  // 0x8
    xp2::Type<"GameCore::Cache::Player::Manager::PlayerReferenceVector"> m_aIDToPlayer;  // 0x20
    xp2::Type<"GameCore::Cache::Player::Manager::PlayerInstanceVector"> m_aAllocatedPlayers;  // 0x38
    GameCore::Cache::Player::List m_aAlivePlayers;  // 0x50
    GameCore::Cache::Player::IDList m_aAlivePlayerIDs;  // 0x278
    GameCore::Cache::Player::List m_aWasEverAlivePlayers;  // 0x3a8
    GameCore::Cache::Player::IDList m_aWasEverAlivePlayerIDs;  // 0x5d0
    GameCore::Cache::Player::List m_aAliveMajorCivs;  // 0x700
    GameCore::Cache::Player::IDList m_aAliveMajorCivIDs;  // 0x928
    GameCore::Cache::Player::List m_aWasEverAliveMajorCivs;  // 0xa58
    GameCore::Cache::Player::IDList m_aWasEverAliveMajorCivIDs;  // 0xc80
    GameCore::Cache::Player::List m_aAliveMinorCivs;  // 0xdb0
    GameCore::Cache::Player::IDList m_aAliveMinorCivIDs;  // 0xfd8
    GameCore::Cache::Player::List m_aAliveBarbarianCivs;  // 0x1108
    GameCore::Cache::Player::IDList m_aAliveBarbarianCivIDs;  // 0x1330
    GameCore::Cache::Player::IndexList m_aIDToIndex;  // 0x1460
    GameCore::Cache::Player::IDList m_aIDToID;  // 0x1590
    GameCore::PlayerTypes m_eLocalPlayer;  // 0x16c0
    GameCore::PlayerTypes m_eLocalObserver;  // 0x16c4
};

} // namespace xp2::GameCore::Cache::Player
