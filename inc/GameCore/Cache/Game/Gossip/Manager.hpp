#pragma once

#include "Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }

#include "GameCore/Cache/Game/Gossip/OccurrenceList.hpp"
#include "GameCore/Cache/Game/Gossip/OccurrenceStringList.hpp"
#include "GameCore/Cache/Game/Gossip/TurnVisibilityList.hpp"
#include "GameCore/Cache/Game/Gossip/TurnVisibilityRef.hpp"
#include "GameCore/Cache/Game/Gossip/VisibleOccurrencList.hpp"
#include "GameCore/Game/Gossip/OccurrenceList.hpp"
#include "GameCore/Game/Gossip/TurnVisibilityRef.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Cache::Game::Gossip {

class Manager {
    GameCore::Cache::Game::Gossip::TurnVisibilityRef m_pkEmptyVisibility;
    GameCore::Cache::Game::Gossip::OccurrenceList m_gossipItems;
    GameCore::Cache::Game::Gossip::TurnVisibilityList m_turnVisibilities;
    GameCore::Cache::Game::Gossip::OccurrenceStringList m_kCachedStrings;
    const GameCore::Game::Gossip::Manager * m_pkParent;
public:
    // XP2 declaration 0x2756000
    Manager();
    // XP2 declaration 0x2756100
    ~Manager() = default;
    // XP2 declaration 0x2756130
    void Initialize(const GameCore::Game::Gossip::Manager * pkParent);
    // XP2 declaration 0x27562e0
    void Uninitialize();
    // XP2 declaration 0x2756140
    void Update(const GameCore::Game::Gossip::Manager * pkParent, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x2756310
    void GetVisibleGossip(GameCore::PlayerTypes eViewingPlayer, GameCore::PlayerTypes eViewedPlayer, GameCore::Cache::Game::Gossip::VisibleOccurrencList & kVisibleGossips);
    // XP2 declaration 0x2756690
    GameCore::Cache::Game::Gossip::OccurrenceStringList & GetVisibleGossipStrings(GameCore::PlayerTypes eViewingPlayer, GameCore::PlayerTypes eViewedPlayer);
    // XP2 declaration 0x2756520
    GameCore::Cache::Game::Gossip::TurnVisibilityRef GetVisibilityForTurn(int iTurn, GameCore::PlayerTypes eViewingPlayer, GameCore::PlayerTypes eViewedPlayer) const;
private:
    // XP2 declaration 0x27566d0
    void PopulateVisibileGossipStringList(GameCore::Cache::Game::Gossip::OccurrenceStringList & kStringList);
};

} // namespace GameCore::Cache::Game::Gossip
