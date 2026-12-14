#pragma once

#include "XP2/Types.hpp"
#include <EASTL/list.h>
#include "GameCore/Cache/Game/Gossip/OccurrenceStringList.hpp"

namespace GameCore::Cache::Game::Gossip {

class Manager {
public:
    // XP2 declaration 0x2756000
    Manager();
    // XP2 declaration 0x2756100
    ~Manager();
    // XP2 declaration 0x2756130
    void Initialize(const GameCore::Game::Gossip::Manager * pkParent);
    // XP2 declaration 0x2756140
    void Update(const GameCore::Game::Gossip::Manager * pkParent, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27562e0
    void Uninitialize();
    // XP2 declaration 0x2756310
    void GetVisibleGossip(GameCore::PlayerTypes eViewingPlayer, GameCore::PlayerTypes eViewedPlayer, GameCore::Cache::Game::Gossip::VisibleOccurrencList & kVisibleGossips);
    // XP2 declaration 0x2756520
    GameCore::Cache::Game::Gossip::TurnVisibilityRef GetVisibilityForTurn(int iTurn, GameCore::PlayerTypes eViewingPlayer, GameCore::PlayerTypes eViewedPlayer) const;
    // XP2 declaration 0x2756690
    GameCore::Cache::Game::Gossip::OccurrenceStringList & GetVisibleGossipStrings(GameCore::PlayerTypes eViewingPlayer, GameCore::PlayerTypes eViewedPlayer);
private:
    // XP2 declaration 0x27566d0
    void PopulateVisibileGossipStringList(GameCore::Cache::Game::Gossip::OccurrenceStringList & kStringList);
    GameCore::Cache::Game::Gossip::TurnVisibilityRef m_pkEmptyVisibility;  // 0x0
    GameCore::Cache::Game::Gossip::OccurrenceList m_gossipItems;  // 0x10
    GameCore::Cache::Game::Gossip::TurnVisibilityList m_turnVisibilities;  // 0x28
    GameCore::Cache::Game::Gossip::OccurrenceStringList m_kCachedStrings;  // 0x40
    const GameCore::Game::Gossip::Manager * m_pkParent;  // 0x60
};

} // namespace GameCore::Cache::Game::Gossip
