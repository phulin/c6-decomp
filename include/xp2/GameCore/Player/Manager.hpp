#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class Manager {
public:
    class AIPlayerComponentEntry;
    class PlayerComponentEntry;
    // XP2 declaration 0x2667930
    GameCore::PlayerTypes GetLocalObserver() const;
    // XP2 declaration 0x2667940
    bool ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2b52b80
    void SetAsObserver(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2b52d80
    void InitializeLocalObserver(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2b52e00
    const char * GetCivilizationName(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2b52ec0
    const GameCore::Player::PropertyValue * FindProperty(GameCore::PlayerTypes ePlayer, GameCore::Player::PropertyKey kSection, GameCore::Player::PropertyKey kKey) const;
    // XP2 declaration 0x2b52f20
    const GameCore::Player::PropertyValue * FindDefaultProperty(GameCore::Player::PropertyKey kSection, GameCore::Player::PropertyKey kKey) const;
    // XP2 declaration 0x2b52f60
    const GameCore::Player::PropertyValue & GetProperty(GameCore::PlayerTypes ePlayer, GameCore::Player::PropertyKey kKey) const;
    // XP2 declaration 0x2b52f80
    const GameCore::Player::PropertyValue & GetProperty(GameCore::PlayerTypes ePlayer, GameCore::Player::PropertyKey kSection, GameCore::Player::PropertyKey kKey) const;
    // XP2 declaration 0x2b52fa0
    const GameCore::Player::PropertyValue & GetDefaultProperty(GameCore::Player::PropertyKey kKey) const;
    // XP2 declaration 0x2b52fc0
    const GameCore::Player::PropertyValue & GetDefaultProperty(GameCore::Player::PropertyKey kSection, GameCore::Player::PropertyKey kKey) const;
    // XP2 declaration 0x2b52fe0
    // DWARF: GameCore::Player::Manager::PropertyMap & EditDefaultProperties();
    xp2::Type<"GameCore::Player::Manager::PropertyMap"> & EditDefaultProperties();
private:
    bool m_Initialized;  // 0x0
    unsigned int m_uiPlayerCount;  // 0x4
    xp2::Type<"GameCore::Player::Manager::PlayerReferenceVector"> m_aIndexToPlayer;  // 0x8
    xp2::Type<"GameCore::Player::Manager::PlayerReferenceVector"> m_aIDToPlayer;  // 0x20
    xp2::Type<"GameCore::Player::Manager::PlayerInstanceVector"> m_aAllocatedPlayers;  // 0x38
    GameCore::Player::List m_aAlivePlayers;  // 0x50
    GameCore::Player::IDList m_aAlivePlayerIDs;  // 0x278
    GameCore::Player::List m_aWasEverAlivePlayers;  // 0x3a8
    GameCore::Player::IDList m_aWasEverAlivePlayerIDs;  // 0x5d0
    GameCore::Player::List m_aAliveMajorCivs;  // 0x700
    GameCore::Player::IDList m_aAliveMajorCivIDs;  // 0x928
    GameCore::Player::List m_aWasEverAliveMajorCivs;  // 0xa58
    GameCore::Player::IDList m_aWasEverAliveMajorCivIDs;  // 0xc80
    GameCore::Player::List m_aAliveMinorCivs;  // 0xdb0
    GameCore::Player::IDList m_aAliveMinorCivIDs;  // 0xfd8
    GameCore::Player::List m_aAliveFreeCityCivs;  // 0x1108
    GameCore::Player::IDList m_aAliveFreeCityCivIDs;  // 0x1330
    GameCore::Player::List m_aWasEverAliveMinorCivs;  // 0x1460
    GameCore::Player::List m_aAliveBarbarianCivs;  // 0x1688
    GameCore::Player::IDList m_aAliveBarbarianCivIDs;  // 0x18b0
    GameCore::Player::TeamMap m_aTeamPlayersMap;  // 0x19e0
    GameCore::Player::IndexList m_aIDToIndex;  // 0x1a08
    GameCore::Player::IDList m_aIDToID;  // 0x1b38
    GameCore::PlayerTypes m_eLocalPlayer;  // 0x1c68
    GameCore::PlayerTypes m_eLocalObserver;  // 0x1c6c
    xp2::Type<"GameCore::Player::Manager::PlayerComponentRegistry"> m_kPlayerComponentRegistry;  // 0x1c70
    xp2::Type<"GameCore::Player::Manager::AIPlayerComponentRegistry"> m_kAIPlayerComponentRegistry;  // 0x1c88
    xp2::Type<"Data::TypedVariantMap"> m_kDefaultProperties;  // 0x1ca0
};

class Manager::AIPlayerComponentEntry {
public:
    // XP2 declaration 0x2b53860
    AIPlayerComponentEntry();
    // XP2 declaration 0x2b53880
    ~AIPlayerComponentEntry();
    // XP2 declaration 0x2b54c30
    AIPlayerComponentEntry(Manager::AIPlayerComponentEntry &&);
private:
    unsigned int m_uiID;  // 0x0
    String::BasicA m_szID;  // 0x8
    GameCore::Player::CreateAIComponentFunc m_kCreator;  // 0x10
};

class Manager::PlayerComponentEntry {
public:
    // XP2 declaration 0x2b537e0
    PlayerComponentEntry();
    // XP2 declaration 0x2b53800
    ~PlayerComponentEntry();
    // XP2 declaration 0x2b54770
    PlayerComponentEntry(Manager::PlayerComponentEntry &&);
private:
    unsigned int m_uiID;  // 0x0
    String::BasicA m_szID;  // 0x8
    GameCore::Player::CreateComponentFunc m_kCreator;  // 0x10
};

} // namespace xp2::GameCore::Player
